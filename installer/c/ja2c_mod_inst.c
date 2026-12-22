#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif
#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#endif

#include "ja2c_install.h"
#include "ja2c_core.h"
#include "ja2c_json.h"
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif


static void add_search_dir(Ja2SearchDirs* out, const char* dir) {
    if (!out || !dir || !dir[0] || out->count >= 16) return;
    for (size_t i = 0; i < out->count; ++i) {
        if (strcmp(out->dirs[i], dir) == 0) return;
    }
    strncpy(out->dirs[out->count++], dir, JA2C_MAX_PATH - 1);
    out->dirs[out->count - 1][JA2C_MAX_PATH - 1] = '\0';
}

void ja2c_default_mod_search_dirs(Ja2SearchDirs* out, const char* explicit_dir, const char* pkg_root, const char* prefix_dir) {
    if (!out) return;
    out->count = 0;
    char exe_d[JA2C_MAX_PATH], home_d[JA2C_MAX_PATH];
    bool has_exe = ja2c_exe_dir(exe_d, sizeof(exe_d));
    bool has_home = ja2c_home_dir(home_d, sizeof(home_d));
    char cand[JA2C_MAX_PATH];

    if (explicit_dir && explicit_dir[0]) {
        char buf[2048];
        strncpy(buf, explicit_dir, sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = '\0';
        char* line = buf;
        while (line) {
            char* next = strchr(line, '\n');
            if (next) *next++ = '\0';
            if (*line) add_search_dir(out, line);
            line = next;
        }
    }
    const char* env_mods = getenv("JA2N_MODS_DIR");
    if (env_mods && env_mods[0]) add_search_dir(out, env_mods);
    
    if (has_exe) {
        ja2c_path_join(cand, sizeof(cand), exe_d, "../mods");
        add_search_dir(out, cand);
        ja2c_path_join(cand, sizeof(cand), exe_d, "mods");
        add_search_dir(out, cand);
        ja2c_path_join(cand, sizeof(cand), exe_d, "../Resources/mods");
        add_search_dir(out, cand);
    }
    if (pkg_root && pkg_root[0]) {
        ja2c_path_join(cand, sizeof(cand), pkg_root, "mods");
        add_search_dir(out, cand);
    }
    if (prefix_dir && prefix_dir[0]) {
        ja2c_path_join(cand, sizeof(cand), prefix_dir, "mods");
        add_search_dir(out, cand);
        ja2c_path_join(cand, sizeof(cand), prefix_dir, "mods-cache");
        add_search_dir(out, cand);
    }
    if (has_home) {
        ja2c_path_join(cand, sizeof(cand), home_d, "Downloads/ja2-mods");
        add_search_dir(out, cand);
        ja2c_path_join(cand, sizeof(cand), home_d, "Downloads");
        add_search_dir(out, cand);
    }
}

bool ja2c_find_local_mod(const char* archive_name, const Ja2SearchDirs* dirs, uint64_t expected_size, const char* expected_sha256, char* out_path, size_t outsz) {
    if (!archive_name || !archive_name[0] || !dirs || !out_path || outsz == 0) return false;
    for (size_t i = 0; i < dirs->count; ++i) {
        char cand[JA2C_MAX_PATH];
        ja2c_path_join(cand, sizeof(cand), dirs->dirs[i], archive_name);
        if (ja2c_file_exists(cand)) {
            if (expected_size == 0 || ja2c_file_size(cand) == expected_size) {
                if (expected_sha256 && expected_sha256[0]) {
                    char got[65];
                    if (!ja2c_sha256_file(cand, got) || ja2c_strcasecmp(got, expected_sha256) != 0) continue;
                }
                strncpy(out_path, cand, outsz - 1);
                out_path[outsz - 1] = '\0';
                return true;
            }
        }
    }
    return false;
}

bool ja2c_has_offline_all_mods(const Ja2Catalog* cat, const Ja2SearchDirs* dirs) {
    if (!cat || cat->comp_count == 0) return false;
    for (size_t i = 0; i < cat->comp_count; ++i) {
        const Ja2Component* c = &cat->components[i];
        const char* arc = c->download_archive[0] ? c->download_archive : c->archive;
        uint64_t sz = c->download_archive[0] ? c->download_size : c->size;
        const char* sha = c->download_archive[0] ? c->download_sha256 : c->sha256;
        if (arc[0]) {
            char path[JA2C_MAX_PATH];
            if (!ja2c_find_local_mod(arc, dirs, sz, sha, path, sizeof(path)))
                return false;
        }
    }
    return true;
}

typedef struct {
    const char* stage_dir;
    const Ja2HashSet* base_hashes;
    char* err;
    size_t errsz;
    bool failed;
} Stage7zCtx;

static bool is_safe_layer_dir(const char* d) {
    return d && d[0] && strcmp(d, ".") != 0 && !strstr(d, "..") && !strchr(d, '/') && !strchr(d, '\\') && !strchr(d, ':');
}

static bool stage_rel_no_symlink(const char* stage_root, const char* rel, char* out_full, size_t outsz, char* err, size_t errsz) {
    char norm[JA2C_MAX_PATH];
    snprintf(norm, sizeof(norm), "%s", rel ? rel : "");
    for (char* p = norm; *p; ++p) if (*p == '\\') *p = '/';
    if (strchr(norm, ':')) {
        if (err && errsz) snprintf(err, errsz, "Security violation: colon in archive path");
        return false;
    }
    char cur[JA2C_MAX_PATH];
    snprintf(cur, sizeof(cur), "%s", stage_root);
    if (ja2c_is_symlink(cur)) {
        if (err && errsz > 0) snprintf(err, errsz, "Security violation: symlink in archive (%s)", norm);
        return false;
    }
    char* p = norm;
    while (*p) {
        while (*p == '/') ++p;
        if (!*p) break;
        char* sl = strchr(p, '/');
        if (sl) *sl = '\0';
        if (strcmp(p, "..") == 0) {
            if (err && errsz > 0) snprintf(err, errsz, "Security violation: path traversal in archive (%s)", rel ? rel : "");
            return false;
        }
        if (strcmp(p, ".") != 0) {
            char next[JA2C_MAX_PATH];
            if (!ja2c_ci_find(cur, p, next, sizeof(next))) {
                if (err && errsz > 0) snprintf(err, errsz, "Missing archive path: %s", rel ? rel : "");
                return false;
            }
            if (ja2c_is_symlink(next)) {
                if (err && errsz > 0) snprintf(err, errsz, "Security violation: symlink in archive (%s)", norm);
                return false;
            }
            snprintf(cur, sizeof(cur), "%s", next);
        }
        if (!sl) break;
        p = sl + 1;
    }
    snprintf(out_full, outsz, "%s", cur);
    return true;
}

static bool is_safe_stage_rel_path(const char* rel) {
    if (!rel || !*rel || *rel == '/' || strchr(rel, '\\') || strchr(rel, ':')) return false;
    const char* seg = rel;
    for (const char* p = rel;; ++p) {
        if (*p == '/' || !*p) {
            size_t n = (size_t)(p - seg);
            if (!n || (n == 1 && seg[0] == '.') ||
                (n == 2 && seg[0] == '.' && seg[1] == '.')) return false;
#ifdef _WIN32
            if (p[-1] == ' ' || p[-1] == '.') return false;
#endif
            if (!*p) return true;
            seg = p + 1;
        }
    }
}

#ifndef _WIN32
static bool copy_fds(int in_fd, int out_fd) {
    char buf[65536];
    for (;;) {
        ssize_t n = read(in_fd, buf, sizeof(buf));
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) return false;
        if (!n) return true;
        ssize_t off = 0;
        while (off < n) {
            ssize_t w = write(out_fd, buf + off, (size_t)(n - off));
            if (w < 0 && errno == EINTR) continue;
            if (w <= 0) return false;
            off += w;
        }
    }
}
#endif

static bool copy_stage_file(const char* src, const char* dst, const Ja2HashSet* base_hashes,
                            bool check_base_hash, bool* skipped) {
    *skipped = false;
#ifndef _WIN32
    int in_fd = open(src, O_RDONLY | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
    struct stat st;
    if (in_fd < 0) return false;
    if (fstat(in_fd, &st) != 0 || !S_ISREG(st.st_mode)) { close(in_fd); return false; }
#else
    DWORD attr = GetFileAttributesA(src);
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY))) return false;
#endif
    if (check_base_hash && base_hashes && base_hashes->count > 0) {
        char h[65];
        if (ja2c_sha256_file(src, h)) {
            for (size_t j = 0; j < base_hashes->count; ++j) {
                if (ja2c_strcasecmp(base_hashes->hashes[j], h) == 0) {
                    *skipped = true;
#ifndef _WIN32
                    close(in_fd);
#endif
                    return true;
                }
            }
        }
    }
#ifdef _WIN32
    attr = GetFileAttributesA(dst);
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_REPARSE_POINT)) return false;
#endif
    char parent[JA2C_MAX_PATH];
    ja2c_parent_dir(parent, sizeof(parent), dst);
    if (parent[0] && !ja2c_mkdir_p(parent)) {
#ifndef _WIN32
        close(in_fd);
#endif
        return false;
    }
#ifndef _WIN32
    int out_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC | O_NOFOLLOW | O_CLOEXEC, 0644);
    if (out_fd < 0) { close(in_fd); return false; }
    bool ok = copy_fds(in_fd, out_fd);
    if (close(out_fd) != 0) ok = false;
    close(in_fd);
    if (!ok) unlink(dst);
    return ok;
#else
    return ja2c_copy_file_atomic(src, dst);
#endif
}

static bool is_regular_stage_file(const char* path) {
#ifdef _WIN32
    DWORD attr = GetFileAttributesA(path);
    return attr != INVALID_FILE_ATTRIBUTES &&
        !(attr & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DEVICE));
#else
    struct stat st;
    return lstat(path, &st) == 0 && S_ISREG(st.st_mode);
#endif
}

static bool preserve_zip_entry(const char* rel, const char* src, bool is_dir, bool is_symlink,
                               uint64_t size, void* stage) {
    (void)size;
    if (is_symlink) return false;
    if (!is_dir) {
#ifdef _WIN32
        DWORD attr = GetFileAttributesA(src);
        if (attr == INVALID_FILE_ATTRIBUTES) return false;
        if (attr & (FILE_ATTRIBUTE_DEVICE | FILE_ATTRIBUTE_REPARSE_POINT)) return false;
#else
        struct stat st;
        if (lstat(src, &st) != 0) return false;
        if (!S_ISREG(st.st_mode)) return false;
#endif
    }
#ifdef _WIN32
    if (!is_safe_stage_rel_path(rel)) return false;
#else
    if (strchr(rel, '\\')) return false;
#endif
    char dst[JA2C_MAX_PATH];
    if (ja2c_ci_find(stage, rel, dst, sizeof(dst))) return true;
    /* A ZIP file that replaced a directory takes precedence over its old subtree. */
    char prefix[JA2C_MAX_PATH];
    for (const char* slash = strchr(rel, '/'); slash; slash = strchr(slash + 1, '/')) {
        size_t len = (size_t)(slash - rel);
        if (len >= sizeof(prefix)) return false;
        memcpy(prefix, rel, len);
        prefix[len] = '\0';
        if (ja2c_ci_find(stage, prefix, dst, sizeof(dst)) && !ja2c_is_dir(dst)) return true;
    }
    ja2c_ci_dst(stage, rel, dst, sizeof(dst));
    if (!dst[0]) return false;
    if (is_dir) return ja2c_mkdir_p(dst);
    bool skipped;
    return copy_stage_file(src, dst, NULL, false, &skipped);
}

static bool copy_7z_stage_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)size;
    Stage7zCtx* ctx = (Stage7zCtx*)ud;
    if (is_symlink || !is_safe_stage_rel_path(rel_path)) {
        if (ctx->err && ctx->errsz) snprintf(ctx->err, ctx->errsz, "Security violation: unsafe archive path (%s)", rel_path ? rel_path : "");
        ctx->failed = true;
        return false;
    }
    if (is_dir) return true;
    char chk[JA2C_MAX_PATH];
    if (snprintf(chk, sizeof(chk), "%s", rel_path) >= (int)sizeof(chk)) {
        ctx->failed = true;
        return false;
    }
    size_t clen = strlen(chk);
    while (clen > 0 && (chk[clen-1] == ' ' || chk[clen-1] == '.')) chk[--clen] = '\0';
    if (clen >= 4 && (ja2c_strcasecmp(chk + clen - 4, ".exe") == 0 || ja2c_strcasecmp(chk + clen - 4, ".dll") == 0)) {
        if (ctx->err && ctx->errsz) snprintf(ctx->err, ctx->errsz, "Security violation: forbidden file type (%s)", rel_path);
        ctx->failed = true;
        return false;
    }
    if (ja2c_strncasecmp(rel_path, "Data/", 5) == 0 && clen >= 4 && ja2c_strcasecmp(chk + clen - 4, ".slf") == 0) {
        if (ctx->err && ctx->errsz) snprintf(ctx->err, ctx->errsz, "Security violation: .slf inside Data/ subfolder (%s)", rel_path);
        ctx->failed = true;
        return false;
    }
    if (!ctx->stage_dir) {
        if (is_regular_stage_file(full_path)) return true;
        if (ctx->err && ctx->errsz) snprintf(ctx->err, ctx->errsz, "Security violation: non-regular file (%s)", rel_path);
        ctx->failed = true;
        return false;
    }
    bool check_hash = clen >= 4 && (ja2c_strcasecmp(chk + clen - 4, ".slf") == 0 || ja2c_strcasecmp(chk + clen - 4, ".dat") == 0);
    char dst_path[JA2C_MAX_PATH];
    ja2c_ci_dst(ctx->stage_dir, rel_path, dst_path, sizeof(dst_path));
    bool skipped;
    if (!dst_path[0] || !copy_stage_file(full_path, dst_path, ctx->base_hashes, check_hash, &skipped)) {
        if (ctx->err && ctx->errsz) snprintf(ctx->err, ctx->errsz, "Failed to stage file: %s", rel_path);
        ctx->failed = true;
        return false;
    }
    return true;
}

static bool find_converter_at(const char* root, const char* subdir, const char* rel, char* out, size_t outsz) {
    char dir[JA2C_MAX_PATH], path[JA2C_MAX_PATH];
    if (!root[0] || strlen(root) + strlen(subdir) + strlen(rel) + 3 > sizeof(path)) return false;
    ja2c_path_join(dir, sizeof(dir), root, subdir);
    ja2c_path_join(path, sizeof(path), dir, rel);
#ifdef _WIN32
    ja2c_normalize_slashes(path);
#endif
    // Check prefixes before resolving any following path components, including "..".
    for (char* p = path + 1; (p = strchr(p, '/')) != NULL; ++p) {
#ifdef _WIN32
        if (p == path + 2 && path[1] == ':') continue;
#endif
        *p = '\0';
        bool symlink = ja2c_is_symlink(path);
        *p = '/';
        if (symlink) return false;
    }
    if (!ja2c_file_exists(path) || ja2c_is_dir(path) || ja2c_is_symlink(path) || !is_regular_stage_file(path)) return false;
    int n = snprintf(out, outsz, "%s%s", path[0] == '-' ? "./" : "", path);
    return n >= 0 && (size_t)n < outsz;
}

static bool find_converter(const char* rel, const char* game_dir, const Ja2SearchDirs* dirs, char* out, size_t outsz) {
    if (find_converter_at(game_dir, "..", rel, out, outsz)) return true;
    char exe_dir[JA2C_MAX_PATH];
    if (ja2c_exe_dir(exe_dir, sizeof(exe_dir)) &&
        (find_converter_at(exe_dir, "..", rel, out, outsz) ||
         find_converter_at(exe_dir, "../..", rel, out, outsz) ||
         find_converter_at(exe_dir, "../Resources", rel, out, outsz))) return true;
    for (size_t i = 0; dirs && i < dirs->count; ++i) {
        if (find_converter_at(dirs->dirs[i], "", rel, out, outsz) ||
            find_converter_at(dirs->dirs[i], "..", rel, out, outsz)) return true;
    }
    return false;
}

static bool convert_7z_stage(const char* converter, const char* game_dir, const Ja2SearchDirs* dirs,
                            const char* src_root, const char* cand_dir, char* err, size_t errsz) {
    if (!is_safe_stage_rel_path(converter)) {
        if (err && errsz) snprintf(err, errsz, "Unsafe converter path: %s (use the converted .zip archive)", converter);
        return false;
    }
    char path[JA2C_MAX_PATH];
    if (find_converter(converter, game_dir, dirs, path, sizeof(path))) {
        const char* argv[] = {"python3", path, "--src", src_root, "--out", cand_dir, "--force", NULL};
        int ec = -1;
        int rc = ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec);
#ifdef _WIN32
        // The Windows Store alias can start successfully and exit with 9009.
        if (rc != 0 || ec != 0) {
            argv[0] = "python";
            rc = ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec);
        }
#endif
        if (rc == 0 && ec == 0) {
            // A NULL stage destination validates the output in place.
            Stage7zCtx check = {NULL, NULL, err, errsz, false};
            if (ja2c_is_dir(cand_dir) && !ja2c_is_symlink(cand_dir) &&
                ja2c_walk_dir(cand_dir, copy_7z_stage_cb, &check) && !check.failed) return true;
            if (err && errsz && !err[0]) snprintf(err, errsz, "Invalid converter output (use the converted .zip archive)");
            return false;
        }
    }
    if (err && errsz) snprintf(err, errsz, "Converting 1.12 mod requires working Python 3 and %s (or install the converted .zip archive)", converter);
    return false;
}

bool ja2c_install_mod_component(const Ja2Component* comp, const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only, const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    return ja2c_install_mod_component_sha(comp, game_dir, dirs, cache_dir, offline_only, base_hashes, dl_cb, ex_cb, log_cb, userdata, NULL, 0, err, errsz);
}

bool ja2c_install_staged_hud_scenery(const Ja2Component* component, const char* game_dir,
                                    const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
                                    Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    char archive_path[JA2C_MAX_PATH];
    if (!component || !ja2c_find_local_mod(component->archive, dirs, 0, NULL,
                                         archive_path, sizeof(archive_path))) return true;
    if (component->size == 0 || strlen(component->sha256) != 64 || component->download_archive[0] ||
        component->download_url[0] || component->download_size || component->download_sha256[0]) {
        if (err && errsz) snprintf(err, errsz, "HUD scenery archive needs a local size and SHA-256 pin");
        return false;
    }
    if (log_cb) log_cb("Installing shared HUD scenery...", userdata);
    return ja2c_install_mod_component(component, game_dir, dirs, NULL, true, base_hashes,
                                      NULL, NULL, log_cb, userdata, err, errsz);
}

static bool has_complete_legion2_languages(const char* dir) {
    const char* const languages[] = {"English", "German", "Polish", "Russian"};
    char found[JA2C_MAX_PATH], relative[64];
    if (ja2c_is_symlink(dir) || !ja2c_is_dir(dir) ||
        ja2c_ci_find(dir, ".ja2n-legion2-lang-incomplete", found, sizeof(found))) return false;
    for (size_t i = 0; i < sizeof(languages) / sizeof(*languages); ++i) {
        snprintf(relative, sizeof(relative), "%s/NPCData/060.EDT", languages[i]);
        if (!ja2c_ci_find(dir, relative, found, sizeof(found)) || !ja2c_file_size(found)) return false;
        snprintf(relative, sizeof(relative), "%s/NPCData/101.EDT", languages[i]);
        if (!ja2c_ci_find(dir, relative, found, sizeof(found)) || !ja2c_file_size(found)) return false;
    }
    return true;
}

bool ja2c_install_staged_legion2_languages(const Ja2Component* component, const char* game_dir,
                                         const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
                                         Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    return ja2c_install_legion2_languages_from_path(component, NULL, game_dir, dirs, base_hashes,
                                                   log_cb, userdata, err, errsz);
}

bool ja2c_install_legion2_languages_from_path(const Ja2Component* component, const char* explicit_path,
    const char* game_dir, const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
    Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    const char* layer = "Data-Legion2-Language";
    char found[JA2C_MAX_PATH], archive[JA2C_MAX_PATH], dest[JA2C_MAX_PATH];
    if (!component ||
        !ja2c_ci_find(game_dir, "Data-Legion2/scripts/GameInit.lua", found, sizeof(found)) ||
        !ja2c_file_exists(found)) return true;
    if (strlen(game_dir) + 1 + strlen(layer) >= sizeof(dest)) {
        if (err && errsz) snprintf(err, errsz, "Legion 2 language destination path is too long");
        return false;
    }
    if (!ja2c_ci_find(game_dir, layer, dest, sizeof(dest)))
        ja2c_path_join(dest, sizeof(dest), game_dir, layer);
    if (ja2c_is_symlink(dest) || (ja2c_file_exists(dest) && !ja2c_is_dir(dest))) {
        if (err && errsz) snprintf(err, errsz, "Unsafe Legion 2 language destination");
        return false;
    }
    if (has_complete_legion2_languages(dest)) return true;
    if (!explicit_path && !ja2c_find_local_mod(component->archive, dirs, 0, NULL, archive, sizeof(archive))) return true;
    if (!component->size || strlen(component->sha256) != 64 || component->download_archive[0] ||
        component->download_url[0] || component->download_size || component->download_sha256[0]) {
        if (err && errsz) snprintf(err, errsz, "Legion 2 language archive needs a local size and SHA-256 pin");
        return false;
    }

    char stage[JA2C_MAX_PATH], source[JA2C_MAX_PATH];
    if (snprintf(stage, sizeof(stage), "%s/.ja2n-legion2-lang.XXXXXX", game_dir) >= (int)sizeof(stage) ||
        !ja2c_mkdtemp(stage)) {
        if (err && errsz) snprintf(err, errsz, "Cannot stage Legion 2 language data");
        return false;
    }
    if (log_cb) log_cb("Installing original Legion 2 language data...", userdata);
    bool ok = ja2c_install_mod_component_from_path(component, explicit_path, stage, dirs, NULL, true,
        base_hashes, NULL, NULL, log_cb, userdata, NULL, 0, err, errsz);
    if (ok && !(ja2c_ci_find(stage, layer, source, sizeof(source)) && has_complete_legion2_languages(source))) {
        ok = false;
        if (err && errsz) snprintf(err, errsz, "Legion 2 language archive is missing original dialogue data");
    }
    bool keep_stage = false;
    if (ok) {
#ifndef _WIN32
        int game_fd = open(game_dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
        int stage_fd = open(stage, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
        const char* dest_name = ja2c_basename(dest);
        const char* src_name = ja2c_basename(source);
        ok = game_fd >= 0 && stage_fd >= 0 && dest_name[0] && src_name[0];
        if (ok && renameat(stage_fd, src_name, game_fd, dest_name) != 0) {
            int code = errno;
            ok = false;
            if (code == ENOTEMPTY || code == EEXIST) {
                int dest_fd = openat(game_fd, dest_name, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
                struct stat dst_st, mst, ost;
                bool marked = dest_fd >= 0 && fstat(dest_fd, &dst_st) == 0 && S_ISDIR(dst_st.st_mode) &&
                    fstatat(dest_fd, ".ja2n-legion2-lang-incomplete", &mst, AT_SYMLINK_NOFOLLOW) == 0 && S_ISREG(mst.st_mode);
                if (dest_fd >= 0) close(dest_fd);
                if (marked && renameat(game_fd, dest_name, stage_fd, ".old") == 0) {
                    if (fstatat(stage_fd, ".old", &ost, AT_SYMLINK_NOFOLLOW) == 0 && S_ISDIR(ost.st_mode) &&
                        ost.st_dev == dst_st.st_dev && ost.st_ino == dst_st.st_ino)
                        ok = renameat(stage_fd, src_name, game_fd, dest_name) == 0;
                    if (!ok && renameat(stage_fd, ".old", game_fd, dest_name) != 0) keep_stage = true;
                }
            }
        }
        if (stage_fd >= 0) close(stage_fd);
        if (game_fd >= 0) close(game_fd);
#else
        ok = MoveFileExA(source, dest, 0) != 0;
        if (!ok) {
            DWORD code = GetLastError();
            if (code == ERROR_ALREADY_EXISTS || code == ERROR_ACCESS_DENIED) {
                DWORD da = GetFileAttributesA(dest);
                if (da != INVALID_FILE_ATTRIBUTES && (da & FILE_ATTRIBUTE_DIRECTORY) && !(da & FILE_ATTRIBUTE_REPARSE_POINT)) {
                    if (RemoveDirectoryA(dest)) {
                        ok = MoveFileExA(source, dest, 0) != 0;
                        if (!ok) CreateDirectoryA(dest, NULL);
                    } else {
                        char marker[JA2C_MAX_PATH], old_path[JA2C_MAX_PATH];
                        int mn = snprintf(marker, sizeof(marker), "%s\\.ja2n-legion2-lang-incomplete", dest);
                        int on = snprintf(old_path, sizeof(old_path), "%s\\.old", stage);
                        DWORD ma = mn >= 0 && (size_t)mn < sizeof(marker) ? GetFileAttributesA(marker) : INVALID_FILE_ATTRIBUTES;
                        if (ma != INVALID_FILE_ATTRIBUTES && !(ma & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) &&
                            on >= 0 && (size_t)on < sizeof(old_path) && MoveFileExA(dest, old_path, 0)) {
                            DWORD oa = GetFileAttributesA(old_path);
                            if (oa != INVALID_FILE_ATTRIBUTES && (oa & FILE_ATTRIBUTE_DIRECTORY) && !(oa & FILE_ATTRIBUTE_REPARSE_POINT))
                                ok = MoveFileExA(source, dest, 0) != 0;
                            if (!ok && !MoveFileExA(old_path, dest, 0)) keep_stage = true;
                        }
                    }
                }
            }
        }
#endif
    }
    ok = ok && has_complete_legion2_languages(dest);
    if (!ok && err && errsz && !err[0]) snprintf(err, errsz, "Cannot activate Legion 2 language data");
    if (!keep_stage) ja2c_remove_tree(stage);
    return ok;
}

typedef enum {
    ACT7Z_MOVED_DIR = 0,
    ACT7Z_MERGED_DIR,
    ACT7Z_NEW_DIR,
    ACT7Z_NEW_FILE,
    ACT7Z_REPLACED_FILE
} Act7zKind;

typedef struct {
    Act7zKind kind;
    char src_parent[JA2C_MAX_PATH];
    char src_name[128];
    char dst_rel[JA2C_MAX_PATH];
    char bak_name[64];
    bool existed_empty;
} Activated7z;

typedef struct {
    const char* game_dir;
    const char* bak_dir;
    int game_fd;
    int bak_fd;
    uint64_t bak_seq;
    bool rollback_failed;
    Activated7z* items;
    size_t count;
    size_t capacity;
    char* err;
    size_t errsz;
} Activate7zCtx;

JA2C_PRINTF_ATTR(2, 3)
static void set_act_err(Activate7zCtx* ctx, const char* fmt, ...) {
    if (ctx && ctx->err && ctx->errsz && !ctx->err[0]) {
        va_list args;
        va_start(args, fmt);
        vsnprintf(ctx->err, ctx->errsz, fmt, args);
        va_end(args);
    }
}

static bool reserve_7z_undo(Activate7zCtx* ctx) {
    if (ctx->count < ctx->capacity) return true;
    size_t cap = ctx->capacity ? ctx->capacity * 2 : 8;
    if (cap < ctx->capacity || cap > SIZE_MAX / sizeof(*ctx->items)) return false;
    Activated7z* items = realloc(ctx->items, cap * sizeof(*items));
    if (!items) return false;
    ctx->items = items;
    ctx->capacity = cap;
    return true;
}

static bool join_7z_rel(char* out, size_t outsz, const char* prefix, const char* name) {
    if (!name || !name[0]) return false;
    size_t plen = prefix ? strlen(prefix) : 0;
    size_t nlen = strlen(name);
    if (plen == 0) {
        if (nlen >= outsz) return false;
        memcpy(out, name, nlen + 1);
        return true;
    }
    if (plen + 1 + nlen >= outsz) return false;
    memcpy(out, prefix, plen);
    out[plen] = '/';
    memcpy(out + plen + 1, name, nlen + 1);
    return true;
}

#ifdef _WIN32
static bool stage_join(char* out, size_t outsz, const char* dir, const char* name) {
    if (!dir || !name || strlen(dir) + strlen(name) + 2 > outsz) return false;
    ja2c_path_join(out, outsz, dir, name);
    for (char* p = out; *p; ++p) {
        if (*p == '/') *p = '\\';
    }
    return true;
}
#endif

static bool activate_staged_dir(int game_fd, int src_parent_fd, const char* game_dir,
                                const char* src_parent_dir, const char* src_name,
                                const char* dst_name, bool* out_not_empty) {
    if (out_not_empty) *out_not_empty = false;
#ifndef _WIN32
    (void)game_dir; (void)src_parent_dir;
    if (renameat(src_parent_fd, src_name, game_fd, dst_name) == 0) return true;
    if (out_not_empty && (errno == ENOTEMPTY || errno == EEXIST)) *out_not_empty = true;
    return false;
#else
    (void)game_fd; (void)src_parent_fd;
    char src[JA2C_MAX_PATH], dst[JA2C_MAX_PATH];
    if (!stage_join(src, sizeof(src), src_parent_dir, src_name) ||
        !stage_join(dst, sizeof(dst), game_dir, dst_name)) return false;
    if (MoveFileExA(src, dst, 0)) return true;
    DWORD code = GetLastError();
    if (code == ERROR_ALREADY_EXISTS || code == ERROR_ACCESS_DENIED) {
        DWORD attr = GetFileAttributesA(dst);
        if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) &&
            !(attr & FILE_ATTRIBUTE_REPARSE_POINT)) {
            if (RemoveDirectoryA(dst)) {
                if (MoveFileExA(src, dst, 0)) return true;
                CreateDirectoryA(dst, NULL);
            } else if (out_not_empty && GetLastError() == ERROR_DIR_NOT_EMPTY) {
                *out_not_empty = true;
            }
        }
    }
    return false;
#endif
}

static bool rollback_staged_dir(int game_fd, int src_parent_fd, const char* game_dir,
                                const char* src_parent_dir, const char* src_name, const char* dst_name, bool existed_empty) {
#ifndef _WIN32
    (void)game_dir; (void)src_parent_dir;
    if (renameat(game_fd, dst_name, src_parent_fd, src_name) != 0) return false;
    if (existed_empty && mkdirat(game_fd, dst_name, 0755) != 0) return false;
    return true;
#else
    (void)game_fd; (void)src_parent_fd;
    char src[JA2C_MAX_PATH], dst[JA2C_MAX_PATH];
    if (!stage_join(src, sizeof(src), src_parent_dir, src_name) ||
        !stage_join(dst, sizeof(dst), game_dir, dst_name) ||
        !MoveFileExA(dst, src, 0)) return false;
    if (existed_empty && !CreateDirectoryA(dst, NULL)) return false;
    return true;
#endif
}

static bool activate_staged_file(int game_fd, int src_parent_fd, const char* game_dir,
                                 const char* src_parent_dir, const char* src_name, const char* dst_name) {
#ifndef _WIN32
    (void)game_dir; (void)src_parent_dir;
    if (linkat(src_parent_fd, src_name, game_fd, dst_name, 0) == 0) return true;
    int code = errno;
    if (code != EPERM && code != ENOTSUP && code != EOPNOTSUPP && code != EMLINK && code != EXDEV) return false;
    int in_fd = openat(src_parent_fd, src_name, O_RDONLY | O_NOFOLLOW | O_CLOEXEC);
    struct stat st;
    if (in_fd < 0) return false;
    if (fstat(in_fd, &st) != 0 || !S_ISREG(st.st_mode)) { close(in_fd); return false; }
    int out_fd = openat(game_fd, dst_name, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0644);
    if (out_fd < 0) { close(in_fd); return false; }
    bool ok = copy_fds(in_fd, out_fd);
    if (close(out_fd) != 0) ok = false;
    close(in_fd);
    if (!ok) unlinkat(game_fd, dst_name, 0);
    return ok;
#else
    (void)game_fd; (void)src_parent_fd;
    char src[JA2C_MAX_PATH], dst[JA2C_MAX_PATH];
    return stage_join(src, sizeof(src), src_parent_dir, src_name) && stage_join(dst, sizeof(dst), game_dir, dst_name) && MoveFileExA(src, dst, 0) != 0;
#endif
}

#ifndef _WIN32
static bool find_ci_entry_fd(int dir_fd, const char* name, char* out_actual, size_t outsz) {
    int d = openat(dir_fd, ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (d < 0) return false;
    DIR* dir = fdopendir(d);
    if (!dir) { close(d); return false; }
    bool found = false;
    struct dirent* ent;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        if (ja2c_strcasecmp(ent->d_name, name) == 0) {
            size_t len = strlen(ent->d_name);
            if (len < outsz) {
                memcpy(out_actual, ent->d_name, len + 1);
                found = true;
            }
            break;
        }
    }
    closedir(dir);
    return found;
}

static bool open_rel_parent_fd(int game_fd, const char* dst_rel, int* out_parent_fd, const char** out_base) {
    const char* p = dst_rel;
    int cur = dup(game_fd);
    if (cur < 0) return false;
    for (;;) {
        const char* sl = strchr(p, '/');
        if (!sl) {
            *out_parent_fd = cur;
            *out_base = p;
            return p[0] != '\0';
        }
        size_t seglen = (size_t)(sl - p);
        char seg[JA2C_MAX_PATH];
        if (seglen == 0 || seglen >= sizeof(seg)) { close(cur); return false; }
        memcpy(seg, p, seglen);
        seg[seglen] = '\0';
        int next = openat(cur, seg, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        close(cur);
        if (next < 0) return false;
        cur = next;
        p = sl + 1;
    }
}

static bool backup_and_replace_file_posix(Activate7zCtx* ctx, int src_fd, const char* src_name,
                                          int dst_fd, const char* dst_name, const char* dst_rel) {
    if (!reserve_7z_undo(ctx) || strlen(dst_rel) >= sizeof(ctx->items[0].dst_rel)) return false;
    struct stat dst_st, bak_st;
    if (fstatat(dst_fd, dst_name, &dst_st, AT_SYMLINK_NOFOLLOW) != 0 || !S_ISREG(dst_st.st_mode)) {
        set_act_err(ctx, "Unsafe destination for mod layer: %s", dst_rel);
        return false;
    }
    char bak_name[64];
    int bn = snprintf(bak_name, sizeof(bak_name), "b%llu", (unsigned long long)++ctx->bak_seq);
    if (bn < 0 || (size_t)bn >= sizeof(bak_name)) return false;
    if (renameat(dst_fd, dst_name, ctx->bak_fd, bak_name) != 0) return false;
    if (fstatat(ctx->bak_fd, bak_name, &bak_st, AT_SYMLINK_NOFOLLOW) != 0 || !S_ISREG(bak_st.st_mode) ||
        bak_st.st_dev != dst_st.st_dev || bak_st.st_ino != dst_st.st_ino) {
        if (renameat(ctx->bak_fd, bak_name, dst_fd, dst_name) != 0) ctx->rollback_failed = true;
        return false;
    }
    if (!activate_staged_file(dst_fd, src_fd, NULL, NULL, src_name, dst_name)) {
        if (renameat(ctx->bak_fd, bak_name, dst_fd, dst_name) != 0) ctx->rollback_failed = true;
        return false;
    }
    Activated7z* item = &ctx->items[ctx->count++];
    memset(item, 0, sizeof(*item));
    item->kind = ACT7Z_REPLACED_FILE;
    memcpy(item->dst_rel, dst_rel, strlen(dst_rel) + 1);
    memcpy(item->bak_name, bak_name, strlen(bak_name) + 1);
    return true;
}

static bool merge_7z_dir_posix(Activate7zCtx* ctx, int src_fd, int dst_fd,
                               const char* dst_rel_prefix, int depth) {
    if (depth > 64) {
        set_act_err(ctx, "Directory nesting too deep in mod layer: %s", dst_rel_prefix);
        return false;
    }
    int sdup = dup(src_fd);
    if (sdup < 0) return false;
    DIR* dir = fdopendir(sdup);
    if (!dir) { close(sdup); return false; }
    bool ok = true;
    for (;;) {
        errno = 0;
        struct dirent* ent = readdir(dir);
        if (!ent) { if (errno) ok = false; break; }
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        struct stat sst;
        if (fstatat(src_fd, ent->d_name, &sst, AT_SYMLINK_NOFOLLOW) != 0 ||
            (!S_ISDIR(sst.st_mode) && !S_ISREG(sst.st_mode))) {
            set_act_err(ctx, "Security violation: unsafe entry in staged layer (%s)", ent->d_name);
            ok = false; break;
        }
        char existing[JA2C_MAX_PATH];
        const char* child_dst_name = find_ci_entry_fd(dst_fd, ent->d_name, existing, sizeof(existing)) ? existing : ent->d_name;
        char child_rel[JA2C_MAX_PATH];
        if (!join_7z_rel(child_rel, sizeof(child_rel), dst_rel_prefix, child_dst_name) ||
            strlen(child_rel) >= sizeof(ctx->items[0].dst_rel)) {
            ok = false; break;
        }
        struct stat dst_st;
        bool exists = false;
        if (fstatat(dst_fd, child_dst_name, &dst_st, AT_SYMLINK_NOFOLLOW) == 0) {
            exists = true;
            if ((S_ISDIR(sst.st_mode) && !S_ISDIR(dst_st.st_mode)) ||
                (S_ISREG(sst.st_mode) && !S_ISREG(dst_st.st_mode))) {
                set_act_err(ctx, "Unsafe destination for mod layer: %s", child_rel);
                ok = false; break;
            }
        } else if (errno != ENOENT) {
            ok = false; break;
        }
        if (S_ISDIR(sst.st_mode)) {
            if (!exists) {
                if (!reserve_7z_undo(ctx) || mkdirat(dst_fd, child_dst_name, 0755) != 0) { ok = false; break; }
                Activated7z* item = &ctx->items[ctx->count++];
                memset(item, 0, sizeof(*item));
                item->kind = ACT7Z_NEW_DIR;
                memcpy(item->dst_rel, child_rel, strlen(child_rel) + 1);
            }
            int src_sub = openat(src_fd, ent->d_name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
            int dst_sub = src_sub >= 0 ? openat(dst_fd, child_dst_name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC) : -1;
            if (src_sub < 0 || dst_sub < 0) {
                if (src_sub >= 0) close(src_sub);
                if (dst_sub >= 0) close(dst_sub);
                set_act_err(ctx, "Unsafe destination for mod layer: %s", child_rel);
                ok = false; break;
            }
            bool sub_ok = merge_7z_dir_posix(ctx, src_sub, dst_sub, child_rel, depth + 1);
            close(src_sub);
            close(dst_sub);
            if (!sub_ok) { ok = false; break; }
        } else {
            if (!exists) {
                if (!reserve_7z_undo(ctx) ||
                    !activate_staged_file(dst_fd, src_fd, NULL, NULL, ent->d_name, child_dst_name)) {
                    ok = false; break;
                }
                Activated7z* item = &ctx->items[ctx->count++];
                memset(item, 0, sizeof(*item));
                item->kind = ACT7Z_NEW_FILE;
                memcpy(item->dst_rel, child_rel, strlen(child_rel) + 1);
            } else if (!backup_and_replace_file_posix(ctx, src_fd, ent->d_name, dst_fd, child_dst_name, child_rel)) {
                ok = false; break;
            }
        }
    }
    closedir(dir);
    return ok;
}
#else
static bool backup_and_replace_file_win(Activate7zCtx* ctx, const char* src_dir, const char* src_name,
                                        const char* dst_dir, const char* dst_name, const char* dst_rel) {
    if (!reserve_7z_undo(ctx) || strlen(dst_rel) >= sizeof(ctx->items[0].dst_rel)) return false;
    char dst[JA2C_MAX_PATH], bak[JA2C_MAX_PATH];
    if (!stage_join(dst, sizeof(dst), dst_dir, dst_name)) return false;
    DWORD attr = GetFileAttributesA(dst);
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))) {
        set_act_err(ctx, "Unsafe destination for mod layer: %s", dst_rel);
        return false;
    }
    char bak_name[64];
    int bn = snprintf(bak_name, sizeof(bak_name), "b%llu", (unsigned long long)++ctx->bak_seq);
    if (bn < 0 || (size_t)bn >= sizeof(bak_name) || !stage_join(bak, sizeof(bak), ctx->bak_dir, bak_name)) return false;
    if (!MoveFileExA(dst, bak, 0)) return false;
    if (!activate_staged_file(-1, -1, dst_dir, src_dir, src_name, dst_name)) {
        if (!MoveFileExA(bak, dst, 0)) ctx->rollback_failed = true;
        return false;
    }
    Activated7z* item = &ctx->items[ctx->count++];
    memset(item, 0, sizeof(*item));
    item->kind = ACT7Z_REPLACED_FILE;
    memcpy(item->dst_rel, dst_rel, strlen(dst_rel) + 1);
    memcpy(item->bak_name, bak_name, strlen(bak_name) + 1);
    return true;
}

static bool merge_7z_dir_win(Activate7zCtx* ctx, const char* src_dir, const char* dst_dir,
                             const char* dst_rel_prefix, int depth) {
    if (depth > 64) {
        set_act_err(ctx, "Directory nesting too deep in mod layer: %s", dst_rel_prefix);
        return false;
    }
    char pattern[JA2C_MAX_PATH];
    if (!stage_join(pattern, sizeof(pattern), src_dir, "*")) return false;
    WIN32_FIND_DATAA data;
    HANDLE h = FindFirstFileA(pattern, &data);
    if (h == INVALID_HANDLE_VALUE) return GetLastError() == ERROR_FILE_NOT_FOUND;
    bool ok = true;
    do {
        if (strcmp(data.cFileName, ".") == 0 || strcmp(data.cFileName, "..") == 0) continue;
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
            set_act_err(ctx, "Security violation: symlink in staged layer (%s)", data.cFileName);
            ok = false; break;
        }
        bool src_is_dir = (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        char child_src[JA2C_MAX_PATH], child_dst[JA2C_MAX_PATH], child_rel[JA2C_MAX_PATH];
        if (!stage_join(child_src, sizeof(child_src), src_dir, data.cFileName) ||
            !stage_join(child_dst, sizeof(child_dst), dst_dir, data.cFileName) ||
            !join_7z_rel(child_rel, sizeof(child_rel), dst_rel_prefix, data.cFileName) ||
            strlen(child_rel) >= sizeof(ctx->items[0].dst_rel)) {
            ok = false; break;
        }
        DWORD dattr = GetFileAttributesA(child_dst);
        bool exists = (dattr != INVALID_FILE_ATTRIBUTES);
        if (!exists && GetLastError() != ERROR_FILE_NOT_FOUND && GetLastError() != ERROR_PATH_NOT_FOUND) {
            ok = false; break;
        }
        if (exists) {
            bool dst_is_dir = (dattr & FILE_ATTRIBUTE_DIRECTORY) != 0;
            if ((dattr & FILE_ATTRIBUTE_REPARSE_POINT) != 0 || dst_is_dir != src_is_dir) {
                set_act_err(ctx, "Unsafe destination for mod layer: %s", child_rel);
                ok = false; break;
            }
        }
        if (src_is_dir) {
            if (!exists) {
                if (!reserve_7z_undo(ctx) || !CreateDirectoryA(child_dst, NULL)) { ok = false; break; }
                Activated7z* item = &ctx->items[ctx->count++];
                memset(item, 0, sizeof(*item));
                item->kind = ACT7Z_NEW_DIR;
                memcpy(item->dst_rel, child_rel, strlen(child_rel) + 1);
            }
            if (!merge_7z_dir_win(ctx, child_src, child_dst, child_rel, depth + 1)) { ok = false; break; }
        } else {
            if (!exists) {
                if (!reserve_7z_undo(ctx) ||
                    !activate_staged_file(-1, -1, dst_dir, src_dir, data.cFileName, data.cFileName)) {
                    ok = false; break;
                }
                Activated7z* item = &ctx->items[ctx->count++];
                memset(item, 0, sizeof(*item));
                item->kind = ACT7Z_NEW_FILE;
                memcpy(item->dst_rel, child_rel, strlen(child_rel) + 1);
            } else if (!backup_and_replace_file_win(ctx, src_dir, data.cFileName, dst_dir, data.cFileName, child_rel)) {
                ok = false; break;
            }
        }
    } while (FindNextFileA(h, &data));
    if (ok && GetLastError() != ERROR_NO_MORE_FILES) ok = false;
    FindClose(h);
    return ok;
}
#endif

static bool activate_7z_item(Activate7zCtx* ctx, const char* parent, const char* src_name,
                             const char* requested, bool is_dir) {
    char found[JA2C_MAX_PATH];
    if (!is_safe_layer_dir(requested) || strlen(src_name) >= sizeof(ctx->items[0].src_name) ||
        strlen(parent) >= sizeof(ctx->items[0].src_parent)) goto unsafe;
    const char* dst_name = requested;
    if (ja2c_ci_find(ctx->game_dir, requested, found, sizeof(found))) dst_name = ja2c_basename(found);
    if (!is_safe_layer_dir(dst_name) || strlen(dst_name) >= sizeof(ctx->items[0].dst_rel)) goto unsafe;
    for (size_t i = 0; i < ctx->count; ++i) {
        if (strchr(ctx->items[i].dst_rel, '/') == NULL &&
            ja2c_strcasecmp(ctx->items[i].dst_rel, dst_name) == 0) goto unsafe;
    }
    bool dst_exists = false;
#ifndef _WIN32
    struct stat st;
    if (fstatat(ctx->game_fd, dst_name, &st, AT_SYMLINK_NOFOLLOW) == 0) {
        if ((is_dir && !S_ISDIR(st.st_mode)) || (!is_dir && !S_ISREG(st.st_mode))) goto unsafe;
        dst_exists = true;
    } else if (errno != ENOENT) goto unsafe;
    int parent_fd = open(parent, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (parent_fd < 0) goto failed;
#else
    char dst[JA2C_MAX_PATH], src_path[JA2C_MAX_PATH];
    if (!stage_join(dst, sizeof(dst), ctx->game_dir, dst_name) ||
        !stage_join(src_path, sizeof(src_path), parent, src_name)) goto unsafe;
    DWORD attr = GetFileAttributesA(dst);
    if (attr != INVALID_FILE_ATTRIBUTES) {
        bool dst_is_dir = (attr & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if ((attr & FILE_ATTRIBUTE_REPARSE_POINT) || dst_is_dir != is_dir) goto unsafe;
        dst_exists = true;
    } else if (GetLastError() != ERROR_FILE_NOT_FOUND && GetLastError() != ERROR_PATH_NOT_FOUND) goto unsafe;
    int parent_fd = -1;
#endif
    if (is_dir) {
        if (!reserve_7z_undo(ctx)) {
#ifndef _WIN32
            close(parent_fd);
#endif
            goto failed;
        }
        bool not_empty = false;
        if (activate_staged_dir(ctx->game_fd, parent_fd, ctx->game_dir, parent, src_name, dst_name, &not_empty)) {
#ifndef _WIN32
            close(parent_fd);
#endif
            Activated7z* item = &ctx->items[ctx->count++];
            memset(item, 0, sizeof(*item));
            item->kind = ACT7Z_MOVED_DIR;
            memcpy(item->src_parent, parent, strlen(parent) + 1);
            memcpy(item->src_name, src_name, strlen(src_name) + 1);
            memcpy(item->dst_rel, dst_name, strlen(dst_name) + 1);
            item->existed_empty = dst_exists;
            return true;
        }
        if (!dst_exists || !not_empty) {
#ifndef _WIN32
            close(parent_fd);
#endif
            goto failed;
        }
        Activated7z* item = &ctx->items[ctx->count++];
        memset(item, 0, sizeof(*item));
        item->kind = ACT7Z_MERGED_DIR;
        memcpy(item->dst_rel, dst_name, strlen(dst_name) + 1);
#ifndef _WIN32
        int src_sub = openat(parent_fd, src_name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        close(parent_fd);
        int dst_sub = src_sub >= 0 ? openat(ctx->game_fd, dst_name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC) : -1;
        if (src_sub < 0 || dst_sub < 0) {
            if (src_sub >= 0) close(src_sub);
            if (dst_sub >= 0) close(dst_sub);
            goto unsafe;
        }
        bool mok = merge_7z_dir_posix(ctx, src_sub, dst_sub, dst_name, 0);
        close(src_sub);
        close(dst_sub);
        if (!mok) goto failed;
        return true;
#else
        if (!merge_7z_dir_win(ctx, src_path, dst, dst_name, 0)) goto failed;
        return true;
#endif
    } else {
        if (!dst_exists) {
            if (!reserve_7z_undo(ctx)) {
#ifndef _WIN32
                close(parent_fd);
#endif
                goto failed;
            }
            bool ok = activate_staged_file(ctx->game_fd, parent_fd, ctx->game_dir, parent, src_name, dst_name);
#ifndef _WIN32
            close(parent_fd);
#endif
            if (!ok) goto failed;
            Activated7z* item = &ctx->items[ctx->count++];
            memset(item, 0, sizeof(*item));
            item->kind = ACT7Z_NEW_FILE;
            memcpy(item->dst_rel, dst_name, strlen(dst_name) + 1);
            return true;
        }
#ifndef _WIN32
        bool ok = backup_and_replace_file_posix(ctx, parent_fd, src_name, ctx->game_fd, dst_name, dst_name);
        close(parent_fd);
        if (!ok) goto failed;
        return true;
#else
        if (!backup_and_replace_file_win(ctx, parent, src_name, ctx->game_dir, dst_name, dst_name)) goto failed;
        return true;
#endif
    }
unsafe:
    set_act_err(ctx, "Unsafe destination for mod layer: %s", requested);
    return false;
failed:
    set_act_err(ctx, "Failed activating mod layer: %s", requested);
    return false;
}

static void rollback_7z(Activate7zCtx* ctx) {
    while (ctx->count) {
        Activated7z* item = &ctx->items[--ctx->count];
        switch (item->kind) {
            case ACT7Z_MOVED_DIR: {
#ifndef _WIN32
                int parent_fd = open(item->src_parent, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
                if (parent_fd < 0) { ctx->rollback_failed = true; break; }
                if (!rollback_staged_dir(ctx->game_fd, parent_fd, ctx->game_dir,
                                         item->src_parent, item->src_name, item->dst_rel, item->existed_empty)) {
                    ctx->rollback_failed = true;
                }
                close(parent_fd);
#else
                if (!rollback_staged_dir(ctx->game_fd, -1, ctx->game_dir,
                                         item->src_parent, item->src_name, item->dst_rel, item->existed_empty)) {
                    ctx->rollback_failed = true;
                }
#endif
                break;
            }
            case ACT7Z_MERGED_DIR:
                break;
            case ACT7Z_NEW_FILE: {
#ifndef _WIN32
                int dir_fd = -1;
                const char* base = NULL;
                if (!open_rel_parent_fd(ctx->game_fd, item->dst_rel, &dir_fd, &base)) {
                    ctx->rollback_failed = true;
                    break;
                }
                if (unlinkat(dir_fd, base, 0) != 0 && errno != ENOENT) ctx->rollback_failed = true;
                close(dir_fd);
#else
                char dst[JA2C_MAX_PATH];
                if (!stage_join(dst, sizeof(dst), ctx->game_dir, item->dst_rel) ||
                    (!DeleteFileA(dst) && GetLastError() != ERROR_FILE_NOT_FOUND)) ctx->rollback_failed = true;
#endif
                break;
            }
            case ACT7Z_NEW_DIR: {
#ifndef _WIN32
                int dir_fd = -1;
                const char* base = NULL;
                if (!open_rel_parent_fd(ctx->game_fd, item->dst_rel, &dir_fd, &base)) {
                    ctx->rollback_failed = true;
                    break;
                }
                if (unlinkat(dir_fd, base, AT_REMOVEDIR) != 0 && errno != ENOENT) ctx->rollback_failed = true;
                close(dir_fd);
#else
                char dst[JA2C_MAX_PATH];
                if (!stage_join(dst, sizeof(dst), ctx->game_dir, item->dst_rel) ||
                    (!RemoveDirectoryA(dst) && GetLastError() != ERROR_FILE_NOT_FOUND)) ctx->rollback_failed = true;
#endif
                break;
            }
            case ACT7Z_REPLACED_FILE: {
#ifndef _WIN32
                int dir_fd = -1;
                const char* base = NULL;
                if (!open_rel_parent_fd(ctx->game_fd, item->dst_rel, &dir_fd, &base)) {
                    ctx->rollback_failed = true;
                    break;
                }
                if (renameat(ctx->bak_fd, item->bak_name, dir_fd, base) != 0) ctx->rollback_failed = true;
                close(dir_fd);
#else
                char bak[JA2C_MAX_PATH], dst[JA2C_MAX_PATH];
                if (!stage_join(bak, sizeof(bak), ctx->bak_dir, item->bak_name) ||
                    !stage_join(dst, sizeof(dst), ctx->game_dir, item->dst_rel) ||
                    !MoveFileExA(bak, dst, MOVEFILE_REPLACE_EXISTING)) ctx->rollback_failed = true;
#endif
                break;
            }
        }
    }
}

static bool activate_7z_root(Activate7zCtx* ctx, const char* parent) {
#ifndef _WIN32
    int fd = open(parent, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (fd < 0) return false;
    int cand_dup = dup(fd);
    if (cand_dup < 0) { close(fd); return false; }
    DIR* dir = fdopendir(cand_dup);
    if (!dir) { close(cand_dup); close(fd); return false; }
    bool ok = true;
    for (;;) {
        errno = 0;
        struct dirent* ent = readdir(dir);
        if (!ent) { if (errno) ok = false; break; }
        if (!strcmp(ent->d_name, ".") || !strcmp(ent->d_name, "..")) continue;
        struct stat st;
        if (fstatat(fd, ent->d_name, &st, AT_SYMLINK_NOFOLLOW) != 0 ||
            (!S_ISDIR(st.st_mode) && !S_ISREG(st.st_mode)) ||
            !activate_7z_item(ctx, parent, ent->d_name, ent->d_name, S_ISDIR(st.st_mode))) { ok = false; break; }
    }
    closedir(dir);
    close(fd);
    return ok;
#else
    char pattern[JA2C_MAX_PATH];
    if (!stage_join(pattern, sizeof(pattern), parent, "*")) return false;
    WIN32_FIND_DATAA data;
    HANDLE h = FindFirstFileA(pattern, &data);
    if (h == INVALID_HANDLE_VALUE) return GetLastError() == ERROR_FILE_NOT_FOUND;
    bool ok = true;
    do {
        if (!strcmp(data.cFileName, ".") || !strcmp(data.cFileName, "..")) continue;
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
            !activate_7z_item(ctx, parent, data.cFileName, data.cFileName, (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)) { ok = false; break; }
    } while (FindNextFileA(h, &data));
    if (ok && GetLastError() != ERROR_NO_MORE_FILES) ok = false;
    FindClose(h);
    return ok;
#endif
}

bool ja2c_install_mod_component_sha(const Ja2Component* comp, const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only, const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata, char* out_sha, size_t out_sha_sz, char* err, size_t errsz) {
    return ja2c_install_mod_component_from_path(comp, NULL, game_dir, dirs, cache_dir, offline_only,
        base_hashes, dl_cb, ex_cb, log_cb, userdata, out_sha, out_sha_sz, err, errsz);
}

bool ja2c_install_mod_component_from_path(const Ja2Component* comp, const char* explicit_path,
    const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only,
    const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb,
    Ja2LogCb log_cb, void* userdata, char* out_sha, size_t out_sha_sz, char* err, size_t errsz) {
    const char* arch = comp->download_archive[0] ? comp->download_archive : comp->archive;
    const char* url = comp->download_url;
    uint64_t sz = comp->download_size ? comp->download_size : comp->size;
    const char* sha = comp->download_sha256[0] ? comp->download_sha256 : comp->sha256;
    const char* matched_sha = sha;

    char mod_path[JA2C_MAX_PATH];
    const char* format_path = mod_path;
    bool found = false;
    if (explicit_path) {
        if (strlen(explicit_path) < sizeof(mod_path) && !ja2c_is_symlink(explicit_path)) {
            uint64_t size = ja2c_file_size(explicit_path);
            char digest[65];
            if (size && ja2c_sha256_file(explicit_path, digest)) {
                if (arch[0] && strlen(sha) == 64 && (!sz || size == sz) &&
                    ja2c_strcasecmp(digest, sha) == 0) {
                    format_path = arch;
                    found = true;
                } else if (comp->archive[0] && strlen(comp->sha256) == 64 &&
                           (!comp->size || size == comp->size) && ja2c_strcasecmp(digest, comp->sha256) == 0) {
                    format_path = comp->archive;
                    matched_sha = comp->sha256;
                    found = true;
                }
            }
        }
        if (!found) {
            if (err && errsz) snprintf(err, errsz, "Explicit mod archive mismatch for %s: expected a non-symlink file matching the pinned SHA-256 and any specified size", comp->id);
            return false;
        }
        snprintf(mod_path, sizeof(mod_path), "%s", explicit_path);
    }
    if (!found) found = ja2c_find_local_mod(arch, dirs, sz, sha, mod_path, sizeof(mod_path));
    if (!found && comp->archive[0] && strcmp(arch, comp->archive) != 0) {
        found = ja2c_find_local_mod(comp->archive, dirs, comp->size, comp->sha256, mod_path, sizeof(mod_path));
        if (found) matched_sha = comp->sha256;
    }
    if (!found && cache_dir && cache_dir[0]) {
        Ja2SearchDirs cdirs;
        cdirs.count = 0;
        add_search_dir(&cdirs, cache_dir);
        found = ja2c_find_local_mod(arch, &cdirs, sz, sha, mod_path, sizeof(mod_path));
        if (!found && comp->archive[0] && strcmp(arch, comp->archive) != 0) {
            found = ja2c_find_local_mod(comp->archive, &cdirs, comp->size, comp->sha256, mod_path, sizeof(mod_path));
            if (found) matched_sha = comp->sha256;
        }
    }

    bool downloaded_temp = false;
    char dl_dir[JA2C_MAX_PATH] = {0};
    if (!found) {
        if (offline_only || !url[0]) {
            if (err && errsz > 0) snprintf(err, errsz, "Mod archive not available locally: %s", arch);
            return false;
        }
        if (log_cb) log_cb("Downloading mod...", userdata);
        if (cache_dir && cache_dir[0]) {
            ja2c_mkdir_p(cache_dir);
            ja2c_path_join(mod_path, sizeof(mod_path), cache_dir, arch);
        } else {
            snprintf(dl_dir, sizeof(dl_dir), "%s/.ja2n-dl", game_dir);
            ja2c_mkdir_p(dl_dir);
            ja2c_path_join(mod_path, sizeof(mod_path), dl_dir, arch);
            downloaded_temp = true;
        }
        if (!ja2c_download_verified(url, mod_path, sz, sha, dl_cb, userdata, err, errsz)) {
            if (downloaded_temp) remove(mod_path);
            if (dl_dir[0]) ja2c_remove_tree(dl_dir);
            return false;
        }
    } else {
        if (log_cb) log_cb("Found local mod archive.", userdata);
    }

    size_t len = strlen(format_path);
    bool is_7z = (len >= 3 && ja2c_strcasecmp(format_path + len - 3, ".7z") == 0);
    bool existed[16] = {0};
    char ex_paths[16][JA2C_MAX_PATH];
    for (size_t l = 0; !is_7z && l < 16 && comp->layers[l][0]; ++l) {
        if (ja2c_strncasecmp(comp->layers[l], "Data", 4) == 0) {
            existed[l] = ja2c_ci_find(game_dir, comp->layers[l], ex_paths[l], sizeof(ex_paths[l]));
        }
    }
    char target_layer_name[64] = "";
    bool target_existed = true;
    bool extra_existed[16] = {0};
    if (comp->target_dir[0]) {
        snprintf(target_layer_name, sizeof(target_layer_name), "%s", comp->target_dir);
    } else if (comp->archive_subpath[0]) {
        char sub_norm[256];
        snprintf(sub_norm, sizeof(sub_norm), "%s", comp->archive_subpath);
        for (char* p = sub_norm; *p; ++p) if (*p == '\\') *p = '/';
        snprintf(target_layer_name, sizeof(target_layer_name), "%s", ja2c_basename(sub_norm));
    }
    if (!is_7z && target_layer_name[0] && is_safe_layer_dir(target_layer_name)) {
        char tci[JA2C_MAX_PATH];
        target_existed = ja2c_ci_find(game_dir, target_layer_name, tci, sizeof(tci));
    }
    for (size_t ei = 0; !is_7z && ei < comp->extra_subpath_count && ei < 16; ++ei) {
        char eci[JA2C_MAX_PATH];
        extra_existed[ei] = is_safe_layer_dir(comp->extra_dst[ei]) &&
            ja2c_ci_find(game_dir, comp->extra_dst[ei], eci, sizeof(eci));
    }

    bool success = false;
    int written = 0;
    if (log_cb) log_cb("Extracting...", userdata);
    if (len >= 4 && ja2c_strcasecmp(format_path + len - 4, ".zip") == 0) {
        bool zip_subpath = strcmp(comp->download_layout, "zip_subpath") == 0;
        if (zip_subpath && (!comp->archive_subpath[0] || !comp->target_dir[0])) {
            if (err && errsz) snprintf(err, errsz, "Invalid zip_subpath component: missing archive_subpath or target_dir");
            success = false;
        } else if (zip_subpath) {
            if (!is_safe_layer_dir(comp->target_dir)) {
                if (err && errsz) snprintf(err, errsz, "Unsafe ZIP target directory");
            } else {
                char sub_dst[JA2C_MAX_PATH];
                ja2c_ci_dst(game_dir, comp->target_dir, sub_dst, sizeof(sub_dst));
                size_t game_len = strlen(game_dir);
                while (game_len > 0 && (game_dir[game_len - 1] == '/'
#ifdef _WIN32
                       || game_dir[game_len - 1] == '\\'
#endif
                       )) --game_len;
                char parent[JA2C_MAX_PATH];
                ja2c_parent_dir(parent, sizeof(parent), sub_dst);
                if (!game_dir[0] || !sub_dst[0] || ja2c_is_symlink(game_dir) || ja2c_is_symlink(sub_dst) ||
                    strncmp(sub_dst, game_dir, game_len) != 0 || sub_dst[game_len] != '/' ||
                    !is_safe_layer_dir(sub_dst + game_len + 1) || !ja2c_is_dir(parent)) {
                    if (err && errsz) snprintf(err, errsz, "Unsafe ZIP destination");
                } else {
                    char stage[JA2C_MAX_PATH - 4];
                    int stage_len = snprintf(stage, sizeof(stage), "%s/.ja2n-zipsub.XXXXXX", game_dir);
                    if (stage_len < 0 || (size_t)stage_len >= sizeof(stage) || !ja2c_mkdtemp(stage)) {
                        if (err && errsz) snprintf(err, errsz, "Cannot create ZIP staging directory");
                    } else {
                        if (ja2c_zip_extract_subpath(mod_path, comp->archive_subpath, stage, true,
                                                     base_hashes, &written, ex_cb, userdata, err, errsz)) {
                            char backup[JA2C_MAX_PATH];
                            snprintf(backup, sizeof(backup), "%s.bak", stage);
                            bool had_dst = ja2c_file_exists(sub_dst);
                            if (ja2c_is_dir(sub_dst) && !ja2c_is_symlink(sub_dst) &&
                                !ja2c_walk_dir(sub_dst, preserve_zip_entry, stage)) {
                                if (err && errsz) snprintf(err, errsz, "Cannot preserve existing files in ZIP target directory");
                            } else if (ja2c_is_symlink(sub_dst) || (had_dst &&
                                (ja2c_file_exists(backup) || ja2c_is_symlink(backup) || rename(sub_dst, backup) != 0))) {
                                if (err && errsz) snprintf(err, errsz, "Cannot back up ZIP target directory");
                            } else if (rename(stage, sub_dst) == 0) {
                                success = true;
                                if (had_dst) ja2c_remove_tree(backup);
                            } else if (had_dst && rename(backup, sub_dst) != 0) {
                                if (err && errsz) snprintf(err, errsz, "Cannot restore ZIP target from %s", backup);
                            } else {
                                if (err && errsz) snprintf(err, errsz, "Cannot activate ZIP target directory");
                            }
                        }
                        if (!success) ja2c_remove_tree(stage);
                    }
                }
            }
            // Staged extraction handles its own rollback before returning.
            if (!success) {
                if (downloaded_temp) {
                    remove(mod_path);
                    if (dl_dir[0]) ja2c_remove_tree(dl_dir);
                }
                return false;
            }
        } else {
            success = ja2c_zip_extract_direct_layers(mod_path, game_dir, true, base_hashes, &written, ex_cb, userdata, err, errsz);
        }
    } else if (is_7z) {
        char stage_tpl[JA2C_MAX_PATH];
        int stage_len = snprintf(stage_tpl, sizeof(stage_tpl), "%s/.ja2n-7z-tmp.XXXXXX", game_dir);
        if (ja2c_is_symlink(game_dir)) {
            if (err && errsz) snprintf(err, errsz, "Unsafe game directory: symlink");
        } else if (stage_len < 0 || (size_t)stage_len >= sizeof(stage_tpl) || !ja2c_mkdtemp(stage_tpl)) {
            if (err && errsz) snprintf(err, errsz, "Cannot create temporary 7z staging directory");
        } else {
            char raw_dir[JA2C_MAX_PATH], cand_dir[JA2C_MAX_PATH], src_root[JA2C_MAX_PATH], bak_dir[JA2C_MAX_PATH];
            bool use_layer = comp->archive_subpath[0] != '\0';
            int rn = snprintf(raw_dir, sizeof(raw_dir), "%s/.raw", stage_tpl);
            int cn = snprintf(cand_dir, sizeof(cand_dir), "%s/%s", stage_tpl, use_layer ? ".cand-main" : ".cand-root");
            int bkn = snprintf(bak_dir, sizeof(bak_dir), "%s/.bak", stage_tpl);
            bool ok = rn >= 0 && (size_t)rn < sizeof(raw_dir) && cn >= 0 && (size_t)cn < sizeof(cand_dir) &&
                      bkn >= 0 && (size_t)bkn < sizeof(bak_dir) &&
                      (!use_layer || is_safe_layer_dir(target_layer_name)) && ja2c_mkdir_p(raw_dir) && ja2c_mkdir_p(bak_dir);
            if (!ok && err && errsz && !err[0]) snprintf(err, errsz, "Cannot prepare 7z staging directories");
            if (ok) {
                char oarg[JA2C_MAX_PATH + 4];
                snprintf(oarg, sizeof(oarg), "-o%s", raw_dir);
                const char* tools[] = {"7zz", "7z", "7za", NULL};
                bool extracted = false;
                for (const char** tp = tools; *tp; ++tp) {
                    int ec = 0;
                    if (ja2c_run_process((const char*[]){*tp, "x", "-y", oarg, mod_path, NULL}, NULL, NULL, NULL, 0, &ec) == 0 && ec == 0) {
                        extracted = true;
                        break;
                    }
                }
                ok = extracted;
                if (!ok && err && errsz && !err[0]) snprintf(err, errsz, "7z extraction failed (install 7zip/p7zip or use verified .zip mods)");
            }
            if (ok) {
                if (use_layer) ok = stage_rel_no_symlink(raw_dir, comp->archive_subpath, src_root, sizeof(src_root), err, errsz);
                else snprintf(src_root, sizeof(src_root), "%s", raw_dir);
                if (ok) ok = ja2c_is_dir(src_root) && !ja2c_is_symlink(src_root) && ja2c_mkdir_p(cand_dir);
                if (!ok && err && errsz && !err[0]) snprintf(err, errsz, "Cannot prepare mod layer staging");
            }
            Stage7zCtx sctx = {cand_dir, base_hashes, err, errsz, false};
            if (ok) ok = ja2c_walk_dir(src_root, copy_7z_stage_cb, &sctx) && !sctx.failed;
            if (ok && comp->converter[0])
                ok = convert_7z_stage(comp->converter, game_dir, dirs, src_root, cand_dir, err, errsz);
            for (size_t fi = 0; ok && fi < comp->extra_file_count && fi < 8; ++fi) {
                char ef_full[JA2C_MAX_PATH];
                const char* bn = ja2c_basename(comp->extra_files[fi]);
                ok = stage_rel_no_symlink(raw_dir, comp->extra_files[fi], ef_full, sizeof(ef_full), err, errsz) &&
                     !ja2c_is_dir(ef_full) && !ja2c_is_symlink(ef_full) && is_safe_stage_rel_path(bn) &&
                     copy_7z_stage_cb(bn, ef_full, false, false, 0, &sctx) && !sctx.failed;
                if (!ok && err && errsz && !err[0]) snprintf(err, errsz, "Invalid extra mod file: %s", comp->extra_files[fi]);
            }
            bool skip_extra[16] = {false};
            for (size_t ei = 0; ok && ei < comp->extra_subpath_count && ei < 16; ++ei) {
                char extra_src[JA2C_MAX_PATH], extra_cand[JA2C_MAX_PATH];
                int en = snprintf(extra_cand, sizeof(extra_cand), "%s/.cand-e%zu", stage_tpl, ei);
                ok = is_safe_layer_dir(comp->extra_dst[ei]) && en >= 0 && (size_t)en < sizeof(extra_cand) &&
                     stage_rel_no_symlink(raw_dir, comp->extra_src[ei], extra_src, sizeof(extra_src), err, errsz) &&
                     ja2c_is_dir(extra_src) && !ja2c_is_symlink(extra_src) && ja2c_mkdir_p(extra_cand);
                if (ok) {
                    Stage7zCtx ectx = {extra_cand, base_hashes, err, errsz, false};
                    ok = ja2c_walk_dir(extra_src, copy_7z_stage_cb, &ectx) && !ectx.failed;
                }
                if (ok && ja2c_strcasecmp(comp->extra_dst[ei], "Data-Legion2-Language") == 0 &&
                    !has_complete_legion2_languages(extra_cand)) {
                    char live_dir[JA2C_MAX_PATH];
                    if (ja2c_ci_find(game_dir, "Data-Legion2-Language", live_dir, sizeof(live_dir)) &&
                        has_complete_legion2_languages(live_dir)) {
                        skip_extra[ei] = true;
                        continue;
                    }
                    char marker[JA2C_MAX_PATH];
                    int mn = snprintf(marker, sizeof(marker), "%s/.ja2n-legion2-lang-incomplete", extra_cand);
                    ok = mn >= 0 && (size_t)mn < sizeof(marker) &&
                        ja2c_write_file_atomic(marker, "incomplete\n", sizeof("incomplete\n") - 1);
                }
                if (!ok && err && errsz && !err[0]) snprintf(err, errsz, "Cannot stage mod layer: %s", comp->extra_dst[ei]);
            }
            bool keep_stage = false;
            if (ok) {
#ifndef _WIN32
                int game_fd = open(game_dir, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
                int bak_fd = game_fd >= 0 ? open(bak_dir, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC) : -1;
#else
                int game_fd = -1;
                int bak_fd = -1;
#endif
                Activate7zCtx act = {game_dir, bak_dir, game_fd, bak_fd, 0, false, NULL, 0, 0, err, errsz};
#ifndef _WIN32
                ok = game_fd >= 0 && bak_fd >= 0;
#endif
                if (ok) {
                    if (use_layer) ok = activate_7z_item(&act, stage_tpl, ".cand-main", target_layer_name, true);
                    else ok = activate_7z_root(&act, cand_dir);
                }
                for (size_t ei = 0; ok && ei < comp->extra_subpath_count && ei < 16; ++ei) {
                    if (skip_extra[ei]) continue;
                    char name[128];
                    int n = snprintf(name, sizeof(name), ".cand-e%zu", ei);
                    ok = n >= 0 && (size_t)n < sizeof(name) && activate_7z_item(&act, stage_tpl, name, comp->extra_dst[ei], true);
                }
                if (!ok) {
                    if (err && errsz && !err[0]) snprintf(err, errsz, "Failed activating mod layer");
                    rollback_7z(&act);
                    if (act.rollback_failed) keep_stage = true;
                }
                free(act.items);
#ifndef _WIN32
                if (bak_fd >= 0) close(bak_fd);
                if (game_fd >= 0) close(game_fd);
#endif
            }
            success = ok;
            if (!keep_stage) ja2c_remove_tree(stage_tpl);
        }
    } else {
        if (err && errsz > 0)
            snprintf(err, errsz, "Unsupported mod archive format: %s", arch);
    }

    if (!success && !is_7z) {
        for (size_t l = 0; l < 16 && comp->layers[l][0]; ++l) {
            if (ja2c_strncasecmp(comp->layers[l], "Data", 4) == 0 && !existed[l]) {
                char rm_p[JA2C_MAX_PATH];
                if (ja2c_ci_find(game_dir, comp->layers[l], rm_p, sizeof(rm_p))) ja2c_remove_tree(rm_p);
            }
        }
        if (target_layer_name[0] && !target_existed && is_safe_layer_dir(target_layer_name)) {
            char rm_p[JA2C_MAX_PATH];
            if (ja2c_ci_find(game_dir, target_layer_name, rm_p, sizeof(rm_p))) ja2c_remove_tree(rm_p);
        }
        for (size_t ei = 0; ei < comp->extra_subpath_count && ei < 16; ++ei) {
            if (!extra_existed[ei] && is_safe_layer_dir(comp->extra_dst[ei])) {
                char rm_p[JA2C_MAX_PATH];
                if (ja2c_ci_find(game_dir, comp->extra_dst[ei], rm_p, sizeof(rm_p))) ja2c_remove_tree(rm_p);
            }
        }
    }

    if (downloaded_temp) {
        remove(mod_path);
        if (dl_dir[0]) ja2c_remove_tree(dl_dir);
    }
    if (success && out_sha && out_sha_sz > 0) snprintf(out_sha, out_sha_sz, "%s", matched_sha ? matched_sha : "");
    if (success && comp->campaign_id[0]) ja2c_record_installed_mod(game_dir, comp->campaign_id, matched_sha);
    return success;
}

bool ja2c_record_installed_mod(const char* game_dir, const char* campaign_id, const char* sha256_hex) {
    ja2c_mkdir_p(game_dir);
    char path[JA2C_MAX_PATH];
    ja2c_path_join(path, sizeof(path), game_dir, ".ja2n-installed-mods.json");
    char err[256];
    Ja2Json* old = ja2c_file_exists(path) ? ja2_json_parse_file(path, err, sizeof(err)) : NULL;
    
    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    ja2c_sb_append(&sb, "{\n  \"campaigns\": {\n");
    
    if (old && old->type == JA2J_OBJ) {
        const Ja2Json* campaigns = ja2_json_get(old, "campaigns");
        if (campaigns && campaigns->type == JA2J_OBJ) {
            bool first = true;
            for (size_t i = 0; i < campaigns->len; ++i) {
                if (strcmp(campaigns->keys[i], campaign_id) == 0) continue;
                if (campaigns->items[i]->type != JA2J_STR) continue;
                if (!first) ja2c_sb_append(&sb, ",\n");
                
                ja2c_sb_append(&sb, "    ");
                ja2_json_escape(&sb, campaigns->keys[i]);
                ja2c_sb_append(&sb, ": ");
                ja2_json_escape(&sb, campaigns->items[i]->sval);
                
                first = false;
            }
            if (!first) ja2c_sb_append(&sb, ",\n");
        }
    }
    
    ja2c_sb_append(&sb, "    ");
    ja2_json_escape(&sb, campaign_id);
    ja2c_sb_append(&sb, ": ");
    ja2_json_escape(&sb, sha256_hex);
    ja2c_sb_append(&sb, "\n  }\n}\n");
    
    bool ok = ja2c_write_file_atomic(path, sb.data ? sb.data : "", sb.len);
    
    if (old) ja2_json_free(old);
    ja2c_sb_free(&sb);
    return ok;
}

bool ja2c_is_mod_recorded(const char* game_dir, const char* campaign_id, char* out_sha, size_t outsz) {
    char path[JA2C_MAX_PATH];
    ja2c_path_join(path, sizeof(path), game_dir, ".ja2n-installed-mods.json");
    char err[256];
    Ja2Json* json = ja2c_file_exists(path) ? ja2_json_parse_file(path, err, sizeof(err)) : NULL;
    if (!json) return false;
    
    const Ja2Json* camps = ja2_json_get(json, "campaigns");
    const char* val = camps ? ja2_json_str(camps, campaign_id, NULL) : NULL;
    bool found = false;
    if (val) {
        if (out_sha && outsz > 0) {
            strncpy(out_sha, val, outsz - 1);
            out_sha[outsz - 1] = '\0';
        }
        found = true;
    }
    ja2_json_free(json);
    return found;
}

