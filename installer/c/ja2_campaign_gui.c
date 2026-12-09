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
#include "ja2c_zip.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.5.2"
#endif

#define CAMP_W 960
#define CAMP_H 680
#define LIST_Y 82
#define ROW_H 37
#define VIS_ROWS 8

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
    char display_mode[16];
    char script[4096];
    bool auto_launch;
    bool launcher_mode;
} CampOpts;

typedef enum { ACT_NONE = 0, ACT_PLAY, ACT_REMAP, ACT_QUIT } GuiAction;

typedef enum { WORK_NONE = 0, WORK_MOD_ALL, WORK_MOD_SINGLE, WORK_IMPORT_CLASSIC, WORK_IMPORT_UB } WorkerKind;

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
    WorkerKind worker_kind;
    char worker_camp_id[64];
    int mod_pct;
    char mod_status[256];
    bool base_modal_open;
    int base_focus;
    char base_classic_src[JA2C_MAX_PATH];
    bool base_classic_is_gog;
    char base_ub_src[JA2C_MAX_PATH];
    bool base_ub_is_gog;
    char worker_classic_src[JA2C_MAX_PATH];
    bool worker_classic_is_gog;
    char worker_ub_src[JA2C_MAX_PATH];
    bool worker_ub_is_gog;
    char worker_mods_dir[JA2C_MAX_PATH];
    bool auto_detected_once;
    SDL_Texture* tex_linear;
    SDL_Texture* tex_nearest;
    bool preview_modal_open;
    bool preview_has_grunty;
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
    } else {
        char bc[JA2C_MAX_PATH];
        if (ja2c_canonical_dir(o->bin_dir, bc, sizeof(bc))) snprintf(o->bin_dir, sizeof(o->bin_dir), "%s", bc);
    }
    if (o->ngplus_arg[0]) {
        char nc[JA2C_MAX_PATH];
        if (ja2c_canonical_file(o->ngplus_arg, nc, sizeof(nc))) snprintf(o->ngplus_arg, sizeof(o->ngplus_arg), "%s", nc);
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
        bool matched_last = false;
        if (g->prefs.last_campaign[0]) {
            for (size_t i = 0; i < g->state.count; ++i) {
                if (strcmp(g->state.campaigns[i].id, g->prefs.last_campaign) == 0) {
                    g->selected = i;
                    matched_last = true;
                    break;
                }
            }
        }
        if (!matched_last && g->state.count > 0) {
            bool found = false;
            for (size_t i = 0; i < g->state.count; ++i) {
                if (strcmp(g->state.campaigns[i].id, "arulco-revisited") == 0) { g->selected = i; found = true; break; }
            }
            if (!found) {
                for (size_t i = 0; i < g->state.count; ++i) {
                    if (g->state.campaigns[i].recommended) { g->selected = i; break; }
                }
            }
        }
    } else if (prev_id[0]) {
        for (size_t i = 0; i < g->state.count; ++i) {
            if (strcmp(g->state.campaigns[i].id, prev_id) == 0) { g->selected = i; break; }
        }
    }
    if (g->state.count == 0) {
        g->selected = 0;
        g->scroll = 0;
    } else {
        if (g->selected >= g->state.count) g->selected = g->state.count - 1;
        size_t max_scroll = (g->state.count > VIS_ROWS) ? (g->state.count - VIS_ROWS) : 0;
        if (g->selected >= g->scroll + VIS_ROWS) g->scroll = g->selected - VIS_ROWS + 1;
        if (g->selected < g->scroll) g->scroll = g->selected;
        if (g->scroll > max_scroll) g->scroll = max_scroll;
    }
    if (g->carryover_idx > g->state.carryover_count) g->carryover_idx = 0;
}

static void cleanup_launcher_temp_files(const char* game_dir) {
    const char* dirs[] = {".ja2n-mods-cache", ".ja2n-dl", ".ja2n-ub-tmp", ".ja2n-classic-tmp", ".ja2n-gog-tmp", ".ja2n-online-pkg", "mods-cache"};
    for (size_t i = 0; i < 7; ++i) {
        char p[JA2C_MAX_PATH];
        ja2c_path_join(p, sizeof(p), game_dir, dirs[i]);
        ja2c_remove_tree(p);
    }
    const char* up_dirs[] = {"../mods-cache", "../.ja2n-mods-cache", "../.ja2n-online-pkg"};
    for (size_t i = 0; i < 3; ++i) {
        char p[JA2C_MAX_PATH];
        ja2c_path_join(p, sizeof(p), game_dir, up_dirs[i]);
        ja2c_remove_tree(p);
    }
}

static void mod_dl_cb(uint64_t downloaded, uint64_t total, void* userdata) {
    CampGui* g = (CampGui*)userdata;
    if (!g || !g->mtx) return;
    SDL_LockMutex(g->mtx);
    if (total > 0) {
        int pct = 5 + (int)((downloaded * 85) / total);
        if (pct < 5) pct = 5;
        if (pct > 90) pct = 90;
        g->mod_pct = pct;
        snprintf(g->mod_status, sizeof(g->mod_status), "Downloaded %.1f / %.1f MB",
                 (double)downloaded / (1024.0 * 1024.0), (double)total / (1024.0 * 1024.0));
    }
    SDL_UnlockMutex(g->mtx);
}

static void mod_log_cb(const char* msg, void* userdata) {
    CampGui* g = (CampGui*)userdata;
    if (!g || !g->mtx || !msg || !msg[0]) return;
    SDL_LockMutex(g->mtx);
    snprintf(g->mod_status, sizeof(g->mod_status), "%s", msg);
    size_t len = strlen(g->mod_status);
    while (len > 0 && (g->mod_status[len - 1] == '\n' || g->mod_status[len - 1] == '\r' || g->mod_status[len - 1] == ' ')) {
        g->mod_status[--len] = '\0';
    }
    if (g->mod_pct < 92) g->mod_pct++;
    SDL_UnlockMutex(g->mtx);
}

static int mod_worker_fn(void* data) {
    CampGui* g = (CampGui*)data;
    char err[512] = "";
    bool ok = false;
    if (g->worker_kind == WORK_MOD_ALL) {
        int cnt = 0;
        ok = ja2c_install_all_mods(g->opt.game_dir, g->opt.manifests_dir, g->worker_mods_dir, false, mod_dl_cb, NULL, mod_log_cb, g, &cnt, err, sizeof(err));
    } else if (g->worker_kind == WORK_MOD_SINGLE) {
        ok = ja2c_install_single_campaign_mod(g->opt.game_dir, g->opt.manifests_dir, g->worker_camp_id, g->worker_mods_dir, false, mod_dl_cb, NULL, mod_log_cb, g, err, sizeof(err));
    } else if (g->worker_kind == WORK_IMPORT_CLASSIC) {
        char lang_path[JA2C_MAX_PATH];
        ja2c_path_join(lang_path, sizeof(lang_path), g->opt.manifests_dir, "lang");
        if (!ja2c_is_dir(lang_path)) {
            ja2c_path_join(lang_path, sizeof(lang_path), g->opt.manifests_dir, "../lang");
            if (!ja2c_is_dir(lang_path)) {
                ja2c_path_join(lang_path, sizeof(lang_path), g->opt.game_dir, "../manifests/lang");
                if (!ja2c_is_dir(lang_path)) snprintf(lang_path, sizeof(lang_path), "%s", g->opt.manifests_dir);
            }
        }
        ok = ja2c_import_classic_base(g->opt.game_dir, g->opt.manifests_dir, lang_path, g->worker_classic_src, g->worker_classic_is_gog, "auto", mod_log_cb, g, err, sizeof(err));
    } else if (g->worker_kind == WORK_IMPORT_UB) {
        ok = ja2c_import_ub_base(g->opt.game_dir, g->opt.manifests_dir, g->worker_ub_src, g->worker_ub_is_gog, mod_log_cb, g, err, sizeof(err));
    }
    cleanup_launcher_temp_files(g->opt.game_dir);
    SDL_LockMutex(g->mtx);
    g->worker_ok = ok;
    g->worker_done = true;
    g->mod_pct = ok ? 100 : g->mod_pct;
    snprintf(g->mod_status, sizeof(g->mod_status), "%.255s", ok ? "Operation complete!" : (err[0] ? err : "Operation failed"));
    SDL_UnlockMutex(g->mtx);
    return ok ? 0 : 1;
}

static void start_worker(CampGui* g, WorkerKind kind, const char* camp_id) {
    if (g->worker_busy) return;
    g->worker_busy = true;
    g->worker_done = false;
    g->worker_ok = false;
    g->worker_kind = kind;
    snprintf(g->worker_camp_id, sizeof(g->worker_camp_id), "%s", camp_id ? camp_id : "");
    snprintf(g->worker_classic_src, sizeof(g->worker_classic_src), "%s", g->base_classic_src);
    g->worker_classic_is_gog = g->base_classic_is_gog;
    snprintf(g->worker_ub_src, sizeof(g->worker_ub_src), "%s", g->base_ub_src);
    g->worker_ub_is_gog = g->base_ub_is_gog;
    snprintf(g->worker_mods_dir, sizeof(g->worker_mods_dir), "%s", g->opt.mods_dir);
    g->mod_pct = 5;
    snprintf(g->mod_status, sizeof(g->mod_status), "Working...");
#if SDL_VERSION_ATLEAST(2, 0, 9)
    g->worker = SDL_CreateThreadWithStackSize(mod_worker_fn, "ja2_worker", 2 * 1024 * 1024, g);
#else
    g->worker = SDL_CreateThread(mod_worker_fn, "ja2_worker", g);
#endif
    if (!g->worker) {
        SDL_LockMutex(g->mtx);
        g->worker_busy = false;
        g->worker_done = false;
        g->mod_pct = 0;
        snprintf(g->mod_status, sizeof(g->mod_status), "Failed to start background worker thread");
        SDL_UnlockMutex(g->mtx);
    }
}

static void start_mod_install(CampGui* g, bool all, const char* camp_id) {
    start_worker(g, all ? WORK_MOD_ALL : WORK_MOD_SINGLE, camp_id);
}

static void toggle_engine(CampGui* g) {
    if (g->worker_busy) return;
    if (strcmp(g->opt.engine_variant, "plus-ai") == 0) snprintf(g->opt.engine_variant, sizeof(g->opt.engine_variant), "classic");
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

static void sync_base_paths_to_prefs(CampGui* g) {
    snprintf(g->prefs.classic_source, sizeof(g->prefs.classic_source), "%s", g->base_classic_src);
    g->prefs.classic_source_is_gog = g->base_classic_is_gog;
    snprintf(g->prefs.ub_source, sizeof(g->prefs.ub_source), "%s", g->base_ub_src);
    g->prefs.ub_source_is_gog = g->base_ub_is_gog;
    snprintf(g->prefs.mods_dir, sizeof(g->prefs.mods_dir), "%s", g->opt.mods_dir);
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
}

static const char* startup_campaign_id(const CampGui* g) {
    return g->prefs.last_campaign[0] ? g->prefs.last_campaign : "arulco-revisited";
}

static void auto_detect_into_base_fields(CampGui* g, bool force) {
    Ja2DetectedSources det;
    ja2c_auto_detect_sources(&det);
    bool changed = false;
    if (force || !g->base_classic_src[0]) {
        bool is_gog = (det.gog_count > 0 && det.gog_installers[0][0] != '\0');
        const char* new_src = is_gog ? det.gog_installers[0] : (det.classic_count > 0 ? det.classic_paths[0] : "");
        if (strcmp(g->base_classic_src, new_src) != 0 || g->base_classic_is_gog != is_gog) {
            snprintf(g->base_classic_src, sizeof(g->base_classic_src), "%s", new_src);
            g->base_classic_is_gog = is_gog;
            changed = true;
        }
    }
    if (force || !g->base_ub_src[0]) {
        bool is_gog = (det.ub_gog_count > 0 && det.ub_gog_installers[0][0] != '\0');
        const char* new_src = is_gog ? det.ub_gog_installers[0] : (det.ub_count > 0 ? det.ub_paths[0] : "");
        if (strcmp(g->base_ub_src, new_src) != 0 || g->base_ub_is_gog != is_gog) {
            snprintf(g->base_ub_src, sizeof(g->base_ub_src), "%s", new_src);
            g->base_ub_is_gog = is_gog;
            changed = true;
        }
    }
    if (changed) sync_base_paths_to_prefs(g);
    SDL_LockMutex(g->mtx);
    snprintf(g->mod_status, sizeof(g->mod_status), "Detected JA2 (%zu dir, %zu GOG) / UB (%zu dir, %zu GOG)",
             det.classic_count, det.gog_count, det.ub_count, det.ub_gog_count);
    SDL_UnlockMutex(g->mtx);
}

static void open_base_modal(CampGui* g) {
    if (g->worker_busy) return;
    if (!g->base_modal_open) {
        g->base_modal_open = true;
        g->base_focus = 0;
        auto_detect_into_base_fields(g, false);
    }
}

static void set_display_mode(CampGui* g, const char* mode) {
    snprintf(g->prefs.display_mode, sizeof(g->prefs.display_mode), "%s", mode);
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
    ja2c_sync_native_ini_prefs(g->opt.game_dir, &g->prefs);
}

static bool all_campaigns_ready(const CampGui* g, size_t* out_installed) {
    size_t installed = 0;
    for (size_t i = 0; i < g->state.count; ++i) {
        if (g->state.campaigns[i].installed) installed++;
    }
    if (out_installed) *out_installed = installed;
    return g->state.classic_base_ok && g->state.ub_base_ok && g->state.count > 0 && installed == g->state.count;
}

static void blit_fit_48x43(const uint32_t* src, int sw, int sh, uint32_t out[48 * 43]) {
    for (int i = 0; i < 48 * 43; ++i) out[i] = 0xFF141A16u;
    if (!src || sw <= 0 || sh <= 0) return;
    if (sw == 48 && sh == 43) { memcpy(out, src, 48 * 43 * 4); return; }
    int dw = 48, dh = 43;
    if (sw * 43 > sh * 48) { dh = (sh * 48 + sw / 2) / sw; if (dh < 1) dh = 1; }
    else { dw = (sw * 43 + sh / 2) / sh; if (dw < 1) dw = 1; }
    int ox = (48 - dw) / 2, oy = (43 - dh) / 2;
    for (int y = 0; y < dh; ++y) {
        int sy = (y * sh) / dh;
        for (int x = 0; x < dw; ++x) out[(oy + y) * 48 + (ox + x)] = src[sy * sw + ((x * sw) / dw)];
    }
}

static bool try_decode_sti_file(const char* sti_path, uint32_t out[48 * 43]) {
    size_t sz = 0;
    uint8_t* raw = (uint8_t*)ja2c_read_file(sti_path, &sz);
    if (!raw) return false;
    uint32_t* rgba = NULL; int w = 0, h = 0;
    bool ok = ja2c_sti_decode_first(raw, sz, 0xFF141A16u, &rgba, &w, &h);
    free(raw);
    if (!ok || !rgba) { free(rgba); return false; }
    blit_fit_48x43(rgba, w, h, out);
    free(rgba);
    return true;
}

static bool try_decode_slf_entry(const char* slf_path, const char* entry, uint32_t out[48 * 43]) {
    uint8_t* raw = NULL; size_t sz = 0;
    if (!ja2c_slf_extract_entry(slf_path, entry, &raw, &sz) || !raw) { free(raw); return false; }
    uint32_t* rgba = NULL; int w = 0, h = 0;
    bool ok = ja2c_sti_decode_first(raw, sz, 0xFF141A16u, &rgba, &w, &h);
    free(raw);
    if (!ok || !rgba) { free(rgba); return false; }
    blit_fit_48x43(rgba, w, h, out);
    free(rgba);
    return true;
}

static void draw_proc_merc_48x43(uint32_t out[48 * 43]) {
    for (int y = 0; y < 43; ++y) {
        for (int x = 0; x < 48; ++x) {
            uint32_t c = ((x + y) & 1) ? 0xFF171E18u : 0xFF131914u;
            int dx = x - 24, ax = dx < 0 ? -dx : dx;
            if (y >= 32) {
                if (ax <= 17) {
                    c = (dx >= -8 && dx <= -3) ? 0xFF4F4632u : 0xFF33422Au;
                    if (y <= 34 && ax <= 7) c = 0xFF252E20u;
                }
            } else if (y >= 4 && y <= 13 && ax * ax + (y - 12) * (y - 12) * 2 <= 180) {
                c = (y <= 7) ? 0xFF566B48u : (y == 13 ? 0xFF283422u : 0xFF3E4E34u);
            } else if (y >= 11 && y <= 31 && ax <= 11 - (y > 24 ? (y - 24) / 2 : 0)) {
                c = (dx < 0) ? 0xFFCC9B75u : 0xFFB58460u;
                if (y >= 13 && y <= 16 && ax <= 10) {
                    c = (ax >= 2 && ax <= 8 && (y == 14 || y == 15))
                        ? ((dx == -5 || dx == 5) && y == 14 ? 0xFFDCF6FFu : 0xFF3FA8C0u) : 0xFF252A2Eu;
                } else if (y == 18 && ax >= 2 && ax <= 7) c = 0xFF3B281Cu;
                else if (y == 20 && (ax == 4 || ax == 5)) c = 0xFF1F2830u;
                else if ((y >= 22 && y <= 24 && ax <= 1) || (y == 27 && ax <= 3)) c = 0xFF8C5B3Eu;
                if (y >= 27 && y <= 29 && dx >= -11 && dx <= -2) c = 0xFF282E34u;
            }
            out[y * 48 + x] = c;
        }
    }
}

static void load_grunty_portrait(const char* game_dir, const char* manifests_dir, uint32_t out[48 * 43], bool* out_is_grunty) {
    *out_is_grunty = false;
    static const char* const entries[3] = { "06.sti", "65face/06.sti", "bigfaces/06.sti" };
    static const char* const bdirs[3] = { "Data", "Data-1.13", "Data-UB-GOG" };
    for (int bi = 0; bi < 3; ++bi) {
        char bdir[JA2C_MAX_PATH], loose[JA2C_MAX_PATH], slf[JA2C_MAX_PATH];
        if (!ja2c_ci_find(game_dir, bdirs[bi], bdir, sizeof(bdir))) continue;
        if (ja2c_ci_find(bdir, "Faces/06.sti", loose, sizeof(loose)) && try_decode_sti_file(loose, out)) { *out_is_grunty = true; return; }
        if (ja2c_ci_find(bdir, "Faces.slf", slf, sizeof(slf))) {
            for (int ei = 0; ei < 3; ++ei) {
                if (try_decode_slf_entry(slf, entries[ei], out)) { *out_is_grunty = true; return; }
            }
        }
    }
    static const char* const imp_rels[2] = { "Data/IMPFaces/220.sti", "Data-1.13/IMPFaces/220.sti" };
    for (int i = 0; i < 2; ++i) {
        char ip[JA2C_MAX_PATH];
        if (ja2c_ci_find(game_dir, imp_rels[i], ip, sizeof(ip)) && try_decode_sti_file(ip, out)) return;
    }
    if (manifests_dir && manifests_dir[0]) {
        char par[JA2C_MAX_PATH], imp_pkg[JA2C_MAX_PATH];
        ja2c_parent_dir(par, sizeof(par), manifests_dir);
        if (par[0]) { ja2c_path_join(imp_pkg, sizeof(imp_pkg), par, "imp_portraits/IMPFaces/220.sti"); if (try_decode_sti_file(imp_pkg, out)) return; }
    }
    draw_proc_merc_48x43(out);
}

static void draw_tiny_glyph4x5(uint32_t* pix, int pw, int ph, int x0, int y0, char ch, uint32_t col) {
    static const uint8_t gG[5]={0x6,0x8,0xB,0x9,0x6}, gR[5]={0xE,0x9,0xE,0xA,0x9}, gU[5]={0x9,0x9,0x9,0x9,0x6};
    static const uint8_t gN[5]={0x9,0xD,0xB,0x9,0x9}, gT[5]={0xE,0x4,0x4,0x4,0x4}, gY[5]={0xA,0xA,0x4,0x4,0x4};
    static const uint8_t gM[5]={0x9,0xF,0x9,0x9,0x9}, gE[5]={0xF,0x8,0xE,0x8,0xF}, gC[5]={0x6,0x9,0x8,0x9,0x6};
    static const uint8_t gA[5]={0x6,0x9,0xF,0x9,0x9}, gP[5]={0xE,0x9,0xE,0x8,0x8}, g2[5]={0xE,0x1,0x6,0x8,0xF}, g5[5]={0xF,0x8,0xE,0x1,0xE};
    const uint8_t* g = NULL;
    switch (ch) {
        case 'G': g = gG; break; case 'R': g = gR; break; case 'U': g = gU; break; case 'N': g = gN; break;
        case 'T': g = gT; break; case 'Y': g = gY; break; case 'M': g = gM; break; case 'E': g = gE; break;
        case 'C': g = gC; break; case 'A': g = gA; break; case 'P': g = gP; break; case '2': g = g2; break;
        case '5': g = g5; break; default: return;
    }
    for (int r = 0; r < 5; ++r) {
        int py = y0 + r;
        if (py < 0 || py >= ph) continue;
        for (int c = 0; c < 4; ++c) {
            int px = x0 + c;
            if (px >= 0 && px < pw && (g[r] & (8 >> c))) pix[py * pw + px] = col;
        }
    }
}

static void draw_tiny_str(uint32_t* pix, int pw, int ph, int x0, int y0, const char* s, uint32_t col) {
    for (int i = 0; s[i]; ++i) if (s[i] != ' ') draw_tiny_glyph4x5(pix, pw, ph, x0 + i * 5, y0, s[i], col);
}

enum { JA2_PREVIEW_W = 96, JA2_PREVIEW_H = 43 };

static SDL_Rect fit_aspect_centered(SDL_Rect bounds, int sw, int sh) {
    if (bounds.w <= 0 || bounds.h <= 0 || sw <= 0 || sh <= 0) return bounds;
    int dw = bounds.w, dh = bounds.h;
    if ((int64_t)bounds.w * sh > (int64_t)bounds.h * sw) {
        dw = (int)(((int64_t)bounds.h * sw + sh / 2) / sh);
        if (dw < 1) dw = 1;
        if (dw > bounds.w) dw = bounds.w;
    } else {
        dh = (int)(((int64_t)bounds.w * sh + sw / 2) / sw);
        if (dh < 1) dh = 1;
        if (dh > bounds.h) dh = bounds.h;
    }
    return (SDL_Rect){bounds.x + (bounds.w - dw) / 2, bounds.y + (bounds.h - dh) / 2, dw, dh};
}

static SDL_Rect fit_integer_centered(SDL_Rect bounds, int sw, int sh, int* out_scale) {
    int sx = (sw > 0) ? (bounds.w / sw) : 1;
    int sy = (sh > 0) ? (bounds.h / sh) : 1;
    int sc = (sx < sy) ? sx : sy;
    if (sc < 1) sc = 1;
    if (out_scale) *out_scale = sc;
    int dw = sw * sc, dh = sh * sc;
    if (dw > bounds.w || dh > bounds.h) return fit_aspect_centered(bounds, sw, sh);
    return (SDL_Rect){bounds.x + (bounds.w - dw) / 2, bounds.y + (bounds.h - dh) / 2, dw, dh};
}

static void build_preview_textures(CampGui* g, SDL_Renderer* r) {
    if (g->tex_linear) { SDL_DestroyTexture(g->tex_linear); g->tex_linear = NULL; }
    if (g->tex_nearest) { SDL_DestroyTexture(g->tex_nearest); g->tex_nearest = NULL; }
    enum { PW = JA2_PREVIEW_W, PH = JA2_PREVIEW_H };
    uint32_t port[48 * 43];
    load_grunty_portrait(g->opt.game_dir, g->opt.manifests_dir, port, &g->preview_has_grunty);

    uint32_t pix[PW * PH];
    for (int i = 0; i < PW * PH; ++i) pix[i] = 0xFF141816u;
    for (int y = 0; y < 43; ++y) {
        for (int x = 0; x < 48; ++x) pix[y * PW + x] = port[y * 48 + x];
        pix[y * PW + 48] = 0xFF3E4642u;
        for (int bx = 49; bx <= 53; ++bx) pix[y * PW + bx] = 0xFF0A0D0Cu;
        if (y >= 6 && y <= 40) pix[y * PW + 49] = 0xFFD82820u;
        if (y >= 11 && y <= 40) pix[y * PW + 51] = 0xFF2878E0u;
        if (y >= 8 && y <= 40) pix[y * PW + 53] = 0xFFE6BE3Au;
        pix[y * PW + 54] = 0xFF3E4642u;
    }
    for (int y = 2; y <= 9; ++y) {
        for (int x = 56; x <= 94; ++x) pix[y * PW + x] = 0xFF1E2620u;
    }
    draw_tiny_str(pix, PW, PH, 58, 3, g->preview_has_grunty ? "GRUNTY" : "MERC", 0xFFE6BE5Au);

    for (int y = 12; y <= 31; ++y) {
        for (int x = 57; x <= 93; ++x) {
            uint32_t c = ((x + y) & 1) ? 0xFF2B4128u : 0xFF20321Eu;
            if (x + y >= 99 && x + y <= 102) c = ((x + y) == 99) ? 0xFF9AA3AEu : 0xFF646C76u;
            pix[y * PW + x] = c;
        }
    }
    for (int d = -3; d <= 3; ++d) {
        pix[22 * PW + (75 + d)] = (d == 0) ? 0xFFFF2222u : 0xFFFFFFFFu;
        pix[(22 + d) * PW + 75] = (d == 0) ? 0xFFFF2222u : 0xFFFFFFFFu;
    }
    for (int y = 33; y <= 41; ++y) {
        for (int x = 56; x <= 94; ++x) pix[y * PW + x] = 0xFF1B231Du;
    }
    draw_tiny_str(pix, PW, PH, 59, 35, "AP", 0xFFE6BE5Au);
    draw_tiny_str(pix, PW, PH, 73, 35, "25", 0xFF6EE86Eu);

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    g->tex_linear = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, PW, PH);
    if (g->tex_linear) {
        SDL_UpdateTexture(g->tex_linear, NULL, pix, PW * 4);
#if SDL_VERSION_ATLEAST(2, 0, 12)
        SDL_SetTextureScaleMode(g->tex_linear, SDL_ScaleModeLinear);
#endif
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    g->tex_nearest = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, PW, PH);
    if (g->tex_nearest) {
        SDL_UpdateTexture(g->tex_nearest, NULL, pix, PW * 4);
#if SDL_VERSION_ATLEAST(2, 0, 12)
        SDL_SetTextureScaleMode(g->tex_nearest, SDL_ScaleModeNearest);
#endif
    }
}

static void render_display_sample(SDL_Renderer* r, const CampGui* g, SDL_Rect box) {
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderFillRect(r, &box);
    SDL_Rect inner = {box.x + 2, box.y + 2, box.w - 4, box.h - 4};
    SDL_Rect fill_rc = fit_aspect_centered(inner, JA2_PREVIEW_W, JA2_PREVIEW_H);
    SDL_Rect frame_rc = fill_rc;
    if (strcmp(g->prefs.display_mode, "linear") == 0) SDL_RenderCopy(r, g->tex_linear, NULL, &fill_rc);
    else if (strcmp(g->prefs.display_mode, "sharp") == 0) SDL_RenderCopy(r, g->tex_nearest, NULL, &fill_rc);
    else if (strcmp(g->prefs.display_mode, "integer") == 0) {
        frame_rc = fit_integer_centered(inner, JA2_PREVIEW_W, JA2_PREVIEW_H, NULL);
        SDL_RenderCopy(r, g->tex_nearest, NULL, &frame_rc);
    } else if (strcmp(g->prefs.display_mode, "crt") == 0) {
        SDL_RenderCopy(r, g->tex_linear, NULL, &fill_rc);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 140);
        for (int i = 0; i < fill_rc.h; i += 2) SDL_RenderDrawLine(r, fill_rc.x, fill_rc.y + i, fill_rc.x + fill_rc.w - 1, fill_rc.y + i);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    } else SDL_RenderCopy(r, g->tex_nearest, NULL, &fill_rc);
    ja2ui_draw_rect(r, frame_rc.x, frame_rc.y, frame_rc.w, frame_rc.h, JA2UI_DIM);
    ja2ui_draw_rect(r, box.x, box.y, box.w, box.h, JA2UI_GOLD);
}

static void render_preview_zoom_modal(SDL_Renderer* r, const CampGui* g) {
    if (!g->preview_modal_open) return;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    ja2ui_fill_rect(r, 0, 0, CAMP_W, CAMP_H, (SDL_Color){0, 0, 0, 175});
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    ja2ui_fill_rect(r, 70, 106, 820, 444, JA2UI_BG);
    ja2ui_draw_rect(r, 70, 106, 820, 444, JA2UI_GOLD);

    SDL_Rect vp = {94, 164, 772, 292};
    SDL_Rect vp_in = {vp.x + 2, vp.y + 2, vp.w - 4, vp.h - 4};
    int int_scale = 1;
    SDL_Rect int_rc = fit_integer_centered(vp_in, JA2_PREVIEW_W, JA2_PREVIEW_H, &int_scale);
    char int_lbl[48];
    snprintf(int_lbl, sizeof(int_lbl), "Integer Sharp (%dx)", int_scale);
    const char* d_mode = (strcmp(g->prefs.display_mode, "linear") == 0) ? "Linear Smooth"
        : ((strcmp(g->prefs.display_mode, "sharp") == 0) ? "Sharp Pixel"
        : ((strcmp(g->prefs.display_mode, "integer") == 0) ? int_lbl
        : ((strcmp(g->prefs.display_mode, "crt") == 0) ? "CRT Scanlines" : "Custom")));
    char hdr[160];
    snprintf(hdr, sizeof(hdr), "%s - %s", g->preview_has_grunty ? "Grunty 06.STI" : "Merc Sample", d_mode);
    ja2ui_draw_text_clip(r, 94, 122, hdr, 2, JA2UI_GOLD, 45);
    ja2ui_draw_text(r, 94, 144, "Use Left/Right or buttons below to compare modes. Esc / Close to return.", 1, JA2UI_MUTED);

    ja2ui_fill_rect(r, vp.x, vp.y, vp.w, vp.h, (SDL_Color){0, 0, 0, 255});
    SDL_Rect dst = fit_aspect_centered(vp_in, JA2_PREVIEW_W, JA2_PREVIEW_H);
    if (strcmp(g->prefs.display_mode, "linear") == 0) SDL_RenderCopy(r, g->tex_linear, NULL, &dst);
    else if (strcmp(g->prefs.display_mode, "sharp") == 0) SDL_RenderCopy(r, g->tex_nearest, NULL, &dst);
    else if (strcmp(g->prefs.display_mode, "integer") == 0) {
        dst = int_rc;
        SDL_RenderCopy(r, g->tex_nearest, NULL, &dst);
    } else if (strcmp(g->prefs.display_mode, "crt") == 0) {
        SDL_RenderCopy(r, g->tex_linear, NULL, &dst);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 145);
        for (int i = 0; i < dst.h; i += 3) SDL_RenderDrawLine(r, dst.x, dst.y + i, dst.x + dst.w - 1, dst.y + i);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    } else SDL_RenderCopy(r, g->tex_nearest, NULL, &dst);
    ja2ui_draw_rect(r, dst.x, dst.y, dst.w, dst.h, JA2UI_DIM);
    ja2ui_draw_rect(r, vp.x, vp.y, vp.w, vp.h, JA2UI_GOLD);

    ja2ui_draw_button(r, (SDL_Rect){94, 476, 146, 34}, "Linear Smooth", strcmp(g->prefs.display_mode, "linear") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){250, 476, 146, 34}, "Sharp Pixel", strcmp(g->prefs.display_mode, "sharp") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){406, 476, 156, 34}, "Integer Sharp", strcmp(g->prefs.display_mode, "integer") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){572, 476, 156, 34}, "CRT Scanlines", strcmp(g->prefs.display_mode, "crt") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){744, 476, 122, 34}, "Close [Esc]", false, true, false);
}

static void render_base_modal(SDL_Renderer* r, CampGui* g) {
    if (!g->base_modal_open) return;
    bool busy; int pct; char st_txt[256];
    SDL_LockMutex(g->mtx);
    busy = g->worker_busy; pct = g->mod_pct; snprintf(st_txt, sizeof(st_txt), "%s", g->mod_status);
    SDL_UnlockMutex(g->mtx);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    ja2ui_fill_rect(r, 0, 0, CAMP_W, CAMP_H, (SDL_Color){0,0,0,150});
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    ja2ui_fill_rect(r, 50, 66, 860, 500, JA2UI_BG);
    ja2ui_draw_rect(r, 50, 66, 860, 500, JA2UI_GOLD);

    ja2ui_draw_text(r, 74, 80, "Original Game Target Locations & Mod Sources", 2, JA2UI_GOLD);
    ja2ui_draw_text(r, 74, 102, "Set individual folder or GOG .exe for each original game, then click Import.", 1, JA2UI_MUTED);

    ja2ui_draw_text(r, 74, 130, "1. Classic JA2 Base (Data/):", 1, JA2UI_GOLD);
    ja2ui_draw_text(r, 350, 130, g->state.classic_base_ok ? "[INSTALLED]" : "[MISSING]", 1, g->state.classic_base_ok ? JA2UI_GREEN : JA2UI_RED);
    ja2ui_draw_rect(r, 74, 152, 480, 28, JA2UI_DIM);
    ja2ui_draw_text_clip(r, 82, 158, g->base_classic_src[0] ? g->base_classic_src : "(none selected)", 1, JA2UI_MUTED, 51);
    ja2ui_draw_button(r, (SDL_Rect){564, 152, 92, 28}, "Folder", false, !busy, !busy && g->base_focus == 0);
    ja2ui_draw_button(r, (SDL_Rect){664, 152, 102, 28}, "GOG .exe", false, !busy, !busy && g->base_focus == 1);
    ja2ui_draw_button(r, (SDL_Rect){774, 152, 112, 28}, "Import JA2", false, !busy, !busy && g->base_focus == 2);

    ja2ui_draw_text(r, 74, 198, "2. Unfinished Business Base (Data-UB-GOG/):", 1, JA2UI_GOLD);
    ja2ui_draw_text(r, 470, 198, g->state.ub_base_ok ? "[INSTALLED]" : "[MISSING]", 1, g->state.ub_base_ok ? JA2UI_GREEN : JA2UI_RED);
    ja2ui_draw_rect(r, 74, 220, 480, 28, JA2UI_DIM);
    ja2ui_draw_text_clip(r, 82, 226, g->base_ub_src[0] ? g->base_ub_src : "(none selected)", 1, JA2UI_MUTED, 51);
    ja2ui_draw_button(r, (SDL_Rect){564, 220, 92, 28}, "Folder", false, !busy, !busy && g->base_focus == 3);
    ja2ui_draw_button(r, (SDL_Rect){664, 220, 102, 28}, "GOG .exe", false, !busy, !busy && g->base_focus == 4);
    ja2ui_draw_button(r, (SDL_Rect){774, 220, 112, 28}, "Import UB", false, !busy, !busy && g->base_focus == 5);

    ja2ui_draw_text(r, 74, 266, "3. Local Mods Archive Folder (optional .zip dir):", 1, JA2UI_GOLD);
    ja2ui_draw_rect(r, 74, 288, 582, 28, JA2UI_DIM);
    ja2ui_draw_text_clip(r, 82, 294, g->opt.mods_dir[0] ? g->opt.mods_dir : "(auto-detect / online HTTPS)", 1, JA2UI_MUTED, 62);
    ja2ui_draw_button(r, (SDL_Rect){664, 288, 102, 28}, "Folder", false, !busy, !busy && g->base_focus == 6);
    ja2ui_draw_button(r, (SDL_Rect){774, 288, 112, 28}, "Clear", false, !busy, !busy && g->base_focus == 7);

    ja2ui_draw_rect(r, 74, 336, 812, 156, JA2UI_DIM);
    ja2ui_draw_progress_bar(r, 86, 356, 788, 22, pct);
    ja2ui_draw_text_clip(r, 86, 396, st_txt[0] ? st_txt : "Select a folder or GOG .exe installer for Classic JA2 and UB.", 1, busy ? JA2UI_GOLD : JA2UI_INK, 87);

    ja2ui_draw_button(r, (SDL_Rect){74, 516, 200, 34}, "Auto-Detect GOG [Y]", false, !busy, !busy && g->base_focus == 8);
    ja2ui_draw_button(r, (SDL_Rect){286, 516, 210, 34}, "Verify / Scan Mods", false, !busy, !busy && g->base_focus == 9);
    ja2ui_draw_button(r, (SDL_Rect){766, 516, 120, 34}, "Close [Esc]", false, !busy, !busy && g->base_focus == 10);
}

static void render_gui(SDL_Renderer* r, CampGui* g) {
    size_t inst_cnt = 0;
    (void)inst_cnt;
    ja2ui_fill_rect(r, 0, 0, CAMP_W, CAMP_H, JA2UI_BG);
    bool all_ready = all_campaigns_ready(g, &inst_cnt);
    const char* start_id = startup_campaign_id(g);

    SDL_LockMutex(g->mtx);
    bool busy = g->worker_busy;
    int pct = g->mod_pct;
    char st_txt[256];
    snprintf(st_txt, sizeof(st_txt), "%s", g->mod_status);
    SDL_UnlockMutex(g->mtx);

    ja2ui_fill_rect(r, 0, 0, CAMP_W, 74, JA2UI_CARD);
    ja2ui_draw_rect(r, 0, 73, CAMP_W, 1, JA2UI_GOLD);
    ja2ui_draw_text(r, 36, 14, "JA2 NATIVE PORT v" JA2N_VERSION, 2, JA2UI_GOLD);

    bool missing_orig = !g->state.classic_base_ok || !g->state.ub_base_ok;
    const char* sub = missing_orig ? "MISSING ORIGINAL(S): Open Base [B]" : (strcmp(g->opt.engine_variant, "classic") == 0 ? "Classic Engine | Select Mission" : "+AI Tactical Ready | Select Mission");
    ja2ui_draw_text_clip(r, 36, 48, sub, 1, missing_orig ? JA2UI_RED : (all_ready ? JA2UI_GREEN : JA2UI_MUTED), 42);

    ja2ui_draw_button(r, (SDL_Rect){418, 12, 110, 28}, "Credits [K]", false, true, false);
    bool primary = missing_orig;
    ja2ui_draw_button(r, (SDL_Rect){536, 12, 108, 28}, all_ready ? "Setup [B]" : "Base [B]", primary, true, false);

    ja2ui_draw_text(r, 418, 48, g->state.classic_base_ok ? "JA2:OK" : "JA2:MISS", 1, g->state.classic_base_ok ? JA2UI_GREEN : JA2UI_RED);
    ja2ui_draw_text(r, 516, 48, g->state.ub_base_ok ? "UB:OK" : "UB:MISS", 1, g->state.ub_base_ok ? JA2UI_GREEN : JA2UI_RED);

    const char* eng_text = strcmp(g->opt.engine_variant, "classic") == 0 ? "Engine: Classic" : "Engine: +AI Tactical";
    ja2ui_draw_button(r, (SDL_Rect){652, 8, 272, 28}, eng_text, false, true, false);

    char carr_text[64];
    if (g->carryover_idx == 0) snprintf(carr_text, sizeof(carr_text), "NG+ Carryover: OFF (%zu avail)", g->state.carryover_count);
    else snprintf(carr_text, sizeof(carr_text), "NG+: %.24s", g->state.carryovers[g->carryover_idx - 1].label);
    ja2ui_draw_button(r, (SDL_Rect){652, 42, 272, 28}, carr_text, g->carryover_idx > 0, true, false);

    for (size_t i = 0; i < VIS_ROWS && (g->scroll + i) < g->state.count; ++i) {
        size_t idx = g->scroll + i;
        const Ja2CampaignStatus* cs = &g->state.campaigns[idx];
        int y = LIST_Y + (int)i * ROW_H;
        bool is_sel = (idx == g->selected);
        SDL_Color bg = is_sel ? (SDL_Color){44,54,48,255} : JA2UI_CARD;
        SDL_Color bd = is_sel ? JA2UI_GOLD : JA2UI_DIM;
        ja2ui_fill_rect(r, 36, y, CAMP_W - 72, ROW_H - 4, bg);
        ja2ui_draw_rect(r, 36, y, CAMP_W - 72, ROW_H - 4, bd);
        ja2ui_draw_text_clip(r, 48, y + 11, cs->name, 1, cs->installed ? JA2UI_INK : JA2UI_MUTED, 36);

        if (strcmp(cs->id, start_id) == 0) ja2ui_draw_text(r, 392, y + 11, "[STARTUP]", 1, JA2UI_GREEN);
        else if (cs->recommended) ja2ui_draw_text(r, 392, y + 11, "[RECOMMENDED]", 1, JA2UI_GOLD);
        else if (cs->last_played) ja2ui_draw_text(r, 392, y + 11, "[LAST PLAYED]", 1, JA2UI_GREEN);

        if (cs->save_count > 0) {
            char sv[32]; snprintf(sv, sizeof(sv), "%d saves", cs->save_count);
            ja2ui_draw_text(r, 546, y + 11, sv, 1, JA2UI_MUTED);
        }

        SDL_Color b_fill = cs->installed ? (SDL_Color){36,70,46,255} : (SDL_Color){76,52,20,255};
        SDL_Color b_txt_col = cs->installed ? JA2UI_INK : JA2UI_GOLD;
        const char* b_txt = cs->installed ? "INSTALLED" : (cs->needs_ub_base ? "NEED UB BASE" : (cs->needs_classic_base ? "NEED JA2 BASE" : (!cs->has_engine ? "NO ENGINE" : "INSTALL MOD")));
        ja2ui_fill_rect(r, 774, y + 5, 136, 22, b_fill);
        ja2ui_draw_rect(r, 774, y + 5, 136, 22, b_txt_col);
        ja2ui_draw_text(r, 784, y + 11, b_txt, 1, b_txt_col);
    }

    ja2ui_fill_rect(r, 36, 384, 888, 34, JA2UI_CARD);
    ja2ui_draw_rect(r, 36, 384, 888, 34, JA2UI_DIM);
    if (g->selected < g->state.count) {
        const Ja2CampaignStatus* cs = &g->state.campaigns[g->selected];
        char auth_line[256];
        snprintf(auth_line, sizeof(auth_line), "By: %s", cs->authors[0] ? cs->authors : "JA2 Native Port / Original Authors");
        ja2ui_draw_text_clip(r, 46, 390, auth_line, 1, JA2UI_GOLD, 94);
        const char* note = cs->needs_ub_base ? "Missing original: Unfinished Business (Data-UB-GOG/) - open Base [B] to set target path." : (cs->needs_classic_base ? "Missing original: Classic JA2 (Data/) - open Base [B] to set target path." : (!cs->has_engine ? "Engine binary missing in bin/ for selected variant/language." : cs->sectors_note));
        if (note[0]) ja2ui_draw_text_clip(r, 46, 404, note, 1, JA2UI_MUTED, 94);
    }

    ja2ui_fill_rect(r, 36, 426, 888, 108, JA2UI_CARD);
    ja2ui_draw_rect(r, 36, 426, 888, 108, JA2UI_DIM);
    render_display_sample(r, g, (SDL_Rect){44, 430, 232, 100});

    const char* d_mode = (strcmp(g->prefs.display_mode, "linear") == 0) ? "Linear Smooth" : ((strcmp(g->prefs.display_mode, "sharp") == 0) ? "Sharp Pixel" : ((strcmp(g->prefs.display_mode, "integer") == 0) ? "Integer Sharp" : ((strcmp(g->prefs.display_mode, "crt") == 0) ? "CRT Scanlines" : "Custom")));
    char disp_h[128]; snprintf(disp_h, sizeof(disp_h), "Display Mode Sample (Shift+F11 in-game): %s", d_mode);
    ja2ui_draw_text(r, 286, 436, disp_h, 1, JA2UI_GOLD);

    ja2ui_draw_button(r, (SDL_Rect){286,456,136,28}, "Linear", strcmp(g->prefs.display_mode, "linear") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){432,456,150,28}, "Sharp Pixel", strcmp(g->prefs.display_mode, "sharp") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){592,456,162,28}, "Integer Sharp", strcmp(g->prefs.display_mode, "integer") == 0, true, false);
    ja2ui_draw_button(r, (SDL_Rect){764,456,150,28}, "CRT Scanlines", strcmp(g->prefs.display_mode, "crt") == 0, true, false);

    const char *d1 = "", *d2 = "";
    if (strcmp(g->prefs.display_mode, "linear") == 0) { d1 = "Smoothly filters textures when scaling."; d2 = "Good for modern resolutions. Click preview [Z] to zoom."; }
    else if (strcmp(g->prefs.display_mode, "sharp") == 0) { d1 = "Preserves pixel sharpness."; d2 = "Best for standard pixel art. Click preview [Z] to zoom."; }
    else if (strcmp(g->prefs.display_mode, "integer") == 0) { d1 = "Uses exact integer scaling (zero shimmer)."; d2 = "Best for high-res displays. Click preview [Z] for 6x zoom."; }
    else if (strcmp(g->prefs.display_mode, "crt") == 0) { d1 = "Simulates vintage CRT scanlines."; d2 = "Retro aesthetic with filter. Click preview [Z] to zoom."; }
    ja2ui_draw_text(r, 286, 493, d1, 1, JA2UI_MUTED);
    ja2ui_draw_text(r, 286, 510, d2, 1, JA2UI_MUTED);

    char art_l[48], mute_l[40], auto_l[32], rumb_l[32];
    snprintf(art_l, sizeof(art_l), "+AI Artil: %s", g->prefs.plus_ai_artillery[0] ? g->prefs.plus_ai_artillery : "balanced");
    snprintf(mute_l, sizeof(mute_l), "Mute BG: %s", g->prefs.mute_unfocused ? "ON" : "OFF");
    snprintf(auto_l, sizeof(auto_l), "Autosave: %s", g->prefs.sector_autosave ? "ON" : "OFF");
    snprintf(rumb_l, sizeof(rumb_l), "Rumble: %s", g->prefs.rumble ? "ON" : "OFF");
    ja2ui_draw_button(r, (SDL_Rect){36,544,214,28}, art_l, false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){258,544,186,28}, mute_l, false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){452,544,186,28}, auto_l, false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){646,544,118,28}, rumb_l, false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){772,544,152,28}, "Remap Controls", false, true, false);

    if (!all_ready) {
        ja2ui_draw_button(r, (SDL_Rect){36,584,174,36}, "Base Games [B]", missing_orig, true, false);
        char ins_btn[64];
        if (busy) snprintf(ins_btn, sizeof(ins_btn), "Installing %d%%", pct);
        else snprintf(ins_btn, sizeof(ins_btn), "Install Mods [I]");
        ja2ui_draw_button(r, (SDL_Rect){218,584,184,36}, ins_btn, false, !busy, false);
        bool sel_ok = (g->selected < g->state.count);
        ja2ui_draw_button(r, (SDL_Rect){410,584,148,36}, "Set Startup", false, sel_ok && !busy && g->state.campaigns[g->selected].installed && strcmp(g->state.campaigns[g->selected].id, start_id) != 0, false);
    } else {
        ja2ui_fill_rect(r, 36, 584, 340, 36, (SDL_Color){28,48,34,255});
        ja2ui_draw_rect(r, 36, 584, 340, 36, JA2UI_GREEN);
        char rdy[64]; snprintf(rdy, sizeof(rdy), "PORT READY - %zu/%zu CAMPAIGNS", g->state.count, g->state.count);
        ja2ui_draw_text(r, 48, 598, rdy, 1, JA2UI_GREEN);
        bool sel_ok = (g->selected < g->state.count);
        ja2ui_draw_button(r, (SDL_Rect){386,584,170,36}, "Set as Startup", false, sel_ok && !busy && strcmp(g->state.campaigns[g->selected].id, start_id) != 0, false);
    }

    const char* p_lbl = "PLAY CAMPAIGN";
    bool play_en = !busy;
    if (g->selected < g->state.count) {
        const Ja2CampaignStatus* cs = &g->state.campaigns[g->selected];
        if (!cs->installed) {
            if (cs->needs_ub_base) p_lbl = "SET UB BASE";
            else if (cs->needs_classic_base) p_lbl = "SET JA2 BASE";
            else if (!cs->has_engine) { p_lbl = "NO ENGINE"; play_en = false; }
            else p_lbl = "INSTALL MOD";
        } else if (!cs->has_engine) {
            p_lbl = "NO ENGINE";
            play_en = false;
        }
    }
    ja2ui_draw_button(r, (SDL_Rect){566,584,250,36}, p_lbl, true, play_en, false);
    ja2ui_draw_button(r, (SDL_Rect){826,584,98,36}, "Quit", false, true, false);

    if (missing_orig && !busy && !st_txt[0]) {
        char missing_name[128];
        if (!g->state.classic_base_ok && !g->state.ub_base_ok) snprintf(missing_name, sizeof(missing_name), "Classic JA2 & Unfinished Business");
        else if (!g->state.classic_base_ok) snprintf(missing_name, sizeof(missing_name), "Classic JA2");
        else snprintf(missing_name, sizeof(missing_name), "Unfinished Business");
        char warn_msg[256];
        snprintf(warn_msg, sizeof(warn_msg), "WARNING: Missing %s! Click here or press [B] to set path.", missing_name);
        ja2ui_fill_rect(r, 36, 626, 888, 40, (SDL_Color){56, 22, 22, 255});
        ja2ui_draw_rect(r, 36, 626, 888, 40, JA2UI_RED);
        ja2ui_draw_text_clip(r, 46, 638, warn_msg, 1, JA2UI_GOLD, 96);
    } else {
        if (st_txt[0]) ja2ui_draw_text_clip(r, 36, 642, st_txt, 1, busy ? JA2UI_GOLD : JA2UI_MUTED, 96);
        else ja2ui_draw_text_clip(r, 36, 642, "Normal port start boots startup campaign directly. Run ja2-launcher to configure.", 1, JA2UI_MUTED, 96);
    }

    render_preview_zoom_modal(r, g);
    render_base_modal(r, g);
    ja2ui_browser_render(r, &g->browser, CAMP_W, CAMP_H);
    ja2ui_credits_render(r, &g->credits, CAMP_W, CAMP_H);
}

static void toggle_bool_pref(CampGui* g, bool* field) {
    *field = !*field;
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
    ja2c_sync_native_ini_prefs(g->opt.game_dir, &g->prefs);
}

static void cycle_artillery(CampGui* g) {
    if (strcmp(g->prefs.plus_ai_artillery, "full") == 0) snprintf(g->prefs.plus_ai_artillery, sizeof(g->prefs.plus_ai_artillery), "balanced");
    else snprintf(g->prefs.plus_ai_artillery, sizeof(g->prefs.plus_ai_artillery), "full");
    ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
    ja2c_sync_native_ini_prefs(g->opt.game_dir, &g->prefs);
}

static void cycle_display(CampGui* g) {
    const char* next = "linear";
    if (strcmp(g->prefs.display_mode, "linear") == 0) next = "sharp";
    else if (strcmp(g->prefs.display_mode, "sharp") == 0) next = "integer";
    else if (strcmp(g->prefs.display_mode, "integer") == 0) next = "crt";
    set_display_mode(g, next);
}

static void cycle_display_prev(CampGui* g) {
    const char* prev = "crt";
    if (strcmp(g->prefs.display_mode, "crt") == 0) prev = "integer";
    else if (strcmp(g->prefs.display_mode, "integer") == 0) prev = "sharp";
    else if (strcmp(g->prefs.display_mode, "sharp") == 0) prev = "linear";
    set_display_mode(g, prev);
}
static void resolve_src_dir(const CampGui* g, const char* src, char* out, size_t outsz) {
    if (src && src[0]) {
        if (ja2c_is_dir(src)) { snprintf(out, outsz, "%s", src); return; }
        ja2c_parent_dir(out, outsz, src);
        if (out[0] && ja2c_is_dir(out)) return;
    }
    snprintf(out, outsz, "%s", g->opt.game_dir);
}

static void set_startup_selected(CampGui* g) {
    if (g->selected < g->state.count) {
        snprintf(g->prefs.last_campaign, sizeof(g->prefs.last_campaign), "%s", g->state.campaigns[g->selected].id);
        ja2c_save_launcher_prefs(g->opt.game_dir, &g->prefs);
        SDL_LockMutex(g->mtx);
        snprintf(g->mod_status, sizeof(g->mod_status), "Startup campaign set: %s", g->state.campaigns[g->selected].name);
        SDL_UnlockMutex(g->mtx);
        refresh_campaigns(g, false);
    }
}

static void handle_play_or_setup(CampGui* g, GuiAction* out, bool* done) {
    if (g->worker_busy || g->selected >= g->state.count) return;
    const Ja2CampaignStatus* cs = &g->state.campaigns[g->selected];
    if (!cs->installed) {
        if (cs->needs_ub_base || cs->needs_classic_base) open_base_modal(g);
        else if (!cs->has_engine) {
            SDL_LockMutex(g->mtx);
            snprintf(g->mod_status, sizeof(g->mod_status), "Engine binary missing in bin/ for selected variant/language.");
            SDL_UnlockMutex(g->mtx);
        } else start_mod_install(g, false, cs->id);
    } else if (!cs->has_engine) {
        SDL_LockMutex(g->mtx);
        snprintf(g->mod_status, sizeof(g->mod_status), "Engine binary missing in bin/ for selected variant/language.");
        SDL_UnlockMutex(g->mtx);
    } else {
        *out = ACT_PLAY;
        *done = true;
    }
}

static SDL_Keycode script_key_from_name(const char* s) {
    if (ja2c_strcasecmp(s, "up") == 0) return SDLK_UP;
    if (ja2c_strcasecmp(s, "down") == 0) return SDLK_DOWN;
    if (ja2c_strcasecmp(s, "pgup") == 0) return SDLK_PAGEUP;
    if (ja2c_strcasecmp(s, "pgdn") == 0) return SDLK_PAGEDOWN;
    if (ja2c_strcasecmp(s, "enter") == 0 || ja2c_strcasecmp(s, "return") == 0) return SDLK_RETURN;
    if (ja2c_strcasecmp(s, "esc") == 0 || ja2c_strcasecmp(s, "escape") == 0) return SDLK_ESCAPE;
    if (ja2c_strcasecmp(s, "b") == 0) return SDLK_b;
    if (ja2c_strcasecmp(s, "i") == 0) return SDLK_i;
    if (ja2c_strcasecmp(s, "k") == 0) return SDLK_k;
    if (ja2c_strcasecmp(s, "r") == 0) return SDLK_r;
    if (ja2c_strcasecmp(s, "v") == 0) return SDLK_v;
    if (ja2c_strcasecmp(s, "m") == 0) return SDLK_m;
    if (ja2c_strcasecmp(s, "s") == 0) return SDLK_s;
    if (ja2c_strcasecmp(s, "u") == 0) return SDLK_u;
    if (ja2c_strcasecmp(s, "c") == 0) return SDLK_c;
    if (ja2c_strcasecmp(s, "y") == 0) return SDLK_y;
    if (ja2c_strcasecmp(s, "t") == 0) return SDLK_t;
    if (ja2c_strcasecmp(s, "z") == 0) return SDLK_z;
    if (ja2c_strcasecmp(s, "left") == 0) return SDLK_LEFT;
    if (ja2c_strcasecmp(s, "right") == 0) return SDLK_RIGHT;
    return SDLK_UNKNOWN;
}

static void move_base_focus(CampGui* g, int dx, int dy) {
    if (dx != 0) {
        g->base_focus = (g->base_focus + (dx < 0 ? 10 : 1)) % 11;
        return;
    }
    static const int row_of[11] = {0,0,0, 1,1,1, 2,2, 3,3,3};
    static const int col_of[11] = {0,1,2, 0,1,2, 0,1, 0,1,2};
    static const int row_start[4] = {0, 3, 6, 8};
    static const int row_len[4] = {3, 3, 2, 3};
    int cur = g->base_focus;
    if (cur < 0 || cur >= 11) cur = 0;
    int r = (row_of[cur] + 4 + (dy > 0 ? 1 : -1)) % 4;
    int c = col_of[cur];
    if (c >= row_len[r]) c = row_len[r] - 1;
    g->base_focus = row_start[r] + c;
}

static void activate_base_modal_btn(CampGui* g, int idx) {
    if (g->worker_busy) return;
    char start_d[JA2C_MAX_PATH];
    switch (idx) {
        case 0: resolve_src_dir(g, g->base_classic_src, start_d, sizeof(start_d)); ja2ui_browser_open(&g->browser, start_d, true, 1); break;
        case 1: resolve_src_dir(g, g->base_classic_src, start_d, sizeof(start_d)); ja2ui_browser_open(&g->browser, start_d, false, 2); break;
        case 2: if (g->base_classic_src[0]) { sync_base_paths_to_prefs(g); start_worker(g, WORK_IMPORT_CLASSIC, ""); } else { SDL_LockMutex(g->mtx); snprintf(g->mod_status, sizeof(g->mod_status), "Classic path required"); SDL_UnlockMutex(g->mtx); } break;
        case 3: resolve_src_dir(g, g->base_ub_src, start_d, sizeof(start_d)); ja2ui_browser_open(&g->browser, start_d, true, 3); break;
        case 4: resolve_src_dir(g, g->base_ub_src, start_d, sizeof(start_d)); ja2ui_browser_open(&g->browser, start_d, false, 4); break;
        case 5: if (g->base_ub_src[0]) { sync_base_paths_to_prefs(g); start_worker(g, WORK_IMPORT_UB, ""); } else { SDL_LockMutex(g->mtx); snprintf(g->mod_status, sizeof(g->mod_status), "UB path required"); SDL_UnlockMutex(g->mtx); } break;
        case 6: resolve_src_dir(g, g->opt.mods_dir, start_d, sizeof(start_d)); ja2ui_browser_open(&g->browser, start_d, true, 5); break;
        case 7: g->opt.mods_dir[0] = '\0'; sync_base_paths_to_prefs(g); SDL_LockMutex(g->mtx); snprintf(g->mod_status, sizeof(g->mod_status), "Cleared local mods dir"); SDL_UnlockMutex(g->mtx); break;
        case 8: auto_detect_into_base_fields(g, true); break;
        case 9: { size_t cnt = 0; refresh_campaigns(g, false); all_campaigns_ready(g, &cnt); SDL_LockMutex(g->mtx); snprintf(g->mod_status, sizeof(g->mod_status), "Verified: JA2:%s UB:%s (%zu/%zu campaigns ready)", g->state.classic_base_ok ? "OK" : "MISSING", g->state.ub_base_ok ? "OK" : "MISSING", cnt, g->state.count); SDL_UnlockMutex(g->mtx); break; }
        case 10: g->base_modal_open = false; break;
        default: break;
    }
}

static GuiAction show_selector(CampGui* g, char* chosen_id, size_t cid_sz, char* chosen_ngp, size_t ngp_sz) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) return ACT_QUIT;
    load_controller_db(g);
    SDL_Window* win = SDL_CreateWindow("JA2 Native Port - Campaign Launcher v" JA2N_VERSION, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, CAMP_W, CAMP_H, SDL_WINDOW_SHOWN);
    SDL_Renderer* ren = win ? SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC) : NULL;
    if (!ren && win) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!win || !ren) {
        if (ren) SDL_DestroyRenderer(ren);
        if (win) SDL_DestroyWindow(win);
        SDL_Quit();
        return ACT_QUIT;
    }
    build_preview_textures(g, ren);

    Uint32 t0 = SDL_GetTicks();
    GuiAction out = ACT_QUIT;
    bool done = false, script_waiting = false, script_wait_idle = false, shot_saved = false;
    Uint32 wait_until = 0;
    char script_buf[4096]; snprintf(script_buf, sizeof(script_buf), "%s", g->opt.script);
    g->opt.script[0] = '\0';
    char* script = script_buf;
    char pending_shot[256] = {0};
    SDL_GameController* pad = NULL;

    while (!done) {
        if (!script_waiting && !script_wait_idle && script && *script) {
            char* next = strchr(script, ';');
            if (next) *next = '\0';
            if (strncmp(script, "wait:", 5) == 0) { wait_until = SDL_GetTicks() + atoi(script + 5); script_waiting = true; }
            else if (strcmp(script, "wait_idle") == 0) script_wait_idle = true;
            else if (strncmp(script, "click:", 6) == 0) {
                int x = 0, y = 0; if (sscanf(script + 6, "%d,%d", &x, &y) == 2) {
                    SDL_Event e; memset(&e, 0, sizeof(e)); e.button.type = SDL_MOUSEBUTTONDOWN; e.button.x = x; e.button.y = y; e.button.button = SDL_BUTTON_LEFT; e.button.clicks = 1; SDL_PushEvent(&e);
                    e.type = SDL_MOUSEBUTTONUP; SDL_PushEvent(&e);
                }
            } else if (strncmp(script, "rclick:", 7) == 0) {
                int x = 0, y = 0; if (sscanf(script + 7, "%d,%d", &x, &y) == 2) {
                    SDL_Event e; memset(&e, 0, sizeof(e)); e.button.type = SDL_MOUSEBUTTONDOWN; e.button.x = x; e.button.y = y; e.button.button = SDL_BUTTON_RIGHT; e.button.clicks = 1; SDL_PushEvent(&e);
                    e.type = SDL_MOUSEBUTTONUP; SDL_PushEvent(&e);
                }
            } else if (strncmp(script, "key:", 4) == 0) {
                SDL_Keycode k = script_key_from_name(script + 4);
                SDL_Event e; memset(&e, 0, sizeof(e)); e.key.type = SDL_KEYDOWN; e.key.keysym.sym = k; e.key.state = SDL_PRESSED; SDL_PushEvent(&e);
            } else if (strncmp(script, "shot:", 5) == 0) snprintf(pending_shot, sizeof(pending_shot), "%s", script + 5);
            else if (strcmp(script, "dump") == 0) { size_t cnt; all_campaigns_ready(g, &cnt); printf("DUMP sel=%zu id=%s startup=%s engine=%s display=%s ready=%zu modal=%d busy=%d zoom=%d grunty=%d\n", g->selected, g->selected < g->state.count ? g->state.campaigns[g->selected].id : "none", g->prefs.last_campaign, g->opt.engine_variant, g->prefs.display_mode, cnt, g->base_modal_open, g->worker_busy, g->preview_modal_open ? 1 : 0, g->preview_has_grunty ? 1 : 0); fflush(stdout); }
            else if (strcmp(script, "quit") == 0) { out = ACT_QUIT; done = true; }
            script = next ? next + 1 : NULL;
        }
        if (script_waiting && SDL_GetTicks() >= wait_until) script_waiting = false;
        if (script_wait_idle && !g->worker_busy) script_wait_idle = false;
        if (g->opt.exit_after_ms > 0 && (SDL_GetTicks() - t0) >= g->opt.exit_after_ms) { out = ACT_QUIT; done = true; }

        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) { out = ACT_QUIT; done = true; break; }
            if (ev.type == SDL_CONTROLLERDEVICEADDED) { if (!pad) pad = SDL_GameControllerOpen(ev.cdevice.which); }
            else if (ev.type == SDL_CONTROLLERDEVICEREMOVED) {
                if (pad) {
                    SDL_Joystick* joy = SDL_GameControllerGetJoystick(pad);
                    if (!joy || SDL_JoystickInstanceID(joy) == ev.cdevice.which) { SDL_GameControllerClose(pad); pad = NULL; }
                }
            } else if (g->credits.active) ja2ui_credits_event(&g->credits, &ev, CAMP_W, CAMP_H);
            else if (g->browser.active) {
                if (!ja2ui_browser_event(&g->browser, &ev, CAMP_W, CAMP_H) && g->browser.confirmed) {
                    switch (g->browser.target_field) {
                        case 0: snprintf(g->opt.mods_dir, sizeof(g->opt.mods_dir), "%s", g->browser.chosen); sync_base_paths_to_prefs(g); if (!g->worker_busy) start_mod_install(g, true, ""); break;
                        case 1: snprintf(g->base_classic_src, sizeof(g->base_classic_src), "%s", g->browser.chosen); g->base_classic_is_gog = false; sync_base_paths_to_prefs(g); break;
                        case 2: snprintf(g->base_classic_src, sizeof(g->base_classic_src), "%s", g->browser.chosen); g->base_classic_is_gog = true; sync_base_paths_to_prefs(g); break;
                        case 3: snprintf(g->base_ub_src, sizeof(g->base_ub_src), "%s", g->browser.chosen); g->base_ub_is_gog = false; sync_base_paths_to_prefs(g); break;
                        case 4: snprintf(g->base_ub_src, sizeof(g->base_ub_src), "%s", g->browser.chosen); g->base_ub_is_gog = true; sync_base_paths_to_prefs(g); break;
                        case 5: snprintf(g->opt.mods_dir, sizeof(g->opt.mods_dir), "%s", g->browser.chosen); sync_base_paths_to_prefs(g); break;
                    }
                }
            } else if (g->base_modal_open) {
                if (ev.type == SDL_KEYDOWN) {
                    SDL_Keycode bk = ev.key.keysym.sym;
                    if (bk == SDLK_ESCAPE && !g->worker_busy) g->base_modal_open = false;
                    else if (bk == 'y' && !g->worker_busy) activate_base_modal_btn(g, 8);
                    else if (bk == 'v' && !g->worker_busy) activate_base_modal_btn(g, 9);
                    else if (bk == SDLK_LEFT) move_base_focus(g, -1, 0);
                    else if (bk == SDLK_RIGHT || bk == SDLK_TAB) move_base_focus(g, 1, 0);
                    else if (bk == SDLK_UP) move_base_focus(g, 0, -1);
                    else if (bk == SDLK_DOWN) move_base_focus(g, 0, 1);
                    else if ((bk == SDLK_RETURN || bk == SDLK_KP_ENTER) && !g->worker_busy) activate_base_modal_btn(g, g->base_focus);
                } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                    Uint8 btn = ev.cbutton.button;
                    if (btn == SDL_CONTROLLER_BUTTON_B && !g->worker_busy) g->base_modal_open = false;
                    else if (btn == SDL_CONTROLLER_BUTTON_Y && !g->worker_busy) activate_base_modal_btn(g, 8);
                    else if (btn == SDL_CONTROLLER_BUTTON_DPAD_LEFT) move_base_focus(g, -1, 0);
                    else if (btn == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) move_base_focus(g, 1, 0);
                    else if (btn == SDL_CONTROLLER_BUTTON_DPAD_UP) move_base_focus(g, 0, -1);
                    else if (btn == SDL_CONTROLLER_BUTTON_DPAD_DOWN) move_base_focus(g, 0, 1);
                    else if (btn == SDL_CONTROLLER_BUTTON_A && !g->worker_busy) activate_base_modal_btn(g, g->base_focus);
                } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                    int mx = ev.button.x, my = ev.button.y;
                    if (!g->worker_busy) {
                        int hit = -1;
                        if (ja2ui_hit_box(mx, my, 564, 152, 92, 28)) hit = 0;
                        else if (ja2ui_hit_box(mx, my, 664, 152, 102, 28)) hit = 1;
                        else if (ja2ui_hit_box(mx, my, 774, 152, 112, 28)) hit = 2;
                        else if (ja2ui_hit_box(mx, my, 564, 220, 92, 28)) hit = 3;
                        else if (ja2ui_hit_box(mx, my, 664, 220, 102, 28)) hit = 4;
                        else if (ja2ui_hit_box(mx, my, 774, 220, 112, 28)) hit = 5;
                        else if (ja2ui_hit_box(mx, my, 664, 288, 102, 28)) hit = 6;
                        else if (ja2ui_hit_box(mx, my, 774, 288, 112, 28)) hit = 7;
                        else if (ja2ui_hit_box(mx, my, 74, 516, 200, 34)) hit = 8;
                        else if (ja2ui_hit_box(mx, my, 286, 516, 210, 34)) hit = 9;
                        else if (ja2ui_hit_box(mx, my, 766, 516, 120, 34)) hit = 10;
                        if (hit >= 0) { g->base_focus = hit; activate_base_modal_btn(g, hit); }
                    }
                }
            } else if (g->preview_modal_open) {
                if (ev.type == SDL_KEYDOWN) {
                    SDL_Keycode pk = ev.key.keysym.sym;
                    if (pk == SDLK_ESCAPE || pk == SDLK_z || pk == SDLK_RETURN || pk == SDLK_KP_ENTER) g->preview_modal_open = false;
                    else if (pk == SDLK_LEFT) cycle_display_prev(g);
                    else if (pk == SDLK_RIGHT) cycle_display(g);
                } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                    Uint8 btn = ev.cbutton.button;
                    if (btn == SDL_CONTROLLER_BUTTON_B || btn == SDL_CONTROLLER_BUTTON_A) g->preview_modal_open = false;
                    else if (btn == SDL_CONTROLLER_BUTTON_DPAD_LEFT) cycle_display_prev(g);
                    else if (btn == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) cycle_display(g);
                } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                    int mx = ev.button.x, my = ev.button.y;
                    if (ja2ui_hit_box(mx, my, 94, 476, 146, 34)) set_display_mode(g, "linear");
                    else if (ja2ui_hit_box(mx, my, 250, 476, 146, 34)) set_display_mode(g, "sharp");
                    else if (ja2ui_hit_box(mx, my, 406, 476, 156, 34)) set_display_mode(g, "integer");
                    else if (ja2ui_hit_box(mx, my, 572, 476, 156, 34)) set_display_mode(g, "crt");
                    else if (ja2ui_hit_box(mx, my, 744, 476, 122, 34) || !ja2ui_hit_box(mx, my, 70, 106, 820, 444)) g->preview_modal_open = false;
                }
            } else {
                if (ev.type == SDL_MOUSEWHEEL) move_sel(g, ev.wheel.y < 0 ? 1 : -1);
                else if (ev.type == SDL_KEYDOWN) {
                    SDL_Keycode k = ev.key.keysym.sym;
                    size_t cnt; bool ready = all_campaigns_ready(g, &cnt);
                    if (k == SDLK_ESCAPE) { out = ACT_QUIT; done = true; }
                    else if (k == SDLK_UP) move_sel(g, -1); else if (k == SDLK_DOWN) move_sel(g, 1);
                    else if (k == SDLK_PAGEUP) move_sel(g, -VIS_ROWS); else if (k == SDLK_PAGEDOWN) move_sel(g, VIS_ROWS);
                    else if (k == SDLK_b) open_base_modal(g); else if (k == SDLK_r) cycle_artillery(g);
                    else if (k == SDLK_v) cycle_display(g); else if (k == SDLK_z) g->preview_modal_open = true;
                    else if (k == SDLK_m) toggle_bool_pref(g, &g->prefs.mute_unfocused);
                    else if (k == SDLK_s) toggle_bool_pref(g, &g->prefs.sector_autosave); else if (k == SDLK_u) toggle_bool_pref(g, &g->prefs.rumble);
                    else if (k == SDLK_i && !g->worker_busy && !ready) start_mod_install(g, true, "");
                    else if (k == SDLK_t && !g->worker_busy && g->selected < g->state.count && g->state.campaigns[g->selected].installed) set_startup_selected(g);
                    else if (k == SDLK_c && !g->worker_busy) { out = ACT_REMAP; done = true; }
                    else if (k == SDLK_k) ja2ui_credits_open(&g->credits, "JA2 Native Port - Credits", g->full_credits ? g->full_credits : JA2C_DISCLAIMER);
                    else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) handle_play_or_setup(g, &out, &done);
                } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                    Uint8 btn = ev.cbutton.button; size_t cnt; bool ready = all_campaigns_ready(g, &cnt);
                    if (btn == SDL_CONTROLLER_BUTTON_DPAD_UP) move_sel(g, -1); else if (btn == SDL_CONTROLLER_BUTTON_DPAD_DOWN) move_sel(g, 1);
                    else if (btn == SDL_CONTROLLER_BUTTON_B) { out = ACT_QUIT; done = true; }
                    else if (btn == SDL_CONTROLLER_BUTTON_X) toggle_engine(g); else if (btn == SDL_CONTROLLER_BUTTON_Y) { if (g->state.carryover_count > 0) g->carryover_idx = (g->carryover_idx + 1) % (g->state.carryover_count + 1); }
                    else if (btn == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) cycle_artillery(g); else if (btn == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) cycle_display(g);
                    else if (btn == SDL_CONTROLLER_BUTTON_BACK) toggle_bool_pref(g, &g->prefs.mute_unfocused);
                    else if (btn == SDL_CONTROLLER_BUTTON_START) { if (!g->worker_busy && !ready) start_mod_install(g, true, ""); else open_base_modal(g); }
                    else if (btn == SDL_CONTROLLER_BUTTON_A) handle_play_or_setup(g, &out, &done);
                } else if (ev.type == SDL_MOUSEBUTTONDOWN) {
                    int mx = ev.button.x, my = ev.button.y; size_t cnt; bool ready = all_campaigns_ready(g, &cnt);
                    if (ev.button.button == SDL_BUTTON_RIGHT && ja2ui_hit_box(mx, my, 218, 584, 184, 36) && !g->worker_busy && !ready) ja2ui_browser_open(&g->browser, g->opt.mods_dir, true, 0);
                    else if (ev.button.button == SDL_BUTTON_LEFT) {
                        if (ja2ui_hit_box(mx, my, 418, 12, 110, 28)) ja2ui_credits_open(&g->credits, "JA2 Native Port - Credits", g->full_credits ? g->full_credits : JA2C_DISCLAIMER);
                        else if (ja2ui_hit_box(mx, my, 536, 12, 108, 28)) open_base_modal(g);
                        else if (ja2ui_hit_box(mx, my, 652, 8, 272, 28)) toggle_engine(g);
                        else if (ja2ui_hit_box(mx, my, 652, 42, 272, 28) && g->state.carryover_count > 0) g->carryover_idx = (g->carryover_idx + 1) % (g->state.carryover_count + 1);
                        else if (ja2ui_hit_box(mx, my, 44, 430, 232, 100)) g->preview_modal_open = true;
                        else if (ja2ui_hit_box(mx, my, 286, 456, 136, 28)) set_display_mode(g, "linear"); else if (ja2ui_hit_box(mx, my, 432, 456, 150, 28)) set_display_mode(g, "sharp"); else if (ja2ui_hit_box(mx, my, 592, 456, 162, 28)) set_display_mode(g, "integer"); else if (ja2ui_hit_box(mx, my, 764, 456, 150, 28)) set_display_mode(g, "crt");
                        else if (ja2ui_hit_box(mx, my, 36, 544, 214, 28)) cycle_artillery(g); else if (ja2ui_hit_box(mx, my, 258, 544, 186, 28)) toggle_bool_pref(g, &g->prefs.mute_unfocused); else if (ja2ui_hit_box(mx, my, 452, 544, 186, 28)) toggle_bool_pref(g, &g->prefs.sector_autosave); else if (ja2ui_hit_box(mx, my, 646, 544, 118, 28)) toggle_bool_pref(g, &g->prefs.rumble); else if (ja2ui_hit_box(mx, my, 772, 544, 152, 28) && !g->worker_busy) { out = ACT_REMAP; done = true; }
                        else if (!ready && ja2ui_hit_box(mx, my, 36, 584, 174, 36)) open_base_modal(g);
                        else if (!ready && ja2ui_hit_box(mx, my, 218, 584, 184, 36) && !g->worker_busy) start_mod_install(g, true, "");
                        else if (!ready && ja2ui_hit_box(mx, my, 410, 584, 148, 36) && !g->worker_busy && g->selected < g->state.count && g->state.campaigns[g->selected].installed) set_startup_selected(g);
                        else if (ready && ja2ui_hit_box(mx, my, 386, 584, 170, 36) && !g->worker_busy) set_startup_selected(g); else if (ja2ui_hit_box(mx, my, 566, 584, 250, 36) && !g->worker_busy) handle_play_or_setup(g, &out, &done);
                        else if (ja2ui_hit_box(mx, my, 826, 584, 98, 36)) { out = ACT_QUIT; done = true; }
                        else if (ja2ui_hit_box(mx, my, 36, 626, 888, 40) && (!g->state.classic_base_ok || !g->state.ub_base_ok)) open_base_modal(g);
                        else if (mx >= 36 && mx < CAMP_W - 36 && my >= LIST_Y && my < LIST_Y + VIS_ROWS * ROW_H) {
                            size_t idx = g->scroll + (size_t)((my - LIST_Y) / ROW_H);
                            if (idx < g->state.count) {
                                g->selected = idx;
                                if (!g->state.campaigns[idx].installed && mx >= 774 && mx <= 910 && !g->worker_busy) handle_play_or_setup(g, &out, &done);
                                else if (ev.button.clicks >= 2 && g->state.campaigns[idx].installed && !g->worker_busy) handle_play_or_setup(g, &out, &done);
                            }
                        }
                    }
                }
            }
        }
        bool w_done = false, w_ok = false;
        SDL_LockMutex(g->mtx);
        w_done = g->worker_done;
        w_ok = g->worker_ok;
        SDL_UnlockMutex(g->mtx);

        if (g->worker_busy && w_done) {
            if (g->worker) { SDL_WaitThread(g->worker, NULL); g->worker = NULL; }
            SDL_LockMutex(g->mtx);
            g->worker_busy = false;
            SDL_UnlockMutex(g->mtx);
            if (w_ok && g->worker_kind == WORK_IMPORT_CLASSIC) {
                char lp[JA2C_MAX_PATH];
                ja2c_path_join(lp, sizeof(lp), g->opt.game_dir, ".ja2n-launch-lang");
                size_t lsz = 0;
                char* ld = ja2c_read_file(lp, &lsz);
                if (ld && ld[0]) snprintf(g->opt.lang, sizeof(g->opt.lang), "%s", ja2c_trim_inplace(ld));
                free(ld);
            }
            refresh_campaigns(g, false);
            if (w_ok && (g->worker_kind == WORK_IMPORT_CLASSIC || g->worker_kind == WORK_IMPORT_UB)) {
                build_preview_textures(g, ren);
            }
            if (w_ok) {
                size_t cnt;
                all_campaigns_ready(g, &cnt);
                SDL_LockMutex(g->mtx);
                if (!g->state.classic_base_ok || !g->state.ub_base_ok) {
                    char missing_name[128];
                    if (!g->state.classic_base_ok && !g->state.ub_base_ok) snprintf(missing_name, sizeof(missing_name), "Classic JA2 & Unfinished Business");
                    else if (!g->state.classic_base_ok) snprintf(missing_name, sizeof(missing_name), "Classic JA2");
                    else snprintf(missing_name, sizeof(missing_name), "Unfinished Business");
                    snprintf(g->mod_status, sizeof(g->mod_status), "Ready (%zu/%zu playable) - Missing %s (open Base [B])", cnt, g->state.count, missing_name);
                } else if (cnt == g->state.count) {
                    snprintf(g->mod_status, sizeof(g->mod_status), "Port Ready! (%zu/%zu campaigns)", cnt, g->state.count);
                } else {
                    snprintf(g->mod_status, sizeof(g->mod_status), "Ready (%zu/%zu campaigns)", cnt, g->state.count);
                }
                SDL_UnlockMutex(g->mtx);
            }
        }
        render_gui(ren, g);
        if (g->opt.screenshot[0] && !shot_saved) { ja2ui_save_screenshot_bmp(ren, CAMP_W, CAMP_H, g->opt.screenshot); shot_saved = true; }
        if (pending_shot[0]) { ja2ui_save_screenshot_bmp(ren, CAMP_W, CAMP_H, pending_shot); pending_shot[0] = '\0'; }
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
    if (g->worker) { SDL_WaitThread(g->worker, NULL); g->worker = NULL; }
    SDL_LockMutex(g->mtx); g->worker_busy = false; SDL_UnlockMutex(g->mtx);
    if (g->tex_linear) { SDL_DestroyTexture(g->tex_linear); g->tex_linear = NULL; }
    if (g->tex_nearest) { SDL_DestroyTexture(g->tex_nearest); g->tex_nearest = NULL; }
    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(ren); SDL_DestroyWindow(win); SDL_Quit();
    if ((out == ACT_PLAY || out == ACT_REMAP) && script && *script) {
        snprintf(g->opt.script, sizeof(g->opt.script), "%s", script);
    }
    if ((out == ACT_PLAY || out == ACT_REMAP) && g->state.count > 0) {
        size_t pick = g->selected < g->state.count ? g->selected : 0;
        if (out == ACT_REMAP && !g->state.campaigns[pick].has_engine) {
            for (size_t i = 0; i < g->state.count; ++i) {
                if (g->state.campaigns[i].installed && g->state.campaigns[i].has_engine) { pick = i; break; }
            }
            if (!g->state.campaigns[pick].has_engine) {
                for (size_t i = 0; i < g->state.count; ++i) {
                    if (g->state.campaigns[i].has_engine) { pick = i; break; }
                }
            }
        }
        snprintf(chosen_id, cid_sz, "%s", g->state.campaigns[pick].id);
        if (g->carryover_idx > 0 && g->carryover_idx <= g->state.carryover_count) snprintf(chosen_ngp, ngp_sz, "%s", g->state.carryovers[g->carryover_idx - 1].path);
        else chosen_ngp[0] = '\0';
    }
    return out;
}

static bool get_handoff_sig(const char* game_dir, char out65[65]) {
    char p[4096];
    if (ja2c_ci_find(game_dir, "Profiles/Shared/campaign_handoff.ini", p, sizeof(p))) {
        return ja2c_sha256_file(p, out65);
    }
    out65[0] = '\0'; return false;
}

static void select_handoff_carryover(CampGui* g) {
    char p[4096];
    if (!ja2c_ci_find(g->opt.game_dir, "Profiles/Shared/campaign_handoff.ini", p, sizeof(p))) return;
    char export_path[1024] = {0}, ngplus_file[1024] = {0}, source[1024] = {0}, from[1024] = {0}, recommended_next[1024] = {0};
    ja2c_ini_get(p, "Handoff", "export_path", export_path, sizeof(export_path));
    ja2c_ini_get(p, "Handoff", "ngplus_file", ngplus_file, sizeof(ngplus_file));
    ja2c_ini_get(p, "Handoff", "source", source, sizeof(source));
    ja2c_ini_get(p, "Handoff", "from", from, sizeof(from));
    ja2c_ini_get(p, "Handoff", "recommended_next", recommended_next, sizeof(recommended_next));
    const char* use_path = export_path[0] ? export_path : ngplus_file;
    g->carryover_idx = 0;
    for (size_t i = 0; i < g->state.carryover_count; ++i) {
        if (strcmp(g->state.carryovers[i].path, use_path) == 0 || strcmp(ja2c_basename(g->state.carryovers[i].path), ja2c_basename(use_path)) == 0 || (strcmp(source, "chopper_extract") == 0 && strcmp(g->state.carryovers[i].kind, "chopper") == 0)) {
            g->carryover_idx = i + 1; break;
        }
    }
    if (g->carryover_idx == 0 && g->state.carryover_count > 0) g->carryover_idx = 1;
    if (recommended_next[0] && strcmp(recommended_next, "choose") != 0) {
        const char* target_id = (strcmp(recommended_next, "tracona") == 0) ? "tracona-expanded" : recommended_next;
        bool matched = false;
        for (size_t i = 0; i < g->state.count; ++i) {
            if (strcmp(g->state.campaigns[i].id, target_id) == 0 && g->state.campaigns[i].installed) { g->selected = i; matched = true; break; }
        }
        if (!matched && strcmp(recommended_next, "tracona") == 0) {
            for (size_t i = 0; i < g->state.count; ++i) {
                if (strcmp(g->state.campaigns[i].id, "tracona-ub") == 0 && g->state.campaigns[i].installed) { g->selected = i; break; }
            }
        }
    } else {
        for (size_t i = 0; i < g->state.count; ++i) {
            if (g->state.campaigns[i].installed && g->state.campaigns[i].ngplus_compatible && strcmp(g->state.campaigns[i].id, from) != 0) { g->selected = i; break; }
        }
    }
    size_t max_scroll = (g->state.count > VIS_ROWS) ? (g->state.count - VIS_ROWS) : 0;
    g->scroll = g->selected >= VIS_ROWS ? g->selected - VIS_ROWS / 2 : 0;
    if (g->scroll > max_scroll) g->scroll = max_scroll;
    snprintf(g->mod_status, sizeof(g->mod_status), "Handoff ready - select next NG+ campaign");
}

static const char* resolve_auto_campaign(const CampGui* g) {
    if (g->prefs.last_campaign[0]) {
        for(size_t i=0; i<g->state.count; ++i) if(strcmp(g->state.campaigns[i].id, g->prefs.last_campaign) == 0 && g->state.campaigns[i].installed) return g->state.campaigns[i].id;
    }
    for(size_t i=0; i<g->state.count; ++i) if(strcmp(g->state.campaigns[i].id, "arulco-revisited") == 0 && g->state.campaigns[i].installed) return g->state.campaigns[i].id;
    if (g->state.recommendation[0]) {
        for (size_t i = 0; i < g->state.count; ++i) {
            if (strcmp(g->state.campaigns[i].id, g->state.recommendation) == 0 && g->state.campaigns[i].installed) return g->state.recommendation;
        }
    }
    for(size_t i=0; i<g->state.count; ++i) if(g->state.campaigns[i].installed) return g->state.campaigns[i].id;
    return NULL;
}

int main(int argc, char** argv) {
    if (argc == 2 && strcmp(argv[1], "--version") == 0) { printf("ja2-campaign-gui %s\n", JA2N_VERSION); return 0; }
    CampGui g;
    memset(&g, 0, sizeof(g));
    snprintf(g.opt.game_dir, sizeof(g.opt.game_dir), ".");
    snprintf(g.opt.lang, sizeof(g.opt.lang), "en");
    snprintf(g.opt.engine_variant, sizeof(g.opt.engine_variant), "auto");
    bool lang_explicit = false;

    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (strcmp(a, "--dry-run") == 0) g.opt.dry_run = true;
        else if (strcmp(a, "--select-only") == 0) g.opt.select_only = true;
        else if (strcmp(a, "--select-handoff") == 0) g.opt.select_handoff = true;
        else if (strcmp(a, "--auto-launch") == 0) g.opt.auto_launch = true;
        else if (strcmp(a, "--launcher") == 0) g.opt.launcher_mode = true;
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
            else if (strcmp(a, "--lang") == 0) { snprintf(g.opt.lang, sizeof(g.opt.lang), "%s", v); lang_explicit = true; }
            else if (strcmp(a, "--engine") == 0) { snprintf(g.opt.engine_variant, sizeof(g.opt.engine_variant), "%s", v); g.opt.engine_explicit = true; }
            else if (strcmp(a, "--play") == 0) snprintf(g.opt.play_id, sizeof(g.opt.play_id), "%s", v);
            else if (strcmp(a, "--ngplus") == 0) snprintf(g.opt.ngplus_arg, sizeof(g.opt.ngplus_arg), "%s", v);
            else if (strcmp(a, "--screenshot") == 0) snprintf(g.opt.screenshot, sizeof(g.opt.screenshot), "%s", v);
            else if (strcmp(a, "--exit-after-ms") == 0) g.opt.exit_after_ms = (Uint32)strtoul(v, NULL, 10);
            else if (strcmp(a, "--display-mode") == 0) snprintf(g.opt.display_mode, sizeof(g.opt.display_mode), "%s", v);
            else if (strcmp(a, "--script") == 0) snprintf(g.opt.script, sizeof(g.opt.script), "%s", v);
        }
    }
    const char* env_script = getenv("JA2N_GUI_SCRIPT");
    if (!g.opt.script[0] && env_script && env_script[0]) snprintf(g.opt.script, sizeof(g.opt.script), "%s", env_script);
    if (g.opt.launcher_mode) g.opt.auto_launch = false;

    probe_camp_paths(&g.opt);
    if (!lang_explicit && g.opt.game_dir[0]) {
        char lf[JA2C_MAX_PATH];
        ja2c_path_join(lf, sizeof(lf), g.opt.game_dir, ".ja2n-launch-lang");
        size_t llen = 0;
        char* ldata = ja2c_read_file(lf, &llen);
        if (ldata && ldata[0]) {
            const char* tr = ja2c_trim_inplace(ldata);
            if (tr[0]) snprintf(g.opt.lang, sizeof(g.opt.lang), "%s", tr);
        }
        free(ldata);
    }
    char err[512] = "";
    if (!g.opt.manifests_dir[0] || !ja2c_catalog_load(&g.cat, g.opt.manifests_dir, err, sizeof(err))) {
        fprintf(stderr, "ja2-campaign-gui: cannot load manifests (%s): %s\n", g.opt.manifests_dir, err);
        return 75;
    }

    ja2c_load_launcher_prefs(g.opt.game_dir, &g.prefs);
    if (g.prefs.classic_source[0]) { snprintf(g.base_classic_src, sizeof(g.base_classic_src), "%s", g.prefs.classic_source); g.base_classic_is_gog = g.prefs.classic_source_is_gog; }
    if (g.prefs.ub_source[0]) { snprintf(g.base_ub_src, sizeof(g.base_ub_src), "%s", g.prefs.ub_source); g.base_ub_is_gog = g.prefs.ub_source_is_gog; }
    if (!g.opt.mods_dir[0] && g.prefs.mods_dir[0]) snprintf(g.opt.mods_dir, sizeof(g.opt.mods_dir), "%s", g.prefs.mods_dir);
    if (!g.opt.engine_explicit) {
        snprintf(g.opt.engine_variant, sizeof(g.opt.engine_variant), "%s",
                 (g.prefs.last_engine[0] && strcmp(g.prefs.last_engine, "auto") != 0) ? g.prefs.last_engine : "plus-ai");
    }
    if (g.opt.display_mode[0] &&
        (strcmp(g.opt.display_mode, "linear") == 0 || strcmp(g.opt.display_mode, "sharp") == 0 ||
         strcmp(g.opt.display_mode, "integer") == 0 || strcmp(g.opt.display_mode, "crt") == 0)) {
        set_display_mode(&g, g.opt.display_mode);
    }
    g.mtx = SDL_CreateMutex();
    if (!g.mtx) {
        fprintf(stderr, "ja2-campaign-gui: cannot create mutex\n");
        ja2c_catalog_free(&g.cat);
        return 75;
    }

    Ja2StrBuf csb;
    ja2c_sb_init(&csb);
    ja2c_sb_append(&csb, JA2C_DISCLAIMER);
    ja2c_sb_append(&csb, "\n\n");
    char* mc = ja2c_format_credits(&g.cat);
    if (mc) { ja2c_sb_append(&csb, mc); free(mc); }
    g.full_credits = csb.data;

    SDL_SetMainReady();
    refresh_campaigns(&g, true);

    bool open_selector = true;
    int rc = 0;
    if (g.opt.play_id[0]) {
        rc = ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, g.opt.play_id, &g.cat, g.opt.lang,
                                  g.opt.engine_variant, g.prefs.plus_ai_artillery, g.opt.ngplus_arg, false, g.opt.dry_run, err, sizeof(err));
        if (rc != 0 && err[0]) fprintf(stderr, "ja2-campaign-gui: %s\n", err);
        open_selector = false;
    } else if (g.opt.auto_launch && g.prefs.first_run_done && !g.opt.select_only && !g.opt.select_handoff && !g.opt.screenshot[0]) {
        const char* cid = resolve_auto_campaign(&g);
        if (cid) {
            char handoff_before[65] = "", handoff_after[65] = "";
            get_handoff_sig(g.opt.game_dir, handoff_before);
            rc = ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, cid, &g.cat, g.opt.lang,
                                      g.opt.engine_variant, g.prefs.plus_ai_artillery, g.opt.ngplus_arg, false, g.opt.dry_run, err, sizeof(err));
            if (rc == 0) {
                if (g.opt.dry_run) {
                    open_selector = false;
                } else {
                    get_handoff_sig(g.opt.game_dir, handoff_after);
                    ja2c_load_launcher_prefs(g.opt.game_dir, &g.prefs);
                    if (handoff_after[0] && strcmp(handoff_before, handoff_after) != 0) {
                        refresh_campaigns(&g, true);
                        select_handoff_carryover(&g);
                    } else {
                        open_selector = false;
                    }
                }
            } else if (g.opt.dry_run) {
                if (err[0]) fprintf(stderr, "ja2-campaign-gui: %s\n", err);
                open_selector = false;
            } else {
                snprintf(g.mod_status, sizeof(g.mod_status), "%.255s", err[0] ? err : "Auto-launch failed");
            }
        } else if (g.opt.dry_run) {
            fprintf(stderr, "ja2-campaign-gui: no playable campaign found for auto-launch\n");
            rc = 1;
            open_selector = false;
        }
    }

    if (open_selector) {
        for (;;) {
            char chosen_id[64] = "", chosen_ngp[JA2C_MAX_PATH] = "";
            GuiAction act = show_selector(&g, chosen_id, sizeof(chosen_id), chosen_ngp, sizeof(chosen_ngp));
            if (act == ACT_QUIT || !chosen_id[0]) break;
            if (act == ACT_REMAP) {
                err[0] = '\0';
                ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, chosen_id, &g.cat, g.opt.lang,
                                     g.opt.engine_variant, g.prefs.plus_ai_artillery, "", true, g.opt.dry_run, err, sizeof(err));
                ja2c_load_launcher_prefs(g.opt.game_dir, &g.prefs);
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
            char handoff_before[65] = "", handoff_after[65] = "";
            get_handoff_sig(g.opt.game_dir, handoff_before);
            err[0] = '\0';
            rc = ja2c_launch_campaign(g.opt.game_dir, g.opt.bin_dir, chosen_id, &g.cat, g.opt.lang,
                                      g.opt.engine_variant, g.prefs.plus_ai_artillery, chosen_ngp, false, g.opt.dry_run, err, sizeof(err));
            if (rc != 0) {
                if (err[0]) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "JA2 Launch Error", err, NULL);
                break;
            }
            if (g.opt.dry_run) break;
            ja2c_load_launcher_prefs(g.opt.game_dir, &g.prefs);
            get_handoff_sig(g.opt.game_dir, handoff_after);
            if (handoff_after[0] && strcmp(handoff_before, handoff_after) != 0) {
                refresh_campaigns(&g, true);
                select_handoff_carryover(&g);
                continue;
            }
            if (g.opt.auto_launch) break;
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
