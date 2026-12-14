/* Modified 2026-12-11 by the JA2 Native Port contributors: local militia pledges and course progress. */
#ifndef JA2N_FIELD_WEB_MILITIA_H
#define JA2N_FIELD_WEB_MILITIA_H

#include "FieldWebConduct.h"

enum {
    FIELD_WEB_MILITIA_SIZE = 12, FIELD_WEB_MILITIA_DAY = 1440,
    FIELD_WEB_MILITIA_SUPPORT_DELAY = 120,
    FIELD_WEB_MILITIA_EARLY_WINDOW = 120,
    FIELD_WEB_MILITIA_LATE_WINDOW = 360
};
enum FieldWebMilitiaPledge {
    FIELD_WEB_MILITIA_AVAILABLE,
    FIELD_WEB_MILITIA_PROMISED,
    FIELD_WEB_MILITIA_DELIVERED,
    FIELD_WEB_MILITIA_MISSED,
    FIELD_WEB_MILITIA_REPAIRED,
    FIELD_WEB_MILITIA_EARLY,
    FIELD_WEB_MILITIA_LATE
};

enum FieldWebMilitiaAppeal {
    FIELD_WEB_MILITIA_NO_APPEAL, FIELD_WEB_MILITIA_POSTED,
    FIELD_WEB_MILITIA_COLLECTED, FIELD_WEB_MILITIA_EXPIRED
};

struct FieldWebMilitia {
    uint32_t due, posted;
    uint8_t pledge, rate, remainder, used, appeal;
    uint8_t mobile_rate, mobile_remainder, mobile_appeal;
};

static inline struct FieldWebMilitia field_web_militia_load(const uint8_t *bytes)
{
    struct FieldWebMilitia event = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    const bool legacy = bytes[0] == 0xd3;
    const bool mobile_format = bytes[0] == 0xd5;
    if ((!legacy && !mobile_format && bytes[0] != 0xd4) ||
        bytes[1] > (legacy ? FIELD_WEB_MILITIA_REPAIRED : FIELD_WEB_MILITIA_LATE) ||
        (bytes[3] & 15) > 9) return event;
    if (mobile_format) {
        /* Byte 2 holds the two rate codes and the mobile fractional remainder. */
        const uint8_t rates[] = {0, 9, 11};
        const unsigned town = bytes[2] & 3, mobile = (bytes[2] >> 2) & 3;
        if (town > 2 || mobile > 2 || (bytes[2] >> 4) > 9) return event;
        event.rate = rates[town];
        event.mobile_rate = rates[mobile];
        event.mobile_remainder = (uint8_t)(bytes[2] >> 4);
        event.mobile_appeal = (uint8_t)(bytes[3] >> 7);
    } else {
        if ((bytes[2] != 0 && bytes[2] != 9 && bytes[2] != 11) ||
            (bytes[3] & (legacy ? 0xe0 : 0x80))) return event;
        event.rate = bytes[2];
    }
    event.pledge = bytes[1];
    event.remainder = (uint8_t)(bytes[3] & 15);
    event.used = (uint8_t)((bytes[3] >> 4) & 1);
    if (!legacy) event.appeal = (uint8_t)((bytes[3] >> 5) & 3);
    for (unsigned byte = 0; byte < 4; ++byte) {
        event.due |= (uint32_t)bytes[4 + byte] << (8 * byte);
        if (!legacy) event.posted |= (uint32_t)bytes[8 + byte] << (8 * byte);
    }
    if ((event.pledge == FIELD_WEB_MILITIA_EARLY && event.due > UINT32_MAX - FIELD_WEB_MILITIA_EARLY_WINDOW) ||
        (event.pledge == FIELD_WEB_MILITIA_LATE && event.due > UINT32_MAX - FIELD_WEB_MILITIA_LATE_WINDOW) ||
        event.posted > UINT32_MAX - FIELD_WEB_MILITIA_SUPPORT_DELAY) {
        const struct FieldWebMilitia empty = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        return empty;
    }
    return event;
}

static inline void field_web_militia_save(uint8_t *bytes, struct FieldWebMilitia event)
{
    const unsigned town = event.rate == 11 ? 2 : event.rate == 9;
    const unsigned mobile = event.mobile_rate == 11 ? 2 : event.mobile_rate == 9;
    bytes[0] = 0xd5;
    bytes[1] = event.pledge;
    bytes[2] = (uint8_t)(event.mobile_remainder << 4 | mobile << 2 | town);
    /* Byte 3 holds the appeal flags, the one-use pledge flag and the town remainder. */
    bytes[3] = (uint8_t)(event.mobile_appeal << 7 | event.appeal << 5 | event.used << 4 | event.remainder);
    for (unsigned byte = 0; byte < 4; ++byte) {
        bytes[4 + byte] = (uint8_t)(event.due >> (8 * byte));
        bytes[8 + byte] = (uint8_t)(event.posted >> (8 * byte));
    }
}

static inline void field_web_militia_expire(struct FieldWebMilitia *event, uint32_t minute)
{
    if (event->pledge == FIELD_WEB_MILITIA_PROMISED && minute >= event->due)
        event->pledge = FIELD_WEB_MILITIA_MISSED;
}

static inline bool field_web_militia_promise(struct FieldWebMilitia *event, uint32_t minute)
{
    if (event->pledge != FIELD_WEB_MILITIA_AVAILABLE || minute > UINT32_MAX - FIELD_WEB_MILITIA_DAY)
        return false;
    event->pledge = FIELD_WEB_MILITIA_PROMISED;
    event->due = minute + FIELD_WEB_MILITIA_DAY;
    return true;
}

static inline bool field_web_militia_deliver(struct FieldWebMilitia *event, uint32_t minute)
{
    field_web_militia_expire(event, minute);
    switch (event->pledge) {
    case FIELD_WEB_MILITIA_PROMISED: event->pledge = FIELD_WEB_MILITIA_DELIVERED; return true;
    case FIELD_WEB_MILITIA_MISSED: event->pledge = FIELD_WEB_MILITIA_REPAIRED; return true;
    default: return false;
    }
}

static inline bool field_web_militia_book(struct FieldWebMilitia *event, uint32_t minute, bool late)
{
    const unsigned delay = late ? FIELD_WEB_MILITIA_DAY : FIELD_WEB_MILITIA_SUPPORT_DELAY;
    const unsigned window = late ? FIELD_WEB_MILITIA_LATE_WINDOW : FIELD_WEB_MILITIA_EARLY_WINDOW;
    if (event->pledge != FIELD_WEB_MILITIA_AVAILABLE || event->appeal != FIELD_WEB_MILITIA_NO_APPEAL ||
        minute > UINT32_MAX - delay - window) return false;
    event->due = minute + delay;
    event->pledge = late ? FIELD_WEB_MILITIA_LATE : FIELD_WEB_MILITIA_EARLY;
    return true;
}

static inline uint32_t field_web_militia_closes(struct FieldWebMilitia event)
{
    switch (event.pledge) {
    case FIELD_WEB_MILITIA_EARLY: return event.due + FIELD_WEB_MILITIA_EARLY_WINDOW;
    case FIELD_WEB_MILITIA_LATE: return event.due + FIELD_WEB_MILITIA_LATE_WINDOW;
    default: return 0;
    }
}

static inline bool field_web_militia_post(struct FieldWebMilitia *event, uint32_t minute, bool mobile)
{
    if (event->appeal != FIELD_WEB_MILITIA_NO_APPEAL ||
        minute > UINT32_MAX - FIELD_WEB_MILITIA_SUPPORT_DELAY) return false;
    const uint32_t closes = field_web_militia_closes(*event);
    if (closes && minute + FIELD_WEB_MILITIA_SUPPORT_DELAY >= closes) return false;
    event->posted = minute;
    event->mobile_appeal = mobile;
    event->appeal = FIELD_WEB_MILITIA_POSTED;
    return true;
}

static inline uint32_t field_web_militia_ready(struct FieldWebMilitia event)
{
    const uint32_t ready = event.posted + FIELD_WEB_MILITIA_SUPPORT_DELAY;
    return field_web_militia_closes(event) && event.due > ready ? event.due : ready;
}

static inline unsigned field_web_militia_material(struct FieldWebMilitia event, uint32_t minute)
{
    const uint32_t closes = field_web_militia_closes(event);
    if (event.appeal != FIELD_WEB_MILITIA_POSTED || minute < field_web_militia_ready(event) ||
        (closes && minute >= closes)) return 0;
    return event.pledge == FIELD_WEB_MILITIA_LATE ? 2 : 1;
}

static inline void field_web_militia_end(struct FieldWebMilitia *event, bool mobile)
{
    if (event->appeal == FIELD_WEB_MILITIA_POSTED && event->mobile_appeal == mobile)
        event->appeal = FIELD_WEB_MILITIA_EXPIRED;
}

static inline void field_web_militia_begin(struct FieldWebMilitia *event, uint32_t minute,
                                          enum FieldWebConductMode mode, bool mobile)
{
    field_web_militia_expire(event, minute);
    uint8_t *rate = mobile ? &event->mobile_rate : &event->rate;
    uint8_t *remainder = mobile ? &event->mobile_remainder : &event->remainder;
    *rate = 0;
    *remainder = 0;
    if (event->used) return;
    if (event->pledge == FIELD_WEB_MILITIA_DELIVERED && mode == FIELD_WEB_CONDUCT_PROFESSIONAL)
        *rate = 11;
    else if (event->pledge == FIELD_WEB_MILITIA_MISSED && mode == FIELD_WEB_CONDUCT_RUTHLESS)
        *rate = 9;
    if (*rate) event->used = 1;
}

static inline unsigned field_web_militia_progress(struct FieldWebMilitia *event, uint16_t points, bool mobile)
{
    const uint8_t rate = mobile ? event->mobile_rate : event->rate;
    if (!rate) return points;
    uint8_t *remainder = mobile ? &event->mobile_remainder : &event->remainder;
    const unsigned scaled = (unsigned)points * rate + *remainder;
    *remainder = (uint8_t)(scaled % 10);
    return scaled / 10;
}

#endif
