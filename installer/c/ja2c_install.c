#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.5.2"
#endif

const char* JA2C_DISCLAIMER = "JA2 Native Port (https://github.com/kolim4801/one13-native)\n"
                              "An unofficial, non-commercial fan port of Jagged Alliance 2 v1.13 r7609.\n"
                              "Derivative work licensed under the Strategy First Inc. SFI Source Code License Agreement (SFI-SCLA).\n"
                              "Contains no copyrighted game data; requires your own legal copy of Jagged Alliance 2 / UB.";

#include "ja2c_install_int.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(_WIN32)
#include <sys/stat.h>
#endif

bool ja2c_import_classic_base(const char* game_dir, const char* manifests_dir, const char* lang_manifests_dir,
                              const char* src_path, bool is_gog_exe, const char* lang,
                              Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    if (!game_dir || !game_dir[0] || !src_path || !src_path[0]) {
        if (err && errsz) snprintf(err, errsz, "Invalid game_dir or src_path");
        return false;
    }

    if (is_gog_exe && ja2c_is_dir(src_path)) {
        if (err && errsz) snprintf(err, errsz, "Expected a GOG setup .exe file, selected a folder");
        return false;
    }
    if (!is_gog_exe && strlen(src_path) >= 4 && ja2c_strcasecmp(src_path + strlen(src_path) - 4, ".exe") == 0) {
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
    ja2c_path_join(tmp, sizeof(tmp), game_dir, ".ja2n-classic-tmp");
    
    char orig_root[JA2C_MAX_PATH];
    if (is_gog_exe) {
        if (!ja2c_extract_gog_installer(src_path, tmp, log_cb, userdata, err, errsz)) {
            ja2c_remove_tree(tmp);
            return false;
        }
        snprintf(opts.gog_installer, sizeof(opts.gog_installer), "%s", src_path);
        snprintf(orig_root, sizeof(orig_root), "%s", tmp);
    } else {
        snprintf(opts.original, sizeof(opts.original), "%s", src_path);
        snprintf(orig_root, sizeof(orig_root), "%s", src_path);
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

    bool ok = ja2c_install_base_slfs_and_lang(&opts, data_root, chosen_lang, game_dir, err, errsz);
    if (ok) {
        ja2c_install_imp_and_plusai(&opts, game_dir);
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

bool ja2c_run_install(const Ja2InstallOpts* opts, char* err, size_t errsz) {
    if (!opts || !opts->prefix[0]) {
        if (err && errsz) snprintf(err, errsz, "Missing install prefix");
        return false;
    }
    if (!opts->original[0] && !opts->gog_installer[0]) {
        if (err && errsz) snprintf(err, errsz, "Specify --original <dir> or --gog-installer <exe>");
        return false;
    }

    uint64_t avail_b = 0, need_b = 0;
    const char* mode = opts->mod_mode[0] ? opts->mod_mode : "ar14";
    if (!ja2c_check_disk_space(opts->prefix, mode, &avail_b, &need_b)) {
        if (err && errsz) {
            snprintf(err, errsz, "Insufficient disk space on target drive: need %.1f GB, have %.1f GB",
                     (double)need_b / (1024.0 * 1024.0 * 1024.0),
                     (double)avail_b / (1024.0 * 1024.0 * 1024.0));
        }
        return false;
    }

    char game[JA2C_MAX_PATH], gog_tmp[JA2C_MAX_PATH];
    ja2c_path_join(game, sizeof(game), opts->prefix, "game");
    ja2c_path_join(gog_tmp, sizeof(gog_tmp), opts->prefix, ".ja2n-gog-tmp");
    bool extracted_gog = false;
    bool ok = false;
    char update_ini_bak[JA2C_MAX_PATH] = "";

    char orig_src[JA2C_MAX_PATH], orig_root[JA2C_MAX_PATH];
    if (opts->gog_installer[0]) {
        prog_set(opts, 4, "Extracting GOG base installer...");
        if (!ja2c_extract_gog_installer(opts->gog_installer, gog_tmp, opts->log_cb, opts->userdata, err, errsz)) {
            goto cleanup;
        }
        extracted_gog = true;
        snprintf(orig_src, sizeof(orig_src), "%s", gog_tmp);
    } else {
        snprintf(orig_src, sizeof(orig_src), "%s", opts->original);
    }

    bool is_wf_dlc = false;
    if (!ja2c_find_data_root(orig_src, orig_root, sizeof(orig_root), &is_wf_dlc, err, errsz)) {
        goto cleanup;
    }
    if (is_wf_dlc) log_msg(opts, "Wildfire install detected: using bundled Jagged Alliance 2 Classic DLC.");

    char edition[64] = "";
    prog_set(opts, 8, "Verifying Jagged Alliance 2 base files...");
    if (!ja2c_verify_base_dir(orig_root, opts->manifests_dir, opts->quick_verify, edition, sizeof(edition), err, errsz)) {
        if (!opts->force) goto cleanup;
        log_msg(opts, "Warning: base verification skipped due to --force.");
    }

    bool has_lang[5] = {0};
    char auto_lang[16] = "en", chosen_lang[16] = "en";
    ja2c_classify_langs(orig_root, opts->lang_manifests_dir, has_lang, auto_lang, sizeof(auto_lang));
    if (!opts->lang[0] || strcmp(opts->lang, "auto") == 0) {
        snprintf(chosen_lang, sizeof(chosen_lang), "%s", auto_lang);
    } else {
        snprintf(chosen_lang, sizeof(chosen_lang), "%s", opts->lang);
        int idx = -1;
        if (strcmp(chosen_lang, "en") == 0) idx = 0;
        else if (strcmp(chosen_lang, "de") == 0) idx = 1;
        else if (strcmp(chosen_lang, "fr") == 0) idx = 2;
        else if (strcmp(chosen_lang, "pl") == 0) idx = 3;
        else if (strcmp(chosen_lang, "ru") == 0) idx = 4;
        if (idx < 0 || (!has_lang[idx] && !opts->force)) {
            if (err && errsz) snprintf(err, errsz, "Requested language '%s' is not available in %s", chosen_lang, orig_root);
            goto cleanup;
        }
    }

    if (opts->dry_run) {
        log_msg(opts, "[dry-run] Validation succeeded; no files written.");
        ok = true;
        goto cleanup;
    }

    ja2c_mkdir_p(opts->prefix);
    ja2c_mkdir_p(game);

    Ja2Catalog cat;
    Ja2HashSet hashes;
    memset(&cat, 0, sizeof(cat));
    memset(&hashes, 0, sizeof(hashes));
    bool has_cat = opts->manifests_dir[0] && ja2c_catalog_load(&cat, opts->manifests_dir, err, errsz);
    if (opts->manifests_dir[0]) ja2c_load_base_hashes(opts->manifests_dir, &hashes);

    Ja2SearchDirs sdirs;
    ja2c_default_mod_search_dirs(&sdirs, opts->mods_dir, opts->pkg_root, opts->prefix);
    char cache_dir[JA2C_MAX_PATH];
    ja2c_path_join(cache_dir, sizeof(cache_dir), opts->prefix, "mods-cache");

    if (opts->update_mode) {
        char cur_ini[JA2C_MAX_PATH];
        if (ja2c_ci_find(game, "Ja2.ini", cur_ini, sizeof(cur_ini))) {
            ja2c_path_join(update_ini_bak, sizeof(update_ini_bak), game, ".ja2n-update-ja2ini.bak");
            if (!ja2c_copy_file_atomic(cur_ini, update_ini_bak)) update_ini_bak[0] = '\0';
        }
    }

    /* Copy/install order (Bug #11): verified mods FIRST -> GOG base SLFs/lang -> loose base */
    if (has_cat && strcmp(mode, "base") != 0) {
        const Ja2Component* sel[64];
        size_t sel_n = 0;
        if (strcmp(mode, "all") == 0) {
            for (size_t i = 0; i < cat.comp_count && sel_n < 64; ++i) sel[sel_n++] = &cat.components[i];
        } else if (strcmp(mode, "ar14") == 0) {
            const Ja2Component* c = ja2c_find_component(&cat, "sci-7609-ar");
            if (c) sel[sel_n++] = c;
        } else if (strcmp(mode, "custom") == 0) {
            for (size_t i = 0; i < opts->custom_mod_count && sel_n < 64; ++i) {
                const Ja2Component* c = ja2c_find_component(&cat, opts->custom_mods[i]);
                if (!c) c = ja2c_find_component_by_campaign(&cat, opts->custom_mods[i]);
                if (!c) {
                    if (err && errsz) snprintf(err, errsz, "Unknown mod id: %s", opts->custom_mods[i]);
                    ja2c_free_hash_set(&hashes);
                    ja2c_catalog_free(&cat);
                    goto cleanup;
                }
                sel[sel_n++] = c;
            }
        }
        for (size_t i = 0; i < sel_n; ++i) {
            int pct = 12 + (int)((53 * (i + 1)) / (sel_n ? sel_n : 1));
            char stmsg[256];
            snprintf(stmsg, sizeof(stmsg), "Installing mod (%zu/%zu): %s", i + 1, sel_n, sel[i]->name);
            prog_set(opts, pct, stmsg);
            log_msg(opts, stmsg);
            if (!ja2c_install_mod_component(sel[i], game, &sdirs, cache_dir, opts->offline_only,
                                            &hashes, NULL, NULL, opts->log_cb, opts->userdata, err, errsz)) {
                ja2c_free_hash_set(&hashes);
                ja2c_catalog_free(&cat);
                goto cleanup;
            }
            const char* rsha = sel[i]->download_sha256[0] ? sel[i]->download_sha256 : sel[i]->sha256;
            for (size_t j = 0; j < cat.camp_count; ++j) {
                if (strcmp(cat.campaigns[j].component_id, sel[i]->id) == 0) {
                    ja2c_record_installed_mod(game, cat.campaigns[j].id, rsha);
                }
            }
        }
    }
    ja2c_free_hash_set(&hashes);
    if (has_cat) ja2c_catalog_free(&cat);

    if (update_ini_bak[0] && ja2c_file_exists(update_ini_bak)) {
        char cur_ini[JA2C_MAX_PATH];
        if (!ja2c_ci_find(game, "Ja2.ini", cur_ini, sizeof(cur_ini))) {
            ja2c_ci_dst(game, "Ja2.ini", cur_ini, sizeof(cur_ini));
        }
        ja2c_copy_file_atomic(update_ini_bak, cur_ini);
        remove(update_ini_bak);
        update_ini_bak[0] = '\0';
    }

    if (opts->original_title) {
        static const char* const title_files[6] = {
            "Data-AR/Loadscreens/JA2LOGO.png",
            "Data-AR/Loadscreens/JA2LOGO.sti",
            "Data-AR/Loadscreens/JA2LOGO.pcx",
            "Data-AR/Loadscreens/MAINMENUBACKGROUND.png",
            "Data-AR/Loadscreens/MAINMENUBACKGROUND.sti",
            "Data-AR/Loadscreens/SPLASH.sti"
        };
        for (int ti = 0; ti < 6; ++ti) {
            char tf[JA2C_MAX_PATH];
            if (ja2c_ci_find(game, title_files[ti], tf, sizeof(tf))) {
                log_msg(opts, "Removing mod title override (--original-title).");
                remove(tf);
            }
        }
    }

    prog_set(opts, 70, "Installing base game archives & language files...");
    if (!ja2c_install_base_slfs_and_lang(opts, orig_root, chosen_lang, game, err, errsz)) goto cleanup;

    prog_set(opts, 80, "Installing I.M.P. portraits, +AI tactical & optional UB...");
    ja2c_install_imp_and_plusai(opts, game);
    if (!ja2c_install_ub_base(opts, game, err, errsz)) goto cleanup;

    prog_set(opts, 86, "Applying INI presets & native settings...");
    Ja2PresetRule extra[3];
    memset(extra, 0, sizeof(extra));
    snprintf(extra[0].rel_file, sizeof(extra[0].rel_file), "Ja2.ini");
    snprintf(extra[0].section, sizeof(extra[0].section), "Native");
    snprintf(extra[0].key, sizeof(extra[0].key), "input");
    snprintf(extra[0].value, sizeof(extra[0].value), "%s", opts->input[0] ? opts->input : "pad,touch,mouse,keyboard");
    snprintf(extra[1].rel_file, sizeof(extra[1].rel_file), "Ja2.ini");
    snprintf(extra[1].section, sizeof(extra[1].section), "Native");
    snprintf(extra[1].key, sizeof(extra[1].key), "coop");
    snprintf(extra[1].value, sizeof(extra[1].value), "%s", opts->coop ? "1" : "0");
    snprintf(extra[2].rel_file, sizeof(extra[2].rel_file), "Ja2.ini");
    snprintf(extra[2].section, sizeof(extra[2].section), "Native");
    snprintf(extra[2].key, sizeof(extra[2].key), "adult_content");
    snprintf(extra[2].value, sizeof(extra[2].value), "%s", opts->adult_content ? "1" : "0");
    ja2c_ini_apply_preset(game, strcmp(mode, "base") == 0 ? NULL : opts->preset_path,
                          extra, 3, opts->update_mode, false, NULL);

    prog_set(opts, 92, "Copying binaries, manifests & credits...");
    char dst_bin[JA2C_MAX_PATH], dst_lib[JA2C_MAX_PATH], dst_inst[JA2C_MAX_PATH];
    char dst_man[JA2C_MAX_PATH], dst_lman[JA2C_MAX_PATH], dst_pre[JA2C_MAX_PATH];
    ja2c_path_join(dst_bin, sizeof(dst_bin), opts->prefix, "bin");
    ja2c_path_join(dst_lib, sizeof(dst_lib), opts->prefix, "lib");
    ja2c_path_join(dst_inst, sizeof(dst_inst), opts->prefix, "installer");
    ja2c_path_join(dst_man, sizeof(dst_man), dst_inst, "manifests");
    ja2c_path_join(dst_lman, sizeof(dst_lman), opts->prefix, "manifests/lang");
    ja2c_path_join(dst_pre, sizeof(dst_pre), dst_inst, "preset");

    if (opts->bin_dir[0] && ja2c_is_dir(opts->bin_dir)) {
        ja2c_mkdir_p(dst_bin);
        ja2c_copy_tree_filtered(opts->bin_dir, dst_bin, false, false, false, false, NULL);
        ja2c_walk_dir(dst_bin, chmod_bins_cb, NULL);
    }
    {
        char src_lib[JA2C_MAX_PATH];
        ja2c_path_join(src_lib, sizeof(src_lib), opts->pkg_root, "lib");
        if (ja2c_is_dir(src_lib)) {
            ja2c_mkdir_p(dst_lib);
            ja2c_copy_lib_tree(src_lib, dst_lib);
        }
    }
    copy_support_tree(opts->pkg_root, "installer/manifests", "manifests", dst_man);
    copy_support_tree(opts->pkg_root, "manifests/lang", "installer/manifests/lang", dst_lman);
    copy_support_tree(opts->pkg_root, "installer/preset", "preset", dst_pre);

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
        ja2c_path_join(cred_d1, sizeof(cred_d1), opts->prefix, "CREDITS.md");
        ja2c_path_join(cred_d2, sizeof(cred_d2), game, "CREDITS.md");
        ja2c_copy_file_atomic(cred_src, cred_d1);
        ja2c_copy_file_atomic(cred_src, cred_d2);
    }

    char rec_path[JA2C_MAX_PATH], lang_path[JA2C_MAX_PATH];
    ja2c_path_join(rec_path, sizeof(rec_path), opts->prefix, ".ja2n-install.json");
    ja2c_path_join(lang_path, sizeof(lang_path), game, ".ja2n-launch-lang");
    ja2c_write_file_atomic(lang_path, chosen_lang, strlen(chosen_lang));

    Ja2StrBuf rsb;
    ja2c_sb_init(&rsb);
    ja2c_sb_append(&rsb, "{\n  \"version\": \"" JA2N_VERSION "\",\n  \"edition\": ");
    ja2_json_escape(&rsb, edition);
    ja2c_sb_append(&rsb, ",\n  \"lang\": ");
    ja2_json_escape(&rsb, chosen_lang);
    ja2c_sb_append(&rsb, ",\n  \"mod_mode\": ");
    ja2_json_escape(&rsb, mode);
    ja2c_sb_append(&rsb, "\n}\n");
    ja2c_write_file_atomic(rec_path, rsb.data ? rsb.data : "", rsb.len);
    ja2c_sb_free(&rsb);

    prog_set(opts, 96, "Creating launchers & shortcuts...");
    ja2c_write_platform_shortcuts(opts, chosen_lang, err, errsz);

    if (!opts->no_selftest) {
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
                log_msg(opts, "Warning: installed binary --version check returned non-zero.");
            }
        }
    }

    prog_set(opts, 100, "Installation complete!");
    ok = true;

cleanup:
    if (update_ini_bak[0]) remove(update_ini_bak);
    if (extracted_gog) ja2c_remove_tree(gog_tmp);
    return ok;
}

bool ja2c_run_uninstall(const Ja2InstallOpts* opts, char* err, size_t errsz) {
    if (!opts || !opts->prefix[0]) {
        if (err && errsz) snprintf(err, errsz, "Missing prefix");
        return false;
    }
    char rec[JA2C_MAX_PATH];
    ja2c_path_join(rec, sizeof(rec), opts->prefix, ".ja2n-install.json");
    if (!ja2c_file_exists(rec)) {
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
    return ja2c_remove_tree(opts->prefix);
}
