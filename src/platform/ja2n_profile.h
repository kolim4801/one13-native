// JA2 Native Port: profiling harness (BACKLOG P-2). JA2N_PROFILE=1 logs, every 5 s, the GameLoop and
// present time split, process CPU (user/sys), RSS/peak RSS and heap allocations per GameLoop
// (all threads, and in-loop = inside the GameLoop dispatch). JA2N_ALLOCTRACE=1 also samples in-loop allocation
// call stacks (P-5) and prints the top ones at exit as module+offset for addr2line.
#pragma once
#include <cstdint>

void ja2n_prof_init();                    // reads JA2N_PROFILE
bool ja2n_prof_on();
uint64_t ja2n_prof_now_us();
void ja2n_prof_loop_begin();              // GameLoop starts: allocations from here to ja2n_prof_loop count as in-loop
void ja2n_prof_loop(uint64_t us);         // one GameLoop (WM_TIMER dispatch) took us
void ja2n_prof_present(uint64_t us);      // one present (upload + render) took us
void ja2n_prof_tick();                    // called from the message pump; prints the 5 s report

enum class Ja2nQuickloadPhase { Start, TacticalReady };
void ja2n_prof_quickload(Ja2nQuickloadPhase phase, uint64_t at_us = 0);
