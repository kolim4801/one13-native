// Modified 2026-11-16 by the JA2 Native Port contributors: MSVC-CRT-compatible rand for Windows gameplay parity.
// The original engine rolled all combat odds through the MSVC CRT generator (RAND_MAX 32767,
// seed = seed*214013 + 2531011, output (seed >> 16) & 0x7FFF). glibc rand differs (different
// recurrence AND RAND_MAX), so gameplay code uses JA2_srand/JA2_rand/JA2_RAND_MAX instead of
// libc rand/srand/RAND_MAX — see random.h and tests/unit/random_test.cpp.
#include "ja2_msvc_rand.h"

unsigned int guiJA2RandSeed = 1;

void JA2_srand(unsigned int uiSeed)
{
	guiJA2RandSeed = uiSeed;
}

unsigned int JA2_rand(void)
{
	guiJA2RandSeed = guiJA2RandSeed * 214013u + 2531011u;
	return (guiJA2RandSeed >> 16) & 0x7FFFu;
}
