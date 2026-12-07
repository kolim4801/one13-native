// ja2_smk.h - native Smacker player glue (A-D6/D-043, ROADMAP phase D). Utils/Cinematics.cpp
// talks to the RAD-shaped surface in include/smack.h; this header exposes the audio sink used to
// wire decoded SMK audio chunks into the SDL2 backend and by tests/unit/smk_test.cpp.
#pragma once

// Called with each decoded audio chunk (raw PCM: `bits` 8/16, `channels` 1/2, `rate` in Hz)
// whenever the player advances to a frame that carries audio. NULL (default) drops audio.
void ja2n_smk_set_audio_sink(void (*sink)(const unsigned char *pcm, unsigned long len,
                                          unsigned long rate, int channels, int bits));
struct SmkAudioState;
struct SmkAudioBackend {
  void (*feed)(SmkAudioState *&, const unsigned char *, unsigned long, unsigned long, int, int);
  bool (*end)(SmkAudioState *);
  void (*cancel)(SmkAudioState *);
};

// The backend must outlive the flics opened with it.
void ja2n_smk_set_audio_backend(const SmkAudioBackend *backend);

// Install the real sink (ja2_smk_audio.cpp): wraps chunks in a minimal RIFF/WAVE header and plays
// them as one-shot FSOUND memory streams. Self-installed at static init when linked into the game.
void ja2n_smk_audio_install(void);
