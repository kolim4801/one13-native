#include "ja2c_install_int.h"
#include "ja2c_json.h"
#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool is_portrait_present(const char* game_dir, int pid) {
    static const char* const layers[3] = { "Data", "Data-1.13", "Profiles/UserProfile_JA2AR" };
    char fname[64];
    snprintf(fname, sizeof(fname), "IMPFaces/BigFaces/%02d.sti", pid);
    for (int i = 0; i < 3; ++i) {
        char layer_dir[JA2C_MAX_PATH], img[JA2C_MAX_PATH];
        if (!ja2c_ci_find(game_dir, layers[i], layer_dir, sizeof(layer_dir))) continue;
        if (ja2c_ci_find(layer_dir, fname, img, sizeof(img))) return true;
    }
    return false;
}

static void parse_imp_blocks(const char* txt, const char* game_dir, int seen[512], size_t* seen_n, Ja2StrBuf* sb) {
    if (!txt) return;
    const char* p = txt;
    while ((p = strstr(p, "<IMP>")) != NULL) {
        const char* end = strstr(p, "</IMP>");
        if (!end) break;
        const char* pid_tag = strstr(p, "<PortraitId>");
        if (pid_tag && pid_tag < end) {
            int pid = atoi(pid_tag + 12);
            bool dup = false;
            for (size_t i = 0; i < *seen_n; ++i) {
                if (seen[i] == pid) { dup = true; break; }
            }
            if (!dup && *seen_n < 512 && is_portrait_present(game_dir, pid)) {
                seen[(*seen_n)++] = pid;
                ja2c_sb_append(sb, "\t");
                ja2c_sb_append_n(sb, p, (size_t)((end + 6) - p));
                ja2c_sb_append(sb, "\n");
            }
        }
        p = end + 6;
    }
}

void ja2c_install_imp_and_plusai(const Ja2InstallOpts* opts, const char* game_dir) {
    if (!opts || !game_dir || !game_dir[0]) return;
    char faces_slf[JA2C_MAX_PATH], data_imp[JA2C_MAX_PATH], tmp[JA2C_MAX_PATH];
    if (ja2c_ci_find(game_dir, "Data/Faces.slf", faces_slf, sizeof(faces_slf))) {
        ja2c_ci_dst(game_dir, "Data/IMPFaces", data_imp, sizeof(data_imp));
        if (!ja2c_ci_find(data_imp, "BigFaces/200.sti", tmp, sizeof(tmp))) {
            ja2c_slf_extract_imp_faces(faces_slf, data_imp);
        }
    }

    char cdir[JA2C_MAX_PATH];
    ja2c_path_join(cdir, sizeof(cdir), opts->pkg_root, "installer/custom_imp_faces");
    if (!ja2c_is_dir(cdir)) ja2c_path_join(cdir, sizeof(cdir), opts->pkg_root, "custom_imp_faces");

    char src_imp[JA2C_MAX_PATH];
    ja2c_path_join(src_imp, sizeof(src_imp), cdir, "IMPFaces");
    if (ja2c_is_dir(src_imp)) {
        static const char* const layers[3] = { "Data", "Data-1.13", "Profiles/UserProfile_JA2AR" };
        for (int i = 0; i < 3; ++i) {
            char ldir[JA2C_MAX_PATH];
            if (i == 0) {
                ja2c_ci_dst(game_dir, layers[0], ldir, sizeof(ldir));
                ja2c_mkdir_p(ldir);
            } else if (!ja2c_ci_find(game_dir, layers[i], ldir, sizeof(ldir))) {
                continue;
            }
            char dst_imp[JA2C_MAX_PATH];
            ja2c_ci_dst(ldir, "IMPFaces", dst_imp, sizeof(dst_imp));
            ja2c_copy_tree_filtered(src_imp, dst_imp, false, false, false, false, NULL);
        }

        char b_path[JA2C_MAX_PATH], s_path[JA2C_MAX_PATH];
        ja2c_path_join(b_path, sizeof(b_path), cdir, "IMPPortraits_base.xml");
        ja2c_path_join(s_path, sizeof(s_path), cdir, "IMPPortraits_snippet.xml");
        size_t blen = 0, slen = 0;
        char* btxt = ja2c_read_file(b_path, &blen);
        char* stxt = ja2c_read_file(s_path, &slen);
        (void)blen; (void)slen;

        Ja2StrBuf sb;
        ja2c_sb_init(&sb);
        ja2c_sb_append(&sb, "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<IMPPORTRAITSLIST>\n");
        int seen[512];
        size_t seen_n = 0;
        parse_imp_blocks(btxt, game_dir, seen, &seen_n, &sb);
        parse_imp_blocks(stxt, game_dir, seen, &seen_n, &sb);
        ja2c_sb_append(&sb, "</IMPPORTRAITSLIST>\n");
        free(btxt); free(stxt);

        for (int i = 0; i < 3; ++i) {
            char ldir[JA2C_MAX_PATH];
            if (i == 0) {
                ja2c_ci_dst(game_dir, layers[0], ldir, sizeof(ldir));
            } else if (!ja2c_ci_find(game_dir, layers[i], ldir, sizeof(ldir))) {
                continue;
            }
            char tdir[JA2C_MAX_PATH], xdst[JA2C_MAX_PATH];
            ja2c_ci_dst(ldir, "TableData", tdir, sizeof(tdir));
            ja2c_mkdir_p(tdir);
            ja2c_ci_dst(tdir, "IMPPortraits.xml", xdst, sizeof(xdst));
            ja2c_write_file_atomic(xdst, sb.data ? sb.data : "", sb.len);
        }
        ja2c_sb_free(&sb);
    }

    char pdir[JA2C_MAX_PATH];
    ja2c_path_join(pdir, sizeof(pdir), opts->pkg_root, "installer/plus_ai");
    if (!ja2c_is_dir(pdir)) ja2c_path_join(pdir, sizeof(pdir), opts->pkg_root, "plus_ai");
    if (ja2c_is_dir(pdir)) {
        char dst_ai[JA2C_MAX_PATH];
        ja2c_ci_dst(game_dir, "Data-PlusAI", dst_ai, sizeof(dst_ai));
        ja2c_mkdir_p(dst_ai);
        ja2c_copy_tree_filtered(pdir, dst_ai, false, false, false, false, NULL);
    }
}

bool ja2c_import_ub_base(const char* game_dir, const char* manifests_dir,
                         const char* src_path, bool is_gog_exe,
                         Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    if (!game_dir || !game_dir[0] || !src_path || !src_path[0]) {
        if (err && errsz) snprintf(err, errsz, "Invalid game_dir or src_path");
        return false;
    }

    if (!is_gog_exe && strlen(src_path) >= 4 && ja2c_strcasecmp(src_path + strlen(src_path) - 4, ".exe") == 0) {
        is_gog_exe = true;
    }
    if (is_gog_exe && ja2c_is_dir(src_path)) {
        if (err && errsz) snprintf(err, errsz, "Expected a GOG setup .exe file, selected a folder");
        return false;
    }

    Ja2InstallOpts opts;
    ja2c_install_opts_default(&opts);
    if (manifests_dir) snprintf(opts.manifests_dir, sizeof(opts.manifests_dir), "%s", manifests_dir);
    if (is_gog_exe) {
        snprintf(opts.ub_gog_installer, sizeof(opts.ub_gog_installer), "%s", src_path);
    } else {
        snprintf(opts.ub_original, sizeof(opts.ub_original), "%s", src_path);
    }
    opts.log_cb = log_cb;
    opts.userdata = userdata;
    
    bool ok = ja2c_install_ub_base(&opts, game_dir, err, errsz);
    
    char tmp[JA2C_MAX_PATH];
    ja2c_path_join(tmp, sizeof(tmp), game_dir, ".ja2n-ub-tmp");
    ja2c_remove_tree(tmp);
    
    return ok;
}

bool ja2c_install_ub_base(const Ja2InstallOpts* opts, const char* game_dir, char* err, size_t errsz) {
    if (!opts->ub_original[0] && !opts->ub_gog_installer[0]) return true;
    char tmp_dir[JA2C_MAX_PATH], ub_data[JA2C_MAX_PATH];
    ja2c_path_join(tmp_dir, sizeof(tmp_dir), game_dir, ".ja2n-ub-tmp");
    bool from_gog = (opts->ub_gog_installer[0] != '\0');
    if (from_gog) {
        if (!ja2c_extract_gog_installer(opts->ub_gog_installer, tmp_dir, opts->log_cb, opts->userdata, err, errsz)) {
            ja2c_remove_tree(tmp_dir);
            return false;
        }
        if (!ja2c_ci_find(tmp_dir, "app/Data", ub_data, sizeof(ub_data)) &&
            !ja2c_ci_find(tmp_dir, "Data", ub_data, sizeof(ub_data))) {
            ja2c_remove_tree(tmp_dir);
            if (err && errsz) snprintf(err, errsz, "Unfinished Business GOG extract missing Data/");
            return false;
        }
    } else {
        if (!ja2c_ci_find(opts->ub_original, "Data", ub_data, sizeof(ub_data)) &&
            !ja2c_ci_find(opts->ub_original, "app/Data", ub_data, sizeof(ub_data))) {
            snprintf(ub_data, sizeof(ub_data), "%s", opts->ub_original);
        }
    }

    if (!ja2c_is_dir(ub_data)) {
        if (from_gog) ja2c_remove_tree(tmp_dir);
        if (err && errsz) snprintf(err, errsz, "Unfinished Business Data folder not found.");
        return false;
    }
    {
        char canon_ub[JA2C_MAX_PATH];
        if (ja2c_canonical_dir(ub_data, canon_ub, sizeof(canon_ub))) snprintf(ub_data, sizeof(ub_data), "%s", canon_ub);
    }

    char ub_marker[JA2C_MAX_PATH];
    if (!ja2c_ci_find(ub_data, "Campaigns/Unfinished Business/MAPS.SLF", ub_marker, sizeof(ub_marker)) || !ja2c_slf_valid(ub_marker)) {
        if (from_gog) ja2c_remove_tree(tmp_dir);
        if (err && errsz) snprintf(err, errsz, "Not a valid Unfinished Business folder (missing Data/Campaigns/Unfinished Business/MAPS.SLF).");
        return false;
    }

    char man_path[JA2C_MAX_PATH];
    ja2c_path_join(man_path, sizeof(man_path), opts->manifests_dir, "base-ub-gog-17724.json");
    Ja2Json* mj = ja2_json_parse_file(man_path, err, errsz);
    if (!mj) {
        if (from_gog) ja2c_remove_tree(tmp_dir);
        return false;
    }

    bool ok = true;
    bool gog_mismatch = false;
    const Ja2Json* files = ja2_json_get(mj, "files");
    if (!files || files->type != JA2J_ARR || files->len == 0) {
        if (err && errsz) snprintf(err, errsz, "Invalid base-ub manifest");
        ok = false;
    } else {
        for (size_t i = 0; i < files->len; ++i) {
            const char* fpath = ja2_json_str(files->items[i], "path", "");
            uint64_t fsz = ja2_json_u64(files->items[i], "size", 0);
            const char* fsha = ja2_json_str(files->items[i], "sha256", "");
            const char* rel = (ja2c_strncasecmp(fpath, "Data/", 5) == 0) ? (fpath + 5) : fpath;
            char src[JA2C_MAX_PATH], got[65];
            if (!ja2c_ci_find(ub_data, rel, src, sizeof(src)) ||
                ja2c_file_size(src) != fsz ||
                (!opts->quick_verify && fsha[0] && (!ja2c_sha256_file(src, got) || ja2c_strcasecmp(got, fsha) != 0))) {
                gog_mismatch = true;
                break;
            }
        }
        if (ok && gog_mismatch && !opts->force) {
            for (size_t i = 0; i < files->len; ++i) {
                const char* fpath = ja2_json_str(files->items[i], "path", "");
                const char* rel = (ja2c_strncasecmp(fpath, "Data/", 5) == 0) ? (fpath + 5) : fpath;
                size_t rlen = strlen(rel);
                if (rlen >= 4 && ja2c_strcasecmp(rel + rlen - 4, ".slf") == 0) {
                    char src[JA2C_MAX_PATH];
                    if (!ja2c_ci_find(ub_data, rel, src, sizeof(src)) || !ja2c_slf_valid(src)) {
                        if (err && errsz) snprintf(err, errsz, "UB SLF invalid: %s", rel);
                        ok = false;
                        break;
                    }
                }
            }
        }
        if (ok) {
            char dst_ub[JA2C_MAX_PATH], dst_tmp[JA2C_MAX_PATH];
            ja2c_ci_dst(game_dir, "Data-UB-GOG", dst_ub, sizeof(dst_ub));
            ja2c_path_join(dst_tmp, sizeof(dst_tmp), game_dir, ".ja2n-Data-UB-GOG.tmp");
            ja2c_remove_tree(dst_tmp);
            if (!ja2c_mkdir_p(dst_tmp)) {
                if (err && errsz) snprintf(err, errsz, "Failed creating UB staging dir");
                ok = false;
            }
            bool link_files = opts->link_base && !from_gog;
            for (size_t i = 0; ok && i < files->len; ++i) {
                const char* fpath = ja2_json_str(files->items[i], "path", "");
                const char* rel = (ja2c_strncasecmp(fpath, "Data/", 5) == 0) ? (fpath + 5) : fpath;
                char src[JA2C_MAX_PATH], dst[JA2C_MAX_PATH], par[JA2C_MAX_PATH];
                if (!ja2c_ci_find(ub_data, rel, src, sizeof(src))) {
                    if (err && errsz) snprintf(err, errsz, "Missing required UB file: %s", rel);
                    ok = false;
                    break;
                }
                ja2c_ci_dst(dst_tmp, rel, dst, sizeof(dst));
                ja2c_parent_dir(par, sizeof(par), dst);
                if (par[0]) ja2c_mkdir_p(par);
                bool copied = link_files ? ja2c_symlink_atomic(src, dst) : ja2c_copy_file_atomic(src, dst);
                if (!copied) {
                    if (err && errsz) snprintf(err, errsz, "Failed copying UB file: %s", rel);
                    ok = false;
                }
            }
            char dst_bak[JA2C_MAX_PATH];
            bool backup_moved = false;
            if (ok && ja2c_file_exists(dst_ub)) {
                int n = snprintf(dst_bak, sizeof(dst_bak), "%s.bak", dst_ub);
                if (n < 0 || (size_t)n >= sizeof(dst_bak)) {
                    if (err && errsz) snprintf(err, errsz, "Data-UB-GOG backup path is too long");
                    ok = false;
                } else if (!ja2c_remove_tree(dst_bak) || rename(dst_ub, dst_bak) != 0) {
                    if (err && errsz) snprintf(err, errsz, "Failed backing up Data-UB-GOG");
                    ok = false;
                } else {
                    backup_moved = true;
                }
            }
            if (ok && rename(dst_tmp, dst_ub) != 0) {
                if (backup_moved && rename(dst_bak, dst_ub) != 0) {
                    if (err && errsz) snprintf(err, errsz, "Failed activating Data-UB-GOG and restoring its backup");
                } else {
                    if (err && errsz) snprintf(err, errsz, "Failed activating Data-UB-GOG");
                }
                ok = false;
            }
            if (ok && backup_moved) ja2c_remove_tree(dst_bak);
            if (!ok) ja2c_remove_tree(dst_tmp);
        }
    }

    ja2_json_free(mj);
    if (from_gog) ja2c_remove_tree(tmp_dir);
    return ok;
}
