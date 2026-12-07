// Modified 2026-11-23 by the JA2 Native Port contributors: enable JA2_NATIVE codepaths on MinGW/Windows.
// Modified 2026-10-30 by the JA2 Native Port contributors: game text as char16_t, portability fixes for GCC/Linux, wide string literals as char16_t (u""); see git log.
#ifndef _LOCALIZEDSTRINGS_H_
#define _LOCALIZEDSTRINGS_H_

#include <vfs/Core/vfs_path.h>

//#define USE_LOCALIZATION

namespace Loc
{
	enum Language
	{
		Chinese,
		Dutch,
		English,
		French,
		German,
		Italian,
		Polish,
		Russian,
	};

	static const wchar_t* LangSuffix [] = {
		L"_cn",
		L"_nl",
		L"_en",
		L"_fr",
		L"_de",
		L"_it",
		L"_pl",
		L"_ru",
		L"_tw",
	};

	enum Topic
	{
		AIM_BIOGRAPHY,
		AIM_HISTORY,
		AIM_POLICY,
		GAME_STRINGS,
		DIALOGUE,
	};

	bool AssociateWithFile(Topic t, vfs::Path const& sFilename);
	bool AssociateWithFile(Topic t, vfs::Path const& sFilename, vfs::String const& section);

	bool GetString(Topic t, vfs::String const& section, vfs::String const& key, vfs::String& value);
	bool GetString(Topic t, vfs::String const& section, int key, vfs::String& value);

	bool GetString(Topic t, vfs::String const& section, vfs::String const& key, vfs::String::char_t* value, vfs::UInt32 len);
	bool GetString(Topic t, vfs::String const& section, int key, vfs::String::char_t* value, vfs::UInt32 len);
#if !defined(_WIN32) || defined(JA2_NATIVE)
	// game text is CHAR16 (char16_t) natively while vfs::String::char_t is 32-bit wchar_t (D-003)
	bool GetString(Topic t, vfs::String const& section, vfs::String const& key, char16_t* value, vfs::UInt32 len);
	bool GetString(Topic t, vfs::String const& section, int key, char16_t* value, vfs::UInt32 len);
#endif
	
	vfs::String const& GetString(Topic t, vfs::String const& section, vfs::String const& key);
	vfs::String const& GetString(Topic t, vfs::String const& section, int key);
};

extern bool g_bUseXML_Strings;

#endif // _LOCALIZEDSTRINGS_H_
