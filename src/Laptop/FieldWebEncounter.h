/* JA2 Native Port encounter bits in the laptop save. */
#ifndef JA2N_FIELD_WEB_ENCOUNTER_H
#define JA2N_FIELD_WEB_ENCOUNTER_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

static const uint8_t field_web_encounter_tag[] = {'F', 'W', 'C', '1'};
enum {
    FIELD_WEB_ENCOUNTER_PROFILES = 255,
    FIELD_WEB_ENCOUNTER_SIZE = sizeof field_web_encounter_tag + (FIELD_WEB_ENCOUNTER_PROFILES + 7) / 8
};

static inline bool field_web_has_encounters(const uint8_t *data)
{
    return memcmp(data, field_web_encounter_tag, sizeof field_web_encounter_tag) == 0;
}

static inline void field_web_clear_encounters(uint8_t *data)
{
    memset(data, 0, FIELD_WEB_ENCOUNTER_SIZE);
    memcpy(data, field_web_encounter_tag, sizeof field_web_encounter_tag);
}

static inline bool field_web_has_encounter(const uint8_t *data, unsigned profile)
{
    return profile < FIELD_WEB_ENCOUNTER_PROFILES && field_web_has_encounters(data) &&
        (data[sizeof field_web_encounter_tag + profile / 8] & (1u << (profile % 8)));
}

static inline void field_web_note_encounter(uint8_t *data, unsigned profile)
{
    if (profile < FIELD_WEB_ENCOUNTER_PROFILES && field_web_has_encounters(data))
        data[sizeof field_web_encounter_tag + profile / 8] |= (uint8_t)(1u << (profile % 8));
}

#endif
