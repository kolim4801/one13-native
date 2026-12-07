// random_test.cpp - Windows gameplay-parity gate for the MSVC-CRT-compatible generator
// (src/Standard Gaming Platform/ja2_msvc_rand.cpp): the original engine rolled all combat
// odds through MSVC rand (RAND_MAX 32767, seed = seed*214013 + 2531011, output
// (seed >> 16) & 0x7FFF). glibc rand differs, so scripted runs (JA2N_SEED) and every
// rand()/RAND_MAX gameplay site (Random.cpp, LOS.cpp, Handle Items.cpp, worlddef.cpp)
// go through JA2_srand/JA2_rand/JA2_RAND_MAX. The expected sequences below are the
// canonical MSVC CRT outputs (verified against the published recurrence).
#include "ja2_msvc_rand.h"

#include <cstdio>

static int fails = 0;

static const unsigned int seq1[]    = {41, 18467, 6334, 26500, 19169, 15724};          // srand(1)
static const unsigned int seq0[]    = {38, 7719, 21238, 2437, 8855, 11797};            // srand(0)
static const unsigned int seq123[]  = {440, 19053, 23075, 13104, 32363, 3265};         // srand(123)
static const unsigned int seqBig[]  = {13259, 26974, 13551, 30354, 18709, 15861};      // srand(123456789)
static const unsigned int seqMax[]  = {35, 29739, 3374, 11141, 31308, 7870};           // srand(0xFFFFFFFF)

static void checkSeq(unsigned int seed, const unsigned int *want, size_t n)
{
	JA2_srand(seed);
	for (size_t i = 0; i < n; i++)
	{
		unsigned int r = JA2_rand();
		if (r != want[i])
		{
			printf("FAIL: seed %u step %zu: got %u want %u\n", seed, i, r, want[i]);
			fails++;
		}
	}
}

int main()
{
	if (JA2_RAND_MAX != 32767) { printf("FAIL: JA2_RAND_MAX %d != MSVC RAND_MAX 32767\n", JA2_RAND_MAX); fails++; }
	checkSeq(1, seq1, 6);
	checkSeq(0, seq0, 6);
	checkSeq(123, seq123, 6);
	checkSeq(123456789, seqBig, 6);
	checkSeq(0xFFFFFFFFu, seqMax, 6);

	// range: every output stays in [0, 32767] across a long unseeded run
	JA2_srand(1);
	bool range_ok = true;
	for (int i = 0; i < 100000; i++)
		if (JA2_rand() > 32767u)
			range_ok = false;
	if (!range_ok) { printf("FAIL: JA2_rand() exceeded 32767\n"); fails++; }

	if (fails == 0) { printf("PASS random_test\n"); return 0; }
	printf("%d failure(s)\n", fails);
	return 1;
}
