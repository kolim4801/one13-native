#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif

#ifndef SDL_MAIN_HANDLED
#define SDL_MAIN_HANDLED
#endif
#include <SDL.h>

#include "ja2c_install.h"
#include "ja2c_ui.h"
#include "ja2c_zip.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.7.0"
#endif

#define SETUP_W 860
#define SETUP_H 560

typedef struct {
    Ja2InstallOpts opts;
    Ja2Catalog cat;
    bool has_cat;
    bool offline_pack;
    bool offline_checking;
    Ja2SearchDirs probe_dirs;
    SDL_Thread* probe_thread;
    SDL_atomic_t probe_cancel;
    int step; /* 0: welcome, 1: sources, 2: options, 3: installing, 4: finish */
    int active_field; /* 0: classic, 1: ub, 2: prefix, -1: none */
    SDL_mutex* mtx;
    SDL_Thread* worker;
    bool worker_started;
    bool install_done;
    bool install_ok;
    int prog_pct;
    char prog_stage[256];
    char log_lines[10][128];
    int log_count;
    char err_msg[512];
    char finish_err[512];
    char* full_credits;
    Ja2CreditsModal credits;
    Ja2FileBrowser browser;
    bool quit_req;
} SetupGuiState;

static void push_log(SetupGuiState* st, const char* msg) {
    if (!st || !msg || !msg[0]) return;
    SDL_LockMutex(st->mtx);
    if (st->log_count < 10) {
        snprintf(st->log_lines[st->log_count++], 128, "%.127s", msg);
    } else {
        memmove(st->log_lines[0], st->log_lines[1], 9 * sizeof(st->log_lines[0]));
        snprintf(st->log_lines[9], 128, "%.127s", msg);
    }
    SDL_UnlockMutex(st->mtx);
}

static void gui_log_cb(const char* msg, void* ud) { push_log((SetupGuiState*)ud, msg); }

static void gui_prog_cb(int pct, const char* stage, void* ud) {
    SetupGuiState* st = (SetupGuiState*)ud;
    if (!st) return;
    SDL_LockMutex(st->mtx);
    st->prog_pct = pct;
    if (stage && stage[0]) snprintf(st->prog_stage, sizeof(st->prog_stage), "%.255s", stage);
    SDL_UnlockMutex(st->mtx);
}

static bool has_bundled_engine(const Ja2InstallOpts* o) {
    char p[JA2C_MAX_PATH];
#if defined(_WIN32)
    ja2c_path_join(p, sizeof(p), o->bin_dir, "ja2-en.exe");
#else
    ja2c_path_join(p, sizeof(p), o->bin_dir, "ja2-en");
#endif
    return ja2c_file_exists(p);
}

static bool find_pkg_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)is_dir; (void)is_symlink; (void)size;
    if (strcmp(ja2c_basename(rel_path), "components.json") == 0) {
        char* pkg_root = (char*)ud;
        char* p = strstr(rel_path, "/installer/manifests/components.json");
        if (!p) p = strstr(rel_path, "/manifests/components.json");
        if (p) {
            size_t root_len = strlen(full_path) - strlen(rel_path) + (size_t)(p - rel_path);
            snprintf(pkg_root, JA2C_MAX_PATH, "%.*s", (int)root_len, full_path);
            return false;
        }
    }
    return true;
}

static bool fetch_online_payload_if_needed(SetupGuiState* st, char* err, size_t errsz) {
    if (has_bundled_engine(&st->opts)) return true;
    if (!st->opts.prefix[0]) {
        snprintf(err, errsz, "Missing install prefix");
        return false;
    }
    if (st->opts.offline_only) {
        snprintf(err, errsz, "Offline mode (--offline): bundled engine missing and network downloads disabled");
        return false;
    }
    const char* rel_base = getenv("JA2N_RELEASE_BASE_URL");
    if (!rel_base || !rel_base[0]) rel_base = "https://goodoldgames.dev/media";
    const char* fname = NULL;
#if defined(_WIN32)
    fname = "ja2-native-port-" JA2N_VERSION "-win64.zip";
#elif defined(__APPLE__)
    fname = "ja2-native-port-" JA2N_VERSION "-macos-arm64.tar.gz";
#elif defined(__aarch64__) || defined(_M_ARM64)
    fname = "ja2-native-port-" JA2N_VERSION "-linux-aarch64.tar.gz";
#else
    fname = "ja2-native-port-" JA2N_VERSION "-linux-x86_64.tar.gz";
#endif
    char url[JA2C_MAX_PATH], sha_url[JA2C_MAX_PATH + 16], dl_dir[JA2C_MAX_PATH];
    char arc_path[JA2C_MAX_PATH], sha_path[JA2C_MAX_PATH + 16], unpack_dir[JA2C_MAX_PATH];
    snprintf(url, sizeof(url), "%.900s/%.96s", rel_base, fname);
    snprintf(sha_url, sizeof(sha_url), "%s.sha256", url);
    ja2c_path_join(dl_dir, sizeof(dl_dir), st->opts.prefix, ".ja2n-online-pkg");
    ja2c_mkdir_p(dl_dir);
    ja2c_path_join(arc_path, sizeof(arc_path), dl_dir, fname);
    snprintf(sha_path, sizeof(sha_path), "%s.sha256", arc_path);

    gui_prog_cb(2, "Downloading release checksum (.sha256)...", st);
    push_log(st, "Fetching online release manifest (.sha256)...");
    if (!ja2c_download_verified(sha_url, sha_path, 0, NULL, NULL, NULL, err, errsz)) return false;

    size_t slen = 0;
    char* sraw = ja2c_read_file(sha_path, &slen);
    char expected_sha[65] = "";
    if (sraw) {
        char* trim = ja2c_trim_inplace(sraw);
        if (strlen(trim) >= 64) { memcpy(expected_sha, trim, 64); expected_sha[64] = '\0'; }
        free(sraw);
    }
    if (strlen(expected_sha) != 64) {
        snprintf(err, errsz, "Invalid online .sha256 checksum file");
        return false;
    }

    gui_prog_cb(4, "Downloading & SHA-256 verifying JA2 Native Port...", st);
    push_log(st, url);
    if (!ja2c_download_verified(url, arc_path, 0, expected_sha, NULL, NULL, err, errsz)) return false;

    ja2c_path_join(unpack_dir, sizeof(unpack_dir), dl_dir, "unpacked");
    ja2c_mkdir_p(unpack_dir);
    gui_prog_cb(6, "Unpacking verified release package...", st);
#if defined(_WIN32)
    Ja2ZipArchive za;
    memset(&za, 0, sizeof(za));
    if (!ja2c_zip_open(&za, arc_path, err, errsz)) return false;
    bool zok = true;
    for (size_t i = 0; i < za.count; ++i) {
        const Ja2ZipEntry* e = &za.entries[i];
        if (e->is_dir || e->is_symlink || !e->name[0]) continue;
        if (strchr(e->name, '\\')) continue;
        const char* rel = strchr(e->name, '/');
        rel = rel ? (rel + 1) : e->name;
        if (!rel[0] || strstr(rel, "..") || rel[0] == '/' || rel[0] == '\\' || strchr(rel, ':')) continue;
        char dst[JA2C_MAX_PATH], par[JA2C_MAX_PATH];
        ja2c_path_join(dst, sizeof(dst), unpack_dir, rel);
        ja2c_parent_dir(par, sizeof(par), dst);
        ja2c_mkdir_p(par);
        uint8_t* buf = NULL;
        if (!ja2c_zip_read_entry(&za, e, &buf, err, errsz)) { zok = false; break; }
        zok &= ja2c_write_file_atomic(dst, buf, (size_t)e->uncomp_size);
        free(buf);
        if (!zok) break;
    }
    ja2c_zip_close(&za);
    if (!zok) {
        if (!err[0]) snprintf(err, errsz, "Failed unpacking verified release zip");
        return false;
    }
#else
    int ec = 1;
    const char* argv[] = {"sh", "-c", "tmp=\"$2/.ja2n-pkg.tar\"; rm -f \"$tmp\"; gzip -dc \"$1\" > \"$tmp\" && tar -xf \"$tmp\" -C \"$2\"; rc=$?; rm -f \"$tmp\"; exit $rc", "sh", arc_path, unpack_dir, NULL};
    if (ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec) != 0 || ec != 0) {
        snprintf(err, errsz, "Failed extracting release tarball");
        return false;
    }
#endif
    st->opts.pkg_root[0] = '\0';
    char check_path[JA2C_MAX_PATH];
    ja2c_path_join(check_path, sizeof(check_path), unpack_dir, "installer/manifests/components.json");
    if (ja2c_file_exists(check_path)) {
        snprintf(st->opts.pkg_root, sizeof(st->opts.pkg_root), "%s", unpack_dir);
    } else {
        ja2c_walk_dir(unpack_dir, find_pkg_cb, st->opts.pkg_root);
        if (!st->opts.pkg_root[0]) snprintf(st->opts.pkg_root, sizeof(st->opts.pkg_root), "%s", unpack_dir);
    }
    ja2c_path_join(st->opts.bin_dir, sizeof(st->opts.bin_dir), st->opts.pkg_root, "bin");
    ja2c_path_join(st->opts.manifests_dir, sizeof(st->opts.manifests_dir), st->opts.pkg_root, "installer/manifests");
    if (!ja2c_is_dir(st->opts.manifests_dir)) ja2c_path_join(st->opts.manifests_dir, sizeof(st->opts.manifests_dir), st->opts.pkg_root, "manifests");
    ja2c_path_join(st->opts.lang_manifests_dir, sizeof(st->opts.lang_manifests_dir), st->opts.pkg_root, "manifests/lang");
    if (!ja2c_is_dir(st->opts.lang_manifests_dir)) ja2c_path_join(st->opts.lang_manifests_dir, sizeof(st->opts.lang_manifests_dir), st->opts.pkg_root, "installer/manifests/lang");
    ja2c_path_join(st->opts.preset_path, sizeof(st->opts.preset_path), st->opts.pkg_root, "installer/preset/default.ini-patch");
    if (!ja2c_file_exists(st->opts.preset_path)) ja2c_path_join(st->opts.preset_path, sizeof(st->opts.preset_path), st->opts.pkg_root, "preset/default.ini-patch");
    return true;
}

static void cleanup_setup_temp_files(SetupGuiState* st) {
    char tmp[JA2C_MAX_PATH], game_path[JA2C_MAX_PATH];
    ja2c_path_join(tmp, sizeof(tmp), st->opts.prefix, ".ja2n-online-pkg"); ja2c_remove_tree(tmp);
    ja2c_path_join(tmp, sizeof(tmp), st->opts.prefix, ".ja2n-gog-tmp"); ja2c_remove_tree(tmp);
    ja2c_path_join(game_path, sizeof(game_path), st->opts.prefix, "game");
    ja2c_path_join(tmp, sizeof(tmp), game_path, ".ja2n-dl"); ja2c_remove_tree(tmp);
    ja2c_path_join(tmp, sizeof(tmp), game_path, ".ja2n-mods-cache"); ja2c_remove_tree(tmp);
    ja2c_path_join(tmp, sizeof(tmp), game_path, ".ja2n-ub-tmp"); ja2c_remove_tree(tmp);
    ja2c_path_join(tmp, sizeof(tmp), game_path, ".ja2n-classic-tmp"); ja2c_remove_tree(tmp);
}

static int install_thread_fn(void* data) {
    SetupGuiState* st = (SetupGuiState*)data;
    char err[512] = "";
    bool ok = fetch_online_payload_if_needed(st, err, sizeof(err));
    if (ok) ok = ja2c_run_install(&st->opts, err, sizeof(err));
    if (ok) {
        gui_log_cb("Cleaning up temporary installer files...", st);
        cleanup_setup_temp_files(st);
    }

    SDL_LockMutex(st->mtx);
    st->install_ok = ok;
    st->install_done = true;
    if (!ok) snprintf(st->err_msg, sizeof(st->err_msg), "%s", err[0] ? err : "Installation failed");
    SDL_UnlockMutex(st->mtx);
    return ok ? 0 : 1;
}

static void start_install_worker(SetupGuiState* st) {
    st->step = 3;
    st->install_done = false;
    st->install_ok = false;
    st->err_msg[0] = '\0';
    st->finish_err[0] = '\0';
    st->prog_pct = 1;
    snprintf(st->prog_stage, sizeof(st->prog_stage), "Starting installation...");
    st->log_count = 0;
    st->worker_started = true;
#if SDL_VERSION_ATLEAST(2, 0, 9)
    st->worker = SDL_CreateThreadWithStackSize(install_thread_fn, "ja2_install", 2 * 1024 * 1024, st);
#else
    st->worker = SDL_CreateThread(install_thread_fn, "ja2_install", st);
#endif
    if (!st->worker) {
        SDL_LockMutex(st->mtx);
        st->worker_started = false;
        st->install_ok = false;
        st->install_done = true;
        snprintf(st->err_msg, sizeof(st->err_msg), "Failed to start installer worker thread");
        SDL_UnlockMutex(st->mtx);
        st->step = 4;
    }
}

static void init_setup_state(SetupGuiState* st) {
    memset(st, 0, sizeof(*st));
    ja2c_install_opts_default(&st->opts);
    st->opts.yes = true;
    st->opts.log_cb = gui_log_cb;
    st->opts.progress_cb = gui_prog_cb;
    st->opts.userdata = st;
    st->active_field = -1;
    st->mtx = SDL_CreateMutex();

    Ja2DetectedSources det;
    ja2c_auto_detect_sources(&det);
    if (det.classic_count > 0) snprintf(st->opts.original, sizeof(st->opts.original), "%s", det.classic_paths[0]);
    else if (det.gog_count > 0) snprintf(st->opts.gog_installer, sizeof(st->opts.gog_installer), "%s", det.gog_installers[0]);
    
    if (det.ub_count > 0) snprintf(st->opts.ub_original, sizeof(st->opts.ub_original), "%s", det.ub_paths[0]);
    else if (det.ub_gog_count > 0) snprintf(st->opts.ub_gog_installer, sizeof(st->opts.ub_gog_installer), "%s", det.ub_gog_installers[0]);

    if (st->opts.manifests_dir[0]) {
        char err[256] = "";
        st->has_cat = ja2c_catalog_load(&st->cat, st->opts.manifests_dir, err, sizeof(err));
    }

    Ja2StrBuf csb;
    ja2c_sb_init(&csb);
    ja2c_sb_append(&csb, JA2C_DISCLAIMER);
    ja2c_sb_append(&csb, "\n\n");
    if (st->has_cat) {
        char* mc = ja2c_format_credits(&st->cat);
        if (mc) { ja2c_sb_append(&csb, mc); free(mc); }
    }
    st->full_credits = csb.data;
}

static int offline_probe_thread_fn(void* data) {
    SetupGuiState* st = (SetupGuiState*)data;
    bool all_ok = st && st->has_cat && st->cat.comp_count > 0;
    if (all_ok) {
        for (size_t i = 0; i < st->cat.comp_count; ++i) {
            if (SDL_AtomicGet(&st->probe_cancel)) {
                all_ok = false;
                break;
            }
            const Ja2Component* c = &st->cat.components[i];
            const char* arc = c->download_archive[0] ? c->download_archive : c->archive;
            uint64_t sz = c->download_archive[0] ? c->download_size : c->size;
            const char* sha = c->download_archive[0] ? c->download_sha256 : c->sha256;
            if (arc[0]) {
                char path[JA2C_MAX_PATH];
                if (!ja2c_find_local_mod(arc, &st->probe_dirs, sz, sha, path, sizeof(path))) {
                    all_ok = false;
                    break;
                }
            }
        }
    }
    SDL_LockMutex(st->mtx);
    st->offline_pack = all_ok;
    st->offline_checking = false;
    SDL_UnlockMutex(st->mtx);
    return 0;
}

static void render_step0(SDL_Renderer* r, SetupGuiState* st) {
    bool off_pack = false, off_chk = false;
    SDL_LockMutex(st->mtx);
    off_pack = st->offline_pack;
    off_chk = st->offline_checking;
    SDL_UnlockMutex(st->mtx);

    ja2ui_draw_text(r, 36, 74, "Welcome to JA2 Native Port (Pure C11 Edition)", 2, JA2UI_INK);
    const char* badge = off_pack
        ? "FULL OFFLINE PACK READY: All 26 Verified Mods (27 Campaigns + IoV) Included!"
        : (off_chk
            ? "VERIFYING LOCAL OFFLINE PACK (SHA-256)..."
            : "LIGHT INSTALLER: Downloads Verified Pin-Hashed Mods Over HTTPS GET On Demand");
    ja2ui_fill_rect(r, 36, 108, SETUP_W - 72, 28, off_pack ? (SDL_Color){34, 66, 44, 255} : (SDL_Color){58, 50, 28, 255});
    ja2ui_draw_rect(r, 36, 108, SETUP_W - 72, 28, off_pack ? JA2UI_GREEN : JA2UI_GOLD);
    ja2ui_draw_text_clip(r, 48, 118, badge, 1, JA2UI_INK, 84);

    ja2ui_fill_rect(r, 36, 150, SETUP_W - 72, 310, JA2UI_CARD);
    ja2ui_draw_rect(r, 36, 150, SETUP_W - 72, 310, JA2UI_DIM);
    ja2ui_draw_text(r, 48, 164, "License & Non-Commercial Notice (SFI-SCLA):", 1, JA2UI_GOLD);
    const char* p = JA2C_DISCLAIMER;
    int y = 188;
    while (*p && y < 382) {
        const char* nl = strchr(p, '\n');
        size_t seg = nl ? (size_t)(nl - p) : strlen(p);
        size_t take = seg <= 82 ? seg : 82;
        if (take < seg) {
            size_t b = take;
            while (b > 20 && p[b] != ' ') b--;
            if (p[b] == ' ') take = b;
        }
        char ln[96];
        memcpy(ln, p, take); ln[take] = '\0';
        ja2ui_draw_text(r, 48, y, ln, 1, JA2UI_INK);
        y += 18;
        p += take;
        if (*p == '\n') p++;
        else while (*p == ' ') p++;
    }
    ja2ui_draw_text(r, 48, 392, "Includes 27 campaigns, Local Co-op, restored brothel opt-in & +AI Tactical.", 1, JA2UI_GREEN);
    ja2ui_draw_text(r, 48, 412, "Click 'View Credits' for full engine & all 25 mod author attributions.", 1, JA2UI_MUTED);
    ja2ui_draw_button(r, (SDL_Rect){36, 500, 140, 34}, "View Credits", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){606, 500, 100, 34}, "Cancel", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){716, 500, 108, 34}, "Next ->", true, true, false);
}

static void render_step1(SDL_Renderer* r, const SetupGuiState* st) {
    ja2ui_draw_text(r, 36, 74, "Select Your JA2 Copy & Destination", 2, JA2UI_INK);
    const char* src_val = st->opts.gog_installer[0] ? st->opts.gog_installer : st->opts.original;
    const char* ub_val = st->opts.ub_gog_installer[0] ? st->opts.ub_gog_installer : st->opts.ub_original;
    const char* labels[3] = {"JA2 Classic Folder or GOG Setup .exe:", "Unfinished Business Folder / .exe (Optional):", "Install Destination Folder:"};
    const char* vals[3] = {src_val, ub_val, st->opts.prefix};
    int ys[3] = {120, 224, 328};
    for (int i = 0; i < 3; ++i) {
        ja2ui_draw_text(r, 36, ys[i], labels[i], 1, JA2UI_GOLD);
        if (i == 0) {
            ja2ui_draw_text(r, 390, ys[0], src_val[0] ? "[SET]" : "[MISSING - Required]", 1, src_val[0] ? JA2UI_GREEN : JA2UI_RED);
        } else if (i == 1) {
            ja2ui_draw_text(r, 448, ys[1], ub_val[0] ? "[SET]" : "[NOT SET - UB Optional]", 1, ub_val[0] ? JA2UI_GREEN : JA2UI_GOLD);
            ja2ui_draw_button(r, (SDL_Rect){770, 220, 54, 20}, "Clear", false, true, false);
        } else if (i == 2) {
            ja2ui_draw_text(r, 390, ys[2], st->opts.prefix[0] ? "[SET]" : "[MISSING - Required]", 1, st->opts.prefix[0] ? JA2UI_GREEN : JA2UI_RED);
        }
        ja2ui_fill_rect(r, 36, ys[i] + 18, 560, 32, JA2UI_CARD);
        ja2ui_draw_rect(r, 36, ys[i] + 18, 560, 32, st->active_field == i ? JA2UI_GOLD : JA2UI_DIM);
        ja2ui_draw_text_clip(r, 46, ys[i] + 30, vals[i][0] ? vals[i] : "(not set)", 1, vals[i][0] ? JA2UI_INK : JA2UI_DIM, 60);
        if (i < 2) {
            ja2ui_draw_button(r, (SDL_Rect){606, ys[i] + 18, 104, 32}, "Folder", false, true, false);
            ja2ui_draw_button(r, (SDL_Rect){718, ys[i] + 18, 106, 32}, "GOG .exe", false, true, false);
        } else {
            ja2ui_draw_button(r, (SDL_Rect){606, ys[i] + 18, 218, 32}, "Browse Folder", false, true, false);
        }
    }
    ja2ui_draw_text(r, 36, 412, "Tip: Auto-detection found local Steam/GOG paths automatically when available.", 1, JA2UI_MUTED);
    ja2ui_draw_button(r, (SDL_Rect){36, 500, 140, 34}, "View Credits", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){496, 500, 100, 34}, "<- Back", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){606, 500, 100, 34}, "Cancel", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){716, 500, 108, 34}, "Next ->", true, src_val[0] != '\0' && st->opts.prefix[0] != '\0', false);
}

static void render_step2(SDL_Renderer* r, const SetupGuiState* st) {
    ja2ui_draw_text(r, 36, 74, "Language, Mods & Gameplay Options", 2, JA2UI_INK);
    ja2ui_draw_text(r, 36, 114, "Language:", 1, JA2UI_GOLD);
    static const char* const langs[6] = {"auto", "en", "de", "fr", "pl", "ru"};
    static const char* const lnames[6] = {"Auto", "EN", "DE", "FR", "PL", "RU"};
    for (int i = 0; i < 6; ++i) {
        bool act = strcmp(st->opts.lang, langs[i]) == 0;
        ja2ui_draw_button(r, (SDL_Rect){36 + i * 76, 132, 68, 28}, lnames[i], act, true, false);
    }

    ja2ui_draw_text(r, 36, 178, "Mod Pack:", 1, JA2UI_GOLD);
    static const char* const mmodes[3] = {"all", "ar14", "base"};
    static const char* const mnames[3] = {"All 27 Campaigns (25 Mods)", "Arulco Revisited 1.4", "Base v1.13"};
    int mx[3] = {36, 316, 566}, mw[3] = {270, 240, 160};
    for (int i = 0; i < 3; ++i) {
        bool act = strcmp(st->opts.mod_mode, mmodes[i]) == 0;
        ja2ui_draw_button(r, (SDL_Rect){mx[i], 196, mw[i], 30}, mnames[i], act, true, false);
    }

    ja2ui_draw_checkbox(r, 36, 250, "Enable Local Co-op (up to 6 controllers / IMP mercs)", st->opts.coop);
    ja2ui_draw_checkbox(r, 36, 282, "Keep Original JA2 Title Screens (--original-title)", st->opts.original_title);
    ja2ui_draw_checkbox(r, 36, 314, "Create Desktop & Start Menu / Applications Shortcuts", !st->opts.no_shortcuts);
    ja2ui_draw_checkbox(r, 36, 346, "Offline Mode Only (refuse HTTP downloads)", st->opts.offline_only);
    ja2ui_draw_checkbox(r, 36, 378, "Uncensored German San Mona Brothel Scene (Adults 18+ opt-in)", st->opts.adult_content);

    ja2ui_draw_button(r, (SDL_Rect){36, 500, 140, 34}, "View Credits", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){496, 500, 100, 34}, "<- Back", false, true, false);
    ja2ui_draw_button(r, (SDL_Rect){700, 500, 124, 34}, "Install Now", true, true, false);
}

static void render_step3(SDL_Renderer* r, SetupGuiState* st) {
    SDL_LockMutex(st->mtx);
    int pct = st->prog_pct;
    char stage[256]; snprintf(stage, sizeof(stage), "%s", st->prog_stage);
    char logs[10][128]; int lc = st->log_count;
    for (int i = 0; i < lc; ++i) snprintf(logs[i], 128, "%s", st->log_lines[i]);
    SDL_UnlockMutex(st->mtx);

    ja2ui_draw_text(r, 36, 74, "Installing Jagged Alliance 2 Native Port...", 2, JA2UI_GOLD);
    ja2ui_draw_text_clip(r, 36, 114, stage, 1, JA2UI_INK, 86);
    ja2ui_draw_progress_bar(r, 36, 140, SETUP_W - 72, 26, pct);
    ja2ui_fill_rect(r, 36, 184, SETUP_W - 72, 270, JA2UI_CARD);
    ja2ui_draw_rect(r, 36, 184, SETUP_W - 72, 270, JA2UI_DIM);
    for (int i = 0; i < lc; ++i) {
        ja2ui_draw_text_clip(r, 48, 200 + i * 24, logs[i], 1, JA2UI_MUTED, 84);
    }
}

static void render_step4(SDL_Renderer* r, const SetupGuiState* st) {
    if (st->install_ok) {
        ja2ui_draw_text(r, 36, 74, "Installation Complete!", 2, JA2UI_GREEN);
        ja2ui_fill_rect(r, 36, 120, SETUP_W - 72, 220, JA2UI_CARD);
        ja2ui_draw_rect(r, 36, 120, SETUP_W - 72, 220, JA2UI_GREEN);
        ja2ui_draw_text(r, 52, 144, "Installed Prefix:", 1, JA2UI_GOLD);
        ja2ui_draw_text_clip(r, 52, 166, st->opts.prefix, 1, JA2UI_INK, 82);
        ja2ui_draw_text(r, 52, 206, "Click 'Finish & Launch' to open the Campaign Launcher GUI.", 1, JA2UI_INK);
        if (st->finish_err[0]) {
            ja2ui_draw_text_clip(r, 52, 260, st->finish_err, 1, JA2UI_RED, 82);
        }
        ja2ui_draw_button(r, (SDL_Rect){36, 500, 140, 34}, "View Credits", false, true, false);
        ja2ui_draw_button(r, (SDL_Rect){520, 500, 100, 34}, "Close", false, true, false);
        ja2ui_draw_button(r, (SDL_Rect){630, 500, 194, 34}, "Finish & Launch", true, true, false);
    } else {
        ja2ui_draw_text(r, 36, 74, "Installation Failed", 2, JA2UI_RED);
        ja2ui_fill_rect(r, 36, 120, SETUP_W - 72, 220, JA2UI_CARD);
        ja2ui_draw_rect(r, 36, 120, SETUP_W - 72, 220, JA2UI_RED);
        ja2ui_draw_text_clip(r, 52, 150, st->err_msg[0] ? st->err_msg : "Unknown error", 1, JA2UI_INK, 82);
        ja2ui_draw_button(r, (SDL_Rect){36, 500, 140, 34}, "View Credits", false, true, false);
        ja2ui_draw_button(r, (SDL_Rect){580, 500, 120, 34}, "<- Back", false, true, false);
        ja2ui_draw_button(r, (SDL_Rect){710, 500, 114, 34}, "Close", true, true, false);
    }
}

static void handle_text_input(SetupGuiState* st, const char* txt) {
    if (!txt || !txt[0]) return;
    char* dst = NULL; size_t dsz = 0;
    if (st->active_field == 0) {
        if (st->opts.gog_installer[0]) { dst = st->opts.gog_installer; dsz = sizeof(st->opts.gog_installer); }
        else { dst = st->opts.original; dsz = sizeof(st->opts.original); }
    } else if (st->active_field == 1) {
        if (st->opts.ub_gog_installer[0]) { dst = st->opts.ub_gog_installer; dsz = sizeof(st->opts.ub_gog_installer); }
        else { dst = st->opts.ub_original; dsz = sizeof(st->opts.ub_original); }
    } else if (st->active_field == 2) { dst = st->opts.prefix; dsz = sizeof(st->opts.prefix); }
    if (!dst) return;
    size_t cur = strlen(dst), add = strlen(txt);
    if (cur + add < dsz) snprintf(dst + cur, dsz - cur, "%s", txt);
}

static void open_dir_or_parent_browser(Ja2FileBrowser* b, const char* path, bool pick_dir, int target_field) {
    char seed[JA2C_MAX_PATH] = "";
    if (path && path[0]) {
        if (ja2c_is_dir(path)) snprintf(seed, sizeof(seed), "%s", path);
        else {
            ja2c_parent_dir(seed, sizeof(seed), path);
            if (!ja2c_is_dir(seed)) seed[0] = '\0';
        }
    }
    ja2ui_browser_open(b, seed, pick_dir, target_field);
}

static void handle_backspace(SetupGuiState* st) {
    char* dst = NULL;
    if (st->active_field == 0) dst = st->opts.gog_installer[0] ? st->opts.gog_installer : st->opts.original;
    else if (st->active_field == 1) dst = st->opts.ub_gog_installer[0] ? st->opts.ub_gog_installer : st->opts.ub_original;
    else if (st->active_field == 2) dst = st->opts.prefix;
    if (dst) { size_t n = strlen(dst); if (n > 0) dst[n - 1] = '\0'; }
}

static void normalize_step1_pair(char* orig_buf, size_t orig_sz, char* gog_buf, size_t gog_sz) {
    size_t lo = strlen(orig_buf);
    if (lo >= 4 && ja2c_strcasecmp(orig_buf + lo - 4, ".exe") == 0 && !ja2c_is_dir(orig_buf)) {
        snprintf(gog_buf, gog_sz, "%s", orig_buf);
        orig_buf[0] = '\0';
    } else if (gog_buf[0]) {
        size_t lg = strlen(gog_buf);
        if (!(lg >= 4 && ja2c_strcasecmp(gog_buf + lg - 4, ".exe") == 0 && !ja2c_is_dir(gog_buf))) {
            snprintf(orig_buf, orig_sz, "%s", gog_buf);
            gog_buf[0] = '\0';
        }
    }
}

static void normalize_step1_paths(SetupGuiState* st) {
    normalize_step1_pair(st->opts.original, sizeof(st->opts.original), st->opts.gog_installer, sizeof(st->opts.gog_installer));
    normalize_step1_pair(st->opts.ub_original, sizeof(st->opts.ub_original), st->opts.ub_gog_installer, sizeof(st->opts.ub_gog_installer));
}

static void handle_click(SetupGuiState* st, int mx, int my) {
    if (st->step != 3 && ja2ui_hit_box(mx, my, 36, 500, 140, 34)) {
        ja2ui_credits_open(&st->credits, "Credits & License", st->full_credits ? st->full_credits : JA2C_DISCLAIMER);
        return;
    }
    if (st->step == 0) {
        if (ja2ui_hit_box(mx, my, 606, 500, 100, 34)) st->quit_req = true;
        else if (ja2ui_hit_box(mx, my, 716, 500, 108, 34)) st->step = 1;
    } else if (st->step == 1) {
        st->active_field = -1;
        int ys[3] = {120, 224, 328};
        for (int i = 0; i < 3; ++i) {
            if (ja2ui_hit_box(mx, my, 36, ys[i] + 18, 560, 32)) st->active_field = i;
        }
        if (ja2ui_hit_box(mx, my, 770, 220, 54, 20)) {
            st->opts.ub_original[0] = '\0';
            st->opts.ub_gog_installer[0] = '\0';
        }
        else if (ja2ui_hit_box(mx, my, 606, ys[0] + 18, 104, 32)) open_dir_or_parent_browser(&st->browser, st->opts.original, true, 0);
        else if (ja2ui_hit_box(mx, my, 718, ys[0] + 18, 106, 32)) open_dir_or_parent_browser(&st->browser, st->opts.gog_installer, false, 1);
        else if (ja2ui_hit_box(mx, my, 606, ys[1] + 18, 104, 32)) open_dir_or_parent_browser(&st->browser, st->opts.ub_original, true, 2);
        else if (ja2ui_hit_box(mx, my, 718, ys[1] + 18, 106, 32)) open_dir_or_parent_browser(&st->browser, st->opts.ub_gog_installer, false, 3);
        else if (ja2ui_hit_box(mx, my, 606, ys[2] + 18, 218, 32)) open_dir_or_parent_browser(&st->browser, st->opts.prefix, true, 4);
        else if (ja2ui_hit_box(mx, my, 496, 500, 100, 34)) st->step = 0;
        else if (ja2ui_hit_box(mx, my, 606, 500, 100, 34)) st->quit_req = true;
        else if (ja2ui_hit_box(mx, my, 716, 500, 108, 34)) {
            normalize_step1_paths(st);
            if ((st->opts.original[0] || st->opts.gog_installer[0]) && st->opts.prefix[0]) {
                st->step = 2;
            }
        }
    } else if (st->step == 2) {
        static const char* const langs[6] = {"auto", "en", "de", "fr", "pl", "ru"};
        for (int i = 0; i < 6; ++i) {
            if (ja2ui_hit_box(mx, my, 36 + i * 76, 132, 68, 28)) snprintf(st->opts.lang, sizeof(st->opts.lang), "%s", langs[i]);
        }
        static const char* const mmodes[3] = {"all", "ar14", "base"};
        int mxs[3] = {36, 316, 566}, mws[3] = {270, 240, 160};
        for (int i = 0; i < 3; ++i) {
            if (ja2ui_hit_box(mx, my, mxs[i], 196, mws[i], 30)) snprintf(st->opts.mod_mode, sizeof(st->opts.mod_mode), "%s", mmodes[i]);
        }
        if (ja2ui_hit_box(mx, my, 36, 248, 560, 24)) st->opts.coop = !st->opts.coop;
        else if (ja2ui_hit_box(mx, my, 36, 280, 560, 24)) st->opts.original_title = !st->opts.original_title;
        else if (ja2ui_hit_box(mx, my, 36, 312, 560, 24)) st->opts.no_shortcuts = !st->opts.no_shortcuts;
        else if (ja2ui_hit_box(mx, my, 36, 344, 560, 24)) st->opts.offline_only = !st->opts.offline_only;
        else if (ja2ui_hit_box(mx, my, 36, 376, 560, 24)) st->opts.adult_content = !st->opts.adult_content;
        else if (ja2ui_hit_box(mx, my, 496, 500, 100, 34)) st->step = 1;
        else if (ja2ui_hit_box(mx, my, 700, 500, 124, 34)) start_install_worker(st);
    } else if (st->step == 4) {
        if (st->install_ok) {
            if (ja2ui_hit_box(mx, my, 520, 500, 100, 34)) st->quit_req = true;
            else if (ja2ui_hit_box(mx, my, 630, 500, 194, 34)) {
                char lerr[256] = "";
                if (ja2c_launch_installed_prefix(st->opts.prefix, lerr, sizeof(lerr))) {
                    st->quit_req = true;
                } else {
                    snprintf(st->finish_err, sizeof(st->finish_err), "%s", lerr[0] ? lerr : "Failed launching game");
                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "JA2 Native Port", st->finish_err, NULL);
                }
            }
        } else {
            if (ja2ui_hit_box(mx, my, 580, 500, 120, 34)) st->step = 2;
            else if (ja2ui_hit_box(mx, my, 710, 500, 114, 34)) st->quit_req = true;
        }
    }
}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--version") == 0) { printf("ja2-setup-gui %s\n", JA2N_VERSION); return 0; }
        if (strcmp(argv[i], "--help") == 0) {
            printf("ja2-setup-gui %s [--pkg-dir DIR] [--mods-dir DIR] [--offline] [--auto-install] "
                   "[--force] [--no-shortcuts] [--original DIR] [--gog-installer EXE] [--ub-original DIR] "
                   "[--ub-gog-installer EXE] [--prefix DIR] [--lang CODE] [--all-mods|--ar|--base-only] "
                   "[--screenshot FILE] [--exit-after-ms MS]\n",
                   JA2N_VERSION);
            return 0;
        }
        if (strcmp(argv[i], "--pkg-dir") == 0 && i + 1 < argc) {
#if !defined(_WIN32)
            setenv("JA2_PKG_DIR", argv[++i], 1);
#else
            char ev[JA2C_MAX_PATH + 32]; snprintf(ev, sizeof(ev), "JA2_PKG_DIR=%s", argv[++i]); _putenv(ev);
#endif
        }
    }

    SDL_SetMainReady();
    SetupGuiState st;
    init_setup_state(&st);

    bool auto_install = false;
    char screenshot[JA2C_MAX_PATH] = "";
    Uint32 exit_ms = 0;

    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (strcmp(a, "--pkg-dir") == 0 && i + 1 < argc) { i++; continue; }
        if (strcmp(a, "--offline") == 0) st.opts.offline_only = true;
        else if (strcmp(a, "--auto-install") == 0) auto_install = true;
        else if (strcmp(a, "--force") == 0) st.opts.force = true;
        else if (strcmp(a, "--no-shortcuts") == 0) st.opts.no_shortcuts = true;
        else if (strcmp(a, "--all-mods") == 0) snprintf(st.opts.mod_mode, sizeof(st.opts.mod_mode), "all");
        else if (strcmp(a, "--ar") == 0) snprintf(st.opts.mod_mode, sizeof(st.opts.mod_mode), "ar14");
        else if (strcmp(a, "--base-only") == 0) snprintf(st.opts.mod_mode, sizeof(st.opts.mod_mode), "base");
        else if (i + 1 < argc) {
            const char* v = argv[++i];
            if (strcmp(a, "--mods-dir") == 0) snprintf(st.opts.mods_dir, sizeof(st.opts.mods_dir), "%s", v);
            else if (strcmp(a, "--original") == 0) { snprintf(st.opts.original, sizeof(st.opts.original), "%s", v); st.opts.gog_installer[0] = '\0'; }
            else if (strcmp(a, "--gog-installer") == 0) { snprintf(st.opts.gog_installer, sizeof(st.opts.gog_installer), "%s", v); st.opts.original[0] = '\0'; }
            else if (strcmp(a, "--ub-original") == 0) { snprintf(st.opts.ub_original, sizeof(st.opts.ub_original), "%s", v); st.opts.ub_gog_installer[0] = '\0'; }
            else if (strcmp(a, "--ub-gog-installer") == 0) { snprintf(st.opts.ub_gog_installer, sizeof(st.opts.ub_gog_installer), "%s", v); st.opts.ub_original[0] = '\0'; }
            else if (strcmp(a, "--prefix") == 0) snprintf(st.opts.prefix, sizeof(st.opts.prefix), "%s", v);
            else if (strcmp(a, "--lang") == 0) snprintf(st.opts.lang, sizeof(st.opts.lang), "%s", v);
            else if (strcmp(a, "--screenshot") == 0) snprintf(screenshot, sizeof(screenshot), "%s", v);
            else if (strcmp(a, "--exit-after-ms") == 0) exit_ms = (Uint32)strtoul(v, NULL, 10);
        }
    }

    if (auto_install) {
        char err[512] = "";
        bool ok = fetch_online_payload_if_needed(&st, err, sizeof(err));
        if (ok) ok = ja2c_run_install(&st.opts, err, sizeof(err));
        if (ok) cleanup_setup_temp_files(&st);
        else fprintf(stderr, "ja2-setup-gui: %s\n", err[0] ? err : "auto-install failed");
        free(st.full_credits);
        if (st.has_cat) ja2c_catalog_free(&st.cat);
        SDL_DestroyMutex(st.mtx);
        return ok ? 0 : 1;
    }

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window* win = SDL_CreateWindow("JA2 Native Port Setup v" JA2N_VERSION,
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SETUP_W, SETUP_H, SDL_WINDOW_SHOWN);
    SDL_Renderer* ren = win ? SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC) : NULL;
    if (!ren && win) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!win || !ren) {
        SDL_AtomicSet(&st.probe_cancel, 1);
        if (st.probe_thread) { SDL_WaitThread(st.probe_thread, NULL); st.probe_thread = NULL; }
        if (ren) SDL_DestroyRenderer(ren);
        if (win) SDL_DestroyWindow(win);
        SDL_Quit();
        free(st.full_credits);
        if (st.has_cat) ja2c_catalog_free(&st.cat);
        SDL_DestroyMutex(st.mtx);
        return 1;
    }

    if (st.has_cat && st.cat.comp_count > 0) {
        ja2c_default_mod_search_dirs(&st.probe_dirs, st.opts.mods_dir, st.opts.pkg_root, st.opts.prefix);
        st.offline_checking = true;
        SDL_AtomicSet(&st.probe_cancel, 0);
#if SDL_VERSION_ATLEAST(2, 0, 9)
        st.probe_thread = SDL_CreateThreadWithStackSize(offline_probe_thread_fn, "ja2_probe", 2 * 1024 * 1024, &st);
#else
        st.probe_thread = SDL_CreateThread(offline_probe_thread_fn, "ja2_probe", &st);
#endif
        if (!st.probe_thread) st.offline_checking = false;
    }

    SDL_StartTextInput();
    Uint32 t0 = SDL_GetTicks();
    bool shot_saved = false;

    while (!st.quit_req) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) { st.quit_req = true; break; }
            if (st.credits.active) { ja2ui_credits_event(&st.credits, &ev, SETUP_W, SETUP_H); continue; }
            if (st.browser.active) {
                if (!ja2ui_browser_event(&st.browser, &ev, SETUP_W, SETUP_H) && st.browser.confirmed) {
                    if (st.browser.target_field == 0) { snprintf(st.opts.original, sizeof(st.opts.original), "%s", st.browser.chosen); st.opts.gog_installer[0] = '\0'; }
                    else if (st.browser.target_field == 1) { snprintf(st.opts.gog_installer, sizeof(st.opts.gog_installer), "%s", st.browser.chosen); st.opts.original[0] = '\0'; }
                    else if (st.browser.target_field == 2) { snprintf(st.opts.ub_original, sizeof(st.opts.ub_original), "%s", st.browser.chosen); st.opts.ub_gog_installer[0] = '\0'; }
                    else if (st.browser.target_field == 3) { snprintf(st.opts.ub_gog_installer, sizeof(st.opts.ub_gog_installer), "%s", st.browser.chosen); st.opts.ub_original[0] = '\0'; }
                    else if (st.browser.target_field == 4) snprintf(st.opts.prefix, sizeof(st.opts.prefix), "%s", st.browser.chosen);
                }
                continue;
            }
            if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) handle_click(&st, ev.button.x, ev.button.y);
            else if (ev.type == SDL_TEXTINPUT && st.step == 1) handle_text_input(&st, ev.text.text);
            else if (ev.type == SDL_KEYDOWN) {
                SDL_Keycode k = ev.key.keysym.sym;
                if (k == SDLK_ESCAPE) {
                    if (st.step == 0 || st.step == 1 || st.step == 2 || st.step == 4) {
                        st.quit_req = true;
                    }
                } else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) {
                    if (st.step == 0) {
                        st.step = 1;
                    } else if (st.step == 1) {
                        normalize_step1_paths(&st);
                        if ((st.opts.original[0] || st.opts.gog_installer[0]) && st.opts.prefix[0]) {
                            st.step = 2;
                        }
                    } else if (st.step == 2) {
                        start_install_worker(&st);
                    }
                } else if (st.step == 1 && k == SDLK_BACKSPACE) {
                    handle_backspace(&st);
                }
            }
        }

        bool done_now = false;
        SDL_LockMutex(st.mtx);
        done_now = st.install_done;
        SDL_UnlockMutex(st.mtx);
        if (st.worker_started && done_now) {
            if (st.worker) { SDL_WaitThread(st.worker, NULL); st.worker = NULL; }
            st.worker_started = false;
            st.step = 4;
        }

        ja2ui_fill_rect(ren, 0, 0, SETUP_W, SETUP_H, JA2UI_BG);
        ja2ui_fill_rect(ren, 0, 0, SETUP_W, 54, JA2UI_CARD);
        ja2ui_draw_rect(ren, 0, 53, SETUP_W, 1, JA2UI_GOLD);
        ja2ui_draw_text(ren, 24, 18, "JAGGED ALLIANCE 2 NATIVE PORT SETUP v" JA2N_VERSION, 2, JA2UI_GOLD);

        if (st.step == 0) render_step0(ren, &st);
        else if (st.step == 1) render_step1(ren, &st);
        else if (st.step == 2) render_step2(ren, &st);
        else if (st.step == 3) render_step3(ren, &st);
        else render_step4(ren, &st);

        ja2ui_browser_render(ren, &st.browser, SETUP_W, SETUP_H);
        ja2ui_credits_render(ren, &st.credits, SETUP_W, SETUP_H);
        if (screenshot[0] && !shot_saved) {
            ja2ui_save_screenshot_bmp(ren, SETUP_W, SETUP_H, screenshot);
            shot_saved = true;
        }
        SDL_RenderPresent(ren);
        if (exit_ms > 0 && (SDL_GetTicks() - t0) >= exit_ms) break;
        SDL_Delay(16);
    }

    SDL_AtomicSet(&st.probe_cancel, 1);
    if (st.probe_thread) { SDL_WaitThread(st.probe_thread, NULL); st.probe_thread = NULL; }
    if (st.worker) { SDL_WaitThread(st.worker, NULL); st.worker = NULL; }
    ja2ui_browser_close(&st.browser);
    ja2ui_credits_close(&st.credits);
    free(st.full_credits);
    if (st.has_cat) ja2c_catalog_free(&st.cat);
    SDL_DestroyMutex(st.mtx);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
