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
    WIN32_FIND_DATAA fd;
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
    bool f4 = ja2c_ci_find(dir, "Data/Maps.slf", tmp, sizeof(tmp));
    return f1 && f4 && (f2 || f3);
}

static bool is_ub(const char* path);
static bool is_port_install_dir(const char* p);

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
    if (ja2c_strncasecmp(name, "Data", 4) == 0) return;
    
    char sub[JA2C_MAX_PATH];
    ja2c_path_join(sub, sizeof(sub), ctx->parent_path, name);
    if (!is_dir || ja2c_is_symlink(sub)) return;
    if (is_port_install_dir(sub)) return;
    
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
    
    QItem* queue = (QItem*)calloc(256, sizeof(QItem));
    if (!queue) return false;
    int head = 0, tail = 0;
    bool saw_wf6 = false;
    bool saw_ub = false;
    
    snprintf(queue[tail].path, JA2C_MAX_PATH, "%s", top_dir);
    queue[tail].depth = 0;
    queue[tail].is_wildfire_branch = false;
    tail++;
    
    while (head < tail) {
        QItem cur = queue[head++];
        if (is_port_install_dir(cur.path)) continue;
        if (cur.depth >= 4) continue;
        
        char tmp[JA2C_MAX_PATH];
        bool is_wf = ja2c_ci_find(cur.path, "WF6.exe", tmp, sizeof(tmp));
        if (is_wf) {
            saw_wf6 = true;
            cur.is_wildfire_branch = true;
        } else if (has_classic_slfs(cur.path)) {
            snprintf(out_root, outsz, "%s", cur.path);
            if (cur.is_wildfire_branch) {
                 *out_is_wildfire_dlc = true;
            }
            free(queue);
            return true;
        }
        
        if (is_ub(cur.path)) saw_ub = true;
        
        FindDataRootCtx ctx = { queue, &tail, cur.path, cur.is_wildfire_branch, cur.depth };
        list_entries(cur.path, find_data_root_cb, &ctx);
    }
    
    if (err && errsz > 0) {
        if (saw_wf6) snprintf(err, errsz, "Found Jagged Alliance 2: Wildfire without its Classic DLC. Install the bundled \"Jagged Alliance 2 Classic\" DLC or select its installer.");
        else if (saw_ub && !saw_wf6) snprintf(err, errsz, "Selected folder is Unfinished Business, not Classic JA2. Set Classic in Row 1 and UB in Row 2.");
        else snprintf(err, errsz, "No JA2 Data/*.slf folder found under %s", top_dir);
    }
    free(queue);
    return false;
}

static void push_unique(char arr[][JA2C_MAX_PATH], size_t* count, size_t max, const char* path) {
    if (*count >= max) return;
    for (size_t i = 0; i < *count; i++) {
        if (strcmp(arr[i], path) == 0) return;
    }
    snprintf(arr[(*count)++], JA2C_MAX_PATH, "%s", path);
}

static bool is_ub(const char* path) {
    char tmp[JA2C_MAX_PATH];
    return ja2c_ci_find(path, "Data/Campaigns/Unfinished Business/MAPS.SLF", tmp, sizeof(tmp)) ||
           ja2c_ci_find(path, "ja2ub.exe", tmp, sizeof(tmp)) ||
           ja2c_ci_find(path, "app/Data/Campaigns/Unfinished Business/MAPS.SLF", tmp, sizeof(tmp)) ||
           ja2c_ci_find(path, "app/ja2ub.exe", tmp, sizeof(tmp));
}

static bool is_port_install_dir(const char* p) {
    const char* markers[] = { ".ja2n-install.json", ".ja2n-installed-mods.json", ".ja2n-launcher.ini", ".ja2n-launch-lang" };
    for (int i = 0; i < 4; i++) {
        char path[JA2C_MAX_PATH];
        ja2c_path_join(path, sizeof(path), p, markers[i]);
        if (ja2c_file_exists(path)) return true;
        char parent[JA2C_MAX_PATH];
        ja2c_parent_dir(parent, sizeof(parent), p);
        ja2c_path_join(path, sizeof(path), parent, markers[i]);
        if (ja2c_file_exists(path)) return true;
    }
    char tmp[JA2C_MAX_PATH];
    if (ja2c_ci_find(p, "Data-PlusAI", tmp, sizeof(tmp))) return true;
    if (ja2c_ci_find(p, "bin/ja2-campaign-gui", tmp, sizeof(tmp))) return true;
    if (ja2c_ci_find(p, "ja2-campaign-gui", tmp, sizeof(tmp))) return true;
#ifdef _WIN32
    if (ja2c_ci_find(p, "bin/ja2-campaign-gui.exe", tmp, sizeof(tmp))) return true;
    if (ja2c_ci_find(p, "ja2-campaign-gui.exe", tmp, sizeof(tmp))) return true;
#endif
    return false;
}

static void check_detect_candidate(Ja2DetectedSources* out, const char* p) {
    if (is_port_install_dir(p)) return;
    if (is_ub(p)) {
        push_unique(out->ub_paths, &out->ub_count, 8, p);
        return;
    }
    char root[JA2C_MAX_PATH], err[256];
    bool is_wf = false;
    if (ja2c_find_data_root(p, root, sizeof(root), &is_wf, err, sizeof(err))) {
        if (!is_port_install_dir(root)) push_unique(out->classic_paths, &out->classic_count, 8, root);
    }
}

typedef struct {
    Ja2DetectedSources* out;
    const char* parent;
    bool sub;
} DetectCtx;

static void auto_detect_cb(const char* name, bool is_dir, void* ud) {
    if (name[0] == '.') return;
    DetectCtx* ctx = (DetectCtx*)ud;
    char full[JA2C_MAX_PATH];
    ja2c_path_join(full, sizeof(full), ctx->parent, name);

    if (is_dir) {
        check_detect_candidate(ctx->out, full);
        if (!ctx->sub) {
            DetectCtx sub_ctx = { ctx->out, full, true };
            list_entries(full, auto_detect_cb, &sub_ctx);
        }
    }
}

typedef struct {
    Ja2DetectedSources* out;
    const char* parent;
    int depth;
} GogDetectCtx;

static void gog_detect_cb(const char* name, bool is_dir, void* ud) {
    if (name[0] == '.') return;
    GogDetectCtx* ctx = (GogDetectCtx*)ud;
    char full[JA2C_MAX_PATH];
    ja2c_path_join(full, sizeof(full), ctx->parent, name);

    if (is_dir) {
        if (is_port_install_dir(full)) return;
        if (ctx->depth < 3) {
            GogDetectCtx sub_ctx = { ctx->out, full, ctx->depth + 1 };
            list_entries(full, gog_detect_cb, &sub_ctx);
        }
    } else {
        size_t len = strlen(name);
        if (len < 4 || ja2c_strcasecmp(name + len - 4, ".exe") != 0) return;
        
        bool is_classic = ja2c_strncasecmp(name, "setup_jagged_alliance_2", 23) == 0 &&
                          !ja2c_strcasestr(name, "wildfire") && !ja2c_strcasestr(name, "unfinished");
        
        bool is_ub_gog = ja2c_strncasecmp(name, "setup_", 6) == 0 &&
                         (ja2c_strcasestr(name, "ja2") || ja2c_strcasestr(name, "jagged_alliance")) &&
                         (ja2c_strcasestr(name, "unfinished_business") || ja2c_strcasestr(name, "unfinished")) &&
                         !ja2c_strcasestr(name, "wildfire");
                          
        if (is_classic) {
             push_unique(ctx->out->gog_installers, &ctx->out->gog_count, 8, full);
        } else if (is_ub_gog) {
             push_unique(ctx->out->ub_gog_installers, &ctx->out->ub_gog_count, 8, full);
        }
    }
}

void ja2c_auto_detect_sources(Ja2DetectedSources* out) {
    memset(out, 0, sizeof(Ja2DetectedSources));

    char home[JA2C_MAX_PATH];
    ja2c_home_dir(home, sizeof(home));

    char search_paths[20][JA2C_MAX_PATH];
    int sp_count = 0;

    // Search roots
#if defined(_WIN32)
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "%s\\Downloads", getenv("USERPROFILE") ? getenv("USERPROFILE") : "C:\\");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\GOG Games");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\Games");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\Program Files (x86)\\GOG Galaxy\\Games");
    snprintf(search_paths[sp_count++], JA2C_MAX_PATH, "C:\\Program Files (x86)\\Steam\\steamapps\\common");
#else
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "Downloads");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "Games/GOG/installers");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "Games/GOG");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "GOG Games");
    ja2c_path_join(search_paths[sp_count++], JA2C_MAX_PATH, home, "Games");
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
        
        bool is_gog_root = false;
        const char* p = search_paths[i];
#if defined(_WIN32)
        if (strstr(p, "Downloads") || strstr(p, "C:\\GOG Games") || strstr(p, "C:\\Games")) is_gog_root = true;
#else
        if (strstr(p, "Downloads") || strstr(p, "Games/GOG") || strstr(p, "GOG Games")) is_gog_root = true;
#endif
        if (is_gog_root) {
            GogDetectCtx gctx = { out, search_paths[i], 0 };
            list_entries(search_paths[i], gog_detect_cb, &gctx);
        }
    }
}
