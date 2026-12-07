// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifndef __ENCRYPTED_H_
#define __ENCRYPTED_H_

#include "Types.h"

BOOLEAN LoadEncryptedDataFromFile(STR pFileName, STR16 pDestString, UINT32 uiSeekFrom, UINT32 uiSeekAmount);
BOOLEAN LoadEncryptedDataFromFileRandomLine(STR pFileName, STR16 pDestString, UINT32 uiSeekAmount);
void DecodeString(STR16 pDestString, UINT32 uiSeekAmount);

#endif