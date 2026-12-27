#pragma once

#include <cstddef>
#include "bink.h"

struct BinkAudioState;
struct BinkAudioBackend {
  void (*feed)(BinkAudioState *&, const unsigned char *, unsigned long, unsigned long, int, int);
  bool (*end)(BinkAudioState *);
  void (*cancel)(BinkAudioState *);
};

void ja2n_bink_set_audio_sink(void (*sink)(const unsigned char *, unsigned long,
                                          unsigned long, int, int));
// The backend must outlive the flics opened with it.
void ja2n_bink_set_audio_backend(const BinkAudioBackend *backend);
HBINK ja2n_bink_open_memory(const unsigned char *data, std::size_t len);
bool ja2n_bink_finish_audio(HBINK bink);
bool ja2n_bink_decode_failed(HBINK bink);
int ja2n_bink_copy_to_buffer_clamped(HBINK bink, void *dst, int pitch, unsigned dst_w,
                                    unsigned dst_h, unsigned left, unsigned top, unsigned flags);
