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
    if (ja2c_strcasecmp(s, "1") == 0 || ja2c_strcasecmp(s, "true") == 0 || ja2c_strcasecmp(s, "yes") == 0 || ja2c_strcasecmp(s, "on") == 0) return true;
    if (ja2c_strcasecmp(s, "0") == 0 || ja2c_strcasecmp(s, "false") == 0 || ja2c_strcasecmp(s, "no") == 0 || ja2c_strcasecmp(s, "off") == 0) return false;
    return defval;
}

static bool read_ini_bool(const char* path, const char* section, const char* key, bool* value) {
    char text[64];
    if (!ja2c_ini_get(path, section, key, text, sizeof(text))) return false;
    text[strcspn(text, ";#")] = '\0';
    const char* setting = ja2c_trim_inplace(text);
    if (parse_bool_str(setting, false) != parse_bool_str(setting, true)) return false;
    *value = parse_bool_str(setting, false);
    return true;
}

static int read_ngplus_money(const char* path, int fallback) {
    char text[64];
    if (!ja2c_ini_get(path, "Native", "ngplus_money", text, sizeof(text))) return fallback;
    text[strcspn(text, ";#")] = '\0';
    const char* setting = ja2c_trim_inplace(text);
    char* end;
    const long percent = strtol(setting, &end, 10);
    if (end == setting || percent < 0 || percent > 100) return fallback;
    if (*end == '%') ++end;
    return *end == '\0' ? (int)percent : fallback;
}

bool ja2c_select_launcher_filter(Ja2LauncherPrefs* prefs, const char* mode) {
    if (!prefs || !mode) return false;
    const bool old_crt = ja2c_strcasecmp(mode, "crt") == 0;
    const bool integer = ja2c_strcasecmp(mode, "integer") == 0;
    const bool xbr = ja2c_strcasecmp(mode, "xbr") == 0;
    const bool sharp = integer || ja2c_strcasecmp(mode, "sharp") == 0;
    if (!xbr && !sharp && !old_crt && ja2c_strcasecmp(mode, "linear") != 0) return false;
    snprintf(prefs->display_mode, sizeof(prefs->display_mode), "%s", xbr ? "xbr" : sharp ? "sharp" : "linear");
    prefs->integer_scale = integer;
    if (!xbr) prefs->legacy_xbr_crt_fallback = false;
    if (old_crt || integer) prefs->crt_scanlines = old_crt;
    return true;
}

static void load_native_display(const char* path, Ja2LauncherPrefs* prefs) {
    const char* section = "Native";
    bool xbr = false, integer = false, legacy_crt = false, scanlines = false;
    char filter[64] = "";
    const bool has_xbr = read_ini_bool(path, section, "xbr_lv2_noblend", &xbr);
    const bool has_integer = read_ini_bool(path, section, "integer_scale", &integer);
    const bool has_legacy_crt = read_ini_bool(path, section, "crt", &legacy_crt);
    const bool has_scanlines = read_ini_bool(path, section, "crt_scanlines", &scanlines);
    bool has_filter = ja2c_ini_get(path, section, "filter", filter, sizeof(filter));
    filter[strcspn(filter, ";#")] = '\0';
    const char* setting = ja2c_trim_inplace(filter);
    const bool nearest = ja2c_strcasecmp(setting, "nearest") == 0;
    has_filter &= nearest || ja2c_strcasecmp(setting, "linear") == 0;
    if (has_xbr || has_integer || has_filter || has_legacy_crt) {
        const bool old_crt_mode = !has_scanlines && !xbr && legacy_crt;
        const char* mode = xbr ? "xbr" : old_crt_mode ? "linear" : (integer || nearest) ? "sharp" : "linear";
        snprintf(prefs->display_mode, sizeof(prefs->display_mode), "%s", mode);
        prefs->integer_scale = integer && !xbr && !old_crt_mode;
        prefs->crt_scanlines = has_scanlines ? scanlines : legacy_crt && !xbr;
        prefs->legacy_xbr_crt_fallback = xbr && !has_scanlines && legacy_crt;
    } else if (has_scanlines) {
        prefs->crt_scanlines = scanlines;
        prefs->legacy_xbr_crt_fallback = false;
    }
    read_ini_bool(path, section, "arcade_curve", &prefs->arcade_curve);
}

void ja2c_load_launcher_prefs(const char* game_dir, Ja2LauncherPrefs* prefs) {
    if (!prefs) return;
    memset(prefs, 0, sizeof(*prefs));
    snprintf(prefs->plus_ai_artillery, sizeof(prefs->plus_ai_artillery), "balanced");
    prefs->sector_autosave = true;
    prefs->rumble = true;
    prefs->first_run_done = false;
    prefs->ngplus_enabled = true;
    prefs->ngplus_money = 10;
    prefs->crt_scanlines = true;
    snprintf(prefs->display_mode, sizeof(prefs->display_mode), "linear");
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
        if (ja2c_ini_get(l_ini, "Launcher", "sector_autosave", val, sizeof(val))) prefs->sector_autosave = parse_bool_str(val, prefs->sector_autosave);
        if (ja2c_ini_get(l_ini, "Launcher", "rumble", val, sizeof(val))) prefs->rumble = parse_bool_str(val, prefs->rumble);
        if (ja2c_ini_get(l_ini, "Launcher", "display_mode", val, sizeof(val)) &&
            ja2c_select_launcher_filter(prefs, val)) {
            prefs->crt_scanlines = ja2c_strcasecmp(val, "crt") == 0;
            prefs->legacy_xbr_crt_fallback = ja2c_strcasecmp(val, "xbr") == 0;
        }
        if (read_ini_bool(l_ini, "Launcher", "crt_scanlines", &prefs->crt_scanlines))
            prefs->legacy_xbr_crt_fallback = false;
        read_ini_bool(l_ini, "Launcher", "arcade_curve", &prefs->arcade_curve);
        read_ini_bool(l_ini, "Launcher", "integer_scale", &prefs->integer_scale);
        if (ja2c_ini_get(l_ini, "Launcher", "first_run_done", val, sizeof(val))) prefs->first_run_done = parse_bool_str(val, prefs->first_run_done);
        read_ini_bool(l_ini, "Launcher", "ngplus_enabled", &prefs->ngplus_enabled);
        if (ja2c_ini_get(l_ini, "Launcher", "classic_source", pval, sizeof(pval))) snprintf(prefs->classic_source, sizeof(prefs->classic_source), "%s", pval);
        if (ja2c_ini_get(l_ini, "Launcher", "classic_source_is_gog", val, sizeof(val))) prefs->classic_source_is_gog = parse_bool_str(val, prefs->classic_source_is_gog);
        if (ja2c_ini_get(l_ini, "Launcher", "ub_source", pval, sizeof(pval))) snprintf(prefs->ub_source, sizeof(prefs->ub_source), "%s", pval);
        if (ja2c_ini_get(l_ini, "Launcher", "ub_source_is_gog", val, sizeof(val))) prefs->ub_source_is_gog = parse_bool_str(val, prefs->ub_source_is_gog);
        if (ja2c_ini_get(l_ini, "Launcher", "mods_dir", pval, sizeof(pval))) snprintf(prefs->mods_dir, sizeof(prefs->mods_dir), "%s", pval);
    }

    if (ja2c_ci_find(game_dir, "Ja2.ini", ja2_ini, sizeof(ja2_ini))) {
        if (ja2c_ini_get(ja2_ini, "Native", "sector_autosave", val, sizeof(val))) prefs->sector_autosave = parse_bool_str(val, prefs->sector_autosave);
        if (ja2c_ini_get(ja2_ini, "Native", "rumble", val, sizeof(val))) prefs->rumble = parse_bool_str(val, prefs->rumble);
        load_native_display(ja2_ini, prefs);
        prefs->ngplus_money = read_ngplus_money(ja2_ini, prefs->ngplus_money);
        if (ja2c_ini_get(ja2_ini, "Native", "ngplus_dead", val, sizeof(val))) {
            val[strcspn(val, ";#")] = '\0';
            prefs->ngplus_revive = strcmp(ja2c_trim_inplace(val), "revive") == 0;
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
    ok &= ja2c_ini_set(l_ini, "Launcher", "sector_autosave", prefs->sector_autosave ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "rumble", prefs->rumble ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "display_mode", prefs->display_mode[0] ? prefs->display_mode : "linear");
    if (!prefs->legacy_xbr_crt_fallback)
        ok &= ja2c_ini_set(l_ini, "Launcher", "crt_scanlines", prefs->crt_scanlines ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "arcade_curve", prefs->arcade_curve ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "integer_scale", prefs->integer_scale ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "first_run_done", prefs->first_run_done ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "ngplus_enabled", prefs->ngplus_enabled ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "classic_source", prefs->classic_source);
    ok &= ja2c_ini_set(l_ini, "Launcher", "classic_source_is_gog", prefs->classic_source_is_gog ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "ub_source", prefs->ub_source);
    ok &= ja2c_ini_set(l_ini, "Launcher", "ub_source_is_gog", prefs->ub_source_is_gog ? "1" : "0");
    ok &= ja2c_ini_set(l_ini, "Launcher", "mods_dir", prefs->mods_dir);
    return ok;
}

enum { DISPLAY_KEYS = 6 };

static size_t native_display_entries(const Ja2LauncherPrefs* prefs, const char** keys, const char** values) {
    const bool xbr = strcmp(prefs->display_mode, "xbr") == 0;
    const bool legacy_fallback = xbr && prefs->legacy_xbr_crt_fallback;
    keys[0] = "filter";          values[0] = strcmp(prefs->display_mode, "sharp") == 0 ? "nearest" : "linear";
    keys[1] = "integer_scale";   values[1] = prefs->integer_scale ? "1" : "0";
    keys[2] = "xbr_lv2_noblend"; values[2] = xbr ? "1" : "0";
    keys[3] = "crt";             values[3] = prefs->crt_scanlines || legacy_fallback ? "1" : "0";
    keys[4] = "arcade_curve";    values[4] = prefs->arcade_curve ? "1" : "0";
    keys[5] = "crt_scanlines";   values[5] = prefs->crt_scanlines ? "1" : "0";
    return legacy_fallback ? DISPLAY_KEYS - 1 : DISPLAY_KEYS;
}

bool ja2c_sync_native_ini_prefs(const char* game_dir, const Ja2LauncherPrefs* prefs) {
    if (!game_dir || !prefs) return false;
    char path[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Ja2.ini", path, sizeof(path));
    char money[16];
    snprintf(money, sizeof(money), "%d", prefs->ngplus_money);
    const char* sections[DISPLAY_KEYS + 4];
    const char* keys[DISPLAY_KEYS + 4] = {"sector_autosave", "rumble", "ngplus_money", "ngplus_dead"};
    const char* values[DISPLAY_KEYS + 4] = {prefs->sector_autosave ? "1" : "0", prefs->rumble ? "1" : "0",
                                          money, prefs->ngplus_revive ? "revive" : "stay"};
    const size_t count = 4 + native_display_entries(prefs, keys + 4, values + 4);
    for (size_t i = 0; i < count; ++i) sections[i] = "Native";
    return ja2c_ini_set_entries_in_sections(path, sections, keys, values, count);
}

bool ja2c_set_launcher_xbr_preset(const char* game_dir, const Ja2LauncherPrefs* prefs) {
    if (!game_dir || !prefs) return false;
    Ja2LauncherPrefs chosen = *prefs;
    ja2c_select_launcher_filter(&chosen, "xbr");
    char path[JA2C_MAX_PATH], resolution[16];
    ja2c_ci_dst(game_dir, "Ja2.ini", path, sizeof(path));
    snprintf(resolution, sizeof(resolution), "%d", ja2c_recommend_resolution(true, 6)->id);
    const char* sections[DISPLAY_KEYS + 1] = {"Ja2 Settings"};
    const char* keys[DISPLAY_KEYS + 1] = {"SCREEN_RESOLUTION"};
    const char* values[DISPLAY_KEYS + 1] = {resolution};
    const size_t count = 1 + native_display_entries(&chosen, keys + 1, values + 1);
    for (size_t i = 1; i < count; ++i) sections[i] = "Native";
    return ja2c_ini_set_entries_in_sections(path, sections, keys, values, count);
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

static void scan_chopper_carryover(const char* game_dir, Ja2CampaignState* state) {
    char handoff[JA2C_MAX_PATH], path[JA2C_MAX_PATH] = "", source[32] = "";
    if (ja2c_ci_find(game_dir, "Profiles/Shared/campaign_handoff.ini", handoff, sizeof(handoff))) {
        ja2c_ini_get(handoff, "Handoff", "chopper_export_path", path, sizeof(path));
        if (!path[0] && ja2c_ini_get(handoff, "Handoff", "source", source, sizeof(source)) &&
            strcmp(source, "chopper_extract") == 0) {
            if (!ja2c_ini_get(handoff, "Handoff", "export_path", path, sizeof(path)) || !path[0])
                ja2c_ini_get(handoff, "Handoff", "ngplus_file", path, sizeof(path));
        }
    }
    if (path[0] && path[0] != '/' && path[0] != '\\' &&
        !(((path[0] >= 'A' && path[0] <= 'Z') || (path[0] >= 'a' && path[0] <= 'z')) && path[1] == ':')) {
        char resolved[JA2C_MAX_PATH];
        if (ja2c_ci_find(game_dir, path, resolved, sizeof(resolved))) {
            memcpy(path, resolved, strlen(resolved) + 1);
        } else if (strlen(game_dir) + strlen(path) + 2 <= sizeof(resolved)) {
            ja2c_path_join(resolved, sizeof(resolved), game_dir, path);
            memcpy(path, resolved, strlen(resolved) + 1);
        } else {
            path[0] = '\0';
        }
    }
    if (!ja2c_file_size(path)) {
        if (!ja2c_ci_find(game_dir, "Profiles/Shared/ngplus_extract.txt", path, sizeof(path)) ||
            !ja2c_file_size(path)) return;
    }
    if (!ja2c_canonical_file(path, state->ngplus_file, sizeof(state->ngplus_file))) return;
    Ja2CarryoverInfo* carryover = &state->carryovers[state->carryover_count++];
    snprintf(carryover->kind, sizeof(carryover->kind), "chopper");
    snprintf(carryover->label, sizeof(carryover->label), "Chopper Extract");
    snprintf(carryover->path, sizeof(carryover->path), "%s", state->ngplus_file);
}

typedef struct { int count; int resolution_slots; char folder[64]; } SaveCntCtx;
static bool save_cnt_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* ud) {
    if (is_dir || is_symlink) return true;
    SaveCntCtx* ctx = (SaveCntCtx*)ud;
    size_t flen = strlen(ctx->folder);
    if (ja2c_strncasecmp(rel_path, ctx->folder, flen) == 0 && (rel_path[flen] == '/' || rel_path[flen] == '\\')) {
        size_t len = strlen(rel_path);
        if (len >= 4 && (ja2c_strcasecmp(rel_path + len - 4, ".sav") == 0 || ja2c_strcasecmp(rel_path + len - 4, ".dat") == 0)) {
            ctx->count++;
            if (ctx->resolution_slots < 10) {
                int slots = ja2c_save_resolution_slots(full_path, size);
                if (slots > ctx->resolution_slots) ctx->resolution_slots = slots;
            }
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
        cs->resolution_slots = 6;
        {
            char ppath[JA2C_MAX_PATH], p_rel[160];
            snprintf(p_rel, sizeof(p_rel), "%s%s", m->profile_dir[0] ? m->profile_dir : "Profiles/UserProfile_113", plus_ai ? "_AI" : "");
            if (ja2c_ci_find(game_dir, p_rel, ppath, sizeof(ppath))) {
                SaveCntCtx sctx = {.resolution_slots = 6};
                char profile_ini[JA2C_MAX_PATH], squad_size[32];
                if (ja2c_ci_find(ppath, "Ja2_sp.ini", profile_ini, sizeof(profile_ini)) &&
                    ja2c_ini_get(profile_ini, "JA2 Singleplayer Initial Settings", "SQUAD_SIZE", squad_size, sizeof(squad_size))) {
                    int slots = atoi(squad_size);
                    if (slots == 8 || slots == 10) sctx.resolution_slots = slots;
                }
                if (!lang || !lang[0] || ja2c_strcasecmp(lang, "en") == 0) {
                    snprintf(sctx.folder, sizeof(sctx.folder), "SavedGames");
                } else {
                    snprintf(sctx.folder, sizeof(sctx.folder), "SavedGames-%s", lang);
                }
                ja2c_walk_dir(ppath, save_cnt_cb, &sctx);
                cs->save_count = sctx.count;
                cs->resolution_slots = sctx.resolution_slots;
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

    scan_chopper_carryover(game_dir, state);
    return true;
}
