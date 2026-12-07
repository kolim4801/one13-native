#include "ja2n_unichar.h"

namespace ja2n {

bool unichar_valid(unsigned cp)
{
	if (cp < 0x20 || cp == 0x7F) return false;                       // C0 controls, DEL
	if (cp >= 0x80 && cp <= 0x9F) return false;                      // C1 controls
	if (cp >= 0xD800 && cp <= 0xDFFF) return false;                  // surrogates (astral halves)
	if (cp >= 0x0300 && cp <= 0x036F) return false;                  // standalone combining marks
	if (cp == 0x200B || cp == 0x200E || cp == 0x200F) return false;  // zero-width / bidi marks
	if (cp == 0xFEFF) return false;                                  // BOM / zero-width no-break space
	if (cp >= 0xFFFE) return false;                                  // U+nFFFE/U+nFFFF non-characters
	return true;                                                     // printable BMP: Latin-1/Ext, Cyrillic, Greek, CJK...
}

bool name_char_allowed(unsigned key, bool unicode_composed)
{
	if (unicode_composed)
		return unichar_valid(key);
	// Original ASCII gate of IMP Begin Screen.cpp (kept verbatim for plain VK events)
	return (key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z') || (key >= '0' && key <= '9') ||
	       key == '_' || key == '.' || key == ' ' || key == '"' || key == 39 /* ' */;
}

bool field_char_allowed(unsigned key, bool alpha_field, bool unicode_composed)
{
	if (key < 0x80 || !unicode_composed) return false;  // ASCII / VK path stays in the original code
	return alpha_field && unichar_valid(key);
}

}  // namespace ja2n
