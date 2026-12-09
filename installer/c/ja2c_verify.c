#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#include "ja2c_install.h"
#include "ja2c_core.h"
#include "ja2c_json.h"
#include "ja2c_zip.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <dirent.h>
#endif

bool ja2c_classify_langs(const char* orig_root, const char* lang_manifests_dir, bool has_lang[5], char* auto_lang, size_t al_sz) {
    for (int i = 0; i < 5; ++i) has_lang[i] = false;
    char mpath[JA2C_MAX_PATH];
    has_lang[0] = ja2c_ci_find(orig_root, "Data/Faces.slf", mpath, sizeof(mpath));
    
    const char* slfs[] = {NULL, "Data/German.slf", "Data/French.slf", "Data/Polish.slf", "Data/Russian.slf"};
    const char* codes[] = {NULL, "de", "fr", "pl", "ru"};
    
    int non_en_count = 0;
    int last_idx = -1;
    
    for (int i = 1; i < 5; ++i) {
        if (ja2c_ci_find(orig_root, slfs[i], mpath, sizeof(mpath))) {
            has_lang[i] = true;
        } else if (lang_manifests_dir && lang_manifests_dir[0]) {
            char man_path[JA2C_MAX_PATH];
            snprintf(man_path, sizeof(man_path), "%s/%s.sha256", lang_manifests_dir, codes[i]);
            size_t len = 0;
            char* content = ja2c_read_file(man_path, &len);
            if (content) {
                char marker[JA2C_MAX_PATH] = {0};
                char marker_sha256[65] = {0};
                const char* ptr = content;
                while (*ptr) {
                    const char* ls = ptr;
                    while (*ptr && *ptr != '\r' && *ptr != '\n') ptr++;
                    size_t ll = (size_t)(ptr - ls);
                    if (ll > 7 && strncmp(ls, "marker=", 7) == 0) {
                        size_t cl = ll - 7; if (cl >= sizeof(marker)) cl = sizeof(marker) - 1;
                        memcpy(marker, ls + 7, cl); marker[cl] = '\0';
                    } else if (ll > 14 && strncmp(ls, "marker_sha256=", 14) == 0) {
                        size_t cl = ll - 14; if (cl >= sizeof(marker_sha256)) cl = sizeof(marker_sha256) - 1;
                        memcpy(marker_sha256, ls + 14, cl); marker_sha256[cl] = '\0';
                    }
                    while (*ptr == '\r' || *ptr == '\n') ptr++;
                }
                free(content);
                if (marker[0] && ja2c_ci_find(orig_root, marker, mpath, sizeof(mpath))) {
                    if (!marker_sha256[0]) {
                        has_lang[i] = true;
                    } else {
                        char got[65];
                        if (ja2c_sha256_file(mpath, got) && ja2c_strcasecmp(got, marker_sha256) == 0) {
                            has_lang[i] = true;
                        }
                    }
                }
            }
        }
        if (has_lang[i]) {
            non_en_count++;
            last_idx = i;
        }
    }
    
    if (non_en_count == 1) {
        snprintf(auto_lang, al_sz, "%s", codes[last_idx]);
    } else {
        snprintf(auto_lang, al_sz, "en");
    }
    
    return has_lang[0] || non_en_count > 0;
}

static bool check_manifest_files(const char* orig_root, const Ja2Json* j, bool quick) {
    const Ja2Json* files = ja2_json_get(j, "files");
    if (!files || files->type != JA2J_ARR || files->len == 0) return false;
    for (size_t i = 0; i < files->len; ++i) {
        const Ja2Json* entry = files->items[i];
        const char* fpath = ja2_json_str(entry, "path", "");
        uint64_t size = ja2_json_u64(entry, "size", 0);
        const char* sha = ja2_json_str(entry, "sha256", "");
        char found[JA2C_MAX_PATH];
        char got[65];
        if (!ja2c_ci_find(orig_root, fpath, found, sizeof(found)) || ja2c_file_size(found) != size || (!quick && sha[0] && (!ja2c_sha256_file(found, got) || ja2c_strcasecmp(got, sha) != 0))) {
            return false;
        }
    }
    return true;
}

bool ja2c_verify_base_dir(const char* orig_root, const char* manifests_dir, bool quick, char* edition_out, size_t edsz, char* err, size_t errsz) {
#if defined(_WIN32)
    WIN32_FIND_DATAA fd;
    char pattern[JA2C_MAX_PATH];
    ja2c_path_join(pattern, sizeof(pattern), manifests_dir, "base-gog-*.json");
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            char mpath[JA2C_MAX_PATH];
            ja2c_path_join(mpath, sizeof(mpath), manifests_dir, fd.cFileName);
            Ja2Json* j = ja2_json_parse_file(mpath, NULL, 0);
            if (j && check_manifest_files(orig_root, j, quick)) {
                snprintf(edition_out, edsz, "%s", ja2_json_str(j, "edition", "unknown"));
                ja2_json_free(j); FindClose(h); return true;
            }
            ja2_json_free(j);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
#else
    DIR* d = opendir(manifests_dir);
    if (d) {
        struct dirent* de;
        while ((de = readdir(d))) {
            if (strncmp(de->d_name, "base-gog-", 9) == 0 && strstr(de->d_name, ".json")) {
                char mpath[JA2C_MAX_PATH];
                ja2c_path_join(mpath, sizeof(mpath), manifests_dir, de->d_name);
                Ja2Json* j = ja2_json_parse_file(mpath, NULL, 0);
                if (j && check_manifest_files(orig_root, j, quick)) {
                    snprintf(edition_out, edsz, "%s", ja2_json_str(j, "edition", "unknown"));
                    ja2_json_free(j); closedir(d); return true;
                }
                ja2_json_free(j);
            }
        }
        closedir(d);
    }
#endif
    char d_slf[JA2C_MAX_PATH], f_slf[JA2C_MAX_PATH], t_slf[JA2C_MAX_PATH], m_slf[JA2C_MAX_PATH];
    if (ja2c_ci_find(orig_root, "Data/Campaigns/Unfinished Business/MAPS.SLF", t_slf, sizeof(t_slf)) &&
        !ja2c_ci_find(orig_root, "Data/Maps.slf", d_slf, sizeof(d_slf))) {
        if (err && errsz > 0) {
            snprintf(err, errsz, "Selected folder is Unfinished Business, not Classic JA2. Set Classic in Row 1 and UB in Row 2.");
        }
        return false;
    }
    bool has_d = ja2c_ci_find(orig_root, "Data/Data.slf", d_slf, sizeof(d_slf));
    bool has_t = ja2c_ci_find(orig_root, "Data/Tilesets.slf", t_slf, sizeof(t_slf));
    if (ja2c_ci_find(orig_root, "Data/Faces.slf", f_slf, sizeof(f_slf)) &&
        ja2c_ci_find(orig_root, "Data/Maps.slf", m_slf, sizeof(m_slf)) &&
        (has_d || has_t) &&
        ja2c_slf_valid(f_slf) &&
        ja2c_slf_valid(m_slf) &&
        (!has_d || ja2c_slf_valid(d_slf)) &&
        (!has_t || ja2c_slf_valid(t_slf))) {
        snprintf(edition_out, edsz, "retail-slf");
        return true;
    }
    if (err && errsz > 0) snprintf(err, errsz, "Could not verify JA2 base installation or valid SLF archives.");
    return false;
}

bool ja2c_extract_gog_installer(const char* exe_path, const char* dest_dir, Ja2LogCb log_cb, void* userdata, char* err, size_t errsz) {
    if (log_cb) log_cb("Extracting GOG installer with innoextract...", userdata);
    ja2c_remove_tree(dest_dir);
    if (!ja2c_mkdir_p(dest_dir)) {
        if (err && errsz > 0) snprintf(err, errsz, "Failed creating temp extract dir: %s", dest_dir ? dest_dir : "");
        return false;
    }
    char tool[JA2C_MAX_PATH] = "";
    if (ja2c_exe_dir(tool, sizeof(tool)) && tool[0]) {
        strncat(tool, "/innoextract", sizeof(tool) - strlen(tool) - 1);
#if defined(_WIN32)
        strncat(tool, ".exe", sizeof(tool) - strlen(tool) - 1);
#endif
    }
    if (!tool[0] || !ja2c_file_exists(tool)) snprintf(tool, sizeof(tool), "innoextract");

    int ec = 0;
    const char* argv[] = {tool, "--gog", "--silent", "--output-dir", dest_dir, exe_path, NULL};
    int rc = ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec);
    if (rc == 0 && ec == 0) return true;
    ja2c_remove_tree(dest_dir);
    if (err && errsz > 0) {
        if (rc != 0 || ec == 127) snprintf(err, errsz, "Extraction failed. Please install innoextract (apt install innoextract / brew install innoextract).");
        else snprintf(err, errsz, "GOG extraction failed (innoextract exit %d - incomplete or corrupt installer files).", ec);
    }
    return false;
}

bool ja2c_check_disk_space(const char* prefix_dir, const char* mod_mode, uint64_t* avail_bytes, uint64_t* need_bytes) {
    uint64_t need = 0;
    if (strcmp(mod_mode, "all") == 0) need = 12ULL * 1024 * 1024 * 1024;
    else if (strcmp(mod_mode, "base") == 0) need = 1200ULL * 1024 * 1024;
    else need = 2ULL * 1024 * 1024 * 1024;
    
    uint64_t avail = ja2c_disk_free_bytes(prefix_dir);
    if (avail_bytes) *avail_bytes = avail;
    if (need_bytes) *need_bytes = need;
    return (avail == 0 || avail >= need);
}

