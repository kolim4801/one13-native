#ifndef JA2_STRATEGY_SIDE_GAME_H
#define JA2_STRATEGY_SIDE_GAME_H

#include "side_fields.h"
#include "strategy_actions.h"

unsigned ja2_strategy_field_update(int width, int height);
unsigned ja2_strategy_field_actions();
bool ja2_strategy_field_render(uint32_t surface);
bool ja2_strategy_field_pointer(Ja2SidePointerEvent phase, int x, int y, uintptr_t device, bool allowed);
void ja2_strategy_field_hide();
void ja2_strategy_field_cancel_pointer();
bool ja2_strategy_field_pointer_captured_device(uintptr_t *device);
int ja2_strategy_sector_update(int width, int height, unsigned &revision);
void ja2_strategy_sector_render(uint32_t surface, int width, int height);
void ja2_strategy_draw_map_button(Ja2StrategyActionRect rect, const char16_t *value, bool pressed, bool enabled, bool highlight);
void ja2_strategy_theme_stock_panel(uint32_t object, const char *path, const char *compact_path);
uint32_t ja2_strategy_load_mobile_border(uint32_t campaign_border, const char *path);
bool ja2_strategy_load_atlas(uint32_t *surface, unsigned grid_x, unsigned grid_y);

#endif
