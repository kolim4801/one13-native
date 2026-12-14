/* JA2 Native Port voluntary monthly contributions from credited mine income. */
#ifndef JA2N_FIELD_WEB_MINE_H
#define JA2N_FIELD_WEB_MINE_H

#include <stdbool.h>
#include <stdint.h>

enum { FIELD_WEB_MINE_SIZE = 11, FIELD_WEB_MINE_MONTH = 30 * 1440 };
enum FieldWebMineGoal { FIELD_WEB_MINE_MEDICINE, FIELD_WEB_MINE_REPAIR, FIELD_WEB_MINE_TRAINING };

struct FieldWebMinePledge {
    uint32_t due;
    uint32_t credited;
    uint8_t rate;
    uint8_t goal;
    bool producing;
};

static inline struct FieldWebMinePledge field_web_mine_load(const uint8_t *bytes)
{
    struct FieldWebMinePledge pledge = {0, 0, 0, 0, false};
    if (bytes[0] != 0x4d || bytes[1] != 0xf1 || !(bytes[2] & 3) ||
        (bytes[2] & 12) == 12 || (bytes[2] & 0xe0))
        return pledge;
    pledge.rate = (uint8_t)((bytes[2] & 3) * 5);
    pledge.goal = (uint8_t)((bytes[2] >> 2) & 3);
    pledge.producing = (bytes[2] & 16) != 0;
    for (unsigned i = 0; i < 4; ++i) {
        pledge.due |= (uint32_t)bytes[3 + i] << (8 * i);
        pledge.credited |= (uint32_t)bytes[7 + i] << (8 * i);
    }
    if (pledge.due < FIELD_WEB_MINE_MONTH || pledge.credited > INT32_MAX ||
        (!pledge.producing && pledge.credited)) {
        const struct FieldWebMinePledge empty = {0, 0, 0, 0, false};
        return empty;
    }
    return pledge;
}

static inline void field_web_mine_save(uint8_t *bytes, struct FieldWebMinePledge pledge)
{
    bytes[0] = 0x4d;
    bytes[1] = 0xf1;
    bytes[2] = (uint8_t)(pledge.rate / 5 | pledge.goal << 2 | (pledge.producing ? 16 : 0));
    for (unsigned i = 0; i < 4; ++i) {
        bytes[3 + i] = (uint8_t)(pledge.due >> (8 * i));
        bytes[7 + i] = (uint8_t)(pledge.credited >> (8 * i));
    }
}

static inline void field_web_mine_record_shift(struct FieldWebMinePledge *pledge, uint32_t credited)
{
    pledge->producing = credited != 0;
    if (!credited) pledge->credited = 0;
    else if (credited > INT32_MAX - pledge->credited) pledge->credited = INT32_MAX;
    else pledge->credited += credited;
}

static inline int32_t field_web_mine_due_amount(struct FieldWebMinePledge pledge)
{
    return (int32_t)(((uint64_t)pledge.credited * pledge.rate) / 100);
}

static inline bool field_web_mine_reallocate(struct FieldWebMinePledge *pledge, unsigned rate, unsigned goal)
{
    if (!pledge || !pledge->rate || (rate != 5u && rate != 10u && rate != 15u) ||
        goal > FIELD_WEB_MINE_TRAINING) {
        return false;
    }
    pledge->rate = (uint8_t)rate;
    pledge->goal = (uint8_t)goal;
    return true;
}

/* Rounding against successive cumulative shares assigns every credited dollar once,
   after the ordinary aggregate deposit has applied all campaign modifiers. */
static inline uint32_t field_web_mine_cumulative_share(uint64_t subtotal, uint64_t positive_total,
                                                       uint32_t credited)
{
    if (!positive_total) return 0;
    return (uint32_t)(((__uint128_t)subtotal * credited) / positive_total);
}

#endif
