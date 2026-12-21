#if defined(__linux__)
#define _GNU_SOURCE
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#elif !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif

#include "ja2c_campaign.h"
#include "ja2c_zip.h"
#ifdef __linux__
#include <fcntl.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    char path[JA2C_MAX_PATH];
    char kind[16]; /* LIBRARY or DIRECTORY */
    char mount_point[64];
} VfsMount;

typedef struct {
    VfsMount* mounts;
    size_t* count;
    size_t cap;
    bool skip_maps;
} SlfMountCtx;

static void add_mount(VfsMount* mounts, size_t* count, size_t cap, const char* path, const char* kind, const char* mp) {
    if (!path || !path[0] || *count >= cap) return;
    for (size_t i = 0; i < *count; ++i) {
        if (strcmp(mounts[i].path, path) == 0 && strcmp(mounts[i].kind, kind) == 0 && strcmp(mounts[i].mount_point, mp ? mp : "") == 0) return;
    }
    snprintf(mounts[*count].path, JA2C_MAX_PATH, "%s", path);
    snprintf(mounts[*count].kind, 16, "%s", kind);
    snprintf(mounts[*count].mount_point, 64, "%s", mp ? mp : "");
    (*count)++;
}

static bool slf_mount_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)size;
    if (is_dir || strncmp(rel_path, "._", 2) == 0) return true;
    if (is_symlink && ja2c_file_size(full_path) == 0) return true;
    if (strchr(rel_path, '/') != NULL || strchr(rel_path, '\\') != NULL) return true;
    size_t len = strlen(rel_path);
    if (len < 4 || ja2c_strcasecmp(rel_path + len - 4, ".slf") != 0) return true;
    SlfMountCtx* ctx = (SlfMountCtx*)ud;
    if (ctx->skip_maps && ja2c_strcasecmp(rel_path, "maps.slf") == 0) return true;
    add_mount(ctx->mounts, ctx->count, ctx->cap, full_path, "LIBRARY", "");
    return true;
}

static void add_dir_slfs(VfsMount* mounts, size_t* count, size_t cap, const char* dir, bool skip_maps) {
    if (!ja2c_is_dir(dir)) return;
    SlfMountCtx ctx = { mounts, count, cap, skip_maps };
    ja2c_walk_dir(dir, slf_mount_cb, &ctx);
}

static void add_layer(char layers[][64], size_t* count, size_t cap, const char* name) {
    if (*count >= cap) return;
    for (size_t i = 0; i < *count; ++i)
        if (ja2c_strcasecmp(layers[i], name) == 0) return;
    snprintf(layers[(*count)++], sizeof(*layers), "%s", name);
}

static bool path_has_symlink_under(const char* root, const char* full_path) {
    if (!root || !root[0] || !full_path || !full_path[0] || ja2c_is_symlink(root)) return true;
    size_t root_len = strlen(root);
    while (root_len > 1 && (root[root_len - 1] == '/'
#ifdef _WIN32
                           || root[root_len - 1] == '\\'
#endif
                           )) --root_len;
    if (strncmp(root, full_path, root_len) != 0 ||
        (root[root_len - 1] != '/' && full_path[root_len] != '\0' &&
         full_path[root_len] != '/')) return true;

    char current[JA2C_MAX_PATH];
    if (root_len >= sizeof(current)) return true;
    memcpy(current, root, root_len);
    current[root_len] = '\0';
    const char* part = full_path + root_len;
    while (*part == '/') ++part;
    while (*part) {
        const char* end = strchr(part, '/');
        size_t part_len = end ? (size_t)(end - part) : strlen(part);
        size_t current_len = strlen(current);
        if (part_len == 0 || current_len + 1 + part_len >= sizeof(current)) return true;
        if (current[current_len - 1] != '/') current[current_len++] = '/';
        memcpy(current + current_len, part, part_len);
        current[current_len + part_len] = '\0';
        if (ja2c_is_symlink(current)) return true;
        if (!end) break;
        part = end + 1;
        while (*part == '/') ++part;
    }
    return false;
}

static bool is_regular_non_symlink(const char* path) {
    if (ja2c_is_symlink(path)) return false;
#ifdef _WIN32
    struct _stat st;
    return _stat(path, &st) == 0 && (st.st_mode & _S_IFMT) == _S_IFREG;
#else
    struct stat st;
    return stat(path, &st) == 0 && S_ISREG(st.st_mode);
#endif
}

static bool iov_find_drop_file(const char* rel, const char* src, bool is_dir, bool is_symlink,
                               uint64_t size, void* userdata) {
    (void)size;
    const char* suffix = strchr(rel, '/');
    if (is_dir || is_symlink || !suffix || suffix == rel ||
        ja2c_strcasecmp(suffix, "/TableData/Inventory/EnemyGunChoices.xml") != 0 ||
        !is_regular_non_symlink(src)) return true;
    *(bool*)userdata = true;
    return false;
}

static bool iov_find_table_file(const char* root, const char* subdir, const char* name,
                                char path[JA2C_MAX_PATH]) {
    char table_data[JA2C_MAX_PATH], table_dir[JA2C_MAX_PATH];
    return ja2c_ci_find(root, "TableData", table_data, sizeof(table_data)) &&
           !ja2c_is_symlink(table_data) && ja2c_is_dir(table_data) &&
           ja2c_ci_find(table_data, subdir, table_dir, sizeof(table_dir)) &&
           !ja2c_is_symlink(table_dir) && ja2c_is_dir(table_dir) &&
           ja2c_ci_find(table_dir, name, path, JA2C_MAX_PATH) && is_regular_non_symlink(path);
}

static bool iov_arsenal_ready(const char* root, const char* required_cid) {
    if (ja2c_is_symlink(root) || !ja2c_is_dir(root)) return false;
    char pool[JA2C_MAX_PATH], drops[JA2C_MAX_PATH], file[JA2C_MAX_PATH];
    if (!ja2c_ci_find(root, "Pool", pool, sizeof(pool)) ||
        ja2c_is_symlink(pool) || !ja2c_is_dir(pool) ||
        !ja2c_ci_find(pool, ".iov-arsenal-v1", file, sizeof(file)) ||
        !is_regular_non_symlink(file) ||
        !iov_find_table_file(pool, "Items", "Items.xml", file) ||
        !ja2c_ci_find(root, "Drops", drops, sizeof(drops)) ||
        ja2c_is_symlink(drops) || !ja2c_is_dir(drops)) return false;

    if (required_cid && required_cid[0]) {
        char drop_dir[JA2C_MAX_PATH];
        return ja2c_ci_find(drops, required_cid, drop_dir, sizeof(drop_dir)) &&
               !ja2c_is_symlink(drop_dir) && ja2c_is_dir(drop_dir) &&
               iov_find_table_file(drop_dir, "Inventory", "EnemyGunChoices.xml", file);
    }

    bool found = false;
    ja2c_walk_dir(drops, iov_find_drop_file, &found);
    return found;
}

typedef struct {
    char* rel_path;
    uint64_t size;
    char sha256[65];
} IovTableEntry;

typedef struct {
    IovTableEntry* entries;
    size_t count;
    size_t cap;
} IovTableEntries;

static bool iov_collect_table_entry(const char* rel_path, const char* full_path, bool is_dir,
                                    bool is_symlink, uint64_t size, void* userdata) {
    if (is_dir || is_symlink || !is_regular_non_symlink(full_path)) return true;

    IovTableEntries* table = userdata;
    if (table->count == table->cap) {
        if (table->cap > SIZE_MAX / sizeof(*table->entries) / 2) return false;
        size_t cap = table->cap ? table->cap * 2 : 64;
        IovTableEntry* entries = realloc(table->entries, cap * sizeof(*entries));
        if (!entries) return false;
        table->entries = entries;
        table->cap = cap;
    }

    IovTableEntry* entry = &table->entries[table->count];
    if (!ja2c_sha256_file(full_path, entry->sha256)) return false;
    size_t path_len = strlen(rel_path) + 1;
    entry->rel_path = malloc(path_len);
    if (!entry->rel_path) return false;
    memcpy(entry->rel_path, rel_path, path_len);
    entry->size = size;
    ++table->count;
    return true;
}

static int iov_compare_table_entries(const void* lhs, const void* rhs) {
    const IovTableEntry* a = lhs;
    const IovTableEntry* b = rhs;
    return strcmp(a->rel_path, b->rel_path);
}

static bool iov_table_fingerprint(const char* root, char digest[65]) {
    char table_data[JA2C_MAX_PATH];
    bool found = ja2c_ci_find(root, "TableData", table_data, sizeof(table_data));
    if (found && ja2c_is_symlink(table_data)) return false;
    if (!found || !ja2c_is_dir(table_data)) {
        ja2c_sha256_bytes("no-tabledata", sizeof("no-tabledata") - 1, digest);
        return true;
    }

    IovTableEntries table = { 0 };
    bool ok = ja2c_walk_dir(table_data, iov_collect_table_entry, &table);
    if (ok) {
        if (table.count > 1)
            qsort(table.entries, table.count, sizeof(*table.entries), iov_compare_table_entries);
        ja2c_sha256_bytes("tabledata", sizeof("tabledata") - 1, digest);
        for (size_t i = 0; i < table.count; ++i) {
            const IovTableEntry* entry = &table.entries[i];
            /* Fixed-width digests and size followed by the relative path. */
            uint8_t input[64 + 64 + 8 + JA2C_MAX_PATH];
            memcpy(input, digest, 64);
            memcpy(input + 64, entry->sha256, 64);
            for (size_t j = 0; j < 8; ++j)
                input[128 + j] = (uint8_t)(entry->size >> (56 - 8 * j));
            size_t path_len = strlen(entry->rel_path);
            memcpy(input + 136, entry->rel_path, path_len);
            ja2c_sha256_bytes(input, 136 + path_len, digest);
        }
    }
    for (size_t i = 0; i < table.count; ++i) free(table.entries[i].rel_path);
    free(table.entries);
    return ok;
}

static bool iov_input_fingerprint(const char* game_dir, const char* stock_dir, const char* iov_src,
                                  const char* cjson, const char* merger, const char* base_dir,
                                  char fp[13]) {
    const char* roots[] = { stock_dir, iov_src };
    char digests[5 * 64 + 1];
    for (size_t i = 0; i < sizeof(roots) / sizeof(roots[0]); ++i) {
        if (path_has_symlink_under(game_dir, roots[i]) ||
            !iov_table_fingerprint(roots[i], digests + i * 64)) return false;
    }
    if (!is_regular_non_symlink(cjson) || !ja2c_sha256_file(cjson, digests + 2 * 64) ||
        !is_regular_non_symlink(merger) || !ja2c_sha256_file(merger, digests + 3 * 64)) return false;
    if (base_dir && !path_has_symlink_under(game_dir, base_dir)) {
        if (!iov_table_fingerprint(base_dir, digests + 4 * 64)) return false;
    } else {
        ja2c_sha256_bytes("no-base", sizeof("no-base") - 1, digests + 4 * 64);
    }

    char hash[65];
    ja2c_sha256_bytes(digests, sizeof(digests) - 1, hash);
    memcpy(fp, hash, 12);
    fp[12] = '\0';
    return true;
}

static bool iov_publish_stage(const char* stage, const char* target) {
#if defined(__linux__)
    return renameat2(AT_FDCWD, stage, AT_FDCWD, target, RENAME_NOREPLACE) == 0;
#elif defined(__APPLE__)
    return renamex_np(stage, target, RENAME_EXCL) == 0;
#elif defined(_WIN32)
    return rename(stage, target) == 0;
#else
    return !ja2c_file_exists(target) && !ja2c_is_symlink(target) && rename(stage, target) == 0;
#endif
}

static bool iov_publish_arsenal(const char* stage, const char* target, const char* req_cid) {
    if (!ja2c_is_dir(target) || ja2c_is_symlink(target) || iov_arsenal_ready(target, req_cid))
        return iov_publish_stage(stage, target);

    char broken[JA2C_MAX_PATH];
    int len = snprintf(broken, sizeof(broken), "%s.broken", stage);
    if (len < 0 || (size_t)len >= sizeof(broken) || !iov_publish_stage(target, broken))
        return false;

    if (iov_publish_stage(stage, target)) {
        if (!ja2c_remove_tree(broken))
            fprintf(stderr, "warning: could not remove old IoV arsenal at %s.\n", broken);
        return true;
    }
    if (!iov_publish_stage(broken, target))
        fprintf(stderr, "warning: could not restore old IoV arsenal from %s.\n", broken);
    return false;
}

static void iov_build_arsenal(const char* game_dir, const char* shared, const char* iov_target,
                              const char* stock_dir, const char* iov_src, const char* cjson,
                              const char* merger, const char* base_dir, const char* req_cid) {
    char stage_path[JA2C_MAX_PATH];
    int len = snprintf(stage_path, sizeof(stage_path), "%s/.ja2n-iov-stage.XXXXXX", shared);
    if (len < 0 || (size_t)len >= sizeof(stage_path)) return;
    const char* stage = ja2c_mkdtemp(stage_path);
    if (!stage) return;

    char pool_tmp[JA2C_MAX_PATH], drops_tmp[JA2C_MAX_PATH];
    ja2c_ci_dst(stage, "Pool", pool_tmp, sizeof(pool_tmp));
    ja2c_ci_dst(stage, "Drops", drops_tmp, sizeof(drops_tmp));
    if (pool_tmp[0] && drops_tmp[0]) {
        const char* argv[] = {
            "python3", merger, "--stock-dir", stock_dir, "--iov-dir", iov_src,
            "--out-dir", pool_tmp, "--drops-out", drops_tmp, "--campaigns-json", cjson,
            base_dir ? "--base-data-dir" : NULL, base_dir, NULL
        };
        char output[1];
        int ec = -1;
        int rc = ja2c_run_process(argv, NULL, NULL, output, sizeof(output), &ec);
#ifdef _WIN32
        if ((rc != 0 || ec != 0) && ja2c_remove_tree(pool_tmp) && ja2c_remove_tree(drops_tmp)) {
            argv[0] = "python";
            rc = ja2c_run_process(argv, NULL, NULL, output, sizeof(output), &ec);
        }
#endif
        if (rc == 0 && ec == 0 && iov_arsenal_ready(stage, req_cid) &&
            !path_has_symlink_under(game_dir, iov_target) &&
            iov_publish_arsenal(stage, iov_target, req_cid)) return;
    }
    if (!ja2c_remove_tree(stage)) {
        fprintf(stderr, "warning: could not remove IoV staging directory.\n");
    }
}

static bool is_ub_sector_zip(const char* rel_path, char* out_dat, size_t out_sz) {
    if (!rel_path || strchr(rel_path, '/') || strchr(rel_path, '\\')) return false;
    const char* p = rel_path;
    char r = *p++;
    if ((r < 'A' || r > 'P') && (r < 'a' || r > 'p')) return false;
    if (*p < '1' || *p > '9') return false;
    int col = 0;
    if (*p >= '1' && *p <= '9') {
        col = *p - '0';
        p++;
        if (*p >= '0' && *p <= '9') {
            col = col * 10 + (*p - '0');
            p++;
        }
    }
    if (col < 1 || col > 16) return false;
    if (p[0] == '_' && (p[1] == 'b' || p[1] == 'B') && (p[2] >= '1' && p[2] <= '3')) {
        p += 3;
    }
    if (ja2c_strcasecmp(p, ".zip") != 0) return false;
    if (out_dat && out_sz >= 16) {
        snprintf(out_dat, out_sz, "%.*s.dat", (int)(p - rel_path), rel_path);
    }
    return true;
}

static bool unpack_walk_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)size;
    if (is_dir || is_symlink || strncmp(rel_path, "._", 2) == 0) return true;
    if (strchr(rel_path, '/') != NULL || strchr(rel_path, '\\') != NULL) return true;
    char dat_name[32];
    if (!is_ub_sector_zip(rel_path, dat_name, sizeof(dat_name))) return true;
    const char* camp_maps_dir = (const char*)ud;
    char existing[JA2C_MAX_PATH];
    if (ja2c_ci_find(camp_maps_dir, dat_name, existing, sizeof(existing))) return true;
    Ja2ZipArchive za;
    char zerr[256];
    if (!ja2c_zip_open(&za, full_path, zerr, sizeof(zerr))) return true;
    for (size_t i = 0; i < za.count; ++i) {
        const Ja2ZipEntry* e = &za.entries[i];
        if (e->is_dir || e->is_symlink) continue;
        if (e->name[0] == '\0') continue;
        if (strchr(e->name, '/') != NULL || strchr(e->name, '\\') != NULL || strstr(e->name, "..") != NULL) continue;
        if (ja2c_strcasecmp(e->name, dat_name) != 0) continue;
        if (e->uncomp_size == 0 || e->uncomp_size > 8ULL * 1024ULL * 1024ULL) continue;
        size_t dlen = strlen(camp_maps_dir), nlen = strlen(dat_name);
        if (dlen + 1 + nlen >= JA2C_MAX_PATH) continue;
        char dst[JA2C_MAX_PATH];
        memcpy(dst, camp_maps_dir, dlen);
        dst[dlen] = '/';
        memcpy(dst + dlen + 1, dat_name, nlen + 1);
        if (ja2c_file_exists(dst) || ja2c_is_symlink(dst)) continue;
        uint8_t* buf = NULL;
        if (ja2c_zip_read_entry(&za, e, &buf, zerr, sizeof(zerr))) {
            ja2c_write_file_atomic(dst, buf, (size_t)e->uncomp_size);
            free(buf);
        }
        break;
    }
    ja2c_zip_close(&za);
    return true;
}

static void unpack_ub_zipped_maps(const char* layer, const char* camp_maps_dir) {
    if (!layer || !layer[0] || path_has_symlink_under(layer, camp_maps_dir)) return;
    if (!ja2c_is_dir(camp_maps_dir)) return;
    ja2c_walk_dir(camp_maps_dir, unpack_walk_cb, (void*)camp_maps_dir);
}

static void mount_ub_campaign_maps(VfsMount* mounts, size_t* count, size_t cap, const char* layer, bool is_mod_layer) {
    char ini[JA2C_MAX_PATH], name[128], relative[160], directory[JA2C_MAX_PATH];
    bool has_ini = ja2c_ci_find(layer, "Campaign.ini", ini, sizeof(ini)) &&
                   ja2c_ini_get(ini, "Campaigns", "Current Campaign", name, sizeof(name)) &&
                   *name && strcmp(name, ".") != 0 && strcmp(name, "..") != 0 && !strpbrk(name, "/\\:");

    if (is_mod_layer) {
        char mp[JA2C_MAX_PATH];
        if (ja2c_ci_find(layer, "Campaigns/Unfinished Business/MAPS.SLF", mp, sizeof(mp))) {
            add_mount(mounts, count, cap, mp, "LIBRARY", "Maps");
        }
        if (!has_ini || ja2c_strcasecmp(name, "Unfinished Business") != 0) {
            char ub_camp_dir[JA2C_MAX_PATH];
            if (ja2c_ci_find(layer, "Campaigns/Unfinished Business", ub_camp_dir, sizeof(ub_camp_dir)) && ja2c_is_dir(ub_camp_dir)) {
                unpack_ub_zipped_maps(layer, ub_camp_dir);
                add_mount(mounts, count, cap, ub_camp_dir, "DIRECTORY", "Maps");
            }
        }
    }

    if (has_ini) {
        snprintf(relative, sizeof(relative), "Campaigns/%s", name);
        if (ja2c_ci_find(layer, relative, directory, sizeof(directory)) && ja2c_is_dir(directory)) {
            if (is_mod_layer) {
                unpack_ub_zipped_maps(layer, directory);
                if (ja2c_strcasecmp(name, "Unfinished Business") != 0) {
                    char slf_path[JA2C_MAX_PATH];
                    if (ja2c_ci_find(directory, "MAPS.SLF", slf_path, sizeof(slf_path)))
                        add_mount(mounts, count, cap, slf_path, "LIBRARY", "Maps");
                }
            }
            add_mount(mounts, count, cap, directory, "DIRECTORY", "Maps");
        }
    }
}

static bool mounted_ub_map(const VfsMount* mounts, size_t count, int x, int y) {
    char name[16], relative[24], blocked[16], blocked_relative[24], found[JA2C_MAX_PATH];
    snprintf(name, sizeof(name), "%c%d.dat", 'A' + y - 1, x);
    snprintf(relative, sizeof(relative), "Maps/%s", name);
    snprintf(blocked, sizeof(blocked), "%c%d.nomap", 'A' + y - 1, x);
    snprintf(blocked_relative, sizeof(blocked_relative), "Maps/%s", blocked);
    for (size_t i = 0; i < count; ++i) {
        const VfsMount* mount = &mounts[i];
        const char* entry = strcmp(mount->mount_point, "Maps") == 0 ? blocked : blocked_relative;
        if (strcmp(mount->kind, "DIRECTORY") == 0 && ja2c_ci_find(mount->path, entry, found, sizeof(found)))
            return false;
    }
    for (size_t i = count; i > 0; --i) {
        const VfsMount* mount = &mounts[i - 1];
        if (strcmp(mount->kind, "DIRECTORY") == 0) {
            const char* entry = strcmp(mount->mount_point, "Maps") == 0 ? name : relative;
            if (ja2c_ci_find(mount->path, entry, found, sizeof(found)) && ja2c_file_exists(found))
                return true;
        } else if (ja2c_strcasecmp(ja2c_basename(mount->path), "Maps.slf") == 0) {
            uint8_t* data = NULL;
            const bool exists = ja2c_slf_extract_entry(mount->path, name, &data, NULL);
            free(data);
            if (exists) return true;
        }
    }
    return false;
}

static const char arrival_section[] = "Strategic Gamestart Settings";
static const char grid_section[] = "Tactical Gameplay Settings";
static const char arrival_x[] = "DEFAULT_ARRIVAL_SECTOR_X";
static const char arrival_y[] = "DEFAULT_ARRIVAL_SECTOR_Y";
static const char arrival_grid[] = "INITIAL_MERC_ARRIVAL_LOCATION";

static bool repair_ub_arrival(const char* target, const char* source, const VfsMount* mounts, size_t count) {
    char old_x[32], old_y[32], x[32], y[32], grid[32], old_grid[32];
    /* Earlier launchers could seed UB profiles from JA2's options. Only migrate
       the old pair when that sector is absent and the campaign start is present. */
    if (!ja2c_ini_get(target, arrival_section, arrival_x, old_x, sizeof(old_x)) ||
        !ja2c_ini_get(target, arrival_section, arrival_y, old_y, sizeof(old_y)) ||
        strcmp(old_x, "9") != 0 || strcmp(old_y, "1") != 0 ||
        !ja2c_ini_get(source, arrival_section, arrival_x, x, sizeof(x)) ||
        !ja2c_ini_get(source, arrival_section, arrival_y, y, sizeof(y))) return true;
    const int col = atoi(x), row = atoi(y);
    if (col < 1 || col > 16 || row < 1 || row > 16 || (col == 9 && row == 1) ||
        mounted_ub_map(mounts, count, 9, 1) || !mounted_ub_map(mounts, count, col, row)) return true;

    const char* sections[] = {arrival_section, arrival_section, grid_section};
    const char* keys[] = {arrival_x, arrival_y, arrival_grid};
    const char* values[] = {x, y, grid};
    const bool reset_grid = ja2c_ini_get(target, grid_section, arrival_grid, old_grid, sizeof(old_grid)) &&
        strcmp(old_grid, "4870") == 0 && ja2c_ini_get(source, grid_section, arrival_grid, grid, sizeof(grid));
    return ja2c_ini_set_entries_in_sections(target, sections, keys, values, reset_grid ? 3 : 2);
}

static const char* make_rel(const char* root, const char* full, char* out, size_t outsz) {
    size_t rlen = strlen(root);
    while (rlen > 0 && (root[rlen - 1] == '/' || root[rlen - 1] == '\\')) rlen--;
    if (strncmp(full, root, rlen) == 0 && (full[rlen] == '/' || full[rlen] == '\\')) {
        snprintf(out, outsz, "%s", full + rlen + 1);
    } else {
        snprintf(out, outsz, "%s", full);
    }
    ja2c_normalize_slashes(out);
    return out;
}

static bool copy_ini_file_sections(const char* src_ini, const char* dst_ini, bool is_ub) {
    size_t len = 0;
    char* txt = ja2c_read_file(src_ini, &len);
    if (!txt) return false;
    (void)len;
    char cur_sec[128] = "";
    char* p = txt;
    while (*p) {
        char line_buf[1024];
        size_t i = 0;
        while (*p && *p != '\n' && *p != '\r' && i < sizeof(line_buf) - 1) line_buf[i++] = *p++;
        while (*p && *p != '\n' && *p != '\r') p++;
        line_buf[i] = '\0';
        while (*p == '\r' || *p == '\n') p++;
        char* t = ja2c_trim_inplace(line_buf);
        if (!t[0] || t[0] == ';' || t[0] == '#') continue;
        if (t[0] == '[') {
            char* rb = strchr(t, ']');
            if (rb) { *rb = '\0'; snprintf(cur_sec, sizeof(cur_sec), "%s", ja2c_trim_inplace(t + 1)); }
        } else if (cur_sec[0]) {
            char* eq = strchr(t, '=');
            if (eq) {
                *eq = '\0';
                char* k = ja2c_trim_inplace(t);
                char* v = ja2c_trim_inplace(eq + 1);
                const bool ub_arrival = is_ub &&
                    ((ja2c_strcasecmp(cur_sec, arrival_section) == 0 &&
                      (ja2c_strcasecmp(k, arrival_x) == 0 || ja2c_strcasecmp(k, arrival_y) == 0)) ||
                     (ja2c_strcasecmp(cur_sec, grid_section) == 0 && ja2c_strcasecmp(k, arrival_grid) == 0));
                if (k[0] && !ub_arrival) ja2c_ini_set(dst_ini, cur_sec, k, v);
            }
        }
    }
    free(txt);
    return true;
}

static bool find_layer_ini(const char* game_dir, char layers[][64], size_t count,
                           const char* name, char* result, size_t capacity) {
    for (size_t i = count; i > 0; --i) {
        char layer[JA2C_MAX_PATH];
        if (ja2c_ci_find(game_dir, layers[i - 1], layer, sizeof(layer)) &&
            ja2c_ci_find(layer, name, result, capacity)) return true;
    }
    return false;
}

bool ja2c_prepare_campaign(const char* game_dir, const char* campaign_id, const Ja2Catalog* cat,
                           const char* lang, bool plus_ai, const char* plus_ai_artillery,
                           const Ja2LauncherPrefs* prefs_in, char* out_vfs_path, size_t vfs_sz,
                           char* err, size_t errsz) {
    if (!game_dir || !campaign_id || !cat) {
        if (err && errsz) snprintf(err, errsz, "Invalid prepare arguments");
        return false;
    }
    const Ja2CampaignMeta* camp = ja2c_find_campaign(cat, campaign_id);
    bool in_catalog = camp != NULL;
    bool safe_cid = campaign_id[0] && !strchr(campaign_id, '/') && !strchr(campaign_id, '\\') &&
                    !strchr(campaign_id, ':') && !strstr(campaign_id, "..") && strcmp(campaign_id, ".") != 0;
    const char* req_cid = (in_catalog && safe_cid) ? campaign_id : NULL;
    if (!in_catalog) {
        if (!safe_cid || strlen(campaign_id) >= sizeof(camp->id) || strpbrk(campaign_id, "\r\n")) {
            if (err && errsz) snprintf(err, errsz, "Invalid custom campaign ID");
            return false;
        }
        static const Ja2CampaignMeta custom_campaign = { 0 };
        camp = &custom_campaign;
    }

    Ja2LauncherPrefs prefs;
    if (prefs_in) prefs = *prefs_in;
    else ja2c_load_launcher_prefs(game_dir, &prefs);

    char prof_rel[160], profile[JA2C_MAX_PATH], prof_sg[JA2C_MAX_PATH], shared[JA2C_MAX_PATH], pool[JA2C_MAX_PATH];
    char profiles_dir[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Profiles", profiles_dir, sizeof(profiles_dir));
    ja2c_ci_dst(game_dir, "Profiles/Shared", shared, sizeof(shared));
    ja2c_ci_dst(shared, "UnifiedPool", pool, sizeof(pool));
    bool safe_pool_path = profiles_dir[0] && shared[0] && !path_has_symlink_under(game_dir, pool);
    if (!safe_pool_path) {
        if (err && errsz) snprintf(err, errsz, "Unsafe UnifiedPool symlink path");
        return false;
    }

    snprintf(prof_rel, sizeof(prof_rel), "%s%s", camp->profile_dir[0] ? camp->profile_dir : "Profiles/UserProfile_113", plus_ai ? "_AI" : "");
    ja2c_ci_dst(game_dir, prof_rel, profile, sizeof(profile));
    ja2c_ci_dst(profile, "SavedGames", prof_sg, sizeof(prof_sg));
    ja2c_mkdir_p(prof_sg);

    static const char* const ldirs[4] = { "SavedGames-de", "SavedGames-fr", "SavedGames-pl", "SavedGames-ru" };
    for (int li = 0; li < 4; ++li) {
        char lsg[JA2C_MAX_PATH];
        ja2c_ci_dst(profile, ldirs[li], lsg, sizeof(lsg));
        ja2c_mkdir_p(lsg);
    }

    ja2c_mkdir_p(pool);

    char chosen_iov[JA2C_MAX_PATH] = "";
    {
        char iov_src[JA2C_MAX_PATH], stock_dir[JA2C_MAX_PATH], cjson[JA2C_MAX_PATH];
        char prefix_dir[JA2C_MAX_PATH], merger[JA2C_MAX_PATH], base_dir[JA2C_MAX_PATH], fp[13];
        ja2c_parent_dir(prefix_dir, sizeof(prefix_dir), game_dir);
        if (!ja2c_ci_find(game_dir, "Data", base_dir, sizeof(base_dir)) ||
            path_has_symlink_under(game_dir, base_dir) ||
            !ja2c_is_dir(base_dir)) {
            base_dir[0] = '\0';
        }
        const char* base = base_dir[0] ? base_dir : NULL;
        if (ja2c_ci_find(game_dir, "Data-IoV-Arsenal-Src", iov_src, sizeof(iov_src)) &&
            ja2c_is_dir(iov_src) && !ja2c_is_symlink(iov_src) &&
            ja2c_ci_find(game_dir, "Data-1.13", stock_dir, sizeof(stock_dir)) &&
            ja2c_is_dir(stock_dir) && !ja2c_is_symlink(stock_dir) && !ja2c_is_symlink(prefix_dir) &&
            ja2c_ci_find(prefix_dir, "installer/manifests/campaigns.json", cjson, sizeof(cjson)) &&
            !path_has_symlink_under(prefix_dir, cjson) &&
            ja2c_ci_find(prefix_dir, "tools/iov-arsenal-merge.py", merger, sizeof(merger)) &&
            !path_has_symlink_under(prefix_dir, merger) &&
            iov_input_fingerprint(game_dir, stock_dir, iov_src, cjson, merger, base, fp)) {
            char iov_name[sizeof("IoVArsenal-") + 12], iov_target[JA2C_MAX_PATH];
            snprintf(iov_name, sizeof(iov_name), "IoVArsenal-%s", fp);
            ja2c_ci_dst(shared, iov_name, iov_target, sizeof(iov_target));
            if (!path_has_symlink_under(game_dir, iov_target)) {
                bool ready = iov_arsenal_ready(iov_target, req_cid);
                if (!ready) {
                    iov_build_arsenal(game_dir, shared, iov_target, stock_dir, iov_src, cjson,
                                      merger, base, req_cid);
                    ready = !path_has_symlink_under(game_dir, iov_target) &&
                            iov_arsenal_ready(iov_target, req_cid);
                    if (!ready) fprintf(stderr, "warning: IoV arsenal merge or installation failed.\n");
                }
                if (ready) snprintf(chosen_iov, sizeof(chosen_iov), "%s", iov_target);
            }
        }
    }
    if (!chosen_iov[0]) {
        char iov_fallback[JA2C_MAX_PATH];
        ja2c_ci_dst(shared, "IoVArsenal", iov_fallback, sizeof(iov_fallback));
        if (!path_has_symlink_under(game_dir, iov_fallback) &&
            iov_arsenal_ready(iov_fallback, req_cid))
            snprintf(chosen_iov, sizeof(chosen_iov), "%s", iov_fallback);
    }

    /* Populate shared UnifiedPool from Data-1.13 / Data */
    char pool_items[JA2C_MAX_PATH];
    bool has_pool_items = ja2c_ci_find(pool, "TableData/Items/Items.xml", pool_items, sizeof(pool_items));
    const Ja2Json* policy = cat->raw_campaigns_json ? ja2_json_get(cat->raw_campaigns_json, "unified_pool_policy") : NULL;
    const Ja2Json* pinned = policy ? ja2_json_get(policy, "pinned_paths") : NULL;
    if (pinned && pinned->type == JA2J_ARR) {
        for (size_t i = 0; i < pinned->len; ++i) {
            const char* rel = (pinned->items[i] && pinned->items[i]->type == JA2J_STR) ? pinned->items[i]->sval : NULL;
            if (!rel || !rel[0]) continue;
            if (has_pool_items && ja2c_strncasecmp(rel, "tabledata/items/", 16) == 0) continue;
            char tgt[JA2C_MAX_PATH], s1[JA2C_MAX_PATH], s2[JA2C_MAX_PATH];
            ja2c_ci_dst(pool, rel, tgt, sizeof(tgt));
            const char* src = NULL;
            if (ja2c_ci_find(game_dir, "Data-1.13", s1, sizeof(s1))) {
                char f1[JA2C_MAX_PATH];
                if (ja2c_ci_find(s1, rel, f1, sizeof(f1))) { snprintf(s2, sizeof(s2), "%s", f1); src = s2; }
            }
            if (!src && ja2c_ci_find(game_dir, "Data", s1, sizeof(s1))) {
                char f2[JA2C_MAX_PATH];
                if (ja2c_ci_find(s1, rel, f2, sizeof(f2))) { snprintf(s2, sizeof(s2), "%s", f2); src = s2; }
            }
            if (src) {
                char par[JA2C_MAX_PATH];
                ja2c_parent_dir(par, sizeof(par), tgt);
                if (par[0]) ja2c_mkdir_p(par);
                ja2c_copy_file_atomic(src, tgt);
            }
        }
    }

    bool is_ub = (strcmp(camp->engine, "ja2-ub") == 0);
    VfsMount* mounts = (VfsMount*)calloc(320, sizeof(VfsMount));
    if (!mounts) return false;
    size_t mcount = 0;

    char data_dir[JA2C_MAX_PATH], ub_dir[JA2C_MAX_PATH], ub_gog[JA2C_MAX_PATH], t1[JA2C_MAX_PATH], t2[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Data", data_dir, sizeof(data_dir));
    ja2c_ci_dst(game_dir, "Data-UB", ub_dir, sizeof(ub_dir));
    ja2c_ci_dst(game_dir, "Data-UB-GOG", ub_gog, sizeof(ub_gog));
    bool use_ub_gog = is_ub && ja2c_ci_find(ub_gog, "FACES.SLF", t1, sizeof(t1)) && ja2c_ci_find(ub_gog, "TILESETS.SLF", t2, sizeof(t2));
    add_dir_slfs(mounts, &mcount, 320, use_ub_gog ? ub_gog : data_dir, is_ub && !use_ub_gog);
    if (use_ub_gog) {
        static const char* const lang_slfs[8] = {
            "GERMAN.SLF", "FRENCH.SLF", "POLISH.SLF", "RUSSIAN.SLF",
            "ITALIAN.SLF", "DUTCH.SLF", "SPANISH.SLF", "CHINESE.SLF"
        };
        for (int li = 0; li < 8; ++li) {
            char lslf[JA2C_MAX_PATH];
            if (!ja2c_ci_find(ub_gog, lang_slfs[li], lslf, sizeof(lslf)) &&
                ja2c_ci_find(data_dir, lang_slfs[li], lslf, sizeof(lslf))) {
                add_mount(mounts, &mcount, 320, lslf, "LIBRARY", "");
            }
        }
    }

    char layers[32][64];
    size_t lcount = 0;
    snprintf(layers[lcount++], 64, "Data");
    snprintf(layers[lcount++], 64, "Data-1.13");
    if (is_ub) {
        static const char* const ubs[3] = { "Data-UB-GOG", "Data-UB", "Data" };
        for (int i = 0; i < 3; ++i) {
            char bd[JA2C_MAX_PATH], mp[JA2C_MAX_PATH];
            if (ja2c_ci_find(game_dir, ubs[i], bd, sizeof(bd)) &&
                ja2c_ci_find(bd, "Campaigns/Unfinished Business/MAPS.SLF", mp, sizeof(mp))) {
                add_mount(mounts, &mcount, 320, mp, "LIBRARY", "Maps");
                break;
            }
        }
        add_dir_slfs(mounts, &mcount, 320, ub_dir, false);
        if (use_ub_gog) snprintf(layers[lcount++], 64, "Data-UB-GOG");
        snprintf(layers[lcount++], 64, "Data-UB");
        snprintf(layers[lcount++], 64, "Data-UB/AddOns/Data-UB-1.13");
    }
    add_layer(layers, &lcount, 32, "Data-HudScenery");
    const size_t mod_layer_start = lcount;
    for (size_t i = 0; i < camp->mod_layer_count; ++i) add_layer(layers, &lcount, 32, camp->mod_layers[i]);
    for (size_t i = 0; i < camp->opt_layer_count; ++i) add_layer(layers, &lcount, 32, camp->optional_layers[i]);

    for (size_t i = 0; i < lcount; ++i) {
        char lp[JA2C_MAX_PATH];
        if (!ja2c_ci_find(game_dir, layers[i], lp, sizeof(lp)) || !ja2c_is_dir(lp)) continue;
        if (strcmp(lp, data_dir) != 0 && strcmp(lp, ub_gog) != 0 && (!is_ub || strcmp(lp, ub_dir) != 0)) {
            add_dir_slfs(mounts, &mcount, 320, lp, false);
        }
        add_mount(mounts, &mcount, 320, lp, "DIRECTORY", "");
        if (is_ub) mount_ub_campaign_maps(mounts, &mcount, 320, lp, i >= mod_layer_start);
    }

    if (strcmp(campaign_id, "tc-legion2") == 0) {
        /* The original campaign ships its language data beside Data-Files.
           French has a base-game translation and uses English campaign text. */
        const char* locale = "English";
        if (lang && ja2c_strcasecmp(lang, "de") == 0) locale = "German";
        if (lang && ja2c_strcasecmp(lang, "pl") == 0) locale = "Polish";
        if (lang && ja2c_strcasecmp(lang, "ru") == 0) locale = "Russian";
        char relative[64], directory[JA2C_MAX_PATH];
        snprintf(relative, sizeof(relative), "Data-Legion2-Language/%s", locale);
        bool found = ja2c_ci_find(game_dir, relative, directory, sizeof(directory)) && ja2c_is_dir(directory);
        if (!found && strcmp(locale, "English") != 0)
            found = ja2c_ci_find(game_dir, "Data-Legion2-Language/English", directory, sizeof(directory)) && ja2c_is_dir(directory);
        if (found) add_mount(mounts, &mcount, 320, directory, "DIRECTORY", "");
    }

    char cpool_rel[96], cpool[JA2C_MAX_PATH], cpool_items[JA2C_MAX_PATH];
    snprintf(cpool_rel, sizeof(cpool_rel), "Data-Unified-Pool-%s", campaign_id);
    bool use_campaign_pool = ja2c_ci_find(game_dir, cpool_rel, cpool, sizeof(cpool)) &&
                             ja2c_ci_find(cpool, "TableData/Items/Items.xml", cpool_items, sizeof(cpool_items));
    if (use_campaign_pool) {
        add_mount(mounts, &mcount, 320, cpool, "DIRECTORY", "");
    } else {
        add_mount(mounts, &mcount, 320, pool, "DIRECTORY", "");
        if (chosen_iov[0]) {
            char iov_pool[JA2C_MAX_PATH], iov_drops[JA2C_MAX_PATH], drop_dir[JA2C_MAX_PATH];
            ja2c_ci_dst(chosen_iov, "Pool", iov_pool, sizeof(iov_pool));
            add_mount(mounts, &mcount, 320, iov_pool, "DIRECTORY", "");
            if (safe_cid && ja2c_ci_find(chosen_iov, "Drops", iov_drops, sizeof(iov_drops)) &&
                ja2c_ci_find(iov_drops, campaign_id, drop_dir, sizeof(drop_dir)) &&
                ja2c_is_dir(drop_dir) && !ja2c_is_symlink(drop_dir) &&
                !path_has_symlink_under(game_dir, drop_dir)) {
                add_mount(mounts, &mcount, 320, drop_dir, "DIRECTORY", "");
            }
        }
    }

    char ai_dir[JA2C_MAX_PATH];
    if (plus_ai && ja2c_ci_find(game_dir, "Data-PlusAI", ai_dir, sizeof(ai_dir)) && ja2c_is_dir(ai_dir)) {
        add_dir_slfs(mounts, &mcount, 320, ai_dir, false);
        add_mount(mounts, &mcount, 320, ai_dir, "DIRECTORY", "");
    }

    char vfs_name[96], vfs_path[JA2C_MAX_PATH];
    snprintf(vfs_name, sizeof(vfs_name), "vfs_config.ja2n-%s.ini", campaign_id);
    ja2c_ci_dst(game_dir, vfs_name, vfs_path, sizeof(vfs_path));

    Ja2StrBuf vsb;
    ja2c_sb_init(&vsb);
    ja2c_sb_append(&vsb, "[vfs_config]\r\nPROFILES = ");
    for (size_t i = 0; i < mcount; ++i) ja2c_sb_appendf(&vsb, "layer%zu, ", i);
    ja2c_sb_append(&vsb, "user\r\n");
    char relbuf[JA2C_MAX_PATH];
    for (size_t i = 0; i < mcount; ++i) {
        ja2c_sb_appendf(&vsb,
            "\r\n[PROFILE_layer%zu]\r\nNAME = layer%zu\r\nLOCATIONS = layer%zu\r\n\r\n"
            "[LOC_layer%zu]\r\nTYPE = %s\r\nPATH = %s\r\nMOUNT_POINT = %s\r\n",
            i, i, i, i, mounts[i].kind, make_rel(game_dir, mounts[i].path, relbuf, sizeof(relbuf)), mounts[i].mount_point);
    }
    ja2c_sb_appendf(&vsb,
        "\r\n[PROFILE_user]\r\nNAME = user\r\nLOCATIONS = uprof_root\r\nPROFILE_ROOT = %s\r\n"
        "WRITE = true\r\n\r\n[LOC_uprof_root]\r\nTYPE = DIRECTORY\r\nPATH = \r\nMOUNT_POINT = \r\n",
        make_rel(game_dir, profile, relbuf, sizeof(relbuf)));
    bool v_ok = ja2c_write_file_atomic(vfs_path, vsb.data ? vsb.data : "", vsb.len);
    ja2c_sb_free(&vsb);
    if (!v_ok) {
        if (err && errsz) snprintf(err, errsz, "Failed writing %s", vfs_path);
        free(mounts);
        return false;
    }

    ja2c_sync_native_ini_prefs(game_dir, &prefs);
    char ja2_ini[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Ja2.ini", ja2_ini, sizeof(ja2_ini));
    char saved_resolution[64];
    if ((!ja2c_ini_get(ja2_ini, "Ja2 Settings", "SCREEN_RESOLUTION", saved_resolution, sizeof(saved_resolution)) &&
         !ja2c_set_launcher_resolution(game_dir, ja2c_recommend_resolution(false, 6))) ||
        !ja2c_ini_set(ja2_ini, "Ja2 Settings", "VFS_CONFIG_INI", vfs_name)) {
        if (err && errsz) snprintf(err, errsz, "Failed updating Ja2.ini");
        free(mounts);
        return false;
    }

    static const char* const inis[4] = { "Ja2.ini", "Ja2_sp.ini", "Ja2_Options.INI", "Ja2_Settings.INI" };
    const Ja2Json* preset = cat->raw_campaigns_json ? ja2_json_get(cat->raw_campaigns_json, "unified_gameplay_preset") : NULL;
    for (int f = 0; f < 4; ++f) {
        char tgt[JA2C_MAX_PATH];
        if (f == 0) snprintf(tgt, sizeof(tgt), "%s", ja2_ini);
        else ja2c_ci_dst(profile, inis[f], tgt, sizeof(tgt));
        if (f == 3 && ja2c_file_exists(tgt)) continue;
        if (f == 2) {
            char src_opt[JA2C_MAX_PATH];
            const bool has_source = find_layer_ini(game_dir, layers, lcount, inis[f], src_opt, sizeof(src_opt));
            if (!ja2c_file_exists(tgt)) {
                if (has_source && !ja2c_copy_file_atomic(src_opt, tgt)) {
                    if (err && errsz) snprintf(err, errsz, "Failed creating campaign options");
                    free(mounts);
                    return false;
                }
                if (plus_ai) {
                    char ai_opt[JA2C_MAX_PATH];
                    if (ja2c_ci_find(game_dir, "Data-PlusAI/Ja2_Options.INI", ai_opt, sizeof(ai_opt)))
                        copy_ini_file_sections(ai_opt, tgt, is_ub);
                }
            } else if (is_ub && has_source && !repair_ub_arrival(tgt, src_opt, mounts, mcount)) {
                if (err && errsz) snprintf(err, errsz, "Failed repairing UB start sector");
                free(mounts);
                return false;
            }
        }
        const Ja2Json* fobj = preset ? ja2_json_get(preset, inis[f]) : NULL;
        if (fobj && fobj->type == JA2J_OBJ) {
            for (size_t s = 0; s < fobj->len; ++s) {
                const Ja2Json* sec = fobj->items[s];
                if (!sec || sec->type != JA2J_OBJ) continue;
                for (size_t k = 0; k < sec->len; ++k) {
                    const Ja2Json* kv = sec->items[k];
                    const char* section = fobj->keys[s];
                    const char* key = sec->keys[k];
                    if (f == 0 && ja2c_strcasecmp(section, "Ja2 Settings") == 0 &&
                        (ja2c_strcasecmp(key, "SCREEN_RESOLUTION") == 0 ||
                         ja2c_strcasecmp(key, "CUSTOM_SCREEN_RESOLUTION_X") == 0 ||
                         ja2c_strcasecmp(key, "CUSTOM_SCREEN_RESOLUTION_Y") == 0)) continue;
                    if ((f == 0 && ja2c_strcasecmp(section, "Native") == 0) ||
                        (f == 1 && ja2c_strcasecmp(section, "JA2 Singleplayer Initial Settings") == 0 &&
                         ja2c_strcasecmp(key, "SQUAD_SIZE") == 0)) {
                        char cur[64];
                        if (ja2c_ini_get(tgt, section, key, cur, sizeof(cur))) continue;
                    }
                    const char* sval = kv->type == JA2J_BOOL ? (kv->bval ? "true" : "false") : (kv->sval ? kv->sval : "");
                    ja2c_ini_set(tgt, section, key, sval);
                }
            }
        }
    }

    if (is_ub && camp->ub_opt_count > 0) {
        char opt_ini[JA2C_MAX_PATH], source[JA2C_MAX_PATH];
        ja2c_ci_dst(profile, "UB_Options.ini", opt_ini, sizeof(opt_ini));
        if (!ja2c_file_exists(opt_ini) &&
            find_layer_ini(game_dir, layers, lcount, "UB_Options.ini", source, sizeof(source)) &&
            !ja2c_copy_file_atomic(source, opt_ini)) {
            if (err && errsz) snprintf(err, errsz, "Failed copying UB options");
            free(mounts);
            return false;
        }
        const Ja2Json* ub_secs = cat->raw_campaigns_json ? ja2_json_get(cat->raw_campaigns_json, "ub_option_sections") : NULL;
        for (size_t j = 0; j < camp->ub_opt_count; ++j) {
            const char* sec = ub_secs ? ja2_json_str(ub_secs, camp->ub_opt_keys[j], "Campaign Settings") : "Campaign Settings";
            if (!ja2c_ini_set(opt_ini, sec, camp->ub_opt_keys[j], camp->ub_opt_vals[j])) {
                if (err && errsz) snprintf(err, errsz, "Failed writing UB campaign options");
                free(mounts);
                return false;
            }
        }
    }

    if (plus_ai) {
        char sk_tgt[JA2C_MAX_PATH], ai_sk[JA2C_MAX_PATH];
        ja2c_ci_dst(profile, "Skills_Settings.INI", sk_tgt, sizeof(sk_tgt));
        if (!ja2c_file_exists(sk_tgt) && ja2c_ci_find(game_dir, "Data-PlusAI/Skills_Settings.INI", ai_sk, sizeof(ai_sk))) {
            ja2c_copy_file_atomic(ai_sk, sk_tgt);
        }
        bool full = (plus_ai_artillery && ja2c_strcasecmp(plus_ai_artillery, "full") == 0);
        ja2c_ini_set(sk_tgt, "Radio Operator", "RADIO_OPERATOR_ARTILLERY", "TRUE");
        ja2c_ini_set(sk_tgt, "Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY", full ? "TRUE" : "FALSE");
        ja2c_ini_set(sk_tgt, "Radio Operator", "RADIO_OPERATOR_ARTILLERY_DISTRIBUTED_OVER_TURNS", "TRUE");
        ja2c_ini_set(sk_tgt, "Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY", full ? "60" : "240");
        ja2c_ini_set(sk_tgt, "Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS", full ? "4" : "2");
    }

    if (out_vfs_path && vfs_sz) snprintf(out_vfs_path, vfs_sz, "%s", vfs_path);
    free(mounts);
    return true;
}
