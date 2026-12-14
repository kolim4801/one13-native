#include "ja2c_mod.h"
#include "ja2c_core.h"
#include "ja2c_json.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>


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
        if (cat->components[i].download_archive[0]) {
            char path[JA2C_MAX_PATH];
            if (!ja2c_find_local_mod(cat->components[i].download_archive, dirs, cat->components[i].download_size, cat->components[i].download_sha256, path, sizeof(path)))
                return false;
        }
    }
    return true;
}

typedef struct {
    const char* game_dir;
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

static bool copy_7z_stage_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)size;
    Stage7zCtx* ctx = (Stage7zCtx*)ud;
    if (is_symlink) {
        if (ctx->err && ctx->errsz > 0) snprintf(ctx->err, ctx->errsz, "Security violation: symlink in archive (%s)", rel_path);
        ctx->failed = true;
        return false;
    }
    if (is_dir) return true;

    char chk[JA2C_MAX_PATH];
    strncpy(chk, rel_path, sizeof(chk)-1);
    chk[sizeof(chk)-1] = '\0';
    size_t clen = strlen(chk);
    while (clen > 0 && (chk[clen-1] == ' ' || chk[clen-1] == '.')) chk[--clen] = '\0';

    if (clen >= 4 && (ja2c_strcasecmp(chk + clen - 4, ".exe") == 0 || ja2c_strcasecmp(chk + clen - 4, ".dll") == 0)) {
        if (ctx->err && ctx->errsz > 0) snprintf(ctx->err, ctx->errsz, "Security violation: forbidden file type (%s)", rel_path);
        ctx->failed = true;
        return false;
    }

    if (ja2c_strncasecmp(rel_path, "Data/", 5) == 0 && clen >= 4 && ja2c_strcasecmp(chk + clen - 4, ".slf") == 0) {
        if (ctx->err && ctx->errsz > 0) snprintf(ctx->err, ctx->errsz, "Security violation: .slf inside Data/ subfolder (%s)", rel_path);
        ctx->failed = true;
        return false;
    }

    if (ctx->base_hashes && ctx->base_hashes->count > 0 &&
        ((clen >= 4 && ja2c_strcasecmp(chk + clen - 4, ".slf") == 0) ||
         (clen >= 4 && ja2c_strcasecmp(chk + clen - 4, ".dat") == 0))) {
        char h[65];
        if (ja2c_sha256_file(full_path, h)) {
            for (size_t j = 0; j < ctx->base_hashes->count; ++j) {
                if (ja2c_strcasecmp(ctx->base_hashes->hashes[j], h) == 0) return true;
            }
        }
    }

    char dst_path[JA2C_MAX_PATH];
    ja2c_ci_dst(ctx->game_dir, rel_path, dst_path, sizeof(dst_path));
    if (!dst_path[0]) {
        if (ctx->err && ctx->errsz > 0) snprintf(ctx->err, ctx->errsz, "Destination path too long: %s", rel_path);
        ctx->failed = true;
        return false;
    }
    char pdir[JA2C_MAX_PATH];
    ja2c_parent_dir(pdir, sizeof(pdir), dst_path);
    if (pdir[0] && !ja2c_mkdir_p(pdir)) {
        if (ctx->err && ctx->errsz > 0) snprintf(ctx->err, ctx->errsz, "Failed creating directory: %s", pdir);
        ctx->failed = true;
        return false;
    }
    if (!ja2c_copy_file_atomic(full_path, dst_path)) {
        if (ctx->err && ctx->errsz > 0) snprintf(ctx->err, ctx->errsz, "Failed to copy %s to %s", rel_path, dst_path);
        ctx->failed = true;
        return false;
    }
    return true;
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

bool ja2c_install_staged_legion2_languages(const Ja2Component* component, const char* game_dir,
                                         const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
                                         Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    const char* layer = "Data-Legion2-Language";
    char found[JA2C_MAX_PATH], archive[JA2C_MAX_PATH];
    if (!component ||
        !ja2c_ci_find(game_dir, "Data-Legion2/scripts/GameInit.lua", found, sizeof(found)) ||
        !ja2c_file_exists(found) ||
        ja2c_ci_find(game_dir, layer, found, sizeof(found)) ||
        !ja2c_find_local_mod(component->archive, dirs, 0, NULL, archive, sizeof(archive))) return true;
    if (!component->size || strlen(component->sha256) != 64 || component->download_archive[0]) {
        if (err && errsz) snprintf(err, errsz, "Legion 2 language archive needs a local size and SHA-256 pin");
        return false;
    }

    char stage[JA2C_MAX_PATH], source[JA2C_MAX_PATH], dest[JA2C_MAX_PATH];
    if (snprintf(stage, sizeof(stage), "%s/.ja2n-legion2-lang.XXXXXX", game_dir) >= (int)sizeof(stage) ||
        !ja2c_mkdtemp(stage)) {
        if (err && errsz) snprintf(err, errsz, "Cannot stage Legion 2 language data");
        return false;
    }
    if (log_cb) log_cb("Installing original Legion 2 language data...", userdata);
    bool ok = ja2c_install_mod_component(component, stage, dirs, NULL, true, base_hashes,
                                         NULL, NULL, log_cb, userdata, err, errsz);
    if (ok) {
        const char* const languages[] = {"English", "German", "Polish", "Russian"};
        ja2c_path_join(source, sizeof(source), stage, layer);
        for (size_t i = 0; i < sizeof(languages) / sizeof(*languages) && ok; ++i) {
            char relative[64];
            snprintf(relative, sizeof(relative), "%s/NPCData/060.EDT", languages[i]);
            ok = ja2c_ci_find(source, relative, found, sizeof(found)) && ja2c_file_size(found) > 0;
            snprintf(relative, sizeof(relative), "%s/NPCData/101.EDT", languages[i]);
            ok = ok && ja2c_ci_find(source, relative, found, sizeof(found)) && ja2c_file_size(found) > 0;
        }
        if (!ok && err && errsz) snprintf(err, errsz, "Legion 2 language archive is missing original dialogue data");
    }
    if (ok && !ja2c_ci_find(game_dir, layer, found, sizeof(found))) {
        ja2c_path_join(dest, sizeof(dest), game_dir, layer);
        ok = rename(source, dest) == 0 || ja2c_ci_find(game_dir, layer, found, sizeof(found));
        if (!ok && err && errsz) snprintf(err, errsz, "Cannot activate Legion 2 language data");
    }
    ja2c_remove_tree(stage);
    return ok;
}

bool ja2c_install_mod_component_sha(const Ja2Component* comp, const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only, const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata, char* out_sha, size_t out_sha_sz, char* err, size_t errsz) {
    const char* arch = comp->download_archive[0] ? comp->download_archive : comp->archive;
    const char* url = comp->download_url;
    uint64_t sz = comp->download_size ? comp->download_size : comp->size;
    const char* sha = comp->download_sha256[0] ? comp->download_sha256 : comp->sha256;
    const char* matched_sha = sha;

    char mod_path[JA2C_MAX_PATH];
    bool found = ja2c_find_local_mod(arch, dirs, sz, sha, mod_path, sizeof(mod_path));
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

    bool existed[16] = {0};
    char ex_paths[16][JA2C_MAX_PATH];
    for (size_t l = 0; l < 16 && comp->layers[l][0]; ++l) {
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
    if (target_layer_name[0] && is_safe_layer_dir(target_layer_name)) {
        char tci[JA2C_MAX_PATH];
        target_existed = ja2c_ci_find(game_dir, target_layer_name, tci, sizeof(tci));
    }
    for (size_t ei = 0; ei < comp->extra_subpath_count && ei < 16; ++ei) {
        char eci[JA2C_MAX_PATH];
        extra_existed[ei] = is_safe_layer_dir(comp->extra_dst[ei]) &&
            ja2c_ci_find(game_dir, comp->extra_dst[ei], eci, sizeof(eci));
    }

    size_t len = strlen(mod_path);
    bool success = false;
    int written = 0;
    if (log_cb) log_cb("Extracting...", userdata);
    if (len >= 4 && ja2c_strcasecmp(mod_path + len - 4, ".zip") == 0) {
        success = ja2c_zip_extract_direct_layers(mod_path, game_dir, true, base_hashes, &written, ex_cb, userdata, err, errsz);
    } else if (len >= 3 && ja2c_strcasecmp(mod_path + len - 3, ".7z") == 0) {
        char stage_tpl[JA2C_MAX_PATH];
        snprintf(stage_tpl, sizeof(stage_tpl), "%s/.ja2n-7z-tmp.XXXXXX", game_dir);
        if (!ja2c_mkdtemp(stage_tpl)) {
            if (err && errsz > 0) snprintf(err, errsz, "Cannot create temporary 7z staging directory");
        } else {
            char dst_layer[JA2C_MAX_PATH];
            bool use_layer = false, layout_ok = true;
            if (comp->archive_subpath[0]) {
                if (!is_safe_layer_dir(target_layer_name)) {
                    if (err && errsz > 0) snprintf(err, errsz, "Invalid mod target_dir: %s", target_layer_name);
                    layout_ok = false;
                } else {
                    ja2c_ci_dst(game_dir, target_layer_name, dst_layer, sizeof(dst_layer));
                    if (!dst_layer[0]) {
                        if (err && errsz > 0) snprintf(err, errsz, "Destination path too long for layer: %s", target_layer_name);
                        layout_ok = false;
                    }
                    use_layer = true;
                }
            } else {
                snprintf(dst_layer, sizeof(dst_layer), "%s", game_dir);
            }
            if (layout_ok) {
                char oarg[JA2C_MAX_PATH + 4];
                snprintf(oarg, sizeof(oarg), "-o%s", stage_tpl);
                const char* tools[] = {"7zz", "7z", "7za", NULL};
                bool extracted = false;
                for (const char** tp = tools; *tp; ++tp) {
                    int ec = 0;
                    if (ja2c_run_process((const char*[]){*tp, "x", "-y", oarg, mod_path, NULL}, NULL, NULL, NULL, 0, &ec) == 0 && ec == 0) {
                        extracted = true;
                        break;
                    }
                }
                if (extracted) {
                    char src_root[JA2C_MAX_PATH];
                    if (comp->archive_subpath[0]) {
                        if (!stage_rel_no_symlink(stage_tpl, comp->archive_subpath, src_root, sizeof(src_root), err, errsz)) {
                            extracted = false;
                        }
                    } else {
                        snprintf(src_root, sizeof(src_root), "%s", stage_tpl);
                    }
                    if (extracted) {
                        if (use_layer && !ja2c_mkdir_p(dst_layer)) {
                            if (err && errsz > 0) snprintf(err, errsz, "Failed creating mod layer: %s", dst_layer);
                        } else {
                            Stage7zCtx sctx = {dst_layer, base_hashes, err, errsz, false};
                            bool walk_ok = ja2c_walk_dir(src_root, copy_7z_stage_cb, &sctx);
                            bool all_ok = walk_ok && !sctx.failed;
                            for (size_t ei = 0; all_ok && ei < comp->extra_subpath_count && ei < 16; ++ei) {
                                char esrc_full[JA2C_MAX_PATH], edst[JA2C_MAX_PATH];
                                if (!is_safe_layer_dir(comp->extra_dst[ei])) {
                                    if (err && errsz > 0) snprintf(err, errsz, "Invalid mod extra_dst: %s", comp->extra_dst[ei]);
                                    all_ok = false; break;
                                }
                                if (!stage_rel_no_symlink(stage_tpl, comp->extra_src[ei], esrc_full, sizeof(esrc_full), err, errsz)) {
                                    all_ok = false; break;
                                }
                                ja2c_ci_dst(game_dir, comp->extra_dst[ei], edst, sizeof(edst));
                                if (!edst[0] || !ja2c_mkdir_p(edst)) {
                                    if (err && errsz > 0) snprintf(err, errsz, "Failed creating mod layer: %s", comp->extra_dst[ei]);
                                    all_ok = false; break;
                                }
                                Stage7zCtx ectx = {edst, base_hashes, err, errsz, false};
                                if (!ja2c_walk_dir(esrc_full, copy_7z_stage_cb, &ectx) || ectx.failed) all_ok = false;
                            }
                            for (size_t fi = 0; all_ok && fi < comp->extra_file_count && fi < 8; ++fi) {
                                char ef_full[JA2C_MAX_PATH];
                                if (!stage_rel_no_symlink(stage_tpl, comp->extra_files[fi], ef_full, sizeof(ef_full), err, errsz)) {
                                    all_ok = false; break;
                                }
                                bool ef_sym = ja2c_is_symlink(ef_full);
                                bool ef_dir = ja2c_is_dir(ef_full);
                                if (ef_dir) {
                                    if (err && errsz > 0) snprintf(err, errsz, "Expected file but found directory: %s", comp->extra_files[fi]);
                                    all_ok = false; break;
                                }
                                const char* bn = ja2c_basename(comp->extra_files[fi]);
                                if (!copy_7z_stage_cb(bn, ef_full, false, ef_sym, 0, &sctx) || sctx.failed) all_ok = false;
                            }
                            success = all_ok;
                        }
                    }
                } else {
                    if (err && !err[0] && errsz > 0)
                        snprintf(err, errsz, "7z extraction failed (install 7zip/p7zip or use verified .zip mods)");
                }
            }
            ja2c_remove_tree(stage_tpl);
        }
    } else {
        if (err && errsz > 0)
            snprintf(err, errsz, "Unsupported mod archive format: %s", arch);
    }

    if (!success) {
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

