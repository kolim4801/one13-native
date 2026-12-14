#include "hud_log.h"

#include <stddef.h>
#include <string.h>

static uint64_t oldest(const Ja2HudLog *log)
{
    return log->latest - log->count + 1;
}

static const Ja2HudLogEntry *at(const Ja2HudLog *log, uint64_t sequence)
{
    return &log->entries[(sequence - 1) % JA2_HUD_LOG_CAPACITY];
}

static bool matches(const Ja2HudLog *log, const Ja2HudLogEntry *entry)
{
    return log->filter == JA2_HUD_LOG_ALL || log->filter == entry->source ||
           (log->filter == JA2_HUD_LOG_URGENT && entry->urgent);
}

static uint64_t visible_end(const Ja2HudLog *log)
{
    if (!log->anchor)
        return log->latest;
    if (log->anchor >= oldest(log))
        return log->anchor;
    for (uint64_t position = oldest(log); position <= log->latest; ++position) {
        if (matches(log, at(log, position)))
            return position;
    }
    return log->latest;
}

void ja2_hud_log_clear(Ja2HudLog *log)
{
    log->count = 0;
    log->anchor = 0;
    log->filter = JA2_HUD_LOG_ALL;
    ++log->revision;
}

static void add_entry(Ja2HudLog *log, Ja2HudLogFilter source, bool urgent, unsigned minute,
                      unsigned color, const Ja2HudChar *text, Ja2HudLogSoldier soldier, Ja2HudLogSector sector)
{
    if (!text || !text[0])
        return;

    const uint64_t sequence = ++log->latest;
    Ja2HudLogEntry *entry = &log->entries[(sequence - 1) % JA2_HUD_LOG_CAPACITY];
    entry->source = source;
    entry->urgent = urgent;
    entry->sequence = sequence;
    entry->minute = minute;
    entry->color = color;
    entry->soldier = soldier;
    entry->sector = sector;
    size_t length = 0;
    while (length < JA2_HUD_LOG_TEXT - 1 && text[length])
        ++length;
    if (length && text[length - 1] >= 0xD800 && text[length - 1] <= 0xDBFF)
        --length;
    memcpy(entry->text, text, length * sizeof(*text));
    entry->text[length] = 0;
    if (log->count < JA2_HUD_LOG_CAPACITY)
        ++log->count;
    ++log->revision;
}

void ja2_hud_log_add(Ja2HudLog *log, Ja2HudLogFilter source, bool urgent,
                    unsigned minute, unsigned color, const Ja2HudChar *text, Ja2HudLogSoldier soldier)
{
    add_entry(log, source, urgent, minute, color, text, soldier, (Ja2HudLogSector){0});
}

bool ja2_hud_log_sector_valid(Ja2HudLogSector sector)
{
    return sector.x >= 1 && sector.x <= 16 && sector.y >= 1 && sector.y <= 16 &&
        sector.z >= 0 && sector.z <= 3;
}

void ja2_hud_log_add_at_sector(Ja2HudLog *log, bool urgent, unsigned minute, unsigned color,
                              const Ja2HudChar *text, Ja2HudLogSector sector)
{
    if (!ja2_hud_log_sector_valid(sector))
        sector = (Ja2HudLogSector){0};
    add_entry(log, JA2_HUD_LOG_STRATEGY, urgent, minute, color, text, (Ja2HudLogSoldier){0}, sector);
}

const Ja2HudLogEntry *ja2_hud_log_read(const Ja2HudLog *log, unsigned offset)
{
    for (uint64_t position = visible_end(log); position >= oldest(log); --position) {
        const Ja2HudLogEntry *entry = at(log, position);
        if (matches(log, entry) && offset-- == 0)
            return entry;
    }
    return NULL;
}

const Ja2HudLogEntry *ja2_hud_log_find(const Ja2HudLog *log, uint64_t sequence)
{
    return sequence >= oldest(log) && sequence <= log->latest ? at(log, sequence) : NULL;
}

void ja2_hud_log_filter(Ja2HudLog *log, Ja2HudLogFilter filter)
{
    if (log->filter == filter)
        return;
    log->filter = filter;
    log->anchor = 0;
    ++log->revision;
}

void ja2_hud_log_latest(Ja2HudLog *log)
{
    if (log->anchor) {
        log->anchor = 0;
        ++log->revision;
    }
}

void ja2_hud_log_scroll(Ja2HudLog *log, bool older)
{
    if (older) {
        const Ja2HudLogEntry *previous = ja2_hud_log_read(log, 1);
        if (previous) {
            if (!log->anchor)
                log->unread_after = log->latest;
            log->anchor = previous->sequence;
            ++log->revision;
        }
        return;
    }
    if (!log->anchor)
        return;

    uint64_t next = 0;
    for (uint64_t position = visible_end(log) + 1; position <= log->latest; ++position) {
        if (!matches(log, at(log, position)))
            continue;
        if (next) {
            log->anchor = next;
            if (next > log->unread_after)
                log->unread_after = next;
            ++log->revision;
            return;
        }
        next = position;
    }
    ja2_hud_log_latest(log);
}

unsigned ja2_hud_log_unread(const Ja2HudLog *log)
{
    if (!log->anchor)
        return 0;

    unsigned unread = 0;
    const uint64_t start = log->unread_after + 1 > oldest(log) ? log->unread_after + 1 : oldest(log);
    for (uint64_t position = start; position <= log->latest; ++position) {
        if (matches(log, at(log, position)))
            ++unread;
    }
    return unread;
}

Ja2HudLogLayout ja2_hud_log_layout(int width, int height, int hud_y, Ja2TacticalRect controls, bool full_wing)
{
    Ja2HudLogLayout layout = {0};
    if (!controls.w || controls.y != hud_y || controls.x < width / 2)
        return layout;

    const int wing = width - controls.x;
    const int spare = wing - controls.w;
    const int below = height - controls.y - controls.h - 4;
    if (full_wing) {
        if (wing < 208 || height - hud_y < 92)
            return layout;
        layout.panel = (Ja2TacticalRect){controls.x, hud_y, wing, height - hud_y};
    } else if (spare >= 208 && height - hud_y >= 92) {
        layout.panel = (Ja2TacticalRect){controls.x + controls.w + 4, hud_y, spare - 4, height - hud_y};
    } else if (wing >= 208 && below >= 60) {
        layout.panel = (Ja2TacticalRect){controls.x, controls.y + controls.h + 4, wing, below};
    } else {
        return layout;
    }

    const Ja2TacticalRect box = layout.panel;
    const int control_w = 62;
    const int filters = box.h >= 84 ? JA2_HUD_LOG_FILTERS : JA2_HUD_LOG_FILTERS - 1;
    const int filter_h = (box.h - 4) / filters;
    const int filter_x = box.x + box.w - control_w - 3;
    for (int i = 0; i < filters; ++i)
        layout.buttons[i] = (Ja2TacticalRect){filter_x, box.y + 2 + i * filter_h, control_w, filter_h - 2};
    const int footer = box.y + box.h - 20;
    layout.text = (Ja2TacticalRect){box.x + 5, box.y + 4, filter_x - box.x - 9, footer - box.y - 6};
    layout.buttons[JA2_HUD_LOG_OLDER] = (Ja2TacticalRect){box.x + 4, footer, 28, 17};
    layout.buttons[JA2_HUD_LOG_NEWER] = (Ja2TacticalRect){box.x + 35, footer, 28, 17};
    layout.buttons[JA2_HUD_LOG_LATEST] = (Ja2TacticalRect){box.x + 66, footer, filter_x - box.x - 70, 17};
    return layout;
}

static Ja2HudLogLayout log_sidebar(int width, int height)
{
    Ja2HudLogLayout layout = {0};
    if (width < 96 || height < 110)
        return layout;

    layout.panel = (Ja2TacticalRect){0, 0, width, height};
    if (width < 132 && height >= 158) {
        for (int i = 0; i < JA2_HUD_LOG_FILTERS; ++i)
            layout.buttons[i] = (Ja2TacticalRect){5, 6 + i * 20, width - 10, 18};
        const int footer = height - 49;
        const int half = (width - 13) / 2;
        layout.text = (Ja2TacticalRect){6, 88, width - 12, footer - 92};
        layout.buttons[JA2_HUD_LOG_OLDER] = (Ja2TacticalRect){5, footer, half, 20};
        layout.buttons[JA2_HUD_LOG_NEWER] = (Ja2TacticalRect){8 + half, footer, width - half - 13, 20};
        layout.buttons[JA2_HUD_LOG_LATEST] = (Ja2TacticalRect){5, footer + 23, width - 10, 21};
        return layout;
    }
    const int left_w = (width - 13) / 2;
    for (int i = 0; i < JA2_HUD_LOG_FILTERS; ++i) {
        const int right = i % 2;
        const int x = right ? left_w + 8 : 5;
        layout.buttons[i] = (Ja2TacticalRect){x, 6 + (i / 2) * 25,
                                             right ? width - x - 5 : left_w, 22};
    }

    const int footer = height - 27;
    layout.text = (Ja2TacticalRect){6, 58, width - 12, footer - 62};
    layout.buttons[JA2_HUD_LOG_OLDER] = (Ja2TacticalRect){5, footer, 23, 22};
    layout.buttons[JA2_HUD_LOG_NEWER] = (Ja2TacticalRect){31, footer, 23, 22};
    layout.buttons[JA2_HUD_LOG_LATEST] = (Ja2TacticalRect){57, footer, width - 62, 22};
    return layout;
}

Ja2HudLogLayout ja2_hud_log_sidebar_layout(int width, int height, int inset_top)
{
    Ja2HudLogLayout layout = log_sidebar(width, height - inset_top);
    if (layout.panel.w && inset_top > 0) {
        layout.panel.y += inset_top;
        layout.text.y += inset_top;
        for (int i = 0; i < JA2_HUD_LOG_CONTROLS; ++i)
            layout.buttons[i].y += inset_top;
    }
    return layout;
}

static bool contains(Ja2TacticalRect rect, int x, int y)
{
    return x >= rect.x && x < rect.x + rect.w && y >= rect.y && y < rect.y + rect.h;
}

int ja2_hud_log_hit(const Ja2HudLogLayout *layout, int x, int y)
{
    if (!contains(layout->panel, x, y))
        return -1;
    for (int i = 0; i < JA2_HUD_LOG_CONTROLS; ++i) {
        if (contains(layout->buttons[i], x, y))
            return i;
    }
    return JA2_HUD_LOG_BACKGROUND;
}

uint64_t ja2_hud_log_row_hit(Ja2TacticalRect text, int pitch, const uint64_t *rows,
                             unsigned count, int x, int y)
{
    if (pitch <= 0 || !contains(text, x, y))
        return 0;
    const unsigned row = (y - text.y) / pitch;
    return row < count ? rows[row] : 0;
}
