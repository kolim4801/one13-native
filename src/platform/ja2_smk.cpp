// ja2_smk.cpp - native Smacker playback (A-D6/D-043, ROADMAP phase D). Own code: implements the
// RAD-shaped surface from include/smack.h on top of the vendored libsmacker decoder
// (src/ext/libsmacker, LGPL-2.1 - see LICENSES.md). Video frames (8-bit + per-frame palette) are
// converted straight into the locked DirectDraw-style frame buffer set by SmackToBuffer
// (RGB565 or 555, byte pitch); audio chunks go through the sink installed by ja2_smk_audio.cpp
// (SDL2 backend) or the test sink. RAD semantics kept: SmackWait returns 0 when it is time to
// draw the current frame, SmackDoFrame decodes it into the buffer, SmackNextFrame advances.
#include "ja2_smk.h"
#include "smack.h"

extern "C" {
#include "smacker.h"
}

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

struct Ja2nSmk {
  smk s = nullptr;
  unsigned long cur = 0;             // frame libsmacker has decoded
  unsigned long ms_per_frame = 0;
  // first existing audio track
  bool audio = false;
  unsigned char audio_track = 0;
  unsigned long audio_rate = 0;
  int audio_channels = 1, audio_bits = 8;
  const SmkAudioBackend *audio_backend = nullptr;
  SmkAudioState *audio_state = nullptr;
  // blit target set by SmackToBuffer
  unsigned char *dst = nullptr;
  unsigned dst_left = 0, dst_top = 0, dst_pitch = 0, dst_width = 0, dst_height = 0;
  unsigned dst_fmt = SMACKBUFFER565;
  unsigned short pal_lut[256];
  unsigned char last_pal[768];
  bool pal_valid = false;
  unsigned last_fmt = 0;
  // frame pacing
  unsigned long shown_ms = 0;
  bool timer_armed = false;          // shown_ms counts from the first Wait/DoFrame touch
  bool audio_pending = false;        // frame 0 audio waits for that touch too (AV sync)
  bool done = false;                 // smk_next reported end of file
  bool failed = false;
};

void (*g_sink)(const unsigned char *, unsigned long, unsigned long, int, int) = nullptr;
const SmkAudioBackend *g_audio_backend = nullptr;

unsigned long now_ms() {
  return (unsigned long)std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

unsigned short to_565(int r, int g, int b) {
  return (unsigned short)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}

unsigned short to_555(int r, int g, int b) {
  return (unsigned short)(((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3));
}

void feed_audio(Ja2nSmk *j) {
  if (!j->audio || (!j->audio_backend && !g_sink)) return;
  const unsigned char *pcm = smk_get_audio(j->s, j->audio_track);
  unsigned long len = smk_get_audio_size(j->s, j->audio_track);
  if (pcm && len) {
    if (j->audio_backend)
      j->audio_backend->feed(j->audio_state, pcm, len, j->audio_rate, j->audio_channels, j->audio_bits);
    else
      g_sink(pcm, len, j->audio_rate, j->audio_channels, j->audio_bits);
  }
}

// Arm the pacing clock on first touch of frame 0 only: SmackOpen leaves the timer disarmed so
// open/decode latency (slow disks, loaded CI or game-loading stalls before the first frame is
// shown) does not eat into the first frame interval. SmackNextFrame/SmackGoto arm immediately —
// the game loop is Wait -> DoFrame -> NextFrame, so per-frame pacing must count from the
// advance, not from the next poll, or polling latency would accumulate and slow playback.
void arm_timer(Ja2nSmk *j) {
  if (!j->timer_armed) {
    j->shown_ms = now_ms();
    j->timer_armed = true;
    if (j->audio_pending) {
      feed_audio(j);
      j->audio_pending = false;
    }
  }
}

Ja2nSmk *J(Smack *sm) { return (Ja2nSmk *)sm->ja2n; }

} // namespace

void ja2n_smk_set_audio_sink(
    void (*sink)(const unsigned char *, unsigned long, unsigned long, int, int)) {
  g_sink = sink;
  g_audio_backend = nullptr;
}

void ja2n_smk_set_audio_backend(const SmkAudioBackend *backend) {
  g_audio_backend = backend;
  g_sink = nullptr;
}

Smack *SmackOpen(const char *filename, u32 flags, u32 extra) {
  // Note: SMACKFILEHANDLE (0x1000) overlaps SMACKTRACKS (0x7F00), so the flags cannot be told
  // apart - and they never need to be: the native build always compiles the USE_VFS branch of
  // Utils/Cinematics.cpp, which extracts the intro to a real path before SmackOpen.
  (void)flags;
  (void)extra;
  if (!filename) return nullptr;
  smk s = smk_open_file(filename, SMK_MODE_DISK);
  if (!s) {
    fprintf(stderr, "[ja2n] SmackOpen: '%s' is not a readable SMK file\n", filename);
    return nullptr;
  }
  smk_enable_video(s, 1);
  unsigned char track_mask = 0, channels[7] = {0}, bitdepth[7] = {0};
  unsigned long rate[7] = {0};
  smk_info_audio(s, &track_mask, channels, bitdepth, rate);
  Ja2nSmk *j = new Ja2nSmk();
  Smack *sm = (Smack *)calloc(1, sizeof(Smack));
  if (!sm) { delete j; smk_close(s); return nullptr; }
  sm->ja2n = j;
  j->s = s;
  j->audio_backend = g_audio_backend;
  unsigned long w = 0, h = 0, frames = 0;
  double usf = 0.0;
  smk_info_video(s, &w, &h, nullptr);
  smk_info_all(s, nullptr, &frames, &usf);
  sm->Version = 2;
  sm->Width = (u32)w;
  sm->Height = (u32)h;
  sm->Frames = (u32)frames;
  j->ms_per_frame = (unsigned long)((usf + 500.0) / 1000.0); // round microseconds to ms
  sm->MSPerFrame = (u32)j->ms_per_frame;
  sm->SmackerType = 0;
  for (int t = 0; t < 7; t++)
    if (track_mask & (1 << t)) {
      j->audio = true;
      j->audio_track = (unsigned char)t;
      smk_enable_audio(s, j->audio_track, 1);
      j->audio_rate = rate[t];
      j->audio_channels = channels[t] ? channels[t] : 1;
      j->audio_bits = bitdepth[t] ? bitdepth[t] : 8;
      break;
    }
  if (static_cast<signed char>(smk_first(s)) < 0) { // decode frame 0
    fprintf(stderr, "[ja2n] SmackOpen: '%s' frame 0 failed to decode\n", filename);
    SmackClose(sm);
    return nullptr;
  }
  j->timer_armed = false;
  j->audio_pending = true; // delivered together with the lazily armed pacing clock
  return sm;
}

void SmackClose(Smack *sm) {
  if (!sm) return;
  Ja2nSmk *j = J(sm);
  if (j) {
    if (j->audio_state) j->audio_backend->cancel(j->audio_state);
    if (j->s) smk_close(j->s);
    delete j;
  }
  free(sm);
}

bool SmackFinishAudio(Smack *sm) {
  Ja2nSmk *j = J(sm);
  return !j->audio_state || j->audio_backend->end(j->audio_state);
}

bool SmackDecodeFailed(Smack *sm) {
  return J(sm)->failed;
}

u32 SmackWait(Smack *sm) {
  if (!sm) return 0;
  Ja2nSmk *j = J(sm);
  if (j->done) return 0;
  arm_timer(j);
  return (now_ms() - j->shown_ms) >= j->ms_per_frame ? 0 : 1;
}

void SmackToBuffer(Smack *sm, u32 left, u32 top, u32 pitch, u32 width, u32 height,
                   void *buffer, u32 flags) {
  if (!sm) return;
  Ja2nSmk *j = J(sm);
  j->dst = (unsigned char *)buffer;
  j->dst_left = left;
  j->dst_top = top;
  j->dst_pitch = pitch;
  j->dst_width = width;
  j->dst_height = height;
  j->dst_fmt = flags;
}

u32 SmackDoFrame(Smack *sm) {
  if (!sm) return 0;
  Ja2nSmk *j = J(sm);
  if (!j->dst || j->failed || j->dst_left >= j->dst_width ||
      j->dst_left >= j->dst_pitch / 2 || j->dst_top >= j->dst_height) return 0;
  arm_timer(j); // the frame's interval starts when it is first shown, not when decoded
  const unsigned char *frame = smk_get_video(j->s);
  const unsigned char *pal = smk_get_palette(j->s);
  if (!frame || !pal) return 0;
  if (!j->pal_valid || j->last_fmt != j->dst_fmt || memcmp(j->last_pal, pal, 768) != 0) {
    const bool rgb565 = (j->dst_fmt == SMACKBUFFER565);
    for (unsigned i = 0; i < 256; ++i) {
      const unsigned char *rgb = pal + i * 3;
      j->pal_lut[i] = rgb565 ? to_565(rgb[0], rgb[1], rgb[2]) : to_555(rgb[0], rgb[1], rgb[2]);
    }
    memcpy(j->last_pal, pal, 768);
    j->last_fmt = j->dst_fmt;
    j->pal_valid = true;
  }
  const u32 width = std::min({sm->Width, j->dst_width - j->dst_left,
                             j->dst_pitch / 2 - j->dst_left});
  const u32 height = std::min(sm->Height, j->dst_height - j->dst_top);
  for (u32 y = 0; y < height; y++) {
    unsigned short *row =
        (unsigned short *)(j->dst + (size_t)(j->dst_top + y) * j->dst_pitch) + j->dst_left;
    const unsigned char *src = frame + (size_t)y * sm->Width;
    for (u32 x = 0; x < width; x++) row[x] = j->pal_lut[src[x]];
  }
  return 0;
}

void SmackNextFrame(Smack *sm) {
  if (!sm) return;
  Ja2nSmk *j = J(sm);
  if (j->done || j->failed) return;
  const signed char r = static_cast<signed char>(smk_next(j->s));
  if (r < 0 || r == SMK_DONE) {
    j->failed = r < 0;
    j->done = r == SMK_DONE;
    return;
  }
  unsigned long cur = 0;
  smk_info_all(j->s, &cur, nullptr, nullptr);
  j->cur = cur;
  sm->FrameNum = (u32)cur;
  j->shown_ms = now_ms(); // restart the interval for the new frame (unconditional, unlike the
  j->timer_armed = true;  // lazy frame-0 arm: loop pacing counts from the advance)
  feed_audio(j);
}

u32 SmackGoto(Smack *sm, u32 frame) {
  if (!sm || frame >= sm->Frames) return 0;
  Ja2nSmk *j = J(sm);
  if (j->failed) return 0;
  if (j->audio_state) {
    j->audio_backend->cancel(j->audio_state);
    j->audio_state = nullptr;
  }
  j->audio_pending = true;
  if (static_cast<signed char>(smk_seek_keyframe(j->s, frame)) < 0) {
    j->failed = true;
    return 0;
  }
  j->done = false;
  unsigned long cur = 0;
  smk_info_all(j->s, &cur, nullptr, nullptr);
  j->cur = cur;
  sm->FrameNum = (u32)cur;
  j->timer_armed = false;
  arm_timer(j);
  return 1;
}

void SmackUseMMX(u32) {}

u32 SmackSoundUseDirectSound(void *) { return 0; }

namespace {
SmackBuf g_dummy_buf = {0, 0};
}

SmackBuf *SmackBufferOpen(HWND, u32, u32 width, u32 height, u32, u32) {
  g_dummy_buf.Width = width;
  g_dummy_buf.Height = height;
  return &g_dummy_buf;
}

void SmackBufferClose(SmackBuf *) {}
