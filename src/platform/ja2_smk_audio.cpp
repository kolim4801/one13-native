// ja2_smk_audio.cpp - feeds decoded SMK PCM into the SDL2 mixer. Own code.
// Tests can link ja2_smk.cpp alone and install their own sink.
#include "ja2_smk.h"
#include "fmod.h"

#include <cstddef>
#include <new>

struct Ja2nPcmStream;
Ja2nPcmStream *ja2n_audio_pcm_open(unsigned long rate, int channels, int bits);
void ja2n_audio_pcm_push(Ja2nPcmStream *stream, const unsigned char *pcm, size_t len);
bool ja2n_audio_pcm_playing(Ja2nPcmStream *stream);
void ja2n_audio_pcm_close(Ja2nPcmStream *stream);

struct SmkAudioState {
  Ja2nPcmStream *stream = nullptr;
  unsigned long rate = 0;
  int channels = 0, bits = 0;
};

namespace {

void close_stream(SmkAudioState &state) {
  ja2n_audio_pcm_close(state.stream);
  state.stream = nullptr;
}

bool end_audio(SmkAudioState *state) {
  if (ja2n_audio_pcm_playing(state->stream)) return false;
  close_stream(*state);
  return true;
}

void cancel_audio(SmkAudioState *state) {
  close_stream(*state);
  delete state;
}

void feed_audio(SmkAudioState *&audio, const unsigned char *pcm, unsigned long len,
                unsigned long rate, int channels, int bits) {
  if (!pcm || !len || !FSOUND_GetOutputHandle()) return;
  if (!audio) audio = new (std::nothrow) SmkAudioState;
  if (!audio) return;
  SmkAudioState &state = *audio;
  if (state.rate != rate || state.channels != channels || state.bits != bits) {
    close_stream(state);
    state.rate = rate;
    state.channels = channels;
    state.bits = bits;
  }
  if (!state.stream) state.stream = ja2n_audio_pcm_open(rate, channels, bits);
  ja2n_audio_pcm_push(state.stream, pcm, len);
}

struct Installer {
  Installer() { ja2n_smk_audio_install(); }
};
static Installer g_install;

} // namespace

void ja2n_smk_audio_install(void) {
  static const SmkAudioBackend backend{feed_audio, end_audio, cancel_audio};
  ja2n_smk_set_audio_backend(&backend);
}
