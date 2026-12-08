#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#include "ja2c_core.h"
#include "ja2c_install.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#if defined(_WIN32)
#include <windows.h>
#include <direct.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#if defined(_WIN32)
static void list_entries(const char* dir, void (*cb)(const char* name, bool is_dir, void* ud), void* ud) {
    char search_path[JA2C_MAX_PATH];
    snprintf(search_path, sizeof(search_path), "%s\\*", dir);
    WIN32_FIND_DATA fd;
    HANDLE h = FindFirstFileA(search_path, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
        cb(fd.cFileName, (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0, ud);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}
#else
static void list_entries(const char* dir, void (*cb)(const char* name, bool is_dir, void* ud), void* ud) {
    DIR* d = opendir(dir);
    if (!d) return;
    struct dirent* ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        char sub[JA2C_MAX_PATH];
        ja2c_path_join(sub, sizeof(sub), dir, ent->d_name);
        cb(ent->d_name, ja2c_is_dir(sub), ud);
    }
    closedir(d);
}
#endif

void ja2c_install_opts_default(Ja2InstallOpts* opts) {
    memset(opts, 0, sizeof(Ja2InstallOpts));
    snprintf(opts->name, sizeof(opts->name), "ja2-native-port");
    snprintf(opts->lang, sizeof(opts->lang), "auto");
    snprintf(opts->mod_mode, sizeof(opts->mod_mode), "all");
    snprintf(opts->input, sizeof(opts->input), "pad,touch,mouse,keyboard");

    char home[JA2C_MAX_PATH];
    if (ja2c_home_dir(home, sizeof(home))) {
#if defined(_WIN32)
        ja2c_path_join(opts->prefix, sizeof(opts->prefix), "C:\\Games", "Jagged Alliance 2 Native Port");
        ja2c_path_join(opts->bindir, sizeof(opts->bindir), home, ".local\\bin");
        ja2c_path_join(opts->appdir, sizeof(opts->appdir), home, ".local\\share\\applications");
#else
        char xdg_data[JA2C_MAX_PATH];
        const char* xdg = getenv("XDG_DATA_HOME");
        if (xdg && xdg[0]) {
            snprintf(xdg_data, sizeof(xdg_data), "%s", xdg);
        } else {
            ja2c_path_join(xdg_data, sizeof(xdg_data), home, ".local/share");
        }
        ja2c_path_join(opts->prefix, sizeof(opts->prefix), xdg_data, "ja2-native-port");
        ja2c_path_join(opts->bindir, sizeof(opts->bindir), home, ".local/bin");
        ja2c_path_join(opts->appdir, sizeof(opts->appdir), xdg_data, "applications");
#endif
    }

    char exe_dir[JA2C_MAX_PATH] = "";
    ja2c_exe_dir(exe_dir, sizeof(exe_dir));
    const char* env_pkg = getenv("JA2_PKG_DIR");
    const char* probes[6] = { env_pkg, "..", "../Resources", "Resources", ".", "" };
    for (int i = 0; i < 6; i++) {
        if (!probes[i]) continue;
        if (i > 0 && !exe_dir[0]) break;
        char pkg[JA2C_MAX_PATH];
        if (i == 0) {
            if (!probes[0][0]) continue;
            snprintf(pkg, sizeof(pkg), "%s", probes[0]);
        } else {
            ja2c_path_join(pkg, sizeof(pkg), exe_dir, probes[i]);
        }
        char m1[JA2C_MAX_PATH], m2[JA2C_MAX_PATH], p1[JA2C_MAX_PATH];
        ja2c_path_join(m1, sizeof(m1), pkg, "installer/manifests/components.json");
        ja2c_path_join(m2, sizeof(m2), pkg, "manifests/components.json");
        ja2c_path_join(p1, sizeof(p1), pkg, "installer/preset/default.ini-patch");
        if (ja2c_file_exists(m1) || ja2c_file_exists(m2) || ja2c_file_exists(p1)) {
            snprintf(opts->pkg_root, sizeof(opts->pkg_root), "%s", pkg);
            char d[JA2C_MAX_PATH];
            ja2c_path_join(d, sizeof(d), pkg, "installer/manifests");
            if (!ja2c_is_dir(d)) ja2c_path_join(d, sizeof(d), pkg, "manifests");
            if (ja2c_is_dir(d)) snprintf(opts->manifests_dir, sizeof(opts->manifests_dir), "%s", d);

            ja2c_path_join(d, sizeof(d), pkg, "manifests/lang");
            if (!ja2c_is_dir(d)) ja2c_path_join(d, sizeof(d), pkg, "installer/manifests/lang");
            if (ja2c_is_dir(d)) snprintf(opts->lang_manifests_dir, sizeof(opts->lang_manifests_dir), "%s", d);

            ja2c_path_join(d, sizeof(d), pkg, "installer/preset/default.ini-patch");
            if (!ja2c_file_exists(d)) ja2c_path_join(d, sizeof(d), pkg, "preset/default.ini-patch");
            if (ja2c_file_exists(d)) snprintf(opts->preset_path, sizeof(opts->preset_path), "%s", d);

            ja2c_path_join(d, sizeof(d), pkg, "bin");
            if (ja2c_is_dir(d)) snprintf(opts->bin_dir, sizeof(opts->bin_dir), "%s", d);
            else if (exe_dir[0]) snprintf(opts->bin_dir, sizeof(opts->bin_dir), "%s", exe_dir);
            break;
        }
    }
}

static bool has_classic_slfs(const char* dir) {
    char tmp[JA2C_MAX_PATH];
    bool f1 = ja2c_ci_find(dir, "Data/Faces.slf", tmp, sizeof(tmp));
    bool f2 = ja2c_ci_find(dir, "Data/Data.slf", tmp, sizeof(tmp));
    bool f3 = ja2c_ci_find(dir, "Data/Tilesets.slf", tmp, sizeof(tmp));
    return f1 && (f2 || f3);
}

typedef struct { char path[JA2C_MAX_PATH]; int depth; bool is_wildfire_branch; } QItem;

typedef struct {
    QItem* queue;
    int* tail;
    const char* parent_path;
    bool is_wildfire_branch;
    int depth;
} FindDataRootCtx;

static void find_data_root_cb(const char* name, bool is_dir, void* ud) {
    FindDataRootCtx* ctx = (FindDataRootCtx*)ud;
    if (strncmp(name, "Data", 4) == 0) return;
    
    char sub[JA2C_MAX_PATH];
    ja2c_path_join(sub, sizeof(sub), ctx->parent_path, name);
    if (!is_dir || ja2c_is_symlink(sub)) return;
    
    if (*ctx->tail < 256) {
        snprintf(ctx->queue[*ctx->tail].path, JA2C_MAX_PATH, "%s", sub);
        ctx->queue[*ctx->tail].depth = ctx->depth + 1;
        ctx->queue[*ctx->tail].is_wildfire_branch = ctx->is_wildfire_branch;
        (*ctx->tail)++;
    }
}

bool ja2c_find_data_root(const char* top_dir, char* out_root, size_t outsz, bool* out_is_wildfire_dlc, char* err, size_t errsz) {
    if (!top_dir || !top_dir[0]) return false;
    *out_is_wildfire_dlc = false;
    
    QItem queue[256];
    int head = 0, tail = 0;
    bool saw_wf6 = false;
    
    snprintf(queue[tail].path, JA2C_MAX_PATH, "%s", top_dir);
    queue[tail].depth = 0;
    queue[tail].is_wildfire_branch = false;
    tail++;
    
    while (head < tail) {
        QItem cur = queue[head++];
        if (cur.depth >= 4) continue;
        
        char tmp[JA2C_MAX_PATH];
        bool is_wf = ja2c_ci_find(cur.path, "WF6.exe", tmp, sizeof(tmp));
        if (is_wf) {
            saw_wf6 = true;
            cur.is_wildfire_branch = true;
        } else if (has_classic_slfs(cur.path)) {
            snprintf(out_root, outsz, "%s", cur.path);
            if (cur.is_wildfire_branch || saw_wf6) {
                 *out_is_wildfire_dlc = true;
            }
            return true;
        }
        
        FindDataRootCtx ctx = { queue, &tail, cur.path, cur.is_wildfire_branch, cur.depth };
        list_entries(cur.path, find_data_root_cb, &ctx);
    }
    
    if (err && errsz > 0) {
        if (saw_wf6) snprintf(err, errsz, "Found Jagged Alliance 2: Wildfire without its Classic DLC. Install the bundled \"Jagged Alliance 2 Classic\" DLC or select its installer.");
        else snprintf(err, errsz, "No JA2 Data/*.slf folder found under %s", top_dir);
    }
    return false;
}

static bool is_ub(const char* path) {
    char tmp[JA2C_MAX_PATH];
    return ja2c_ci_find(path, "Data/MAPS.SLF", tmp, sizeof(tmp)) || ja2c_ci_find(path, "Data/TILESETS.SLF", tmp, sizeof(tmp));
}

static void check_detect_candidate(Ja2DetectedSources* out, const char* p) {
    if (ja2c_strcasestr(ja2c_basename(p), "unfinished")) {
        for (size_t i = 0; i < out->ub_count; i++) {
            if (strcmp(out->ub_paths[i], p) == 0) return;
        }
        if (out->ub_count < 8 && is_ub(p)) {
            snprintf(out->ub_paths[out->ub_count++], JA2C_MAX_PATH, "%s", p);
        }
    } else {
        char root[JA2C_MAX_PATH], err[256];
        bool is_wf = false;
        if (ja2c_find_data_root(p, root, sizeof(root), &is_wf, err, sizeof(err))) {
            for (size_t i = 0; i < out->classic_count; i++) {
                if (strcmp(out->classic_paths[i], root) == 0) return;
            }
            if (out->classic_count < 8) {
                snprintf(out->classic_paths[out->classic_count++], JA2C_MAX_PATH, "%s", root);
            }
        }
    }
}

typedef struct {
    Ja2DetectedSources* out;
    const char* parent;
    bool sub;
} DetectCtx;

static void auto_detect_cb(const char* name, bool is_dir, void* ud) {
    DetectCtx* ctx = (DetectCtx*)ud;
    if (name[0] == '.') return;
    
    char full[JA2C_MAX_PATH];
    ja2c_path_join(full, sizeof(full), ctx->parent, name);
    if (!is_dir) return;
    
    check_detect_candidate(ctx->out, full);
    
    if (!ctx->sub) {
        DetectCtx sub_ctx = { ctx->out, full, true };
        list_entries(full, auto_detect_cb, &sub_ctx);
    }
}

typedef struct {
    Ja2DetectedSources* out;
    const char* dir;
} DownloadCtx;

static void download_cb(const char* name, bool is_dir, void* ud) {
    DownloadCtx* ctx = (DownloadCtx*)ud;
    Ja2DetectedSources* out = ctx->out;
    if (out->gog_count >= 8) return;
    if (is_dir) return;
    
    if (ja2c_strncasecmp(name, "setup_jagged_alliance_2", 23) == 0) {
        if (ja2c_strcasestr(name, "wildfire") || ja2c_strcasestr(name, "unfinished")) return;
        
        size_t len = strlen(name);
        if (len < 4 || ja2c_strncasecmp(name + len - 4, ".exe", 4) != 0) return;
        
        char full[JA2C_MAX_PATH];
        ja2c_path_join(full, sizeof(full), ctx->dir, name);
        if (ja2c_file_exists(full)) {
            snprintf(out->gog_installers[out->gog_count++], JA2C_MAX_PATH, "%s", full);
        }
    }
}

void ja2c_auto_detect_sources(Ja2DetectedSources* out) {
    memset(out, 0, sizeof(Ja2DetectedSources));

    char home[JA2C_MAX_PATH];
    ja2c_home_dir(home, sizeof(home));

    char search_paths[16][JA2C_MAX_PATH];
    int sp_count = 0;

#if defined(_WIN32)
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\GOG Games");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\Games");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\Program Files (x86)\\GOG Galaxy\\Games");
#else
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "GOG Games");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "Games/GOG");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "JA2-original");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, ".local/share/Steam/steamapps/common");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "Library/Application Support/Steam/steamapps/common");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "/Applications");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "/opt/GOG Games");
#endif

    for (int i = 0; i < sp_count; i++) {
        check_detect_candidate(out, search_paths[i]);
        DetectCtx ctx = { out, search_paths[i], false };
        list_entries(search_paths[i], auto_detect_cb, &ctx);
    }

    char dl[JA2C_MAX_PATH];
    ja2c_path_join(dl, sizeof(dl), home, "Downloads");
    DownloadCtx dctx = { out, dl };
    list_entries(dl, download_cb, &dctx);
}
