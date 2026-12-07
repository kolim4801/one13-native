// ja2_sdl_audio.h - native SDL2 audio backend for the include/fmod.h surface (H-15, ROADMAP phase C, D-041).
// Own code. The FSOUND_* entry points live in ja2_sdl_audio.cpp.
#pragma once

// Decode refill, called once per game loop from sdl_win's pump() (main thread: the game's file
// callbacks go through FileMan/VFS, which is not thread-safe). Safe to call before FSOUND_Init.
void ja2n_audio_pump(void);

// Retry the default playback device on the main thread. Returns true if real output opens.
bool ja2n_audio_reopen_device(void);
bool ja2n_audio_needs_device_probe(void);
bool ja2n_audio_ready_for_hotplug(void);
bool ja2n_audio_in_init_grace(unsigned int now_ms);
// Window focus state persists across audio device initialization and shutdown.
void ja2n_audio_set_mute_unfocused_config(bool enabled);
bool ja2n_audio_mute_unfocused_config(void);
void ja2n_audio_set_focus_muted(bool muted);
bool ja2n_audio_is_focus_muted(void);

// Test hook (tests/unit/sound_test.cpp): mix `frames` stereo s16 frames from the current voices
// into `out` exactly like the audio callback would, but without needing a device. Returns the
// number of active (unpaused, unfinished) voices that contributed.
int ja2n_audio_test_mix(short *out, int frames);

// Mix the short co-op lockout blip (70 ms, 660 Hz fade-out) into the already-open SDL audio device.
// Returns false if the main audio device is not open (caller may use its fallback device).
bool ja2n_audio_play_blip(void);
void ja2n_audio_test_trigger_blip(void);
void ja2n_audio_test_drop_device(void);
void ja2n_audio_test_drop_driver(void);
