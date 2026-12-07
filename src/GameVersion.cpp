// Modified 2026-12-07 by the JA2 Native Port contributors: +AI suffix on zVersionLabel under JA2_PLUS_AI.
// Modified 2026-10-30 by the JA2 Native Port contributors: wide string literals as char16_t (u""); see git log.
#ifdef PRECOMPILEDHEADERS
	#include "JA2 All.h"
#else
	#include "Types.h"
	#include "GameVersion.h"
#endif
 
//
//	Keeps track of the game version
//

#ifdef JA2_PLUS_AI
#define JA2_AI_SUFFIX u" +AI"
#else
#define JA2_AI_SUFFIX u""
#endif
 
// ------------------------------
// MAP EDITOR (Release and Debug) BUILD VERSION
// ------------------------------
#ifdef JA2EDITOR
	
	#ifdef JA2UB
		CHAR16 zVersionLabel[256]		= { u"Unfinished Business - Map Editor v1.13.7599 (Development Build)" JA2_AI_SUFFIX }; 
	#else
		CHAR16 zVersionLabel[256]		= { u"Map Editor v1.13.7599 (Development Build)" JA2_AI_SUFFIX }; 
	#endif

// ------------------------------
// DEBUG BUILD VERSIONS
// ------------------------------
#elif defined JA2BETAVERSION

	//DEBUG BUILD VERSION	
	#ifdef JA2UB
		CHAR16 zVersionLabel[256]		= { u"Debug: Unfinished Business - v1.13.7599 (Development Build)" JA2_AI_SUFFIX }; 
	#elif defined (JA113DEMO)
		CHAR16 zVersionLabel[256]		= { u"Debug: JA2 Demo - v1.13.7599 (Development Build)" JA2_AI_SUFFIX }; 
	#else
		CHAR16 zVersionLabel[256]		= { u"Debug: v1.13.7599 (Development Build)" JA2_AI_SUFFIX }; 
	#endif

#elif defined CRIPPLED_VERSION

	//RELEASE BUILD VERSION s
	CHAR16 zVersionLabel[256]		= { u"Beta v. 0.98" JA2_AI_SUFFIX }; 

// ------------------------------
// RELEASE BUILD VERSIONS
// ------------------------------
#else

	//RELEASE BUILD VERSION	
	#ifdef JA2UB
		CHAR16		zVersionLabel[256]		= { u"Release Unfinished Business - v1.13.7599 (Development Build)" JA2_AI_SUFFIX };
	#elif defined (JA113DEMO)
		CHAR16		zVersionLabel[256]		= { u"Release JA2 Demo - v1.13.7599 (Development Build)" JA2_AI_SUFFIX };
	#else
		CHAR16		zVersionLabel[256]		= { u"Release v1.13.7599 (Development Build)" JA2_AI_SUFFIX };
	#endif

#endif
										
CHAR8		czVersionNumber[16]	= { "Build 14.10.19" };		//YY.MM.DD
CHAR16		zTrackingNumber[16]	= { u"Z" };
	
// SAVE_GAME_VERSION is defined in header, change it there
