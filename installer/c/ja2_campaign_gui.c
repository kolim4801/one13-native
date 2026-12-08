#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif

#ifndef SDL_MAIN_HANDLED
#define SDL_MAIN_HANDLED
#endif
#include <SDL.h>

#include "ja2c_campaign.h"
#include "ja2c_install.h"
#include "ja2c_ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.5.1"
#endif

#define CAMP_W 960
#define CAMP_H 640
#define LIST_Y 92
#define ROW_H 37
#define VIS_ROWS 10

typedef struct {
    char game_dir[JA2C_MAX_PATH];
    char bin_dir[JA2C_MAX_PATH];
    char manifests_dir[JA2C_MAX_PATH];
    char mods_dir[JA2C_MAX_PATH];
    char lang[16];
    char engine_variant[16];
    bool engine_explicit;
    char play_id[64];
    char ngplus_arg[JA2C_MAX_PATH];
    char screenshot[JA2C_MAX_PATH];
    bool dry_run;
    bool select_only;
    bool select_handoff;
    Uint32 exit_after_ms;
} CampOpts;

typedef enum { ACT_NONE = 0, ACT_PLAY, ACT_REMAP, ACT_QUIT } GuiAction;

typedef struct {
    CampOpts opt;
    Ja2Catalog cat;
    Ja2LauncherPrefs prefs;
    Ja2CampaignState state;
    size_t selected;
    size_t scroll;
    size_t carryover_idx; /* 0 = OFF, 1..carryover_count = state.carryovers[idx-1] */
    char* full_credits;
    Ja2CreditsModal credits;
    Ja2FileBrowser browser;

    SDL_mutex* mtx;
    SDL_Thread* worker;
    bool worker_busy;
    bool worker_done;
    bool worker_ok;
    bool worker_all;
    char worker_camp_id[64];
    int mod_pct;
    char mod_status[256];
} CampGui;

static void probe_camp_paths(CampOpts* o) {
    char canon[JA2C_MAX_PATH];
    if (ja2c_canonical_dir(o->game_dir, canon, sizeof(canon))) snprintf(o->game_dir, sizeof(o->game_dir), "%s", canon);
    char exe_d[JA2C_MAX_PATH] = "";
    ja2c_exe_dir(exe_d, sizeof(exe_d));
    if (!o->bin_dir[0]) {
        char cand[JA2C_MAX_PATH];
        ja2c_path_join(cand, sizeof(cand), o->game_dir, "../bin");
        if (ja2c_is_dir(cand)) ja2c_canonical_dir(cand, o->bin_dir, sizeof(o->bin_dir));
        else if (exe_d[0]) snprintf(o->bin_dir, sizeof(o->bin_dir), "%s", exe_d);
        else snprintf(o->bin_dir, sizeof(o->bin_dir), "%s", o->game_dir);
    }
    if (!o->manifests_dir[0]) {
        const char* roots[3] = {o->game_dir, exe_d[0] ? exe_d : NULL, "."};
        const char* subs[4] = {"installer/manifests", "../installer/manifests", "manifests", "../manifests"};
        for (int r = 0; r < 3; ++r) {
            if (!roots[r] || !roots[r][0]) continue;
            for (int s = 0; s < 4; ++s) {
                char c[JA2C_MAX_PATH], m[JA2C_MAX_PATH];
                ja2c_path_join(c, sizeof(c), roots[r], subs[s]);
                ja2c_path_join(m, sizeof(m), c, "campaigns.json");
                if (ja2c_file_exists(m)) { ja2c_canonical_dir(c, o->manifests_dir, sizeof(o->manifests_dir)); return; }
            }
        }
    }
}

static void load_controller_db(const CampGui* g) {
    char exe_d[JA2C_MAX_PATH] = "", cand[JA2C_MAX_PATH];
    ja2c_exe_dir(exe_d, sizeof(exe_d));
    const char* roots[3] = {g->opt.game_dir, exe_d[0] ? exe_d : NULL, "."};
    const char* rels[3] = {"gamecontrollerdb.txt", "installer/gamecontrollerdb.txt", "../installer/gamecontrollerdb.txt"};
    for (int r = 0; r < 3; ++r) {
        if (!roots[r] || !roots[r][0]) continue;
        for (int k = 0; k < 3; ++k) {
            ja2c_path_join(cand, sizeof(cand), roots[r], rels[k]);
            if (ja2c_file_exists(cand)) { SDL_GameControllerAddMappingsFromFile(cand); return; }
        }
    }
}

static void refresh_campaigns(CampGui* g, bool reset_sel) {
    char prev_id[64] = "";
    if (!reset_sel && g->selected < g->state.count) snprintf(prev_id, sizeof(prev_id), "%s", g->state.campaigns[g->selected].id);
    ja2c_scan_campaigns(g->opt.game_dir, g->opt.bin_dir, g->opt.lang, g->opt.engine_variant, &g->cat, &g->state);
    if (reset_sel) {
        g->selected = 0;
        for (size_t i = 0; i < g->state.count; ++i) {
            if (g->state.campaigns[i].last_played) { g->selected = i; break; }
            if (g->state.campaigns[i].recommended) g->selected = i;
        }
    } else if (prev_id[0]) {
        for (size_t i = 0; i < g->state.count; ++i) {
            if (strcmp(g->state.campaigns[i].id, prev_id) == 0) { g->selected = i; break; }
        }
    }
    if (g->selected >= g->scroll + VIS_ROWS) g->scroll = g->selected - VIS_ROWS + 1;
    if (g->selected < g->scroll) g->scroll = g->selected;
    if (g->carryover_idx > g->state.carryover_count) g->carryover_idx = 0;
}

static void mod_dl_cb(uint64_t done, uint64_t total, void* ud) {
    CampGui* g = (CampGui*)ud;
    if (!g || total == 0) return;
    int pct = (int)((done * 100ULL) / total);
    SDL_LockMutex(g->mtx);
    g->mod_pct = pct;
    snprintf(g->mod_status, sizeof(g->mod_status), "Downloading verified mod (%d%%)...", pct);
    SDL_UnlockMutex(g->mtx);
}

static void mod_log_cb(const char* msg, void* ud) {
    CampGui* g = (CampGui*)ud;
    if (!g || !msg || !msg[0]) return;
    SDL_LockMutex(g->mtx);
    snprintf(g->mod_status, sizeof(g->mod_status), "%.255s", msg);
    SDL_UnlockMutex(g->mtx);
}

static int mod_worker_fn(void* data) {
    CampGui* g = (CampGui*)data;
    char err[512] = "";
    bool ok = false;
    if (g->worker_all) {
        int cnt = 0;
        ok = ja2c_install_all_mods(g->opt.game_dir, g->opt.manifests_dir, g->opt.mods_dir,
                                   false, mod_dl_cb, NULL, mod_log_cb, g, &cnt, err, sizeof(err));
    } else {
        ok = ja2c_install_single_campaign_mod(g->opt.game_dir, g->opt.manifests_dir, g->worker_camp_id,
                                               g->opt.mods_dir, false, mod_dl_cb, NULL, mod_log_cb, g, err, sizeof(err));
    }
    SDL_LockMutex(g->mtx);
    g->worker_ok = ok;
    g->worker_done = true;
    g->mod_pct = ok ? 100 : g->mod_pct;
    snprintf(g->mod_status, sizeof(g->mod_status), "%s", ok ? "Mod installation complete!" : (err[0] ? err : "Mod install failed"));
    SDL_UnlockMutex(g->mtx);
    return ok ? 0 : 1;
}

static void start_mod_install(CampGui* g, bool all, const char* camp_id) {
    if (g->worker_busy) return;
    g->worker_busy = true;
    g->worker_done = false;
    g->worker_ok = false;
    g->worker_all = all;
    snprintf(g->worker_camp_id, sizeof(g->worker_camp_id), "%s", camp_id ? camp_id : "");
    g->mod_pct = 5;
    snprintf(g->mod_status, sizeof(g->mod_status), all ? "Scanning / Installing all missing verified mods..." : "Installing verified mod...");
    g->worker = SDL_CreateThread(mod_worker_fn, "ja2_mod", g);
}

static void cycle_artillery(CampGui* g) {
    snprintf(g->prefs.plus_ai_artillery, sizeof(g->prefs.plus_ai_artillery),
             strcmp(g->prefs.plus_ai_artillery, "full") == 0 ? "balanced" : "full");
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
}

static void cycle_display(CampGui* g) {
    static const char* const modes[4] = {"linear", "sharp", "integer", "crt"};
    int cur = 0;
    for (int i = 0; i < 4; ++i) if (strcmp(g->prefs.display_mode, modes[i]) == 0) cur = i;
    snprintf(g->prefs.display_mode, sizeof(g->prefs.display_mode), "%s", modes[(cur + 1) % 4]);
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
    ja2c_sync_native_ini_prefs(g->opt.game_dir, &g->prefs);
}

static void toggle_engine(CampGui* g) {
    if (strcmp(g->opt.engine_variant, "plus-ai") == 0) snprintf(g->opt.engine_variant, sizeof(g->opt.engine_variant), "classic");
    else if (strcmp(g->opt.engine_variant, "classic") == 0) snprintf(g->opt.engine_variant, sizeof(g->opt.engine_variant), "auto");
    else snprintf(g->opt.engine_variant, sizeof(g->opt.engine_variant), "plus-ai");
    snprintf(g->prefs.last_engine, sizeof(g->prefs.last_engine), "%s", g->opt.engine_variant);
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
    refresh_campaigns(g, false);
}

static void move_sel(CampGui* g, int delta) {
    if (g->state.count == 0) return;
    if (delta < 0) {
        size_t d = (size_t)(-delta);
        g->selected = (g->selected > d) ? (g->selected - d) : 0;
    } else {
        size_t d = (size_t)delta;
        g->selected = (g->selected + d < g->state.count) ? (g->selected + d) : (g->state.count - 1);
    }
    if (g->selected < g->scroll) g->scroll = g->selected;
    if (g->selected >= g->scroll + VIS_ROWS) g->scroll = g->selected - VIS_ROWS + 1;
}

static void render_gui(SDL_Renderer* r, CampGui* g) {
    static const SDL_Rect cred_btn = {496, 12, 144, 28};
    static const SDL_Rect engine_pill = {652, 8, 272, 28};
    static const SDL_Rect carryover_pill = {652, 42, 272, 28};
    static const SDL_Rect artillery_box = {36, 511, 290, 28};
    static const SDL_Rect mute_box = {336, 511, 280, 28};
    static const SDL_Rect mods_box = {626, 511, 298, 28};
    static const SDL_Rect display_box = {36, 545, 248, 28};
    static const SDL_Rect autosave_box = {294, 545, 210, 28};
    static const SDL_Rect rumble_box = {514, 545, 180, 28};
    static const SDL_Rect remap_box = {704, 545, 220, 28};
    static const SDL_Rect toggle_box = {36, 582, 560, 36};
    static const SDL_Rect play_box = {606, 582, 212, 36};
    static const SDL_Rect quit_box = {828, 582, 96, 36};

    ja2ui_fill_rect(r, 0, 0, CAMP_W, CAMP_H, JA2UI_BG);
    ja2ui_fill_rect(r, 0, 0, CAMP_W, 78, JA2UI_CARD);
    ja2ui_draw_rect(r, 0, 77, CAMP_W, 1, JA2UI_GOLD);
    ja2ui_draw_text(r, 36, 16, "JA2 NATIVE PORT — CAMPAIGNS v" JA2N_VERSION, 2, JA2UI_GOLD);
    ja2ui_draw_text(r, 36, 48, g->state.ai_payload_ok ? "+AI Tactical Ready | Select Mission" : "Classic / 1.13 Engine | Select Mission", 1, JA2UI_MUTED);

    ja2ui_draw_button(r, cred_btn, "Credits [K]", false, true, false);
    char ebuf[48], cbuf[64];
    snprintf(ebuf, sizeof(ebuf), "Engine: %s", g->opt.engine_variant);
    ja2ui_draw_button(r, engine_pill, ebuf, false, true, false);
    if (g->carryover_idx == 0) snprintf(cbuf, sizeof(cbuf), "NG+ Carryover: OFF (%zu avail)", g->state.carryover_count);
    else snprintf(cbuf, sizeof(cbuf), "NG+: %.24s", g->state.carryovers[g->carryover_idx - 1].label);
    ja2ui_draw_button(r, carryover_pill, cbuf, g->carryover_idx > 0, true, false);

    for (size_t i = 0; i < VIS_ROWS && (g->scroll + i) < g->state.count; ++i) {
        size_t idx = g->scroll + i;
        const Ja2CampaignStatus* cs = &g->state.campaigns[idx];
        int y = LIST_Y + (int)i * ROW_H;
        bool is_sel = (idx == g->selected);
        SDL_Color bg = is_sel ? (SDL_Color){44, 54, 48, 255} : JA2UI_CARD;
        SDL_Color bd = is_sel ? JA2UI_GOLD : JA2UI_DIM;
        ja2ui_fill_rect(r, 36, y, CAMP_W - 72, ROW_H - 4, bg);
        ja2ui_draw_rect(r, 36, y, CAMP_W - 72, ROW_H - 4, bd);

        ja2ui_draw_text_clip(r, 48, y + 12, cs->name, 1, cs->installed ? JA2UI_INK : JA2UI_MUTED, 44);
        if (cs->recommended) ja2ui_draw_text(r, 456, y + 12, "[RECOMMENDED]", 1, JA2UI_GOLD);
        else if (cs->last_played) ja2ui_draw_text(r, 456, y + 12, "[LAST PLAYED]", 1, JA2UI_GREEN);
        if (cs->save_count > 0) {
            char sv[32]; snprintf(sv, sizeof(sv), "%d saves", cs->save_count);
            ja2ui_draw_text(r, 592, y + 12, sv, 1, JA2UI_MUTED);
        }
        ja2ui_fill_rect(r, 796, y + 5, 114, 22, cs->installed ? (SDL_Color){36, 70, 46, 255} : (SDL_Color){72, 46, 26, 255});
        ja2ui_draw_rect(r, 796, y + 5, 114, 22, cs->installed ? JA2UI_GREEN : JA2UI_GOLD);
        ja2ui_draw_text(r, 808, y + 12, cs->installed ? "INSTALLED" : "INSTALL MOD", 1, cs->installed ? JA2UI_INK : JA2UI_GOLD);
    }

    ja2ui_fill_rect(r, 36, 468, CAMP_W - 72, 34, JA2UI_CARD);
    ja2ui_draw_rect(r, 36, 468, CAMP_W - 72, 34, JA2UI_DIM);
    if (g->selected < g->state.count) {
        const Ja2CampaignStatus* cs = &g->state.campaigns[g->selected];
        char auth_line[256];
        snprintf(auth_line, sizeof(auth_line), "By: %s", cs->authors[0] ? cs->authors : "JA2 Native Port / Original Authors");
        ja2ui_draw_text_clip(r, 46, 475, auth_line, 1, JA2UI_GOLD, 94);
        if (cs->sectors_note[0]) ja2ui_draw_text_clip(r, 46, 488, cs->sectors_note, 1, JA2UI_MUTED, 94);
    }

    char art_l[48], mute_l[40], mod_l[48], disp_l[40], auto_l[32], rumb_l[32];
    snprintf(art_l, sizeof(art_l), "+AI Artillery: %s", g->prefs.plus_ai_artillery);
    snprintf(mute_l, sizeof(mute_l), "Mute Unfocused: %s", g->prefs.mute_unfocused ? "ON" : "OFF");
    SDL_LockMutex(g->mtx);
    if (g->worker_busy) snprintf(mod_l, sizeof(mod_l), "Installing... %d%%", g->mod_pct);
    else snprintf(mod_l, sizeof(mod_l), "Install All / Scan Mods");
    SDL_UnlockMutex(g->mtx);
    snprintf(disp_l, sizeof(disp_l), "Display: %s", g->prefs.display_mode);
    snprintf(auto_l, sizeof(auto_l), "Sector Autosave: %s", g->prefs.sector_autosave ? "ON" : "OFF");
    snprintf(rumb_l, sizeof(rumb_l), "Rumble: %s", g->prefs.rumble ? "ON" : "OFF");

    ja2ui_draw_button(r, artillery_box, art_l, false, true, false);
    ja2ui_draw_button(r, mute_box, mute_l, false, true, false);
    ja2ui_draw_button(r, mods_box, mod_l, g->worker_busy, !g->worker_busy, false);
    ja2ui_draw_button(r, display_box, disp_l, false, true, false);
    ja2ui_draw_button(r, autosave_box, auto_l, false, true, false);
    ja2ui_draw_button(r, rumble_box, rumb_l, false, true, false);
    ja2ui_draw_button(r, remap_box, "Remap Controls", false, true, false);

    bool sel_installed = (g->selected < g->state.count && g->state.campaigns[g->selected].installed);
    ja2ui_draw_button(r, toggle_box, ebuf, false, true, false);
    ja2ui_draw_button(r, play_box, sel_installed ? "PLAY CAMPAIGN" : "INSTALL MOD", true, !g->worker_busy, false);
    ja2ui_draw_button(r, quit_box, "Quit", false, true, false);

    SDL_LockMutex(g->mtx);
    bool show_st = (g->mod_status[0] != '\0');
    char st_txt[256]; snprintf(st_txt, sizeof(st_txt), "%s", g->mod_status);
    SDL_UnlockMutex(g->mtx);
    if (show_st) ja2ui_draw_text_clip(r, 36, 624, st_txt, 1, g->worker_busy ? JA2UI_GOLD : JA2UI_MUTED, 98);

    ja2ui_browser_render(r, &g->browser, CAMP_W, CAMP_H);
    ja2ui_credits_render(r, &g->credits, CAMP_W, CAMP_H);
}

static void toggle_bool_pref(CampGui* g, bool* field) {
    *field = !*field;
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
    ja2c_sync_native_ini_prefs(g->opt.game_dir, &g->prefs);
}

static GuiAction show_selector(CampGui* g, char* chosen_id, size_t cid_sz, char* chosen_ngp, size_t ngp_sz) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return ACT_QUIT;
    }
    load_controller_db(g);
    SDL_Window* win = SDL_CreateWindow("JA2 Native Port — Campaign Launcher v" JA2N_VERSION,
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, CAMP_W, CAMP_H, SDL_WINDOW_SHOWN);
    SDL_Renderer* ren = win ? SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC) : NULL;
    if (!ren && win) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!win || !ren) return ACT_QUIT;

    Uint32 t0 = SDL_GetTicks();
    bool shot_saved = false;
    GuiAction out = ACT_QUIT;
    SDL_GameController* pad = NULL;

    for (bool done = false; !done;) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) { out = ACT_QUIT; done = true; break; }
            if (g->credits.active) { ja2ui_credits_event(&g->credits, &ev, CAMP_W, CAMP_H); continue; }
            if (g->browser.active) {
                if (!ja2ui_browser_event(&g->browser, &ev, CAMP_W, CAMP_H) && g->browser.confirmed) {
                    snprintf(g->opt.mods_dir, sizeof(g->opt.mods_dir), "%s", g->browser.chosen);
                    start_mod_install(g, true, "");
                }
                continue;
            }
            if (ev.type == SDL_CONTROLLERDEVICEADDED && !pad) pad = SDL_GameControllerOpen(ev.cdevice.which);
            else if (ev.type == SDL_CONTROLLERDEVICEREMOVED && pad) { SDL_GameControllerClose(pad); pad = NULL; }
            else if (ev.type == SDL_MOUSEWHEEL) move_sel(g, ev.wheel.y < 0 ? 1 : -1);
            else if (ev.type == SDL_KEYDOWN) {
                SDL_Keycode k = ev.key.keysym.sym;
                if (k == SDLK_ESCAPE) { out = ACT_QUIT; done = true; }
                else if (k == SDLK_UP) move_sel(g, -1);
                else if (k == SDLK_DOWN) move_sel(g, 1);
                else if (k == SDLK_PAGEUP) move_sel(g, -VIS_ROWS);
                else if (k == SDLK_PAGEDOWN) move_sel(g, VIS_ROWS);
                else if (k == SDLK_r) cycle_artillery(g);
                else if (k == SDLK_v) cycle_display(g);
                else if (k == SDLK_m) toggle_bool_pref(g, &g->prefs.mute_unfocused);
                else if (k == SDLK_i && !g->worker_busy) start_mod_install(g, true, "");
                else if (k == SDLK_s) toggle_bool_pref(g, &g->prefs.sector_autosave);
                else if (k == SDLK_u) toggle_bool_pref(g, &g->prefs.rumble);
                else if (k == SDLK_c) { out = ACT_REMAP; done = true; }
                else if (k == SDLK_k) ja2ui_credits_open(&g->credits, "JA2 Native Port — Credits", g->full_credits ? g->full_credits : JA2C_DISCLAIMER);
                else if (k == SDLK_RETURN && g->selected < g->state.count) {
                    if (g->state.campaigns[g->selected].installed) { out = ACT_PLAY; done = true; }
                    else start_mod_install(g, false, g->state.campaigns[g->selected].id);
                }
            } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                Uint8 btn = ev.cbutton.button;
                if (btn == SDL_CONTROLLER_BUTTON_DPAD_UP) move_sel(g, -1);
                else if (btn == SDL_CONTROLLER_BUTTON_DPAD_DOWN) move_sel(g, 1);
                else if (btn == SDL_CONTROLLER_BUTTON_B) { out = ACT_QUIT; done = true; }
                else if (btn == SDL_CONTROLLER_BUTTON_X) toggle_engine(g);
                else if (btn == SDL_CONTROLLER_BUTTON_Y && g->state.carryover_count > 0) g->carryover_idx = (g->carryover_idx + 1) % (g->state.carryover_count + 1);
                else if (btn == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) cycle_artillery(g);
                else if (btn == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) cycle_display(g);
                else if (btn == SDL_CONTROLLER_BUTTON_BACK) toggle_bool_pref(g, &g->prefs.mute_unfocused);
                else if (btn == SDL_CONTROLLER_BUTTON_START && !g->worker_busy) start_mod_install(g, true, "");
                else if (btn == SDL_CONTROLLER_BUTTON_A && g->selected < g->state.count) {
                    if (g->state.campaigns[g->selected].installed) { out = ACT_PLAY; done = true; }
                    else start_mod_install(g, false, g->state.campaigns[g->selected].id);
                }
            } else if (ev.type == SDL_MOUSEBUTTONDOWN) {
                int mx = ev.button.x, my = ev.button.y;
                if (ev.button.button == SDL_BUTTON_RIGHT && ja2ui_hit_box(mx, my, 626, 511, 298, 28) && !g->worker_busy) {
                    ja2ui_browser_open(&g->browser, g->opt.mods_dir, true, 0);
                } else if (ev.button.button == SDL_BUTTON_LEFT) {
                    if (ja2ui_hit_box(mx, my, 496, 12, 144, 28)) ja2ui_credits_open(&g->credits, "JA2 Native Port — Credits", g->full_credits ? g->full_credits : JA2C_DISCLAIMER);
                    else if (ja2ui_hit_box(mx, my, 652, 8, 272, 28) || ja2ui_hit_box(mx, my, 36, 582, 560, 36)) toggle_engine(g);
                    else if (ja2ui_hit_box(mx, my, 652, 42, 272, 28) && g->state.carryover_count > 0) g->carryover_idx = (g->carryover_idx + 1) % (g->state.carryover_count + 1);
                    else if (ja2ui_hit_box(mx, my, 36, 511, 290, 28)) cycle_artillery(g);
                    else if (ja2ui_hit_box(mx, my, 336, 511, 280, 28)) toggle_bool_pref(g, &g->prefs.mute_unfocused);
                    else if (ja2ui_hit_box(mx, my, 626, 511, 298, 28) && !g->worker_busy) start_mod_install(g, true, "");
                    else if (ja2ui_hit_box(mx, my, 36, 545, 248, 28)) cycle_display(g);
                    else if (ja2ui_hit_box(mx, my, 294, 545, 210, 28)) toggle_bool_pref(g, &g->prefs.sector_autosave);
                    else if (ja2ui_hit_box(mx, my, 514, 545, 180, 28)) toggle_bool_pref(g, &g->prefs.rumble);
                    else if (ja2ui_hit_box(mx, my, 704, 545, 220, 28)) { out = ACT_REMAP; done = true; }
                    else if (ja2ui_hit_box(mx, my, 828, 582, 96, 36)) { out = ACT_QUIT; done = true; }
                    else if (ja2ui_hit_box(mx, my, 606, 582, 212, 36) && g->selected < g->state.count && !g->worker_busy) {
                        if (g->state.campaigns[g->selected].installed) { out = ACT_PLAY; done = true; }
                        else start_mod_install(g, false, g->state.campaigns[g->selected].id);
                    } else if (mx >= 36 && mx < CAMP_W - 36 && my >= LIST_Y && my < LIST_Y + VIS_ROWS * ROW_H) {
                        size_t idx = g->scroll + (size_t)((my - LIST_Y) / ROW_H);
                        if (idx < g->state.count) {
                            g->selected = idx;
                            if (!g->state.campaigns[idx].installed && mx >= 796 && !g->worker_busy) {
                                start_mod_install(g, false, g->state.campaigns[idx].id);
                            } else if (ev.button.clicks >= 2 && g->state.campaigns[idx].installed) {
                                out = ACT_PLAY; done = true;
                            }
                        }
                    }
                }
            }
        }

        if (g->worker_busy && g->worker_done) {
            if (g->worker) { SDL_WaitThread(g->worker, NULL); g->worker = NULL; }
            g->worker_busy = false;
            refresh_campaigns(g, false);
        }

        render_gui(ren, g);
        SDL_RenderPresent(ren);
        if (g->opt.screenshot[0] && !shot_saved) {
            ja2ui_save_screenshot_bmp(ren, CAMP_W, CAMP_H, g->opt.screenshot);
            shot_saved = true;
        }
        if (g->opt.exit_after_ms > 0 && (SDL_GetTicks() - t0) >= g->opt.exit_after_ms) {
            out = ACT_QUIT; break;
        }
        SDL_Delay(16);
    }

    if (g->worker) { SDL_WaitThread(g->worker, NULL); g->worker = NULL; }
    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();

    if ((out == ACT_PLAY || out == ACT_REMAP) && g->selected < g->state.count) {
        snprintf(chosen_id, cid_sz, "%s", g->state.campaigns[g->selected].id);
        if (g->carryover_idx > 0 && g->carryover_idx <= g->state.carryover_count) {
            snprintf(chosen_ngp, ngp_sz, "%s", g->state.carryovers[g->carryover_idx - 1].path);
        } else {
            chosen_ngp[0] = '\0';
        }
    }
    return out;
}

int main(int argc, char** argv) {
    if (argc == 2 && strcmp(argv[1], "--version") == 0) { printf("ja2-campaign-gui %s\n", JA2N_VERSION); return 0; }

    CampGui g;
    memset(&g, 0, sizeof(g));
    snprintf(g.opt.game_dir, sizeof(g.opt.game_dir), ".");
    snprintf(g.opt.lang, sizeof(g.opt.lang), "en");
    snprintf(g.opt.engine_variant, sizeof(g.opt.engine_variant), "auto");

    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (strcmp(a, "--dry-run") == 0) g.opt.dry_run = true;
        else if (strcmp(a, "--select-only") == 0) g.opt.select_only = true;
        else if (strcmp(a, "--select-handoff") == 0) g.opt.select_handoff = true;
        else if (i + 1 < argc) {
            const char* v = argv[++i];
            if (strcmp(a, "--game-dir") == 0) snprintf(g.opt.game_dir, sizeof(g.opt.game_dir), "%s", v);
            else if (strcmp(a, "--bin-dir") == 0) snprintf(g.opt.bin_dir, sizeof(g.opt.bin_dir), "%s", v);
            else if (strcmp(a, "--manifests") == 0) snprintf(g.opt.manifests_dir, sizeof(g.opt.manifests_dir), "%s", v);
            else if (strcmp(a, "--manifest") == 0) {
                if (ja2c_is_dir(v)) snprintf(g.opt.manifests_dir, sizeof(g.opt.manifests_dir), "%s", v);
                else ja2c_parent_dir(g.opt.manifests_dir, sizeof(g.opt.manifests_dir), v);
            } else if (strcmp(a, "--mods-dir") == 0) snprintf(g.opt.mods_dir, sizeof(g.opt.mods_dir), "%s", v);
            else if (strcmp(a, "--campaign-tool") == 0) (void)v;
            else if (strcmp(a, "--lang") == 0) snprintf(g.opt.lang, sizeof(g.opt.lang), "%s", v);
            else if (strcmp(a, "--engine") == 0) { snprintf(g.opt.engine_variant, sizeof(g.opt.engine_variant), "%s", v); g.opt.engine_explicit = true; }
            else if (strcmp(a, "--play") == 0) snprintf(g.opt.play_id, sizeof(g.opt.play_id), "%s", v);
            else if (strcmp(a, "--ngplus") == 0) snprintf(g.opt.ngplus_arg, sizeof(g.opt.ngplus_arg), "%s", v);
            else if (strcmp(a, "--screenshot") == 0) snprintf(g.opt.screenshot, sizeof(g.opt.screenshot), "%s", v);
            else if (strcmp(a, "--exit-after-ms") == 0) g.opt.exit_after_ms = (Uint32)strtoul(v, NULL, 10);
        }
    }

    probe_camp_paths(&g.opt);
    char err[512] = "";
    if (!g.opt.manifests_dir[0] || !ja2c_catalog_load(&g.cat, g.opt.manifests_dir, err, sizeof(err))) {
        fprintf(stderr, "ja2-campaign-gui: cannot load manifests (%s): %s\n", g.opt.manifests_dir, err);
        return 75;
    }

    ja2c_load_launcher_prefs(g.opt.game_dir, &g.prefs);
    if (!g.opt.engine_explicit && g.prefs.last_engine[0]) snprintf(g.opt.engine_variant, sizeof(g.opt.engine_variant), "%s", g.prefs.last_engine);
    g.mtx = SDL_CreateMutex();

    Ja2StrBuf csb;
    ja2c_sb_init(&csb);
    ja2c_sb_append(&csb, JA2C_DISCLAIMER);
    ja2c_sb_append(&csb, "\n\n");
    char* mc = ja2c_format_credits(&g.cat);
    if (mc) { ja2c_sb_append(&csb, mc); free(mc); }
    g.full_credits = csb.data;

    SDL_SetMainReady();
    refresh_campaigns(&g, true);

    int rc = 0;
    if (g.opt.play_id[0]) {
        rc = ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, g.opt.play_id, &g.cat, g.opt.lang,
                                  g.opt.engine_variant, g.prefs.plus_ai_artillery, g.opt.ngplus_arg, false, g.opt.dry_run, err, sizeof(err));
        if (rc != 0 && err[0]) fprintf(stderr, "ja2-campaign-gui: %s\n", err);
    } else {
        for (;;) {
            char chosen_id[64] = "", chosen_ngp[JA2C_MAX_PATH] = "";
            GuiAction act = show_selector(&g, chosen_id, sizeof(chosen_id), chosen_ngp, sizeof(chosen_ngp));
            if (act == ACT_QUIT || !chosen_id[0]) break;
            if (act == ACT_REMAP) {
                ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, chosen_id, &g.cat, g.opt.lang,
                                     g.opt.engine_variant, g.prefs.plus_ai_artillery, "", true, g.opt.dry_run, err, sizeof(err));
                refresh_campaigns(&g, false);
                continue;
            }
            if (g.opt.select_handoff) {
                printf("%s\t%s\n", chosen_id, chosen_ngp[0] ? chosen_ngp : "OFF");
                break;
            }
            if (g.opt.select_only) {
                printf("%s\n", chosen_id);
                break;
            }
            rc = ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, chosen_id, &g.cat, g.opt.lang,
                                      g.opt.engine_variant, g.prefs.plus_ai_artillery, chosen_ngp, false, g.opt.dry_run, err, sizeof(err));
            if (rc != 0) {
                if (err[0]) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "JA2 Launch Error", err, NULL);
                break;
            }
            if (g.opt.dry_run) break;
            refresh_campaigns(&g, true);
        }
    }

    ja2ui_browser_close(&g.browser);
    ja2ui_credits_close(&g.credits);
    free(g.full_credits);
    SDL_DestroyMutex(g.mtx);
    ja2c_catalog_free(&g.cat);
    return rc;
}
