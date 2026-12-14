/* JA2 Native Port field web posting schedule in strategic game minutes. */
#ifndef JA2N_FIELD_WEB_CLOCK_H
#define JA2N_FIELD_WEB_CLOCK_H

#include "FieldWebProfile.h"

enum { FIELD_WEB_MINUTES_PER_DAY = 1440, FIELD_WEB_POSTS_PER_DAY = 5 };
enum {
    FIELD_WEB_ACTIVE_REPLY_MINUTES = 3 * FIELD_WEB_MINUTES_PER_DAY,
    FIELD_WEB_ARCHIVE_REPLY_MINUTES = 60 * FIELD_WEB_MINUTES_PER_DAY
};

static inline bool field_web_forum_reply_due(uint32_t now, uint32_t previous, bool dormant)
{
    if (now < previous) return false;
    const uint32_t age = now - previous;
    if (dormant) return age >= 7 * FIELD_WEB_MINUTES_PER_DAY && age <= FIELD_WEB_ARCHIVE_REPLY_MINUTES;
    return age >= 60 && age <= FIELD_WEB_ACTIVE_REPLY_MINUTES;
}

struct FieldWebDay {
    unsigned count;
    uint16_t minute[FIELD_WEB_POSTS_PER_DAY];
};

static inline uint64_t field_web_clock_draw(uint64_t *state)
{
    *state += UINT64_C(0x9e3779b97f4a7c15);
    return field_web_forum_rank(*state);
}

static inline struct FieldWebDay field_web_day(uint64_t campaign, uint64_t run,
                                              uint32_t day, unsigned first_minute)
{
    struct FieldWebDay plan = {0, {0}};
    if (first_minute >= FIELD_WEB_MINUTES_PER_DAY) return plan;

    uint64_t state = field_web_forum_rank(campaign) ^ field_web_forum_rank(run) ^
                     field_web_forum_rank(day);
    const unsigned roll = (unsigned)(field_web_clock_draw(&state) % 100);
    const unsigned weights[] = {36, 72, 88, 96, 100};
    while (roll >= weights[plan.count]) ++plan.count;
    ++plan.count;

    const unsigned first_hour = first_minute / 60;
    const unsigned hours_available = 24 - first_hour;
    if (plan.count > hours_available) plan.count = hours_available;
    unsigned hours[24];
    for (unsigned index = 0; index < hours_available; ++index)
        hours[index] = first_hour + index;

    for (unsigned index = 0; index < plan.count; ++index) {
        const unsigned draw = index + (unsigned)(field_web_clock_draw(&state) % (hours_available - index));
        const unsigned hour = hours[draw];
        hours[draw] = hours[index];
        const unsigned start = hour == first_hour ? first_minute % 60 : 0;
        const uint16_t minute = (uint16_t)(60 * hour + start + field_web_clock_draw(&state) % (60 - start));
        unsigned slot = index;
        while (slot && plan.minute[slot - 1] > minute) {
            plan.minute[slot] = plan.minute[slot - 1];
            --slot;
        }
        plan.minute[slot] = minute;
    }
    return plan;
}

/* Find the next scheduled post strictly after the last processed game minute. */
static inline uint32_t field_web_next_minute(uint64_t campaign, uint64_t run,
                                            uint32_t start, uint32_t previous)
{
    if (previous == UINT32_MAX) return UINT32_MAX;
    const uint32_t first = previous + 1 > start ? previous + 1 : start;
    const uint32_t first_day = first / FIELD_WEB_MINUTES_PER_DAY;
    for (uint32_t day = first_day; day <= first_day + 1; ++day) {
        const unsigned from = day == start / FIELD_WEB_MINUTES_PER_DAY
            ? start % FIELD_WEB_MINUTES_PER_DAY : 0;
        const struct FieldWebDay plan = field_web_day(campaign, run, day, from);
        for (unsigned slot = 0; slot < plan.count; ++slot) {
            const uint64_t due = (uint64_t)day * FIELD_WEB_MINUTES_PER_DAY + plan.minute[slot];
            if (due >= first) return due < UINT32_MAX ? (uint32_t)due : UINT32_MAX;
        }
    }
    return UINT32_MAX;
}

#endif
