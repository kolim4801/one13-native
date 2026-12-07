// smk_test.cpp - native Smacker player (src/platform/ja2_smk.cpp, D-043) exercised against a
// synthetic SMK built byte-by-byte here. No game data needed (a committed .smk file would fail
// scripts/check-release.sh anyway). The vector targets exactly what the vendored libsmacker
// accepts: global null huffman trees for MMAP/MCLR/FULL plus a single-leaf TYPE tree that emits
// solid 4x4 blocks (type 3, run length 1, color index 3) consuming zero data bits, a per-frame
// palette record and one uncompressed 8-bit mono 22050 Hz audio track on frame 0.
#include "ja2_smk.h"
#include "smack.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>
#include <vector>

static int g_fails = 0;
#define CHECK(cond)                                                                                \
  do {                                                                                             \
    if (!(cond)) {                                                                                 \
      printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                                       \
      g_fails++;                                                                                   \
    }                                                                                              \
  } while (0)

// ---- little-endian byte helpers -------------------------------------------------------------
static void put_u16(std::vector<unsigned char> &v, unsigned x) {
  v.push_back((unsigned char)x);
  v.push_back((unsigned char)(x >> 8));
}
static void put_u32(std::vector<unsigned char> &v, unsigned long x) {
  for (int i = 0; i < 4; i++) v.push_back((unsigned char)(x >> (8 * i)));
}

// ---- LSB-first bit writer (libsmacker reads bit 0 of each byte first) ------------------------
struct BitWriter {
  std::vector<unsigned char> bytes;
  int bit = 0; // 0..7, next bit position in bytes.back()
  void w1(int v) {
    if (bit == 0) bytes.push_back(0);
    if (v) bytes.back() |= (unsigned char)(1 << bit);
    bit = (bit + 1) & 7;
  }
  void w8(unsigned v) { // little-endian bit assembly, like smk_bs_read_8
    for (int i = 0; i < 8; i++) w1((v >> i) & 1);
  }
  void flush() { bit = 0; } // partially filled byte stays as-is
};

// ---- the synthetic SMK ----------------------------------------------------------------------
static const unsigned SMK_W = 8, SMK_H = 8, SMK_FRAMES = 2;
// palette entry 3 is the solid-block color: 6-bit 21 expands to 0x55 via libsmacker's palmap
static const unsigned PAL_6BIT = 21, PAL_8BIT = 0x55;

// frame 0 entry 3 = (21,21,21) white-ish; frame 1 entry 3 = (21,0,0) red
static void append_palette_record(std::vector<unsigned char> &f, unsigned r, unsigned g,
                                  unsigned b) {
  f.push_back(4); // size = 4*4 = 16 bytes total (including this one)
  // entries 0..2 (values irrelevant to the assertions)
  for (int e = 0; e < 3; e++) { f.push_back(0); f.push_back(1); f.push_back(2); }
  // entry 3 = the solid-block color
  f.push_back(r); f.push_back(g); f.push_back(b);
  // skip 128 + 124 = 252 remaining entries (kept from the zeroed initial palette):
  // skip blocks are 0x80|count-1, so max 0xFF skips 128 entries
  f.push_back(0xFF);
  f.push_back(0xFB);
  f.push_back(0); // pad to 16 bytes total
}

static std::vector<unsigned char> build_smk(unsigned ms_per_frame) {
  std::vector<unsigned char> out;
  out.push_back('S'); out.push_back('M'); out.push_back('K'); out.push_back('2');
  put_u32(out, SMK_W);
  put_u32(out, SMK_H);
  put_u32(out, SMK_FRAMES);
  put_u32(out, ms_per_frame); // > 0: milliseconds per frame
  put_u32(out, 0);            // flags: no ring frame
  for (int i = 0; i < 7; i++) put_u32(out, i == 0 ? 12 : 0); // max audio buffer per track
  // the huffman-tree chunk: MMAP/MCLR/FULL null trees, TYPE single-leaf tree returning 0x0303
  BitWriter t;
  t.w1(0); t.w1(0); // MMAP: no tree + end bit
  t.w1(0); t.w1(0); // MCLR
  t.w1(0); t.w1(0); // FULL
  t.w1(1);          // TYPE: tree present
  t.w1(1); t.w1(0); t.w8(0x03); t.w1(0); // low8: single leaf 0x03
  t.w1(1); t.w1(0); t.w8(0x03); t.w1(0); // hi8: single leaf 0x03
  // 3 escape-cache pairs. None of them may equal the leaf value 0x0303, or the leaf would
  // become a cache marker (smk_render_video zeroes the cache per frame -> lookup would yield 0).
  t.w8(0x01); t.w8(0x01);
  t.w8(0x02); t.w8(0x02);
  t.w8(0x04); t.w8(0x04);
  t.w1(0);          // the big tree: one leaf -> value low | hi << 8 = 0x0303
  t.w1(0);          // TYPE tree end bit
  t.flush();
  put_u32(out, t.bytes.size());
  put_u32(out, 0); // MMAP unpacked size (unused for a null tree)
  put_u32(out, 0); // MCLR
  put_u32(out, 0); // FULL
  put_u32(out, 16); // TYPE: 1 node = 1*4 + 12 header
  // audio rate records: track 0 exists, uncompressed, 8-bit, mono, 22050 Hz; tracks 1-6 absent
  for (int i = 0; i < 7; i++) put_u32(out, i == 0 ? (0x40000000u | 22050u) : 0);
  put_u32(out, 0); // dummy
  put_u32(out, 32u | 1u); // frame 0 chunk size (| keyframe bit)
  put_u32(out, 16u | 1u); // frame 1
  out.push_back(0x03);    // frame types: 0 = palette + audio track 0
  out.push_back(0x01);    //              1 = palette only
  out.insert(out.end(), t.bytes.begin(), t.bytes.end());

  // frame 0: palette (entry 3 white) + 12 bytes of raw 8-bit PCM audio
  std::vector<unsigned char> f0;
  append_palette_record(f0, PAL_6BIT, PAL_6BIT, PAL_6BIT);
  std::vector<unsigned char> aud;
  for (int i = 0; i < 12; i++) aud.push_back((unsigned char)(0x80 + i * 8));
  put_u32(f0, 4 + aud.size()); // audio record total size (including this u32)
  f0.insert(f0.end(), aud.begin(), aud.end());
  CHECK(f0.size() == 32);
  out.insert(out.end(), f0.begin(), f0.end());

  // frame 1: palette only (entry 3 red)
  std::vector<unsigned char> f1;
  append_palette_record(f1, PAL_6BIT, 0, 0);
  CHECK(f1.size() == 16);
  out.insert(out.end(), f1.begin(), f1.end());
  return out;
}

// ---- audio sink capture ---------------------------------------------------------------------
struct Captured {
  std::vector<unsigned char> pcm;
  unsigned long rate = 0;
  int channels = 0, bits = 0;
  int calls = 0;
};
static Captured g_cap;
static void capture(const unsigned char *pcm, unsigned long len, unsigned long rate, int channels,
                    int bits) {
  g_cap.pcm.assign(pcm, pcm + len);
  g_cap.rate = rate;
  g_cap.channels = channels;
  g_cap.bits = bits;
  g_cap.calls++;
}

static std::string write_temp(const std::vector<unsigned char> &bytes, const char *name) {
  const char *dir = getenv("TMPDIR");
  if (!dir || !*dir) dir = "/tmp";
  std::string path = std::string(dir) + "/" + name;
  unlink(path.c_str()); // a stale leftover may be owned by another user (shared TMPDIR on the
                        // self-hosted runner) and would make fopen(..., "wb") fail with EACCES
  FILE *f = fopen(path.c_str(), "wb");
  if (!f) { perror("fopen"); exit(2); }
  if (fwrite(bytes.data(), 1, bytes.size(), f) != bytes.size()) exit(2);
  fclose(f);
  return path;
}

static unsigned short exp565(unsigned r8, unsigned g8, unsigned b8) {
  return (unsigned short)(((r8 >> 3) << 11) | ((g8 >> 2) << 5) | (b8 >> 3));
}
static unsigned short exp555(unsigned r8, unsigned g8, unsigned b8) {
  return (unsigned short)(((r8 >> 3) << 10) | ((g8 >> 3) << 5) | (b8 >> 3));
}
static unsigned count_pixels(const std::vector<unsigned short> &buf, unsigned short v) {
  unsigned n = 0;
  for (unsigned short p : buf)
    if (p == v) n++;
  return n;
}

int main() {
  const unsigned short white565 = exp565(PAL_8BIT, PAL_8BIT, PAL_8BIT);
  const unsigned short red565 = exp565(PAL_8BIT, 0, 0);
  const unsigned short white555 = exp555(PAL_8BIT, PAL_8BIT, PAL_8BIT);

  const std::string path = write_temp(build_smk(40), "ja2n_smk_test.smk"); // 40 ms per frame
  ja2n_smk_set_audio_sink(capture);

  // open + header fields
  Smack *sm = SmackOpen(path.c_str(), SMACKTRACKS, SMACKAUTOEXTRA);
  CHECK(sm != nullptr);
  if (!sm) { printf("%d fails\n", g_fails); return g_fails ? 1 : 0; }
  CHECK(sm->Width == SMK_W);
  CHECK(sm->Height == SMK_H);
  CHECK(sm->Frames == SMK_FRAMES);
  CHECK(sm->MSPerFrame == 40);
  CHECK(sm->FrameNum == 0);

  // RGB565 blit of frame 0: all 64 pixels are the white-ish solid color. DoFrame also arms the
  // pacing clock and delivers the frame-0 audio with it (both start on first touch, not at open)
  std::vector<unsigned short> buf(SMK_W * SMK_H, 0xDEAD);
  SmackBufferOpen(nullptr, SMACKAUTOBLIT, SMK_W, SMK_H, 0, 0);
  SmackToBuffer(sm, 0, 0, SMK_W * 2, SMK_W, SMK_H, buf.data(), SMACKBUFFER565);
  CHECK(SmackDoFrame(sm) == 0);
  CHECK(count_pixels(buf, white565) == SMK_W * SMK_H);

  // frame-0 audio chunk was fed with that first frame (12 PCM bytes, 22050 Hz mono 8-bit)
  CHECK(g_cap.calls == 1);
  CHECK(g_cap.pcm.size() == 12);
  CHECK(g_cap.pcm[0] == 0x80 && g_cap.pcm[11] == 0xD8);
  CHECK(g_cap.rate == 22050);
  CHECK(g_cap.channels == 1);
  CHECK(g_cap.bits == 8);

  // pacing: not time for the next frame right away, but after > 40 ms it is
  CHECK(SmackWait(sm) == 1);
  usleep(60000);
  CHECK(SmackWait(sm) == 0);

  // advance to frame 1 (no audio record -> no new sink call) and blit red
  SmackNextFrame(sm);
  CHECK(sm->FrameNum == 1);
  CHECK(g_cap.calls == 1);
  std::fill(buf.begin(), buf.end(), 0xDEAD);
  SmackToBuffer(sm, 0, 0, SMK_W * 2, SMK_W, SMK_H, buf.data(), SMACKBUFFER565);
  SmackDoFrame(sm);
  CHECK(count_pixels(buf, red565) == SMK_W * SMK_H);

  // end of file: FrameNum stays on the last frame, Wait reports due
  SmackNextFrame(sm);
  CHECK(sm->FrameNum == 1);
  CHECK(SmackWait(sm) == 0);

  // loop back: Goto frame 0 is a keyframe -> white again + frame-0 audio replays
  CHECK(SmackGoto(sm, 0) == 1);
  CHECK(sm->FrameNum == 0);
  CHECK(g_cap.calls == 2);
  std::fill(buf.begin(), buf.end(), 0xDEAD);
  SmackToBuffer(sm, 0, 0, SMK_W * 2, SMK_W, SMK_H, buf.data(), SMACKBUFFER565);
  SmackDoFrame(sm);
  CHECK(count_pixels(buf, white565) == SMK_W * SMK_H);
  SmackClose(sm);

  // RGB555 conversion
  g_cap = Captured();
  sm = SmackOpen(path.c_str(), SMACKTRACKS, SMACKAUTOEXTRA);
  CHECK(sm != nullptr);
  SmackToBuffer(sm, 0, 0, SMK_W * 2, SMK_W, SMK_H, buf.data(), SMACKBUFFER555);
  SmackDoFrame(sm);
  CHECK(count_pixels(buf, white555) == SMK_W * SMK_H);
  SmackClose(sm);

  // blit offset + byte pitch: 12x12 target, left=2 top=1, pitch=24 bytes
  g_cap = Captured();
  sm = SmackOpen(path.c_str(), SMACKTRACKS, SMACKAUTOEXTRA);
  CHECK(sm != nullptr);
  {
    std::vector<unsigned char> raw(12 * 24, 0xEE);
    SmackToBuffer(sm, 2, 1, 24, 12, 12, raw.data(), SMACKBUFFER565);
    SmackDoFrame(sm);
    unsigned short *px = (unsigned short *)raw.data();
    CHECK(px[1 * 12 + 2] == white565);   // first video pixel at (2,1)
    CHECK(px[1 * 12 + 9] == white565);   // last in that video row (2+7)
    CHECK(px[8 * 12 + 9] == white565);   // bottom-right video pixel (2+7, 1+7)
    CHECK(px[0 * 12 + 0] == 0xEEEE);     // untouched outside the video window
    CHECK(px[9 * 12 + 2] == 0xEEEE);
    // every touched pixel is white, nothing else changed 0xEE pattern
    unsigned touched = 0;
    for (int y = 1; y <= 8; y++)
      for (int x = 2; x <= 9; x++)
        if (px[y * 12 + x] == white565) touched++;
    CHECK(touched == SMK_W * SMK_H);
  }
  SmackClose(sm);

  // corrupt input is rejected cleanly
  {
    std::vector<unsigned char> junk = {'n', 'o', 't', ' ', 'a', ' ', 's', 'm', 'k'};
    const std::string jpath = write_temp(junk, "ja2n_smk_test_junk.smk");
    Smack *bad = SmackOpen(jpath.c_str(), SMACKTRACKS, SMACKAUTOEXTRA);
    CHECK(bad == nullptr);
    unlink(jpath.c_str());
  }

  unlink(path.c_str()); // never leak temp files: a leftover would break the next run under a
                        // different user in a shared TMPDIR (e.g. root locally, CI user in CI)
  ja2n_smk_set_audio_sink(nullptr);
  printf(g_fails ? "smk_test: %d FAILURES\n" : "smk_test: all checks passed\n", g_fails);
  return g_fails ? 1 : 0;
}
