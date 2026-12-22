#include "side_fields.h"
#include "hud_art.h"
#include "hud_log_game.h"
#include "ja2_etrle.h"
#include "tactical_actions_game.h"
#include "strategy_side_game.h"
#include "strategy_actions_game.h"

#include "Types.h"
#include "GameSettings.h"
#include "Game Clock.h"
#include "Interface Panels.h"
#include "Interface.h"
#include "Map Information.h"
#include "Map Screen Interface.h"
#include "Map Screen Interface Map.h"
#include "Map Screen Interface Map Inventory.h"
#include "screenids.h"
#include "strategicmap.h"
#include "vobject.h"
#include "vsurface.h"
#include "worlddef.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <string>
#include <vector>

extern UINT32 guiCurrentScreen, guiTEAMPanel, guiSMPanel, guiMAPBOTTOMPANEL;

namespace {
struct ColorSample {
    UINT32 source = 0;
    unsigned subimage = 0;
    uint16_t color = 0x3186;
};
ColorSample tactical{}, strategic{};

uint16_t active_material(bool map)
{
    const bool single = !map && gsCurInterfacePanel == SM_PANEL;
    const uint16_t roster_color = !map && !single ? ja2_tactical_hud_team_color() : 0;
    if (roster_color)
        return roster_color;
    const UINT32 handle = map ? guiMAPBOTTOMPANEL : single ? guiSMPanel : guiTEAMPanel;
    const unsigned subimage = single && UsingNewInventorySystem();
    ColorSample &cached = map ? strategic : tactical;
    if (handle == cached.source && subimage == cached.subimage)
        return cached.color;

    cached = {handle, subimage, 0x3186};
    HVOBJECT image = nullptr;
    ETRLEObject dimensions{};
    if (!handle || !GetVideoObject(&image, handle) || !GetVideoObjectETRLEProperties(image, &dimensions, subimage))
        return cached.color;
    const int x = map ? 6 : 94, y = map ? 4 : 72;
    const int w = std::min<int>(30, dimensions.usWidth - x);
    const int h = std::min<int>(12, dimensions.usHeight - y);
    if (w <= 0 || h <= 0)
        return cached.color;
    unsigned r = 0, g = 0, b = 0, count = 0;
    const auto *pixels = reinterpret_cast<const uint8_t *>(image->pPixData) + dimensions.uiDataOffset;
    ja2_etrle_walk(pixels, y, x, w, h, [&](int, int, int index) {
        const unsigned color = image->p16BPPPalette[index];
        if (color) {
            r += color >> 11;
            g += (color >> 5) & 63;
            b += color & 31;
            ++count;
        }
    });
    if (count)
        cached.color = static_cast<uint16_t>((r / count) << 11 | (g / count) << 5 | b / count);
    return cached.color;
}

struct FrameKey {
    const Ja2HudArtPack *art = nullptr;
    std::string scene, landmark;
    uint16_t material = 0;
    unsigned lighting = 0;
    Ja2HudExposure exposure = JA2_HUD_EXPOSURE_UNKNOWN;
    Ja2HudLight light = JA2_HUD_LIGHT_UNKNOWN;
    Ja2HudWeather weather = JA2_HUD_WEATHER_UNKNOWN;
    int left = 0, right = 0, height = 0;
    bool map = false;

};

std::array<std::vector<uint16_t>, 2> panels;
FrameKey previous;
unsigned generation;
uint64_t side_generation[2];
struct ArtChoice {
    const Ja2HudArtPack *pack = nullptr;
    const char *token = nullptr, *selected = nullptr;
    unsigned seed = 0;
    bool paired = false;
};
ArtChoice landscape_choice, landscape_fallback, landmark_choice;

const char *choose_pair(ArtChoice &choice, const Ja2HudArtPack *pack, Ja2HudArtRole role, const char *token, unsigned seed)
{
    if (choice.pack != pack || choice.token != token || choice.seed != seed) {
        const auto *selected = ja2_hud_art_pair(pack, role, token, seed);
        choice = {pack, token, selected, seed, ja2_hud_art_has_pair(pack, role, selected)};
    }
    return choice.selected;
}

struct SideOverlay {
    Ja2SideRect rect{};
    UINT32 surface = 0;
    int width = 0, height = 0;
    uint64_t revision = 0;
    bool visible = false;
};
SideOverlay log_panel, left_panel;
unsigned sector_panel_revision;
int sector_panel_height;

uint16_t shade(uint16_t pixel, unsigned factor)
{
    const unsigned r = ((pixel >> 11) * factor) / 256;
    const unsigned g = (((pixel >> 5) & 63) * factor) / 256;
    const unsigned b = ((pixel & 31) * factor) / 256;
    return static_cast<uint16_t>((std::min(r, 31u) << 11) | (std::min(g, 63u) << 5) | std::min(b, 31u));
}

void fill(std::vector<uint16_t> &pixels, int width, Ja2HudArtRect rect, uint16_t color)
{
    for (int y = rect.y; y < rect.y + rect.height; ++y)
        std::fill_n(pixels.data() + static_cast<size_t>(y) * width + rect.x, rect.width, color);
}

bool draw_framed_art(const FrameKey &key, const Ja2HudTerrainTheme &theme, Ja2HudArtRole role,
                     Ja2HudArtSide side, const Ja2HudArtSurface &target, Ja2HudArtRect box)
{
    const int rim = JA2_HUD_PANEL_RIM;
    if (!ja2_hud_art_draw(key.art, &theme, role, side, &target,
                          {box.x + rim, box.y + rim, box.width - 2 * rim, box.height - 2 * rim}))
        return false;
    if (!ja2_tactical_hud_panel_rim(target.pixels, target.stride, {box.x, box.y, box.width, box.height})) {
        const uint16_t light = shade(key.material, 320), shadow = shade(key.material, 72);
        for (int y = 0; y < box.height; ++y) {
            auto *row = target.pixels + static_cast<size_t>(box.y + y) * target.stride + box.x;
            if (y < rim || y >= box.height - rim)
                std::fill_n(row, box.width, y < rim ? light : shadow);
            else {
                std::fill_n(row, rim, light);
                std::fill_n(row + box.width - rim, rim, shadow);
            }
        }
    }
    return true;
}

void compose(std::vector<uint16_t> &pixels, int width, int height, const FrameKey &key,
             Ja2HudArtSide side, const Ja2HudTerrainTheme &theme, int controls_y = 0)
{
    pixels.assign(static_cast<size_t>(width) * height, shade(key.material, 128));
    const int edge = std::max(2, height / 240);
    const int pad = edge + std::max(2, width / 28);
    const int inner = width - 2 * pad;
    if (inner < 1 || height < 12)
        return;
    const Ja2HudArtSurface target{pixels.data(), static_cast<size_t>(width),
                                  static_cast<unsigned>(width), static_cast<unsigned>(height)};
    ja2_tactical_hud_side_backing(target);
    fill(pixels, width, {0, 0, width, edge}, shade(key.material, 340));
    fill(pixels, width, {0, edge, edge, height - 2 * edge}, shade(key.material, 310));
    fill(pixels, width, {width - edge, edge, edge, height - 2 * edge}, shade(key.material, 72));
    fill(pixels, width, {0, height - edge, width, edge}, shade(key.material, 62));
    int scenery_height = std::min(height / 3, 3 * inner / 2);
    if (controls_y > 0)
        scenery_height = std::min(scenery_height, std::max(0, controls_y - pad - edge));
    const bool scenery = draw_framed_art(key, theme, JA2_HUD_ART_LANDSCAPE, side, target,
                                        {pad, pad, inner, scenery_height});
    if (scenery && theme.landmark) {
        const int border = std::min(height / 4, scenery_height);
        draw_framed_art(key, theme, JA2_HUD_ART_LANDMARK, side, target,
                        {pad, height - pad - border, inner, border});
    }
}

bool prepare_surface(SideOverlay &overlay, int width, int height)
{
    if (overlay.surface && width == overlay.width && height == overlay.height)
        return true;
    if (overlay.surface)
        DeleteVideoSurfaceFromIndex(overlay.surface);
    overlay.surface = 0;
    VSURFACE_DESC desc{};
    desc.fCreateFlags = VSURFACE_CREATE_DEFAULT | VSURFACE_SYSTEM_MEM_USAGE;
    desc.usWidth = width;
    desc.usHeight = height;
    desc.ubBitDepth = 16;
    if (!AddVideoSurface(&desc, &overlay.surface))
        return false;
    overlay.width = width;
    overlay.height = height;
    return true;
}

bool copy_surface(SideOverlay &overlay, unsigned side, int side_width, Ja2SideRect rect)
{
    UINT32 pitch = 0;
    const auto *pixels = LockVideoSurface(overlay.surface, &pitch);
    if (!pixels)
        return false;
    uint16_t stack_map[2048];
    std::vector<uint16_t> heap_map;
    if (rect.w > 2048)
        heap_map.resize(rect.w);
    uint16_t *sx_map = rect.w <= 2048 ? stack_map : heap_map.data();
    for (int x = 0; x < rect.w; ++x)
        sx_map[x] = static_cast<uint16_t>(static_cast<int64_t>(x) * overlay.width / rect.w);
    int prev_sy = -1;
    for (int y = 0; y < rect.h; ++y) {
        const int sy = static_cast<int>(static_cast<int64_t>(y) * overlay.height / rect.h);
        auto *target = panels[side].data() + static_cast<size_t>(rect.y + y) * side_width + rect.x;
        if (sy == prev_sy)
            std::memcpy(target, target - side_width, static_cast<size_t>(rect.w) * sizeof(*target));
        else {
            const auto *source = reinterpret_cast<const uint16_t *>(pixels + static_cast<size_t>(sy) * pitch);
            for (int x = 0; x < rect.w; ++x)
                target[x] = source[sx_map[x]];
        }
        prev_sy = sy;
    }
    UnLockVideoSurface(overlay.surface);
    overlay.rect = rect;
    return true;
}

bool same_rect(Ja2SideRect a, Ja2SideRect b)
{
    return a.x == b.x && a.y == b.y && a.w == b.w && a.h == b.h;
}

void hide_overlays()
{
    log_panel.visible = false;
    left_panel.visible = false;
    ja2_hud_log_side_hide();
    ja2_strategy_field_hide();
    ja2_tactical_sidebar_hide();
}

Ja2SideRect overlay_rect(int width, int height, int spacing = 28)
{
    const int edge = std::max(2, height / 240);
    const int pad = edge + std::max(2, width / spacing);
    const int y = height / 3 + pad + 2 * edge;
    return {pad, y, width - 2 * pad, height - y - pad};
}

int native_width(const Ja2SideLayout &layout, Ja2SideRect rect)
{
    return static_cast<int>(std::min<int64_t>(layout.source.w,
        static_cast<int64_t>(rect.w) * layout.source.w / layout.game.w));
}

bool hit_overlay(const SideOverlay &overlay, Ja2SidePoint point)
{
    const auto &r = overlay.rect;
    return overlay.visible && point.x >= r.x && point.x < r.x + r.w && point.y >= r.y && point.y < r.y + r.h;
}

int local_x(const SideOverlay &overlay, Ja2SidePoint point)
{
    return static_cast<int>((point.x - overlay.rect.x) * overlay.width / overlay.rect.w);
}

int local_y(const SideOverlay &overlay, Ja2SidePoint point)
{
    return static_cast<int>((point.y - overlay.rect.y) * overlay.height / overlay.rect.h);
}

}  // namespace

bool ja2_side_fields_frame(const Ja2SideLayout *layout, Ja2SideFrame *frame)
{
    *frame = {};
    if (!layout->left.w || !layout->right.w || layout->game.h > 8192
        || static_cast<int64_t>(layout->left.w + layout->right.w) * layout->game.h > 12000000) {
        hide_overlays();
        return false;
    }
    const bool map = guiCurrentScreen == MAP_SCREEN;
    if (!map && (guiCurrentScreen != GAME_SCREEN || !gfWorldLoaded)) {
        hide_overlays();
        return false;
    }

    const auto *art = ja2_hud_art_current();
    const auto post = map ? ja2_strategy_post_location() : Ja2HudPostLocation{};
    Ja2HudTerrainTheme theme = map ? ja2_hud_terrain_current_post(&post) :
        ja2_hud_terrain_current(false, 0, 0, 0);
    const int x = map ? post.x : gWorldSectorX;
    const int y = map ? post.y : gWorldSectorY;
    const int depth = map ? post.depth : gbWorldSectorZ;
    const unsigned seed = GetWorldDay() + unsigned(x + 17 * y + 289 * depth);
    theme.landscape = choose_pair(landscape_choice, art, JA2_HUD_ART_LANDSCAPE, theme.landscape, seed);
    if (map && !landscape_choice.paired) {
        if (post.insertion) {
            const Ja2HudPostLocation headquarters{JA2_HUD_POST_HQ, 0, 0, -1, false};
            theme = ja2_hud_terrain_current_post(&headquarters);
            theme.landscape = choose_pair(landscape_fallback, art, JA2_HUD_ART_LANDSCAPE, theme.landscape, seed);
        } else {
            theme = ja2_hud_terrain_current(true, sSelMapX, sSelMapY, iCurrentMapSectorZ);
            theme.landscape = choose_pair(landscape_fallback, art, JA2_HUD_ART_LANDSCAPE, theme.landscape,
                GetWorldDay() + unsigned(sSelMapX + 17 * sSelMapY + 289 * iCurrentMapSectorZ));
        }
    }
    theme.landmark = choose_pair(landmark_choice, art, JA2_HUD_ART_LANDMARK, theme.landmark, seed);
    frame->generation = generation;
    const char *scene = theme.landscape ? theme.landscape : "";
    const char *landmark = theme.landmark ? theme.landmark : "";
    const uint16_t material = active_material(map);
    const bool backdrop_changed = art != previous.art || std::strcmp(scene, previous.scene.c_str()) != 0 ||
        std::strcmp(landmark, previous.landmark.c_str()) != 0 || material != previous.material ||
        theme.night_mix != previous.lighting || theme.exposure != previous.exposure ||
        theme.light != previous.light || theme.weather != previous.weather || layout->left.w != previous.left ||
        layout->right.w != previous.right || layout->game.h != previous.height || map != previous.map;
    if (backdrop_changed) {
        ja2_hud_art_prepare_current(&theme);
    }
    if (backdrop_changed && previous.map != map)
        hide_overlays();
    if (backdrop_changed)
        previous = FrameKey{art, scene, landmark, material, theme.night_mix, theme.exposure, theme.light,
                            theme.weather, layout->left.w, layout->right.w, layout->game.h, map};
    const FrameKey &key = previous;

    Ja2SideRect left = overlay_rect(key.left, key.height);
    Ja2SideRect right = overlay_rect(key.right, key.height, map ? 40 : 28);
    if (!map && native_width(*layout, right) < 96)
        right = overlay_rect(key.right, key.height, 40);
    const int left_w = native_width(*layout, left);
    const int tactical_min_height = map ? 0 : ja2_tactical_sidebar_height(left_w);
    const int minimum_drawable = static_cast<int>((static_cast<int64_t>(tactical_min_height) * layout->game.h
        + layout->source.h - 1) / layout->source.h);
    if (minimum_drawable > left.h) {
        const int room = std::max(0, left.y - key.height / 5 - left.x);
        const int rise = std::min(minimum_drawable - left.h, room);
        left.y -= rise;
        left.h += rise;
    }
    const int left_h = static_cast<int>(static_cast<int64_t>(left.h) * layout->source.h / layout->game.h);
    const bool strategy_available = map && left_w >= 78 && left_h > 110;
    const bool tactical_available = tactical_min_height > 0 && left_h >= tactical_min_height;
    if (!map && !tactical_available)
        ja2_tactical_sidebar_hide();
    const unsigned left_revision = strategy_available ? ja2_strategy_field_update(left_w, left_h) :
        tactical_available ? ja2_tactical_sidebar_update(left_w, left_h) : 0;
    const bool redraw_left = backdrop_changed || left_revision != left_panel.revision;
    if (redraw_left) {
        const bool overlay_only = !backdrop_changed && left_panel.visible &&
            (strategy_available || tactical_available) && same_rect(left_panel.rect, left);
        if (!overlay_only)
            compose(panels[0], key.left, key.height, key, JA2_HUD_ART_LEFT, theme, tactical_available ? left.y : 0);
        left_panel.visible = (strategy_available || tactical_available) && prepare_surface(left_panel, left_w, left_h) &&
            (map ? ja2_strategy_field_render(left_panel.surface) : ja2_tactical_sidebar_render(left_panel.surface)) &&
            copy_surface(left_panel, 0, key.left, left);
        left_panel.revision = left_revision;
        if (overlay_only && !left_panel.visible)
            compose(panels[0], key.left, key.height, key, JA2_HUD_ART_LEFT, theme, tactical_available ? left.y : 0);
        frame->dirty_y[0] = overlay_only && left_panel.visible ? left.y : 0;
        frame->dirty_h[0] = overlay_only && left_panel.visible ? left.h : key.height;
        ++side_generation[0];
    }

    const int right_h = static_cast<int>(static_cast<int64_t>(right.h) * layout->source.h / layout->game.h);
    const int right_w = native_width(*layout, right);
    unsigned sector_revision = 0;
    const int sector_height = map ? ja2_strategy_sector_update(right_w, right_h, sector_revision) : 0;
    const auto log = map || ja2_tactical_hud_skin_ready()
        ? ja2_hud_log_sidebar_layout(right_w, right_h, sector_height) : Ja2HudLogLayout{};
    const bool log_available = log.panel.w != 0;
    const uint64_t log_revision = ja2_hud_log_side_revision();
    const bool redraw_right = backdrop_changed || sector_revision != sector_panel_revision ||
        sector_height != sector_panel_height || log_available != log_panel.visible ||
        (log_available && (log_revision != log_panel.revision ||
            right_w != log_panel.width || right_h != log_panel.height));
    if (redraw_right) {
        const bool overlay_only = !backdrop_changed && log_panel.visible && log_available && same_rect(log_panel.rect, right);
        if (!overlay_only)
            compose(panels[1], key.right, key.height, key, JA2_HUD_ART_RIGHT, theme);
        log_panel.visible = false;
        if (log_available && prepare_surface(log_panel, right_w, right_h)) {
            if (sector_height)
                ja2_strategy_sector_render(log_panel.surface, right_w, sector_height);
            ja2_hud_log_side_render(log_panel.surface, log, map);
            log_panel.visible = copy_surface(log_panel, 1, key.right, right);
        }
        if (!log_panel.visible)
            ja2_hud_log_side_hide();
        log_panel.revision = ja2_hud_log_side_revision();
        sector_panel_revision = sector_revision;
        sector_panel_height = sector_height;
        if (overlay_only && !log_panel.visible)
            compose(panels[1], key.right, key.height, key, JA2_HUD_ART_RIGHT, theme);
        frame->dirty_y[1] = overlay_only && log_panel.visible ? right.y : 0;
        frame->dirty_h[1] = overlay_only && log_panel.visible ? right.h : key.height;
        ++side_generation[1];
    }
    if (redraw_left || redraw_right) {
        frame->generation = ++generation;
    }
    frame->side_generation[0] = side_generation[0];
    frame->side_generation[1] = side_generation[1];
    frame->pixels[0] = panels[0].data();
    frame->pixels[1] = panels[1].data();
    frame->strategy_actions = map && left_panel.visible ? ja2_strategy_field_actions() : 0;
    return true;
}

bool ja2_side_fields_pointer(Ja2SidePointerEvent phase, Ja2SidePoint point, Ja2TacticalPointerDevice device, bool visible)
{
    if (phase == JA2_SIDE_CANCEL) {
        ja2_hud_log_side_cancel_pointer();
        ja2_strategy_field_cancel_pointer();
        ja2_tactical_sidebar_cancel_pointer();
        return false;
    }
    if (device < JA2_TACTICAL_TOUCH_POINTER || device > JA2_TACTICAL_POINTER_DEVICE_COUNT)
        return false;
    const bool map = guiCurrentScreen == MAP_SCREEN;
    const auto tactical = phase == JA2_SIDE_DOWN ? JA2_TACTICAL_DOWN :
                          phase == JA2_SIDE_UP ? JA2_TACTICAL_UP : JA2_TACTICAL_MOVE;
    if (ja2_tactical_modal_popup_open())
        return ja2_tactical_modal_abandon_pointer(tactical, device);
    if (ja2_tactical_consume_abandoned_pointer(tactical, device))
        return true;
    if (visible && guiCurrentScreen == GAME_SCREEN &&
        (point.region == JA2_SIDE_LEFT || point.region == JA2_SIDE_RIGHT) &&
        ja2_tactical_command_sidebar_pointer(tactical, device))
        return true;
    const bool left_hit = visible && previous.map == map && point.region == JA2_SIDE_LEFT && hit_overlay(left_panel, point);
    const int sx = left_hit ? local_x(left_panel, point) : 0;
    const int sy = left_hit ? local_y(left_panel, point) : 0;
    if (map ? ja2_strategy_field_pointer(phase, sx, sy, static_cast<uintptr_t>(device), left_hit) :
        ja2_tactical_sidebar_pointer(tactical, sx, sy, device, left_hit, point.region == JA2_SIDE_GAME))
        return true;

    const bool hit = visible && (map || (guiCurrentScreen == GAME_SCREEN && gfWorldLoaded)) &&
        point.region == JA2_SIDE_RIGHT && hit_overlay(log_panel, point) && previous.map == map;
    const int x = hit ? local_x(log_panel, point) : 0;
    const int y = hit ? local_y(log_panel, point) : 0;
    return ja2_hud_log_side_pointer(tactical, x, y, static_cast<uintptr_t>(device), hit, map);
}
