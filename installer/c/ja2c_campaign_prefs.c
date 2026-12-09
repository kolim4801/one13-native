#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#include "ja2c_campaign.h"
#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(_WIN32)
#include <unistd.h>
#endif

static bool parse_bool_str(const char* s, bool defval) {
    if (!s || !s[0]) return defval;
    if (ja2c_strcasecmp(s, "1") == 0 || ja2c_strcasecmp(s, "true") == 0 || ja2c_strcasecmp(s, "yes") == 0) return true;
    if (ja2c_strcasecmp(s, "0") == 0 || ja2c_strcasecmp(s, "false") == 0 || ja2c_strcasecmp(s, "no") == 0) return false;
    return defval;
}

void ja2c_load_launcher_prefs(const char* game_dir, Ja2LauncherPrefs* prefs) {
    if (!prefs) return;
    memset(prefs, 0, sizeof(*prefs));
    snprintf(prefs->plus_ai_artillery, sizeof(prefs->plus_ai_artillery), "balanced");
    prefs->mute_unfocused = false;
    prefs->sector_autosave = true;
    prefs->rumble = true;
    prefs->first_run_done = false;
    snprintf(prefs->display_mode, sizeof(prefs->display_mode), "crt");
    snprintf(prefs->last_engine, sizeof(prefs->last_engine), "plus-ai");
    if (!game_dir || !game_dir[0]) return;

    char ja2_ini[JA2C_MAX_PATH], l_ini[JA2C_MAX_PATH], val[128], pval[JA2C_MAX_PATH];
    ja2c_path_join(l_ini, sizeof(l_ini), game_dir, ".ja2n-launcher.ini");
    if (ja2c_file_exists(l_ini)) {
        if (ja2c_ini_get(l_ini, "Launcher", "last_campaign", val, sizeof(val))) snprintf(prefs->last_campaign, sizeof(prefs->last_campaign), "%.63s", val);
        if (ja2c_ini_get(l_ini, "Launcher", "last_engine", val, sizeof(val))) {
            if (ja2c_strcasecmp(val, "classic") == 0) snprintf(prefs->last_engine, sizeof(prefs->last_engine), "classic");
            else snprintf(prefs->last_engine, sizeof(prefs->last_engine), "plus-ai");
        }
        if (ja2c_ini_get(l_ini, "Launcher", "plus_ai_artillery", val, sizeof(val)) && ja2c_strcasecmp(val, "full") == 0) {
            snprintf(prefs->plus_ai_artillery, sizeof(prefs->plus_ai_artillery), "full");
        }
        if (ja2c_ini_get(l_ini, "Launcher", "mute_unfocused", val, sizeof(val))) prefs->mute_unfocused = parse_bool_str(val, prefs->mute_unfocused);
        if (ja2c_ini_get(l_ini, "Launcher", "sector_autosave", val, sizeof(val))) prefs->sector_autosave = parse_bool_str(val, prefs->sector_autosave);
        if (ja2c_ini_get(l_ini, "Launcher", "rumble", val, sizeof(val))) prefs->rumble = parse_bool_str(val, prefs->rumble);
        if (ja2c_ini_get(l_ini, "Launcher", "display_mode", val, sizeof(val))) {
            if (ja2c_strcasecmp(val, "linear") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "linear");
            else if (ja2c_strcasecmp(val, "sharp") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "sharp");
            else if (ja2c_strcasecmp(val, "integer") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "integer");
            else if (ja2c_strcasecmp(val, "crt") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "crt");
        }
        if (ja2c_ini_get(l_ini, "Launcher", "first_run_done", val, sizeof(val))) prefs->first_run_done = parse_bool_str(val, prefs->first_run_done);
        if (ja2c_ini_get(l_ini, "Launcher", "classic_source", pval, sizeof(pval))) snprintf(prefs->classic_source, sizeof(prefs->classic_source), "%s", pval);
        if (ja2c_ini_get(l_ini, "Launcher", "classic_source_is_gog", val, sizeof(val))) prefs->classic_source_is_gog = parse_bool_str(val, prefs->classic_source_is_gog);
        if (ja2c_ini_get(l_ini, "Launcher", "ub_source", pval, sizeof(pval))) snprintf(prefs->ub_source, sizeof(prefs->ub_source), "%s", pval);
        if (ja2c_ini_get(l_ini, "Launcher", "ub_source_is_gog", val, sizeof(val))) prefs->ub_source_is_gog = parse_bool_str(val, prefs->ub_source_is_gog);
        if (ja2c_ini_get(l_ini, "Launcher", "mods_dir", pval, sizeof(pval))) snprintf(prefs->mods_dir, sizeof(prefs->mods_dir), "%s", pval);
    }

    if (ja2c_ci_find(game_dir, "Ja2.ini", ja2_ini, sizeof(ja2_ini))) {
        if (ja2c_ini_get(ja2_ini, "Native", "mute_unfocused", val, sizeof(val))) prefs->mute_unfocused = parse_bool_str(val, prefs->mute_unfocused);
        if (ja2c_ini_get(ja2_ini, "Native", "sector_autosave", val, sizeof(val))) prefs->sector_autosave = parse_bool_str(val, prefs->sector_autosave);
        if (ja2c_ini_get(ja2_ini, "Native", "rumble", val, sizeof(val))) prefs->rumble = parse_bool_str(val, prefs->rumble);
        if (ja2c_ini_get(ja2_ini, "Native", "crt", val, sizeof(val))) {
            if (parse_bool_str(val, false)) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "crt");
            else if (ja2c_ini_get(ja2_ini, "Native", "integer_scale", val, sizeof(val)) && parse_bool_str(val, false)) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "integer");
            else if (ja2c_ini_get(ja2_ini, "Native", "filter", val, sizeof(val)) && ja2c_strcasecmp(val, "nearest") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "sharp");
            else snprintf(prefs->display_mode, sizeof(prefs->display_mode), "linear");
        } else {
            if (ja2c_ini_get(ja2_ini, "Native", "integer_scale", val, sizeof(val)) && parse_bool_str(val, false)) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "integer");
            else if (ja2c_ini_get(ja2_ini, "Native", "filter", val, sizeof(val))) {
                if (ja2c_strcasecmp(val, "nearest") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "sharp");
                else if (ja2c_strcasecmp(val, "linear") == 0) snprintf(prefs->display_mode, sizeof(prefs->display_mode), "linear");
            }
        }
    }
}

bool ja2c_save_launcher_prefs(const char* game_dir, const Ja2LauncherPrefs* prefs) {
    if (!game_dir || !prefs) return false;
    char l_ini[JA2C_MAX_PATH];
    ja2c_path_join(l_ini, sizeof(l_ini), game_dir, ".ja2n-launcher.ini");
    bool ok = true;
    ok &= ja2c_ini_set(l_ini, "Launcher", "last_campaign", prefs->last_campaign);
    ok &= ja2c_ini_set(l_ini, "Launcher", "last_engine", (!prefs->last_engine[0] || strcmp(prefs->last_engine, "auto") == 0) ? "plus-ai" : prefs->last_engine);
    ok &= ja2c_ini_set(l_ini, "Launcher", "plus_ai_artillery", prefs->plus_ai_artillery[0] ? prefs->plus_ai_artillery : "balanced");
    ok &= ja2c_ini_set(l_ini, "Launcher", "mute_unfocused", prefs->mute_unfocused ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "sector_autosave", prefs->sector_autosave ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "rumble", prefs->rumble ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "display_mode", prefs->display_mode[0] ? prefs->display_mode : "crt");
    ok &= ja2c_ini_set(l_ini, "Launcher", "first_run_done", prefs->first_run_done ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "classic_source", prefs->classic_source);
    ok &= ja2c_ini_set(l_ini, "Launcher", "classic_source_is_gog", prefs->classic_source_is_gog ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "ub_source", prefs->ub_source);
    ok &= ja2c_ini_set(l_ini, "Launcher", "ub_source_is_gog", prefs->ub_source_is_gog ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "mods_dir", prefs->mods_dir);
    return ok;
}

bool ja2c_sync_native_ini_prefs(const char* game_dir, const Ja2LauncherPrefs* prefs) {
    if (!game_dir || !prefs) return false;
    char ja2_ini[JA2C_MAX_PATH];
    if (!ja2c_ci_find(game_dir, "Ja2.ini", ja2_ini, sizeof(ja2_ini))) ja2c_ci_dst(game_dir, "Ja2.ini", ja2_ini, sizeof(ja2_ini));
    const char* mode = prefs->display_mode[0] ? prefs->display_mode : "crt";
    bool ok = true;
    ok &= ja2c_ini_set(ja2_ini, "Native", "mute_unfocused", prefs->mute_unfocused ? "1" : "0");
    ok &= ja2c_ini_set(ja2_ini, "Native", "sector_autosave", prefs->sector_autosave ? "1" : "0");
    ok &= ja2c_ini_set(ja2_ini, "Native", "rumble", prefs->rumble ? "1" : "0");
    ok &= ja2c_ini_set(ja2_ini, "Native", "filter", (strcmp(mode, "sharp") == 0 || strcmp(mode, "integer") == 0) ? "nearest" : "linear");
    ok &= ja2c_ini_set(ja2_ini, "Native", "integer_scale", strcmp(mode, "integer") == 0 ? "1" : "0");
    ok &= ja2c_ini_set(ja2_ini, "Native", "crt", strcmp(mode, "crt") == 0 ? "1" : "0");
    return ok;
}

static bool probe_stem_binary(const char* bin_dir, const char* stem, const char* lang, char* out_bin, size_t outsz) {
    if (!bin_dir || !bin_dir[0] || !stem || !stem[0]) return false;
    const char* l = (lang && lang[0]) ? lang : "en";
    char cands[2][96];
#if defined(_WIN32)
    snprintf(cands[0], sizeof(cands[0]), "%s-%s.exe", stem, l);
    snprintf(cands[1], sizeof(cands[1]), "%s.exe", stem);
#else
    snprintf(cands[0], sizeof(cands[0]), "%s-%s", stem, l);
    snprintf(cands[1], sizeof(cands[1]), "%s", stem);
#endif
    int n = (ja2c_strcasecmp(l, "en") == 0) ? 2 : 1;
    for (int i = 0; i < n; ++i) {
        char cand[JA2C_MAX_PATH];
        ja2c_path_join(cand, sizeof(cand), bin_dir, cands[i]);
        if (ja2c_file_exists(cand) && !ja2c_is_dir(cand)) {
#if !defined(_WIN32)
            if (access(cand, X_OK) != 0) continue;
#endif
            snprintf(out_bin, outsz, "%s", cand);
            return true;
        }
    }
    return false;
}

bool ja2c_find_engine_binary(const char* bin_dir, const char* base_engine, const char* lang, const char* variant, bool ai_payload, char* out_bin, size_t outsz, bool* out_plus_ai) {
    if (out_bin && outsz) out_bin[0] = '\0';
    if (out_plus_ai) *out_plus_ai = false;
    if (!base_engine || !base_engine[0]) return false;
    const char* var = (variant && variant[0]) ? variant : "auto";
    if ((strcmp(var, "plus-ai") == 0 || strcmp(var, "auto") == 0) && ai_payload &&
        (strcmp(base_engine, "ja2") == 0 || strcmp(base_engine, "ja2-ub") == 0)) {
        char ai_stem[64];
        snprintf(ai_stem, sizeof(ai_stem), "%s-ai", base_engine);
        if (probe_stem_binary(bin_dir, ai_stem, lang, out_bin, outsz)) {
            if (out_plus_ai) *out_plus_ai = true;
            return true;
        }
    }
    return probe_stem_binary(bin_dir, base_engine, lang, out_bin, outsz);
}

static bool has_dir_payload_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)rel_path; (void)size;
    if (!is_dir && (!is_symlink || ja2c_file_size(full_path) > 0)) { *(bool*)ud = true; return false; }
    return true;
}

static bool dir_has_files(const char* path) {
    if (!ja2c_is_dir(path)) return false;
    bool has = false;
    ja2c_walk_dir(path, has_dir_payload_cb, &has);
    return has;
}

static bool ngp_walk_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)size;
    if (is_dir || is_symlink) return true;
    Ja2CampaignState* st = (Ja2CampaignState*)ud;
    if (st->carryover_count >= 64) return false;
    size_t len = strlen(rel_path);
    if (len >= 4 && ja2c_strcasecmp(rel_path + len - 4, ".ngp") == 0 && ja2c_strcasestr(rel_path, "SavedGames")) {
        Ja2CarryoverInfo* c = &st->carryovers[st->carryover_count++];
        snprintf(c->kind, sizeof(c->kind), "save");
        snprintf(c->label, sizeof(c->label), "Save: %s", ja2c_basename(rel_path));
        snprintf(c->path, sizeof(c->path), "%s", full_path);
    }
    return true;
}

typedef struct { int count; char folder[64]; } SaveCntCtx;
static bool save_cnt_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    (void)full_path; (void)size;
    if (is_dir || is_symlink) return true;
    SaveCntCtx* ctx = (SaveCntCtx*)ud;
    size_t flen = strlen(ctx->folder);
    if (ja2c_strncasecmp(rel_path, ctx->folder, flen) == 0 && (rel_path[flen] == '/' || rel_path[flen] == '\\')) {
        size_t len = strlen(rel_path);
        if (len >= 4 && (ja2c_strcasecmp(rel_path + len - 4, ".sav") == 0 || ja2c_strcasecmp(rel_path + len - 4, ".dat") == 0)) {
            ctx->count++;
        }
    }
    return true;
}

bool ja2c_scan_campaigns(const char* game_dir, const char* bin_dir, const char* lang, const char* variant, const Ja2Catalog* cat, Ja2CampaignState* state) {
    if (!game_dir || !cat || !state) return false;
    memset(state, 0, sizeof(*state));
    Ja2LauncherPrefs prefs;
    ja2c_load_launcher_prefs(game_dir, &prefs);

    char data_dir[JA2C_MAX_PATH], tmp[JA2C_MAX_PATH], ai_dir[JA2C_MAX_PATH];
    if (ja2c_ci_find(game_dir, "Data", data_dir, sizeof(data_dir))) {
        bool d = ja2c_ci_find(data_dir, "Data.slf", tmp, sizeof(tmp));
        bool m = ja2c_ci_find(data_dir, "Maps.slf", tmp, sizeof(tmp));
        bool a = ja2c_ci_find(data_dir, "Ambient.slf", tmp, sizeof(tmp)) || ja2c_ci_find(data_dir, "Anims.slf", tmp, sizeof(tmp));
        state->classic_base_ok = d && m && a;
    }
    static const char* const ub_bases[3] = { "Data-UB-GOG", "Data-UB", "Data" };
    for (int i = 0; i < 3; ++i) {
        char bd[JA2C_MAX_PATH], maps[JA2C_MAX_PATH];
        if (ja2c_ci_find(game_dir, ub_bases[i], bd, sizeof(bd)) &&
            ja2c_ci_find(bd, "Campaigns/Unfinished Business/MAPS.SLF", maps, sizeof(maps))) {
            state->ub_base_ok = true;
            break;
        }
    }
    if (ja2c_ci_find(game_dir, "Data-PlusAI", ai_dir, sizeof(ai_dir))) state->ai_payload_ok = dir_has_files(ai_dir);

    for (size_t i = 0; i < cat->camp_count && state->count < 64; ++i) {
        const Ja2CampaignMeta* m = &cat->campaigns[i];
        Ja2CampaignStatus* cs = &state->campaigns[state->count++];
        snprintf(cs->id, sizeof(cs->id), "%s", m->id);
        snprintf(cs->name, sizeof(cs->name), "%s", m->name);
        snprintf(cs->engine, sizeof(cs->engine), "%s", m->engine);
        snprintf(cs->kind, sizeof(cs->kind), "%s", m->kind);
        snprintf(cs->version, sizeof(cs->version), "%s", m->version);
        snprintf(cs->authors, sizeof(cs->authors), "%s", m->authors);
        snprintf(cs->sectors_note, sizeof(cs->sectors_note), "%s", m->sectors_note);
        snprintf(cs->component_id, sizeof(cs->component_id), "%s", m->component_id);
        cs->ngplus_compatible = m->ngplus_compatible;
        cs->last_played = (prefs.last_campaign[0] && strcmp(prefs.last_campaign, m->id) == 0);

        char ebin[JA2C_MAX_PATH];
        bool plus_ai = false;
        bool has_engine = (!bin_dir || !bin_dir[0]) ? true : ja2c_find_engine_binary(bin_dir, m->engine, lang, variant, state->ai_payload_ok, ebin, sizeof(ebin), &plus_ai);
        bool needs_classic = false, needs_ub = false;
        for (size_t b = 0; b < m->requires_base_count; ++b) {
            if (strcmp(m->requires_base[b], "ja2-classic") == 0 && !state->classic_base_ok) needs_classic = true;
            else if (strcmp(m->requires_base[b], "ja2-ub") == 0 && !state->ub_base_ok) needs_ub = true;
        }
        bool mod_ok = true;
        for (size_t l = 0; l < m->mod_layer_count; ++l) {
            char ldir[JA2C_MAX_PATH];
            if (!ja2c_ci_find(game_dir, m->mod_layers[l], ldir, sizeof(ldir)) || !dir_has_files(ldir)) {
                mod_ok = false; break;
            }
        }
        cs->has_engine = has_engine;
        cs->needs_classic_base = needs_classic;
        cs->needs_ub_base = needs_ub;
        cs->mod_installed = mod_ok;
        cs->installed = has_engine && mod_ok && !needs_classic && !needs_ub;
        if (cs->installed && strcmp(state->recommendation, "arulco-revisited") != 0 && strcmp(m->id, "arulco-revisited") == 0) {
            snprintf(state->recommendation, sizeof(state->recommendation), "%s", m->id);
            cs->recommended = true;
        }
        if (m->profile_dir[0]) {
            char ppath[JA2C_MAX_PATH], p_rel[160];
            snprintf(p_rel, sizeof(p_rel), "%s%s", m->profile_dir, plus_ai ? "_AI" : "");
            if (ja2c_ci_find(game_dir, p_rel, ppath, sizeof(ppath))) {
                SaveCntCtx sctx = {0, ""};
                if (!lang || !lang[0] || ja2c_strcasecmp(lang, "en") == 0) {
                    snprintf(sctx.folder, sizeof(sctx.folder), "SavedGames");
                } else {
                    snprintf(sctx.folder, sizeof(sctx.folder), "SavedGames-%s", lang);
                }
                ja2c_walk_dir(ppath, save_cnt_cb, &sctx);
                cs->save_count = sctx.count;
            }
        }
    }
    if (!state->recommendation[0] && state->count > 0) {
        size_t rec_idx = 0;
        for (size_t i = 0; i < state->count; ++i) {
            if (state->campaigns[i].installed) { rec_idx = i; break; }
        }
        snprintf(state->recommendation, sizeof(state->recommendation), "%s", state->campaigns[rec_idx].id);
    }
    snprintf(state->recommendation_label, sizeof(state->recommendation_label), "RECOMMENDED");

    static const char* const special[3] = { "Profiles/Shared/ngplus_extract.txt", "Profiles/Shared/ngplus_victory.txt", "ngplus.txt" };
    static const char* const s_labels[3] = { "Chopper Extract", "Campaign Victory", "Carried Squad (ngplus.txt)" };
    for (int i = 0; i < 3 && state->carryover_count < 64; ++i) {
        char sp[JA2C_MAX_PATH];
        if (ja2c_ci_find(game_dir, special[i], sp, sizeof(sp))) {
            Ja2CarryoverInfo* c = &state->carryovers[state->carryover_count++];
            snprintf(c->kind, sizeof(c->kind), "%s", i == 0 ? "chopper" : i == 1 ? "victory" : "default");
            snprintf(c->label, sizeof(c->label), "%s", s_labels[i]);
            snprintf(c->path, sizeof(c->path), "%s", sp);
            if (!state->ngplus_file[0]) snprintf(state->ngplus_file, sizeof(state->ngplus_file), "%s", sp);
        }
    }
    char prof_root[JA2C_MAX_PATH];
    if (ja2c_ci_find(game_dir, "Profiles", prof_root, sizeof(prof_root))) ja2c_walk_dir(prof_root, ngp_walk_cb, state);
    return true;
}
