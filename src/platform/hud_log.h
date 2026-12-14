#ifndef JA2_HUD_LOG_H
#define JA2_HUD_LOG_H

#include "tactical_actions.h"
#include <limits.h>
#ifndef __cplusplus
typedef uint_least16_t Ja2HudChar;
#else
typedef char16_t Ja2HudChar;
extern "C" {
#endif

#define JA2_HUD_LOG_CAPACITY 96
#define JA2_HUD_LOG_TEXT 512
#define JA2_HUD_LOG_UNKNOWN_MINUTE UINT_MAX

typedef enum {
    JA2_HUD_LOG_ALL,
    JA2_HUD_LOG_COMBAT,
    JA2_HUD_LOG_STRATEGY,
    JA2_HUD_LOG_URGENT,
    JA2_HUD_LOG_FILTERS
} Ja2HudLogFilter;

typedef struct {
    unsigned id, instance;
} Ja2HudLogSoldier;

typedef struct {
    int x, y, z;
} Ja2HudLogSector;

typedef struct {
    uint64_t sequence;
    unsigned minute, color;
    Ja2HudLogFilter source;
    bool urgent;
    Ja2HudLogSoldier soldier;
    Ja2HudLogSector sector;
    Ja2HudChar text[JA2_HUD_LOG_TEXT];
} Ja2HudLogEntry;

typedef struct {
    Ja2HudLogEntry entries[JA2_HUD_LOG_CAPACITY];
    uint64_t latest, anchor, unread_after;
    unsigned count, revision;
    Ja2HudLogFilter filter;
} Ja2HudLog;

void ja2_hud_log_clear(Ja2HudLog *log);
void ja2_hud_log_add(Ja2HudLog *log, Ja2HudLogFilter source, bool urgent,
                    unsigned minute, unsigned color, const Ja2HudChar *text, Ja2HudLogSoldier soldier);
bool ja2_hud_log_sector_valid(Ja2HudLogSector sector);
void ja2_hud_log_add_at_sector(Ja2HudLog *log, bool urgent, unsigned minute, unsigned color,
                              const Ja2HudChar *text, Ja2HudLogSector sector);
void ja2_hud_log_filter(Ja2HudLog *log, Ja2HudLogFilter filter);
void ja2_hud_log_scroll(Ja2HudLog *log, bool older);
void ja2_hud_log_latest(Ja2HudLog *log);
unsigned ja2_hud_log_unread(const Ja2HudLog *log);
const Ja2HudLogEntry *ja2_hud_log_read(const Ja2HudLog *log, unsigned offset);
const Ja2HudLogEntry *ja2_hud_log_find(const Ja2HudLog *log, uint64_t sequence);

enum { JA2_HUD_LOG_OLDER = JA2_HUD_LOG_FILTERS, JA2_HUD_LOG_NEWER, JA2_HUD_LOG_LATEST,
       JA2_HUD_LOG_CONTROLS, JA2_HUD_LOG_BACKGROUND = JA2_HUD_LOG_CONTROLS };

typedef struct {
    Ja2TacticalRect panel, text;
    Ja2TacticalRect buttons[JA2_HUD_LOG_CONTROLS];
} Ja2HudLogLayout;

Ja2HudLogLayout ja2_hud_log_layout(int width, int height, int hud_y, Ja2TacticalRect controls, bool full_wing);
Ja2HudLogLayout ja2_hud_log_sidebar_layout(int width, int height, int inset_top);
int ja2_hud_log_hit(const Ja2HudLogLayout *layout, int x, int y);
uint64_t ja2_hud_log_row_hit(Ja2TacticalRect text, int pitch, const uint64_t *rows,
                             unsigned count, int x, int y);

#ifdef __cplusplus
}
#endif
#endif
