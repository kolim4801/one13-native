#if defined(__linux__)
#define _GNU_SOURCE
#elif !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#include "ja2c_campaign.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool has_files_cb(const char* rel, const char* full, bool is_dir, bool is_sym, uint64_t sz, void* ud) {
    (void)rel; (void)sz;
    if (!is_dir && (!is_sym || ja2c_file_size(full) > 0)) { *(bool*)ud = true; return false; }
    return true;
}

static bool dir_has_files(const char* path) {
    if (!ja2c_is_dir(path)) return false;
    bool has = false;
    ja2c_walk_dir(path, has_files_cb, &has);
    return has;
}

static bool prune_mod_temp_dirs(const char* game_dir) {
    char t1[JA2C_MAX_PATH], t2[JA2C_MAX_PATH];
    ja2c_path_join(t1, sizeof(t1), game_dir, ".ja2n-dl");
    ja2c_path_join(t2, sizeof(t2), game_dir, ".ja2n-mods-cache");
    ja2c_remove_tree(t1);
    ja2c_remove_tree(t2);
    return true;
}

static bool is_component_installed(const Ja2Catalog* cat, const Ja2Component* comp, const char* game_dir) {
    bool all_present = true;
    int checked = 0;
    for (size_t i = 0; i < cat->camp_count; ++i) {
        if (strcmp(cat->campaigns[i].component_id, comp->id) == 0) {
            checked++;
            for (size_t l = 0; l < cat->campaigns[i].mod_layer_count; ++l) {
                char ldir[JA2C_MAX_PATH];
                if (!ja2c_ci_find(game_dir, cat->campaigns[i].mod_layers[l], ldir, sizeof(ldir)) || !dir_has_files(ldir)) all_present = false;
            }
        }
    }
    for (size_t l = 0; l < comp->layer_count; ++l) {
        if (ja2c_strncasecmp(comp->layers[l], "Data", 4) == 0) {
            checked++;
            char ldir[JA2C_MAX_PATH];
            if (!ja2c_ci_find(game_dir, comp->layers[l], ldir, sizeof(ldir)) || !dir_has_files(ldir)) all_present = false;
        }
    }
    return (checked > 0 && all_present);
}

static bool has_ai_dir(const char* game_dir) {
    char ai[JA2C_MAX_PATH];
    if (!ja2c_ci_find(game_dir, "Data-PlusAI", ai, sizeof(ai)) || !ja2c_is_dir(ai)) return false;
    bool ok = false;
    ja2c_walk_dir(ai, has_files_cb, &ok);
    return ok;
}

static bool atomic_non_overwrite_move(const char* src, const char* dst) {
#if defined(_WIN32)
    return MoveFileExA(src, dst, MOVEFILE_WRITE_THROUGH) != 0;
#elif defined(__APPLE__) || defined(__linux__)
#if defined(__linux__)
    if (renameat2(AT_FDCWD, src, AT_FDCWD, dst, RENAME_NOREPLACE) == 0) return true;
    int err = errno;
    if (err != ENOSYS && err != EINVAL && err != EXDEV) return false;
#elif defined(__APPLE__)
    if (renamex_np(src, dst, RENAME_EXCL) == 0) return true;
    int err = errno;
    if (err != EXDEV && err != ENOTSUP) return false;
#endif
    struct stat st;
    if (lstat(src, &st) != 0) return false;
    if (S_ISDIR(st.st_mode)) {
        errno = err;
        return false;
    }
    if (!S_ISREG(st.st_mode)) {
        errno = EINVAL;
        return false;
    }
    bool need_copy = (err == EXDEV);
    if (!need_copy) {
        if (link(src, dst) == 0) {
            unlink(src);
            return true;
        }
        if (errno == EEXIST) return false;
        if (errno == EPERM || errno == EXDEV || errno == ENOTSUP || errno == EACCES) {
            need_copy = true;
        }
    }
    if (need_copy) {
        int in_fd = open(src, O_RDONLY | O_CLOEXEC | O_NOFOLLOW);
        if (in_fd < 0) return false;
        int out_fd = open(dst, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0644);
        if (out_fd < 0) {
            int saved = errno;
            close(in_fd);
            errno = saved;
            return false;
        }
        unsigned char buf[16384];
        bool ok = true;
        for (;;) {
            ssize_t r = read(in_fd, buf, sizeof(buf));
            if (r < 0) {
                if (errno == EINTR) continue;
                ok = false;
                break;
            }
            if (r == 0) break;
            size_t off = 0;
            while (off < (size_t)r) {
                ssize_t w = write(out_fd, buf + off, (size_t)r - off);
                if (w < 0) {
                    if (errno == EINTR) continue;
                    ok = false;
                    break;
                }
                off += (size_t)w;
            }
            if (!ok) break;
        }
        int saved = errno;
        close(in_fd);
        if (close(out_fd) != 0 && ok) {
            saved = errno;
            ok = false;
        }
        if (!ok) {
            unlink(dst);
            errno = saved;
            return false;
        }
        unlink(src);
        return true;
    }
    return false;
#else
    (void)src;
    (void)dst;
    return false;
#endif
}

static const char AIMNAS_MARKER_FILE[] = ".aimnas-complete-v2";
static const char* const AIMNAS_ANCILLARY_FILES[] = {
    "Mod_Settings.Override",
    "TableData/Map/SamSites.xml",
    "TableData/Map/CreaturePlacements.xml",
};
static const char* const AIMNAS_SENTINEL_MAPS[] = {
    "E13_b1_a.dat",
    "P3_m.dat",
    "G16.dat",
    "I16.dat",
    "M7.dat",
    "J14_b1.dat",
};
static const struct {
    const char* name;
    const char* option;
} AIMNAS_PROC_RECIPES[] = {
    {"H13.dat", "--build-aimnas-h13"},
    {"H14.dat", "--build-aimnas-h14"},
    {"H15.dat", "--build-aimnas-h15"},
    {"I14.dat", "--build-aimnas-i14"},
};

static bool verify_regular_file_ci(const char* dir, const char* rel, uint64_t min_size,
                                   char* out_path, size_t out_sz) {
    if (!dir || !rel || !*rel) return false;
    char cur[JA2C_MAX_PATH];
    if (strlen(dir) >= sizeof(cur)) return false;
    snprintf(cur, sizeof(cur), "%s", dir);

    char rel_buf[JA2C_MAX_PATH];
    if (strlen(rel) >= sizeof(rel_buf)) return false;
    snprintf(rel_buf, sizeof(rel_buf), "%s", rel);

    char* p = rel_buf;
    bool any = false;
    while (*p) {
        while (*p == '/' || *p == '\\') ++p;
        if (!*p) break;
        char* seg = p;
        while (*p && *p != '/' && *p != '\\') ++p;
        bool has_more = false;
        if (*p) {
            *p++ = '\0';
            for (const char* q = p; *q; ++q) {
                if (*q != '/' && *q != '\\') {
                    has_more = true;
                    break;
                }
            }
        }
        any = true;
        char next[JA2C_MAX_PATH];
        if (!ja2c_ci_find(cur, seg, next, sizeof(next))) return false;
        if (has_more) {
            if (ja2c_is_symlink(next) || !ja2c_is_dir(next)) return false;
        } else {
            if (ja2c_is_symlink(next) || ja2c_is_dir(next)) return false;
            if (ja2c_file_size(next) < min_size) return false;
        }
        snprintf(cur, sizeof(cur), "%s", next);
    }
    if (!any) return false;
    if (out_path && out_sz > 0) {
        if (strlen(cur) >= out_sz) return false;
        snprintf(out_path, out_sz, "%s", cur);
    }
    return true;
}

static bool verify_aimnas_outputs(const char* root, bool require_marker) {
    if (require_marker && !verify_regular_file_ci(root, AIMNAS_MARKER_FILE, 1, NULL, 0)) {
        return false;
    }
    char rel[JA2C_MAX_PATH];
    for (size_t i = 0; i < sizeof(AIMNAS_PROC_RECIPES) / sizeof(*AIMNAS_PROC_RECIPES); ++i) {
        snprintf(rel, sizeof(rel), "Maps/%s", AIMNAS_PROC_RECIPES[i].name);
        if (!verify_regular_file_ci(root, rel, 1, NULL, 0)) return false;
    }
    if (!verify_regular_file_ci(root, "Maps/I14_b1.dat", 600001ULL, NULL, 0)) return false;
    for (size_t i = 0; i < sizeof(AIMNAS_SENTINEL_MAPS) / sizeof(*AIMNAS_SENTINEL_MAPS); ++i) {
        snprintf(rel, sizeof(rel), "Maps/%s", AIMNAS_SENTINEL_MAPS[i]);
        if (!verify_regular_file_ci(root, rel, 1, NULL, 0)) return false;
    }
    for (size_t i = 0; i < sizeof(AIMNAS_ANCILLARY_FILES) / sizeof(*AIMNAS_ANCILLARY_FILES); ++i) {
        if (!verify_regular_file_ci(root, AIMNAS_ANCILLARY_FILES[i], 1, NULL, 0)) return false;
    }
    return true;
}

static bool is_aimnas_v2_complete(const char* destination) {
    return verify_aimnas_outputs(destination, true);
}

typedef struct {
    const char* dst_maps;
} AimnasMapsCtx;

#if defined(__linux__) || defined(__APPLE__)
static bool move_stage_map_cb(const char* rel, const char* full, bool is_dir, bool is_sym, uint64_t sz, void* ud) {
    (void)sz;
    if (is_dir || is_sym) return false;
    const AimnasMapsCtx* ctx = (const AimnasMapsCtx*)ud;
    if (strlen(ctx->dst_maps) + 1 + strlen(rel) >= JA2C_MAX_PATH) return false;
    char dst_file[JA2C_MAX_PATH];
    ja2c_path_join(dst_file, sizeof(dst_file), ctx->dst_maps, rel);
    return atomic_non_overwrite_move(full, dst_file);
}
#endif

static bool publish_aimnas_layer(const char* stage, const char* destination, const char* stage_maps) {
    if (atomic_non_overwrite_move(stage, destination)) return true;
#if defined(__linux__) || defined(__APPLE__)
    if (errno == ENOSYS || errno == EINVAL || errno == EXDEV || errno == ENOTSUP) {
        /* atomic_non_overwrite_move falls back to O_CREAT | O_EXCL byte-copy + unlink for regular files on EXDEV/ENOSYS/EINVAL. */
        char dst_maps[JA2C_MAX_PATH], dst_td_map[JA2C_MAX_PATH];
        if (strlen(destination) + sizeof("/TableData/Map") >= JA2C_MAX_PATH) return false;
        ja2c_path_join(dst_maps, sizeof(dst_maps), destination, "Maps");
        ja2c_path_join(dst_td_map, sizeof(dst_td_map), destination, "TableData/Map");
        if (mkdir(destination, 0755) != 0) return false;
        if (!ja2c_mkdir_p(dst_maps) || !ja2c_mkdir_p(dst_td_map)) {
            int saved = errno;
            ja2c_remove_tree(destination);
            errno = saved;
            return false;
        }
        for (size_t i = 0; i < sizeof(AIMNAS_ANCILLARY_FILES) / sizeof(*AIMNAS_ANCILLARY_FILES); ++i) {
            char src_file[JA2C_MAX_PATH], dst_file[JA2C_MAX_PATH];
            if (!ja2c_ci_find(stage, AIMNAS_ANCILLARY_FILES[i], src_file, sizeof(src_file)) ||
                strlen(destination) + 1 + strlen(AIMNAS_ANCILLARY_FILES[i]) >= sizeof(dst_file)) {
                ja2c_remove_tree(destination);
                return false;
            }
            ja2c_path_join(dst_file, sizeof(dst_file), destination, AIMNAS_ANCILLARY_FILES[i]);
            if (!atomic_non_overwrite_move(src_file, dst_file)) {
                int saved = errno;
                ja2c_remove_tree(destination);
                errno = saved;
                return false;
            }
        }
        AimnasMapsCtx mctx = { dst_maps };
        if (!ja2c_walk_dir(stage_maps, move_stage_map_cb, &mctx)) {
            int saved = errno;
            ja2c_remove_tree(destination);
            errno = saved;
            return false;
        }
        char src_marker[JA2C_MAX_PATH], dst_marker[JA2C_MAX_PATH];
        ja2c_path_join(src_marker, sizeof(src_marker), stage, AIMNAS_MARKER_FILE);
        ja2c_path_join(dst_marker, sizeof(dst_marker), destination, AIMNAS_MARKER_FILE);
        if (!atomic_non_overwrite_move(src_marker, dst_marker)) {
            int saved = errno;
            ja2c_remove_tree(destination);
            errno = saved;
            return false;
        }
        return true;
    }
#else
    (void)stage_maps;
#endif
    return false;
}

static bool check_upgrade_targets_safe(const char* destination) {
    char p[JA2C_MAX_PATH], td[JA2C_MAX_PATH];
    if (ja2c_ci_find(destination, "Maps", p, sizeof(p))) {
        if (ja2c_is_symlink(p) || !ja2c_is_dir(p)) return false;
    }
    if (ja2c_ci_find(destination, "TableData", td, sizeof(td))) {
        if (ja2c_is_symlink(td) || !ja2c_is_dir(td)) return false;
        if (ja2c_ci_find(td, "Map", p, sizeof(p))) {
            if (ja2c_is_symlink(p) || !ja2c_is_dir(p)) return false;
        }
    }
    if (ja2c_ci_find(destination, AIMNAS_MARKER_FILE, p, sizeof(p))) {
        if (ja2c_is_dir(p) || ja2c_is_symlink(p)) return false;
    }
    for (size_t i = 0; i < sizeof(AIMNAS_ANCILLARY_FILES) / sizeof(*AIMNAS_ANCILLARY_FILES); ++i) {
        if (ja2c_ci_find(destination, AIMNAS_ANCILLARY_FILES[i], p, sizeof(p))) {
            if (ja2c_is_dir(p) || ja2c_is_symlink(p)) return false;
        }
    }
    return true;
}

typedef struct {
    const char* dst_maps;
    bool dst_maps_exists;
} AimnasCheckMapsCtx;

static bool check_staged_maps_safe_cb(const char* rel, const char* full, bool is_dir, bool is_sym, uint64_t sz, void* ud) {
    (void)full;
    (void)sz;
    if (is_dir || is_sym) return false;
    const AimnasCheckMapsCtx* ctx = (const AimnasCheckMapsCtx*)ud;
    if (!ctx->dst_maps_exists) return true;
    char existing[JA2C_MAX_PATH];
    if (ja2c_ci_find(ctx->dst_maps, rel, existing, sizeof(existing))) {
        if (ja2c_is_dir(existing) || ja2c_is_symlink(existing)) return false;
    }
    return true;
}

typedef struct AimnasBackup {
    char target[JA2C_MAX_PATH];
    char backup[JA2C_MAX_PATH];
    struct AimnasBackup* next;
} AimnasBackup;

typedef struct {
    const char* dst_maps;
    char backup_dir[JA2C_MAX_PATH];
    size_t count;
    AimnasBackup* files;
} AimnasUpgradeCtx;

/* Journal each target before attempting a replacement, including the marker. */
static bool backup_aimnas_target(AimnasUpgradeCtx* ctx, const char* target) {
    if (!target[0] || ja2c_is_symlink(target) || ja2c_is_dir(target)) return false;
    AimnasBackup* entry = calloc(1, sizeof(*entry));
    if (!entry) return false;
    snprintf(entry->target, sizeof(entry->target), "%s", target);
    if (ja2c_file_exists(target)) {
        int n = snprintf(entry->backup, sizeof(entry->backup), "%s/%zu", ctx->backup_dir, ctx->count);
        if (n < 0 || (size_t)n >= sizeof(entry->backup) ||
            !ja2c_copy_file_atomic(target, entry->backup)) {
            free(entry);
            return false;
        }
    }
    ++ctx->count;
    entry->next = ctx->files;
    ctx->files = entry;
    return true;
}

static bool finish_aimnas_upgrade(AimnasUpgradeCtx* ctx, bool ok) {
    bool restored = true;
    while (ctx->files) {
        AimnasBackup* entry = ctx->files;
        ctx->files = entry->next;
        if (!ok) {
            if (entry->backup[0]) {
                if (rename(entry->backup, entry->target) != 0 &&
                    !ja2c_copy_file_atomic(entry->backup, entry->target)) {
                    fprintf(stderr, "AIMNAS: could not restore %s\n", entry->target);
                    restored = false;
                }
            } else {
                if (remove(entry->target) != 0 && errno != ENOENT) {
                    fprintf(stderr, "AIMNAS: could not remove %s\n", entry->target);
                    restored = false;
                }
            }
        }
        free(entry);
    }
    return ok || restored;
}

static bool copy_stage_map_cb(const char* rel, const char* full, bool is_dir, bool is_sym, uint64_t sz, void* ud) {
    (void)sz;
    if (is_dir || is_sym) return false;
    AimnasUpgradeCtx* ctx = (AimnasUpgradeCtx*)ud;
    char dst_file[JA2C_MAX_PATH];
    if (!ja2c_ci_find(ctx->dst_maps, rel, dst_file, sizeof(dst_file))) {
        if (strlen(ctx->dst_maps) + 1 + strlen(rel) >= sizeof(dst_file)) return false;
        ja2c_path_join(dst_file, sizeof(dst_file), ctx->dst_maps, rel);
    }
    return backup_aimnas_target(ctx, dst_file) && ja2c_copy_file_atomic(full, dst_file);
}

static bool upgrade_aimnas_layer(const char* stage, const char* stage_maps, const char* destination,
                                 bool* preserve_stage) {
    if (!check_upgrade_targets_safe(destination)) return false;

    char dest_maps[JA2C_MAX_PATH], dest_td_map[JA2C_MAX_PATH];
    bool dest_maps_exists = ja2c_ci_find(destination, "Maps", dest_maps, sizeof(dest_maps));
    if (!dest_maps_exists) {
        ja2c_ci_dst(destination, "Maps", dest_maps, sizeof(dest_maps));
    }
    AimnasCheckMapsCtx chk_ctx = { dest_maps, dest_maps_exists };
    if (!ja2c_walk_dir(stage_maps, check_staged_maps_safe_cb, &chk_ctx)) return false;

    ja2c_ci_dst(destination, "TableData/Map", dest_td_map, sizeof(dest_td_map));
    if (!dest_maps[0] || !dest_td_map[0] || !ja2c_mkdir_p(dest_maps) || !ja2c_mkdir_p(dest_td_map)) {
        return false;
    }

    AimnasUpgradeCtx copy_ctx = { .dst_maps = dest_maps };
    if (strlen(stage) + sizeof("/.upgrade-backup") > sizeof(copy_ctx.backup_dir)) return false;
    ja2c_path_join(copy_ctx.backup_dir, sizeof(copy_ctx.backup_dir), stage, ".upgrade-backup");
    if (!ja2c_mkdir_p(copy_ctx.backup_dir)) return false;
    bool ok = ja2c_walk_dir(stage_maps, copy_stage_map_cb, &copy_ctx);

    for (size_t i = 0; ok && i < sizeof(AIMNAS_ANCILLARY_FILES) / sizeof(*AIMNAS_ANCILLARY_FILES); ++i) {
        char src_file[JA2C_MAX_PATH], dst_file[JA2C_MAX_PATH];
        if (!ja2c_ci_find(stage, AIMNAS_ANCILLARY_FILES[i], src_file, sizeof(src_file))) {
            ok = false;
            break;
        }
        ja2c_ci_dst(destination, AIMNAS_ANCILLARY_FILES[i], dst_file, sizeof(dst_file));
        ok = backup_aimnas_target(&copy_ctx, dst_file) && ja2c_copy_file_atomic(src_file, dst_file);
    }

    char dst_marker[JA2C_MAX_PATH];
    ja2c_ci_dst(destination, AIMNAS_MARKER_FILE, dst_marker, sizeof(dst_marker));
    ok = ok && backup_aimnas_target(&copy_ctx, dst_marker) && ja2c_write_file_atomic(dst_marker, "v2\n", 3);
    if (!ok && !finish_aimnas_upgrade(&copy_ctx, ok)) *preserve_stage = true;
    else if (ok) finish_aimnas_upgrade(&copy_ctx, ok);
    return ok;
}

static bool build_aimnas_layer(const char* game_dir, const char* bin_dir) {
    static const char layer[] = "Data-Bigmaps-Complete";
    static const char staging_name[] = ".ja2-aimnas-layer-XXXXXX";
#if defined(_WIN32)
    static const char editor_name[] = "ja2-aimnas-editor.exe";
#else
    static const char editor_name[] = "ja2-aimnas-editor";
#endif
    char editor[JA2C_MAX_PATH], destination[JA2C_MAX_PATH], parent[JA2C_MAX_PATH], bigmaps[JA2C_MAX_PATH];
    bool have_layer = ja2c_ci_find(game_dir, layer, destination, sizeof(destination));
    if (have_layer && (ja2c_is_symlink(destination) || !ja2c_is_dir(destination))) return false;
    if (!bin_dir || !ja2c_ci_find(game_dir, "Data-Bigmaps", bigmaps, sizeof(bigmaps)) || !ja2c_is_dir(bigmaps) ||
        !ja2c_ci_find(bin_dir, editor_name, editor, sizeof(editor))) {
        return true;
    }

    if (have_layer) {
        if (!ja2c_is_dir(destination) || ja2c_is_symlink(destination)) return false;
        if (is_aimnas_v2_complete(destination)) return true;
        if (!check_upgrade_targets_safe(destination)) {
            fprintf(stderr, "AIMNAS: unsafe existing layer target prevents v2 upgrade\n");
            return false;
        }
    }

    ja2c_parent_dir(parent, sizeof(parent), game_dir);
    char stage[JA2C_MAX_PATH], stage_maps[JA2C_MAX_PATH];
    if (!parent[0] || strlen(parent) + 1 + (sizeof(staging_name) - 1) + 64 >= sizeof(stage) ||
        (!have_layer && strlen(game_dir) + 1 + (sizeof(layer) - 1) + 64 >= sizeof(destination))) {
        fprintf(stderr, "AIMNAS: map staging path is unavailable\n");
        return false;
    }

    ja2c_path_join(stage, sizeof(stage), parent, staging_name);
    if (!ja2c_mkdtemp(stage)) {
        fprintf(stderr, "AIMNAS: could not create map staging directory\n");
        return false;
    }

    ja2c_path_join(stage_maps, sizeof(stage_maps), stage, "Maps");
    bool ok = ja2c_mkdir_p(stage_maps);

    if (ok) {
        int exit_code = 1;
        const char* batch_argv[] = {editor, "--build-aimnas-batch", stage, NULL};
        ok = ja2c_run_process(batch_argv, game_dir, NULL, NULL, 0, &exit_code) == 0 && exit_code == 0;
    }

    for (size_t i = 0; ok && i < sizeof(AIMNAS_PROC_RECIPES) / sizeof(*AIMNAS_PROC_RECIPES); ++i) {
        char output[JA2C_MAX_PATH];
        int exit_code = 1;
        const char* argv[] = {editor, AIMNAS_PROC_RECIPES[i].option, output, NULL};
        ja2c_path_join(output, sizeof(output), stage_maps, AIMNAS_PROC_RECIPES[i].name);
        ok = ja2c_run_process(argv, game_dir, NULL, NULL, 0, &exit_code) == 0 && exit_code == 0;
    }

    if (ok) {
        ok = verify_aimnas_outputs(stage, false);
    }

    bool preserve_stage = false;
    if (ok) {
        if (have_layer) {
            ok = upgrade_aimnas_layer(stage, stage_maps, destination, &preserve_stage);
        } else {
            char stage_marker[JA2C_MAX_PATH];
            ja2c_path_join(stage_marker, sizeof(stage_marker), stage, AIMNAS_MARKER_FILE);
            ja2c_path_join(destination, sizeof(destination), game_dir, layer);
            ok = ja2c_write_file_atomic(stage_marker, "v2\n", 3) &&
                 publish_aimnas_layer(stage, destination, stage_maps);
        }
    }

    if (preserve_stage) {
        fprintf(stderr, "AIMNAS: rollback incomplete; preserved backups in %s\n", stage);
    } else {
        ja2c_remove_tree(stage);
    }
    if (!ok) {
        fprintf(stderr, "AIMNAS: could not activate the locally rebuilt maps\n");
    }
    return ok;
}

int ja2c_launch_campaign(const char* game_dir, const char* bin_dir, const char* campaign_id,
                         const Ja2Catalog* cat, const char* lang, const char* variant,
                         const char* plus_ai_artillery, const char* ngplus_path,
                         bool pad_mapper, bool dry_run, char* err, size_t errsz) {
    if (err && errsz) err[0] = '\0';
    if (!game_dir || !campaign_id || !cat) return 1;
    const Ja2CampaignMeta* camp = ja2c_find_campaign(cat, campaign_id);
    if (!camp) {
        if (err && errsz) snprintf(err, errsz, "Unknown campaign: %s", campaign_id);
        return 1;
    }

    bool ai_payload = has_ai_dir(game_dir);
    char bin[JA2C_MAX_PATH];
    bool plus_ai = false;
    if (!ja2c_find_engine_binary(bin_dir, camp->engine, lang, variant, ai_payload, bin, sizeof(bin), &plus_ai)) {
        if (!dry_run) {
            if (err && errsz) snprintf(err, errsz, "Engine binary not found for %s", campaign_id);
            return 1;
        }
        snprintf(bin, sizeof(bin), "%s", camp->engine);
    }

    bool has_ngplus = ngplus_path && ngplus_path[0];
    if (dry_run) {
        if (pad_mapper) {
            printf("%s --pad-mapper\n", bin);
        } else {
            printf("%s%s --campaign-id %s%s%s\n", has_ngplus ? "" : "JA2N_NGPLUS_DISABLE=1 ", bin, campaign_id,
                   has_ngplus ? " --ngplus-import " : "", has_ngplus ? ngplus_path : "");
        }
        return 0;
    }

    if (plus_ai && !ai_payload) {
        if (err && errsz) snprintf(err, errsz, "Missing Data-PlusAI");
        return 1;
    }

    char lock_path[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, ".ja2n-launch.lock", lock_path, sizeof(lock_path));
#if defined(_WIN32)
    HANDLE lkh = CreateFileA(lock_path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    OVERLAPPED ov; memset(&ov, 0, sizeof(ov));
    if (lkh == INVALID_HANDLE_VALUE || !LockFileEx(lkh, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0, &ov)) {
        if (lkh != INVALID_HANDLE_VALUE) CloseHandle(lkh);
        if (err && errsz) snprintf(err, errsz, "Another campaign launch is in progress");
        return 1;
    }
#else
    int lkfd = open(lock_path, O_CREAT | O_RDWR | O_CLOEXEC, 0666);
    if (lkfd < 0 || flock(lkfd, LOCK_EX | LOCK_NB) != 0) {
        if (lkfd >= 0) close(lkfd);
        if (err && errsz) snprintf(err, errsz, "Another campaign launch is in progress");
        return 1;
    }
#endif

    char ja2_ini[JA2C_MAX_PATH], bak_ini[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Ja2.ini", ja2_ini, sizeof(ja2_ini));
    ja2c_ci_dst(game_dir, ".ja2n-ja2ini.bak", bak_ini, sizeof(bak_ini));
    bool had_ini = ja2c_file_exists(ja2_ini);
    int rc = 1;
    if (had_ini && !ja2c_copy_file_atomic(ja2_ini, bak_ini)) {
        if (err && errsz) snprintf(err, errsz, "Failed to back up Ja2.ini; launch aborted");
        had_ini = false;
        goto restore_done;
    }

    Ja2LauncherPrefs prefs;
    ja2c_load_launcher_prefs(game_dir, &prefs);

    char vfs_path[JA2C_MAX_PATH];
    const char* artillery = plus_ai_artillery && plus_ai_artillery[0] ? plus_ai_artillery : prefs.plus_ai_artillery;
    if (!ja2c_prepare_campaign(game_dir, campaign_id, cat, lang, plus_ai, artillery,
                               &prefs, vfs_path, sizeof(vfs_path), err, errsz)) {
        goto restore_done;
    }
    if (!pad_mapper && strcmp(campaign_id, "tc-aimnas") == 0) {
        if (!build_aimnas_layer(game_dir, bin_dir)) {
            if (err && errsz) snprintf(err, errsz, "AIMNAS: failed to rebuild, verify or upgrade the complete map layer");
            goto restore_done;
        }
        if (!ja2c_prepare_campaign(game_dir, campaign_id, cat, lang, plus_ai, artillery,
                                   &prefs, vfs_path, sizeof(vfs_path), err, errsz)) goto restore_done;
    }

    if (!pad_mapper) {
        snprintf(prefs.last_campaign, sizeof(prefs.last_campaign), "%s", campaign_id);
        if (variant && (strcmp(variant, "plus-ai") == 0 || strcmp(variant, "classic") == 0)) {
            snprintf(prefs.last_engine, sizeof(prefs.last_engine), "%s", variant);
        }
        if (plus_ai_artillery && plus_ai_artillery[0]) {
            snprintf(prefs.plus_ai_artillery, sizeof(prefs.plus_ai_artillery), "%s", plus_ai_artillery);
        }
        prefs.first_run_done = true;
        ja2c_save_launcher_prefs(game_dir, &prefs);
    }
    if (!pad_mapper && had_ini && ja2c_file_exists(bak_ini)) {
        remove(bak_ini);
        had_ini = false;
    }

    char handoff[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Profiles/Shared/campaign_handoff.ini", handoff, sizeof(handoff));
    char e1[128], e2[JA2C_MAX_PATH + 32], e3[JA2C_MAX_PATH + 32];
    snprintf(e1, sizeof(e1), "JA2N_CAMPAIGN_ID=%s", campaign_id);
    snprintf(e2, sizeof(e2), "JA2N_HANDOFF_PATH=%s", handoff);
    snprintf(e3, sizeof(e3), "JA2N_CAMPAIGN_HANDOFF=%s", handoff);
    const char* env_kv[] = { e1, e2, e3, has_ngplus ? NULL : "JA2N_NGPLUS_DISABLE=1", NULL };

    const char* argv[8];
    int ac = 0;
    argv[ac++] = bin;
    if (pad_mapper) {
        argv[ac++] = "--pad-mapper";
    } else {
        argv[ac++] = "--campaign-id";
        argv[ac++] = campaign_id;
        if (has_ngplus) {
            argv[ac++] = "--ngplus-import";
            argv[ac++] = ngplus_path;
        }
    }
    argv[ac] = NULL;

    int ec = 1;
    if (ja2c_run_process(argv, game_dir, env_kv, NULL, 0, &ec) == 0) rc = ec;
    else if (err && errsz) snprintf(err, errsz, "Failed starting engine %s", bin);

restore_done:
    if (had_ini && ja2c_file_exists(bak_ini)) {
        if (ja2c_copy_file_atomic(bak_ini, ja2_ini)) {
            remove(bak_ini);
        } else {
            if (err && errsz) snprintf(err, errsz, "Failed to restore Ja2.ini; backup retained in .ja2n-ja2ini.bak");
            rc = 1;
        }
    }
#if defined(_WIN32)
    UnlockFileEx(lkh, 0, 1, 0, &ov);
    CloseHandle(lkh);
#else
    close(lkfd);
#endif
    return rc;
}

static bool install_comp_and_record(const Ja2Catalog* cat, const Ja2Component* comp, const char* game_dir,
                                    const char* manifests_dir, const Ja2SearchDirs* sdirs, bool offline_only,
                                    const Ja2HashSet* hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb,
                                    Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    (void)manifests_dir;
    char rsha_buf[65] = "";
    if (!ja2c_install_mod_component_sha(comp, game_dir, sdirs, NULL, offline_only, hashes, dl_cb, ex_cb, log_cb, userdata,
                                        rsha_buf, sizeof(rsha_buf), err, errsz)) {
        return false;
    }
    const char* sha = rsha_buf[0] ? rsha_buf : (comp->download_sha256[0] ? comp->download_sha256 : comp->sha256);
    for (size_t i = 0; i < cat->camp_count; ++i) {
        if (strcmp(cat->campaigns[i].component_id, comp->id) == 0) {
            ja2c_record_installed_mod(game_dir, cat->campaigns[i].id, sha);
        }
    }
    return true;
}

bool ja2c_install_single_campaign_mod(const char* game_dir, const char* manifests_dir, const char* campaign_id,
                                      const char* mods_dir, bool offline_only, Ja2HttpProgressCb dl_cb,
                                      Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata,
                                      char* err, size_t errsz) {
    if (err && errsz) err[0] = '\0';
    Ja2Catalog cat;
    if (!ja2c_catalog_load(&cat, manifests_dir, err, errsz)) return false;
    const Ja2CampaignMeta* cm = ja2c_find_campaign(&cat, campaign_id);
    const Ja2Component* comp = cm && cm->component_id[0]
        ? ja2c_find_component(&cat, cm->component_id)
        : ja2c_find_component_by_campaign(&cat, campaign_id);
    if (!comp) comp = ja2c_find_component(&cat, campaign_id);

    Ja2HashSet hashes;
    ja2c_load_base_hashes(manifests_dir, &hashes);
    Ja2SearchDirs sdirs;
    char prefix_dir[JA2C_MAX_PATH];
    ja2c_parent_dir(prefix_dir, sizeof(prefix_dir), game_dir);
    ja2c_default_mod_search_dirs(&sdirs, mods_dir, manifests_dir, prefix_dir[0] ? prefix_dir : game_dir);
    const Ja2Component* legion_languages = ja2c_find_component(&cat, JA2C_LEGION2_LANGUAGE_COMPONENT);
    if (comp && comp == legion_languages) {
        bool ok = ja2c_install_staged_legion2_languages(legion_languages, game_dir, &sdirs, &hashes,
                                                       log_cb, userdata, err, errsz);
        ja2c_free_hash_set(&hashes);
        ja2c_catalog_free(&cat);
        return ok;
    }
    
    if (cm && cm->mod_layer_count > 0) {
        bool all_ok = true;
        for (size_t l = 0; l < cm->mod_layer_count; ++l) {
            char ldir[JA2C_MAX_PATH];
            if (!ja2c_ci_find(game_dir, cm->mod_layers[l], ldir, sizeof(ldir)) || !dir_has_files(ldir)) {
                all_ok = false; break;
            }
        }
        if (all_ok) {
            if (log_cb) log_cb("Mod files already installed.", userdata);
            bool ok = strcmp(campaign_id, "tc-legion2") != 0 ||
                ja2c_install_staged_legion2_languages(legion_languages, game_dir, &sdirs, &hashes,
                                                     log_cb, userdata, err, errsz);
            prune_mod_temp_dirs(game_dir);
            ja2c_free_hash_set(&hashes);
            ja2c_catalog_free(&cat);
            return ok;
        }
    }

    if (!comp && cm) {
        for (size_t k = 0; k < cat.comp_count; ++k) {
            for (size_t l = 0; l < cat.components[k].layer_count; ++l) {
                for (size_t m = 0; m < cm->mod_layer_count; ++m) {
                    char ldir[JA2C_MAX_PATH];
                    if (ja2c_ci_find(game_dir, cm->mod_layers[m], ldir, sizeof(ldir)) && dir_has_files(ldir)) continue;
                    if (ja2c_strcasecmp(cat.components[k].layers[l], cm->mod_layers[m]) == 0) {
                        comp = &cat.components[k];
                        break;
                    }
                }
                if (comp) break;
            }
            if (comp) break;
        }
    }

    if (!comp) {
        ja2c_catalog_free(&cat);
        ja2c_free_hash_set(&hashes);
        if (err && errsz) snprintf(err, errsz, "No downloadable mod component for campaign: %s", campaign_id);
        return false;
    }

    bool ok = true;
    if (cm && cm->mod_layer_count > 0) {
        const Ja2Component* deps[16];
        size_t dep_n = 0;
        for (size_t m = 0; m < cm->mod_layer_count && dep_n < 16; ++m) {
            char ldir[JA2C_MAX_PATH];
            if (ja2c_ci_find(game_dir, cm->mod_layers[m], ldir, sizeof(ldir)) && dir_has_files(ldir)) continue;
            for (size_t k = 0; k < cat.comp_count && dep_n < 16; ++k) {
                const Ja2Component* cand = &cat.components[k];
                if (cand == comp) continue;
                bool owns = false;
                for (size_t l = 0; l < cand->layer_count; ++l) {
                    if (ja2c_strcasecmp(cand->layers[l], cm->mod_layers[m]) == 0) { owns = true; break; }
                }
                if (!owns) continue;
                bool seen = false;
                for (size_t d = 0; d < dep_n; ++d) { if (deps[d] == cand) { seen = true; break; } }
                if (!seen) deps[dep_n++] = cand;
            }
        }
        for (size_t d = 0; d < dep_n && ok; ++d) {
            if (!install_comp_and_record(&cat, deps[d], game_dir, manifests_dir, &sdirs, offline_only, &hashes, dl_cb, ex_cb, log_cb, userdata, err, errsz)) {
                ok = false;
            }
        }
    }
    if (ok) ok = install_comp_and_record(&cat, comp, game_dir, manifests_dir, &sdirs, offline_only, &hashes, dl_cb, ex_cb, log_cb, userdata, err, errsz);
    if (ok && strcmp(comp->id, "mod-legion2") == 0)
        ok = ja2c_install_staged_legion2_languages(legion_languages, game_dir, &sdirs, &hashes,
                                                  log_cb, userdata, err, errsz);
    prune_mod_temp_dirs(game_dir);
    ja2c_free_hash_set(&hashes);
    ja2c_catalog_free(&cat);
    return ok;
}

bool ja2c_install_all_mods(const char* game_dir, const char* manifests_dir, const char* mods_dir,
                           bool offline_only, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb,
                           Ja2LogCb log_cb, void* userdata, int* installed_count,
                           char* err, size_t errsz) {
    if (err && errsz) err[0] = '\0';
    if (installed_count) *installed_count = 0;
    Ja2Catalog cat;
    if (!ja2c_catalog_load(&cat, manifests_dir, err, errsz)) return false;
    Ja2HashSet hashes;
    ja2c_load_base_hashes(manifests_dir, &hashes);
    Ja2SearchDirs sdirs;
    char prefix_dir[JA2C_MAX_PATH];
    ja2c_parent_dir(prefix_dir, sizeof(prefix_dir), game_dir);
    ja2c_default_mod_search_dirs(&sdirs, mods_dir, manifests_dir, prefix_dir[0] ? prefix_dir : game_dir);
    const Ja2Component* legion_languages = ja2c_find_component(&cat, JA2C_LEGION2_LANGUAGE_COMPONENT);

    bool ok = true;
    int cnt = 0;
    for (size_t i = 0; i < cat.comp_count; ++i) {
        if (&cat.components[i] == legion_languages) continue;
        if (strcmp(cat.components[i].id, JA2C_HUD_SCENERY_COMPONENT) == 0) {
            ok = ja2c_install_staged_hud_scenery(&cat.components[i], game_dir, &sdirs, &hashes,
                                                log_cb, userdata, err, errsz);
            if (!ok) break;
            continue;
        }
        if (is_component_installed(&cat, &cat.components[i], game_dir)) {
            if (log_cb) {
                char msg[256];
                snprintf(msg, sizeof(msg), "Skipping already installed: %s", cat.components[i].name);
                log_cb(msg, userdata);
            }
            cnt++;
            continue;
        }
        if (!install_comp_and_record(&cat, &cat.components[i], game_dir, manifests_dir, &sdirs, offline_only, &hashes, dl_cb, ex_cb, log_cb, userdata, err, errsz)) {
            ok = false;
            break;
        }
        cnt++;
    }
    if (ok) ok = ja2c_install_staged_legion2_languages(legion_languages, game_dir, &sdirs, &hashes,
                                                      log_cb, userdata, err, errsz);
    prune_mod_temp_dirs(game_dir);
    if (installed_count) *installed_count = cnt;
    ja2c_free_hash_set(&hashes);
    ja2c_catalog_free(&cat);
    return ok;
}
