#include "strategy_side_game.h"
#include "strategy_actions_game.h"
#include "tactical_actions_game.h"
#include "tactical_roster.h"
#include "hud_art.h"
#include "ja2_etrle.h"

#include "FileMan.h"
#include "Font.h"
#include "Font Control.h"
#include "STCI.h"
#include "WordWrap.h"
#include "sgp.h"
#include "vobject.h"
#include "vsurface.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_profile.h>

#include <algorithm>
#include <cstring>
#include <exception>
#include <iterator>
#include <string>

namespace {
Ja2StrategySideView view{};
Ja2StrategyActionRect rows[JA2_STRATEGY_ACTION_COUNT];
int panel_width, panel_height;
unsigned visible_actions;
unsigned revision;
UINT32 refreshed;
std::u16string actor;
Ja2TacticalPress press;
Ja2StrategyCommand command;
Ja2StrategySectorView sector_view{};
int sector_width, sector_height;
UINT32 sector_refreshed;
unsigned sector_revision;

struct AtlasArt {
    const char *path;
    unsigned grid_x, grid_y;
};

const AtlasArt atlas_art[] = {
    {"INTERFACE\\b_map.pcx", 21, 18},
    {"INTERFACE\\b_map_800x600.pcx", 30, 25},
    {"INTERFACE\\b_map_1024x768.pcx", 43, 35}
};

const AtlasArt &atlas_donor(const AtlasArt &requested)
{
    auto *filesystem = getVFS();
    const vfs::Path requested_path(requested.path);
    const auto *selected = filesystem->getReadFile(requested_path);
    const vfs::Path compact_path(atlas_art[0].path);
    const auto *compact = filesystem->getReadFile(compact_path);
    if (!compact || &requested == &atlas_art[0])
        return requested;

    // Keep an atlas supplied for the requested size in the same or a higher layer.
    // A compact override in a higher layer replaces an inherited wide atlas.
    for (auto layer = filesystem->getProfileStack()->begin(); !layer.end(); layer.next()) {
        const auto *profile = layer.value();
        if (selected && profile->getFile(requested_path) == selected)
            break;
        if (profile->getFile(compact_path) == compact)
            return atlas_art[0];
    }
    return requested;
}

bool scale_atlas(uint32_t source, uint32_t *target, const AtlasArt &from, const AtlasArt &to)
{
    HVSURFACE original = nullptr;
    if (!GetVideoSurface(&original, source) || original->ubBitDepth != 8 ||
        original->usWidth != 34 * from.grid_x || original->usHeight != 34 * from.grid_y)
        return false;

    VSURFACE_DESC output{};
    output.fCreateFlags = VSURFACE_CREATE_DEFAULT | VSURFACE_SYSTEM_MEM_USAGE;
    output.usWidth = 34 * to.grid_x - 2;
    output.usHeight = 34 * to.grid_y;
    output.ubBitDepth = 8;
    uint32_t scaled = 0;
    if (!AddVideoSurface(&output, &scaled))
        return false;

    UINT32 source_pitch = 0, target_pitch = 0;
    const auto *input = LockVideoSurface(source, &source_pitch);
    auto *pixels = LockVideoSurface(scaled, &target_pitch);
    if (input && pixels)
        ja2_hud_art_scale_atlas(input, source_pitch, original->usWidth,
                              2 * from.grid_x, 2 * from.grid_y, pixels, target_pitch,
                              2 * to.grid_x, 2 * to.grid_y, output.usWidth, output.usHeight);
    if (pixels)
        UnLockVideoSurface(scaled);
    if (input)
        UnLockVideoSurface(source);

    HVSURFACE surface = nullptr;
    if (input && pixels && GetVideoSurface(&surface, scaled)) {
        SGPPaletteEntry palette[256];
        GetVSurfacePaletteEntries(original, palette);
        if (SetVideoSurfacePalette(surface, palette)) {
            *target = scaled;
            return true;
        }
    }
    DeleteVideoSurfaceFromIndex(scaled);
    return false;
}

uint16_t map_panel_material(uint32_t index)
{
    uint64_t red = 0, green = 0, blue = 0, count = 0;
    HVOBJECT image = nullptr;
    ETRLEObject frame{};
    if (GetVideoObject(&image, index) && image->pPaletteEntry && image->pPixData &&
        GetVideoObjectETRLEProperties(image, &frame, 0) && frame.uiDataOffset < image->uiSizePixData) {
        const auto *pixels = reinterpret_cast<const uint8_t *>(image->pPixData) + frame.uiDataOffset;
        // Sample muted mid-tones so black wells, highlights and coloured indicators do not define the material.
        ja2_etrle_walk(pixels, 0, 0, frame.usWidth, frame.usHeight, [&](int, int, int color) {
            const auto &entry = image->pPaletteEntry[color];
            const int light = std::max({entry.peRed, entry.peGreen, entry.peBlue});
            const int dark = std::min({entry.peRed, entry.peGreen, entry.peBlue});
            if (light >= 42 && light <= 184 && light - dark <= 56) {
                red += entry.peRed;
                green += entry.peGreen;
                blue += entry.peBlue;
                ++count;
            }
        });
    }
    return count ? Get16BPPColor(FROMRGB(red / count, green / count, blue / count)) : 0;
}

uint16_t compact_map_material(const char *path)
{
    VOBJECT_DESC file{};
    file.fCreateFlags = VOBJECT_CREATE_FROMFILE;
    std::strcpy(file.ImageFile, path);
    if (!FileExists(file.ImageFile) || ja2_base_interface_art(path, true))
        return 0;
    uint32_t index = 0;
    if (!AddVideoObject(&file, &index))
        return 0;
    const uint16_t material = map_panel_material(index);
    DeleteVideoObjectFromIndex(index);
    return material;
}

void theme_map_palette(uint32_t object, uint16_t material)
{
    HVOBJECT target = nullptr;
    if (!material || !GetVideoObject(&target, object) || !target->pPaletteEntry || !target->p16BPPPalette)
        return;
    uint16_t colors[256];
    const Ja2HudArtSurface old{target->p16BPPPalette, 256, 256, 1};
    const Ja2HudArtSurface themed{colors, 256, 256, 1};
    if (!ja2_hud_art_tint_material(&old, &themed, material))
        return;
    for (unsigned i = 1; i < 256; ++i) {
        const auto &entry = target->pPaletteEntry[i];
        // Transfer the frame material while retaining the terrain illustration.
        if (entry.peRed >= entry.peGreen && entry.peGreen >= entry.peBlue &&
            entry.peRed - entry.peBlue >= 8 && entry.peRed - entry.peGreen <= 48)
            target->p16BPPPalette[i] = colors[i];
    }
}

bool same_actions(const Ja2StrategyActionState &a, const Ja2StrategyActionState &b)
{
    return a.visible == b.visible && a.enabled == b.enabled && a.wake == b.wake &&
        a.close_inventory == b.close_inventory && a.time_compressing == b.time_compressing &&
        a.route_destination == b.route_destination;
}

void label(Ja2StrategyActionRect rect, const char16_t *value, unsigned color)
{
    CHAR16 text[160]{};
    swprintf(text, sizeof(text) / sizeof(*text), u"%s", value);
    const int width = rect.width - 8;
    const int font = BLOCKFONT2;
    const int line = GetFontHeight(font) + 1;
    const int height = DisplayWrappedString(0, 0, width, 1, font,
        color, text, FONT_MCOLOR_BLACK, FALSE, DONT_DISPLAY_TEXT);
    if (height > rect.height - 2 && StringPixLength(text, font) > width)
        ReduceStringLength(text, width, font);
    const int measured = height > rect.height - 2 ? line : height;
    DisplayWrappedString(rect.x + 4, rect.y + std::max(1, (rect.height - measured) / 2),
        width, 1, font, color, text, FONT_MCOLOR_BLACK, FALSE, CENTER_JUSTIFIED);
}
}

unsigned ja2_strategy_field_update(int width, int height)
{
    const UINT32 now = GetJA2Clock();
    const bool resized = width != panel_width || height != panel_height;
    if (!resized && refreshed && now - refreshed < 100)
        return revision;
    refreshed = now;
    const auto next = ja2_strategy_side_view();
    const auto *name = next.name ? next.name : u"";
    if (!resized && same_actions(view.actions, next.actions) && view.arrival == next.arrival &&
        view.selected == next.selected && view.rest_eligible == next.rest_eligible && actor == name &&
        !wcscmp(view.assignment, next.assignment) && !wcscmp(view.detail, next.detail))
        return revision;
    if (resized) {
        press = {};
        command = {};
    }
    panel_width = width;
    panel_height = height;
    view = next;
    actor = name;
    auto layout_actions = view.actions;
    if (actor.empty())
        layout_actions.visible &= layout_actions.enabled | JA2_STRATEGY_ACTION_BIT(JA2_STRATEGY_CONFIRM_ROUTE);
    const auto inventory_button = rows[JA2_STRATEGY_INVENTORY];
    visible_actions = ja2_strategy_side_layout(width, height, GetFontHeight(BLOCKFONT2),
        actor.empty() ? 0 : 2, layout_actions, rows);
    if (!resized && view.actions.close_inventory && inventory_button.width &&
        (visible_actions & JA2_STRATEGY_ACTION_BIT(JA2_STRATEGY_INVENTORY)))
        rows[JA2_STRATEGY_INVENTORY] = inventory_button;
    return ++revision;
}

unsigned ja2_strategy_field_actions()
{
    return visible_actions;
}

bool ja2_strategy_field_render(uint32_t surface)
{
    if (!visible_actions)
        return false;
    SaveFontSettings();
    SetFontDestBuffer(surface, 0, 0, panel_width, panel_height, FALSE);
    SetFontShadow(DEFAULT_SHADOW);
    ja2_tactical_hud_panel(surface, {0, 0, panel_width, panel_height});
    const int font_height = GetFontHeight(BLOCKFONT2);
    const int line = font_height + 4;
    const int status_top = JA2_STRATEGY_SIDE_HEADER_INSET + font_height + 6;
    if (!actor.empty()) {
        char16_t name[160];
        if (view.selected > 1) {
            swprintf(name, 160, u"%s (%d)", actor.c_str(), view.selected);
        } else {
            swprintf(name, 160, u"%s", actor.c_str());
        }
        label({4, JA2_STRATEGY_SIDE_HEADER_INSET, panel_width - 8, font_height + 6}, name, FONT_MCOLOR_LTYELLOW);
        int first_row = panel_height;
        for (const auto &row : rows)
            if (row.width)
                first_row = std::min(first_row, row.y);
        if (first_row >= status_top + 2 * line + 2) {
            label({4, status_top, panel_width - 8, line}, view.assignment, FONT_MCOLOR_WHITE);
            label({4, status_top + line, panel_width - 8, line}, view.detail, FONT_MCOLOR_WHITE);
        }
    }
    for (int action = 0; action < JA2_STRATEGY_ACTION_COUNT; ++action) {
        const auto &r = rows[action];
        if (!r.width)
            continue;
        ja2_tactical_hud_button(surface, {r.x, r.y, r.width, r.height}, press.held == action + 1);
        const auto color = view.actions.enabled & JA2_STRATEGY_ACTION_BIT(action) ? FONT_MCOLOR_WHITE : FONT_MCOLOR_DKGRAY;
        label(r, ja2_strategy_side_label(action, view.actions, view.selected, view.rest_eligible), color);
    }
    RestoreFontSettings();
    return true;
}

bool ja2_strategy_field_pointer(Ja2SidePointerEvent phase, int x, int y, uintptr_t device, bool allowed)
{
    int hit = -1;
    if (allowed) {
        for (int action = 0; action < JA2_STRATEGY_ACTION_COUNT; ++action) {
            const auto &r = rows[action];
            if (r.width && x >= r.x && x < r.x + r.width && y >= r.y && y < r.y + r.height) {
                hit = action;
                break;
            }
        }
    }
    if (!press.captured && phase == JA2_SIDE_DOWN && hit >= 0) {
        const auto live = ja2_strategy_side_view();
        const bool current = same_actions(view.actions, live.actions) && view.arrival == live.arrival &&
            actor == (live.name ? live.name : u"");
        command = current && (live.actions.enabled & JA2_STRATEGY_ACTION_BIT(hit)) ?
            ja2_strategy_begin_command(hit) : Ja2StrategyCommand{};
    }
    const auto kind = phase == JA2_SIDE_DOWN ? JA2_TACTICAL_DOWN : phase == JA2_SIDE_UP ? JA2_TACTICAL_UP : JA2_TACTICAL_MOVE;
    const auto held = press.held;
    const auto release = ja2_tactical_press(&press, kind, static_cast<Ja2TacticalAction>(hit + 1), device);
    if (held != press.held)
        ++revision;
    if (release.action != JA2_TACTICAL_NONE && release.action == command.action + 1 &&
        (ja2_strategy_side_view().actions.enabled & JA2_STRATEGY_ACTION_BIT(command.action))) {
        ja2_strategy_finish_command(command);
        refreshed = 0;
    }
    if (phase == JA2_SIDE_UP && !press.captured)
        command = {};
    return release.consumed;
}

void ja2_strategy_field_hide()
{
    if (panel_width || press.captured)
        ++revision;
    view = {};
    panel_width = panel_height = 0;
    visible_actions = 0;
    refreshed = 0;
    press = {};
    command = {};
    sector_refreshed = 0;
}

void ja2_strategy_field_cancel_pointer()
{
    if (press.captured || press.held != JA2_TACTICAL_NONE)
        ++revision;
    press = {};
    command = {};
}

bool ja2_strategy_field_pointer_captured_device(uintptr_t *device)
{
    if (!press.captured)
        return false;
    if (device)
        *device = press.device;
    return true;
}

int ja2_strategy_sector_update(int width, int height, unsigned &current_revision)
{
    const int line = GetFontHeight(BLOCKFONT2) + 4;
    const int largest_header = 4 * line + 8;
    const int minimum_log = width < 132 ? 158 : 110;
    if (width < 96 || height < largest_header + minimum_log)
        return 0;
    const UINT32 now = GetJA2Clock();
    if (!sector_refreshed || now - sector_refreshed >= 100 || width != sector_width || height != sector_height) {
        sector_refreshed = now;
        const auto next = ja2_strategy_sector_view();
        if (width != sector_width || height != sector_height || wcscmp(next.sector, sector_view.sector) ||
            wcscmp(next.arrival, sector_view.arrival) || wcscmp(next.eta, sector_view.eta)) {
            sector_view = next;
            sector_width = width;
            sector_height = height;
            ++sector_revision;
        }
    }
    current_revision = sector_revision;
    if (!sector_view.arrival[0])
        return sector_view.sector[0] ? 2 * line + 8 : 0;
    return largest_header;
}

void ja2_strategy_sector_render(uint32_t surface, int width, int height)
{
    const int line = GetFontHeight(BLOCKFONT2) + 4;
    SaveFontSettings();
    SetFontDestBuffer(surface, 0, 0, width, height, FALSE);
    SetFontShadow(DEFAULT_SHADOW);
    ja2_tactical_hud_panel(surface, {0, 0, width, height});
    label({4, 4, width - 8, 2 * line}, sector_view.sector, FONT_MCOLOR_LTYELLOW);
    if (sector_view.arrival[0]) {
        label({4, 4 + 2 * line, width - 8, line}, sector_view.arrival, FONT_MCOLOR_WHITE);
        label({4, 4 + 3 * line, width - 8, line}, sector_view.eta, FONT_MCOLOR_WHITE);
    }
    RestoreFontSettings();
}

void ja2_strategy_draw_map_button(Ja2StrategyActionRect rect, const char16_t *value, bool pressed, bool enabled, bool highlight)
{
    SaveFontSettings();
    SetFontDestBuffer(FRAME_BUFFER, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, FALSE);
    SetFontShadow(DEFAULT_SHADOW);
    ja2_tactical_hud_button(FRAME_BUFFER, {rect.x, rect.y, rect.width, rect.height}, pressed);
    const auto color = enabled ? (highlight ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE) : FONT_MCOLOR_DKGRAY;
    label(rect, value, color);
    RestoreFontSettings();
}

void ja2_strategy_theme_stock_panel(uint32_t object, const char *path, const char *compact_path)
{
    try {
        if (!ja2_base_interface_art(path, true))
            return;
        uint16_t material = compact_map_material(compact_path);
        if (!material) {
            std::string stem(compact_path);
            stem.resize(stem.size() - 4); // All callers supply the compact .sti path.
            for (const char *suffix : {"_800x600.sti", "_1024x768.sti"}) {
                material = compact_map_material((stem + suffix).c_str());
                if (material)
                    break;
            }
        }
        theme_map_palette(object, material);
    } catch (const std::exception &) {
        // Optional compact art may be unavailable in the active VFS.
    }
}

bool ja2_strategy_load_atlas(uint32_t *surface, unsigned grid_x, unsigned grid_y)
{
    const auto *target = std::find_if(std::begin(atlas_art), std::end(atlas_art),
        [=](const AtlasArt &art) { return art.grid_x == grid_x && art.grid_y == grid_y; });
    if (target == std::end(atlas_art))
        return false;

    VSURFACE_DESC file{};
    file.fCreateFlags = VSURFACE_CREATE_FROMFILE | VSURFACE_SYSTEM_MEM_USAGE;
    uint32_t original = 0;
    try {
        const auto &donor = atlas_donor(*target);
        if (&donor != target) {
            std::strcpy(file.ImageFile, donor.path);
            if (AddVideoSurface(&file, &original)) {
                const bool loaded = scale_atlas(original, surface, donor, *target);
                DeleteVideoSurfaceFromIndex(original);
                if (loaded)
                    return true;
            }
        }
    } catch (const std::exception &) {
        if (original)
            DeleteVideoSurfaceFromIndex(original);
    }
    std::strcpy(file.ImageFile, target->path);
    return AddVideoSurface(&file, surface);
}

uint32_t ja2_strategy_load_mobile_border(uint32_t campaign_border, const char *path)
{
    try {
        const vfs::Path requested(path);
        auto *filesystem = getVFS();
        const auto *selected = filesystem->getReadFile(requested);
        for (auto layer = filesystem->getProfileStack()->begin(); !layer.end(); layer.next()) {
            const auto *profile = layer.value();
            const auto *file = profile->getFile(requested);
            if (profile->cWritable || !file || file == selected)
                continue;
            image_type image{};
            std::strcpy(image.ImageFile, path);
            const auto name = profile->cName.utf8();
            if (!LoadSTCIFileToImage(&image, IMAGE_ALLIMAGEDATA, name.c_str()))
                continue;
            uint32_t object = 0;
            if (image.ubBitDepth == 8 && (image.fFlags & IMAGE_TRLECOMPRESSED) && image.usNumberOfObjects > 1) {
                VOBJECT_DESC desc{};
                desc.fCreateFlags = VOBJECT_CREATE_FROMHIMAGE;
                desc.hImage = &image;
                AddVideoObject(&desc, &object);
            }
            ReleaseImageData(&image, IMAGE_ALLIMAGEDATA);
            if (object) {
                theme_map_palette(object, map_panel_material(campaign_border));
                return object;
            }
        }
    } catch (const std::exception &) {
        // A campaign can supply only the regular frame.
    }
    return 0;
}
