// Modified 2026-11-16 by the JA2 Native Port contributors: dependency-free MSVC-CRT rand header.
// Windows gameplay parity: the original engine rolled all combat odds through the MSVC CRT
// generator (RAND_MAX 32767, seed = seed*214013 + 2531011, output (seed >> 16) & 0x7FFF);
// glibc rand differs, so gameplay code uses these instead of libc rand/srand/RAND_MAX
// (impl: ja2_msvc_rand.cpp, gate: tests/unit/random_test.cpp). Dependency-free so unit
// tests can gate the sequences without pulling in the Types.h/VFS include chain.
#ifndef __JA2_MSVC_RAND_
#define __JA2_MSVC_RAND_

#define JA2_RAND_MAX 32767

#ifdef __cplusplus
extern "C" {
#endif

/* unsigned int is UINT32 on all supported targets (LP64/LLP64) */
extern unsigned int guiJA2RandSeed;
extern void JA2_srand(unsigned int uiSeed);
extern unsigned int JA2_rand(void);

#ifdef __cplusplus
}
#endif

#endif
