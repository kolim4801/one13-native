// sound_test.cpp - unit tests for the native SDL2 audio backend (H-15 / D-041).
// Runs fully deterministic without an audio device (JA2N_AUDIO_NODEVICE=1, set below before
// anything touches SDL): decoding is driven by ja2n_audio_pump(), mixing by
// ja2n_audio_test_mix(), both on the calling thread.
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <climits>
#include <string>
#include <vector>
#include <SDL.h>
#include "fmod.h"
#include "ja2_sdl_audio.h"
#define DR_MP3_NO_STDIO
#include "dr_mp3.h"

struct Ja2nPcmStream;
Ja2nPcmStream *ja2n_audio_pcm_open(unsigned long rate, int channels, int bits);
void ja2n_audio_pcm_push(Ja2nPcmStream *stream, const unsigned char *pcm, size_t len);
bool ja2n_audio_pcm_playing(Ja2nPcmStream *stream);
void ja2n_audio_pcm_close(Ja2nPcmStream *stream);

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

static int g_fail = 0;
#define CHECK(cond, msg) do { if (!(cond)) { \
  printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, msg); g_fail++; return; } } while (0)
#define CHECKEQ(a, b, msg) do { if (!((a) == (b))) { \
  printf("FAIL %s:%d: %s (%lld vs %lld)\n", __FILE__, __LINE__, msg, (long long)(a), (long long)(b)); \
  g_fail++; return; } } while (0)

// ---- helpers ----------------------------------------------------------------
static void put_u32(std::vector<unsigned char> &v, uint32_t x) {
  v.push_back(x & 0xff); v.push_back(x >> 8 & 0xff); v.push_back(x >> 16 & 0xff); v.push_back(x >> 24 & 0xff);
}
static void put_u16(std::vector<unsigned char> &v, uint32_t x) {
  v.push_back(x & 0xff); v.push_back(x >> 8 & 0xff);
}
static void put_str(std::vector<unsigned char> &v, const char *s) { v.insert(v.end(), s, s + strlen(s)); }

static int ima_iclamp(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

static unsigned char ima_encode_nibble(int target, int &pred, int &idx) {
  static const int kIdx[16] = {-1,-1,-1,-1,2,4,6,8,-1,-1,-1,-1,2,4,6,8};
  static const int kStep[89] = {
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
  int step = kStep[idx];
  int delta = target - pred;
  unsigned char nib = 0;
  if (delta < 0) { nib = 8; delta = -delta; }
  int diff = step >> 3;
  if (delta >= step) { nib |= 4; delta -= step; diff += step; }
  if (delta >= (step >> 1)) { nib |= 2; delta -= step >> 1; diff += step >> 1; }
  if (delta >= (step >> 2)) { nib |= 1; diff += step >> 2; }
  pred = ima_iclamp((nib & 8) ? pred - diff : pred + diff, -32768, 32767);
  idx = ima_iclamp(idx + kIdx[nib & 15], 0, 88);
  return nib;
}

// Build an in-memory 4-bit IMA ADPCM WAV matching JA2 Speech.slf chunks (20-byte fmt + fact + data).
// `samples` holds `frames * ch` interleaved PCM inputs; frames are padded cleanly into full blocks.
static std::vector<unsigned char> make_ima_adpcm_wav(unsigned rate, unsigned ch, unsigned block_align,
                                                     const std::vector<int> &samples, bool add_fact = true) {
  unsigned frames_per_block = 1 + ((block_align - 4 * ch) * 2) / ch;
  unsigned total_frames = (unsigned)(samples.size() / ch);
  unsigned nblocks = (total_frames + frames_per_block - 1) / frames_per_block;
  if (nblocks == 0) nblocks = 1;
  std::vector<unsigned char> data;
  data.reserve(nblocks * block_align);
  for (unsigned b = 0; b < nblocks; b++) {
    unsigned base = b * frames_per_block;
    auto smp = [&](unsigned f, unsigned c) -> int {
      unsigned fi = base + f;
      return fi < total_frames ? samples[(size_t)fi * ch + c] : 0;
    };
    if (ch == 1) {
      int pred = ima_iclamp(smp(0, 0), -32768, 32767), idx = 20;
      put_u16(data, (uint16_t)(int16_t)pred);
      data.push_back((unsigned char)idx); data.push_back(0);
      for (unsigned f = 1; f < frames_per_block; f += 2) {
        unsigned char n0 = ima_encode_nibble(smp(f, 0), pred, idx);
        unsigned char n1 = (f + 1 < frames_per_block) ? ima_encode_nibble(smp(f + 1, 0), pred, idx) : 0;
        data.push_back((unsigned char)(n0 | (n1 << 4)));
      }
    } else {
      int predL = ima_iclamp(smp(0, 0), -32768, 32767), idxL = 20;
      int predR = ima_iclamp(smp(0, 1), -32768, 32767), idxR = 20;
      put_u16(data, (uint16_t)(int16_t)predL); data.push_back((unsigned char)idxL); data.push_back(0);
      put_u16(data, (uint16_t)(int16_t)predR); data.push_back((unsigned char)idxR); data.push_back(0);
      for (unsigned f = 1; f < frames_per_block; f += 8) {
        unsigned char wL[4] = {}, wR[4] = {};
        for (unsigned j = 0; j < 4; j++) {
          unsigned k0 = f + j * 2, k1 = k0 + 1;
          unsigned char l0 = ima_encode_nibble(smp(k0, 0), predL, idxL);
          unsigned char l1 = ima_encode_nibble(smp(k1, 0), predL, idxL);
          unsigned char r0 = ima_encode_nibble(smp(k0, 1), predR, idxR);
          unsigned char r1 = ima_encode_nibble(smp(k1, 1), predR, idxR);
          wL[j] = (unsigned char)(l0 | (l1 << 4));
          wR[j] = (unsigned char)(r0 | (r1 << 4));
        }
        data.insert(data.end(), wL, wL + 4);
        data.insert(data.end(), wR, wR + 4);
      }
    }
  }
  unsigned fact_bytes = add_fact ? 12u : 0u;
  unsigned riff_len = 4 + 28 + fact_bytes + 8 + (unsigned)data.size();
  std::vector<unsigned char> v;
  put_str(v, "RIFF"); put_u32(v, riff_len); put_str(v, "WAVE");
  put_str(v, "fmt "); put_u32(v, 20); put_u16(v, 0x0011); put_u16(v, ch);
  put_u32(v, rate); put_u32(v, rate * block_align / frames_per_block);
  put_u16(v, block_align); put_u16(v, 4); put_u16(v, 2); put_u16(v, frames_per_block);
  if (add_fact) { put_str(v, "fact"); put_u32(v, 4); put_u32(v, nblocks * frames_per_block); }
  put_str(v, "data"); put_u32(v, (unsigned)data.size());
  v.insert(v.end(), data.begin(), data.end());
  return v;
}

// Build an in-memory PCM wav. bits: 8/16/24/32 int, or 33 for 32-bit float.
static std::vector<unsigned char> make_wav(unsigned rate, unsigned ch, unsigned bits,
                                           const std::vector<int> &samples) {
  std::vector<unsigned char> v;
  unsigned bytes = bits / 8;
  unsigned data_len = (unsigned)samples.size() * (unsigned)sizeof(short) * 0 // placeholder, real below
                      + (unsigned)samples.size() * ch * bytes;
  put_str(v, "RIFF"); put_u32(v, 36 + data_len); put_str(v, "WAVE");
  put_str(v, "fmt "); put_u32(v, 16); put_u16(v, bits == 33 ? 3 : 1); put_u16(v, ch);
  put_u32(v, rate); put_u32(v, rate * ch * bytes); put_u16(v, ch * bytes); put_u16(v, bits == 33 ? 32 : bits);
  put_str(v, "data"); put_u32(v, data_len);
  for (int s : samples) for (unsigned c = 0; c < ch; c++) {
    if (bits == 8) v.push_back((unsigned char)((s >> 8) + 128));
    else if (bits == 16) put_u16(v, (uint32_t)(int16_t)s);
    else if (bits == 24) { uint32_t x = (uint32_t)s << 8; v.push_back(x & 0xff); v.push_back(x >> 8 & 0xff); v.push_back(x >> 16 & 0xff); }
    else if (bits == 32) put_u32(v, (uint32_t)s << 16);
    else if (bits == 33) { float f = (float)s; uint32_t x; memcpy(&x, &f, 4); put_u32(v, x); }
  }
  return v;
}

// Drive one voice until it finishes; returns mixed output and the number of output frames.
static std::vector<short> run_voice_to_end(int channel, int max_frames = 1 << 20) {
  std::vector<short> out;
  short buf[512];                                      // 256 stereo frames
  int guard = 0;
  while (FSOUND_IsPlaying(channel) && (int)out.size() / 2 < max_frames) {
    ja2n_audio_pump();
    ja2n_audio_test_mix(buf, 256);
    out.insert(out.end(), buf, buf + 512);
    if (++guard > 200000) break;
  }
  return out;
}

// ---- tests --------------------------------------------------------------------
static void t_open_rejects_garbage() {
  unsigned char junk[64]; memset(junk, 0xAB, sizeof junk);
  CHECK(FSOUND_Init(44100, 32, 0) == 1, "init");
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)junk, FSOUND_LOADMEMORY, 0, sizeof junk);
  CHECK(s == nullptr, "garbage memory stream must be rejected");
  FSOUND_STREAM *s2 = FSOUND_Stream_Open("SOUNDS\\no such file.wav", 0, 0, 0);
  CHECK(s2 == nullptr, "missing file stream must be rejected");
}

static void t_oneshot_plays_and_finishes() {
  std::vector<int> pcm;
  for (int i = 0; i < 4410; i++) pcm.push_back((int)(12000.0 * (i % 100) / 100.0 - 6000)); // 0.1 s saw
  auto wav = make_wav(44100, 2, 16, pcm);
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "16-bit stereo wav opens");
  CHECK(FSOUND_Stream_SetLoopCount(s, 0) == 1, "loop count 0 (one-shot)"); // speech: uiLoop==1
  int ch = FSOUND_Stream_PlayEx(4, s, nullptr, FALSE);
  CHECKEQ(ch, 4, "PlayEx returns the requested channel");
  CHECK(FSOUND_IsPlaying(4) == 1, "voice is playing");
  CHECKEQ(FSOUND_GetVolume(4), 255, "default volume 255");
  std::vector<short> out = run_voice_to_end(4);
  CHECK(FSOUND_IsPlaying(4) == 0, "one-shot finished -> IsPlaying false (EOS for soundman)");
  CHECK((int)out.size() / 2 >= 4000, "about the full duration was mixed out");
  long peak = 0;
  for (short x : out) if (x > peak) peak = x;
  CHECK(peak > 4000, "audio actually audible in the mix");
  FSOUND_Stream_Close(s);
  CHECK(FSOUND_IsPlaying(4) == 0, "close unbinds the channel");
}

static void t_volume_pan_applied_at_mix() {
  std::vector<int> pcm(4410, 20000); // constant DC-free loud level
  auto wav = make_wav(44100, 2, 16, pcm);
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "open");
  FSOUND_Stream_SetLoopCount(s, 0);
  int ch = FSOUND_Stream_PlayEx(1, s, nullptr, FALSE);

  FSOUND_SetVolume(ch, 128); FSOUND_SetPan(ch, 255); // hard right
  CHECKEQ(FSOUND_GetVolume(ch), 128, "volume round trip (soundman fade polling)");
  ja2n_audio_pump();
  short buf[256];
  ja2n_audio_test_mix(buf, 128);
  CHECK(buf[0] == 0, "panned hard right: left channel silent");
  CHECK(buf[1] > 9000 && buf[1] < 11000, "right channel at vol 128/255 (~half)");
  CHECK(FSOUND_SetVolume(ch, 0) == 1, "mute accepted");
  ja2n_audio_test_mix(buf, 128);
  CHECK(buf[0] == 0 && buf[1] == 0, "muted voice mixes silence but stays playing");
  CHECK(FSOUND_IsPlaying(ch) == 1, "muted is still playing");
  FSOUND_Stream_Stop(s); FSOUND_Stream_Close(s);
}

static void t_pause_blocks_decode_and_mix() {
  std::vector<int> pcm(22050, 5000);
  auto wav = make_wav(44100, 1, 16, pcm); // mono, 0.5 s
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "mono wav opens");
  FSOUND_Stream_SetLoopCount(s, 0);
  int ch = FSOUND_Stream_PlayEx(7, s, nullptr, TRUE); // start paused (soundman pattern)
  CHECKEQ(ch, 7, "channel");
  CHECK(FSOUND_IsPlaying(ch) == 1, "paused voice counts as playing");
  short buf[128];
  ja2n_audio_pump();
  int c = ja2n_audio_test_mix(buf, 64);
  CHECKEQ(c, 0, "paused voice contributes nothing");
  CHECK(FSOUND_SetPaused(ch, FALSE) == 1, "unpause");
  ja2n_audio_pump();
  c = ja2n_audio_test_mix(buf, 64);
  CHECK(c == 1, "unpaused voice mixes");
  CHECK(buf[0] == buf[1] && buf[1] > 2000, "mono is duplicated to both channels");
  FSOUND_Stream_Stop(s); FSOUND_Stream_Close(s);
}

static void t_loop_counts() {
  std::vector<int> pcm;
  for (int i = 0; i < 441; i++) pcm.push_back(i < 10 ? 30000 : 0); // 10 ms blip, mostly silence
  auto wav = make_wav(44100, 2, 16, pcm);
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "open");
  FSOUND_Stream_SetLoopCount(s, 2); // soundman uiLoop==3 -> 2 extra passes -> 3 total
  int ch = FSOUND_Stream_PlayEx(2, s, nullptr, FALSE);
  std::vector<short> out = run_voice_to_end(2);
  CHECK(FSOUND_IsPlaying(2) == 0, "finite loop finishes");
  int blips = 0; bool hi = false;
  for (size_t i = 1; i < out.size(); i += 2) {         // right channel: rising edges
    bool now = out[i] > 10000;
    if (now && !hi) blips++;
    hi = now;
  }
  CHECKEQ(blips, 3, "exactly 3 passes (1 + 2 loops)");
  FSOUND_Stream_Close(s);
}

static void t_default_loop_is_infinite() {
  // music path: SoundStartStream omits SetLoopCount for uiLoop==0 -> FMOD default = forever
  std::vector<int> pcm(441, 20000);
  auto wav = make_wav(44100, 2, 16, pcm);
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "open");
  int ch = FSOUND_Stream_PlayEx(3, s, nullptr, FALSE);
  for (int i = 0; i < 40; i++) { ja2n_audio_pump(); short b[1024]; ja2n_audio_test_mix(b, 512); }
  CHECK(FSOUND_IsPlaying(ch) == 1, "still playing after 40x the source length");
  FSOUND_Stream_Stop(s); FSOUND_Stream_Close(s);
}

static void t_wav_variants() {
  struct { unsigned bits; int scale; } cases[] = {{8, 1}, {24, 1}, {32, 1}, {33, 20000}};
  for (auto &cs : cases) {
    std::vector<int> pcm(2000, 20000 / (int)cs.scale);
    auto wav = make_wav(44100, 2, cs.bits, pcm);
    FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
    if (!s) { printf("FAIL wav variant bits=%u rejected\n", cs.bits); g_fail++; continue; }
    FSOUND_Stream_SetLoopCount(s, 0);
    int ch = FSOUND_Stream_PlayEx(5, s, nullptr, FALSE);
    short buf[128];
    ja2n_audio_pump();
    ja2n_audio_test_mix(buf, 64);
    if (ch < 0 || buf[0] <= 1000) { printf("FAIL wav bits=%u play/mix (ch=%d sample=%d)\n", cs.bits, ch, buf[0]); g_fail++; }
    FSOUND_Stream_Stop(s); FSOUND_Stream_Close(s);
  }
}

// A one-file "VFS" like soundman's FileOpen route: opaque handle = {buffer, position}.
namespace filevfs {
struct H { const std::vector<unsigned char> *v; unsigned pos; };
std::vector<unsigned char> *store = nullptr;
void *open(const char *name) {
  if (!store || (strcmp(name, "DATA\\s.wav") != 0 && strcmp(name, "DATA\\s.MP3") != 0)) return nullptr;
  H *h = new H; h->v = store; h->pos = 0; return h;
}
void close(void *h) { delete (H *)h; }
int read(void *dst, int n, void *h) {
  H *s = (H *)h; unsigned a = (unsigned)s->v->size() - s->pos;
  if ((unsigned)n > a) n = a; memcpy(dst, s->v->data() + s->pos, n); s->pos += n; return (int)n;
}
int seek(void *h, int pos, signed char mode) {
  H *s = (H *)h;
  long long target = pos;
  if (mode == 1) target = (long long)s->pos + pos;
  else if (mode == 2) target = (long long)s->v->size() + pos;
  if (target < 0 || (unsigned long long)target > s->v->size()) return 1; // SoundFileSeek returns !FileSeek (0=ok)
  s->pos = (unsigned)target;
  return 0;
}
int tell(void *h) { return (int)((H *)h)->pos; }
} // namespace filevfs

static void t_mp3() {
  for (unsigned channels : {1u, 2u}) {
    std::vector<unsigned char> data(417 * 2, 0);
    for (unsigned i = 0; i < 2; ++i) {
      unsigned char *p = data.data() + i * 417;
      p[0] = 0xff; p[1] = 0xfb; p[2] = 0x90; p[3] = channels == 1 ? 0xc0 : 0x00;
    }
    drmp3 decoder{};
    CHECK(drmp3_init_memory(&decoder, data.data(), data.size(), nullptr), "MP3 fixture initializes");
    CHECKEQ(decoder.channels, channels, "MP3 fixture channels");
    short samples[2304 * 2];
    drmp3_uint64 frames = drmp3_read_pcm_frames_s16(&decoder, 2304, samples);
    drmp3_uninit(&decoder);
    CHECK(frames >= 1152, "MP3 fixture decodes frames");
    FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)data.data(), FSOUND_LOADMEMORY, 0, (int)data.size());
    CHECK(s != nullptr, "memory MP3 opens");
    FSOUND_Stream_SetLoopCount(s, 0);
    CHECK(FSOUND_Stream_PlayEx(6, s, nullptr, FALSE) == 6, "memory MP3 plays");
    auto output = run_voice_to_end(6);
    CHECK(!FSOUND_IsPlaying(6) && output.size() / 2 >= 1152, "memory MP3 mixes through EOS");
    FSOUND_Stream_Close(s);
    filevfs::store = &data;
    FSOUND_File_SetCallbacks(filevfs::open, filevfs::close, filevfs::read, filevfs::seek, filevfs::tell);
    s = FSOUND_Stream_Open("DATA\\s.MP3", 0, 0, 0);
    CHECK(s != nullptr, "file MP3 opens");
    FSOUND_Stream_SetLoopCount(s, 1);
    CHECK(FSOUND_Stream_PlayEx(6, s, nullptr, FALSE) == 6, "file MP3 plays");
    output = run_voice_to_end(6);
    CHECK(!FSOUND_IsPlaying(6) && output.size() / 2 >= frames * 2, "file MP3 loops and reaches EOS");
    FSOUND_Stream_Close(s);
    filevfs::store = nullptr;
  }
  std::vector<unsigned char> junk(834, 0xab);
  junk[0] = 0xff; junk[1] = 0xfb;
  CHECK(!FSOUND_Stream_Open((const char *)junk.data(), FSOUND_LOADMEMORY, 0, (int)junk.size()), "corrupt MP3 memory rejected");
  filevfs::store = &junk;
  CHECK(!FSOUND_Stream_Open("DATA\\s.MP3", 0, 0, 0), "corrupt MP3 file rejected");
  filevfs::store = nullptr;
}

static void t_real_mp3(const char *path) {
  FILE *f = fopen(path, "rb");
  CHECK(f != nullptr, "real MP3 file opens");
  std::vector<unsigned char> data;
  unsigned char buf[4096];
  size_t n;
  while ((n = fread(buf, 1, sizeof buf, f)) != 0) data.insert(data.end(), buf, buf + n);
  bool read_ok = !ferror(f);
  fclose(f);
  CHECK(read_ok && !data.empty() && data.size() <= INT_MAX, "real MP3 file reads");
  CHECK(FSOUND_Init(44100, 32, 0), "real MP3 audio initializes");
  filevfs::store = &data;
  FSOUND_File_SetCallbacks(filevfs::open, filevfs::close, filevfs::read, filevfs::seek, filevfs::tell);
  for (int memory = 0; memory < 2; ++memory) {
    FSOUND_STREAM *s = FSOUND_Stream_Open(memory ? (const char *)data.data() : "DATA\\s.MP3",
                                          memory ? FSOUND_LOADMEMORY : 0, 0, memory ? (int)data.size() : 0);
    bool audible = false;
    if (s) {
      FSOUND_Stream_SetLoopCount(s, 0);
      int ch = FSOUND_Stream_PlayEx(6, s, nullptr, FALSE);
      for (int i = 0; ch == 6 && i < 4096 && FSOUND_IsPlaying(ch) && !audible; ++i) {
        short pcm[512];
        ja2n_audio_pump();
        ja2n_audio_test_mix(pcm, 256);
        audible = std::any_of(pcm, pcm + 512, [](short sample) { return sample != 0; });
      }
      FSOUND_Stream_Close(s);
    }
    if (!audible) { printf("FAIL real MP3 %s produces non-silent PCM\n", memory ? "memory" : "callbacks"); ++g_fail; }
  }
  filevfs::store = nullptr;
  FSOUND_Close();
}

static void t_file_callbacks_and_resampling() {
  std::vector<unsigned char> data;
  {
    std::vector<int> pcm(3000, 15000);
    data = make_wav(22050, 1, 16, pcm); // 22 kHz mono: exercises resampling to 44.1 kHz
  }
  filevfs::store = &data;
  FSOUND_File_SetCallbacks(filevfs::open, filevfs::close, filevfs::read, filevfs::seek, filevfs::tell);

  FSOUND_STREAM *s = FSOUND_Stream_Open("DATA\\s.wav", 0, 0, 0);
  if (!s) { printf("FAIL file stream via callbacks\n"); g_fail++; return; }
  FSOUND_Stream_SetLoopCount(s, 0);
  int ch = FSOUND_Stream_PlayEx(6, s, nullptr, FALSE);
  CHECK(ch >= 0, "file stream plays");
  std::vector<short> out = run_voice_to_end(6);
  CHECK(FSOUND_IsPlaying(6) == 0, "finished");
  CHECK((int)out.size() / 2 >= 5800, "22 kHz mono resampled to ~2x frames at 44.1 kHz");
  FSOUND_Stream_Close(s);
}

static void t_file_wav_with_fact_and_loop() {
  // Exercises wav_probe chunk-skip seek (0=ok from SoundFileSeek) and voice_rewind loop reset.
  std::vector<int> pcm(441, 0);
  for (int i = 0; i < 40; i++) pcm[i] = 18000;
  auto base = make_wav(22050, 2, 16, pcm);
  // Splice a 5-byte (odd, padded to 6) JUNK chunk between fmt and data to verify seeking past chunks.
  std::vector<unsigned char> with_junk;
  with_junk.insert(with_junk.end(), base.begin(), base.begin() + 36);
  put_str(with_junk, "JUNK"); put_u32(with_junk, 5);
  for (int i = 0; i < 6; i++) with_junk.push_back(0x55);
  with_junk.insert(with_junk.end(), base.begin() + 36, base.end());
  uint32_t new_riff = (uint32_t)(with_junk.size() - 8);
  with_junk[4] = new_riff & 0xff; with_junk[5] = (new_riff >> 8) & 0xff;
  with_junk[6] = (new_riff >> 16) & 0xff; with_junk[7] = (new_riff >> 24) & 0xff;

  filevfs::store = &with_junk;
  FSOUND_File_SetCallbacks(filevfs::open, filevfs::close, filevfs::read, filevfs::seek, filevfs::tell);
  FSOUND_STREAM *s = FSOUND_Stream_Open("DATA\\s.wav", 0, 0, 0);
  CHECK(s != nullptr, "file stream with JUNK chunk opens");
  FSOUND_Stream_SetLoopCount(s, 1); // 2 total passes
  int ch = FSOUND_Stream_PlayEx(8, s, nullptr, FALSE);
  CHECK(ch >= 0, "file stream with JUNK plays");
  std::vector<short> out = run_voice_to_end(8);
  CHECK(FSOUND_IsPlaying(8) == 0, "looping file stream finishes");
  int blips = 0; bool hi = false;
  for (size_t i = 0; i < out.size(); i += 2) {
    bool now = out[i] > 10000;
    if (now && !hi) blips++;
    hi = now;
  }
  CHECKEQ(blips, 2, "file stream looped exactly twice via seek_set(0=ok)");
  FSOUND_Stream_Close(s);
}

static void t_ima_adpcm_mono_memory_and_file() {
  // 22050 Hz mono IMA ADPCM with block_align=512 (1017 samples/block), matching JA2 Speech.slf.
  std::vector<int> src;
  for (int i = 0; i < 2034; i++) {
    int phase = i % 64;
    src.push_back(phase < 32 ? 16000 : -16000);
  }
  auto wav = make_ima_adpcm_wav(22050, 1, 512, src, true);

  // Memory stream
  FSOUND_STREAM *sm = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(sm != nullptr, "mono IMA ADPCM memory stream opens");
  FSOUND_Stream_SetLoopCount(sm, 0);
  int chm = FSOUND_Stream_PlayEx(9, sm, nullptr, FALSE);
  CHECK(chm >= 0, "mono IMA ADPCM memory plays");
  std::vector<short> out_m = run_voice_to_end(9);
  CHECK(FSOUND_IsPlaying(9) == 0, "mono IMA memory finishes");
  CHECK((int)out_m.size() / 2 >= 3900, "2034 @ 22050 Hz resampled to >= 3900 @ 44100 Hz");
  long peak = 0, minv = 0;
  for (size_t i = 0; i < out_m.size(); i += 2) {
    if (out_m[i] != out_m[i + 1]) { printf("FAIL mono IMA not duplicated L==R\n"); g_fail++; break; }
    if (out_m[i] > peak) peak = out_m[i];
    if (out_m[i] < minv) minv = out_m[i];
  }
  CHECK(peak > 10000 && minv < -10000, "mono IMA ADPCM decoded bidirectional waveform");
  FSOUND_Stream_Close(sm);

  // File callback stream (with loop=1 to test IMA state reset on rewind)
  filevfs::store = &wav;
  FSOUND_File_SetCallbacks(filevfs::open, filevfs::close, filevfs::read, filevfs::seek, filevfs::tell);
  FSOUND_STREAM *sf = FSOUND_Stream_Open("DATA\\s.wav", 0, 0, 0);
  CHECK(sf != nullptr, "mono IMA ADPCM file stream opens");
  FSOUND_Stream_SetLoopCount(sf, 1);
  int chf = FSOUND_Stream_PlayEx(10, sf, nullptr, FALSE);
  CHECK(chf >= 0, "mono IMA ADPCM file stream plays");
  std::vector<short> out_f = run_voice_to_end(10);
  CHECK(FSOUND_IsPlaying(10) == 0, "mono IMA file loop finishes");
  CHECK((int)out_f.size() / 2 >= 7800, "mono IMA file stream played 2 full passes");
  FSOUND_Stream_Close(sf);
}

static void t_ima_adpcm_stereo() {
  // Stereo 44100 Hz IMA ADPCM: loud positive left, loud negative right.
  std::vector<int> src;
  for (int i = 0; i < 1010; i++) {
    src.push_back(16000);
    src.push_back(-16000);
  }
  auto wav = make_ima_adpcm_wav(44100, 2, 512, src, true);
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "stereo IMA ADPCM opens");
  FSOUND_Stream_SetLoopCount(s, 0);
  int ch = FSOUND_Stream_PlayEx(11, s, nullptr, FALSE);
  CHECK(ch >= 0, "stereo IMA ADPCM plays");
  std::vector<short> out = run_voice_to_end(11);
  CHECK(FSOUND_IsPlaying(11) == 0, "stereo IMA finishes");
  long maxL = -32768, minR = 32767;
  for (size_t i = 0; i + 1 < out.size(); i += 2) {
    if (out[i] > maxL) maxL = out[i];
    if (out[i + 1] < minR) minR = out[i + 1];
  }
  CHECK(maxL > 10000 && minR < -10000, "stereo IMA decodes independent L/R channels");
  FSOUND_Stream_Close(s);
}

static void t_coop_blip() {
  ja2n_audio_test_trigger_blip();
  short buf[1024];
  int c = ja2n_audio_test_mix(buf, 512);
  CHECKEQ(c, 0, "co-op blip must not count as an active game voice");
  long peak = 0;
  for (int i = 0; i < 1024; i += 2) {
    if (buf[i] != buf[i + 1]) { printf("FAIL coop blip not stereo centered\n"); g_fail++; break; }
    if (buf[i] > peak) peak = buf[i];
  }
  CHECK(peak > 1000, "co-op blip mixes audible samples");
  // Drain well past 70 ms (@ 44100 Hz ~ 3087 frames) and verify clean return to silence.
  for (int k = 0; k < 8; k++) ja2n_audio_test_mix(buf, 512);
  c = ja2n_audio_test_mix(buf, 256);
  CHECKEQ(c, 0, "drained co-op blip reports 0 contributors");
  long tail_peak = 0;
  for (int i = 0; i < 512; i++) if (std::abs((int)buf[i]) > tail_peak) tail_peak = std::abs((int)buf[i]);
  CHECKEQ(tail_peak, 0, "drained co-op blip returns to silence");
}

static void t_focus_mute_and_reopen() {
  std::vector<int> pcm(4096, -12000);
  std::fill_n(pcm.begin(), 512, 12000);
  auto wav = make_wav(44100, 2, 16, pcm);
  FSOUND_STREAM *s = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(s != nullptr, "focus mute WAV opens");
  FSOUND_Stream_SetLoopCount(s, 0);
  int ch = FSOUND_Stream_PlayEx(4, s, nullptr, FALSE);
  CHECKEQ(ch, 4, "focus mute voice plays");
  ja2n_audio_pump();

  short buf[1024];
  ja2n_audio_set_mute_unfocused_config(true);
  ja2n_audio_set_focus_muted(true);
  int contributors = ja2n_audio_test_mix(buf, 512);
  bool silent = std::all_of(buf, buf + 1024, [](short sample) { return sample == 0; });
  ja2n_audio_set_focus_muted(false);
  ja2n_audio_test_mix(buf, 512);
  ja2n_audio_set_mute_unfocused_config(false);

  CHECK(contributors >= 1, "focus-muted voice still contributes");
  CHECK(silent, "focus-muted mix is silent");
  CHECK(std::all_of(buf, buf + 1024, [](short sample) { return sample < 0; }),
        "unmuted mix resumes at the advanced voice position");
  CHECK(FSOUND_IsPlaying(ch), "voice is playing before reopen");
  CHECK(!ja2n_audio_reopen_device(), "reopen returns false in no-device mode");
  CHECK(FSOUND_IsPlaying(ch), "reopen leaves active voice playing");
  FSOUND_Stream_Close(s);
}

static void t_mute_env_reinit_and_highrate() {
#if !defined(_WIN32)
  struct { const char *val; bool expected; } cases[] = {
    {"0", false}, {"1", true}, {"false", false}, {"true", true},
    {"off", false}, {"on", true}, {"no", false}, {"yes", true},
  };
  for (const auto &tc : cases) {
    ja2n_audio_set_mute_unfocused_config(!tc.expected);
    setenv("JA2N_MUTE_UNFOCUSED", tc.val, 1);
    FSOUND_Init(44100, 32, 0);
    CHECK(ja2n_audio_mute_unfocused_config() == tc.expected, "JA2N_MUTE_UNFOCUSED flag parses strictly");
  }
  ja2n_audio_set_mute_unfocused_config(false);
  setenv("JA2N_MUTE_UNFOCUSED", "10", 1);
  FSOUND_Init(44100, 32, 0);
  CHECK(!ja2n_audio_mute_unfocused_config(), "JA2N_MUTE_UNFOCUSED=10 ignored when false");
  ja2n_audio_set_mute_unfocused_config(true);
  FSOUND_Init(44100, 32, 0);
  CHECK(ja2n_audio_mute_unfocused_config(), "JA2N_MUTE_UNFOCUSED=10 ignored when true");
  unsetenv("JA2N_MUTE_UNFOCUSED");
#endif

  // FSOUND_Close() + FSOUND_Init() preserves focus mute state across device teardown.
  ja2n_audio_set_focus_muted(true);
  FSOUND_Close();
  FSOUND_Init(48000, 32, 0);
  CHECK(ja2n_audio_is_focus_muted(), "focus-muted state persists across Close/Init");
  ja2n_audio_set_focus_muted(false);
  ja2n_audio_set_mute_unfocused_config(false);

  // 96 kHz WAV mixed in a 4096-frame 48 kHz chunk must consume 8192 ring frames cleanly without starving.
  std::vector<int> hi_pcm(9600, 16000);
  auto hi_wav = make_wav(96000, 2, 16, hi_pcm);
  FSOUND_STREAM *hs = FSOUND_Stream_Open((const char *)hi_wav.data(), FSOUND_LOADMEMORY, 0, (int)hi_wav.size());
  CHECK(hs != nullptr, "96 kHz stereo WAV opens");
  FSOUND_Stream_SetLoopCount(hs, 0);
  int hch = FSOUND_Stream_PlayEx(3, hs, nullptr, FALSE);
  CHECKEQ(hch, 3, "96 kHz WAV plays");
  ja2n_audio_pump();
  std::vector<short> mix_buf(4096 * 2, 0);
  int contributors = ja2n_audio_test_mix(mix_buf.data(), 4096);
  CHECK(contributors >= 1, "96 kHz WAV mixes full 4096-frame chunk");
  bool all_audible = std::all_of(mix_buf.begin(), mix_buf.end(), [](short sample) { return sample > 10000; });
  CHECK(all_audible, "96 kHz WAV has zero ring-buffer starvation across 4096 frames @ 48 kHz");
  FSOUND_Stream_Close(hs);
}

static void t_audio_hotplug_lifecycle() {
#if !defined(_WIN32)
  FSOUND_Close();
  const char *driver_env = getenv("SDL_AUDIODRIVER");
  const bool had_driver = driver_env != nullptr;
  const std::string saved_driver = driver_env ? driver_env : "";
  const char *nodevice_env = getenv("JA2N_AUDIO_NODEVICE");
  const bool had_nodevice = nodevice_env != nullptr;
  const std::string saved_nodevice = nodevice_env ? nodevice_env : "";
  unsetenv("JA2N_AUDIO_NODEVICE");
  // An unavailable driver forces the backend's automatic dummy fallback on any host.
  setenv("SDL_AUDIODRIVER", "ja2n-test-unavailable", 1);
  CHECK(SDL_InitSubSystem(SDL_INIT_EVENTS) == 0, "init hotplug event queue");
  CHECK(!ja2n_audio_ready_for_hotplug(), "hotplug is not ready before FSOUND_Init");
  CHECK(!ja2n_audio_needs_device_probe(), "no device probe before FSOUND_Init");
  CHECK(!ja2n_audio_in_init_grace(SDL_GetTicks()), "no init grace before FSOUND_Init");
  SDL_Event added{};
  added.type = SDL_AUDIODEVICEADDED;
  CHECK(SDL_PushEvent(&added) == 1, "queue initial audio added event");
  CHECK(FSOUND_Init(44100, 32, 0) == 1, "init automatic dummy audio");
  CHECK(ja2n_audio_ready_for_hotplug(), "hotplug is ready after FSOUND_Init");
  CHECK(SDL_GetCurrentAudioDriver() && !strcmp(SDL_GetCurrentAudioDriver(), "dummy"),
        "unavailable driver selects automatic dummy fallback");
  CHECK(FSOUND_GetOutputHandle() != nullptr, "automatic dummy device opens");
  CHECK(ja2n_audio_needs_device_probe(), "automatic dummy fallback needs device probes");
  CHECK(!SDL_HasEvent(SDL_AUDIODEVICEADDED), "init flushes audio added events");
  CHECK(ja2n_audio_in_init_grace(SDL_GetTicks()), "automatic dummy init starts grace");
  CHECK(!ja2n_audio_in_init_grace(SDL_GetTicks() + 2000u), "init grace expires");

  CHECK(SDL_PushEvent(&added) == 1, "queue reopen audio added event");
  CHECK(!ja2n_audio_reopen_device(), "unavailable driver reopens automatic dummy fallback");
  CHECK(FSOUND_GetOutputHandle() != nullptr, "automatic dummy device reopens");
  CHECK(!SDL_HasEvent(SDL_AUDIODEVICEADDED), "reopen flushes audio added events");
  CHECK(ja2n_audio_in_init_grace(SDL_GetTicks()), "automatic dummy reopen starts grace");

  ja2n_audio_test_drop_driver();
  CHECK(SDL_GetCurrentAudioDriver() == nullptr, "test drops the audio driver");
  CHECK(FSOUND_GetOutputHandle() == nullptr, "driver loss closes the playback device");
  CHECK(ja2n_audio_needs_device_probe(), "missing driver needs device probes");
  CHECK(!ja2n_audio_reopen_device(), "missing driver reopens automatic dummy fallback");
  CHECK(SDL_GetCurrentAudioDriver() != nullptr && std::strcmp(SDL_GetCurrentAudioDriver(), "dummy") == 0,
        "missing driver recovers with dummy fallback");
  CHECK(FSOUND_GetOutputHandle() != nullptr, "dummy device opens after driver loss");
  CHECK(ja2n_audio_needs_device_probe(), "recovered dummy fallback still needs device probes");

  ja2n_audio_test_drop_device();
  CHECK(FSOUND_GetOutputHandle() == nullptr, "test drops the playback device");
  CHECK(ja2n_audio_needs_device_probe(), "dropped device needs device probes");
  const std::vector<int> samples(882, 12000); // 40 ms, mono, 22050 Hz
  const auto wav = make_wav(22050, 1, 16, samples);
  FSOUND_STREAM *stream = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(stream != nullptr, "device-less WAV stream opens");
  FSOUND_Stream_SetLoopCount(stream, 0);
  const int ch = FSOUND_Stream_PlayEx(FSOUND_FREE, stream, nullptr, FALSE);
  Ja2nPcmStream *pcm = ja2n_audio_pcm_open(22050, 1, 16);
  const std::vector<unsigned char> pcm_bytes(882 * 2, 0);
  ja2n_audio_pcm_push(pcm, pcm_bytes.data(), pcm_bytes.size());
  const bool started = ch >= 0 && FSOUND_IsPlaying(ch) && pcm && ja2n_audio_pcm_playing(pcm);
  for (int i = 0; i < 25 && (FSOUND_IsPlaying(ch) || ja2n_audio_pcm_playing(pcm)); ++i) {
    ja2n_audio_pump();
    SDL_Delay(15);
  }
  const bool stream_finished = FSOUND_IsPlaying(ch) == 0;
  const bool pcm_finished = !ja2n_audio_pcm_playing(pcm);
  FSOUND_Stream_Close(stream);
  ja2n_audio_pcm_close(pcm);
  CHECK(started, "device-less WAV and PCM both start playing");
  CHECK(stream_finished, "device-less WAV finishes without stalling");
  CHECK(pcm_finished, "device-less PCM drains without stalling");

  setenv("JA2N_AUDIO_NODEVICE", "1", 1);
  CHECK(!ja2n_audio_ready_for_hotplug(), "no-device flag disables hotplug after init");
  CHECK(!ja2n_audio_needs_device_probe(), "no-device flag disables device probes");
  FSOUND_Close();
  unsetenv("JA2N_AUDIO_NODEVICE");
  CHECK(!ja2n_audio_needs_device_probe(), "close disables device probes");
  CHECK(!ja2n_audio_ready_for_hotplug(), "close disables hotplug");
  CHECK(!ja2n_audio_in_init_grace(SDL_GetTicks()), "close clears init grace");
  setenv("SDL_AUDIODRIVER", "dummy", 1);
  CHECK(FSOUND_Init(44100, 32, 0) == 1, "init explicit dummy audio");
  CHECK(FSOUND_GetOutputHandle() != nullptr, "explicit dummy device opens");
  CHECK(!ja2n_audio_needs_device_probe(), "explicit dummy driver disables device probes");
  FSOUND_Close();
  SDL_QuitSubSystem(SDL_INIT_EVENTS);
  if (had_driver) setenv("SDL_AUDIODRIVER", saved_driver.c_str(), 1);
  else unsetenv("SDL_AUDIODRIVER");
  if (had_nodevice) setenv("JA2N_AUDIO_NODEVICE", saved_nodevice.c_str(), 1);
  else unsetenv("JA2N_AUDIO_NODEVICE");
#endif
}

static void test_pcm_channel_zero_isolation() {
#if !defined(_WIN32)
  setenv("JA2N_AUDIO_NODEVICE", "1", 1);
#endif
  CHECK(FSOUND_Init(44100, 32, 0) == 1, "init for pcm channel zero isolation");

  Ja2nPcmStream *pcm = ja2n_audio_pcm_open(22050, 1, 16);
  CHECK(pcm != nullptr, "pcm open");
  const std::vector<unsigned char> pcm_bytes(882 * 2, 50);
  ja2n_audio_pcm_push(pcm, pcm_bytes.data(), pcm_bytes.size());
  CHECK(ja2n_audio_pcm_playing(pcm), "pcm playing");

  const auto wav = make_wav(22050, 1, 16, std::vector<int>(882, 5000));
  FSOUND_STREAM *stream = FSOUND_Stream_Open((const char *)wav.data(), FSOUND_LOADMEMORY, 0, (int)wav.size());
  CHECK(stream != nullptr, "wav stream open");

  int ch = FSOUND_Stream_PlayEx(0, stream, nullptr, FALSE);
  CHECK(ch == 0, "stream plays explicitly on channel 0");
  CHECK(FSOUND_IsPlaying(0) == 1, "channel 0 is playing");
  CHECK(ja2n_audio_pcm_playing(pcm), "pcm is still playing");

  ja2n_audio_pump();
  std::vector<short> mix_buf(128, 0);
  int active_voices = ja2n_audio_test_mix(mix_buf.data(), 64);
  CHECKEQ(active_voices, 2, "two active contributing voices (PCM + channel 0)");

  FSOUND_Stream_Close(stream);
  ja2n_audio_pcm_close(pcm);
  FSOUND_Close();
}

int main() {
#if !defined(_WIN32)
  setenv("JA2N_AUDIO_NODEVICE", "1", 1); // deterministic: no SDL audio thread
#endif
  setvbuf(stdout, nullptr, _IONBF, 0);   // FAIL lines must survive a crash
  t_open_rejects_garbage();
  t_oneshot_plays_and_finishes();
  t_volume_pan_applied_at_mix();
  t_pause_blocks_decode_and_mix();
  t_loop_counts();
  t_default_loop_is_infinite();
  t_wav_variants();
  t_mp3();
  t_file_callbacks_and_resampling();
  t_file_wav_with_fact_and_loop();
  t_ima_adpcm_mono_memory_and_file();
  t_ima_adpcm_stereo();
  t_coop_blip();
  t_focus_mute_and_reopen();
  t_mute_env_reinit_and_highrate();
  t_audio_hotplug_lifecycle();
  FSOUND_Close();
  test_pcm_channel_zero_isolation();
  if (const char *path = getenv("JA2N_TEST_MP3_PATH")) t_real_mp3(path);
  if (g_fail) { printf("sound_test: %d FAILED\n", g_fail); return 1; }
  printf("sound_test: all passed\n");
  return 0;
}
