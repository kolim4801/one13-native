#if !defined(_WIN32) && !defined(__APPLE__)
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
#include <unistd.h>
#endif

#include "ja2c_campaign.h"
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
    char pdir[JA2C_MAX_PATH], t1[JA2C_MAX_PATH], t2[JA2C_MAX_PATH], t3[JA2C_MAX_PATH];
    ja2c_path_join(t1, sizeof(t1), game_dir, ".ja2n-dl");
    ja2c_path_join(t2, sizeof(t2), game_dir, ".ja2n-mods-cache");
    ja2c_parent_dir(pdir, sizeof(pdir), game_dir);
    ja2c_path_join(t3, sizeof(t3), pdir, "mods-cache");
    ja2c_remove_tree(t1);
    ja2c_remove_tree(t2);
    ja2c_remove_tree(t3);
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

    if (dry_run) {
        if (pad_mapper) {
            printf("%s --pad-mapper\n", bin);
        } else {
            printf("%s --campaign-id %s%s%s\n", bin, campaign_id,
                   ngplus_path && ngplus_path[0] ? " --ngplus-import " : "",
                   ngplus_path && ngplus_path[0] ? ngplus_path : "");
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
    if (had_ini) ja2c_copy_file_atomic(ja2_ini, bak_ini);

    Ja2LauncherPrefs prefs;
    ja2c_load_launcher_prefs(game_dir, &prefs);

    char vfs_path[JA2C_MAX_PATH];
    int rc = 1;
    bool prep_ok = ja2c_prepare_campaign(game_dir, campaign_id, cat, plus_ai, plus_ai_artillery && plus_ai_artillery[0] ? plus_ai_artillery : prefs.plus_ai_artillery, &prefs, vfs_path, sizeof(vfs_path), err, errsz);
    if (!prep_ok) {
        goto restore_done;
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
    const char* env_kv[4] = { e1, e2, e3, NULL };

    const char* argv[8];
    int ac = 0;
    argv[ac++] = bin;
    if (pad_mapper) {
        argv[ac++] = "--pad-mapper";
    } else {
        argv[ac++] = "--campaign-id";
        argv[ac++] = campaign_id;
        if (ngplus_path && ngplus_path[0]) {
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
        ja2c_copy_file_atomic(bak_ini, ja2_ini);
        remove(bak_ini);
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
            prune_mod_temp_dirs(game_dir);
            ja2c_free_hash_set(&hashes);
            ja2c_catalog_free(&cat);
            return true;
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

    Ja2SearchDirs sdirs;
    char prefix_dir[JA2C_MAX_PATH];
    ja2c_parent_dir(prefix_dir, sizeof(prefix_dir), game_dir);
    ja2c_default_mod_search_dirs(&sdirs, mods_dir, manifests_dir, prefix_dir[0] ? prefix_dir : game_dir);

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

    bool ok = true;
    int cnt = 0;
    for (size_t i = 0; i < cat.comp_count; ++i) {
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
    prune_mod_temp_dirs(game_dir);
    if (installed_count) *installed_count = cnt;
    ja2c_free_hash_set(&hashes);
    ja2c_catalog_free(&cat);
    return ok;
}
