#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#elif defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif

#include "ja2c_install.h"
#include "ja2c_core.h"
#include "ja2c_json.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.6.4"
#endif

static void cli_log(const char* msg, void* userdata) {
    (void)userdata;
    if (msg && msg[0]) printf("%s\n", msg);
}

static void cli_prog(int pct, const char* stage, void* userdata) {
    (void)userdata;
    if (stage && stage[0]) printf("[%3d%%] %s\n", pct, stage);
}

static void print_usage(void) {
    printf(
        "ja2n-install %s - Pure C11 Jagged Alliance 2 Native Port Installer\n\n"
        "Usage: ja2n-install [OPTIONS]\n\n"
        "Sources:\n"
        "  --original DIR          Installed JA2 folder (GOG, Steam, CD, or Wildfire)\n"
        "  --gog-installer EXE     GOG JA2 Classic offline setup .exe (needs innoextract)\n"
        "  --ub-original DIR       Installed JA2: Unfinished Business folder (--ub-base)\n"
        "  --ub-gog-installer EXE  GOG JA2: Unfinished Business offline setup .exe\n\n"
        "Destination & Mods:\n"
        "  --prefix DIR            Target install directory\n"
        "  --name NAME             Launcher/app name (default: ja2-native-port)\n"
        "  --bindir DIR            Launcher bin directory (default: ~/.local/bin)\n"
        "  --appdir DIR            Desktop entry directory\n"
        "  --lang CODE             en|de|fr|pl|ru|auto (default: auto)\n"
        "  --all-mods              Install all 25 verified mods / 27 campaigns (default)\n"
        "  --ar                    Install Arulco Revisited 1.4 only\n"
        "  --base-only, --no-mods  Install JA2 v1.13 Vanilla and its shared data\n"
        "  --mod ID[=PATH]         Install specific mod component (repeatable)\n"
        "  --without ID            Exclude a component when installing all mods\n"
        "  --mods-dir DIR          Offline/local mod archive directory\n"
        "  --offline               Never download mods over HTTP\n\n"
        "Options & Actions:\n"
        "  --input LIST            Comma list of pad,touch,mouse,keyboard,auto\n"
        "  --coop [on|off]         Enable local co-op (up to 6 controllers)\n"
        "  --adult-content [on|off] Enable optional German brothel scene content\n"
        "  --original-title        Keep original JA2 title screens instead of mod screens\n"
        "  --link                  Symlink base SLFs instead of copying (requires --original)\n"
        "  --vim1s                 Write Khadas VIM1S console launch.sh\n"
        "  --no-launcher           Skip creating launcher wrapper\n"
        "  --no-shortcuts          Skip creating desktop/Start Menu shortcuts\n"
        "  --no-selftest           Skip post-install binary --version check\n"
        "  --update                Repair/update preserving saves and user settings\n"
        "  --uninstall             Remove installation created by ja2n-install\n"
        "  --purge-saves           Allow --uninstall to remove save files\n"
        "  --binary PATH           Prebuilt engine dir or single binary executable\n"
        "  --preset PATH           Settings preset file\n"
        "  --manifests DIR         Manifests directory override\n"
        "  --lang-manifests DIR    Language manifests directory override\n"
        "  --force                 Continue even if base/language verification warns\n"
        "  --quick-verify          Check file sizes only\n"
        "  --yes, -y               Non-interactive confirmation\n"
        "  --dry-run               Validate and show plan without writing files\n"
        "  --detect                Print detected JA2 installs/installers as JSON\n"
        "  --credits               Show license disclaimer and all mod/engine credits\n"
        "  --version, -V           Print version and exit\n"
        "  --help, -h              Show this help and exit\n",
        JA2N_VERSION
    );
}

static bool validate_and_norm_input(const char* raw, char* out, size_t outsz, char* err, size_t errsz) {
    static const char* const allowed[4] = {"pad", "touch", "mouse", "keyboard"};
    bool seen[4] = {false, false, false, false};
    char buf[256];
    snprintf(buf, sizeof(buf), "%s", raw ? raw : "");
    if (!buf[0]) {
        snprintf(err, errsz, "empty --input list");
        return false;
    }
    char* p = buf;
    while (p && *p) {
        char* comma = strchr(p, ',');
        if (comma) *comma = '\0';
        char* tok = ja2c_trim_inplace(p);
        if (!tok[0]) {
            snprintf(err, errsz, "empty device name in --input");
            return false;
        }
        if (ja2c_strcasecmp(tok, "auto") == 0) {
            for (int i = 0; i < 4; ++i) seen[i] = true;
        } else {
            int matched = -1;
            for (int i = 0; i < 4; ++i) {
                if (ja2c_strcasecmp(tok, allowed[i]) == 0) { matched = i; break; }
            }
            if (matched < 0) {
                snprintf(err, errsz, "unknown %s in --input (expected pad,touch,mouse,keyboard,auto)", tok);
                return false;
            }
            seen[matched] = true;
        }
        p = comma ? comma + 1 : NULL;
    }
    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    /* Emit in token order matching input while deduplicating */
    snprintf(buf, sizeof(buf), "%s", raw);
    bool emitted[4] = {false, false, false, false};
    p = buf;
    while (p && *p) {
        char* comma = strchr(p, ',');
        if (comma) *comma = '\0';
        char* tok = ja2c_trim_inplace(p);
        if (ja2c_strcasecmp(tok, "auto") == 0) {
            for (int i = 0; i < 4; ++i) {
                if (!emitted[i]) {
                    if (sb.len > 0) ja2c_sb_append(&sb, ",");
                    ja2c_sb_append(&sb, allowed[i]);
                    emitted[i] = true;
                }
            }
        } else {
            for (int i = 0; i < 4; ++i) {
                if (ja2c_strcasecmp(tok, allowed[i]) == 0 && !emitted[i]) {
                    if (sb.len > 0) ja2c_sb_append(&sb, ",");
                    ja2c_sb_append(&sb, allowed[i]);
                    emitted[i] = true;
                }
            }
        }
        p = comma ? comma + 1 : NULL;
    }
    (void)seen;
    snprintf(out, outsz, "%s", sb.data ? sb.data : "pad,touch,mouse,keyboard");
    ja2c_sb_free(&sb);
    return true;
}

static bool stage_single_binary(const char* bin_file, char* tmp_dir, size_t dsz, char* err, size_t errsz) {
    const char* tmp = getenv("TMPDIR");
    if (!tmp || !tmp[0]) tmp = getenv("TEMP");
    if (!tmp || !tmp[0]) tmp = "/tmp";
    ja2c_path_join(tmp_dir, dsz, tmp, "ja2n-bin-XXXXXX");
    if (!ja2c_mkdtemp(tmp_dir)) {
        snprintf(err, errsz, "cannot create temp dir for --binary");
        return false;
    }
    static const char* const langs[5] = {"en", "de", "fr", "pl", "ru"};
    for (int i = 0; i < 5; ++i) {
        char fname[64], dst[JA2C_MAX_PATH];
#if defined(_WIN32)
        snprintf(fname, sizeof(fname), "ja2-%s.exe", langs[i]);
#else
        snprintf(fname, sizeof(fname), "ja2-%s", langs[i]);
#endif
        ja2c_path_join(dst, sizeof(dst), tmp_dir, fname);
        if (!ja2c_copy_file_atomic(bin_file, dst)) {
            snprintf(err, errsz, "cannot copy binary %.460s", bin_file);
            return false;
        }
#if !defined(_WIN32)
        chmod(dst, 0755);
#endif
    }
    return true;
}

static void print_detected_json(const Ja2DetectedSources* d) {
    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    ja2c_sb_append(&sb, "{\n  \"classic\": [");
    for (size_t i = 0; i < d->classic_count; ++i) {
        if (i) ja2c_sb_append(&sb, ", ");
        ja2_json_escape(&sb, d->classic_paths[i]);
    }
    ja2c_sb_append(&sb, "],\n  \"ub\": [");
    for (size_t i = 0; i < d->ub_count; ++i) {
        if (i) ja2c_sb_append(&sb, ", ");
        ja2_json_escape(&sb, d->ub_paths[i]);
    }
    ja2c_sb_append(&sb, "],\n  \"gog_installers\": [");
    for (size_t i = 0; i < d->gog_count; ++i) {
        if (i) ja2c_sb_append(&sb, ", ");
        ja2_json_escape(&sb, d->gog_installers[i]);
    }
    ja2c_sb_append(&sb, "],\n  \"ub_gog\": [");
    for (size_t i = 0; i < d->ub_gog_count; ++i) {
        if (i) ja2c_sb_append(&sb, ", ");
        ja2_json_escape(&sb, d->ub_gog_installers[i]);
    }
    ja2c_sb_append(&sb, "]\n}\n");
    printf("%s", sb.data ? sb.data : "{}");
    ja2c_sb_free(&sb);
}

static bool is_id_char_str(const char* s, size_t n) {
    if (n == 0) return false;
    for (size_t i = 0; i < n; ++i) {
        char c = s[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') || c == '-' || c == '_';
        if (!ok) return false;
    }
    return true;
}

static bool is_safe_app_name(const char* s) {
    if (!s || !s[0] || strcmp(s, ".") == 0 || strcmp(s, "..") == 0 || strlen(s) >= 64 || strstr(s, "..")) return false;
    for (size_t i = 0; s[i]; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c == 0x7f || c == '/' || c == '\\' || c == ':') return false;
    }
    return true;
}

static void append_mods_dir(char* dst, size_t dstsz, const char* dir_buf) {
    if (!dst || !dstsz || !dir_buf || !dir_buf[0]) return;
    if (!dst[0]) { snprintf(dst, dstsz, "%s", dir_buf); return; }
    const char* p = dst;
    size_t dlen = strlen(dir_buf);
    while (*p) {
        const char* nl = strchr(p, '\n');
        size_t plen = nl ? (size_t)(nl - p) : strlen(p);
        if (plen == dlen && strncmp(p, dir_buf, plen) == 0) return;
        p = nl ? (nl + 1) : (p + plen);
    }
    size_t cur = strlen(dst);
    if (cur + 1 + dlen < dstsz) {
        dst[cur] = '\n';
        memcpy(dst + cur + 1, dir_buf, dlen + 1);
    }
}

static int parse_on_off(int argc, char** argv, int* idx, bool* out_val) {
    if (*idx + 1 < argc && (ja2c_strcasecmp(argv[*idx + 1], "on") == 0 || ja2c_strcasecmp(argv[*idx + 1], "off") == 0)) {
        *out_val = (ja2c_strcasecmp(argv[++(*idx)], "on") == 0);
        return 0;
    }
    if (*idx + 1 < argc && argv[*idx + 1][0] != '-') {
        fprintf(stderr, "error: invalid value '%s' for %s (expected on|off)\n", argv[*idx + 1], argv[*idx]);
        return 2;
    }
    *out_val = true;
    return 0;
}

static void probe_cli_manifests(char* out, size_t outsz) {
    char exe_d[JA2C_MAX_PATH] = "";
    ja2c_exe_dir(exe_d, sizeof(exe_d));
    const char* roots[2] = { exe_d[0] ? exe_d : NULL, "." };
    const char* subs[4] = { "installer/manifests", "../installer/manifests", "manifests", "../manifests" };
    for (int r = 0; r < 2; ++r) {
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

int main(int argc, char** argv) {
    Ja2InstallOpts opts;
    ja2c_install_opts_default(&opts);
    opts.log_cb = cli_log;
    opts.progress_cb = cli_prog;

    bool prefix_set = false, name_set = false;
    bool want_detect = false, want_credits = false;
    char binary_arg[JA2C_MAX_PATH] = "";
    char without_ids[32][64];
    size_t without_n = 0;
    char staged_bin_dir[JA2C_MAX_PATH] = "";
    char err[512] = "";

    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) {
            print_usage();
            return 0;
        } else if (strcmp(a, "--version") == 0 || strcmp(a, "-V") == 0) {
            printf("ja2n-install %s\n", JA2N_VERSION);
            return 0;
        } else if (strcmp(a, "--detect") == 0) {
            want_detect = true;
        } else if (strcmp(a, "--credits") == 0) {
            want_credits = true;
        } else if (strcmp(a, "--yes") == 0 || strcmp(a, "-y") == 0) {
            opts.yes = true;
        } else if (strcmp(a, "--dry-run") == 0) {
            opts.dry_run = true;
        } else if (strcmp(a, "--force") == 0) {
            opts.force = true;
        } else if (strcmp(a, "--quick-verify") == 0) {
            opts.quick_verify = true;
        } else if (strcmp(a, "--update") == 0) {
            opts.update_mode = true;
        } else if (strcmp(a, "--uninstall") == 0) {
            opts.uninstall_mode = true;
        } else if (strcmp(a, "--purge-saves") == 0) {
            opts.purge_saves = true;
        } else if (strcmp(a, "--offline") == 0) {
            opts.offline_only = true;
        } else if (strcmp(a, "--original-title") == 0) {
            opts.original_title = true;
        } else if (strcmp(a, "--link") == 0) {
            opts.link_base = true;
        } else if (strcmp(a, "--vim1s") == 0) {
            opts.vim1s = true;
        } else if (strcmp(a, "--no-launcher") == 0) {
            opts.no_launcher = true;
        } else if (strcmp(a, "--no-shortcuts") == 0) {
            opts.no_shortcuts = true;
        } else if (strcmp(a, "--no-selftest") == 0) {
            opts.no_selftest = true;
        } else if (strcmp(a, "--all-mods") == 0) {
            snprintf(opts.mod_mode, sizeof(opts.mod_mode), "all");
            opts.custom_mod_count = 0;
        } else if (strcmp(a, "--ar") == 0) {
            snprintf(opts.mod_mode, sizeof(opts.mod_mode), "ar14");
            opts.custom_mod_count = 0;
        } else if (strcmp(a, "--base-only") == 0 || strcmp(a, "--no-mods") == 0) {
            snprintf(opts.mod_mode, sizeof(opts.mod_mode), "base");
            opts.custom_mod_count = 0;
        } else if (strcmp(a, "--coop") == 0) {
            if (parse_on_off(argc, argv, &i, &opts.coop) != 0) return 2;
        } else if (strcmp(a, "--adult-content") == 0) {
            if (parse_on_off(argc, argv, &i, &opts.adult_content) != 0) return 2;
        } else {
            if (i + 1 >= argc) {
                fprintf(stderr, "error: %s requires an argument\n", a);
                return 2;
            }
            const char* v = argv[++i];
            if (strcmp(a, "--original") == 0) snprintf(opts.original, sizeof(opts.original), "%s", v);
            else if (strcmp(a, "--gog-installer") == 0) snprintf(opts.gog_installer, sizeof(opts.gog_installer), "%s", v);
            else if (strcmp(a, "--ub-original") == 0 || strcmp(a, "--ub-base") == 0) snprintf(opts.ub_original, sizeof(opts.ub_original), "%s", v);
            else if (strcmp(a, "--ub-gog-installer") == 0) snprintf(opts.ub_gog_installer, sizeof(opts.ub_gog_installer), "%s", v);
            else if (strcmp(a, "--prefix") == 0) { snprintf(opts.prefix, sizeof(opts.prefix), "%s", v); prefix_set = true; }
            else if (strcmp(a, "--name") == 0) {
                if (!is_safe_app_name(v)) {
                    fprintf(stderr, "error: invalid --name '%s'\n", v);
                    return 2;
                }
                snprintf(opts.name, sizeof(opts.name), "%s", v);
                name_set = true;
            }
            else if (strcmp(a, "--bindir") == 0) snprintf(opts.bindir, sizeof(opts.bindir), "%s", v);
            else if (strcmp(a, "--appdir") == 0) snprintf(opts.appdir, sizeof(opts.appdir), "%s", v);
            else if (strcmp(a, "--lang") == 0) snprintf(opts.lang, sizeof(opts.lang), "%s", v);
            else if (strcmp(a, "--mods-dir") == 0) append_mods_dir(opts.mods_dir, sizeof(opts.mods_dir), v);
            else if (strcmp(a, "--preset") == 0) snprintf(opts.preset_path, sizeof(opts.preset_path), "%s", v);
            else if (strcmp(a, "--manifests") == 0) snprintf(opts.manifests_dir, sizeof(opts.manifests_dir), "%s", v);
            else if (strcmp(a, "--lang-manifests") == 0) snprintf(opts.lang_manifests_dir, sizeof(opts.lang_manifests_dir), "%s", v);
            else if (strcmp(a, "--pkg-root") == 0) snprintf(opts.pkg_root, sizeof(opts.pkg_root), "%s", v);
            else if (strcmp(a, "--bin-dir") == 0) snprintf(opts.bin_dir, sizeof(opts.bin_dir), "%s", v);
            else if (strcmp(a, "--binary") == 0) snprintf(binary_arg, sizeof(binary_arg), "%s", v);
            else if (strcmp(a, "--input") == 0) {
                if (!validate_and_norm_input(v, opts.input, sizeof(opts.input), err, sizeof(err))) {
                    fprintf(stderr, "error: %s\n", err);
                    return 2;
                }
            } else if (strcmp(a, "--without") == 0) {
                if (without_n < 32) snprintf(without_ids[without_n++], 64, "%s", v);
            } else if (strcmp(a, "--mod") == 0 || strcmp(a, "--campaign-mod") == 0) {
                snprintf(opts.mod_mode, sizeof(opts.mod_mode), "custom");
                const char* eq = strchr(v, '=');
                const char* id_str = "sci-7609-ar";
                char id_buf[64] = "";
                const char* path_str = v;
                if (eq) {
                    if (eq == v || !is_id_char_str(v, (size_t)(eq - v)) || !eq[1] ||
                        (!ja2c_file_exists(eq + 1) && !ja2c_is_dir(eq + 1))) {
                        fprintf(stderr, "error: invalid %s specification '%s'\n", a, v);
                        return 2;
                    }
                    size_t n = (size_t)(eq - v);
                    if (n >= sizeof(id_buf)) n = sizeof(id_buf) - 1;
                    memcpy(id_buf, v, n);
                    id_buf[n] = '\0';
                    id_str = id_buf;
                    path_str = eq + 1;
                } else if (is_id_char_str(v, strlen(v))) {
                    id_str = v;
                    path_str = NULL;
                } else {
                    fprintf(stderr, "error: invalid %s specification '%s'\n", a, v);
                    return 2;
                }
                bool dup = false;
                for (size_t ci = 0; ci < opts.custom_mod_count; ++ci) {
                    if (strcmp(opts.custom_mods[ci], id_str) == 0) {
                        dup = true;
                        break;
                    }
                }
                if (!dup && opts.custom_mod_count < 32) {
                    snprintf(opts.custom_mods[opts.custom_mod_count++], 64, "%s", id_str);
                }
                if (path_str && path_str[0]) {
                    char dir_buf[JA2C_MAX_PATH] = "";
                    if (ja2c_is_dir(path_str)) snprintf(dir_buf, sizeof(dir_buf), "%s", path_str);
                    else if (ja2c_file_exists(path_str)) ja2c_parent_dir(dir_buf, sizeof(dir_buf), path_str);
                    if (dir_buf[0]) append_mods_dir(opts.mods_dir, sizeof(opts.mods_dir), dir_buf);
                }
            } else {
                fprintf(stderr, "error: unknown option '%s'\n", a);
                return 2;
            }
        }
    }

    if (want_detect) {
        Ja2DetectedSources det;
        ja2c_auto_detect_sources(&det);
        print_detected_json(&det);
        return 0;
    }

    if (!opts.manifests_dir[0]) probe_cli_manifests(opts.manifests_dir, sizeof(opts.manifests_dir));
    if (want_credits) {
        Ja2Catalog cat;
        memset(&cat, 0, sizeof(cat));
        bool loaded = opts.manifests_dir[0] && ja2c_catalog_load(&cat, opts.manifests_dir, err, sizeof(err));
        printf("%s\n\n", JA2C_DISCLAIMER);
        if (loaded) {
            char* cred = ja2c_format_credits(&cat);
            if (cred) { printf("%s\n", cred); free(cred); }
            ja2c_catalog_free(&cat);
        }
        return 0;
    }

    if (name_set && !prefix_set) {
        char home[JA2C_MAX_PATH];
#if defined(_WIN32)
        (void)home;
        ja2c_path_join(opts.prefix, sizeof(opts.prefix), "C:\\Games", opts.name);
#else
        if (ja2c_home_dir(home, sizeof(home))) {
            const char* xdg = getenv("XDG_DATA_HOME");
            char base[JA2C_MAX_PATH];
            if (xdg && xdg[0]) snprintf(base, sizeof(base), "%s", xdg);
            else ja2c_path_join(base, sizeof(base), home, ".local/share");
            ja2c_path_join(opts.prefix, sizeof(opts.prefix), base, opts.name);
        }
#endif
    }

    if (without_n > 0 && strcmp(opts.mod_mode, "all") == 0 && opts.manifests_dir[0]) {
        Ja2Catalog cat;
        if (ja2c_catalog_load(&cat, opts.manifests_dir, err, sizeof(err))) {
            snprintf(opts.mod_mode, sizeof(opts.mod_mode), "custom");
            opts.custom_mod_count = 0;
            for (size_t ci = 0; ci < cat.comp_count && opts.custom_mod_count < 32; ++ci) {
                bool skip = false;
                if (strcmp(cat.components[ci].id, JA2C_HUD_SCENERY_COMPONENT) == 0 ||
                    strcmp(cat.components[ci].id, JA2C_LEGION2_LANGUAGE_COMPONENT) == 0) {
                    skip = true;
                }
                for (size_t wi = 0; wi < without_n && !skip; ++wi) {
                    if (strcmp(cat.components[ci].id, without_ids[wi]) == 0 ||
                        strcmp(cat.components[ci].campaign_id, without_ids[wi]) == 0 ||
                        ja2c_find_component_by_campaign(&cat, without_ids[wi]) == &cat.components[ci]) { skip = true; break; }
                }
                if (!skip) snprintf(opts.custom_mods[opts.custom_mod_count++], 64, "%s", cat.components[ci].id);
            }
            ja2c_catalog_free(&cat);
        }
    }

    int rc = 0;
    if (opts.uninstall_mode) {
        if (!ja2c_run_uninstall(&opts, err, sizeof(err))) {
            fprintf(stderr, "error: %s\n", err[0] ? err : "uninstall failed");
            rc = 1;
        }
        return rc;
    }

    if (binary_arg[0]) {
        if (ja2c_is_dir(binary_arg)) {
            snprintf(opts.bin_dir, sizeof(opts.bin_dir), "%s", binary_arg);
        } else if (ja2c_file_exists(binary_arg)) {
            if (!stage_single_binary(binary_arg, staged_bin_dir, sizeof(staged_bin_dir), err, sizeof(err))) {
                fprintf(stderr, "error: %s\n", err);
                rc = 1;
                goto done;
            }
            snprintf(opts.bin_dir, sizeof(opts.bin_dir), "%s", staged_bin_dir);
        } else {
            fprintf(stderr, "error: --binary not found: %s\n", binary_arg);
            rc = 2;
            goto done;
        }
    }

    if (!opts.original[0] && !opts.gog_installer[0]) {
        Ja2DetectedSources det;
        ja2c_auto_detect_sources(&det);
        if (det.classic_count > 0) {
            snprintf(opts.original, sizeof(opts.original), "%s", det.classic_paths[0]);
            printf("Auto-detected JA2 install: %s\n", opts.original);
        } else if (det.gog_count > 0) {
            snprintf(opts.gog_installer, sizeof(opts.gog_installer), "%s", det.gog_installers[0]);
            printf("Auto-detected GOG installer: %s\n", opts.gog_installer);
        } else {
            fprintf(stderr, "error: point --original at your JA2 folder or --gog-installer at the GOG setup .exe\n");
            rc = 2;
            goto done;
        }
    }

    if (opts.link_base && opts.gog_installer[0]) {
        fprintf(stderr, "error: --link needs a kept original (--original): the unpacked --gog-installer copy is temporary\n");
        rc = 2;
        goto done;
    }

    if (!ja2c_run_install(&opts, err, sizeof(err))) {
        fprintf(stderr, "error: %s\n", err[0] ? err : "install failed");
        if (ja2c_strcasestr(err, "verify") || ja2c_strcasestr(err, "hash") ||
            ja2c_strcasestr(err, "mismatch") || ja2c_strcasestr(err, "language") ||
            ja2c_strcasestr(err, "checksum")) {
            rc = 4;
        } else {
            rc = 1;
        }
    }

done:
    if (staged_bin_dir[0]) ja2c_remove_tree(staged_bin_dir);
    return rc;
}
