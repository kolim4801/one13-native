#define SDL_MAIN_HANDLED
#include <SDL.h>

#include "ja2_launcher_core.hpp"

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <shellapi.h>
#endif

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.4.0"
#endif

namespace fs = std::filesystem;
using ja2n_launcher::Campaign;
using ja2n_launcher::CarryOverSource;
using Status = ja2n_launcher::LauncherStatus;
static const uint64_t FONT8X8[95] = {
    0x0000000000000000ULL, 0x18180018183c3c18ULL, 0x0000000000246666ULL, 0x36367f36367f3636ULL,
    0x18187c063c603e18ULL, 0x006333180c666300ULL, 0x6e333b6e1c36361cULL, 0x00000000000c1818ULL,
    0x30180c0c0c0c1830ULL, 0x0c1830303030180cULL, 0x00663cff3c660000ULL, 0x0018187e18180000ULL,
    0x000c181800000000ULL, 0x0000007e00000000ULL, 0x0018180000000000ULL, 0x03060c183060c080ULL,
    0x3c66666e76663c00ULL, 0x7e181818181c1800ULL, 0x7e060c3060663c00ULL, 0x3c66603860663c00ULL,
    0x30307f33363c3000ULL, 0x3c6660603e067e00ULL, 0x3c66663e06663c00ULL, 0x1818183030667e00ULL,
    0x3c66663c66663c00ULL, 0x3c66607c66663c00ULL, 0x0018180000181800ULL, 0x0c18180000181800ULL,
    0x30180c060c183000ULL, 0x00007e00007e0000ULL, 0x060c1830180c0600ULL, 0x1818001830663c00ULL,
    0x3c067b7b7b663c00ULL, 0x66667e66663c1800ULL, 0x3e66663e66663e00ULL, 0x3c66060606663c00ULL,
    0x3e66666666663e00ULL, 0x7e06063e06067e00ULL, 0x0606063e06067e00ULL, 0x7c66760606663c00ULL,
    0x6666667e66666600ULL, 0x3c18181818183c00ULL, 0x1e33333030307800ULL, 0x66361e1e36666600ULL,
    0x7e06060606060600ULL, 0x6363636b7f776300ULL, 0x6363737b6f676300ULL, 0x3c66666666663c00ULL,
    0x06063e6666663e00ULL, 0x603c766666663c00ULL, 0x66361e3e66663e00ULL, 0x3c66603c06663c00ULL,
    0x1818181818187e00ULL, 0x3c66666666666600ULL, 0x183c666666666600ULL, 0x63777f6b63636300ULL,
    0x63663c183c666600ULL, 0x1818183c66666600ULL, 0x7e060c1830607e00ULL, 0x3c0c0c0c0c0c3c00ULL,
    0xc06030180c060300ULL, 0x3c30303030303c00ULL, 0x0000000063361c08ULL, 0xff00000000000000ULL,
    0x0000000000180c0cULL, 0x7c667c603c000000ULL, 0x3e66663e06060600ULL, 0x3c6606663c000000ULL,
    0x7c66667c60606000ULL, 0x3c067e663c000000ULL, 0x0c0c3e0c0c6c3800ULL, 0x3c607c663c000000ULL,
    0x6666663e06060600ULL, 0x3c18181800180000ULL, 0x1c36363030003000ULL, 0x66361e3666060600ULL,
    0x3c18181818181c00ULL, 0x636b7f6b36000000ULL, 0x666666663e000000ULL, 0x3c6666663c000000ULL,
    0x063e66663e000000ULL, 0x607c66663c000000ULL, 0x060666663e000000ULL, 0x3e603c067c000000ULL,
    0x380c0c3e0c0c0000ULL, 0x7c66666666000000ULL, 0x183c666666000000ULL, 0x367f6b6363000000ULL,
    0x663c183c66000000ULL, 0x3c607c6666000000ULL, 0x7e0c18307e000000ULL, 0x380c0c070c0c3800ULL,
    0x1818180018181800ULL, 0x070c0c380c0c0700ULL, 0x0000003b6e000000ULL
};
static void fill_rect(SDL_Renderer* r, int x, int y, int w, int h, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255) {
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderFillRect(r, &rc);
}

static void draw_rect(SDL_Renderer* r, int x, int y, int w, int h, uint8_t cr, uint8_t cg, uint8_t cb) {
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderDrawRect(r, &rc);
}

static void draw_char(SDL_Renderer* r, int x, int y, char c, int scale, uint8_t cr, uint8_t cg, uint8_t cb) {
    if (c < 32 || c > 126) c = '?';
    uint64_t glyph = FONT8X8[c - 32];
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int row = 0; row < 8; ++row) {
        uint8_t bits = (glyph >> (row * 8)) & 0xFF;
        for (int col = 0; col < 8; ++col) {
            if (bits & (1 << col)) {
                SDL_Rect px = {x + col * scale, y + row * scale, scale, scale};
                SDL_RenderFillRect(r, &px);
            }
        }
    }
}

static void draw_text(SDL_Renderer* r, int x, int y, const std::string& s, int scale, uint8_t cr, uint8_t cg, uint8_t cb, int max_chars = 999) {
    int cx = x;
    int count = 0;
    for (size_t i = 0; i < s.size() && count < max_chars; ++i) {
        unsigned char uc = (unsigned char)s[i];
        char ch = (uc >= 32 && uc <= 126) ? (char)uc : '?';
        draw_char(r, cx, y, ch, scale, cr, cg, cb);
        cx += 8 * scale + 1;
        count++;
    }
}
static bool hit_box(int mx, int my, int x, int y, int w, int h) {
    return mx >= x && mx < x + w && my >= y && my < y + h;
}

constexpr int width = 960;
constexpr int height = 640;
constexpr int list_y = 92;
constexpr int row_height = 37;
constexpr int visible_rows = 10;
constexpr SDL_Rect carryover_pill{652, 23, 272, 32};
constexpr SDL_Rect engine_pill{652, 6, 272, 30};
constexpr SDL_Rect artillery_box{36, 511, 290, 28};
constexpr SDL_Rect mute_box{336, 511, 280, 28};
constexpr SDL_Rect mods_box{626, 511, 298, 28};
constexpr SDL_Rect display_box{36, 545, 248, 28};
constexpr SDL_Rect autosave_box{294, 545, 210, 28};
constexpr SDL_Rect rumble_box{514, 545, 180, 28};
constexpr SDL_Rect remap_box{704, 545, 220, 28};
constexpr SDL_Rect toggle_box{36, 582, 560, 36};
constexpr SDL_Rect play_box{606, 582, 212, 36};
constexpr SDL_Rect quit_box{828, 582, 96, 36};
constexpr SDL_Color background{22, 26, 24, 255};
constexpr SDL_Color card{31, 38, 34, 255};
constexpr SDL_Color gold{212, 168, 79, 255};
constexpr SDL_Color green{79, 168, 104, 255};
constexpr SDL_Color dim{102, 112, 106, 255};
constexpr SDL_Color ink{224, 231, 222, 255};

struct Options {
    fs::path game_dir = ".";
    fs::path bin_dir, manifest;
    fs::path campaign_tool;
    std::string screenshot, play, ngplus;
    std::string lang = "en";
    std::string engine_variant = "auto";
    bool engine_explicit = false;
    bool dry_run = false;
    bool select_only = false;
    bool select_handoff = false;
    bool timed = false;
    Uint32 timeout = 0;
};

static bool parse_options(int argc, char** argv, Options& options) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--dry-run") {
            options.dry_run = true;
            continue;
        }
        if (arg == "--select-only") {
            options.select_only = true;
            continue;
        }
        if (arg == "--select-handoff") {
            options.select_handoff = true;
            continue;
        }
        if (++i == argc) return false;
        const std::string value = argv[i];
        if (value.empty() || value.compare(0, 2, "--") == 0) return false;
        if (arg == "--game-dir") options.game_dir = fs::u8path(value);
        else if (arg == "--bin-dir") options.bin_dir = fs::u8path(value);
        else if (arg == "--manifest") options.manifest = fs::u8path(value);
        else if (arg == "--campaign-tool") options.campaign_tool = fs::u8path(value);
        else if (arg == "--play") options.play = value;
        else if (arg == "--ngplus") options.ngplus = value;
        else if (arg == "--lang") options.lang = value;
        else if (arg == "--engine") {
            if (value != "auto" && value != "plus-ai" && value != "classic") return false;
            options.engine_variant = value;
            options.engine_explicit = true;
        }
        else if (arg == "--screenshot") options.screenshot = value;
        else if (arg == "--exit-after-ms") {
            if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos)
                return false;
            errno = 0;
            const auto ms = std::strtoul(value.c_str(), nullptr, 10);
            if (errno == ERANGE || ms > SDL_MAX_UINT32) return false;
            options.timed = true;
            options.timeout = static_cast<Uint32>(ms);
        } else return false;
    }
    if (!options.ngplus.empty() && options.play.empty()) return false;
    return options.lang == "en" || options.lang == "de" || options.lang == "fr"
        || options.lang == "pl" || options.lang == "ru";
}

static std::string encode_status_path(const std::string& path) {
    if (path == "OFF") return "%4FFF";
    constexpr char hex[] = "0123456789ABCDEF";
    std::string encoded;
    for (unsigned char ch : path) {
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9') || ch == '-' || ch == '_' ||
            ch == '.' || ch == '~' || ch == '/') {
            encoded += static_cast<char>(ch);
        } else {
            encoded += '%';
            encoded += hex[ch >> 4];
            encoded += hex[ch & 15];
        }
    }
    return encoded;
}

static void fill(SDL_Renderer* renderer, SDL_Rect box, SDL_Color color) {
    fill_rect(renderer, box.x, box.y, box.w, box.h, color.r, color.g, color.b);
}

static void outline(SDL_Renderer* renderer, SDL_Rect box, SDL_Color color) {
    draw_rect(renderer, box.x, box.y, box.w, box.h, color.r, color.g, color.b);
}

static void label(SDL_Renderer* renderer, int x, int y, const std::string& value,
                  SDL_Color color, int scale = 1, int limit = 999) {
    draw_text(renderer, x, y, value, scale, color.r, color.g, color.b, limit);
}

static void button(SDL_Renderer* renderer, SDL_Rect box, const std::string& title,
                   SDL_Color color, bool primary = false) {
    fill(renderer, box, primary ? gold : card);
    outline(renderer, box, color);
    const auto limit = static_cast<std::size_t>(std::max(0, (box.w - 16) / 9));
    const auto visible = title.size() <= limit ? title
        : limit <= 3 ? std::string(limit, '.') : title.substr(0, limit - 3) + "...";
    label(renderer, box.x + (box.w - static_cast<int>(visible.size()) * 9) / 2,
          box.y + (box.h - 8) / 2, visible, primary ? background : color);
}

static void badge(SDL_Renderer* renderer, int x, int y, const std::string& title, SDL_Color color) {
    const SDL_Rect box{x, y, static_cast<int>(title.size()) * 9 + 12, 20};
    outline(renderer, box, color);
    label(renderer, x + 6, y + 6, title, color);
}

enum class Action { none, play, quit, remap };

class Selector {
public:
    Selector(Status& status_, Options& options_, const fs::path& manifest_,
             ja2n_launcher::LauncherPrefs& prefs_, ja2n_launcher::JsonValue& catalog_,
             const std::string& initial_id)
        : status(status_), options(options_), manifest(manifest_), prefs(prefs_), catalog(catalog_),
          carryover_enabled(!options.select_only || options.select_handoff) {
        refresh_engine_caps();
        if (!status.ngplus_file.empty()) {
            const auto match = std::find_if(status.carryovers.begin(), status.carryovers.end(),
                [&](const CarryOverSource& entry) { return entry.path == status.ngplus_file; });
            if (match != status.carryovers.end())
                carryover_idx = static_cast<int>(match - status.carryovers.begin());
        }
        int recommended = -1;
        for (int i = 0; i < count(); ++i) {
            const auto& campaign = status.campaigns[i];
            if (!campaign.installed) continue;
            if (campaign.id == (initial_id.empty() ? prefs.last_campaign : initial_id)) {
                selected = i;
                break;
            }
            if (recommended < 0 || campaign.id == status.recommendation ||
                (status.campaigns[recommended].id != status.recommendation &&
                 campaign.recommended && !status.campaigns[recommended].recommended))
                recommended = i;
        }
        if (selected < 0) selected = recommended;
        if (count() && selected < 0) selected = 0;
        reveal_selection();
    }

    ~Selector() {
        if (scan_thread.joinable()) scan_thread.join();
    }

    const Campaign* current() const {
        return selected < 0 ? nullptr : &status.campaigns[selected];
    }

    const CarryOverSource* active_carryover() const {
        if (!carryover_enabled || carryover_idx < 0 ||
            static_cast<std::size_t>(carryover_idx) >= status.carryovers.size()) return nullptr;
        const auto& source = status.carryovers[carryover_idx];
        return source.path.empty() ? nullptr : &source;
    }

    void render(SDL_Renderer* renderer) const {
        fill(renderer, {0, 0, width, height}, background);
        fill(renderer, {0, 0, width, 78}, card);
        fill(renderer, {24, 18, 4, 42}, gold);
        fill(renderer, {0, 77, width, 1}, dim);
        label(renderer, 36, 19, "JA2 NATIVE PORT - SELECT CAMPAIGN", gold);
        label(renderer, 36, 49, "Unified Classic Mechanics (OCTH) & Superset Weapon/Merc Pool", ink);
        const auto* campaign = current();
        if (campaign_engine_toggle(campaign)) {
            const bool plus_ai = plus_ai_effective(campaign);
            button(renderer, engine_pill, plus_ai ? "Engine: +AI Tactical [REC]"
                                                 : "Engine: Classic 7609", plus_ai ? gold : ink);
        }
        const auto* carryover = active_carryover();
        if (carryover_enabled && !status.carryovers.empty())
            button(renderer, carryover_box(), carryover ? "Carry-Over: ON (Space)"
                   : "Carry-Over: OFF (Space)", carryover ? green : dim);

        if (!count()) label(renderer, 36, 111, status.loaded ? "No campaigns reported."
                                                            : "Could not load campaign status.", ink);
        for (int i = first; i < std::min(first + visible_rows, count()); ++i) {
            const auto& campaign = status.campaigns[i];
            const int y = list_y + (i - first) * row_height;
            const SDL_Rect row{24, y, 900, row_height - 4};
            const auto row_color = !campaign.installed ? card : i == selected
                ? SDL_Color{51, 52, 37, 255} : SDL_Color{40, 50, 37, 255};
            fill(renderer, row, row_color);
            if (i == selected) {
                outline(renderer, row, gold);
                fill(renderer, {row.x, row.y, 3, row.h}, gold);
            }
            const auto color = campaign.installed ? ink : dim;
            label(renderer, 39, y + 9, campaign.name, color, 2, 31);
            int bx = 596;
            badge(renderer, bx, y + 7, campaign.engine, campaign.installed ? green : dim);
            bx += static_cast<int>(campaign.engine.size()) * 9 + 12 + 6;
            if (campaign.installed && (campaign.recommended || campaign.id == status.recommendation)) {
                const std::string rec = "[" + status.recommendation_label + "]";
                badge(renderer, bx, y + 7, rec, gold);
                bx += static_cast<int>(rec.size()) * 9 + 12 + 6;
            }
            if (!campaign.installed)
                badge(renderer, std::max(768, bx), y + 7, "[NOT INSTALLED]", dim);
            else if (campaign.completed)
                badge(renderer, std::max(848, bx), y + 7, "[DONE]", green);
        }
        if (count() > visible_rows) {
            constexpr int track = visible_rows * row_height - 4;
            const int thumb = std::max(16, track * visible_rows / count());
            fill(renderer, {932, list_y, 4, track}, card);
            fill(renderer, {932, list_y + (track - thumb) * first / (count() - visible_rows),
                            4, thumb}, dim);
        }

        fill(renderer, {24, 468, 912, 164}, card);
        const bool engine_matches = plus_ai_effective(campaign,
            prefs.last_engine.empty() ? "auto" : prefs.last_engine) == plus_ai_effective(campaign);
        const bool last_played = campaign && !prefs.last_campaign.empty() &&
                                 campaign->id == prefs.last_campaign && engine_matches;
        const bool resume = last_played && campaign->save_count > 0;
        if (campaign) label(renderer, 36, 474, campaign->sectors_note, ink, 1, 98);
        if (!scan_status.empty()) {
            label(renderer, 36, 490, scan_status, scan_color, 1, 98);
        } else if (campaign) {
            const std::string tag = resume ? "[RESUME LAST]  " : last_played ? "[LAST PLAYED]  " : "";
            const auto info = tag +
                "Saves: " + std::to_string(campaign->save_count) +
                "  |  NG+: " + (status.carryovers.empty() ? "None" : "Ready") +
                "  |  A=Play B=Quit X=NG+ Y=Eng";
            label(renderer, 36, 490, info, ink, 1, 98);
        }
        fill(renderer, {36, 505, 888, 1}, dim);
        if (!plus_ai_effective(campaign)) {
            button(renderer, artillery_box, "Artillery: +AI Only [R/LB]", dim);
        } else {
            const bool full = prefs.plus_ai_artillery == "full";
            button(renderer, artillery_box, full ? "Artillery: Full [R/LB]" : "Artillery: Balanced [R/LB]",
                   full ? green : gold);
        }
        button(renderer, mute_box, prefs.mute_unfocused ? "Mute Unfocused: ON [M/Back]" : "Mute Unfocused: OFF [M/Back]",
               prefs.mute_unfocused ? green : ink);
        const bool scan_active = scanning.load();
        button(renderer, mods_box, scan_active ? "Scanning Mods/... [I/Start]" : "Scan & Install Mods/ [I/Start]",
               scan_active ? gold : ink);
        const std::string display = prefs.display_mode == "sharp" ? "Sharp" :
            prefs.display_mode == "integer" ? "Int" : prefs.display_mode == "crt" ? "CRT" : "Linear";
        button(renderer, display_box, "Display: " + display + " [V/RB]", ink);
        button(renderer, autosave_box, prefs.sector_autosave ? "Sector Save: ON [S]" : "Sector Save: OFF [S]", ink);
        button(renderer, rumble_box, prefs.rumble ? "Rumble: ON [U]" : "Rumble: OFF [U]", ink);
        button(renderer, remap_box, "Remap Controls [C]", can_play() && !scan_active ? ink : dim);
        if (carryover_enabled) {
            if (status.carryovers.empty())
                button(renderer, toggle_box, "Carry-Over: none yet (save or extract in-game)", dim);
            else if (carryover)
                button(renderer, toggle_box, "[X] " + carryover->label,
                       carryover->kind == "chopper" ? gold : green);
            else
                button(renderer, toggle_box, "[ ] Fresh Start (click/Space to import save)", dim);
        }
        button(renderer, play_box, resume ? "RESUME CAMPAIGN" : "PLAY CAMPAIGN",
               can_play() ? gold : dim, can_play());
        button(renderer, quit_box, "QUIT", ink);
    }

    Action click(int x, int y, bool double_click, bool touch = false) {
        if (campaign_engine_toggle(current()) && hit_box(x, y, engine_pill.x, engine_pill.y, engine_pill.w, engine_pill.h)) {
            toggle_engine();
            return Action::none;
        }
        if (hit_box(x, y, quit_box.x, quit_box.y, quit_box.w, quit_box.h)) return quit();
        if (hit_box(x, y, play_box.x, play_box.y, play_box.w, play_box.h)) return play();
        if (hit_box(x, y, display_box.x, display_box.y, display_box.w, display_box.h)) {
            toggle_display();
            return Action::none;
        }
        if (hit_box(x, y, autosave_box.x, autosave_box.y, autosave_box.w, autosave_box.h)) {
            toggle_autosave();
            return Action::none;
        }
        if (hit_box(x, y, rumble_box.x, rumble_box.y, rumble_box.w, rumble_box.h)) {
            toggle_rumble();
            return Action::none;
        }
        if (hit_box(x, y, remap_box.x, remap_box.y, remap_box.w, remap_box.h)) return trigger_remap();
        if (hit_box(x, y, artillery_box.x, artillery_box.y, artillery_box.w, artillery_box.h)) {
            toggle_artillery();
            return Action::none;
        }
        if (hit_box(x, y, mute_box.x, mute_box.y, mute_box.w, mute_box.h)) {
            toggle_mute();
            return Action::none;
        }
        if (hit_box(x, y, mods_box.x, mods_box.y, mods_box.w, mods_box.h)) {
            start_mod_scan();
            return Action::none;
        }
        const auto carryover = carryover_box();
        if (carryover_enabled && (hit_box(x, y, toggle_box.x, toggle_box.y, toggle_box.w, toggle_box.h)
            || (!status.carryovers.empty() &&
                hit_box(x, y, carryover.x, carryover.y, carryover.w, carryover.h)))) {
            toggle();
            return Action::none;
        }
        if (!hit_box(x, y, 24, list_y, 900, visible_rows * row_height)
            || (y - list_y) % row_height >= row_height - 4) return Action::none;
        const int row = first + (y - list_y) / row_height;
        if (row >= count()) return Action::none;
        const Uint32 now = SDL_GetTicks();
        const bool repeat = selected == row && (touch
            ? last_touch_row == row && now - last_touch_time <= 400
            : double_click);
        if (selected != row && !scanning.load()) scan_status.clear();
        selected = row;
        last_touch_row = touch ? row : -1;
        last_touch_time = now;
        return repeat ? play() : Action::none;
    }

    void toggle() {
        if (carryover_enabled && !status.carryovers.empty() && ++carryover_idx == static_cast<int>(status.carryovers.size()))
            carryover_idx = -1;
    }

    void toggle_engine() {
        const auto* campaign = current();
        if (!campaign_engine_toggle(campaign) || scanning.load()) return;
        options.engine_variant = plus_ai_effective(campaign) ? "classic" : "plus-ai";
        reload_status(true);
    }

    void set_scan_status(std::string status, bool warning) {
        scan_status = std::move(status);
        scan_color = warning ? gold : ink;
    }

    void toggle_artillery() {
        if (!plus_ai_effective(current())) return;
        const auto previous = prefs.plus_ai_artillery;
        prefs.plus_ai_artillery = previous == "full" ? "balanced" : "full";
        try {
            ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
        } catch (const std::exception& error) {
            prefs.plus_ai_artillery = previous;
            set_scan_status(std::string("Warning: ") + error.what(), true);
        }
    }

    void toggle_mute() {
        const bool previous = prefs.mute_unfocused;
        prefs.mute_unfocused = !previous;
        try {
            ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            ja2n_launcher::sync_native_ini_mute(options.game_dir, prefs.mute_unfocused);
        } catch (const std::exception& error) {
            prefs.mute_unfocused = previous;
            try {
                ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            } catch (const std::exception&) {
                prefs.mute_unfocused = !previous;
            }
            set_scan_status(std::string("Error: ") + error.what(), true);
        }
    }

    void toggle_display() {
        const auto previous = prefs.display_mode;
        const auto next = previous == "linear" ? "sharp" : previous == "sharp" ? "integer" :
            previous == "integer" ? "crt" : "linear";
        prefs.display_mode = next;
        try {
            ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            ja2n_launcher::sync_native_ini_display_mode(options.game_dir, prefs.display_mode);
        } catch (const std::exception& error) {
            prefs.display_mode = previous;
            try {
                ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            } catch (const std::exception&) {
                prefs.display_mode = next;
            }
            set_scan_status(std::string("Error: ") + error.what(), true);
        }
    }

    void toggle_autosave() {
        const bool previous = prefs.sector_autosave;
        prefs.sector_autosave = !previous;
        try {
            ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            ja2n_launcher::sync_native_ini_bool(options.game_dir, "sector_autosave", prefs.sector_autosave);
        } catch (const std::exception& error) {
            prefs.sector_autosave = previous;
            try {
                ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            } catch (const std::exception&) {
                prefs.sector_autosave = !previous;
            }
            set_scan_status(std::string("Error: ") + error.what(), true);
        }
    }

    void toggle_rumble() {
        const bool previous = prefs.rumble;
        prefs.rumble = !previous;
        try {
            ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            ja2n_launcher::sync_native_ini_bool(options.game_dir, "rumble", prefs.rumble);
        } catch (const std::exception& error) {
            prefs.rumble = previous;
            try {
                ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
            } catch (const std::exception&) {
                prefs.rumble = !previous;
            }
            set_scan_status(std::string("Error: ") + error.what(), true);
        }
    }

    Action trigger_remap() const {
        return can_play() && !scanning.load() ? Action::remap : Action::none;
    }

    void start_mod_scan() {
        if (scanning.load()) return;
        if (scan_thread.joinable()) scan_thread.join();
        scan_status = "Scanning Mods/ for campaign archives...";
        scan_color = gold;
        scanning = true;
        try {
            scan_thread = std::thread([this] {
                ja2n_launcher::ModScanResult result;
                try {
                    result = ja2n_launcher::install_dropin_mods(options.game_dir, options.bin_dir,
                                                                options.campaign_tool);
                } catch (const std::exception& error) {
                    result.message = error.what();
                }
                {
                    std::lock_guard<std::mutex> lock(scan_mutex);
                    scan_result = std::move(result);
                }
                scan_done = true;
            });
        } catch (const std::system_error& error) {
            scanning = false;
            scan_status = std::string("Error: ") + error.what();
        }
    }

    bool poll_mod_scan() {
        if (!scan_done.exchange(false)) return false;
        scan_thread.join();
        scanning = false;
        {
            std::lock_guard<std::mutex> lock(scan_mutex);
            scan_status = (scan_result.ok ? "OK: " : "Error: ") + scan_result.message;
            scan_color = !scan_result.ok ? gold : scan_result.installed ? green : ink;
        }
        reload_status(false);
        return quit_pending;
    }

    Action quit() {
        if (!scanning.load()) return Action::quit;
        quit_pending = true;
        set_scan_status("Finishing Mods/ scan before exit...", true);
        return Action::none;
    }

private:
    void reload_status(bool require_installed) {
        const auto id = current() ? current()->id : std::string{};
        const auto path = active_carryover() ? active_carryover()->path : std::string{};
        ja2n_launcher::JsonValue refreshed_catalog;
        auto refreshed = ja2n_launcher::load_status(options.game_dir, options.bin_dir, options.lang,
                                                     manifest, &refreshed_catalog, options.engine_variant);
        if (!refreshed.loaded) return;
        status = std::move(refreshed);
        catalog = std::move(refreshed_catalog);
        refresh_engine_caps();
        const auto campaign = std::find_if(status.campaigns.begin(), status.campaigns.end(),
            [&](const Campaign& entry) { return entry.id == id && (!require_installed || entry.installed); });
        const auto recommended = std::find_if(status.campaigns.begin(), status.campaigns.end(),
            [](const Campaign& entry) { return entry.recommended; });
        const auto choice = campaign == status.campaigns.end() ? recommended : campaign;
        selected = choice == status.campaigns.end() ? (count() ? 0 : -1)
            : static_cast<int>(choice - status.campaigns.begin());
        const auto carryover = std::find_if(status.carryovers.begin(), status.carryovers.end(),
            [&](const CarryOverSource& entry) { return entry.path == path; });
        carryover_idx = carryover == status.carryovers.end() ? -1
            : static_cast<int>(carryover - status.carryovers.begin());
        last_touch_row = -1;
        reveal_selection();
    }

public:
    void move(Sint64 delta) {
        if (!count()) return;
        const auto next = std::clamp<Sint64>(selected + delta, 0, count() - 1);
        if (next != selected) {
            last_touch_row = -1;
            if (!scanning.load()) scan_status.clear();
        }
        selected = static_cast<int>(next);
        reveal_selection();
    }

    void stick(Sint16 value) {
        const int direction = value < -16000 ? -1 : value > 16000 ? 1 : 0;
        if (!direction && value > -8000 && value < 8000) stick_direction = 0;
        if (direction && direction != stick_direction) {
            stick_direction = direction;
            next_stick_move = SDL_GetTicks() + 325;
            move(direction);
        }
    }

    void repeat_stick() {
        const Uint32 now = SDL_GetTicks();
        if (stick_direction && SDL_TICKS_PASSED(now, next_stick_move)) {
            move(stick_direction);
            next_stick_move = now + 110;
        }
    }

    Action play() {
        if (scanning.load()) {
            set_scan_status("Wait for Mods/ scan to finish...", true);
            return Action::none;
        }
        return can_play() ? Action::play : Action::none;
    }

private:
    SDL_Rect carryover_box() const {
        return campaign_engine_toggle(current()) ? SDL_Rect{652, 41, 272, 30} : carryover_pill;
    }

    int count() const { return static_cast<int>(status.campaigns.size()); }
    bool can_play() const { return current() && current()->installed; }

    void reveal_selection() {
        first = std::clamp(first, 0, std::max(0, count() - visible_rows));
        if (selected < 0) return;
        if (selected < first) first = selected;
        if (selected >= first + visible_rows) first = selected - visible_rows + 1;
    }

    void refresh_engine_caps() {
        has_ai_payload = ja2n_launcher::detail::has_payload(
            ja2n_launcher::resolve_ci(options.game_dir, "Data-PlusAI"));
        has_ja2 = !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2", options.lang).empty();
        has_ja2_ai = !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2-ai", options.lang).empty();
        has_ub = !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2-ub", options.lang).empty();
        has_ub_ai = !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2-ub-ai", options.lang).empty();
    }

    bool campaign_has_classic(const Campaign* campaign) const {
        if (!campaign) return has_ja2 || has_ub;
        return campaign->engine == "ja2" ? has_ja2 : campaign->engine == "ja2-ub" && has_ub;
    }

    bool campaign_has_plus_ai(const Campaign* campaign) const {
        if (!campaign) return has_ai_payload && (has_ja2_ai || has_ub_ai);
        return has_ai_payload && (campaign->engine == "ja2" ? has_ja2_ai
            : campaign->engine == "ja2-ub" && has_ub_ai);
    }

    bool campaign_engine_toggle(const Campaign* campaign) const {
        if (!campaign) return has_ai_payload && ((has_ja2 && has_ja2_ai) || (has_ub && has_ub_ai));
        return campaign_has_classic(campaign) && campaign_has_plus_ai(campaign);
    }

    bool plus_ai_effective(const Campaign* campaign, const std::string& variant) const {
        if (!campaign) return variant == "plus-ai" || (variant == "auto" && campaign_has_plus_ai(nullptr));
        if (variant == "classic") return false;
        if (variant == "plus-ai" && campaign->engine == "ja2") return true;
        return (variant == "plus-ai" || (variant == "auto" && has_ai_payload)) &&
            (campaign->engine == "ja2" ? has_ja2_ai : campaign->engine == "ja2-ub" && has_ub_ai);
    }

    bool plus_ai_effective(const Campaign* campaign) const {
        return plus_ai_effective(campaign, options.engine_variant);
    }

    Status& status;
    Options& options;
    const fs::path& manifest;
    ja2n_launcher::LauncherPrefs& prefs;
    ja2n_launcher::JsonValue& catalog;
    const bool carryover_enabled;
    bool has_ai_payload = false;
    bool has_ja2 = false, has_ja2_ai = false;
    bool has_ub = false, has_ub_ai = false;
    int carryover_idx = -1;
    int selected = -1;
    int first = 0;
    int last_touch_row = -1;
    int stick_direction = 0;
    Uint32 last_touch_time = 0;
    Uint32 next_stick_move = 0;
    std::atomic<bool> scanning{false};
    std::atomic<bool> scan_done{false};
    bool quit_pending = false;
    std::mutex scan_mutex;
    ja2n_launcher::ModScanResult scan_result;
    std::string scan_status;
    SDL_Color scan_color = ink;
    std::thread scan_thread;
};

static bool save_screenshot(SDL_Renderer* r, int w, int h, const std::string& path) {
    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!surface) return false;
    const bool saved = SDL_RenderReadPixels(r, nullptr, SDL_PIXELFORMAT_ARGB8888,
                                            surface->pixels, surface->pitch) == 0
        && SDL_SaveBMP(surface, path.c_str()) == 0;
    SDL_FreeSurface(surface);
    return saved;
}

static void render(SDL_Renderer* r, const Selector& sel, const Status&, int w, int h) {
    fill(r, {0, 0, w, h}, background);
    sel.render(r);
}

constexpr int unavailable = 75;

static int show_selector(Options& options, Status& status, const fs::path& manifest,
                         ja2n_launcher::LauncherPrefs& prefs, ja2n_launcher::JsonValue& catalog,
                         std::string& chosen_id, std::string& chosen_ngplus, Action& selection) {
    Selector selector(status, options, manifest, prefs, catalog, chosen_id);
    chosen_id.clear();
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        SDL_Quit();
        return unavailable;
    }
    SDL_Window* window = SDL_CreateWindow("JA2 Native Port", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, width, height, 0);
    SDL_Renderer* renderer = window ? SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED)
                                    : nullptr;
    if (window && !renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        std::fprintf(stderr, "Could not create SDL window or renderer: %s\n", SDL_GetError());
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        return unavailable;
    }

    // SDL queues device-added events for controllers already connected at initialization.
    std::vector<SDL_GameController*> controllers;
    const Uint32 start = SDL_GetTicks();
    Action action = Action::none;
    int result = 0;
    bool first_frame = true;
    do {
        if (selector.poll_mod_scan()) {
            action = Action::quit;
            break;
        }
        render(renderer, selector, status, width, height);
        if (first_frame && !options.screenshot.empty()) {
            int w, h;
            if (SDL_GetRendererOutputSize(renderer, &w, &h) != 0
                || !save_screenshot(renderer, w, h, options.screenshot)) {
                std::fprintf(stderr, "Could not save screenshot %s: %s\n",
                             options.screenshot.c_str(), SDL_GetError());
                result = unavailable;
                break;
            }
        }
        SDL_RenderPresent(renderer);
        first_frame = false;
        if (options.timed && SDL_GetTicks() - start >= options.timeout) break;

        SDL_Event event;
        while (action == Action::none && SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_QUIT:
                action = selector.quit();
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym) {
                case SDLK_ESCAPE: action = selector.quit(); break;
                case SDLK_e: if (!event.key.repeat) selector.toggle_engine(); break;
                case SDLK_r: if (!event.key.repeat) selector.toggle_artillery(); break;
                case SDLK_m: if (!event.key.repeat) selector.toggle_mute(); break;
                case SDLK_i: if (!event.key.repeat) selector.start_mod_scan(); break;
                case SDLK_v: if (!event.key.repeat) selector.toggle_display(); break;
                case SDLK_s: if (!event.key.repeat) selector.toggle_autosave(); break;
                case SDLK_u: if (!event.key.repeat) selector.toggle_rumble(); break;
                case SDLK_c: if (!event.key.repeat) action = selector.trigger_remap(); break;
                case SDLK_UP: selector.move(-1); break;
                case SDLK_DOWN: selector.move(1); break;
                case SDLK_PAGEUP: selector.move(-visible_rows); break;
                case SDLK_PAGEDOWN: selector.move(visible_rows); break;
                case SDLK_RETURN:
                case SDLK_KP_ENTER: action = selector.play(); break;
                case SDLK_SPACE:
                case SDLK_x:
                case SDLK_n: if (!event.key.repeat) selector.toggle(); break;
                }
                break;
            case SDL_MOUSEBUTTONUP:
                if (event.button.button == SDL_BUTTON_LEFT && event.button.which != SDL_TOUCH_MOUSEID)
                    action = selector.click(event.button.x, event.button.y, event.button.clicks >= 2);
                break;
            case SDL_MOUSEWHEEL:
                selector.move(event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED
                              ? event.wheel.y : -static_cast<Sint64>(event.wheel.y));
                break;
            case SDL_FINGERUP:
                if (event.tfinger.touchId != SDL_MOUSE_TOUCHID)
                    action = selector.click(static_cast<int>(event.tfinger.x * width),
                                            static_cast<int>(event.tfinger.y * height), false, true);
                break;
            case SDL_CONTROLLERDEVICEADDED:
                if (auto* controller = SDL_GameControllerOpen(event.cdevice.which))
                    controllers.push_back(controller);
                break;
            case SDL_CONTROLLERDEVICEREMOVED: {
                auto controller = std::find_if(controllers.begin(), controllers.end(), [&](auto* item) {
                    return SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(item)) == event.cdevice.which;
                });
                if (controller != controllers.end()) {
                    SDL_GameControllerClose(*controller);
                    controllers.erase(controller);
                    selector.stick(0);
                }
                break;
            }
            case SDL_CONTROLLERAXISMOTION:
                if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY) selector.stick(event.caxis.value);
                break;
            case SDL_CONTROLLERBUTTONDOWN:
                switch (event.cbutton.button) {
                case SDL_CONTROLLER_BUTTON_DPAD_UP: selector.move(-1); break;
                case SDL_CONTROLLER_BUTTON_DPAD_DOWN: selector.move(1); break;
                case SDL_CONTROLLER_BUTTON_A: action = selector.play(); break;
                case SDL_CONTROLLER_BUTTON_B: action = selector.quit(); break;
                case SDL_CONTROLLER_BUTTON_X: selector.toggle(); break;
                case SDL_CONTROLLER_BUTTON_Y: selector.toggle_engine(); break;
                case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: selector.toggle_artillery(); break;
                case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: selector.toggle_display(); break;
                case SDL_CONTROLLER_BUTTON_BACK: selector.toggle_mute(); break;
                case SDL_CONTROLLER_BUTTON_START: selector.start_mod_scan(); break;
                }
                break;
            }
        }
        if (action == Action::none) {
            selector.repeat_stick();
            SDL_Delay(8);
        }
    } while (action == Action::none);

    for (auto* controller : controllers) SDL_GameControllerClose(controller);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    selection = action;
    if (action != Action::play && action != Action::remap) return result;

    chosen_id = selector.current()->id;
    const auto* carryover = selector.active_carryover();
    chosen_ngplus = carryover ? carryover->path : std::string{};
    return 0;
}

static int run_selector(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--version") {
        std::printf("ja2-campaign-gui " JA2N_VERSION "\n");
        return 0;
    }

    Options options;
    if (!parse_options(argc, argv, options)) {
        std::fprintf(stderr, "Usage: %s [--game-dir DIR] [--bin-dir DIR] [--manifest FILE]"
                     " [--campaign-tool FILE] [--lang en|de|fr|pl|ru] [--engine auto|plus-ai|classic] [--dry-run]"
                     " [--screenshot FILE] [--exit-after-ms MS] [--select-only|--select-handoff]"
                     " [--play ID [--ngplus FILE]]\n", argv[0]);
        return unavailable;
    }

    SDL_SetMainReady();
    try {
        char* base = SDL_GetBasePath();
        const fs::path executable_dir = ja2n_launcher::detail::normalized_dir(
            base ? fs::u8path(base) : fs::current_path());
        SDL_free(base);
        if (options.bin_dir.empty()) options.bin_dir = executable_dir;
        const auto manifest_path = ja2n_launcher::resolve_manifest(
            options.game_dir, executable_dir, options.manifest);
        auto prefs = ja2n_launcher::load_launcher_prefs(options.game_dir);
        const auto requested_variant = options.engine_variant;
        if (!options.engine_explicit && (prefs.last_engine == "plus-ai" || prefs.last_engine == "classic")) {
            const bool has_ai_payload =
                ja2n_launcher::detail::has_payload(ja2n_launcher::resolve_ci(options.game_dir, "Data-PlusAI"));
            const bool has_plus_ai = has_ai_payload && (
                !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2-ai", options.lang).empty() ||
                !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2-ub-ai", options.lang).empty());
            const bool has_classic =
                !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2", options.lang).empty() ||
                !ja2n_launcher::detail::engine_binary(options.bin_dir, "ja2-ub", options.lang).empty();
            if ((prefs.last_engine == "plus-ai" && has_plus_ai) ||
                (prefs.last_engine == "classic" && has_classic))
                options.engine_variant = prefs.last_engine;
        }

        bool direct_play = !options.play.empty();
        std::string remembered_id;
        for (;;) {
            ja2n_launcher::JsonValue catalog;
            auto status = ja2n_launcher::load_status(options.game_dir, options.bin_dir,
                options.lang, manifest_path, &catalog, options.engine_variant);
            std::string chosen_id = remembered_id, chosen_ngplus;
            Action selection = Action::play;
            if (direct_play) {
                chosen_id = options.play;
                if (!options.ngplus.empty())
                    chosen_ngplus = fs::absolute(fs::u8path(options.ngplus)).u8string();
                direct_play = false;
            } else {
                if (!status.loaded || status.campaigns.empty()) {
                    std::fprintf(stderr, "Could not load campaign status.\n");
                    return unavailable;
                }
                const int rc = show_selector(options, status, manifest_path, prefs, catalog,
                                             chosen_id, chosen_ngplus, selection);
                if (rc != 0 || chosen_id.empty()) return rc;
            }
            remembered_id = chosen_id;
            if (selection == Action::remap) {
                bool handoff_changed = false;
                const int rc = ja2n_launcher::run_campaign_once(options.game_dir, options.bin_dir,
                    chosen_id, "", options.lang, catalog, options.dry_run, handoff_changed,
                    options.engine_variant, prefs.plus_ai_artillery, prefs, /*pad_mapper=*/true);
                if (rc != 0) std::fprintf(stderr, "Controller mapper exited with code %d\n", rc);
                continue;
            }
            if (options.select_handoff) {
                const auto selection = chosen_ngplus.empty() ? "OFF" : encode_status_path(chosen_ngplus);
                std::printf("%s\t%s", chosen_id.c_str(), selection.c_str());
                if (options.engine_variant != requested_variant)
                    std::printf("\t%s", options.engine_variant.c_str());
                std::printf("\n");
                return 0;
            }
            if (options.select_only) {
                std::printf("%s\n", chosen_id.c_str());
                return 0;
            }

            bool handoff_changed = false;
            const int rc = ja2n_launcher::run_campaign_once(options.game_dir, options.bin_dir,
                chosen_id, chosen_ngplus, options.lang, catalog, options.dry_run, handoff_changed,
                options.engine_variant, prefs.plus_ai_artillery, prefs);
            if (!options.dry_run && !chosen_id.empty()) {
                prefs.last_campaign = chosen_id;
                const auto base_engine = ja2n_launcher::detail::find_campaign(catalog, chosen_id)["engine"].string();
                const bool ai_payload = ja2n_launcher::detail::has_payload(
                    ja2n_launcher::resolve_ci(options.game_dir, "Data-PlusAI"));
                const auto engine = ja2n_launcher::detail::selected_engine(options.bin_dir, base_engine,
                    options.lang, options.engine_variant, ai_payload);
                prefs.last_engine = engine.name == base_engine ? "classic" : "plus-ai";
                try {
                    ja2n_launcher::save_launcher_prefs(options.game_dir, prefs);
                    ja2n_launcher::sync_native_ini_prefs(options.game_dir, prefs);
                } catch (const std::exception& error) {
                    std::fprintf(stderr, "[ja2n] warning: could not save preferences: %s\n", error.what());
                }
            }
            if (options.dry_run || rc != 0 || !handoff_changed) return rc;
        }
    } catch (const std::exception& error) {
        std::fprintf(stderr, "%s\n", error.what());
        return unavailable;
    }
}

int main(int argc, char** argv) {
#ifdef _WIN32
    (void)argv;
    try {
        std::unique_ptr<LPWSTR, decltype(&LocalFree)> wide(
            CommandLineToArgvW(GetCommandLineW(), &argc), &LocalFree);
        if (!wide) throw std::runtime_error("Cannot read command line");
        std::vector<std::string> arguments;
        for (int i = 0; i < argc; ++i) arguments.push_back(fs::path(wide.get()[i]).u8string());
        std::vector<char*> utf8;
        for (auto& argument : arguments) utf8.push_back(argument.data());
        utf8.push_back(nullptr);
        return run_selector(argc, utf8.data());
    } catch (const std::exception& error) {
        std::fprintf(stderr, "%s\n", error.what());
        return unavailable;
    }
#else
    return run_selector(argc, argv);
#endif
}
