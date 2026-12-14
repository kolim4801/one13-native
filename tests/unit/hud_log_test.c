#include "hud_log.h"

#include <assert.h>

static void check_sector_entries(void)
{
    static Ja2HudLog log;
    const Ja2HudLogSector target = {16, 16, 3};
    assert(ja2_hud_log_sector_valid(target));
    assert(!ja2_hud_log_sector_valid((Ja2HudLogSector){0, 1, 0}));
    assert(!ja2_hud_log_sector_valid((Ja2HudLogSector){1, 17, 0}));
    assert(!ja2_hud_log_sector_valid((Ja2HudLogSector){1, 1, -1}));
    assert(!ja2_hud_log_sector_valid((Ja2HudLogSector){1, 1, 4}));

    ja2_hud_log_add_at_sector(&log, true, 430, 10, u"Known sector warning", target);
    const uint64_t linked_sequence = log.latest;
    const Ja2HudLogEntry *linked = ja2_hud_log_find(&log, linked_sequence);
    assert(linked && linked->source == JA2_HUD_LOG_STRATEGY && linked->urgent);
    assert(linked->sector.x == 16 && linked->sector.y == 16 && linked->sector.z == 3 && !linked->soldier.instance);
    ja2_hud_log_add_at_sector(&log, false, 431, 20, u"Invalid coordinates", (Ja2HudLogSector){3, 5, 8});
    assert(!ja2_hud_log_sector_valid(ja2_hud_log_read(&log, 0)->sector));
    for (unsigned i = 1; i < JA2_HUD_LOG_CAPACITY; ++i)
        ja2_hud_log_add(&log, JA2_HUD_LOG_STRATEGY, false, 432, 20, u"Text only B13", (Ja2HudLogSoldier){0});
    assert(!ja2_hud_log_find(&log, linked_sequence));
    assert(!ja2_hud_log_sector_valid(ja2_hud_log_read(&log, 0)->sector));
}

int main(void)
{
    check_sector_entries();
    static Ja2HudLog log;
    ja2_hud_log_clear(&log);
    assert(!ja2_hud_log_read(&log, 0));
    const Ja2HudLogSoldier none = {0}, patient = {7, 42};
    ja2_hud_log_add(&log, JA2_HUD_LOG_COMBAT, false, 420, 10, u"First tactical entry", none);
    ja2_hud_log_add(&log, JA2_HUD_LOG_STRATEGY, false, 421, 20, u"First strategy entry", none);
    ja2_hud_log_add(&log, JA2_HUD_LOG_COMBAT, true, 422, 30, u"Urgent tactical entry", patient);
    const uint64_t urgent_sequence = log.latest;
    const Ja2HudLogEntry *link = ja2_hud_log_find(&log, urgent_sequence);
    assert(link && link->soldier.id == 7 && link->soldier.instance == 42);
    assert(ja2_hud_log_read(&log, 0)->color == 30);
    ja2_hud_log_scroll(&log, true);
    assert(ja2_hud_log_read(&log, 0)->color == 20);
    assert(ja2_hud_log_unread(&log) == 0);
    ja2_hud_log_add(&log, JA2_HUD_LOG_STRATEGY, false, 423, 40, u"Second strategy entry", none);
    assert(ja2_hud_log_read(&log, 0)->color == 20);
    assert(ja2_hud_log_unread(&log) == 1);
    ja2_hud_log_scroll(&log, false);
    assert(ja2_hud_log_read(&log, 0)->color == 30);
    ja2_hud_log_latest(&log);
    assert(ja2_hud_log_read(&log, 0)->color == 40 && ja2_hud_log_unread(&log) == 0);
    ja2_hud_log_filter(&log, JA2_HUD_LOG_URGENT);
    assert(ja2_hud_log_read(&log, 0)->source == JA2_HUD_LOG_COMBAT && !ja2_hud_log_read(&log, 1));
    ja2_hud_log_filter(&log, JA2_HUD_LOG_STRATEGY);
    assert(ja2_hud_log_read(&log, 0)->color == 40 && ja2_hud_log_read(&log, 1)->color == 20);
    ja2_hud_log_scroll(&log, true);
    ja2_hud_log_add(&log, JA2_HUD_LOG_COMBAT, false, 423, 50, u"Unmatched event", none);
    assert(ja2_hud_log_unread(&log) == 0);
    for (unsigned i = 0; i < JA2_HUD_LOG_CAPACITY; ++i)
        ja2_hud_log_add(&log, JA2_HUD_LOG_STRATEGY, false, 425, i, u"Ring wrap", none);
    assert(log.count == JA2_HUD_LOG_CAPACITY && ja2_hud_log_read(&log, 0)->color == 0);
    assert(ja2_hud_log_unread(&log) == JA2_HUD_LOG_CAPACITY);
    assert(!ja2_hud_log_find(&log, urgent_sequence));
    assert(!ja2_hud_log_find(&log, log.latest + 1));
    assert(!ja2_hud_log_find(&log, log.latest)->soldier.instance);

    const Ja2TacticalRect text = {10, 20, 90, 50};
    const uint64_t rows[] = {0, 4, 4}; // The linked entry wraps onto two lines.
    assert(!ja2_hud_log_row_hit(text, 10, rows, 3, 10, 29));
    assert(ja2_hud_log_row_hit(text, 10, rows, 3, 10, 30) == 4);
    assert(ja2_hud_log_row_hit(text, 10, rows, 3, 99, 49) == 4);
    assert(!ja2_hud_log_row_hit(text, 10, rows, 3, 50, 50));
    assert(!ja2_hud_log_row_hit(text, 10, rows, 3, 100, 30));

    Ja2HudLogLayout layout = ja2_hud_log_layout(640, 480, 360, (Ja2TacticalRect){230, 306, 240, 54}, false);
    assert(!layout.panel.w);
    layout = ja2_hud_log_layout(1920, 1080, 960, (Ja2TacticalRect){1472, 960, 240, 54}, false);
    assert(layout.panel.w && layout.panel.x >= 1712);
    assert(layout.text.x < layout.buttons[JA2_HUD_LOG_ALL].x);
    assert(ja2_hud_log_hit(&layout, 1500, 978) == -1);
    assert(ja2_hud_log_hit(&layout, layout.buttons[JA2_HUD_LOG_LATEST].x + 1,
                           layout.buttons[JA2_HUD_LOG_LATEST].y + 1) == JA2_HUD_LOG_LATEST);

    layout = ja2_hud_log_layout(1280, 720, 600, (Ja2TacticalRect){1040, 600, 240, 54}, true);
    assert(layout.panel.x == 1040 && layout.panel.w == 240 && layout.panel.h == 120);
    assert(ja2_hud_log_hit(&layout, 1039, 605) == -1);
    for (int i = 0; i < JA2_HUD_LOG_CONTROLS; ++i) {
        const Ja2TacticalRect button = layout.buttons[i];
        assert(button.w && button.h);
        assert(ja2_hud_log_hit(&layout, button.x + button.w / 2, button.y + button.h / 2) == i);
    }

    layout = ja2_hud_log_sidebar_layout(95, 220, 0);
    assert(!layout.panel.w);
    layout = ja2_hud_log_sidebar_layout(96, 220, 0);
    assert(layout.buttons[JA2_HUD_LOG_STRATEGY].w >= 80);
    assert(layout.buttons[JA2_HUD_LOG_LATEST].w >= 80);
    assert(layout.text.h >= 40);
    assert(layout.buttons[JA2_HUD_LOG_LATEST].y > layout.buttons[JA2_HUD_LOG_NEWER].y);
    layout = ja2_hud_log_sidebar_layout(161, 311, 0);
    assert(layout.panel.w == 161 && layout.panel.h == 311);
    assert(layout.text.y > layout.buttons[JA2_HUD_LOG_URGENT].y + layout.buttons[JA2_HUD_LOG_URGENT].h);
    assert(layout.text.y + layout.text.h < layout.buttons[JA2_HUD_LOG_LATEST].y);
    assert(ja2_hud_log_hit(&layout, -1, 23) == -1);
    assert(ja2_hud_log_hit(&layout, 161, 23) == -1);
    for (int i = 0; i < JA2_HUD_LOG_CONTROLS; ++i) {
        const Ja2TacticalRect box = layout.buttons[i];
        assert(box.w > 0 && box.h > 0);
        assert(ja2_hud_log_hit(&layout, box.x + box.w / 2, box.y + box.h / 2) == i);
    }

    layout = ja2_hud_log_sidebar_layout(96, 250, 64);
    assert(layout.panel.y == 64 && layout.panel.h == 186);
    assert(ja2_hud_log_hit(&layout, 50, 20) == -1);
    assert(ja2_hud_log_hit(&layout, 15, 71) == JA2_HUD_LOG_ALL);
    assert(layout.buttons[JA2_HUD_LOG_LATEST].y + layout.buttons[JA2_HUD_LOG_LATEST].h <= 250);
}
