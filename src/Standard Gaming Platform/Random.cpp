// Modified 2026-10-30 by the JA2 Native Port contributors: JA2N_SEED=<n> fixes the RNG seed for reproducible scripted tests (P-1)
#include "random.h"
#include "Debug Control.h"
#ifdef JA2_NATIVE
#include <cstdlib>
#include <cstdio>
#endif

extern bool is_client;
extern bool is_server;
extern bool is_networked;

bool gfMPDebugOutputRandoms = false;

// OJW - 091024 - MP random syncing
// need to syncronise the randomness of events in a multiplayer game on all clients
UINT32 MPPreRandom( UINT32 uiRange )
{
	UINT32 uiNum;
	if( uiRange == 0 )
		return 0;
	//Extract the current pregenerated number
	uiNum = guiPreRandomNums[ guiPreRandomIndex ] * uiRange / JA2_RAND_MAX % uiRange;

	if (gfMPDebugOutputRandoms)
	{
		char tmpMPDbgString[512];
		sprintf(tmpMPDbgString,"MPPreRandom ( uiRange : %i , uiPreRandomIndex : %i , uiResult : %i  )\n",uiRange, guiPreRandomIndex , uiNum );
		MPDebugMsg(tmpMPDbgString);
	}

	//Go to the next index.
	guiPreRandomIndex++;

	if (guiPreRandomIndex >= MAX_PREGENERATED_NUMS)
		guiPreRandomIndex = 0;

	return uiNum;
}

#ifdef BMP_RANDOM//dnl ch55 111009

#include <windows.h>

UINT32 guiPreRandomIndex;
UINT32 guiPreRandomNums[MAX_PREGENERATED_NUMS];

UINT32 GetRndNum(UINT32 maxnum)
{
	if (is_networked && is_client)
		return MPPreRandom(maxnum);

	static UINT32 rnd=0, cnt=0;
	POINT pt;

	if(!(cnt++%JA2_RAND_MAX))
	{
#ifdef JA2_NATIVE
		// Test hook (PLAN 5.3): JA2N_SEED=<n> replaces the cursor/tick-count seed so scripted runs are reproducible
		static const char *pSeed = getenv( "JA2N_SEED" );
		if( pSeed && *pSeed )
		{
			if( cnt == 1 ) fprintf( stderr, "[ja2n] random seed %s\n", pSeed );
			JA2_srand( maxnum ^ rnd ^ (UINT32)strtoul( pSeed, NULL, 10 ) );
		}
		else
#endif
		{
		GetCursorPos(&pt);// Get cursor location
		JA2_srand(maxnum ^ rnd ^ pt.x ^ pt.y ^ GetTickCount());
		}
//SendFmtMsg("Random Number Generator Reinitialized.");
//for(int l=0;l<100;l++)SendFmtMsg("%2d", Random(100));
	}
	if(maxnum == 0)
		return(0);
	rnd = JA2_rand();
	rnd <<= 11;
	rnd ^= JA2_rand();
	rnd <<= 7;
	rnd ^= JA2_rand();
	return(rnd % maxnum);
}

void InitializeRandom(void)
{
	// Pregenerate all of the random numbers.
	for(guiPreRandomIndex = 0; guiPreRandomIndex<MAX_PREGENERATED_NUMS; guiPreRandomIndex++)
		guiPreRandomNums[guiPreRandomIndex] = GetRndNum(0xFFFFFFFF);
	guiPreRandomIndex = 0;
}

#else

UINT32 guiPreRandomIndex = 0;
std::vector<UINT32> guiPreRandomNums(MAX_PREGENERATED_NUMS, 0);

void InitializeRandom()
{
	// Seed the random-number generator with current time so that
	// the numbers will be different every time we run.
	JA2_srand( (UINT32) time(NULL) );

	//Pregenerate all of the random numbers.
	for( guiPreRandomIndex = 0; guiPreRandomIndex < MAX_PREGENERATED_NUMS; guiPreRandomIndex++ )
	{
		guiPreRandomNums[ guiPreRandomIndex ] = JA2_rand();
	}
	guiPreRandomIndex = 0;
}

#endif
