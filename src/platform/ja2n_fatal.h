// ja2n_fatal.h - clean fatal exit for the native port (A-D7). Own code.
//
// On Windows the game shows its in-game ERROR_SCREEN (a nested GameLoop inside _FailMessage) and then
// exit(0)s. Natively that screen could stay invisible (nested loop inside the message pump) and the
// exit status hid the failure from scripts. Here every fatal path prints the reason to stderr and exits
// with status 1. JA2N_ERROR_SCREEN=1 restores the original in-game error screen.
#ifndef JA2N_FATAL_H
#define JA2N_FATAL_H
#if !defined(_WIN32) || defined(JA2_NATIVE)
#ifndef _WIN32
#include <signal.h>
#include <unistd.h>
#endif
#include <stdio.h>
#include <stdlib.h>

inline bool ja2n_error_screen_wanted() { const char *e = getenv("JA2N_ERROR_SCREEN"); return e && atoi(e) != 0; }
#ifdef __ELF__
extern "C" void ja2n_fatal_dialog(const char *what) __attribute__((weak));
#else
extern "C" void ja2n_fatal_dialog(const char *what);
#endif
inline void ja2n_fatal_line(const char *what) {
  fprintf(stderr, "[ja2n] FATAL: %s\n", what ? what : "(no message)");
  static bool shown = false;
  if (!shown) {
    shown = true;
#ifdef __ELF__
    if (ja2n_fatal_dialog)
#endif
      ja2n_fatal_dialog(what);
  }
}
#ifdef __ELF__
// Defined in sgp_logger.cpp (weak here so tools without the SGP still link): flushes the buffered SGP logs.
extern "C" void ja2n_flush_logs() __attribute__((weak));
#else
extern "C" void ja2n_flush_logs();
#endif
inline void ja2n_fatal_alarm(int) { _exit(1); }
// Flush stdio and the SGP logs (B-D9), then leave without running static destructors or joining the timer
// threads. A log flush that blocks (log mutex held by another thread) is cut off after 2 s, still exit 1.
[[noreturn]] inline void ja2n_fatal_exit() {
  fflush(nullptr);
#ifdef __ELF__
  if (ja2n_flush_logs)
#endif
  {
#ifndef _WIN32
    signal(SIGALRM, ja2n_fatal_alarm);
    alarm(2);
#endif
    ja2n_flush_logs();
  }
  _exit(1);
}
#define JA2N_FATAL_EXIT_CODE 1
#else
#define JA2N_FATAL_EXIT_CODE 0
#endif
#endif
