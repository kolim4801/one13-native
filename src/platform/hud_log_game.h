#ifndef JA2_HUD_LOG_GAME_H
#define JA2_HUD_LOG_GAME_H

#include "hud_log.h"

struct SOLDIERTYPE;

void ja2_hud_log_native(const char16_t *text, unsigned color, unsigned priority, bool strategic,
                        Ja2HudLogSector sector = {});
void ja2_hud_log_native_history(const char16_t *text, unsigned color, unsigned priority);
void ja2_hud_log_shot_interrupted(const char16_t *merc);
void ja2_hud_log_bleeding(SOLDIERTYPE &soldier);
void ja2_hud_log_native_clear();
bool ja2_hud_log_has_ready_aid(unsigned id, unsigned instance);
void ja2_hud_log_render(Ja2TacticalRect controls, int hud_y, bool full_wing,
                        void (*draw_panel)(Ja2TacticalRect), bool (*draw_button)(Ja2TacticalRect, bool));
bool ja2_hud_log_aid_preview_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed);
bool ja2_hud_log_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed);
bool ja2_hud_log_pointer_captured(uintptr_t device);
bool ja2_hud_log_pointer_captured_device(uintptr_t *device);
bool ja2_hud_log_side_pointer_captured_device(uintptr_t *device);
uint64_t ja2_hud_log_side_revision();
void ja2_hud_log_side_render(uint32_t surface, const Ja2HudLogLayout &layout, bool strategic = false);
bool ja2_hud_log_side_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed, bool strategic = false);
void ja2_hud_log_side_hide();
void ja2_hud_log_side_cancel_pointer();
void ja2_hud_log_cancel_pointer();
void ja2_hud_log_render_aid_path();
void ja2_hud_log_leave();

#endif
