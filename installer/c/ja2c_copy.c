#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#include "ja2c_install_int.h"
#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#if !defined(_WIN32)
#include <unistd.h>
#include <sys/stat.h>
#endif

/* Forward declarations of helpers assumed to exist per instructions */
static int copy_or_link_file_ci(const char* src, const char* dst_root, const char* rel, bool link_file);

typedef struct {
    const char* src_root;
    const char* dst_root;
    bool skip_exes;
    bool skip_data_slfs;
    bool only_if_missing;
    bool link_files;
    int* out_copied;
} CopyCtx;

static bool copy_walk_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* user_data) {
    (void)full_path; (void)size;
    CopyCtx* ctx = (CopyCtx*)user_data;
    if (is_dir || is_symlink) return true;

    if (ctx->skip_exes) {
        const char* dot = strrchr(rel_path, '.');
        if (dot && (ja2c_strcasecmp(dot, ".exe") == 0 || ja2c_strcasecmp(dot, ".dll") == 0)) {
            return true;
        }
    }

    if (ctx->skip_data_slfs) {
        const char* dot = strrchr(rel_path, '.');
        if (dot && ja2c_strcasecmp(dot, ".slf") == 0) return true;
    }

    if (ctx->only_if_missing) {
        char tmp[JA2C_MAX_PATH];
        if (ja2c_ci_find(ctx->dst_root, rel_path, tmp, sizeof(tmp))) {
            return true;
        }
    }

    if (copy_or_link_file_ci(ctx->src_root, ctx->dst_root, rel_path, ctx->link_files) == 0) {
        if (ctx->out_copied) (*ctx->out_copied)++;
    }
    return true;
}

bool ja2c_copy_tree_filtered(const char* src_dir, const char* dst_dir, bool skip_exes, bool skip_data_slfs, bool only_if_missing, bool link_files, int* out_copied) {
    if (out_copied) *out_copied = 0;
    if (!src_dir || !src_dir[0] || !dst_dir || !dst_dir[0]) return false;
    CopyCtx ctx = { src_dir, dst_dir, skip_exes, skip_data_slfs, only_if_missing, link_files, out_copied };
    return ja2c_walk_dir(src_dir, copy_walk_cb, &ctx);
}

static bool copy_lib_walk_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* user_data) {
    (void)size;
    CopyCtx* ctx = (CopyCtx*)user_data;
    if (is_dir) return true;
    if (is_symlink) {
#if !defined(_WIN32)
        char target[JA2C_MAX_PATH];
        ssize_t n = readlink(full_path, target, sizeof(target) - 1);
        if (n <= 0 || (size_t)n >= sizeof(target)) return true;
        target[n] = '\0';
        if (target[0] == '/' || strchr(target, '/') != NULL || strchr(target, '\\') != NULL ||
            strcmp(target, ".") == 0 || strcmp(target, "..") == 0) {
            return true;
        }
        char src_par[JA2C_MAX_PATH], sib_src[JA2C_MAX_PATH];
        ja2c_parent_dir(src_par, sizeof(src_par), full_path);
        ja2c_path_join(sib_src, sizeof(sib_src), src_par, target);
        if (!ja2c_file_exists(sib_src) || ja2c_is_dir(sib_src)) return true;

        char rpar[JA2C_MAX_PATH], par[JA2C_MAX_PATH], dst[JA2C_MAX_PATH];
        ja2c_parent_dir(rpar, sizeof(rpar), rel_path);
        if (!rpar[0] || strcmp(rpar, ".") == 0) snprintf(par, sizeof(par), "%s", ctx->dst_root);
        else ja2c_ci_dst(ctx->dst_root, rpar, par, sizeof(par));
        if (!ja2c_mkdir_p(par)) return true;
        ja2c_path_join(dst, sizeof(dst), par, ja2c_basename(rel_path));
        ja2c_symlink_atomic(target, dst);
#else
        (void)rel_path; (void)full_path; (void)ctx;
#endif
        return true;
    }
    copy_or_link_file_ci(ctx->src_root, ctx->dst_root, rel_path, false);
    return true;
}

bool ja2c_copy_lib_tree(const char* src_dir, const char* dst_dir) {
    CopyCtx ctx = { src_dir, dst_dir, false, false, false, false, NULL };
    return ja2c_walk_dir(src_dir, copy_lib_walk_cb, &ctx);
}

static int copy_or_link_file_ci(const char* src_root, const char* dst_root, const char* rel, bool link_file) {
    char rpar[JA2C_MAX_PATH], par[JA2C_MAX_PATH], dst[JA2C_MAX_PATH], src[JA2C_MAX_PATH], twin[JA2C_MAX_PATH];
    if (!ja2c_ci_find(src_root, rel, src, sizeof(src))) {
        ja2c_path_join(src, sizeof(src), src_root, rel);
    }
    
    if (!ja2c_file_exists(src) || ja2c_is_dir(src)) return -1;
    
    ja2c_parent_dir(rpar, sizeof(rpar), rel);
    if (!rpar[0] || strcmp(rpar, ".") == 0) {
        snprintf(par, sizeof(par), "%s", dst_root);
    } else {
        ja2c_ci_dst(dst_root, rpar, par, sizeof(par));
    }
    
    if (!ja2c_mkdir_p(par)) return -1;
    ja2c_path_join(dst, sizeof(dst), par, ja2c_basename(rel));

    bool has_twin = ja2c_ci_find(par, ja2c_basename(rel), twin, sizeof(twin)) && strcmp(twin, dst) != 0;

    bool ok = false;
#if defined(_WIN32)
    if (has_twin) remove(twin);
    ok = link_file ? ja2c_symlink_atomic(src, dst) : ja2c_copy_file_atomic(src, dst);
#else
    ok = link_file ? ja2c_symlink_atomic(src, dst) : ja2c_copy_file_atomic(src, dst);
    if (ok && has_twin) {
        struct stat st_twin, st_dst;
        if (lstat(twin, &st_twin) == 0 && lstat(dst, &st_dst) == 0) {
            if (st_twin.st_dev != st_dst.st_dev || st_twin.st_ino != st_dst.st_ino) {
                remove(twin);
            } else {
                rename(twin, dst);
            }
        }
    }
#endif
    return ok ? 0 : -1;
}

typedef struct {
    const Ja2InstallOpts* opts;
    const char* src_root;
    const char* game_dir;
    bool failed;
    char failed_rel[JA2C_MAX_PATH];
} SlfCtx;

static bool slf_walk_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* user_data) {
    (void)full_path; (void)size;
    SlfCtx* ctx = (SlfCtx*)user_data;
    if (is_dir || is_symlink) return true;
    if (strchr(rel_path, '/') != NULL || strchr(rel_path, '\\') != NULL) return true;
    
    const char* dot = strrchr(rel_path, '.');
    if (dot && ja2c_strcasecmp(dot, ".slf") == 0) {
        char dst_data[JA2C_MAX_PATH];
        ja2c_ci_dst(ctx->game_dir, "Data", dst_data, sizeof(dst_data));
        if (copy_or_link_file_ci(ctx->src_root, dst_data, rel_path, ctx->opts->link_base) != 0) {
            ctx->failed = true;
            snprintf(ctx->failed_rel, sizeof(ctx->failed_rel), "%s", rel_path);
            return false;
        }
    }
    return true;
}

bool ja2c_install_base_slfs_and_lang(const Ja2InstallOpts* opts, const char* orig_root, const char* lang, const char* game_dir, char* err, size_t errsz) {
    char orig_data[JA2C_MAX_PATH];
    if (!ja2c_ci_find(orig_root, "Data", orig_data, sizeof(orig_data))) {
        if (err && errsz) snprintf(err, errsz, "Missing Data directory");
        return false;
    }

    SlfCtx slf_ctx = { opts, orig_data, game_dir, false, {0} };
    if (!ja2c_walk_dir(orig_data, slf_walk_cb, &slf_ctx)) {
        if (slf_ctx.failed) {
            if (err && errsz) snprintf(err, errsz, "Failed to copy SLF: %s", slf_ctx.failed_rel);
        } else if (err && errsz && !err[0]) {
            snprintf(err, errsz, "Failed to read original Data directory");
        }
        return false;
    }

    if (lang && lang[0] && ja2c_strcasecmp(lang, "en") != 0) {
        char manifest_path[JA2C_MAX_PATH];
        char fn[64];
        snprintf(fn, sizeof(fn), "%s.sha256", lang);
        ja2c_path_join(manifest_path, sizeof(manifest_path), opts->lang_manifests_dir, fn);
        
        size_t len = 0;
        char* content = ja2c_read_file(manifest_path, &len);
        if (content) {
            char* line = strtok(content, "\n");
            while (line) {
                if (line[0] != '#' && line[0] != '\0' && 
                    !strstr(line, "lang=") && !strstr(line, "name=") && !strstr(line, "marker")) {
                    char hash[65], rel[JA2C_MAX_PATH];
                    if (sscanf(line, "%64s %1023s", hash, rel) == 2) {
                        const char* dot = strrchr(rel, '.');
                        if (dot && (ja2c_strcasecmp(dot, ".exe") == 0 || ja2c_strcasecmp(dot, ".dll") == 0)) {
                             line = strtok(NULL, "\n"); continue;
                        }

                        char src_path[JA2C_MAX_PATH];
                        if (ja2c_ci_find(orig_root, rel, src_path, sizeof(src_path))) {
                            char file_hash[65];
                            if (ja2c_sha256_file(src_path, file_hash) && ja2c_strcasecmp(hash, file_hash) == 0) {
                                if (copy_or_link_file_ci(orig_root, game_dir, rel, opts->link_base) != 0) {
                                    free(content);
                                    if (err && errsz) snprintf(err, errsz, "Failed to copy language file: %s", rel);
                                    return false;
                                }
                            }
                        }
                    }
                }
                line = strtok(NULL, "\n");
            }
            free(content);
        }

        const char* lang_map = NULL;
        const char* lang_upper = NULL;
        const char* lang_lower = NULL;

        if (ja2c_strcasecmp(lang, "de") == 0) {
            lang_map = "German"; lang_upper = "GERMAN"; lang_lower = "german";
        } else if (ja2c_strcasecmp(lang, "fr") == 0) {
            lang_map = "French"; lang_upper = "FRENCH"; lang_lower = "french";
        } else if (ja2c_strcasecmp(lang, "pl") == 0) {
            lang_map = "Polish"; lang_upper = "POLISH"; lang_lower = "polish";
        } else if (ja2c_strcasecmp(lang, "ru") == 0) {
            lang_map = "Russian"; lang_upper = "RUSSIAN"; lang_lower = "russian";
        }

        if (lang_map) {
            char dst_data[JA2C_MAX_PATH], slf_path[JA2C_MAX_PATH], target_txt[JA2C_MAX_PATH], txt_dir[JA2C_MAX_PATH];
            ja2c_ci_dst(game_dir, "Data", dst_data, sizeof(dst_data));

            char slf_name[64];
            snprintf(slf_name, sizeof(slf_name), "%s.slf", lang_map);
            if (ja2c_ci_find(dst_data, slf_name, slf_path, sizeof(slf_path))) {
                ja2c_path_join(txt_dir, sizeof(txt_dir), dst_data, lang_upper);
                char mpn[64];
                snprintf(mpn, sizeof(mpn), "TITLETEXT_MP_%s.STI", lang_upper);
                ja2c_path_join(target_txt, sizeof(target_txt), txt_dir, mpn);

                char existing_path[JA2C_MAX_PATH];
                if (!ja2c_ci_find(txt_dir, mpn, existing_path, sizeof(existing_path))) {
                    char extract_name[64];
                    snprintf(extract_name, sizeof(extract_name), "titletext_%s.sti", lang_lower);
                    if (ja2c_mkdir_p(txt_dir)) {
                        uint8_t* data = NULL;
                        size_t sz = 0;
                        if (ja2c_slf_extract_entry(slf_path, extract_name, &data, &sz)) {
                            ja2c_write_file_atomic(target_txt, data, sz);
                            free(data);
                        }
                    }
                }
            }
        }
    }

    char dst_data[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Data", dst_data, sizeof(dst_data));
    int loose_cnt = 0;
    ja2c_copy_tree_filtered(orig_data, dst_data, true, true, true, opts->link_base, &loose_cnt);

    return true;
}
