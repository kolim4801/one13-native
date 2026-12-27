#include "ja2_bink.h"
#include "binkdec_interface.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <new>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;
constexpr std::size_t max_file_size = 256u * 1024u * 1024u;
void (*audio_sink)(const unsigned char *, unsigned long, unsigned long, int, int) = nullptr;
const BinkAudioBackend *audio_backend = nullptr;

struct Player {
  BINK handle{};
  std::vector<unsigned char> bytes;
  std::size_t pos = 0;
  bool io_error = false;
  std::unique_ptr<bdec_decoder_t, decltype(&bdec_decoder_free)> decoder{nullptr, bdec_decoder_free};
  bdec_video_plane_t planes[4]{};
  const BinkAudioBackend *backend = audio_backend;
  BinkAudioState *audio = nullptr;
  unsigned long rate = 0;
  Clock::duration interval{};
  Clock::time_point deadline = Clock::time_point::min();
  bool audio_pending = false;
  bool done = false;
  bool failed = false;

  ~Player() { cancel_audio(); }

  void cancel_audio() {
    if (audio) backend->cancel(audio);
    audio = nullptr;
  }
};

Player &player(HBINK bink) { return *static_cast<Player *>(bink->ja2n); }

uint32_t read_bytes(void *dst, uint32_t count, void *context) {
  auto &p = *static_cast<Player *>(context);
  const auto size = std::min<std::size_t>(count, p.bytes.size() - p.pos);
  if (size) std::memcpy(dst, p.bytes.data() + p.pos, size);
  p.pos += size;
  p.io_error |= size != count;
  return static_cast<uint32_t>(size);
}

void seek_bytes(int32_t offset, uint8_t origin, void *context) {
  auto &p = *static_cast<Player *>(context);
  int64_t next = offset;
  if (origin == SEEK_CUR) next += static_cast<int64_t>(p.pos);
  if (origin == SEEK_END) next += static_cast<int64_t>(p.bytes.size());
  if (origin > SEEK_END || next < 0 || static_cast<uint64_t>(next) > p.bytes.size()) {
    p.io_error = true;
    return;
  }
  p.pos = static_cast<std::size_t>(next);
}

bool io_failed(void *context) { return static_cast<Player *>(context)->io_error; }

bool reset_decoder(Player &p) {
  p.pos = 0;
  p.io_error = false;
  p.decoder.reset(bdec_decoder_new());
  return p.decoder && bdec_open_file(p.decoder.get(), {io_failed, seek_bytes, read_bytes}, &p)
      && !p.io_error;
}

bool decode(Player &p, unsigned frame) {
  bdec_get_next_frame(p.decoder.get(), p.planes);
  if (p.io_error || !p.planes[0].data || !p.planes[1].data || !p.planes[2].data
      || bdec_get_current_frame_num(p.decoder.get()) != frame + 1) {
    p.failed = true;
    return false;
  }
  p.handle.FrameNum = frame;
  p.audio_pending = true;
  return true;
}

void feed_audio(Player &p) {
  if (!p.audio_pending) return;
  p.audio_pending = false;
  if (!p.rate || (!p.backend && !audio_sink)) return;
  const auto chunk = bdec_get_audio_data(p.decoder.get(), 0);
  if (!chunk.data || !chunk.dataSize) return;
  if (p.backend)
    p.backend->feed(p.audio, chunk.data, chunk.dataSize, p.rate, chunk.channelCount, 16);
  else
    audio_sink(chunk.data, chunk.dataSize, p.rate, chunk.channelCount, 16);
}

int color_byte(int value) { return std::min(255, std::max(0, value / 256)); }

} // namespace

void ja2n_bink_set_audio_sink(void (*sink)(const unsigned char *, unsigned long,
                                          unsigned long, int, int)) {
  audio_sink = sink;
  audio_backend = nullptr;
}

void ja2n_bink_set_audio_backend(const BinkAudioBackend *backend) {
  audio_backend = backend;
  audio_sink = nullptr;
}

HBINK ja2n_bink_open_memory(const unsigned char *data, std::size_t len) {
  if (!data || len < 44 || len > max_file_size) return nullptr;
  try {
    auto p = std::make_unique<Player>();
    p->bytes.assign(data, data + len);
    if (!reset_decoder(*p) || !decode(*p, 0)) return nullptr;
    auto *decoder = p->decoder.get();
    bdec_get_info(decoder, &p->handle.Width, &p->handle.Height, nullptr);
    p->handle.Frames = bdec_get_frame_count(decoder);
    const auto ms = std::chrono::duration<double, std::milli>(bdec_get_frame_time(decoder) * 1000.0);
    p->interval = std::chrono::duration_cast<Clock::duration>(ms);
    if (bdec_get_audio_track_count(decoder))
      p->rate = bdec_get_audio_track_info(decoder, 0).sampleRate;
    p->handle.ja2n = p.get();
    return &p.release()->handle;
  } catch (const std::bad_alloc &) {
    return nullptr;
  }
}

HBINK BinkOpen(const char *filename, unsigned flags) {
  if (!filename || (flags & BINKFILEHANDLE)) return nullptr;
  const std::unique_ptr<std::FILE, decltype(&std::fclose)> file(std::fopen(filename, "rb"), std::fclose);
  if (!file || std::fseek(file.get(), 0, SEEK_END)) return nullptr;
  const long len = std::ftell(file.get());
  if (len <= 0 || static_cast<unsigned long>(len) > max_file_size ||
      std::fseek(file.get(), 0, SEEK_SET)) return nullptr;
  try {
    std::vector<unsigned char> bytes(static_cast<std::size_t>(len));
    if (std::fread(bytes.data(), 1, bytes.size(), file.get()) != bytes.size()) return nullptr;
    return ja2n_bink_open_memory(bytes.data(), bytes.size());
  } catch (const std::bad_alloc &) {
    return nullptr;
  }
}

void BinkClose(HBINK bink) {
  if (bink) delete &player(bink);
}

int BinkWait(HBINK bink) {
  if (!bink) return 0;
  auto &p = player(bink);
  if (p.done || p.failed || Clock::now() < p.deadline) return !p.done && !p.failed;
  feed_audio(p);
  return 0;
}

int BinkDoFrame(HBINK bink) {
  if (!bink || player(bink).failed) return 1;
  auto &p = player(bink);
  if (p.done) return 0;
  feed_audio(p);
  if (Clock::now() >= p.deadline) p.deadline = Clock::now() + p.interval;
  return 0;
}

void BinkNextFrame(HBINK bink) {
  if (!bink) return;
  auto &p = player(bink);
  if (p.done || p.failed) return;
  if (bink->FrameNum + 1 >= bink->Frames) {
    p.done = true;
    return;
  }
  try {
    decode(p, bink->FrameNum + 1);
  } catch (const std::bad_alloc &) {
    p.failed = true;
  }
}

void BinkGoto(HBINK bink, unsigned frame, int) {
  if (!bink || frame >= bink->Frames) return;
  auto &p = player(bink);
  p.cancel_audio();
  try {
    // The decoder's seek changes only the packet index. Rebuild reference frames on rewind.
    unsigned next = bdec_get_current_frame_num(p.decoder.get());
    if (p.failed || frame < next) {
      if (!reset_decoder(p)) { p.failed = true; return; }
      next = 0;
    }
    p.failed = false;
    bdec_goto_frame(p.decoder.get(), next);
    for (; next <= frame; ++next)
      if (!decode(p, next)) return;
    p.done = false;
    p.deadline = Clock::time_point::min();
  } catch (const std::bad_alloc &) {
    p.failed = true;
  }
}

bool ja2n_bink_finish_audio(HBINK bink) {
  if (!bink) return true;
  auto &p = player(bink);
  return !p.audio || p.backend->end(p.audio);
}

bool ja2n_bink_decode_failed(HBINK bink) { return bink && player(bink).failed; }

int ja2n_bink_copy_to_buffer_clamped(HBINK bink, void *dst, int pitch, unsigned dst_w,
                                    unsigned dst_h, unsigned left, unsigned top, unsigned flags) {
  if (!bink || !dst || pitch <= 0 || player(bink).failed ||
      (flags != BINKSURFACE565 && flags != BINKSURFACE555)) return 0;
  dst_w = std::min(dst_w, static_cast<unsigned>(pitch) / 2);
  if (left >= dst_w || top >= dst_h ||
      dst_h > std::numeric_limits<std::size_t>::max() / static_cast<unsigned>(pitch)) return 0;
  const unsigned width = std::min(bink->Width, dst_w - left);
  const unsigned height = std::min(bink->Height, dst_h - top);
  const auto *planes = player(bink).planes;
  const bool rgb565 = flags == BINKSURFACE565;
  for (unsigned y = 0; y < height; ++y) {
    auto *out = static_cast<unsigned char *>(dst) + std::size_t(top + y) * pitch + 2 * left;
    const auto *luma = planes[0].data + std::size_t(y) * planes[0].pitch;
    const auto *u = planes[1].data + std::size_t(y / 2) * planes[1].pitch;
    const auto *v = planes[2].data + std::size_t(y / 2) * planes[2].pitch;
    for (unsigned x = 0; x < width; ++x) {
      const int c = 298 * (luma[x] - 16), d = u[x / 2] - 128, e = v[x / 2] - 128;
      const int r = color_byte(c + 409 * e + 128);
      const int g = color_byte(c - 100 * d - 208 * e + 128);
      const int b = color_byte(c + 516 * d + 128);
      const uint16_t pixel = ((r >> 3) << (rgb565 ? 11 : 10)) |
                             ((g >> (rgb565 ? 2 : 3)) << 5) | (b >> 3);
      std::memcpy(out + 2 * x, &pixel, sizeof pixel);
    }
  }
  return 1;
}

int BinkCopyToBuffer(HBINK bink, void *dst, int pitch, unsigned height,
                     unsigned left, unsigned top, unsigned flags) {
  return ja2n_bink_copy_to_buffer_clamped(bink, dst, pitch, pitch > 0 ? pitch / 2 : 0,
                                         height, left, top, flags);
}

int BinkSoundUseDirectSound(void *) { return 0; }
