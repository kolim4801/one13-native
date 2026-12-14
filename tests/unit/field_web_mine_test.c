#include "FieldWebMine.h"

#include <assert.h>
#include <stddef.h>

int main(void)
{
    uint8_t bytes[FIELD_WEB_MINE_SIZE] = {0};
    assert(field_web_mine_load(bytes).rate == 0);
    struct FieldWebMinePledge pledge = {45000, 0, 15, FIELD_WEB_MINE_REPAIR, false};

    /* Two unequal contributions from a deposit subject to aggregate rounding. */
    const uint32_t first = field_web_mine_cumulative_share(101, 305, 228);
    const uint32_t second = field_web_mine_cumulative_share(305, 305, 228) - first;
    assert(first == 75 && second == 153);
    assert(field_web_mine_cumulative_share(UINT64_C(1) << 39, UINT64_C(1) << 40, INT32_MAX) == INT32_MAX / 2);

    field_web_mine_record_shift(&pledge, first);
    field_web_mine_record_shift(&pledge, second);
    field_web_mine_save(bytes, pledge);
    pledge = field_web_mine_load(bytes);
    assert(pledge.producing && pledge.due == 45000 && pledge.rate == 15 &&
           pledge.goal == FIELD_WEB_MINE_REPAIR && pledge.credited == 228);
    assert(field_web_mine_due_amount(pledge) == 34);
    field_web_mine_record_shift(&pledge, 0);
    assert(!pledge.producing && field_web_mine_due_amount(pledge) == 0);
    field_web_mine_record_shift(&pledge, 100);
    assert(pledge.producing && pledge.credited == 100 && field_web_mine_due_amount(pledge) == 15);
    field_web_mine_record_shift(&pledge, INT32_MAX);
    assert(pledge.credited == INT32_MAX);
    bytes[2] |= 0x80;
    assert(field_web_mine_load(bytes).rate == 0);

    /* 1. field_web_mine_reallocate(NULL, 10, FIELD_WEB_MINE_MEDICINE) == false */
    assert(field_web_mine_reallocate(NULL, 10, FIELD_WEB_MINE_MEDICINE) == false);

    /* 2. Inactive pledge (rate == 0) rejected */
    struct FieldWebMinePledge inactive = {45000, 0, 0, FIELD_WEB_MINE_MEDICINE, false};
    assert(!field_web_mine_reallocate(&inactive, 10, FIELD_WEB_MINE_MEDICINE));

    /* 3. Active pledge preserves due, credited, producing on invalid rates (0, 7, 20) and invalid goal, returning false */
    struct FieldWebMinePledge active = {45000, 100, 10, FIELD_WEB_MINE_MEDICINE, true};
    struct FieldWebMinePledge snapshot = active;
    assert(field_web_mine_reallocate(&active, 0, FIELD_WEB_MINE_MEDICINE) == false);
    assert(active.due == snapshot.due && active.credited == snapshot.credited && active.producing == snapshot.producing && active.rate == snapshot.rate && active.goal == snapshot.goal);
    assert(field_web_mine_reallocate(&active, 7, FIELD_WEB_MINE_MEDICINE) == false);
    assert(active.due == snapshot.due && active.credited == snapshot.credited && active.producing == snapshot.producing && active.rate == snapshot.rate && active.goal == snapshot.goal);
    assert(field_web_mine_reallocate(&active, 20, FIELD_WEB_MINE_MEDICINE) == false);
    assert(active.due == snapshot.due && active.credited == snapshot.credited && active.producing == snapshot.producing && active.rate == snapshot.rate && active.goal == snapshot.goal);
    assert(field_web_mine_reallocate(&active, 10, FIELD_WEB_MINE_TRAINING + 1) == false);
    assert(active.due == snapshot.due && active.credited == snapshot.credited && active.producing == snapshot.producing && active.rate == snapshot.rate && active.goal == snapshot.goal);

    /* 4. Valid reallocation on active pledge (rate -> 15, goal -> FIELD_WEB_MINE_TRAINING, and rate -> 5, goal -> FIELD_WEB_MINE_MEDICINE) */
    assert(field_web_mine_reallocate(&active, 15, FIELD_WEB_MINE_TRAINING) == true);
    assert(active.rate == 15 && active.goal == FIELD_WEB_MINE_TRAINING);
    uint32_t due_after_1 = field_web_mine_due_amount(active);

    field_web_mine_save(bytes, active);
    struct FieldWebMinePledge loaded = field_web_mine_load(bytes);
    assert(loaded.due == active.due && loaded.credited == active.credited && loaded.producing == active.producing && loaded.rate == active.rate && loaded.goal == active.goal);

    assert(field_web_mine_reallocate(&active, 5, FIELD_WEB_MINE_MEDICINE) == true);
    assert(active.rate == 5 && active.goal == FIELD_WEB_MINE_MEDICINE);
    uint32_t due_after_2 = field_web_mine_due_amount(active);
    assert(due_after_1 == 15);
    assert(due_after_2 == 5);

    field_web_mine_save(bytes, active);
    loaded = field_web_mine_load(bytes);
    assert(loaded.due == active.due && loaded.credited == active.credited && loaded.producing == active.producing && loaded.rate == active.rate && loaded.goal == active.goal);

    return 0;
}
