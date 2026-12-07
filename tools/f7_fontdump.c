// f7_fontdump - H-14-Vis-F7 analysis tool: dump a JA2 STCI/ETRLE font as an atlas PNG
// plus a per-glyph width signature, to read the glyph order (Buka RU library fonts vs
// 1.13 SCI fonts). Own code of the JA2 native port, analysis tooling only.
//
//   f7_fontdump <font.sti> <atlas.png>
//
// Layout facts (imgfmt.h, packed): STCIHeader 64 bytes, then 256*3 palette, then
// n*16 STCISubImage headers {u32 off,u32 len,i16 ox,i16 oy,u16 h,u16 w}, then the RLE
// block. ETRLE byte: 0x80|k = skip k transparent pixels, k<0x80 = k literal pixels.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

static uint8_t *slurp(const char *p, long *n) {
  FILE *f = fopen(p, "rb");
  if (!f) { fprintf(stderr, "open %s failed\n", p); exit(1); }
  fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
  if (*n < 0) { fprintf(stderr, "bad size\n"); exit(1); }
  uint8_t *b = malloc(*n ? (size_t)*n : 1);
  if (!b || fread(b, 1, *n, f) != (size_t)*n) { fprintf(stderr, "read failed\n"); exit(1); }
  fclose(f); return b;
}
static uint32_t rd32(const uint8_t *b) { uint32_t v; memcpy(&v, b, 4); return v; }
static uint16_t rd16(const uint8_t *b) { uint16_t v; memcpy(&v, b, 2); return v; }

// 3x5 hex digit glyphs (rows top->bottom, 3 bits each, MSB = left pixel)
static const char *HEX[16] = {
    "111101101101111","010110010010111","111001111100111","111001111001111",
    "101101111001001","111100111001111","111100111101111","111001001010010",
    "111101111101111","111101111001111","111101111101101","100100111101111",
    "111100100100111","001001111101111","111100111100111","111100111100100"};

static void chunk(FILE *f, const char *type, const uint8_t *data, uint32_t n) {
  uint8_t head[8]; memcpy(head + 4, type, 4);
  head[0] = n >> 24; head[1] = n >> 16; head[2] = n >> 8; head[3] = n;
  fwrite(head, 1, 8, f);
  if (n) fwrite(data, 1, n, f);
  uint32_t c = crc32(crc32(0, Z_NULL, 0), head + 4, 4); if (n) c = crc32(c, data, n);
  uint8_t tail[4] = { c >> 24, c >> 16, c >> 8, c };
  fwrite(tail, 1, 4, f);
}
static void write_png(const char *path, const uint8_t *gray, int w, int h) {
  FILE *f = fopen(path, "wb");
  if (!f) { fprintf(stderr, "write %s failed\n", path); exit(1); }
  static const uint8_t sig[8] = { 137, 'P', 'N', 'G', 13, 10, 26, 10 };
  fwrite(sig, 1, 8, f);
  uint8_t ihdr[13] = { 0 };
  ihdr[0] = w >> 24; ihdr[1] = w >> 16; ihdr[2] = w >> 8; ihdr[3] = w;
  ihdr[4] = h >> 24; ihdr[5] = h >> 16; ihdr[6] = h >> 8; ihdr[7] = h;
  ihdr[8] = 8; ihdr[9] = 0;  // 8-bit grayscale
  chunk(f, "IHDR", ihdr, 13);
  size_t raw = (size_t)(w + 1) * h;
  uint8_t *rows = malloc(raw ? raw : 1);
  if (!rows) { fprintf(stderr, "oom\n"); exit(1); }
  for (int y = 0; y < h; ++y) {
    rows[(size_t)y * (w + 1)] = 0;
    memcpy(rows + (size_t)y * (w + 1) + 1, gray + (size_t)y * w, w);
  }
  uLongf zlen = compressBound(raw);
  uint8_t *z = malloc(zlen ? zlen : 1);
  if (!z) { fprintf(stderr, "oom\n"); exit(1); }
  if (compress2(z, &zlen, rows, raw, 9) != Z_OK) { fprintf(stderr, "deflate failed\n"); exit(1); }
  chunk(f, "IDAT", z, (uint32_t)zlen);
  chunk(f, "IEND", NULL, 0);
  fclose(f); free(rows); free(z);
}
#define SCALE 3
static void put_px(uint8_t *img, int W, int H, int x, int y, uint8_t v) {
  for (int dy = 0; dy < SCALE; ++dy)
    for (int dx = 0; dx < SCALE; ++dx) {
      int px = x * SCALE + dx, py = y * SCALE + dy;
      if (px >= 0 && px < W && py >= 0 && py < H) img[(size_t)py * W + px] = v;
    }
}
static void put_digit(uint8_t *img, int W, int H, int x, int y, char hex) {
  int d = hex >= 'a' ? hex - 'a' + 10 : hex - '0';
  for (int r = 0; r < 5; ++r)
    for (int c = 0; c < 3; ++c)
      if (HEX[d][r * 3 + c] == '1') put_px(img, W, H, x + c, y + r, 0);
}

int main(int argc, char **argv) {
  if (argc != 3) { fprintf(stderr, "usage: %s <font.sti> <atlas.png>\n", argv[0]); return 2; }
  long n; uint8_t *b = slurp(argv[1], &n);
  if (n < 64 || memcmp(b, "STCI", 4)) { fprintf(stderr, "not STCI\n"); return 1; }
  uint32_t flags = rd32(b + 16);
  uint16_t nsub = rd16(b + 28);
  if (!(flags & 0x8) || !(flags & 0x20)) { fprintf(stderr, "not indexed ETRLE (flags=%x)\n", flags); return 1; }
  const uint8_t *sub = b + 64 + 256 * 3;
  const uint8_t *rle = sub + (size_t)nsub * 16;
  if ((size_t)(rle - b) > (size_t)n) { fprintf(stderr, "truncated subimage table\n"); return 1; }
  printf("%s: %u glyphs\n", argv[1], nsub);
  for (int row = 0; row < (nsub + 15) / 16; ++row) {
    printf("%3d:", row * 16);
    for (int c = 0; c < 16 && row * 16 + c < nsub; ++c) {
      const uint8_t *s = sub + (size_t)(row * 16 + c) * 16;
      printf(" %2dx%2d", rd16(s + 14), rd16(s + 12));  // width x height
    }
    printf("\n");
  }
  int maxw = 0, maxh = 0;
  for (int i = 0; i < nsub; ++i) {
    int w = rd16(sub + (size_t)i * 16 + 14), h = rd16(sub + (size_t)i * 16 + 12);  // STCISubImage: width@14, height@12
    if (w > maxw) maxw = w;
    if (h > maxh) maxh = h;
  }
  if (maxw <= 0 || maxh <= 0 || maxw > 512 || maxh > 512) { fprintf(stderr, "implausible glyph dims %dx%d\n", maxw, maxh); return 1; }
  int cw = maxw + 4, ch = maxh + 3 + 5, cols = 16, rows = (nsub + 15) / 16;
  long WL = (long)cols * cw * SCALE, HL = (long)rows * ch * SCALE;
  if (WL > (1L << 22) || HL > (1L << 22)) { fprintf(stderr, "atlas too large\n"); return 1; }
  int W = (int)WL, H = (int)HL;
  uint8_t *img = malloc((size_t)W * H);
  if (!img) { fprintf(stderr, "oom\n"); return 1; }
  memset(img, 255, (size_t)W * H);
  for (int r = 0; r <= rows; ++r)
    for (int x = 0; x < W; ++x) put_px(img, W, H, x, r * ch - 1, 200);
  for (int c = 0; c <= cols; ++c)
    for (int y = 0; y < H; ++y) put_px(img, W, H, c * cw - 1, y, 200);
  for (int i = 0; i < nsub; ++i) {
    const uint8_t *s = sub + (size_t)i * 16;
    uint32_t off = rd32(s), len = rd32(s + 4);
    int gw = rd16(s + 14), gh = rd16(s + 12); (void)gh;
    size_t rle_len = (size_t)(b + n - rle);
    if (gw <= 0 || off > rle_len || len > rle_len - off) continue;  // truncated/zero-width record: skip (decode would OOB or hang)
    int cx = (i % cols) * cw, cy = (i / cols) * ch + 5;  // glyph area below the label row
    char lab[3] = { "0123456789abcdef"[(i >> 4) & 15], "0123456789abcdef"[i & 15], 0 };
    put_digit(img, W, H, cx, (i / cols) * ch, lab[0]);
    put_digit(img, W, H, cx + 4, (i / cols) * ch, lab[1]);
    const uint8_t *p = rle + off;
    const uint8_t *end = p + len;
    long x = 0, y = 0;  // long: crafted skip/EOL chains cannot overflow the decode position
    while (p < end) {
      uint8_t op = *p++;
      int k = op & 0x7F;
      if (k == 0) { x = 0; ++y; continue; }  // ETRLE end-of-line op: rows advance ONLY here (empty scanlines = consecutive EOLs)
      if (op & 0x80) { x += k; }
      else {
        for (int j = 0; j < k && p < end; ++j, ++p)
          if (*p && x + j + cx >= 0 && x + j + cx < W && y + cy >= 0 && y + cy < H)
            put_px(img, W, H, (int)(cx + x + j), (int)(cy + y), 0);
        x += k;
      }
    }
  }
  write_png(argv[2], img, W, H);
  printf("atlas %dx%d -> %s\n", W, H, argv[2]);
  free(b); free(img);
  return 0;
}
