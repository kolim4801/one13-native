// ja2_stubs_sdk.cpp - entry points of sources excluded from the native build (D-018).
#include "builddefines.h"
#include "Types.h"
#include "ExportStrings.h"

// Utils/ExportStrings.cpp is a translator tool that uses Win32 file APIs.
namespace Loc
{
	bool ExportStrings() { return false; }
}
