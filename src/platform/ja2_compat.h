// ja2_compat.h - force-included (-include) into every game translation unit on non-Windows builds.
// Own code of the native port (not from any SDK). Provides the Win32/MSVC types and CRT shims the
// r7609 source expects. Keep it small; real platform code lives in src/platform/*.cpp (SDL2 later).
#ifndef JA2_COMPAT_H
#define JA2_COMPAT_H
#if !defined(_WIN32) || defined(JA2_NATIVE)

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <wchar.h>
#include <wctype.h>
#include <stdarg.h>
#include <errno.h>
#ifdef __cplusplus
#include <algorithm>
#include <string>
#include <cstring>
#endif

#include "win_types.h"
#include "msvc_crt.h"
#ifdef __cplusplus
#include "wstr16.h"
#include "win_api.h"
#endif

#ifdef __cplusplus
#include <type_traits>
// MSVC's <windows.h> provides min/max macros; the game relies on them with mixed argument types.
// Macros would break the std headers, so: std::min/max for same types plus a mixed-type template
// returning the common type (same result as the macro for the arithmetic types the game uses).
using std::max;
using std::min;
template <class T> struct ja2_minmax_ok : std::integral_constant<bool, std::is_arithmetic<T>::value || std::is_enum<T>::value> {};
template <class A, class B> using ja2_minmax_t = typename std::enable_if<!std::is_same<A, B>::value && ja2_minmax_ok<A>::value && ja2_minmax_ok<B>::value,
  typename std::decay<decltype(true ? std::declval<A>() : std::declval<B>())>::type>::type;
template <class A, class B> inline ja2_minmax_t<A, B> max(A a, B b) { typedef ja2_minmax_t<A, B> C; return (C)a > (C)b ? (C)a : (C)b; }
template <class A, class B> inline ja2_minmax_t<A, B> min(A a, B b) { typedef ja2_minmax_t<A, B> C; return (C)a < (C)b ? (C)a : (C)b; }
#endif

// D-017: MSVC x86 inline asm that has no C++ port yet is guarded by tools/guard-inline-asm.py;
// the non-x86-Windows branch calls this, which logs once per call site and does nothing.
#ifdef __cplusplus
extern "C" void ja2_asm_unported(const char* func, const char* file, int line);
#else
void ja2_asm_unported(const char* func, const char* file, int line);
#endif
#define JA2_ASM_UNPORTED() do { static int ja2_asm_warned_ = 0; if (!ja2_asm_warned_) { ja2_asm_warned_ = 1; ja2_asm_unported(__func__, __FILE__, __LINE__); } } while (0)

#endif // !_WIN32 || JA2_NATIVE
#endif
