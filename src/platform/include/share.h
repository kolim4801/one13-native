// share.h - native port placeholder: everything lives in ja2_compat.h (force-included).
#pragma once
#include "ja2_compat.h"
#if defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#include_next <share.h>
#elif defined(_WIN32)
#ifndef _SH_DENYRW
#define _SH_DENYRW 0x10
#endif
#ifndef _SH_DENYWR
#define _SH_DENYWR 0x20
#endif
#ifndef _SH_DENYRD
#define _SH_DENYRD 0x30
#endif
#ifndef _SH_DENYNO
#define _SH_DENYNO 0x40
#endif
#ifndef _SH_SECURE
#define _SH_SECURE 0x80
#endif
#endif
