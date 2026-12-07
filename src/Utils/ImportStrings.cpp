// Modified 2026-12-06 by the JA2 Native Port contributors: portable native XML string registration without std::pow/wstringstream mismatch.
// Modified 2026-10-30 by the JA2 Native Port contributors: wide string literals as char16_t (u""); see git log.
#include "ImportStrings.h"
#include "LocalizedStrings.h"
#include "Language Defines.h"

#include <vfs/Tools/vfs_tools.h>
#include <vfs/Core/vfs.h>

void Loc::ImportStrings()
{
	if (!getVFS()) return;

	Loc::AssociateWithFile(Loc::AIM_BIOGRAPHY, vfs::Path(L"Localization/AimBiographies.xml"));
	Loc::AssociateWithFile(Loc::AIM_HISTORY,   vfs::Path(L"Localization/AimHistory.xml"));
	Loc::AssociateWithFile(Loc::AIM_POLICY,    vfs::Path(L"Localization/AimPolicy.xml"));
	Loc::AssociateWithFile(Loc::GAME_STRINGS,  vfs::Path(L"Localization/GameStrings.xml"));

	for (int i = 0; i < 200; ++i)
	{
		const wchar_t fname[12] = {
			(wchar_t)(L'0' + (i / 100) % 10),
			(wchar_t)(L'0' + (i / 10) % 10),
			(wchar_t)(L'0' + (i % 10)),
			L'.', L'E', L'D', L'T', L'.', L'x', L'm', L'l', L'\0'
		};
		vfs::Path filename(L"Localization/Dialogue");
		filename += vfs::Path(fname);
		if (getVFS()->fileExists(filename))
		{
			Loc::AssociateWithFile(Loc::DIALOGUE, filename, vfs::toString<wchar_t>(i));
		}
	}
}
