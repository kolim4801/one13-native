/* Modified 2026-12-11 by the JA2 Native Port contributors: share the field web language selector. */
#ifndef JA2N_FIELD_WEB_LOCALE_H
#define JA2N_FIELD_WEB_LOCALE_H

#if defined(GERMAN)
#define FW_TEXT(en, de, fr, pl, ru) u##de
#elif defined(FRENCH)
#define FW_TEXT(en, de, fr, pl, ru) u##fr
#elif defined(POLISH)
#define FW_TEXT(en, de, fr, pl, ru) u##pl
#elif defined(RUSSIAN)
#define FW_TEXT(en, de, fr, pl, ru) u##ru
#else
#define FW_TEXT(en, de, fr, pl, ru) u##en
#endif

#endif
