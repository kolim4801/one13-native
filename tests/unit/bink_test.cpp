#include "ja2_bink.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>
#include <unistd.h>

namespace {

int failures = 0;
#define CHECK(cond) do { \
  if (!(cond)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #cond); ++failures; } \
} while (0)

using Handle = std::unique_ptr<BINK, decltype(&BinkClose)>;

void reject(const unsigned char *bytes, std::size_t size) {
  const Handle memory(ja2n_bink_open_memory(bytes, size), BinkClose);
  CHECK(!memory);

  const char *dir = std::getenv("TMPDIR");
  if (!dir || !*dir) dir = "/tmp";
  std::string path = std::string(dir) + "/ja2n-bink-test-XXXXXX";
  const int fd = mkstemp(&path[0]);
  CHECK(fd >= 0);
  if (fd < 0) return;
  CHECK(!size || write(fd, bytes, size) == static_cast<ssize_t>(size));
  CHECK(close(fd) == 0);
  const Handle file(BinkOpen(path.c_str(), 0), BinkClose);
  CHECK(!file);
  CHECK(unlink(path.c_str()) == 0);
}

void render(HBINK bink, unsigned format) {
  constexpr unsigned left = 2, top = 1;
  const unsigned width = left + std::max(1u, bink->Width / 2);
  const unsigned height = top + std::max(1u, bink->Height / 2);
  const int pitch = width * 2 + 3;
  const unsigned char sentinel = 0xa5;
  std::vector<unsigned char> full(bink->Width * bink->Height * 2, sentinel);
  std::vector<unsigned char> clipped(pitch * height + 1, sentinel);
  CHECK(BinkCopyToBuffer(bink, full.data(), bink->Width * 2, bink->Height, 0, 0, format));
  for (unsigned dst_width : {width, width + 10}) {
    std::fill(clipped.begin(), clipped.end(), sentinel);
    CHECK(ja2n_bink_copy_to_buffer_clamped(bink, clipped.data(), pitch, dst_width, height,
                                         left, top, format));
    const unsigned row_bytes = 2 * (std::min(dst_width, unsigned(pitch / 2)) - left);
    for (unsigned y = 0; y < height; ++y) {
      const auto *row = clipped.data() + pitch * y;
      for (unsigned x = 0; x < unsigned(pitch); ++x) {
        const auto expected = y >= top && x >= 2 * left && x < 2 * left + row_bytes
            && x - 2 * left < 2 * bink->Width
            ? full[2 * bink->Width * (y - top) + x - 2 * left] : sentinel;
        CHECK(row[x] == expected);
      }
    }
    CHECK(clipped.back() == sentinel);
  }
}

void playback(const char *path) {
  const Handle bink(BinkOpen(path, BINKNOTHREADEDIO), BinkClose);
  CHECK(bink && bink->Width && bink->Height && bink->Frames);
  if (!bink || !bink->Width || !bink->Height || !bink->Frames) return;
  CHECK(bink->FrameNum == 0);
  CHECK(BinkWait(bink.get()) == 0);
  CHECK(BinkDoFrame(bink.get()) == 0);
  render(bink.get(), BINKSURFACE565);
  render(bink.get(), BINKSURFACE555);

  const unsigned pitch = bink->Width * 2;
  std::vector<unsigned char> first(pitch * bink->Height), rewound(first.size());
  CHECK(BinkCopyToBuffer(bink.get(), first.data(), pitch, bink->Height, 0, 0, BINKSURFACE565));
  for (unsigned i = 1; i < std::min(bink->Frames, 4u); ++i) {
    BinkNextFrame(bink.get());
    CHECK(!ja2n_bink_decode_failed(bink.get()));
    CHECK(bink->FrameNum == i);
  }
  BinkGoto(bink.get(), 0, 0);
  CHECK(!ja2n_bink_decode_failed(bink.get()));
  CHECK(bink->FrameNum == 0);
  CHECK(BinkCopyToBuffer(bink.get(), rewound.data(), pitch, bink->Height, 0, 0, BINKSURFACE565));
  CHECK(first == rewound);
}

} // namespace

int main() {
  const unsigned char corrupt[44]{};
  const unsigned char truncated[] = {
    'B', 'I', 'K', 'i', 44, 0, 0, 0, 1, 0, 0, 0, 4, 0, 0, 0,
    1, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 30, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0
  };
  reject(nullptr, 0);
  reject(corrupt, sizeof corrupt);
  reject(truncated, sizeof truncated);
  const Handle missing(BinkOpen(nullptr, 0), BinkClose);
  CHECK(!missing);
  if (const char *path = std::getenv("JA2N_TEST_BIK_PATH")) playback(path);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
