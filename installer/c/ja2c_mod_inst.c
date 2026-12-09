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

    if (explicit_dir && explicit_dir[0]) add_search_dir(out, explicit_dir);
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

bool ja2c_install_mod_component(const Ja2Component* comp, const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only, const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    const char* arch = comp->download_archive[0] ? comp->download_archive : comp->archive;
    const char* url = comp->download_url;
    uint64_t sz = comp->download_size ? comp->download_size : comp->size;
    const char* sha = comp->download_sha256[0] ? comp->download_sha256 : comp->sha256;

    char mod_path[JA2C_MAX_PATH];
    bool found = ja2c_find_local_mod(arch, dirs, sz, sha, mod_path, sizeof(mod_path));
    if (!found && comp->archive[0] && strcmp(arch, comp->archive) != 0)
        found = ja2c_find_local_mod(comp->archive, dirs, sz, sha, mod_path, sizeof(mod_path));
    if (!found && cache_dir && cache_dir[0]) {
        Ja2SearchDirs cdirs;
        cdirs.count = 0;
        add_search_dir(&cdirs, cache_dir);
        found = ja2c_find_local_mod(arch, &cdirs, sz, sha, mod_path, sizeof(mod_path));
        if (!found && comp->archive[0] && strcmp(arch, comp->archive) != 0)
            found = ja2c_find_local_mod(comp->archive, &cdirs, sz, sha, mod_path, sizeof(mod_path));
    }

    bool downloaded_temp = false;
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
            char dl_dir[JA2C_MAX_PATH];
            snprintf(dl_dir, sizeof(dl_dir), "%s/.ja2n-dl", game_dir);
            ja2c_mkdir_p(dl_dir);
            ja2c_path_join(mod_path, sizeof(mod_path), dl_dir, arch);
            downloaded_temp = true;
        }
        if (!ja2c_download_verified(url, mod_path, sz, sha, dl_cb, userdata, err, errsz)) {
            if (downloaded_temp) remove(mod_path);
            return false;
        }
    } else {
        if (log_cb) log_cb("Found local mod archive.", userdata);
    }

    size_t len = strlen(mod_path);
    bool success = false;
    int written = 0;
    if (log_cb) log_cb("Extracting...", userdata);
    if (len >= 4 && ja2c_strcasecmp(mod_path + len - 4, ".zip") == 0)
        success = ja2c_zip_extract_direct_layers(mod_path, game_dir, true, base_hashes, &written, ex_cb, userdata, err, errsz);
    else if (len >= 3 && ja2c_strcasecmp(mod_path + len - 3, ".7z") == 0) {
        char oarg[JA2C_MAX_PATH + 4];
        snprintf(oarg, sizeof(oarg), "-o%s", game_dir);
        const char* tools[] = {"7zz", "7z", "7za", NULL};
        for (const char** t = tools; *t; ++t) {
            int ec = 0;
            if (ja2c_run_process((const char*[]){*t, "x", "-y", oarg, mod_path, NULL}, NULL, NULL, NULL, 0, &ec) == 0 && ec == 0) {
                success = true;
                break;
            }
        }
        if (!success && err && !err[0] && errsz > 0)
            snprintf(err, errsz, "7z extraction failed (install 7zip/p7zip or use verified .zip mods)");
    } else {
        if (err && errsz > 0)
            snprintf(err, errsz, "Unsupported mod archive format: %s", arch);
    }

    if (downloaded_temp) remove(mod_path);
    if (success && comp->campaign_id[0]) ja2c_record_installed_mod(game_dir, comp->campaign_id, sha);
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

