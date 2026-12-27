// ja2_sdl_audio.cpp - native SDL2 audio backend implementing the include/fmod.h surface
// (H-15, ROADMAP phase C, decision D-041). Own code; replaces the Phase A no-device stub
// (ja2_sound_stub.cpp, removed).
//
// Model:
// - FSOUND_Init opens an SDL2 audio device: 16-bit stereo at the requested rate (game: 44100).
//   With no device (headless box) FSOUND_Init still returns 1 and the game runs silent, like the
//   stub; voices still mix through ja2n_audio_test_mix, which the unit tests use. Set
//   JA2N_AUDIO_NODEVICE=1 to skip the device entirely (tests do this for determinism).
// - Every FSOUND_STREAM is a byte source: memory (FSOUND_LOADMEMORY, the soundman sample cache)
//   or a file read through the FSOUND_File_SetCallbacks callbacks (the game's FileMan/VFS).
//   FSOUND_Stream_PlayEx gives each voice its own reader + decoder instance.
// - Formats: PCM WAV parsed incrementally (8/16/24/32-bit int, 32-bit float, 1-2 channels) and
//   Ogg Vorbis via src/ext/stb_vorbis (file-mode oggs are slurped whole at Stream_Open; they are
//   compressed, i.e. a few MB, and every voice shares the one copy).
// - The main thread decodes file and memory streams (VFS is not thread-safe). The SDL
//   callback refills movie voices directly from queued PCM and mixes the per-voice rings.
// - Loops: default is infinite (music: SoundStartStream omits SetLoopCount for uiLoop==0);
//   SetLoopCount(0) = one-shot (speech: uiLoop==1 -> count 0), SetLoopCount(n) = n extra passes.
// - Volume 0..255 (soundman doubles its 0..127), pan 0..255 with 128 centre (linear crossfade);
//   applied at mix time so the soundman volume fades are heard live.
// - IsPlaying stays true while paused; it turns false once the last pass finished, which is what
//   soundman's EOS polling (SoundServiceStreams/SoundStopIndex) expects.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
#include <new>
#include <vector>
#include <SDL.h>
#define DR_MP3_NO_STDIO
#include "dr_mp3.h"

#include "include/fmod.h"
#include "ja2_sdl_audio.h"

// stb_vorbis v1.22 (public domain / MIT, src/ext/stb_vorbis) - compiled as C there, so the
// declarations here are extern "C". Signatures are the stable public API of that file.
extern "C" {
typedef struct stb_vorbis stb_vorbis;
typedef struct stb_vorbis_alloc stb_vorbis_alloc;
typedef struct { unsigned int sample_rate; int channels; unsigned int setup_memory_required;
                 unsigned int setup_temp_memory_required; unsigned int temp_memory_required;
                 int max_frame_size; } ja2n_vorbis_info;
stb_vorbis *stb_vorbis_open_memory(const unsigned char *data, int len, int *error,
                                   const stb_vorbis_alloc *alloc_buffer);
void stb_vorbis_close(stb_vorbis *f);
ja2n_vorbis_info stb_vorbis_get_info(stb_vorbis *f);
int stb_vorbis_get_samples_short_interleaved(stb_vorbis *f, int channels, short *buffer,
                                             int num_shorts);
int stb_vorbis_seek_frame(stb_vorbis *f, unsigned int sample_number);
}

struct Ja2nPcmStream {
  int channel = -1;
  std::deque<uint8_t> bytes;
};

namespace {

enum { MAX_VOICES = 64, MAX_STREAMS = 64, NAME_LEN = 256,
       RING_FRAMES = 8192, CHUNK_FRAMES = 2048, MIX_MAX_FRAMES = 4096 };
const unsigned MAX_VORBIS_BYTES = 256u * 1024u * 1024u;

// ---- byte sources ---------------------------------------------------------
FSOUND_OPENCALLBACK g_file_open = nullptr;
FSOUND_CLOSECALLBACK g_file_close = nullptr;
FSOUND_READCALLBACK g_file_read = nullptr;
FSOUND_SEEKCALLBACK g_file_seek = nullptr;
FSOUND_TELLCALLBACK g_file_tell = nullptr;

struct Reader {
  bool mem = false;
  const unsigned char *mp = nullptr; unsigned mlen = 0, mpos = 0;
  void *fh = nullptr;                                 // from g_file_open (game VFS handle)
  char name[NAME_LEN] = {0};                          // kept for diagnostics (file streams)
  bool open_mem(const unsigned char *p, unsigned n) {
    if (!p || n == 0) return false;
    mem = true; mp = p; mlen = n; mpos = 0; return true;
  }
  bool open_file(const char *n) {
    if (!n || !g_file_open) return false;
    fh = g_file_open(n);
    if (!fh) return false;
    mem = false; snprintf(name, sizeof name, "%s", n); return true;
  }
  void close() { if (!mem && fh) { if (g_file_close) g_file_close(fh); fh = nullptr; } }
  int read(void *dst, unsigned n) {
    if (mem) { unsigned a = mlen - mpos; if (n > a) n = a; memcpy(dst, mp + mpos, n); mpos += n; return (int)n; }
    return g_file_read ? g_file_read(dst, (int)n, fh) : 0;
  }
  bool seek_set(unsigned pos) {
    if (mem) { if (pos > mlen) return false; mpos = pos; return true; }
    // SoundFileSeek returns !FileSeek (0 on success, non-zero on failure; standard fseek/FMOD convention).
    return g_file_seek ? g_file_seek(fh, (int)pos, 0) == 0 : false;
  }
  unsigned tell() {
    if (mem) return mpos;
    return g_file_tell ? (unsigned)g_file_tell(fh) : 0u;
  }
};

// ---- WAV (PCM + 4-bit IMA/DVI ADPCM) ---------------------------------------
struct WavInfo { unsigned rate = 0, channels = 0, bits = 0, format = 0, block_align = 0, samples_per_block = 0;
                 unsigned data_off = 0, data_len = 0; };

enum { MAX_IMA_BLOCK = 16384 };

static const int kImaIndexTable[16] = {
  -1, -1, -1, -1, 2, 4, 6, 8,
  -1, -1, -1, -1, 2, 4, 6, 8
};

static const int kImaStepTable[89] = {
      7,     8,     9,    10,    11,    12,    13,    14,    16,    17,
     19,    21,    23,    25,    28,    31,    34,    37,    41,    45,
     50,    55,    60,    66,    73,    80,    88,    97,   107,   118,
    130,   143,   157,   173,   190,   209,   230,   253,   279,   307,
    337,   371,   408,   449,   494,   544,   598,   658,   724,   796,
    876,   963,  1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
   2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,
   5894,  6484,  7132,  7845,  8630,  9493, 10442, 11487, 12635, 13899,
  15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

int iclamp(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

short ima_decode_nibble(unsigned char nib, int &pred, int &idx) {
  int step = kImaStepTable[idx];
  int diff = step >> 3;
  if (nib & 1) diff += step >> 2;
  if (nib & 2) diff += step >> 1;
  if (nib & 4) diff += step;
  if (nib & 8) pred -= diff; else pred += diff;
  pred = iclamp(pred, -32768, 32767);
  idx = iclamp(idx + kImaIndexTable[nib & 15], 0, 88);
  return (short)pred;
}

unsigned rd_u32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }
unsigned rd_u16(const unsigned char *p) { return p[0] | p[1] << 8; }

bool wav_probe(Reader &r, WavInfo &w) {
  unsigned char h[12];
  if (r.read(h, 12) != 12 || memcmp(h, "RIFF", 4) != 0 || memcmp(h + 8, "WAVE", 4) != 0) return false;
  w = WavInfo();
  bool have_fmt = false, have_data = false;
  for (int guard = 0; guard < 64 && !have_data; guard++) {
    unsigned char ch[8];
    if (r.read(ch, 8) != 8) return false;
    unsigned size = rd_u32(ch + 4), pos = r.tell();
    if (memcmp(ch, "fmt ", 4) == 0) {
      unsigned char f[40]; unsigned want = size < 40 ? size : 40;
      if (want < 16 || r.read(f, want) != (int)want) return false;
      w.format = rd_u16(f); w.channels = rd_u16(f + 2); w.rate = rd_u32(f + 4);
      w.block_align = rd_u16(f + 12); w.bits = rd_u16(f + 14);
      if (w.channels < 1 || w.channels > 2 || w.rate < 4000 || w.rate > 192000) return false;
      if (w.format == 1) {
        if (w.bits != 8 && w.bits != 16 && w.bits != 24 && w.bits != 32) return false;
        if (w.block_align != w.channels * w.bits / 8) return false;
      } else if (w.format == 3) {
        if (w.bits != 32 || w.block_align != w.channels * 4) return false;
      } else if (w.format == 0x0011) {
        if (w.bits != 4 || w.block_align < 4 * w.channels || w.block_align > MAX_IMA_BLOCK) return false;
        if (want >= 20 && rd_u16(f + 16) >= 2) w.samples_per_block = rd_u16(f + 18);
      } else {
        return false;
      }
      have_fmt = true;
    } else if (memcmp(ch, "data", 4) == 0) {
      if (!have_fmt) return false;
      w.data_off = pos; w.data_len = size; have_data = true; break;
    }
    if (size & 1) size++;
    if (!r.seek_set(pos + size)) return false;
  }
  return have_fmt && have_data;
}

// Convert one wav frame block (block_align bytes at b) to 1-2 interleaved s16 in out.
void wav_frame_to_s16(const unsigned char *b, const WavInfo &w, short *out) {
  unsigned bytes = w.bits / 8;
  for (unsigned c = 0; c < w.channels; c++, b += bytes) {
    int s;
    if (w.format == 3) { float f; memcpy(&f, b, 4); f *= 32767.0f;
                         s = std::isnan(f) ? 0 : f > 32767 ? 32767 : f < -32768 ? -32768 : (int)f; }
    else if (w.bits == 8) s = ((int)*b - 128) * 256 ;                       // unsigned
    else if (w.bits == 16) { short v; memcpy(&v, b, 2); s = v; }
    else if (w.bits == 24) { s = (int)(b[0] | b[1] << 8 | b[2] << 16);    // sign-extend
                             if (s & 0x800000) s -= 0x1000000;
                             s >>= 8; }
    else { s = (int)(rd_u32(b) >> 16); if (s & 0x8000) s -= 0x10000; }    // signed PCM32
    out[c] = (short)(s < -32768 ? -32768 : s > 32767 ? 32767 : s);
  }
}

// ---- streams and voices ----------------------------------------------------
struct Stream {
  bool in_use = false, from_memory = false;
  char name[NAME_LEN] = {0};                           // file streams: reopened per voice
  const unsigned char *mem = nullptr; unsigned mem_len = 0;
  unsigned char *vorbis_file = nullptr;                // file-mode ogg: whole compressed file
  unsigned vorbis_len = 0;
  bool is_vorbis = false;
  bool is_mp3 = false; unsigned char *mp3_file = nullptr; unsigned mp3_len = 0;
  WavInfo wav;
  bool wav_valid = false;
  int loop_count = -1;                                 // FMOD default: loop forever (music)
};

struct Voice {
  bool active = false, paused = false, finished = false, src_done = false;
  Stream *st = nullptr;
  Ja2nPcmStream *pcm = nullptr;
  Reader r;                                            // per-voice reader
  WavInfo wav;
  unsigned wav_pos = 0;                                // bytes consumed in wav data chunk
  std::vector<short> ima_pcm;                          // decoded stereo frames of current IMA block
  unsigned ima_pos = 0, ima_frames = 0;
  stb_vorbis *vor = nullptr;                           // per-voice vorbis decoder
  drmp3 mp3{}; bool mp3_open = false;
  int loops_left = -1;
  int volume = 255, pan = 128;                         // FMOD ranges
  unsigned src_rate = 44100, src_ch = 2;
  unsigned step = 1u << 16;                            // 16.16 output frames per source frame
  short ring[RING_FRAMES * 2];                         // interleaved source frames
  unsigned head = 0, tail = 0, frac = 0;               // ring position; frac = 16.16 remainder
};

Stream g_streams[MAX_STREAMS];
Voice g_voices[MAX_VOICES];
SDL_mutex *g_lock = nullptr;
std::atomic<int> g_active_voices{0};
std::atomic<bool> g_blip_active{false};
// Device lifecycle code takes this before the mixer lock. The callback only takes g_lock.
std::mutex g_device_mtx;
SDL_AudioDeviceID g_dev = 0;
bool g_audio_subsys_owned = false;
bool g_audio_subsys_refcounted = false;
Uint32 g_audio_subsys_init_tick = 0;
bool g_audio_subsys_init_recorded = false;
bool g_auto_dummy = false;
bool g_reopen_fail_logged = false;
bool g_silent_clock_active = false;
Uint32 g_silent_pump_tick = 0;
int g_out_rate = 44100, g_buf_ms = 100, g_last_err = 0;
int g_requested_rate = 0;
std::atomic<bool> g_mute_unfocused_cfg{false};
std::atomic<bool> g_focus_muted{false};
bool g_inited = false, g_tried_init = false;
unsigned g_blip_pos = 0, g_blip_len = 0; // CO-10 lockout tone mixed onto active device

void set_err(int e) { g_last_err = e; }
void lock() { if (g_lock) SDL_LockMutex(g_lock); }
void unlock() { if (g_lock) SDL_UnlockMutex(g_lock); }

unsigned ring_count(const Voice &v) { return v.tail - v.head; }
unsigned ring_free(const Voice &v) { return RING_FRAMES - ring_count(v); }

// Equal-power pan curve like FMOD: centre (128) keeps both sides loud and EXACTLY equal,
// hard left/right mute one side. 16.16 gains; filled on first use (before the audio callback).
int g_pan_l[256], g_pan_r[256];
bool g_pan_tab_ready = false;
void pan_table_init() {
  if (g_pan_tab_ready) return;
  for (int p = 0; p <= 255; p++) {
    double t = p <= 128 ? p / 128.0 : 1.0 + (p - 128) / 127.0; // two halves so 128 hits pi/4
    double a = t * (3.14159265358979323846 / 4.0);
    g_pan_l[p] = (int)(cos(a) * 65536.0 + 0.5);
    g_pan_r[p] = (int)(sin(a) * 65536.0 + 0.5);
  }
  g_pan_tab_ready = true;
}

void ring_push(Voice &v, const short *src, unsigned frames) {
  for (unsigned f = 0; f < frames; f++) {
    unsigned idx = (v.tail & (RING_FRAMES - 1)) * 2;
    v.ring[idx] = src[f * 2]; v.ring[idx + 1] = src[f * 2 + 1];
    v.tail++;
  }
}

// Decode up to `frames` source frames into stage (stereo interleaved; mono input is duplicated).
// Returns frames produced; a PCM push-stream can temporarily run out of frames.
unsigned voice_decode(Voice &v, short *stage, unsigned frames) {
  if (v.pcm) {
    auto &queue = v.pcm->bytes;
    const WavInfo &w = v.wav;
    frames = std::min<size_t>(frames, queue.size() / w.block_align);
    for (unsigned f = 0; f < frames; ++f) {
      uint8_t bytes[4];
      for (unsigned b = 0; b < w.block_align; ++b) {
        bytes[b] = queue.front();
        queue.pop_front();
      }
      wav_frame_to_s16(bytes, w, stage + f * 2);
      if (w.channels == 1) stage[f * 2 + 1] = stage[f * 2];
    }
    return frames;
  }
  if (v.st->is_mp3) {
    if (!v.mp3_open) return 0;
    if (v.src_ch == 1) {
      short tmp[CHUNK_FRAMES];
      unsigned n = (unsigned)drmp3_read_pcm_frames_s16(&v.mp3, frames, tmp);
      for (unsigned i = 0; i < n; ++i) stage[i * 2] = stage[i * 2 + 1] = tmp[i];
      return n;
    }
    return (unsigned)drmp3_read_pcm_frames_s16(&v.mp3, frames, stage);
  }
  if (v.st->is_vorbis) {
    if (!v.vor) return 0;
    int n;
    if (v.src_ch == 1) {
      short tmp[CHUNK_FRAMES];
      n = stb_vorbis_get_samples_short_interleaved(v.vor, 1, tmp, (int)frames);
      for (int i = 0; i < n; i++) { stage[i * 2] = tmp[i]; stage[i * 2 + 1] = tmp[i]; }
    } else {
      n = stb_vorbis_get_samples_short_interleaved(v.vor, 2, stage, (int)frames * 2);
    }
    return n > 0 ? (unsigned)n : 0;
  }
  const WavInfo &w = v.wav;
  if (w.data_len == 0) return 0;
  if (w.format == 0x0011) {
    unsigned char blk[MAX_IMA_BLOCK];
    unsigned got = 0;
    while (got < frames) {
      if (v.ima_pos < v.ima_frames) {
        unsigned take = std::min(frames - got, v.ima_frames - v.ima_pos);
        memcpy(stage + got * 2, &v.ima_pcm[v.ima_pos * 2], (size_t)take * 2 * sizeof(short));
        v.ima_pos += take;
        got += take;
        continue;
      }
      if (v.wav_pos >= w.data_len) break;
      unsigned want_bytes = std::min(w.block_align, w.data_len - v.wav_pos);
      if (want_bytes < 4 * w.channels || want_bytes > MAX_IMA_BLOCK) { v.wav_pos = w.data_len; break; }
      int n = v.r.read(blk, want_bytes);
      if (n < (int)(4 * w.channels)) { v.wav_pos = w.data_len; break; }
      v.wav_pos += (unsigned)n;
      v.ima_pcm.clear();
      v.ima_pcm.reserve(w.channels == 1 ? 2u + 4u * (n - 4) : 2u + 16u * ((n - 8) / 8));
      if (w.channels == 1) {
        int pred = (int)(short)rd_u16(blk);
        int idx = iclamp((int)blk[2], 0, 88);
        v.ima_pcm.push_back((short)pred); v.ima_pcm.push_back((short)pred);
        for (int i = 4; i < n; i++) {
          unsigned char b = blk[i];
          short s0 = ima_decode_nibble(b & 0x0F, pred, idx);
          v.ima_pcm.push_back(s0); v.ima_pcm.push_back(s0);
          short s1 = ima_decode_nibble((b >> 4) & 0x0F, pred, idx);
          v.ima_pcm.push_back(s1); v.ima_pcm.push_back(s1);
        }
      } else {
        int predL = (int)(short)rd_u16(blk), idxL = iclamp((int)blk[2], 0, 88);
        int predR = (int)(short)rd_u16(blk + 4), idxR = iclamp((int)blk[6], 0, 88);
        v.ima_pcm.push_back((short)predL); v.ima_pcm.push_back((short)predR);
        for (int i = 8; i + 8 <= n; i += 8) {
          short sL[8], sR[8];
          for (int j = 0; j < 4; j++) {
            unsigned char bL = blk[i + j], bR = blk[i + 4 + j];
            sL[j * 2]     = ima_decode_nibble(bL & 0x0F, predL, idxL);
            sL[j * 2 + 1] = ima_decode_nibble((bL >> 4) & 0x0F, predL, idxL);
            sR[j * 2]     = ima_decode_nibble(bR & 0x0F, predR, idxR);
            sR[j * 2 + 1] = ima_decode_nibble((bR >> 4) & 0x0F, predR, idxR);
          }
          for (int k = 0; k < 8; k++) {
            v.ima_pcm.push_back(sL[k]); v.ima_pcm.push_back(sR[k]);
          }
        }
      }
      unsigned block_frames = (unsigned)(v.ima_pcm.size() / 2);
      if (w.samples_per_block > 0 && (unsigned)n == w.block_align && block_frames > w.samples_per_block)
        block_frames = w.samples_per_block;
      v.ima_pos = 0;
      v.ima_frames = block_frames;
    }
    return got;
  }
  if (v.wav_pos >= w.data_len) return 0;
  unsigned left = (w.data_len - v.wav_pos) / w.block_align;
  if (frames > left) frames = left;
  unsigned char bytes[CHUNK_FRAMES * 8];               // block_align <= 8
  unsigned got = 0;
  while (got < frames) {
    unsigned want = frames - got;
    int n = v.r.read(bytes, want * w.block_align);
    if (n <= 0) break;
    v.wav_pos += (unsigned)n;
    n /= (int)w.block_align;
    for (int i = 0; i < n; i++) {
      unsigned f = (got + (unsigned)i) * 2;
      wav_frame_to_s16(bytes + (unsigned)i * w.block_align, w, stage + f);
      if (w.channels == 1) stage[f + 1] = stage[f]; // mono: same sample on both channels
    }
    got += (unsigned)n;
    if (n < (int)want) break;
  }
  return got;
}

bool voice_rewind(Voice &v) {
  if (v.st->is_mp3) return v.mp3_open && drmp3_seek_to_pcm_frame(&v.mp3, 0) != DRMP3_FALSE;
  if (v.st->is_vorbis) return v.vor && stb_vorbis_seek_frame(v.vor, 0) != 0;
  v.wav_pos = 0; v.ima_pos = 0; v.ima_frames = 0;
  return v.r.seek_set(v.wav.data_off);
}

bool voice_open_source(Voice &v) {
  Stream &s = *v.st;
  if (s.from_memory) {
    if (!v.r.open_mem(s.mem, s.mem_len)) return false;
  } else if (s.is_vorbis) {
    if (!v.r.open_mem(s.vorbis_file, s.vorbis_len)) return false;
  } else if (s.is_mp3) {
    if (!v.r.open_mem(s.mp3_file, s.mp3_len)) return false;
  } else if (!v.r.open_file(s.name)) {
    return false;
  }
  if (s.is_mp3) {
    if (!drmp3_init_memory(&v.mp3, v.r.mp, v.r.mlen, nullptr)) { set_err(10); return false; }
    v.mp3_open = true;
    if (v.mp3.channels < 1 || v.mp3.channels > 2 || v.mp3.sampleRate < 4000 || v.mp3.sampleRate > 192000) {
      set_err(10); return false;
    }
    v.src_rate = v.mp3.sampleRate; v.src_ch = v.mp3.channels;
  } else if (s.is_vorbis) {
    int err = 0;
    v.vor = stb_vorbis_open_memory(v.r.mp, (int)v.r.mlen, &err, nullptr);
    if (!v.vor) { set_err(10); return false; }
    ja2n_vorbis_info inf = stb_vorbis_get_info(v.vor);
    if (inf.channels < 1 || inf.channels > 2 || inf.sample_rate < 4000 || inf.sample_rate > 192000) {
      stb_vorbis_close(v.vor); v.vor = nullptr; set_err(10); return false;
    }
    v.src_rate = inf.sample_rate; v.src_ch = (unsigned)inf.channels;
  } else {
    if (s.wav_valid) v.wav = s.wav;
    else if (!wav_probe(v.r, v.wav)) { set_err(10); return false; }
    if (!v.r.seek_set(v.wav.data_off)) return false;
    v.wav_pos = 0; v.ima_pos = 0; v.ima_frames = 0; v.ima_pcm.clear();
    v.src_rate = v.wav.rate; v.src_ch = v.wav.channels;
  }
  v.head = v.tail = v.frac = 0;
  v.step = (unsigned)(((uint64_t)v.src_rate << 16) / (unsigned)g_out_rate);
  if (!v.step) v.step = 1;
  return true;
}

void voice_close_source(Voice &v) {
  if (v.mp3_open) { drmp3_uninit(&v.mp3); v.mp3_open = false; }
  if (v.vor) { stb_vorbis_close(v.vor); v.vor = nullptr; }
  v.ima_pcm.clear(); v.ima_pos = 0; v.ima_frames = 0; v.wav_pos = 0;
  v.r.close();
  v.r = Reader();
}

void reset_all() {
  for (auto &v : g_voices) { voice_close_source(v); v = Voice(); }
  g_active_voices.store(0, std::memory_order_release);
  g_blip_active.store(false, std::memory_order_release);
  for (auto &s : g_streams) { delete[] s.vorbis_file; delete[] s.mp3_file; s = Stream(); }
  g_blip_pos = g_blip_len = 0;
}

// Main-thread decode refill for one voice (called under the lock).
void voice_pump(Voice &v) {
  if (!v.active || v.finished || v.paused || v.src_done || v.pcm) return;
  short stage[CHUNK_FRAMES * 2];
  bool rewound = false;
  while (ring_free(v) >= CHUNK_FRAMES / 2) {
    unsigned n = voice_decode(v, stage, std::min<unsigned>(CHUNK_FRAMES, ring_free(v)));
    if (n == 0) {
      if (!rewound && v.loops_left != 0) {
        if (v.loops_left > 0) v.loops_left--;
        if (voice_rewind(v)) { rewound = true; continue; }
      }
      v.src_done = true;                               // decoder exhausted the final pass
      break;
    }
    rewound = false;
    ring_push(v, stage, n);
  }
}

// Mix `frames` stereo s16 frames; used by the device callback and the test hook.
int mix_frames(short *out, int frames) {
  if (frames <= 0 || frames > MIX_MAX_FRAMES) return 0;
  int32_t acc[MIX_MAX_FRAMES * 2];
  int contributors = 0;
  memset(out, 0, (size_t)frames * 2 * sizeof(short));
  if (!g_active_voices.load(std::memory_order_acquire) &&
      !g_blip_active.load(std::memory_order_acquire)) return 0;
  memset(acc, 0, (size_t)frames * 2 * sizeof(int32_t));
  lock();
  pan_table_init();
  for (int vi = 0; vi < MAX_VOICES; vi++) {
    Voice &v = g_voices[vi];
    if (!v.active || v.paused || v.finished) continue;
    // vol/255 * pan curve, 16.16, so (sample*gain)>>16 stays in the s32 range
    int gl = (int)((int64_t)v.volume * g_pan_l[v.pan] / 255);
    int gr = (int)((int64_t)v.volume * g_pan_r[v.pan] / 255);
    unsigned pos = v.frac; bool mixed_any = false;
    for (int i = 0; i < frames; i++) {
      if (v.pcm && (pos >> 16) >= ring_count(v)) {
        // Continue through the PCM queue even when a callback spans several ring refills.
        pos -= ring_count(v) << 16;
        v.head = v.tail;
        short stage[CHUNK_FRAMES * 2];
        ring_push(v, stage, voice_decode(v, stage, CHUNK_FRAMES));
      }
      if ((pos >> 16) >= ring_count(v)) break;         // starved: silence for the rest
      unsigned idx = ((v.head + (pos >> 16)) & (RING_FRAMES - 1)) * 2;
      int l = v.ring[idx], rr = v.ring[idx + 1];
      if (v.src_ch == 1) rr = l;
      acc[i * 2] += (int32_t)((int64_t)l * gl >> 16);
      acc[i * 2 + 1] += (int32_t)((int64_t)rr * gr >> 16);
      pos += v.step; mixed_any = true;
    }
    const unsigned advance = pos >> 16, available = ring_count(v);
    v.head += std::min(advance, available);
    if (v.pcm && advance > available && v.pcm->bytes.size() >= v.wav.block_align)
      v.frac = pos - (available << 16);
    else
      v.frac = advance > available ? 0 : pos & 0xffff;
    if (v.src_done && ring_count(v) == 0) v.finished = true; // drained: EOS for IsPlaying
    if (mixed_any) contributors++;
  }
  if (g_blip_pos < g_blip_len && g_out_rate > 0) {
    unsigned n = std::min((unsigned)frames, g_blip_len - g_blip_pos);
    for (unsigned i = 0; i < n; i++) {
      unsigned pos = g_blip_pos + i;
      int env = (int)(1800ull * (g_blip_len - pos) / g_blip_len);
      int32_t s = (((pos * 660ull * 2ull / (unsigned)g_out_rate) & 1ull) ? env : -env);
      acc[i * 2] += s;
      acc[i * 2 + 1] += s;
    }
    g_blip_pos += n;
    if (g_blip_pos >= g_blip_len) g_blip_active.store(false, std::memory_order_release);
  } else if (g_blip_pos >= g_blip_len) g_blip_active.store(false, std::memory_order_release);
  unlock();
  for (int i = 0; i < frames * 2; i++) {
    int32_t s = acc[i];
    out[i] = (short)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
  }
  if (g_mute_unfocused_cfg.load(std::memory_order_relaxed) &&
      g_focus_muted.load(std::memory_order_relaxed))
    memset(out, 0, (size_t)frames * 2 * sizeof(short));
  return contributors;
}

void SDLCALL audio_callback(void *, Uint8 *stream, int len) {
  if (len > 0) mix_frames((short *)stream, len / 4);
}

int find_stream_slot() {
  for (int i = 0; i < MAX_STREAMS; i++) if (!g_streams[i].in_use) return i;
  return -1;
}

bool parse_bool_flag(const char *v, bool *out) {
  if (!v || !*v) return false;
  if (!strcmp(v, "1") || !SDL_strcasecmp(v, "on") ||
      !SDL_strcasecmp(v, "true") || !SDL_strcasecmp(v, "yes")) {
    *out = true;
    return true;
  }
  if (!strcmp(v, "0") || !SDL_strcasecmp(v, "off") ||
      !SDL_strcasecmp(v, "false") || !SDL_strcasecmp(v, "no")) {
    *out = false;
    return true;
  }
  return false;
}

bool env_flag(const char *name) {
  bool enabled = false;
  return parse_bool_flag(getenv(name), &enabled) && enabled;
}

bool is_dummy_driver(const char *driver) {
  return driver && !SDL_strcasecmp(driver, "dummy");
}

void mark_audio_subsys_init() {
  SDL_FlushEvent(SDL_AUDIODEVICEADDED);
  g_audio_subsys_init_tick = SDL_GetTicks();
  g_audio_subsys_init_recorded = true;
}

bool init_audio_subsystem() {
  if (!g_audio_subsys_owned) {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return false;
    g_audio_subsys_owned = true;
    g_audio_subsys_refcounted = true;
  }
  // SDL_InitSubSystem can only take a reference if another caller still owns one
  // after SDL_AudioQuit. In that case the driver must be initialized directly.
  return SDL_GetCurrentAudioDriver() || SDL_AudioInit(nullptr) == 0;
}

void release_audio_subsystem() {
  if (!g_audio_subsys_owned) return;
  if (g_audio_subsys_refcounted) SDL_QuitSubSystem(SDL_INIT_AUDIO);
  else SDL_AudioQuit();
  g_audio_subsys_owned = false;
  g_audio_subsys_refcounted = false;
}

void close_playback_device() {
  g_silent_clock_active = false;
  if (!g_dev) return;
  SDL_PauseAudioDevice(g_dev, 1);
  SDL_CloseAudioDevice(g_dev);
  g_dev = 0;
}

SDL_AudioDeviceID open_playback_device(SDL_AudioSpec &got, bool auto_dummy = false) {
  SDL_AudioSpec want{};
  want.freq = g_requested_rate;
  want.format = AUDIO_S16SYS;
  want.channels = 2;
  const uint64_t samples = (uint64_t)want.freq * (unsigned)g_buf_ms / 1000u;
  want.samples = auto_dummy ? 2048 : (Uint16)std::max<uint64_t>(256, std::min<uint64_t>(4096, samples));
  want.callback = audio_callback;
  return SDL_OpenAudioDevice(nullptr, 0, &want, &got, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
}

SDL_AudioDeviceID open_dummy_device(SDL_AudioSpec &got) {
  release_audio_subsystem();
  if (SDL_AudioInit("dummy") != 0) return 0;
  g_audio_subsys_owned = true;
  g_audio_subsys_refcounted = false;
  g_auto_dummy = true;
  return open_playback_device(got, true);
}

void start_playback_device(SDL_AudioDeviceID dev, int new_rate) {
  g_reopen_fail_logged = false;
  g_silent_clock_active = false;
  lock();
  g_dev = dev;
  const int old_rate = g_out_rate;
  if (new_rate > 0 && new_rate != old_rate) {
    if (old_rate > 0 && g_blip_pos < g_blip_len) {
      g_blip_pos = (unsigned)((uint64_t)g_blip_pos * new_rate / old_rate);
      g_blip_len = (unsigned)((uint64_t)g_blip_len * new_rate / old_rate);
      if (g_blip_pos >= g_blip_len) g_blip_active.store(false, std::memory_order_release);
    }
    g_out_rate = new_rate;
    for (Voice &v : g_voices) {
      if (v.active)
        v.step = std::max(1u, (unsigned)(((uint64_t)v.src_rate << 16) / (unsigned)g_out_rate));
    }
  }
  unlock();
  SDL_PauseAudioDevice(dev, 0);
}

} // namespace

// ---- FSOUND_* implementation (plain C++ linkage: include/fmod.h has no extern "C") ----

signed char FSOUND_SetOutput(int) { return 1; }
signed char FSOUND_SetBufferSize(int len_ms) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (len_ms > 0) g_buf_ms = len_ms;
  return 1;
}
int FSOUND_GetDriver(void) { return 0; }
const char *FSOUND_GetDriverName(int) { return "SDL2 audio"; }
signed char FSOUND_GetDriverCaps(int, unsigned int *caps) { if (caps) *caps = 0; return 1; }

signed char FSOUND_Init(int mixrate, int maxchannels, unsigned int) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  g_reopen_fail_logged = false;
  (void)maxchannels;
  g_silent_clock_active = false;
  close_playback_device();
  const bool reset = g_lock != nullptr;
  if (!g_lock) g_lock = SDL_CreateMutex();
  g_requested_rate = mixrate > 0 ? mixrate : 44100;
  lock();
  if (reset) reset_all();
  g_out_rate = g_requested_rate;
  unlock();
  bool mute_cfg = false;
  if (parse_bool_flag(getenv("JA2N_MUTE_UNFOCUSED"), &mute_cfg))
    g_mute_unfocused_cfg.store(mute_cfg, std::memory_order_relaxed);
  const char *why = "disabled (JA2N_AUDIO_NODEVICE)";
  if (!env_flag("JA2N_AUDIO_NODEVICE")) {
    SDL_AudioSpec got{};
    SDL_AudioDeviceID dev = 0;
    const bool ready = init_audio_subsystem();
    const bool dummy = is_dummy_driver(SDL_GetCurrentAudioDriver());
    const bool explicit_dummy = is_dummy_driver(SDL_getenv("SDL_AUDIODRIVER"));
    g_auto_dummy = dummy && !explicit_dummy;
    if (ready) dev = open_playback_device(got, g_auto_dummy);
    if (!dev && !dummy && !explicit_dummy) dev = open_dummy_device(got);
    mark_audio_subsys_init();
    if (dev) start_playback_device(dev, got.freq);
    else why = SDL_GetError();
  }
  if (!g_dev) {
    fprintf(stderr, "[ja2n] audio: no device (%s); sound disabled, game continues\n", why);
    set_err(12);
  } else {
    fprintf(stderr, "[ja2n] audio: %d Hz, buffer %d ms\n", g_out_rate, g_buf_ms);
  }
  g_inited = true; g_tried_init = true;
  return 1; // like the stub: no device is not fatal, the game runs with sound disabled
}

void FSOUND_Close(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  g_reopen_fail_logged = false;
  g_silent_clock_active = false;
  close_playback_device();
  lock(); reset_all(); unlock();
  release_audio_subsystem();
  g_auto_dummy = false;
  g_audio_subsys_init_tick = 0;
  g_audio_subsys_init_recorded = false;
  g_inited = false;
}

int FSOUND_GetError(void) { return g_last_err; }
int FSOUND_GetOutputRate(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  return g_out_rate;
}
void *FSOUND_GetOutputHandle(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  return g_dev ? (void *)(uintptr_t)1 : nullptr;
}

void FSOUND_File_SetCallbacks(FSOUND_OPENCALLBACK o, FSOUND_CLOSECALLBACK c, FSOUND_READCALLBACK r,
                              FSOUND_SEEKCALLBACK s, FSOUND_TELLCALLBACK t) {
  g_file_open = o; g_file_close = c; g_file_read = r; g_file_seek = s; g_file_tell = t;
}

signed char FSOUND_IsPlaying(int channel) {
  if (channel < 0 || channel >= MAX_VOICES ||
      !g_active_voices.load(std::memory_order_acquire)) return 0;
  lock(); bool p = g_voices[channel].active && !g_voices[channel].finished; unlock();
  return p ? 1 : 0;
}

Ja2nPcmStream *ja2n_audio_pcm_open(unsigned long rate, int channels, int bits) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (!g_inited || !g_lock || rate < 4000 || rate > 192000 ||
      channels < 1 || channels > 2 || (bits != 8 && bits != 16)) return nullptr;
  auto *stream = new Ja2nPcmStream;
  lock();
  for (int i = MAX_VOICES - 1; i >= 0; --i) {
    Voice &v = g_voices[i];
    if (v.active) continue;
    stream->channel = i;
    v.pcm = stream;
    v.wav.format = 1;
    v.wav.channels = v.src_ch = channels;
    v.wav.bits = bits;
    v.wav.block_align = channels * (bits / 8);
    v.src_rate = rate;
    v.step = std::max(1u, (unsigned)(((uint64_t)rate << 16) / g_out_rate));
    v.active = true;
    g_active_voices.fetch_add(1, std::memory_order_release);
    unlock();
    return stream;
  }
  unlock();
  delete stream;
  return nullptr;
}

void ja2n_audio_pcm_push(Ja2nPcmStream *stream, const unsigned char *pcm, size_t len) {
  if (!stream || !pcm || !len) return;
  lock();
  const std::unique_ptr<SDL_mutex, decltype(&SDL_UnlockMutex)> guard(g_lock, SDL_UnlockMutex);
  const Voice &v = g_voices[stream->channel];
  if (v.pcm != stream) return;

  const size_t frame_bytes = v.wav.block_align;
  constexpr size_t max_bytes = 4 * 1024 * 1024;
  const size_t cap = max_bytes - max_bytes % frame_bytes;
  auto &queue = stream->bytes;
  const size_t room = cap - queue.size();
  if (len > room) {
    // Drop whole frames across the queued and incoming bytes.
    const size_t excess = len - room;
    const size_t drop = excess + (frame_bytes - excess % frame_bytes) % frame_bytes;
    const size_t from_queue = std::min(drop, queue.size());
    queue.erase(queue.begin(), queue.begin() + from_queue);
    pcm += drop - from_queue;
    len -= drop - from_queue;
  }
  queue.insert(queue.end(), pcm, pcm + len);
}

bool ja2n_audio_pcm_playing(Ja2nPcmStream *stream) {
  if (!stream) return false;
  lock();
  const Voice &v = g_voices[stream->channel];
  const bool playing = v.pcm == stream &&
                       (ring_count(v) || stream->bytes.size() >= v.wav.block_align);
  unlock();
  return playing;
}

void ja2n_audio_pcm_close(Ja2nPcmStream *stream) {
  if (!stream) return;
  lock();
  Voice &v = g_voices[stream->channel];
  if (v.pcm == stream) { v = Voice(); g_active_voices.fetch_sub(1, std::memory_order_release); }
  unlock();
  delete stream;
}

signed char FSOUND_SetVolume(int channel, int vol) {
  if (channel < 0 || channel >= MAX_VOICES) return 0;
  if (vol < 0) vol = 0;
  if (vol > 255) vol = 255;
  lock(); g_voices[channel].volume = vol; unlock();
  return 1;
}

int FSOUND_GetVolume(int channel) {
  if (channel < 0 || channel >= MAX_VOICES) return 0;
  lock(); int v = g_voices[channel].volume; unlock();
  return v;
}

signed char FSOUND_SetPan(int channel, int pan) {
  if (channel < 0 || channel >= MAX_VOICES) return 0;
  if (pan < 0) pan = 0;
  if (pan > 255) pan = 255;
  lock(); g_voices[channel].pan = pan; unlock();
  return 1;
}

signed char FSOUND_SetPaused(int channel, signed char paused) {
  if (channel < 0 || channel >= MAX_VOICES) return 0;
  lock(); g_voices[channel].paused = paused != 0; unlock();
  return 1;
}

signed char FSOUND_Stream_SetBufferSize(int ms) { return FSOUND_SetBufferSize(ms); }

static bool mp3_probe_memory(const unsigned char *p, unsigned n, unsigned *rate, unsigned *ch) {
  if (!p || n < 4) return false;
  drmp3 m{};
  if (!drmp3_init_memory(&m, p, n, nullptr)) return false;
  bool valid = m.channels >= 1 && m.channels <= 2 && m.sampleRate >= 4000 && m.sampleRate <= 192000;
  drmp3_int16 tmp[64];
  drmp3_uint64 got = valid ? drmp3_read_pcm_frames_s16(&m, 32, tmp) : 0;
  if (got) { if (rate) *rate = m.sampleRate; if (ch) *ch = m.channels; }
  drmp3_uninit(&m);
  return got > 0;
}

FSOUND_STREAM *FSOUND_Stream_Open(const char *name_or_data, unsigned int mode, int offset, int length) {
  int slot = find_stream_slot();
  if (slot < 0) { set_err(14); return nullptr; }
  Stream &s = g_streams[slot];
  s = Stream(); s.in_use = true;

  if (mode & FSOUND_LOADMEMORY) {
    const unsigned char *p = (const unsigned char *)name_or_data;
    if (p && offset > 0) p += offset;
    unsigned n = (unsigned)(length > 0 ? length : 0);
    if (!p || n == 0) { s.in_use = false; set_err(8); return nullptr; }
    // probe: must parse as wav or vorbis so SoundStartStream's open check is meaningful
    Reader t;
    if (!t.open_mem(p, n)) { s.in_use = false; set_err(8); return nullptr; }
    WavInfo wi;
    bool ok = wav_probe(t, wi);
    bool ogg = !ok && n >= 4 && memcmp(p, "OggS", 4) == 0;
    bool mp3 = !ok && !ogg && mp3_probe_memory(p, n, nullptr, nullptr);
    if (!ok && !ogg && !mp3) { s.in_use = false; set_err(10); return nullptr; }
    s.from_memory = true; s.mem = p; s.mem_len = n; s.is_vorbis = ogg; s.is_mp3 = mp3;
    if (ok) { s.wav = wi; s.wav_valid = true; }
  } else {
    if (!name_or_data || !g_file_open) { s.in_use = false; set_err(8); return nullptr; }
    snprintf(s.name, sizeof s.name, "%s", name_or_data);
    Reader probe;
    if (!probe.open_file(s.name)) { s.in_use = false; set_err(8); return nullptr; }
    unsigned char magic[4];
    bool got4 = probe.read(magic, 4) == 4;
    if (!got4) { probe.close(); s.in_use = false; set_err(8); return nullptr; }
    if (!probe.seek_set(0)) { probe.close(); s.in_use = false; set_err(8); return nullptr; }
    if (memcmp(magic, "OggS", 4) == 0) {
      // slurp the whole compressed file once; every voice shares this copy
      Reader &full = probe;
      static const unsigned GROW = 1u << 20;
      unsigned char *buf = nullptr; unsigned cap = 0, len = 0;
      bool oom = false;
      for (;;) {
        if (len == cap) {
          unsigned ncap = cap ? cap * 2 : GROW;
          unsigned char *nb = new (std::nothrow) unsigned char[ncap];
          if (!nb) { oom = true; break; }
          if (len > 0) memcpy(nb, buf, len); delete[] buf; buf = nb; cap = ncap;
        }
        int n = full.read(buf + len, cap - len);
        if (n <= 0) break;
        len += (unsigned)n;
        if (len > MAX_VORBIS_BYTES) { oom = true; break; }
      }
      full.close();
      int err = 0;
      stb_vorbis *t = (!oom && len) ? stb_vorbis_open_memory(buf, (int)len, &err, nullptr) : nullptr;
      if (!t) {
        delete[] buf; s.in_use = false; set_err(oom ? 14 : 10); return nullptr;
      }
      ja2n_vorbis_info inf = stb_vorbis_get_info(t);
      stb_vorbis_close(t);
      if (inf.channels < 1 || inf.channels > 2) { delete[] buf; s.in_use = false; set_err(10); return nullptr; }
      s.is_vorbis = true; s.vorbis_file = buf; s.vorbis_len = len;
    }
    else {
      s.wav_valid = wav_probe(probe, s.wav);
      size_t namelen = strlen(s.name);
      const char *ext = namelen >= 4 ? s.name + namelen - 4 : "";
      bool mp3_name = strlen(ext) == 4 && ext[0] == '.' && (ext[1] == 'm' || ext[1] == 'M') &&
                      (ext[2] == 'p' || ext[2] == 'P') && ext[3] == '3';
      if (!s.wav_valid && (mp3_name || memcmp(magic, "ID3", 3) == 0 ||
                           (magic[0] == 0xff && (magic[1] & 0xe0) == 0xe0))) {
        if (!probe.seek_set(0)) { probe.close(); s.in_use = false; set_err(8); return nullptr; }
        const unsigned grow = 1u << 20;
        unsigned char *buf = nullptr; unsigned cap = 0, len = 0;
        bool oom = false;
        for (;;) {
          if (len == cap) {
            unsigned ncap = cap ? cap * 2 : grow;
            unsigned char *nb = new (std::nothrow) unsigned char[ncap];
            if (!nb) { oom = true; break; }
            if (len) memcpy(nb, buf, len);
            delete[] buf; buf = nb; cap = ncap;
          }
          int nread = probe.read(buf + len, cap - len);
          if (nread <= 0) break;
          len += (unsigned)nread;
          if (len > MAX_VORBIS_BYTES) { oom = true; break; }
        }
        probe.close();
        if (oom || !mp3_probe_memory(buf, len, nullptr, nullptr)) {
          delete[] buf; s.in_use = false; set_err(oom ? 14 : 10); return nullptr;
        }
        s.is_mp3 = true; s.mp3_file = buf; s.mp3_len = len;
      } else probe.close();
    }
  }
  return (FSOUND_STREAM *)(uintptr_t)(slot + 1);
}

signed char FSOUND_Stream_SetLoopCount(FSOUND_STREAM *strm, int count) {
  if (!strm) return 0;
  lock();
  g_streams[(int)(uintptr_t)strm - 1].loop_count = count;
  unlock();
  return 1;
}

int FSOUND_Stream_PlayEx(int channel, FSOUND_STREAM *strm, void *, signed char paused) {
  if (!strm) return -1;
  lock();
  Stream &s = g_streams[(int)(uintptr_t)strm - 1];
  if (!s.in_use) { unlock(); return -1; }
  if (channel == FSOUND_FREE) {
    channel = -1;
    for (int i = 0; i < MAX_VOICES; i++)
      if (!g_voices[i].active) { channel = i; break; }
    if (channel < 0) { set_err(14); unlock(); return -1; }
  }
  if (channel < 0 || channel >= MAX_VOICES) { unlock(); return -1; }
  Voice &v = g_voices[channel];
  if (v.pcm) { unlock(); return -1; }
  if (v.active) { voice_close_source(v); v = Voice(); g_active_voices.fetch_sub(1, std::memory_order_release); } // replace whatever was on the channel
  v.st = &s; v.loops_left = s.loop_count;
  v.volume = 255; v.pan = 128; v.paused = paused != 0;
  if (!voice_open_source(v)) { voice_close_source(v); v = Voice(); unlock(); return -1; }
  v.active = true;
  g_active_voices.fetch_add(1, std::memory_order_release);
  unlock();
  return channel;
}

signed char FSOUND_Stream_Stop(FSOUND_STREAM *strm) {
  if (!strm) return 0;
  int slot = (int)(uintptr_t)strm - 1;
  lock();
  for (auto &v : g_voices)
    if (v.st == &g_streams[slot]) { if (v.active) g_active_voices.fetch_sub(1, std::memory_order_release); voice_close_source(v); v = Voice(); }
  unlock();
  return 1;
}

signed char FSOUND_Stream_Close(FSOUND_STREAM *strm) {
  if (!strm) return 0;
  FSOUND_Stream_Stop(strm);
  lock();
  Stream &s = g_streams[(int)(uintptr_t)strm - 1];
  delete[] s.vorbis_file;
  delete[] s.mp3_file;
  s = Stream();
  unlock();
  return 1;
}

const char *FMOD_ErrorString(int err) {
  switch (err) {
    case 0: return "no error";
    case 8: return "file not found";
    case 10: return "unsupported audio format";
    case 12: return "no audio device";
    case 14: return "out of memory";
    default: return "unknown error";
  }
}

bool ja2n_audio_reopen_device(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (!g_inited || env_flag("JA2N_AUDIO_NODEVICE")) return false;
  const char *driver = SDL_GetCurrentAudioDriver();
  const bool explicit_dummy = is_dummy_driver(SDL_getenv("SDL_AUDIODRIVER"));
  SDL_AudioSpec got{};
  SDL_AudioDeviceID dev = 0;
  if (g_auto_dummy || (!driver && !explicit_dummy)) {
    close_playback_device();
    release_audio_subsystem();
    if (SDL_GetCurrentAudioDriver()) SDL_AudioQuit();
    if (init_audio_subsystem() && !is_dummy_driver(SDL_GetCurrentAudioDriver()))
      dev = open_playback_device(got);
    if (!dev) {
      dev = open_dummy_device(got);
      mark_audio_subsys_init();
      if (dev) start_playback_device(dev, got.freq);
      else if (!g_reopen_fail_logged) {
        fprintf(stderr, "[ja2n] audio: dummy reopen failed (%s)\n", SDL_GetError());
        g_reopen_fail_logged = true;
      }
      return false;
    }
    mark_audio_subsys_init();
    g_auto_dummy = false;
  } else {
    if (!driver || is_dummy_driver(driver)) return false;
    dev = open_playback_device(got);
    if (g_dev) {
      close_playback_device();
      if (!dev) dev = open_playback_device(got);
    }
  }
  if (!dev) {
    if (!g_reopen_fail_logged) {
      fprintf(stderr, "[ja2n] audio: reopen failed (%s)\n", SDL_GetError());
      g_reopen_fail_logged = true;
    }
    return false;
  }

  start_playback_device(dev, got.freq);
  fprintf(stderr, "[ja2n] audio: reopened output device (rate=%d)\n", g_out_rate);
  return true;
}

bool ja2n_audio_needs_device_probe(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (!g_inited || env_flag("JA2N_AUDIO_NODEVICE")) return false;
  if (g_auto_dummy) return true;
  return !g_dev && !is_dummy_driver(SDL_getenv("SDL_AUDIODRIVER"));
}

bool ja2n_audio_ready_for_hotplug(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  return g_inited && !env_flag("JA2N_AUDIO_NODEVICE");
}

bool ja2n_audio_in_init_grace(unsigned int now_ms) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  return g_audio_subsys_init_recorded && (Uint32)(now_ms - g_audio_subsys_init_tick) <= 1000u;
}

void ja2n_audio_set_mute_unfocused_config(bool enabled) {
  g_mute_unfocused_cfg.store(enabled, std::memory_order_relaxed);
}

bool ja2n_audio_mute_unfocused_config(void) {
  return g_mute_unfocused_cfg.load(std::memory_order_relaxed);
}

void ja2n_audio_set_focus_muted(bool muted) {
  g_focus_muted.store(muted, std::memory_order_relaxed);
}

bool ja2n_audio_is_focus_muted(void) {
  return g_focus_muted.load(std::memory_order_relaxed);
}

void ja2n_audio_pump(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (!g_tried_init) return;
  lock();
  for (int i = 0; i < MAX_VOICES; i++) voice_pump(g_voices[i]);
  unlock();
  if (g_inited && !g_dev && !env_flag("JA2N_AUDIO_NODEVICE") && g_out_rate > 0) {
    const Uint32 now = SDL_GetTicks();
    if (!g_silent_clock_active) {
      g_silent_pump_tick = now;
      g_silent_clock_active = true;
    } else {
      const Uint32 dt_ms = std::min<Uint32>(now - g_silent_pump_tick, 100u);
      const int frames = (int)std::min<uint64_t>(
          MIX_MAX_FRAMES, (uint64_t)g_out_rate * dt_ms / 1000u);
      if (frames > 0) {
        g_silent_pump_tick = now;
        short silent_buf[MIX_MAX_FRAMES * 2];
        mix_frames(silent_buf, frames);
        lock();
        for (int i = 0; i < MAX_VOICES; i++) voice_pump(g_voices[i]);
        unlock();
      }
    }
  }
}

void ja2n_audio_test_drop_device(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  close_playback_device();
}

void ja2n_audio_test_drop_driver(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  close_playback_device();
  release_audio_subsystem();
  if (SDL_GetCurrentAudioDriver()) SDL_AudioQuit();
  g_auto_dummy = false;
}

int ja2n_audio_test_mix(short *out, int frames) { return mix_frames(out, frames); }

bool ja2n_audio_play_blip(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (!g_dev || !g_lock || g_out_rate <= 0) return false;
  lock();
  if (g_blip_pos >= g_blip_len) {
    g_blip_pos = 0;
    g_blip_len = (unsigned)(g_out_rate * 70 / 1000);
    g_blip_active.store(true, std::memory_order_release);
  }
  unlock();
  return true;
}

void ja2n_audio_test_trigger_blip(void) {
  std::lock_guard<std::mutex> device_lock(g_device_mtx);
  if (!g_lock || g_out_rate <= 0) return;
  lock();
  g_blip_pos = 0;
  g_blip_len = (unsigned)(g_out_rate * 70 / 1000);
  g_blip_active.store(true, std::memory_order_release);
  unlock();
}
