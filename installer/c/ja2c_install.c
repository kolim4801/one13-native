#if defined(__linux__)
#define _GNU_SOURCE
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#elif !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.7.0"
#endif

const char* JA2C_DISCLAIMER = "JA2 Native Port (https://github.com/kolim4801/one13-native)\n"
                              "An unofficial, non-commercial fan port of Jagged Alliance 2 v1.13 r7609.\n"
                              "Derivative work licensed under the Strategy First Inc. SFI Source Code License Agreement (SFI-SCLA).\n"
                              "Contains no copyrighted game data; requires your own legal copy of Jagged Alliance 2 / UB.";

#include "ja2c_install_int.h"
#include "ja2c_zip.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#endif
#ifdef __linux__
#include <fcntl.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

bool ja2c_import_classic_base(const char* game_dir, const char* manifests_dir, const char* lang_manifests_dir,
                              const char* src_path, bool is_gog_exe, const char* lang,
                              Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    if (!game_dir || !game_dir[0] || !src_path || !src_path[0]) {
        if (err && errsz) snprintf(err, errsz, "Invalid game_dir or src_path");
        return false;
    }
    if (err && errsz) err[0] = '\0';

    char canon_game[JA2C_MAX_PATH], canon_src[JA2C_MAX_PATH];
    if (!ja2c_canonical_dir(game_dir, canon_game, sizeof(canon_game))) {
        snprintf(canon_game, sizeof(canon_game), "%s", game_dir);
    }
    if (!is_gog_exe && ja2c_is_dir(src_path) && ja2c_canonical_dir(src_path, canon_src, sizeof(canon_src))) {
        /* canonicalized */
    } else {
        snprintf(canon_src, sizeof(canon_src), "%s", src_path);
    }

    if (is_gog_exe && ja2c_is_dir(canon_src)) {
        if (err && errsz) snprintf(err, errsz, "Expected a GOG setup .exe file, selected a folder");
        return false;
    }
    if (!is_gog_exe && strlen(canon_src) >= 4 && ja2c_strcasecmp(canon_src + strlen(canon_src) - 4, ".exe") == 0) {
        is_gog_exe = true;
    }

    Ja2InstallOpts opts;
    ja2c_install_opts_default(&opts);
    if (manifests_dir) snprintf(opts.manifests_dir, sizeof(opts.manifests_dir), "%s", manifests_dir);
    if (lang_manifests_dir && lang_manifests_dir[0] && ja2c_is_dir(lang_manifests_dir)) {
        snprintf(opts.lang_manifests_dir, sizeof(opts.lang_manifests_dir), "%s", lang_manifests_dir);
    }
    opts.log_cb = log_cb;
    opts.userdata = userdata;

    char tmp[JA2C_MAX_PATH];
    ja2c_path_join(tmp, sizeof(tmp), canon_game, ".ja2n-classic-tmp");

    char orig_root[JA2C_MAX_PATH];
    if (is_gog_exe) {
        if (!ja2c_extract_gog_installer(canon_src, tmp, log_cb, userdata, err, errsz)) {
            ja2c_remove_tree(tmp);
            return false;
        }
        snprintf(opts.gog_installer, sizeof(opts.gog_installer), "%s", canon_src);
        snprintf(orig_root, sizeof(orig_root), "%s", tmp);
    } else {
        snprintf(opts.original, sizeof(opts.original), "%s", canon_src);
        snprintf(orig_root, sizeof(orig_root), "%s", canon_src);
    }

    char data_root[JA2C_MAX_PATH];
    bool is_wf = false;
    if (!ja2c_find_data_root(orig_root, data_root, sizeof(data_root), &is_wf, err, errsz)) {
        ja2c_remove_tree(tmp);
        return false;
    }

    char edition[64] = "";
    if (!ja2c_verify_base_dir(data_root, opts.manifests_dir, false, edition, sizeof(edition), err, errsz)) {
        ja2c_remove_tree(tmp);
        return false;
    }

    char chosen_lang[16];
    if (lang && lang[0] && strcmp(lang, "auto") != 0) {
        snprintf(chosen_lang, sizeof(chosen_lang), "%s", lang);
    } else if (opts.lang_manifests_dir[0]) {
        bool has[5];
        if (!ja2c_classify_langs(data_root, opts.lang_manifests_dir, has, chosen_lang, sizeof(chosen_lang))) {
            snprintf(chosen_lang, sizeof(chosen_lang), "en");
        }
    } else {
        snprintf(chosen_lang, sizeof(chosen_lang), "en");
    }

    bool ok = ja2c_install_base_slfs_and_lang(&opts, data_root, chosen_lang, canon_game, err, errsz);
    if (ok) {
        ja2c_install_imp_and_plusai(&opts, canon_game);
        char lpath[JA2C_MAX_PATH];
        ja2c_path_join(lpath, sizeof(lpath), canon_game, ".ja2n-launch-lang");
        ja2c_write_file_atomic(lpath, chosen_lang, strlen(chosen_lang));
    }
    ja2c_remove_tree(tmp);
    return ok;
}

static void log_msg(const Ja2InstallOpts* opts, const char* msg) {
    if (opts && opts->log_cb) opts->log_cb(msg, opts->userdata);
}

static void prog_set(const Ja2InstallOpts* opts, int pct, const char* stage) {
    if (opts && opts->progress_cb) opts->progress_cb(pct, stage, opts->userdata);
}

static bool save_scan_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)full_path; (void)is_symlink; (void)size;
    if (is_dir) return true;
    int* cnt = (int*)ud;
    if (ja2c_strcasestr(rel_path, "/SavedGames")) {
        (*cnt)++;
        return false;
    }
    return true;
}

static bool chmod_bins_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)rel_path; (void)size; (void)ud;
    if (is_dir || is_symlink) return true;
#if !defined(_WIN32)
    chmod(full_path, 0755);
#else
    (void)full_path;
#endif
    return true;
}

static void copy_support_tree(const char* pkg_root, const char* sub1, const char* sub2, const char* dst_dir) {
    char src[JA2C_MAX_PATH];
    ja2c_path_join(src, sizeof(src), pkg_root, sub1);
    if (!ja2c_is_dir(src) && sub2) ja2c_path_join(src, sizeof(src), pkg_root, sub2);
    if (ja2c_is_dir(src)) {
        ja2c_mkdir_p(dst_dir);
        ja2c_copy_tree_filtered(src, dst_dir, false, false, false, false, NULL);
    }
}

static const char* const UPDATE_USER_INIS[4] = {
    "Data-1.13/Ja2_Options.INI",
    "Profiles/UserProfile_JA2AR/Ja2_sp.ini",
    "Profiles/UserProfile_JA2AR/Ja2_Settings.INI",
    "Data-AR/Mod_Settings.ini"
};

static bool restore_ini_backup(const char* game, const char* rel_name, const char* orig_path, const char* bak_path) {
    if (!bak_path || !bak_path[0] || !ja2c_file_exists(bak_path)) return false;
    char dst[JA2C_MAX_PATH] = "";
    if (orig_path && orig_path[0]) snprintf(dst, sizeof(dst), "%s", orig_path);
    else if (!ja2c_ci_find(game, rel_name, dst, sizeof(dst))) ja2c_ci_dst(game, rel_name, dst, sizeof(dst));
    if (!dst[0]) return false;
    char existing_ci[JA2C_MAX_PATH];
    while (ja2c_ci_find(game, rel_name, existing_ci, sizeof(existing_ci)) && strcmp(existing_ci, dst) != 0) {
        if (remove(existing_ci) != 0) break;
    }
    return ja2c_copy_file_atomic(bak_path, dst);
}

static void cleanup_ini_backup(const Ja2InstallOpts* opts, bool ok, const char* game,
                               const char* rel_name, const char* orig_path, const char* bak_path) {
    if (!bak_path[0]) return;
    if (ok || restore_ini_backup(game, rel_name, orig_path, bak_path)) {
        remove(bak_path);
    } else {
        char message[JA2C_MAX_PATH * 2 + 128];
        snprintf(message, sizeof(message), "Warning: failed to restore %.128s. Backup retained at %.1023s.",
                 rel_name, bak_path);
        log_msg(opts, message);
    }
}

static bool has_base_113(const char* root) {
    char path[JA2C_MAX_PATH];
    if (ja2c_ci_find(root, "Data-1.13/.ja2n-base113-incomplete", path, sizeof(path))) return false;
    return ja2c_ci_find(root, "Data-1.13/TableData/Items/Items.xml", path, sizeof(path)) &&
        ja2c_file_exists(path) &&
        ja2c_ci_find(root, "Data-1.13/Scripts/Intro.lua", path, sizeof(path)) && ja2c_file_exists(path);
}

static const char* custom_mod_path(const Ja2InstallOpts* opts, const Ja2Catalog* cat,
                                   const Ja2Component* component) {
    if (!component || strcmp(opts->mod_mode, "custom") != 0) return NULL;
    for (size_t i = opts->custom_mod_count; i > 0; --i) {
        if (!opts->custom_mod_paths[i - 1][0]) continue;
        const char* id = opts->custom_mods[i - 1];
        const Ja2Component* match = ja2c_find_component(cat, id);
        if (!match) match = ja2c_find_component_by_campaign(cat, id);
        if (match == component) return opts->custom_mod_paths[i - 1];
    }
    return NULL;
}

static bool install_base_113(const Ja2InstallOpts* opts, const Ja2Catalog* cat,
                             const Ja2SearchDirs* dirs, const Ja2HashSet* hashes,
                             const char* cache_dir, const char* game, char* err, size_t errsz) {
    char source[JA2C_MAX_PATH], destination[JA2C_MAX_PATH];
    if (has_base_113(game)) return true;

    prog_set(opts, 12, "Installing shared JA2 v1.13 data...");
    const Ja2Component* component = ja2c_find_component(cat, "sci-7609-ar");
    if (!component) {
        if (err && errsz) snprintf(err, errsz, "The JA2 v1.13 data archive is missing from the catalog");
        return false;
    }

    char stage[JA2C_MAX_PATH];
    if (snprintf(stage, sizeof(stage), "%s/.ja2n-base.XXXXXX", game) >= (int)sizeof(stage) ||
        !ja2c_mkdtemp(stage)) {
        if (err && errsz) snprintf(err, errsz, "Cannot stage the JA2 v1.13 base data");
        return false;
    }
    bool ok = ja2c_install_mod_component_from_path(component, custom_mod_path(opts, cat, component),
        stage, dirs, cache_dir, opts->offline_only, hashes, NULL, NULL, opts->log_cb, opts->userdata,
        NULL, 0, err, errsz);
    if (ok) {
        ok = has_base_113(stage);
        char marker[JA2C_MAX_PATH];
        ja2c_ci_dst(game, "Data-1.13", destination, sizeof(destination));
        ok = ok && destination[0] && !ja2c_is_symlink(destination) &&
             ja2c_mkdir_p(destination) && ja2c_is_dir(destination);
        ja2c_ci_dst(game, "Data-1.13/.ja2n-base113-incomplete", marker, sizeof(marker));
        ok = ok && marker[0] && !ja2c_is_symlink(marker) &&
             ja2c_write_file_atomic(marker, "incomplete\n", 11);
        const char* const layers[] = {"Data", "Data-1.13"};
        for (size_t i = 0; ok && i < sizeof(layers) / sizeof(layers[0]); ++i) {
            if (!ja2c_ci_find(stage, layers[i], source, sizeof(source))) continue;
            ja2c_ci_dst(game, layers[i], destination, sizeof(destination));
            ok = destination[0] && ja2c_copy_tree_filtered(source, destination, true, i == 0, true, false, NULL);
        }
        if (ok) ok = remove(marker) == 0;
        if (!ok && err && errsz) snprintf(err, errsz, "Cannot install the shared JA2 v1.13 data");
    }
    ja2c_remove_tree(stage);
    return ok;
}

static bool selected_campaign_needs_base_113(const Ja2Catalog* cat,
                                             const Ja2Component* const* selected, size_t count) {
    if (!ja2c_find_campaign(cat, "ja2-113")) return false;
    for (size_t i = 0; i < count; ++i) {
        /* sci-7609-ar already bundles Data-1.13 alongside Data-AR. */
        if (strcmp(selected[i]->id, "sci-7609-ar") == 0) return false;
    }
    for (size_t i = 0; i < count; ++i) {
        if (strcmp(selected[i]->id, "mod-iov-arsenal") == 0) return true;
    }

    for (size_t c = 0; c < cat->camp_count; ++c) {
        const Ja2CampaignMeta* campaign = &cat->campaigns[c];
        const Ja2Component* component = ja2c_find_component_by_campaign(cat, campaign->id);
        for (size_t i = 0; i < count; ++i) {
            if (selected[i] != component) continue;
            for (size_t layer = 0; layer < campaign->mod_layer_count; ++layer) {
                if (ja2c_strcasecmp(campaign->mod_layers[layer], "Data-1.13") == 0) return true;
            }
        }
    }
    return false;
}

static bool iov_is_regular_file(const char* path) {
#ifdef _WIN32
    struct _stat st;
    return !ja2c_is_symlink(path) && _stat(path, &st) == 0 && (st.st_mode & _S_IFMT) == _S_IFREG;
#else
    struct stat st;
    return lstat(path, &st) == 0 && S_ISREG(st.st_mode);
#endif
}

static bool find_iov_drop_file(const char* rel, const char* src, bool is_dir, bool is_symlink,
                               uint64_t size, void* userdata) {
    (void)size;
    const char* suffix = strchr(rel, '/');
    if (!is_dir && !is_symlink && suffix && suffix != rel &&
        ja2c_strcasecmp(suffix, "/TableData/Inventory/EnemyGunChoices.xml") == 0 &&
        iov_is_regular_file(src)) {
        *(bool*)userdata = true;
        return false;
    }
    return true;
}

static bool iov_has_campaign_drop_file(const char* drops_dir) {
    bool found = false;
    ja2c_walk_dir(drops_dir, find_iov_drop_file, &found);
    return found;
}

static bool iov_arsenal_ready(const char* root, const Ja2Catalog* cat) {
    char pool[JA2C_MAX_PATH], drops[JA2C_MAX_PATH], marker[JA2C_MAX_PATH];
    char table_data[JA2C_MAX_PATH], items_dir[JA2C_MAX_PATH], items_xml[JA2C_MAX_PATH];
    bool ready = !ja2c_is_symlink(root) && ja2c_is_dir(root) &&
                 (size_t)snprintf(pool, sizeof(pool), "%s/Pool", root) < sizeof(pool) &&
                 ja2c_ci_find(root, "Drops", drops, sizeof(drops)) &&
                 (size_t)snprintf(marker, sizeof(marker), "%s/.iov-arsenal-v1", pool) < sizeof(marker) &&
                 !ja2c_is_symlink(pool) && ja2c_is_dir(pool) && iov_is_regular_file(marker) &&
                 (size_t)snprintf(table_data, sizeof(table_data), "%s/TableData", pool) < sizeof(table_data) &&
                 !ja2c_is_symlink(table_data) &&
                 (size_t)snprintf(items_dir, sizeof(items_dir), "%s/Items", table_data) < sizeof(items_dir) &&
                 !ja2c_is_symlink(items_dir) &&
                 (size_t)snprintf(items_xml, sizeof(items_xml), "%s/Items.xml", items_dir) < sizeof(items_xml) &&
                 iov_is_regular_file(items_xml) &&
                 !ja2c_is_symlink(drops) && ja2c_is_dir(drops);
    if (!ready) return false;
    if (!cat || cat->camp_count == 0) return iov_has_campaign_drop_file(drops);

    char campaign_dir[JA2C_MAX_PATH], inventory[JA2C_MAX_PATH], choices_xml[JA2C_MAX_PATH];
    for (size_t i = 0; i < cat->camp_count; ++i) {
        const char* id = cat->campaigns[i].id;
        if (!id[0] || strpbrk(id, "/\\") || strcmp(id, ".") == 0 || strcmp(id, "..") == 0 ||
            !ja2c_ci_find(drops, id, campaign_dir, sizeof(campaign_dir)) ||
            ja2c_is_symlink(campaign_dir) || !ja2c_is_dir(campaign_dir) ||
            !ja2c_ci_find(campaign_dir, "TableData", table_data, sizeof(table_data)) ||
            ja2c_is_symlink(table_data) || !ja2c_is_dir(table_data) ||
            !ja2c_ci_find(table_data, "Inventory", inventory, sizeof(inventory)) ||
            ja2c_is_symlink(inventory) || !ja2c_is_dir(inventory) ||
            !ja2c_ci_find(inventory, "EnemyGunChoices.xml", choices_xml, sizeof(choices_xml)) ||
            !iov_is_regular_file(choices_xml)) return false;
    }
    return true;
}

static bool iov_publish_stage(const char* stage, const char* target) {
    /* A plain POSIX rename can replace an empty destination directory. */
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

bool ja2c_run_install(const Ja2InstallOpts* opts, char* err, size_t errsz) {
    if (!opts || !opts->prefix[0]) {
        if (err && errsz) snprintf(err, errsz, "Missing install prefix");
        return false;
    }
    if (err && errsz) err[0] = '\0';
    if (!opts->original[0] && !opts->gog_installer[0]) {
        if (err && errsz) snprintf(err, errsz, "Specify --original <dir> or --gog-installer <exe>");
        return false;
    }

    Ja2InstallOpts eff = *opts;
    {
        char cbuf[JA2C_MAX_PATH];
        if (ja2c_canonical_dir(eff.prefix, cbuf, sizeof(cbuf))) snprintf(eff.prefix, sizeof(eff.prefix), "%s", cbuf);
        if (eff.original[0] && ja2c_is_dir(eff.original) && ja2c_canonical_dir(eff.original, cbuf, sizeof(cbuf))) {
            snprintf(eff.original, sizeof(eff.original), "%s", cbuf);
        }
        if (eff.ub_original[0] && ja2c_is_dir(eff.ub_original) && ja2c_canonical_dir(eff.ub_original, cbuf, sizeof(cbuf))) {
            snprintf(eff.ub_original, sizeof(eff.ub_original), "%s", cbuf);
        }
        if (eff.pkg_root[0] && ja2c_is_dir(eff.pkg_root) && ja2c_canonical_dir(eff.pkg_root, cbuf, sizeof(cbuf))) {
            snprintf(eff.pkg_root, sizeof(eff.pkg_root), "%s", cbuf);
        }
    }

    uint64_t avail_b = 0, need_b = 0;
    const char* mode = eff.mod_mode[0] ? eff.mod_mode : "ar14";
    if (!ja2c_check_disk_space(eff.prefix, mode, &avail_b, &need_b)) {
        if (err && errsz) {
            snprintf(err, errsz, "Insufficient disk space on target drive: need %.1f GB, have %.1f GB",
                     (double)need_b / (1024.0 * 1024.0 * 1024.0),
                     (double)avail_b / (1024.0 * 1024.0 * 1024.0));
        }
        return false;
    }

    char game[JA2C_MAX_PATH], gog_tmp[JA2C_MAX_PATH];
    ja2c_path_join(game, sizeof(game), eff.prefix, "game");
    bool extracted_gog = false;
    bool ok = false;
    Ja2Catalog cat = {0};
    char update_ini_bak[JA2C_MAX_PATH] = "";
    char update_ini_orig[JA2C_MAX_PATH] = "";
    char user_ini_orig[4][JA2C_MAX_PATH];
    char user_ini_bak[4][JA2C_MAX_PATH];
    memset(user_ini_orig, 0, sizeof(user_ini_orig));
    memset(user_ini_bak, 0, sizeof(user_ini_bak));

    char orig_src[JA2C_MAX_PATH], orig_root[JA2C_MAX_PATH];
    if (eff.gog_installer[0]) {
        prog_set(&eff, 4, "Extracting GOG base installer...");
        const char* tmp_base = eff.prefix;
        if (eff.dry_run) {
#ifdef _WIN32
            char temp_dir[JA2C_MAX_PATH];
            tmp_base = getenv("TEMP");
            if (!tmp_base || !tmp_base[0]) {
                DWORD len = GetTempPathA(sizeof(temp_dir), temp_dir);
                if (!len || len >= sizeof(temp_dir)) {
                    if (err && errsz) snprintf(err, errsz, "Cannot find Windows temporary directory");
                    goto cleanup;
                }
                tmp_base = temp_dir;
            }
#else
            tmp_base = getenv("TMPDIR");
            if (!tmp_base || !tmp_base[0]) tmp_base = "/tmp";
#endif
            int n = snprintf(gog_tmp, sizeof(gog_tmp), "%s/.ja2n-gog-tmp.XXXXXX", tmp_base);
            if (n < 0 || (size_t)n >= sizeof(gog_tmp)) gog_tmp[0] = '\0';
        } else {
            int n = snprintf(gog_tmp, sizeof(gog_tmp), "%s/.ja2n-gog-tmp.XXXXXX", tmp_base);
            if (n < 0 || (size_t)n >= sizeof(gog_tmp) || !ja2c_mkdir_p(eff.prefix)) gog_tmp[0] = '\0';
        }
        if (!gog_tmp[0] || !ja2c_mkdtemp(gog_tmp)) {
            if (err && errsz) snprintf(err, errsz, "Cannot create GOG staging directory");
            goto cleanup;
        }
        extracted_gog = true;
        int n = snprintf(orig_src, sizeof(orig_src), "%s/extract", gog_tmp);
        if (n < 0 || (size_t)n >= sizeof(orig_src)) {
            if (err && errsz) snprintf(err, errsz, "GOG extraction path is too long");
            goto cleanup;
        }
        if (!ja2c_extract_gog_installer(eff.gog_installer, orig_src, eff.log_cb, eff.userdata, err, errsz)) {
            goto cleanup;
        }
    } else {
        snprintf(orig_src, sizeof(orig_src), "%s", eff.original);
    }

    bool is_wf_dlc = false;
    if (!ja2c_find_data_root(orig_src, orig_root, sizeof(orig_root), &is_wf_dlc, err, errsz)) {
        goto cleanup;
    }
    if (is_wf_dlc) log_msg(&eff, "Wildfire install detected: using bundled Jagged Alliance 2 Classic DLC.");

    char edition[64] = "";
    prog_set(&eff, 8, "Verifying Jagged Alliance 2 base files...");
    if (!ja2c_verify_base_dir(orig_root, eff.manifests_dir, eff.quick_verify, edition, sizeof(edition), err, errsz)) {
        if (!eff.force) goto cleanup;
        if (err && errsz) err[0] = '\0';
        log_msg(&eff, "Warning: base verification skipped due to --force.");
    }

    bool has_lang[5] = {0};
    char auto_lang[16] = "en", chosen_lang[16] = "en";
    ja2c_classify_langs(orig_root, eff.lang_manifests_dir, has_lang, auto_lang, sizeof(auto_lang));
    if (!eff.lang[0] || strcmp(eff.lang, "auto") == 0) {
        snprintf(chosen_lang, sizeof(chosen_lang), "%s", auto_lang);
    } else {
        snprintf(chosen_lang, sizeof(chosen_lang), "%s", eff.lang);
        int idx = -1;
        if (strcmp(chosen_lang, "en") == 0) idx = 0;
        else if (strcmp(chosen_lang, "de") == 0) idx = 1;
        else if (strcmp(chosen_lang, "fr") == 0) idx = 2;
        else if (strcmp(chosen_lang, "pl") == 0) idx = 3;
        else if (strcmp(chosen_lang, "ru") == 0) idx = 4;
        if (idx < 0 || (!has_lang[idx] && !eff.force)) {
            if (err && errsz) snprintf(err, errsz, "Requested language '%s' is not available in %s", chosen_lang, orig_root);
            goto cleanup;
        }
    }

    if (eff.ub_gog_installer[0] && !ja2c_file_exists(eff.ub_gog_installer)) {
        if (err && errsz) snprintf(err, errsz, "UB GOG installer not found: %s", eff.ub_gog_installer);
        goto cleanup;
    }
    if (eff.ub_original[0] && !eff.ub_gog_installer[0]) {
        char ub_data[JA2C_MAX_PATH], ub_marker[JA2C_MAX_PATH];
        if (!ja2c_ci_find(eff.ub_original, "Data", ub_data, sizeof(ub_data)) &&
            !ja2c_ci_find(eff.ub_original, "app/Data", ub_data, sizeof(ub_data))) {
            snprintf(ub_data, sizeof(ub_data), "%s", eff.ub_original);
        }
        if (!ja2c_is_dir(ub_data) ||
            !ja2c_ci_find(ub_data, "Campaigns/Unfinished Business/MAPS.SLF", ub_marker, sizeof(ub_marker)) ||
            !ja2c_slf_valid(ub_marker)) {
            if (err && errsz) snprintf(err, errsz, "Not a valid Unfinished Business folder (missing Data/Campaigns/Unfinished Business/MAPS.SLF).");
            goto cleanup;
        }
    }

    if (eff.dry_run) {
        log_msg(&eff, "[dry-run] Validation succeeded; no files written.");
        ok = true;
        goto cleanup;
    }

    ja2c_mkdir_p(eff.prefix);
    ja2c_mkdir_p(game);

    Ja2HashSet hashes;
    memset(&hashes, 0, sizeof(hashes));
    bool has_cat = eff.manifests_dir[0] && ja2c_catalog_load(&cat, eff.manifests_dir, err, errsz);
    if (eff.manifests_dir[0]) ja2c_load_base_hashes(eff.manifests_dir, &hashes);

    Ja2SearchDirs sdirs;
    ja2c_default_mod_search_dirs(&sdirs, eff.mods_dir, eff.pkg_root, eff.prefix);
    char cache_dir[JA2C_MAX_PATH];
    ja2c_path_join(cache_dir, sizeof(cache_dir), eff.prefix, "mods-cache");

    if (strcmp(mode, "base") != 0 && !has_cat) {
        if (err && errsz && !err[0]) snprintf(err, errsz, "Mod catalog missing; cannot install mods");
        ja2c_free_hash_set(&hashes);
        goto cleanup;
    }

    if (eff.update_mode) {
        if (ja2c_ci_find(game, "Ja2.ini", update_ini_orig, sizeof(update_ini_orig))) {
            ja2c_path_join(update_ini_bak, sizeof(update_ini_bak), game, ".ja2n-update-ja2ini.bak");
            if (!ja2c_copy_file_atomic(update_ini_orig, update_ini_bak)) {
                update_ini_bak[0] = '\0';
                update_ini_orig[0] = '\0';
            }
        }
        for (int ui = 0; ui < 4; ++ui) {
            if (ja2c_ci_find(game, UPDATE_USER_INIS[ui], user_ini_orig[ui], sizeof(user_ini_orig[ui]))) {
                char bname[64];
                snprintf(bname, sizeof(bname), ".ja2n-update-user-%d.bak", ui);
                ja2c_path_join(user_ini_bak[ui], sizeof(user_ini_bak[ui]), game, bname);
                if (!ja2c_copy_file_atomic(user_ini_orig[ui], user_ini_bak[ui])) {
                    user_ini_bak[ui][0] = '\0';
                    user_ini_orig[ui][0] = '\0';
                }
            }
        }
    }

    /* Copy/install order (Bug #11): verified mods FIRST -> GOG base SLFs/lang -> loose base */
    const Ja2Component* hud_scenery = has_cat ? ja2c_find_component(&cat, JA2C_HUD_SCENERY_COMPONENT) : NULL;
    const Ja2Component* legion_languages = has_cat ? ja2c_find_component(&cat, JA2C_LEGION2_LANGUAGE_COMPONENT) : NULL;
    if (has_cat && strcmp(mode, "base") == 0 && ja2c_find_campaign(&cat, "ja2-113")) {
        if (!install_base_113(&eff, &cat, &sdirs, &hashes, cache_dir, game, err, errsz)) {
            ja2c_free_hash_set(&hashes);
            goto cleanup;
        }
    }
    if (has_cat && strcmp(mode, "base") != 0) {
        const Ja2Component* sel[64];
        size_t sel_n = 0;
        if (strcmp(mode, "all") == 0) {
            Ja2SearchDirs cache = { .count = 1 };
            snprintf(cache.dirs[0], sizeof(cache.dirs[0]), "%s", cache_dir);
            for (size_t i = 0; i < cat.comp_count && sel_n < 64; ++i) {
                const Ja2Component* c = &cat.components[i];
                if (c == hud_scenery || c == legion_languages) continue;
                bool excluded = false;
                for (size_t j = 0; j < eff.without_mod_count; ++j) {
                    const char* id = eff.without_mods[j];
                    if (strcmp(c->id, id) == 0 || strcmp(c->campaign_id, id) == 0 ||
                        ja2c_find_component_by_campaign(&cat, id) == c) {
                        excluded = true;
                        break;
                    }
                }
                if (excluded) continue;
                if (eff.offline_only && strcmp(c->permission, "upstream_direct") == 0) {
                    const char* archive = c->download_archive[0] ? c->download_archive : c->archive;
                    uint64_t size = c->download_size ? c->download_size : c->size;
                    const char* sha = c->download_sha256[0] ? c->download_sha256 : c->sha256;
                    char local_p[JA2C_MAX_PATH];
                    if (!ja2c_find_local_mod(archive, &sdirs, size, sha, local_p, sizeof(local_p)) &&
                        !ja2c_find_local_mod(archive, &cache, size, sha, local_p, sizeof(local_p)) &&
                        !(strcmp(archive, c->archive) != 0 &&
                          (ja2c_find_local_mod(c->archive, &sdirs, c->size, c->sha256, local_p, sizeof(local_p)) ||
                           ja2c_find_local_mod(c->archive, &cache, c->size, c->sha256, local_p, sizeof(local_p))))) {
                        char msg[256];
                        snprintf(msg, sizeof(msg), "Skipping optional upstream_direct component in offline mode: %s", c->id);
                        log_msg(&eff, msg);
                        continue;
                    }
                }
                sel[sel_n++] = c;
            }
        } else if (strcmp(mode, "ar14") == 0) {
            const Ja2Component* c = ja2c_find_component(&cat, "sci-7609-ar");
            if (c) sel[sel_n++] = c;
        } else if (strcmp(mode, "custom") == 0) {
            for (size_t i = 0; i < eff.custom_mod_count && sel_n < 64; ++i) {
                const Ja2Component* c = ja2c_find_component(&cat, eff.custom_mods[i]);
                if (!c) c = ja2c_find_component_by_campaign(&cat, eff.custom_mods[i]);
                if (!c) {
                    if (err && errsz) snprintf(err, errsz, "Unknown mod id: %s", eff.custom_mods[i]);
                    ja2c_free_hash_set(&hashes);
                    goto cleanup;
                }
                if (c != legion_languages) sel[sel_n++] = c;
            }
            if (selected_campaign_needs_base_113(&cat, sel, sel_n) &&
                !install_base_113(&eff, &cat, &sdirs, &hashes, cache_dir, game, err, errsz)) {
                ja2c_free_hash_set(&hashes);
                goto cleanup;
            }
        }
        for (size_t i = 0; i < sel_n; ++i) {
            int pct = 12 + (int)((53 * (i + 1)) / (sel_n ? sel_n : 1));
            char stmsg[256];
            snprintf(stmsg, sizeof(stmsg), "Installing mod (%zu/%zu): %s", i + 1, sel_n, sel[i]->name);
            prog_set(&eff, pct, stmsg);
            log_msg(&eff, stmsg);
            char rsha_buf[65] = "";
            if (!ja2c_install_mod_component_from_path(sel[i], custom_mod_path(&eff, &cat, sel[i]),
                    game, &sdirs, cache_dir, eff.offline_only, &hashes, NULL, NULL, eff.log_cb,
                    eff.userdata, rsha_buf, sizeof(rsha_buf), err, errsz)) {
                ja2c_free_hash_set(&hashes);
                goto cleanup;
            }
            const char* rsha = rsha_buf[0] ? rsha_buf : (sel[i]->download_sha256[0] ? sel[i]->download_sha256 : sel[i]->sha256);
            if (sel[i] == hud_scenery) hud_scenery = NULL;
            for (size_t j = 0; j < cat.camp_count; ++j) {
                if (strcmp(cat.campaigns[j].component_id, sel[i]->id) == 0) {
                    ja2c_record_installed_mod(game, cat.campaigns[j].id, rsha);
                }
            }
        }
    }
    if (!ja2c_install_staged_hud_scenery(hud_scenery, game, &sdirs, &hashes, eff.log_cb, eff.userdata, err, errsz) ||
        !ja2c_install_legion2_languages_from_path(legion_languages, custom_mod_path(&eff, &cat, legion_languages),
            game, &sdirs, &hashes, eff.log_cb, eff.userdata, err, errsz)) {
        ja2c_free_hash_set(&hashes);
        goto cleanup;
    }
    ja2c_free_hash_set(&hashes);

    if (update_ini_bak[0] && !restore_ini_backup(game, "Ja2.ini", update_ini_orig, update_ini_bak)) {
        if (err && errsz) snprintf(err, errsz, "Failed restoring Ja2.ini");
        goto cleanup;
    }
    for (int ui = 0; ui < 4; ++ui) {
        if (user_ini_bak[ui][0] && !restore_ini_backup(game, UPDATE_USER_INIS[ui], user_ini_orig[ui], user_ini_bak[ui])) {
            if (err && errsz) snprintf(err, errsz, "Failed restoring %s", UPDATE_USER_INIS[ui]);
            goto cleanup;
        }
    }

    if (eff.original_title) {
        static const char* const title_dirs[3] = {
            "Data-AR/Loadscreens", "Data/Loadscreens", "Data-1.13/Loadscreens"
        };
        static const char* const title_names[6] = {
            "JA2LOGO.png", "JA2LOGO.sti", "JA2LOGO.pcx",
            "MAINMENUBACKGROUND.png", "MAINMENUBACKGROUND.sti", "SPLASH.sti"
        };
        for (int di = 0; di < 3; ++di) {
            for (int ti = 0; ti < 6; ++ti) {
                char rel[128], tf[JA2C_MAX_PATH];
                snprintf(rel, sizeof(rel), "%s/%s", title_dirs[di], title_names[ti]);
                if (ja2c_ci_find(game, rel, tf, sizeof(tf))) {
                    log_msg(&eff, "Removing mod title override (--original-title).");
                    remove(tf);
                }
            }
        }
    }

    prog_set(&eff, 70, "Installing base game archives & language files...");
    if (!ja2c_install_base_slfs_and_lang(&eff, orig_root, chosen_lang, game, err, errsz)) goto cleanup;

    prog_set(&eff, 80, "Installing I.M.P. portraits, +AI tactical & optional UB...");
    ja2c_install_imp_and_plusai(&eff, game);
    if (!ja2c_install_ub_base(&eff, game, err, errsz)) goto cleanup;

    prog_set(&eff, 86, "Applying INI presets & native settings...");
    Ja2PresetRule extra[3];
    memset(extra, 0, sizeof(extra));
    snprintf(extra[0].rel_file, sizeof(extra[0].rel_file), "Ja2.ini");
    snprintf(extra[0].section, sizeof(extra[0].section), "Native");
    snprintf(extra[0].key, sizeof(extra[0].key), "input");
    snprintf(extra[0].value, sizeof(extra[0].value), "%s", eff.input[0] ? eff.input : "pad,touch,mouse,keyboard");
    snprintf(extra[1].rel_file, sizeof(extra[1].rel_file), "Ja2.ini");
    snprintf(extra[1].section, sizeof(extra[1].section), "Native");
    snprintf(extra[1].key, sizeof(extra[1].key), "coop");
    snprintf(extra[1].value, sizeof(extra[1].value), "%s", eff.coop ? "1" : "0");
    snprintf(extra[2].rel_file, sizeof(extra[2].rel_file), "Ja2.ini");
    snprintf(extra[2].section, sizeof(extra[2].section), "Native");
    snprintf(extra[2].key, sizeof(extra[2].key), "adult_content");
    snprintf(extra[2].value, sizeof(extra[2].value), "%s", eff.adult_content ? "1" : "0");
    ja2c_ini_apply_preset(game, strcmp(mode, "base") == 0 ? NULL : eff.preset_path,
                          extra, sizeof(extra) / sizeof(extra[0]), eff.update_mode, false, NULL);
    if (!eff.update_mode) {
        /* Base-only installs and custom presets may omit display settings. */
        const char* sections[] = {"Native", "Native", "Native", "Native", "Native", "Native"};
        const char* keys[] = {"filter", "integer_scale", "xbr_lv2_noblend", "crt", "crt_scanlines", "arcade_curve"};
        const char* values[] = {"linear", "0", "0", "1", "1", "0"};
        char path[JA2C_MAX_PATH], value[64];
        ja2c_ci_dst(game, "Ja2.ini", path, sizeof(path));
        size_t configured = 0;
        for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i)
            configured += ja2c_ini_get(path, sections[i], keys[i], value, sizeof(value));
        if (!configured)
            ja2c_ini_set_entries_in_sections(path, sections, keys, values, sizeof(keys) / sizeof(keys[0]));
    }

    prog_set(&eff, 92, "Copying binaries, manifests & credits...");
    char dst_bin[JA2C_MAX_PATH], dst_lib[JA2C_MAX_PATH], dst_inst[JA2C_MAX_PATH];
    char dst_man[JA2C_MAX_PATH], dst_lman[JA2C_MAX_PATH], dst_pre[JA2C_MAX_PATH];
    ja2c_path_join(dst_bin, sizeof(dst_bin), eff.prefix, "bin");
    ja2c_path_join(dst_lib, sizeof(dst_lib), eff.prefix, "lib");
    ja2c_path_join(dst_inst, sizeof(dst_inst), eff.prefix, "installer");
    ja2c_path_join(dst_man, sizeof(dst_man), dst_inst, "manifests");
    ja2c_path_join(dst_lman, sizeof(dst_lman), eff.prefix, "manifests/lang");
    ja2c_path_join(dst_pre, sizeof(dst_pre), dst_inst, "preset");

    if (eff.bin_dir[0] && ja2c_is_dir(eff.bin_dir)) {
        if (!ja2c_mkdir_p(dst_bin) || !ja2c_copy_tree_filtered(eff.bin_dir, dst_bin, false, false, false, false, NULL)) {
            if (err && errsz) snprintf(err, errsz, "Failed copying binaries to %s", dst_bin);
            goto cleanup;
        }
        ja2c_walk_dir(dst_bin, chmod_bins_cb, NULL);
    }
    {
        char src_lib[JA2C_MAX_PATH];
        ja2c_path_join(src_lib, sizeof(src_lib), opts->pkg_root, "lib");
        if (ja2c_is_dir(src_lib)) {
            if (!ja2c_mkdir_p(dst_lib) || !ja2c_copy_lib_tree(src_lib, dst_lib)) {
                if (err && errsz) snprintf(err, errsz, "Failed copying shared libraries to %s", dst_lib);
                goto cleanup;
            }
        }
    }
    copy_support_tree(opts->pkg_root, "installer/manifests", "manifests", dst_man);
    copy_support_tree(opts->pkg_root, "manifests/lang", "installer/manifests/lang", dst_lman);
    copy_support_tree(opts->pkg_root, "installer/preset", "preset", dst_pre);

    char dst_faces[JA2C_MAX_PATH], dst_plus_ai[JA2C_MAX_PATH], dst_shaders[JA2C_MAX_PATH];
    ja2c_path_join(dst_faces, sizeof(dst_faces), dst_inst, "custom_imp_faces");
    ja2c_path_join(dst_plus_ai, sizeof(dst_plus_ai), dst_inst, "plus_ai");
    ja2c_path_join(dst_shaders, sizeof(dst_shaders), eff.prefix, "Shaders");
    copy_support_tree(opts->pkg_root, "installer/custom_imp_faces", "custom_imp_faces", dst_faces);
    copy_support_tree(opts->pkg_root, "installer/plus_ai", "plus_ai", dst_plus_ai);
    copy_support_tree(opts->pkg_root, "Shaders", NULL, dst_shaders);

    char tools_dir[JA2C_MAX_PATH], metavira_src[JA2C_MAX_PATH], metavira_dst[JA2C_MAX_PATH];
    ja2c_path_join(tools_dir, sizeof(tools_dir), eff.prefix, "tools");
    ja2c_path_join(metavira_src, sizeof(metavira_src), opts->pkg_root, "tools/metavira-to-113.py");
    ja2c_path_join(metavira_dst, sizeof(metavira_dst), tools_dir, "metavira-to-113.py");
    if (ja2c_file_exists(metavira_src) && !ja2c_is_dir(metavira_src) && !ja2c_is_symlink(metavira_src) &&
        !ja2c_is_symlink(opts->prefix) && !ja2c_is_symlink(eff.prefix) &&
        !ja2c_is_symlink(tools_dir) && !ja2c_is_symlink(metavira_dst)) {
        ja2c_copy_file_atomic(metavira_src, metavira_dst);
    }

    {
        char iov_src[JA2C_MAX_PATH];
        if (!ja2c_ci_find(game, "Data-IoV-Arsenal-Src", iov_src, sizeof(iov_src)) ||
            !ja2c_is_dir(iov_src)) {
            goto iov_done;
        }

        char merger_src[JA2C_MAX_PATH], merger[JA2C_MAX_PATH];
        bool merger_path_fits =
            (size_t)snprintf(merger, sizeof(merger), "%s/iov-arsenal-merge.py", tools_dir) < sizeof(merger);
        bool copied_merger = false;
        if (merger_path_fits && opts->pkg_root[0] &&
            ja2c_ci_find(opts->pkg_root, "tools/iov-arsenal-merge.py", merger_src, sizeof(merger_src)) &&
            iov_is_regular_file(merger_src) &&
            !ja2c_is_symlink(opts->prefix) && !ja2c_is_symlink(eff.prefix) &&
            !ja2c_is_symlink(tools_dir) && !ja2c_is_symlink(merger)) {
            copied_merger = ja2c_copy_file_atomic(merger_src, merger);
        }

        char profiles_dir[JA2C_MAX_PATH], shared[JA2C_MAX_PATH], iov_target[JA2C_MAX_PATH];
        ja2c_ci_dst(game, "Profiles", profiles_dir, sizeof(profiles_dir));
        ja2c_ci_dst(profiles_dir, "Shared", shared, sizeof(shared));
        if (!profiles_dir[0] || !shared[0] ||
            ja2c_is_symlink(game) || ja2c_is_symlink(profiles_dir) || ja2c_is_symlink(shared)) {
            log_msg(&eff, "Warning: IoV arsenal generation skipped because output paths are unsafe; will auto-build on launch.");
            goto iov_done;
        }

        char stock_dir[JA2C_MAX_PATH], cjson[JA2C_MAX_PATH], base_dir[JA2C_MAX_PATH];
        char fp[13];
        if (ja2c_is_symlink(iov_src) ||
            !ja2c_ci_find(game, "Data-1.13", stock_dir, sizeof(stock_dir)) ||
            ja2c_is_symlink(dst_inst) || !ja2c_is_dir(dst_man) ||
            !ja2c_ci_find(dst_man, "campaigns.json", cjson, sizeof(cjson))) {
            log_msg(&eff, "Warning: IoV arsenal inputs could not be fingerprinted; will auto-build on launch.");
            goto iov_done;
        }
        if (!merger_path_fits || ja2c_is_symlink(opts->prefix) || ja2c_is_symlink(eff.prefix) ||
            ja2c_is_symlink(tools_dir) || !iov_is_regular_file(merger)) {
            log_msg(&eff, "Warning: IoV arsenal generation requires a safe copy of the packaged merger from this install; will auto-build on launch.");
            goto iov_done;
        }
        if (!ja2c_ci_find(game, "Data", base_dir, sizeof(base_dir)) ||
            ja2c_is_symlink(base_dir) || !ja2c_is_dir(base_dir)) {
            base_dir[0] = '\0';
        }
        if (!ja2c_iov_input_fingerprint(game, stock_dir, iov_src, cjson, merger, base_dir[0] ? base_dir : NULL, fp)) {
            log_msg(&eff, "Warning: IoV arsenal inputs could not be fingerprinted; will auto-build on launch.");
            goto iov_done;
        }
        if ((size_t)snprintf(iov_target, sizeof(iov_target), "%s/IoVArsenal-%s", shared, fp) >= sizeof(iov_target) ||
            ja2c_is_symlink(iov_target)) {
            log_msg(&eff, "Warning: IoV arsenal generation skipped because output paths are unsafe; will auto-build on launch.");
            goto iov_done;
        }
        if (iov_arsenal_ready(iov_target, has_cat ? &cat : NULL)) goto iov_done;
        if (!copied_merger) {
            log_msg(&eff, "Warning: IoV arsenal generation requires a safe copy of the packaged merger from this install; will auto-build on launch.");
            goto iov_done;
        }

        char stage[JA2C_MAX_PATH - 4];
        if ((size_t)snprintf(stage, sizeof(stage), "%s/.ja2n-iov-stage.XXXXXX", shared) >= sizeof(stage) ||
            !ja2c_mkdir_p(shared) || !ja2c_mkdtemp(stage)) {
            log_msg(&eff, "Warning: IoV arsenal generation skipped because staging could not be created; will auto-build on launch.");
            goto iov_done;
        }
        bool publish_failed = false;
        char stage_pool[JA2C_MAX_PATH], stage_drops[JA2C_MAX_PATH];
        if ((size_t)snprintf(stage_pool, sizeof(stage_pool), "%s/Pool", stage) >= sizeof(stage_pool) ||
            (size_t)snprintf(stage_drops, sizeof(stage_drops), "%s/Drops", stage) >= sizeof(stage_drops)) {
            log_msg(&eff, "Warning: IoV arsenal generation skipped because staging paths are too long; will auto-build on launch.");
            goto iov_cleanup;
        }
        log_msg(&eff, "Building merged IoV arsenal & 27-campaign drops...");
        const char* argv[] = {
            "python3", merger, "--stock-dir", stock_dir, "--iov-dir", iov_src,
            "--out-dir", stage_pool, "--drops-out", stage_drops, "--campaigns-json", cjson,
            base_dir[0] ? "--base-data-dir" : NULL, base_dir, NULL
        };
        int ec = -1;
        int rc = ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec);
#ifdef _WIN32
        if ((rc != 0 || ec != 0) &&
            ja2c_remove_tree(stage_pool) && ja2c_remove_tree(stage_drops)) {
            argv[0] = "python";
            rc = ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec);
        }
#endif
        if (rc != 0) {
            log_msg(&eff, "Warning: IoV arsenal generation failed to run the merger (requires python3); will auto-build on launch.");
            goto iov_cleanup;
        }
        if (ec != 0 || !iov_arsenal_ready(stage, has_cat ? &cat : NULL)) {
            log_msg(&eff, "Warning: IoV arsenal generation failed or produced incomplete output; will auto-build on launch.");
            goto iov_cleanup;
        }
        if (ja2c_is_symlink(game) || ja2c_is_symlink(profiles_dir) || ja2c_is_symlink(shared) ||
            ja2c_is_symlink(iov_target)) {
            log_msg(&eff, "Warning: IoV arsenal publication failed because output paths are unsafe; will auto-build on launch.");
            goto iov_cleanup;
        }
        if (ja2c_is_dir(iov_target) && !ja2c_is_symlink(iov_target) &&
            !iov_arsenal_ready(iov_target, has_cat ? &cat : NULL)) {
            char broken[JA2C_MAX_PATH];
            if ((size_t)snprintf(broken, sizeof(broken), "%s.broken", stage) < sizeof(broken) &&
                !ja2c_file_exists(broken) && !ja2c_is_symlink(broken) &&
                iov_publish_stage(iov_target, broken)) {
                if (iov_publish_stage(stage, iov_target)) {
                    if (!ja2c_remove_tree(broken)) {
                        log_msg(&eff, "Warning: could not remove the incomplete IoV arsenal backup.");
                    }
                    goto iov_done;
                }
                if (!iov_publish_stage(broken, iov_target)) {
                    log_msg(&eff, "Warning: could not restore the incomplete IoV arsenal from its backup.");
                }
            }
        } else if (iov_publish_stage(stage, iov_target)) {
            goto iov_done;
        }
        publish_failed = true;

    iov_cleanup:
        if (ja2c_file_exists(stage) && !ja2c_remove_tree(stage)) {
            log_msg(&eff, "Warning: could not remove IoV staging directory.");
        }
        if (publish_failed && !iov_arsenal_ready(iov_target, has_cat ? &cat : NULL)) {
            log_msg(&eff, "Warning: IoV arsenal publication failed; will auto-build on launch.");
        }
    iov_done:
        ;
    }

    char gcdb_src[JA2C_MAX_PATH], gcdb_dst1[JA2C_MAX_PATH], gcdb_dst2[JA2C_MAX_PATH];
    ja2c_path_join(gcdb_src, sizeof(gcdb_src), opts->pkg_root, "installer/gamecontrollerdb.txt");
    if (!ja2c_file_exists(gcdb_src)) ja2c_path_join(gcdb_src, sizeof(gcdb_src), opts->pkg_root, "gamecontrollerdb.txt");
    if (ja2c_file_exists(gcdb_src)) {
        ja2c_path_join(gcdb_dst1, sizeof(gcdb_dst1), game, "gamecontrollerdb.txt");
        ja2c_path_join(gcdb_dst2, sizeof(gcdb_dst2), dst_inst, "gamecontrollerdb.txt");
        ja2c_copy_file_atomic(gcdb_src, gcdb_dst1);
        ja2c_copy_file_atomic(gcdb_src, gcdb_dst2);
    }

    char cred_src[JA2C_MAX_PATH], cred_d1[JA2C_MAX_PATH], cred_d2[JA2C_MAX_PATH];
    ja2c_path_join(cred_src, sizeof(cred_src), opts->pkg_root, "CREDITS.md");
    if (ja2c_file_exists(cred_src)) {
        ja2c_path_join(cred_d1, sizeof(cred_d1), eff.prefix, "CREDITS.md");
        ja2c_path_join(cred_d2, sizeof(cred_d2), game, "CREDITS.md");
        ja2c_copy_file_atomic(cred_src, cred_d1);
        ja2c_copy_file_atomic(cred_src, cred_d2);
    }

    char rec_path[JA2C_MAX_PATH], lang_path[JA2C_MAX_PATH];
    ja2c_path_join(rec_path, sizeof(rec_path), eff.prefix, ".ja2n-install.json");
    ja2c_path_join(lang_path, sizeof(lang_path), game, ".ja2n-launch-lang");
    if (!ja2c_write_file_atomic(lang_path, chosen_lang, strlen(chosen_lang))) {
        if (err && errsz) snprintf(err, errsz, "Failed writing %s", lang_path);
        goto cleanup;
    }

    Ja2StrBuf rsb;
    ja2c_sb_init(&rsb);
    ja2c_sb_append(&rsb, "{\n  \"version\": \"" JA2N_VERSION "\",\n  \"edition\": ");
    ja2_json_escape(&rsb, edition);
    ja2c_sb_append(&rsb, ",\n  \"lang\": ");
    ja2_json_escape(&rsb, chosen_lang);
    ja2c_sb_append(&rsb, ",\n  \"mod_mode\": ");
    ja2_json_escape(&rsb, mode);
    ja2c_sb_append(&rsb, "\n}\n");
    bool wrote_rec = ja2c_write_file_atomic(rec_path, rsb.data ? rsb.data : "", rsb.len);
    ja2c_sb_free(&rsb);
    if (!wrote_rec) {
        if (err && errsz) snprintf(err, errsz, "Failed writing %s", rec_path);
        goto cleanup;
    }

    prog_set(&eff, 96, "Creating launchers & shortcuts...");
    if (!ja2c_write_platform_shortcuts(&eff, chosen_lang, err, errsz)) goto cleanup;

    if (!eff.no_selftest) {
        char bin_test[JA2C_MAX_PATH], bname[64];
#if defined(_WIN32)
        snprintf(bname, sizeof(bname), "ja2-%s.exe", chosen_lang);
#else
        snprintf(bname, sizeof(bname), "ja2-%s", chosen_lang);
#endif
        ja2c_path_join(bin_test, sizeof(bin_test), dst_bin, bname);
        if (ja2c_file_exists(bin_test)) {
            int ec = 0;
            const char* argv[] = {bin_test, "--version", NULL};
            if (ja2c_run_process(argv, game, NULL, NULL, 0, &ec) != 0 || ec != 0) {
                log_msg(&eff, "Warning: installed binary --version check returned non-zero.");
            }
        }
    }

    prog_set(&eff, 100, "Installation complete!");
    ok = true;

cleanup:
    ja2c_catalog_free(&cat);
    cleanup_ini_backup(&eff, ok, game, "Ja2.ini", update_ini_orig, update_ini_bak);
    for (int ui = 0; ui < 4; ++ui) {
        cleanup_ini_backup(&eff, ok, game, UPDATE_USER_INIS[ui], user_ini_orig[ui], user_ini_bak[ui]);
    }
    if (extracted_gog) ja2c_remove_tree(gog_tmp);
    return ok;
}

static bool remove_owned_prefix_entry(const char* prefix, const char* name) {
#ifdef _WIN32
    if (ja2c_strcasecmp(name, ".ja2n-install.json") == 0) return true;
#else
    if (strcmp(name, ".ja2n-install.json") == 0) return true;
#endif
    static const char* const owned[] = {
        "bin", "lib", "docs", "installer", "manifests", "Shaders", "tools", "game",
        "CHANGELOG.md", "CREDITS.md", "LEGAL.md", "LICENSE", "LICENSES.md", "README.md",
        "VERSION", "install", "setup-gui", "play-ja2", "ja2-launcher", "ja2-campaigns", "launch.sh",
        "Play Jagged Alliance 2.bat", "JA2 Campaigns.bat", "JA2 Launcher.bat"
    };
#ifdef _WIN32
    bool cache_entry = ja2c_strcasecmp(name, "mods-cache") == 0;
#else
    bool cache_entry = strcmp(name, "mods-cache") == 0;
#endif
    if (cache_entry) {
        char path[JA2C_MAX_PATH];
        int n = snprintf(path, sizeof(path), "%s/%s", prefix, name);
        if (n < 0 || (size_t)n >= sizeof(path)) return false;
#ifdef _WIN32
        return RemoveDirectoryA(path) || GetLastError() == ERROR_DIR_NOT_EMPTY;
#else
        return rmdir(path) == 0 || errno == ENOTEMPTY || errno == EEXIST;
#endif
    }
    bool remove_entry = strncmp(name, ".ja2n-", 6) == 0;
    for (size_t i = 0; !remove_entry && i < sizeof(owned) / sizeof(*owned); ++i) {
#ifdef _WIN32
        remove_entry = ja2c_strcasecmp(name, owned[i]) == 0;
#else
        remove_entry = strcmp(name, owned[i]) == 0;
#endif
    }
    if (!remove_entry) return true;
    char path[JA2C_MAX_PATH];
    int n = snprintf(path, sizeof(path), "%s/%s", prefix, name);
    return n >= 0 && (size_t)n < sizeof(path) && ja2c_remove_tree(path);
}

bool ja2c_run_uninstall(const Ja2InstallOpts* opts, char* err, size_t errsz) {
    if (!opts || !opts->prefix[0]) {
        if (err && errsz) snprintf(err, errsz, "Missing prefix");
        return false;
    }
    char rec[JA2C_MAX_PATH];
    ja2c_path_join(rec, sizeof(rec), opts->prefix, ".ja2n-install.json");
    if (!ja2c_is_dir(opts->prefix) || !ja2c_file_exists(rec)) {
        if (err && errsz) snprintf(err, errsz, "%s has no .ja2n-install.json; refusing to delete", opts->prefix);
        return false;
    }
    if (!opts->purge_saves && !opts->yes) {
        char profs[JA2C_MAX_PATH];
        ja2c_path_join(profs, sizeof(profs), opts->prefix, "game/Profiles");
        int saves = 0;
        if (ja2c_is_dir(profs)) ja2c_walk_dir(profs, save_scan_cb, &saves);
        if (saves > 0) {
            if (err && errsz) snprintf(err, errsz, "Found save files in %s; back them up or pass --yes/--purge-saves", profs);
            return false;
        }
    }
    if (opts->dry_run) return true;
    ja2c_remove_platform_shortcuts(opts);
    bool ok = true;
#ifdef _WIN32
    char pattern[JA2C_MAX_PATH];
    int n = snprintf(pattern, sizeof(pattern), "%s/*", opts->prefix);
    if (n < 0 || (size_t)n >= sizeof(pattern)) return false;
    WIN32_FIND_DATAA entry;
    HANDLE dir = FindFirstFileA(pattern, &entry);
    if (dir == INVALID_HANDLE_VALUE) return false;
    do {
        if (!remove_owned_prefix_entry(opts->prefix, entry.cFileName)) ok = false;
    } while (FindNextFileA(dir, &entry));
    if (GetLastError() != ERROR_NO_MORE_FILES) ok = false;
    FindClose(dir);
    if (ok && remove(rec) != 0) ok = false;
    if (ok && !RemoveDirectoryA(opts->prefix) && GetLastError() != ERROR_DIR_NOT_EMPTY) ok = false;
#else
    DIR* dir = opendir(opts->prefix);
    if (!dir) return false;
    for (;;) {
        errno = 0;
        struct dirent* entry = readdir(dir);
        if (!entry) {
            if (errno) ok = false;
            break;
        }
        if (!remove_owned_prefix_entry(opts->prefix, entry->d_name)) ok = false;
    }
    if (closedir(dir) != 0) ok = false;
    if (ok && remove(rec) != 0) ok = false;
    if (ok && rmdir(opts->prefix) != 0 && errno != ENOTEMPTY && errno != EEXIST) ok = false;
#endif
    if (!ok && err && errsz) snprintf(err, errsz, "Failed removing installer files in %s", opts->prefix);
    return ok;
}
