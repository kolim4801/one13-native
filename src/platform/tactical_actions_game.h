#ifndef JA2_TACTICAL_ACTIONS_GAME_H
#define JA2_TACTICAL_ACTIONS_GAME_H

#include "tactical_actions.h"
#include "hud_art.h"
#include <cstddef>

struct TacticalAidRoute;

constexpr int JA2_HUD_PANEL_RIM = 4;

void ja2_tactical_actions_render();
int ja2_tactical_actions_popup_bottom(int x, int width, int bottom);
bool ja2_tactical_actions_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed);
bool ja2_tactical_modal_popup_open();
bool ja2_tactical_modal_abandon_pointer(Ja2TacticalPointer phase, Ja2TacticalPointerDevice device);
bool ja2_tactical_consume_abandoned_pointer(Ja2TacticalPointer phase, Ja2TacticalPointerDevice device);
void ja2_tactical_modal_popup_opened();
void ja2_tactical_modal_popup_closed();
bool ja2_tactical_lock_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed);
void ja2_tactical_cancel_lock_pointer();
bool ja2_tactical_lock_pointer_captured_device(uintptr_t *device);
void ja2_tactical_actions_cancel_pointer();
void ja2_tactical_actions_leave();
void ja2_tactical_actions_clear_for_scroll();
void ja2_tactical_cancel_reload_for(unsigned soldier_instance);
void ja2_tactical_focus_soldier(unsigned id, unsigned instance);
struct Ja2TacticalLogAid {
    unsigned helper = 0;
    int ap = 0;
    const char16_t *problem = nullptr;
    bool approach = false;

    bool ready() const { return helper && !problem; }
    bool operator==(const Ja2TacticalLogAid &other) const
    {
        return helper == other.helper && ap == other.ap && problem == other.problem && approach == other.approach;
    }
};
Ja2TacticalLogAid ja2_tactical_log_aid(unsigned id, unsigned instance);
bool ja2_tactical_start_log_aid(unsigned id, unsigned instance, const Ja2TacticalLogAid &shown);
TacticalAidRoute ja2_tactical_quote_log_aid(unsigned id, unsigned instance);
bool ja2_tactical_confirm_log_aid(const TacticalAidRoute &route);
bool ja2_tactical_hud_skin_ready();
void ja2_tactical_hud_team_art(const char *path, uint32_t sprite, uint32_t backing);
uint16_t ja2_tactical_hud_team_color();
uint16_t ja2_tactical_hud_map_color();
void ja2_tactical_hud_map_theme(uint32_t sprite);
void ja2_tactical_hud_panel(uint32_t surface, Ja2TacticalRect box);
bool ja2_tactical_hud_panel_rim(uint16_t *pixels, std::size_t stride, Ja2TacticalRect box);
void ja2_tactical_hud_side_backing(const Ja2HudArtSurface &target);
bool ja2_tactical_hud_button(uint32_t surface, Ja2TacticalRect box, bool pressed, bool use_map_theme = false);
int ja2_tactical_sidebar_height(int width);
unsigned ja2_tactical_sidebar_update(int width, int height);
bool ja2_tactical_sidebar_render(uint32_t surface);
bool ja2_tactical_sidebar_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed, bool over_game);
void ja2_tactical_sidebar_hide();
void ja2_tactical_sidebar_cancel_pointer();
bool ja2_tactical_command_sidebar_pointer(Ja2TacticalPointer phase, Ja2TacticalPointerDevice device);

#endif
