#include "ja2c_campaign.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    if (is_dir) return true;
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

static bool copy_ini_file_sections(const char* src_ini, const char* dst_ini) {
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
                if (k[0]) ja2c_ini_set(dst_ini, cur_sec, k, v);
            }
        }
    }
    free(txt);
    return true;
}

bool ja2c_prepare_campaign(const char* game_dir, const char* campaign_id, const Ja2Catalog* cat, bool plus_ai, const char* plus_ai_artillery, const Ja2LauncherPrefs* prefs_in, char* out_vfs_path, size_t vfs_sz, char* err, size_t errsz) {
    if (!game_dir || !campaign_id || !cat) {
        if (err && errsz) snprintf(err, errsz, "Invalid prepare arguments");
        return false;
    }
    const Ja2CampaignMeta* camp = ja2c_find_campaign(cat, campaign_id);
    if (!camp) {
        if (err && errsz) snprintf(err, errsz, "Unknown campaign: %s", campaign_id);
        return false;
    }

    Ja2LauncherPrefs prefs;
    if (prefs_in) prefs = *prefs_in;
    else ja2c_load_launcher_prefs(game_dir, &prefs);

    char prof_rel[160], profile[JA2C_MAX_PATH], prof_sg[JA2C_MAX_PATH], shared[JA2C_MAX_PATH], pool[JA2C_MAX_PATH];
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

    ja2c_ci_dst(game_dir, "Profiles/Shared", shared, sizeof(shared));
    ja2c_ci_dst(shared, "UnifiedPool", pool, sizeof(pool));
    ja2c_mkdir_p(pool);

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
    VfsMount* mounts = (VfsMount*)calloc(256, sizeof(VfsMount));
    if (!mounts) return false;
    size_t mcount = 0;

    char data_dir[JA2C_MAX_PATH], ub_dir[JA2C_MAX_PATH], ub_gog[JA2C_MAX_PATH], t1[JA2C_MAX_PATH], t2[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Data", data_dir, sizeof(data_dir));
    ja2c_ci_dst(game_dir, "Data-UB", ub_dir, sizeof(ub_dir));
    ja2c_ci_dst(game_dir, "Data-UB-GOG", ub_gog, sizeof(ub_gog));
    bool use_ub_gog = is_ub && ja2c_ci_find(ub_gog, "FACES.SLF", t1, sizeof(t1)) && ja2c_ci_find(ub_gog, "TILESETS.SLF", t2, sizeof(t2));
    add_dir_slfs(mounts, &mcount, 256, use_ub_gog ? ub_gog : data_dir, is_ub && !use_ub_gog);
    if (use_ub_gog) {
        static const char* const lang_slfs[8] = {
            "GERMAN.SLF", "FRENCH.SLF", "POLISH.SLF", "RUSSIAN.SLF",
            "ITALIAN.SLF", "DUTCH.SLF", "SPANISH.SLF", "CHINESE.SLF"
        };
        for (int li = 0; li < 8; ++li) {
            char lslf[JA2C_MAX_PATH];
            if (!ja2c_ci_find(ub_gog, lang_slfs[li], lslf, sizeof(lslf)) &&
                ja2c_ci_find(data_dir, lang_slfs[li], lslf, sizeof(lslf))) {
                add_mount(mounts, &mcount, 256, lslf, "LIBRARY", "");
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
                add_mount(mounts, &mcount, 256, mp, "LIBRARY", "");
                break;
            }
        }
        add_dir_slfs(mounts, &mcount, 256, ub_dir, false);
        if (use_ub_gog) snprintf(layers[lcount++], 64, "Data-UB-GOG");
        snprintf(layers[lcount++], 64, "Data-UB");
        snprintf(layers[lcount++], 64, "Data-UB/AddOns/Data-UB-1.13");
    }
    for (size_t i = 0; i < camp->mod_layer_count && lcount < 32; ++i) snprintf(layers[lcount++], 64, "%s", camp->mod_layers[i]);
    for (size_t i = 0; i < camp->opt_layer_count && lcount < 32; ++i) snprintf(layers[lcount++], 64, "%s", camp->optional_layers[i]);

    for (size_t i = 0; i < lcount; ++i) {
        char lp[JA2C_MAX_PATH];
        if (!ja2c_ci_find(game_dir, layers[i], lp, sizeof(lp)) || !ja2c_is_dir(lp)) continue;
        if (strcmp(lp, data_dir) != 0 && strcmp(lp, ub_gog) != 0 && (!is_ub || strcmp(lp, ub_dir) != 0)) {
            add_dir_slfs(mounts, &mcount, 256, lp, false);
        }
        add_mount(mounts, &mcount, 256, lp, "DIRECTORY", "");
    }

    char cpool_rel[96], cpool[JA2C_MAX_PATH], cpool_items[JA2C_MAX_PATH];
    snprintf(cpool_rel, sizeof(cpool_rel), "Data-Unified-Pool-%s", campaign_id);
    if (ja2c_ci_find(game_dir, cpool_rel, cpool, sizeof(cpool)) && ja2c_ci_find(cpool, "TableData/Items/Items.xml", cpool_items, sizeof(cpool_items))) {
        add_mount(mounts, &mcount, 256, cpool, "DIRECTORY", "");
    } else {
        add_mount(mounts, &mcount, 256, pool, "DIRECTORY", "");
    }

    char ai_dir[JA2C_MAX_PATH];
    if (plus_ai && ja2c_ci_find(game_dir, "Data-PlusAI", ai_dir, sizeof(ai_dir)) && ja2c_is_dir(ai_dir)) {
        add_dir_slfs(mounts, &mcount, 256, ai_dir, false);
        add_mount(mounts, &mcount, 256, ai_dir, "DIRECTORY", "");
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
    if (!ja2c_ini_set(ja2_ini, "Ja2 Settings", "VFS_CONFIG_INI", vfs_name)) {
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
        if (f == 2 && !ja2c_file_exists(tgt)) {
            for (size_t li = lcount; li > 0; --li) {
                char lp[JA2C_MAX_PATH], src_opt[JA2C_MAX_PATH];
                if (ja2c_ci_find(game_dir, layers[li - 1], lp, sizeof(lp)) && ja2c_ci_find(lp, inis[f], src_opt, sizeof(src_opt))) {
                    ja2c_copy_file_atomic(src_opt, tgt); break;
                }
            }
            if (plus_ai) {
                char ai_opt[JA2C_MAX_PATH];
                if (ja2c_ci_find(game_dir, "Data-PlusAI/Ja2_Options.INI", ai_opt, sizeof(ai_opt))) copy_ini_file_sections(ai_opt, tgt);
            }
        }
        const Ja2Json* fobj = preset ? ja2_json_get(preset, inis[f]) : NULL;
        if (fobj && fobj->type == JA2J_OBJ) {
            for (size_t s = 0; s < fobj->len; ++s) {
                const Ja2Json* sec = fobj->items[s];
                if (!sec || sec->type != JA2J_OBJ) continue;
                for (size_t k = 0; k < sec->len; ++k) {
                    const Ja2Json* kv = sec->items[k];
                    if (f == 0 && ja2c_strcasecmp(fobj->keys[s], "native") == 0) {
                        char cur[64];
                        if (ja2c_ini_get(tgt, fobj->keys[s], sec->keys[k], cur, sizeof(cur))) continue;
                    }
                    const char* sval = kv->type == JA2J_BOOL ? (kv->bval ? "true" : "false") : (kv->sval ? kv->sval : "");
                    ja2c_ini_set(tgt, fobj->keys[s], sec->keys[k], sval);
                }
            }
        }
    }

    if (camp->ub_opt_count > 0) {
        char opt_ini[JA2C_MAX_PATH];
        ja2c_ci_dst(profile, "Ja2_Options.INI", opt_ini, sizeof(opt_ini));
        const Ja2Json* ub_secs = cat->raw_campaigns_json ? ja2_json_get(cat->raw_campaigns_json, "ub_option_sections") : NULL;
        for (size_t j = 0; j < camp->ub_opt_count; ++j) {
            const char* sec = ub_secs ? ja2_json_str(ub_secs, camp->ub_opt_keys[j], "Campaign Settings") : "Campaign Settings";
            ja2c_ini_set(opt_ini, sec, camp->ub_opt_keys[j], camp->ub_opt_vals[j]);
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
