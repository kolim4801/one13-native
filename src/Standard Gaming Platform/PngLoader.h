// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifndef _PNGLOADER_H_
#define _PNGLOADER_H_

#include "Types.h"
#include "himage.h"

bool LoadPNGFileToImage(HIMAGE hImage, UINT16 fContents);

bool LoadJPCFileToImage(HIMAGE hImage, UINT16 fContents);


#endif // _PNGLOADER_H_

