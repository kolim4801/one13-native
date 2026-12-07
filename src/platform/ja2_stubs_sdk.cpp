// ja2_stubs_sdk.cpp - entry points of sources excluded from the native build (D-018).
#include "builddefines.h"
#include "Types.h"
#include <ddraw.h>
#include "FileMan.h"
#include "Cinematics Bink.h"
#include "ExportStrings.h"

// Utils/Cinematics Bink.cpp needs the proprietary Bink SDK. BinkPlayFlic returning NULL makes
// Intro.cpp skip Bink videos (it then tries the Smacker path). Replacement player: Phase B.
void BinkInitialize(HWND, UINT32, UINT32) {}
BOOLEAN BinkPollFlics(void) { return FALSE; }
void BinkCloseFlic(BINKFLIC *) {}
void BinkShutdownVideo(void) {}
BINKFLIC *BinkPlayFlic(const CHAR8 *, UINT32, UINT32, UINT32) { return NULL; }

// Utils/ExportStrings.cpp is a translator tool that uses Win32 file APIs.
namespace Loc
{
	bool ExportStrings() { return false; }
}
