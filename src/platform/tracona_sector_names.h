#ifndef JA2_TRACONA_SECTOR_NAMES_H
#define JA2_TRACONA_SECTOR_NAMES_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
typedef char16_t Ja2SectorChar;
#else
typedef uint_least16_t Ja2SectorChar;
#endif

/* Returns a replacement for a known inherited label, or NULL to keep the current name. */
const Ja2SectorChar *ja2_tracona_sector_name(const char *campaign, const char *language,
    unsigned sector, bool explored, const Ja2SectorChar *current);

#ifdef __cplusplus
}
#endif

#endif
