#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif

#include "ja2c_campaign.h"
#include "ja2c_core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#endif

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.6.6"
#endif

static void camp_log(const char* msg, void* userdata) {
    (void)userdata;
    if (msg && msg[0]) printf("%s\n", msg);
}

static void dl_prog(uint64_t done, uint64_t total, void* userdata) {
    (void)userdata;
    if (total > 0) {
        int pct = (int)((done * 100ULL) / total);
        static int last_pct = -10;
        if (done == 0 || pct < last_pct) last_pct = -10;
        if (pct >= last_pct + 10 || done == total) {
            last_pct = pct;
            printf("  downloading... %d%%\n", pct);
        }
    }
}

static void print_usage(void) {
    printf(
        "ja2n-campaign %s - Pure C11 JA2 Native Port Campaign Launcher\n\n"
        "Usage: ja2n-campaign [OPTIONS]\n\n"
        "Options:\n"
        "  --game-dir DIR          Installed game data folder (default: .)\n"
        "  --bin-dir DIR           Directory containing ja2 engine binaries\n"
        "  --manifests DIR         Manifests directory\n"
        "  --lang CODE             Language code (en, de, fr, pl, ru)\n"
        "  --engine, --variant V   auto | plus-ai | classic\n"
        "  --artillery MODE        balanced | full (+AI artillery mode)\n"
        "  --ngplus FILE           Import New Game+ carryover file (.ngp/.txt)\n"
        "  --mods-dir DIR          Offline mod archives directory\n"
        "  --offline               Never download mods over HTTP\n"
        "  --pad-mapper            Launch engine controller mapper\n"
        "  --dry-run               Print launch command / plan without running engine\n"
        "  --list                  List all campaigns and installation status\n"
        "  --status, --status-tsv  Print machine-readable TSV status for all campaigns\n"
        "  --prepare ID            Prepare VFS ini and print its path\n"
        "  --play ID, --launch ID  Prepare and launch campaign ID\n"
        "  --select                Interactive campaign & carryover selector\n"
        "  --install-mod ID [PATH] Install/download verified mod for campaign ID\n"
        "  --install-all-mods [D]  Install/download all missing verified mods\n"
        "  --credits               Print all campaign and mod author credits\n"
        "  --version, -V           Print version and exit\n"
        "  --help, -h              Show this help and exit\n",
        JA2N_VERSION
    );
}

static void probe_manifests(const char* game_dir, char* out, size_t outsz) {
    char exe_d[JA2C_MAX_PATH] = "";
    ja2c_exe_dir(exe_d, sizeof(exe_d));
    const char* roots[3] = { game_dir, exe_d[0] ? exe_d : NULL, "." };
    const char* subs[4] = { "installer/manifests", "../installer/manifests", "manifests", "../manifests" };
    for (int r = 0; r < 3; ++r) {
        if (!roots[r] || !roots[r][0]) continue;
        for (int s = 0; s < 4; ++s) {
            char cand[JA2C_MAX_PATH], marker[JA2C_MAX_PATH];
            ja2c_path_join(cand, sizeof(cand), roots[r], subs[s]);
            ja2c_path_join(marker, sizeof(marker), cand, "campaigns.json");
            if (ja2c_file_exists(marker)) {
                ja2c_canonical_dir(cand, out, outsz);
                return;
            }
        }
    }
}

static void probe_bindir(const char* game_dir, char* out, size_t outsz) {
    char cand[JA2C_MAX_PATH];
    ja2c_path_join(cand, sizeof(cand), game_dir, "../bin");
    if (ja2c_is_dir(cand)) { ja2c_canonical_dir(cand, out, outsz); return; }
    if (ja2c_exe_dir(cand, sizeof(cand)) && cand[0]) { snprintf(out, outsz, "%s", cand); return; }
    snprintf(out, outsz, "%s", game_dir);
}

static int run_select(const char* game_dir, const char* bin_dir, const Ja2Catalog* cat,
                      const char* lang, const char* variant, const char* artillery,
                      const char* ngplus, bool pad_mapper, bool dry_run, char* err, size_t errsz) {
    Ja2CampaignState st;
    if (!ja2c_scan_campaigns(game_dir, bin_dir, lang, variant, cat, &st)) {
        snprintf(err, errsz, "Failed scanning campaigns");
        return 1;
    }
    const Ja2CampaignStatus* avail[64];
    size_t n = 0;
    for (size_t i = 0; i < st.count && n < 64; ++i) {
        if (st.campaigns[i].installed) avail[n++] = &st.campaigns[i];
    }
    if (n == 0) {
        snprintf(err, errsz, "No installed campaigns found in %.460s", game_dir);
        return 1;
    }
    size_t def_idx = 0;
    for (size_t i = 0; i < n; ++i) {
        if (avail[i]->last_played) { def_idx = i; break; }
        if (strcmp(avail[i]->id, st.recommendation) == 0) def_idx = i;
    }
    printf("Available campaigns in %s:\n", game_dir);
    for (size_t i = 0; i < n; ++i) {
        printf("  %2zu) %-26s %s%s\n", i + 1, avail[i]->id, avail[i]->name,
               avail[i]->recommended ? " [RECOMMENDED]" : "");
    }
    printf("Select [1-%zu] (Enter = %zu %s): ", n, def_idx + 1, avail[def_idx]->id);
    fflush(stdout);
    char line[64] = "";
    size_t chosen = def_idx;
    if (fgets(line, sizeof(line), stdin)) {
        ja2c_trim_inplace(line);
        if (line[0]) {
            long val = strtol(line, NULL, 10);
            if (val < 1 || (size_t)val > n) {
                snprintf(err, errsz, "Invalid selection: %s", line);
                return 1;
            }
            chosen = (size_t)(val - 1);
        }
    }
    const char* chosen_ngp = ngplus && ngplus[0] ? ngplus : NULL;
    char ngp_buf[JA2C_MAX_PATH] = "";
    if ((!chosen_ngp || !chosen_ngp[0]) && avail[chosen]->ngplus_compatible && st.carryover_count > 0) {
        printf("Carryover squads available:\n");
        for (size_t i = 0; i < st.carryover_count; ++i) {
            printf("  %2zu) %s\n", i + 1, st.carryovers[i].label);
        }
        printf("Import carryover [1-%zu or Enter to start fresh]: ", st.carryover_count);
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin)) {
            ja2c_trim_inplace(line);
            if (line[0]) {
                long cval = strtol(line, NULL, 10);
                if (cval >= 1 && (size_t)cval <= st.carryover_count) {
                    snprintf(ngp_buf, sizeof(ngp_buf), "%s", st.carryovers[cval - 1].path);
                    chosen_ngp = ngp_buf;
                }
            }
        }
    }
    return ja2c_launch_campaign(game_dir, bin_dir, avail[chosen]->id, cat, lang, variant,
                                artillery, (chosen_ngp && chosen_ngp[0]) ? chosen_ngp : NULL,
                                pad_mapper, dry_run, err, errsz);
}

int main(int argc, char** argv) {
    char game_raw[JA2C_MAX_PATH] = ".";
    char game_dir[JA2C_MAX_PATH] = "";
    char bin_dir[JA2C_MAX_PATH] = "";
    char manifests_dir[JA2C_MAX_PATH] = "";
    char mods_dir[JA2C_MAX_PATH] = "";
    char ngplus[JA2C_MAX_PATH] = "";
    char lang[32] = "";
    char variant[32] = "";
    char artillery[32] = "";
    char action_id[128] = "";
    char install_mod_path[JA2C_MAX_PATH] = "";
    bool offline = false, dry_run = false, pad_mapper = false;
    enum { ACT_NONE, ACT_LIST, ACT_STATUS, ACT_PREPARE, ACT_PLAY, ACT_SELECT,
           ACT_INST_MOD, ACT_INST_ALL, ACT_CREDITS } act = ACT_NONE;

    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (strcmp(a, "--") == 0) break;
        if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) { print_usage(); return 0; }
        else if (strcmp(a, "--version") == 0 || strcmp(a, "-V") == 0) { printf("ja2n-campaign %s\n", JA2N_VERSION); return 0; }
        else if (strcmp(a, "--list") == 0) act = ACT_LIST;
        else if (strcmp(a, "--status") == 0 || strcmp(a, "--status-tsv") == 0) act = ACT_STATUS;
        else if (strcmp(a, "--select") == 0 || strcmp(a, "--launcher") == 0) act = ACT_SELECT;
        else if (strcmp(a, "--auto-launch") == 0) { /* CLI wrapper compatibility */ }
        else if (strcmp(a, "--credits") == 0) act = ACT_CREDITS;
        else if (strcmp(a, "--offline") == 0) offline = true;
        else if (strcmp(a, "--dry-run") == 0) dry_run = true;
        else if (strcmp(a, "--pad-mapper") == 0) pad_mapper = true;
        else if (strcmp(a, "--install-all-mods") == 0) {
            act = ACT_INST_ALL;
            if (i + 1 < argc && argv[i + 1][0] != '-') snprintf(mods_dir, sizeof(mods_dir), "%s", argv[++i]);
        } else {
            if (i + 1 >= argc) { fprintf(stderr, "ja2n-campaign: %s requires an argument\n", a); return 2; }
            const char* v = argv[++i];
            if (strcmp(a, "--game-dir") == 0) snprintf(game_raw, sizeof(game_raw), "%s", v);
            else if (strcmp(a, "--bin-dir") == 0) snprintf(bin_dir, sizeof(bin_dir), "%s", v);
            else if (strcmp(a, "--manifests") == 0) snprintf(manifests_dir, sizeof(manifests_dir), "%s", v);
            else if (strcmp(a, "--lang") == 0) snprintf(lang, sizeof(lang), "%s", v);
            else if (strcmp(a, "--engine") == 0 || strcmp(a, "--variant") == 0) snprintf(variant, sizeof(variant), "%s", v);
            else if (strcmp(a, "--artillery") == 0) snprintf(artillery, sizeof(artillery), "%s", v);
            else if (strcmp(a, "--ngplus") == 0 || strcmp(a, "--import-save") == 0) snprintf(ngplus, sizeof(ngplus), "%s", v);
            else if (strcmp(a, "--mods-dir") == 0) snprintf(mods_dir, sizeof(mods_dir), "%s", v);
            else if (strcmp(a, "--prepare") == 0) { act = ACT_PREPARE; snprintf(action_id, sizeof(action_id), "%s", v); }
            else if (strcmp(a, "--play") == 0 || strcmp(a, "--launch") == 0) { act = ACT_PLAY; snprintf(action_id, sizeof(action_id), "%s", v); }
            else if (strcmp(a, "--install-mod") == 0) {
                act = ACT_INST_MOD;
                snprintf(action_id, sizeof(action_id), "%s", v);
                if (i + 1 < argc && argv[i + 1][0] != '-') snprintf(install_mod_path, sizeof(install_mod_path), "%s", argv[++i]);
            } else {
                fprintf(stderr, "ja2n-campaign: unknown option '%s'\n", a);
                return 2;
            }
        }
    }

    if (!ja2c_canonical_dir(game_raw, game_dir, sizeof(game_dir))) snprintf(game_dir, sizeof(game_dir), "%s", game_raw);
    if (!bin_dir[0]) {
        probe_bindir(game_dir, bin_dir, sizeof(bin_dir));
    } else {
        char bc[JA2C_MAX_PATH];
        if (ja2c_canonical_dir(bin_dir, bc, sizeof(bc))) snprintf(bin_dir, sizeof(bin_dir), "%s", bc);
    }
    if (ngplus[0]) {
        char nc[JA2C_MAX_PATH];
        if (ja2c_canonical_file(ngplus, nc, sizeof(nc))) snprintf(ngplus, sizeof(ngplus), "%s", nc);
    }
    if (!manifests_dir[0]) probe_manifests(game_dir, manifests_dir, sizeof(manifests_dir));

    if (!lang[0]) {
        char lf[JA2C_MAX_PATH];
        ja2c_path_join(lf, sizeof(lf), game_dir, ".ja2n-launch-lang");
        size_t llen = 0;
        char* ldata = ja2c_read_file(lf, &llen);
        if (ldata && ldata[0]) {
            snprintf(lang, sizeof(lang), "%s", ja2c_trim_inplace(ldata));
        } else {
            snprintf(lang, sizeof(lang), "en");
        }
        free(ldata);
    }

    char err[512] = "";
    Ja2Catalog cat;
    memset(&cat, 0, sizeof(cat));
    if (!manifests_dir[0] || !ja2c_catalog_load(&cat, manifests_dir, err, sizeof(err))) {
        fprintf(stderr, "ja2n-campaign: cannot load manifests (%s): %s\n", manifests_dir[0] ? manifests_dir : "none", err);
        return 1;
    }

    if (act == ACT_CREDITS) {
        char* cred = ja2c_format_credits(&cat);
        if (cred) { printf("%s\n", cred); free(cred); }
        ja2c_catalog_free(&cat);
        return 0;
    }

    Ja2LauncherPrefs prefs;
    ja2c_load_launcher_prefs(game_dir, &prefs);
    if (!variant[0]) snprintf(variant, sizeof(variant), "%s", prefs.last_engine[0] ? prefs.last_engine : "plus-ai");
    if (!artillery[0]) snprintf(artillery, sizeof(artillery), "%s", prefs.plus_ai_artillery[0] ? prefs.plus_ai_artillery : "balanced");

    int rc = 0;
    if (act == ACT_LIST || act == ACT_STATUS) {
        Ja2CampaignState st;
        ja2c_scan_campaigns(game_dir, bin_dir, lang, variant, &cat, &st);
        if (act == ACT_STATUS) {
            for (size_t i = 0; i < st.count; ++i) {
                const Ja2CampaignStatus* c = &st.campaigns[i];
                printf("%s\t%s\t%s\t%d\t%d\t%s\n", c->id, c->name, c->engine, c->installed ? 1 : 0, c->save_count, c->authors);
            }
        } else {
            for (size_t i = 0; i < st.count; ++i) {
                const Ja2CampaignStatus* c = &st.campaigns[i];
                printf("%s  %s  [%s]%s  (by %s)\n", c->id, c->name, c->installed ? "installed" : "missing",
                       c->recommended ? " [RECOMMENDED]" : "", c->authors[0] ? c->authors : "unknown");
            }
        }
    } else if (act == ACT_PREPARE) {
        char vfs_path[JA2C_MAX_PATH];
        const Ja2CampaignMeta* cm = ja2c_find_campaign(&cat, action_id);
        if (!cm) { fprintf(stderr, "ja2n-campaign: unknown campaign: %s\n", action_id); rc = 1; }
        else if (dry_run) { printf("%s/vfs_config.ja2n-%s.ini\n", game_dir, action_id); }
        else {
            bool plus_ai = false;
            char dummy_bin[JA2C_MAX_PATH];
            Ja2CampaignState st;
            ja2c_scan_campaigns(game_dir, bin_dir, lang, variant, &cat, &st);
            ja2c_find_engine_binary(bin_dir, cm->engine, lang, variant, st.ai_payload_ok, dummy_bin, sizeof(dummy_bin), &plus_ai);
            if (!ja2c_prepare_campaign(game_dir, action_id, &cat, lang, plus_ai, artillery, &prefs, vfs_path, sizeof(vfs_path), err, sizeof(err))) {
                fprintf(stderr, "ja2n-campaign: %s\n", err);
                rc = 1;
            } else {
                printf("%s\n", vfs_path);
            }
        }
    } else if (act == ACT_INST_MOD) {
        if (install_mod_path[0]) {
            if (ja2c_is_dir(install_mod_path)) snprintf(mods_dir, sizeof(mods_dir), "%s", install_mod_path);
            else ja2c_parent_dir(mods_dir, sizeof(mods_dir), install_mod_path);
        }
        if (!ja2c_install_single_campaign_mod(game_dir, manifests_dir, action_id, mods_dir, offline, dl_prog, NULL, camp_log, NULL, err, sizeof(err))) {
            fprintf(stderr, "ja2n-campaign: %s\n", err);
            rc = 1;
        } else {
            printf("Installed mod for campaign %s\n", action_id);
        }
    } else if (act == ACT_INST_ALL) {
        int cnt = 0;
        if (!ja2c_install_all_mods(game_dir, manifests_dir, mods_dir, offline, dl_prog, NULL, camp_log, NULL, &cnt, err, sizeof(err))) {
            fprintf(stderr, "ja2n-campaign: %s\n", err);
            rc = 1;
        } else {
            printf("Installed/verified %d mod components\n", cnt);
        }
    } else if (act == ACT_PLAY) {
        rc = ja2c_launch_campaign(game_dir, bin_dir, action_id, &cat, lang, variant,
                                  artillery, ngplus[0] ? ngplus : NULL, pad_mapper, dry_run, err, sizeof(err));
        if (rc != 0 && err[0]) fprintf(stderr, "ja2n-campaign: %s\n", err);
    } else if (act == ACT_NONE && pad_mapper) {
        Ja2CampaignState st;
        ja2c_scan_campaigns(game_dir, bin_dir, lang, variant, &cat, &st);
        const char* cid = NULL;
        for (size_t i = 0; i < st.count; ++i) {
            if (st.campaigns[i].installed) { cid = st.campaigns[i].id; break; }
        }
        if (!cid && st.count > 0) cid = st.campaigns[0].id;
        if (!cid) cid = "ja2-classic";
        rc = ja2c_launch_campaign(game_dir, bin_dir, cid, &cat, lang, variant,
                                  artillery, ngplus[0] ? ngplus : NULL, true, dry_run, err, sizeof(err));
        if (rc != 0 && err[0]) fprintf(stderr, "ja2n-campaign: %s\n", err);
    } else {
        rc = run_select(game_dir, bin_dir, &cat, lang, variant, artillery, ngplus, pad_mapper, dry_run, err, sizeof(err));
        if (rc != 0 && err[0]) fprintf(stderr, "ja2n-campaign: %s\n", err);
    }

    ja2c_catalog_free(&cat);
    return rc;
}
