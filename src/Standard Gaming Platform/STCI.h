// Modified 2026-12-11 by the JA2 Native Port contributors: allow loading a bitmap font from a specific VFS profile.
// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#include "Types.h"

BOOLEAN LoadSTCIFileToImage( HIMAGE hImage, UINT16 fContents, const char* profile = NULL );

BOOLEAN IsSTCIETRLEFile( CHAR8 * ImageFile );
