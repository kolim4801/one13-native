#include "FieldWebClock.h"

#include <assert.h>
#include <string.h>

static void verify_daily_schedule(void)
{
    unsigned frequency[6] = {0};
    bool hours[24] = {false};
    unsigned different_runs = 0;
    for (uint32_t day = 1; day <= 1000; ++day) {
        struct FieldWebDay day_plan = field_web_day(81, 401, day, 0);
        const struct FieldWebDay replay = field_web_day(81, 401, day, 0);
        const struct FieldWebDay other_run = field_web_day(81, 402, day, 0);
        assert(day_plan.count == replay.count);
        assert(memcmp(day_plan.minute, replay.minute, sizeof day_plan.minute) == 0);
        different_runs += day_plan.count != other_run.count ||
            memcmp(day_plan.minute, other_run.minute, sizeof day_plan.minute) != 0;
        assert(day_plan.count >= 1 && day_plan.count <= 5);
        ++frequency[day_plan.count];
        for (unsigned slot = 0; slot < day_plan.count; ++slot) {
            const unsigned minute = day_plan.minute[slot];
            assert(minute < 1440);
            hours[minute / 60] = true;
            if (slot) assert(day_plan.minute[slot - 1] / 60 < minute / 60);
        }
    }
    assert(different_runs >= 980);
    for (unsigned hour = 0; hour < 24; ++hour) assert(hours[hour]);
    assert(frequency[1] + frequency[2] > 660);
    assert(frequency[3] > frequency[4] && frequency[4] > frequency[5] && frequency[5] > 0);
}

static void verify_partial_day(void)
{
    for (uint64_t run = 1; run <= 100; ++run) {
        const struct FieldWebDay day = field_web_day(28, run, 1, 1421);
        assert(day.count == 1 && day.minute[0] >= 1421 && day.minute[0] < 1440);
        assert(field_web_next_minute(28, run, 1440 + 1421, 1440 + 1420) == 1440u + day.minute[0]);
        const uint32_t next = field_web_next_minute(28, run, 1440 + 1421, 1440 + day.minute[0]);
        assert(next >= 2880 && next < 4320);
    }
}

static void verify_order(void)
{
    uint32_t previous = 1439;
    unsigned posts[31] = {0};
    for (;;) {
        uint32_t next = field_web_next_minute(27, 482, 1440, previous);
        assert(next > previous);
        if (next >= 31 * 1440) break;
        ++posts[next / 1440];
        previous = next;
    }
    for (unsigned day = 1; day < 31; ++day) {
        assert(posts[day] == field_web_day(27, 482, day, 0).count);
    }
    assert(field_web_next_minute(27, 482, 1440, UINT32_MAX) == UINT32_MAX);
}

static void verify_dormant_thread_window(void)
{
    const uint32_t published = 1800;
    const uint32_t week = 7 * FIELD_WEB_MINUTES_PER_DAY;
    const uint32_t limit = 60 * FIELD_WEB_MINUTES_PER_DAY;
    assert(!field_web_forum_reply_due(published - 1, published, true));
    assert(!field_web_forum_reply_due(published + week - 1, published, true));
    assert(field_web_forum_reply_due(published + week, published, true));
    assert(field_web_forum_reply_due(published + limit, published, true));
    assert(!field_web_forum_reply_due(published + limit + 1, published, true));
    assert(!field_web_forum_reply_due(published + 59, published, false));
    assert(field_web_forum_reply_due(published + 60, published, false));
    assert(!field_web_forum_reply_due(published + 3 * FIELD_WEB_MINUTES_PER_DAY + 1, published, false));
}

int main(void)
{
    verify_daily_schedule();
    verify_partial_day();
    verify_order();
    verify_dormant_thread_window();
}
