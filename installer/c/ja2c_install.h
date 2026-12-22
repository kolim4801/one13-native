#ifndef JA2C_INSTALL_H
#define JA2C_INSTALL_H

#include "ja2c_mod.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const char* JA2C_DISCLAIMER;

typedef void (*Ja2InstallProgCb)(int pct, const char* stage, void* userdata);

typedef struct {
    char classic_paths[8][JA2C_MAX_PATH];
    size_t classic_count;
    char ub_paths[8][JA2C_MAX_PATH];
    size_t ub_count;
    char gog_installers[8][JA2C_MAX_PATH];
    size_t gog_count;
    char ub_gog_installers[8][JA2C_MAX_PATH];
    size_t ub_gog_count;
} Ja2DetectedSources;

typedef struct {
    char original[JA2C_MAX_PATH];
    char gog_installer[JA2C_MAX_PATH];
    char ub_original[JA2C_MAX_PATH];
    char ub_gog_installer[JA2C_MAX_PATH];
    char prefix[JA2C_MAX_PATH];
    char name[64];
    char bindir[JA2C_MAX_PATH];
    char appdir[JA2C_MAX_PATH];
    char lang[16];          /* auto, en, de, fr, pl, ru */
    char mod_mode[16];      /* all, ar14, base, custom */
    char custom_mods[32][64];
    char custom_mod_paths[32][JA2C_MAX_PATH];
    size_t custom_mod_count;
    char without_mods[32][64];
    size_t without_mod_count;
    char mods_dir[JA2C_MAX_PATH];
    char pkg_root[JA2C_MAX_PATH];
    char manifests_dir[JA2C_MAX_PATH];
    char lang_manifests_dir[JA2C_MAX_PATH];
    char preset_path[JA2C_MAX_PATH];
    char bin_dir[JA2C_MAX_PATH];
    char input[128];
    bool coop;
    bool adult_content;
    bool original_title;
    bool offline_only;
    bool update_mode;
    bool uninstall_mode;
    bool purge_saves;
    bool dry_run;
    bool force;
    bool quick_verify;
    bool yes;
    bool link_base;
    bool vim1s;
    bool no_launcher;
    bool no_shortcuts;
    bool no_selftest;
    Ja2InstallProgCb progress_cb;
    Ja2LogCb log_cb;
    void* userdata;
} Ja2InstallOpts;

void ja2c_install_opts_default(Ja2InstallOpts* opts);
bool ja2c_import_classic_base(const char* game_dir, const char* manifests_dir, const char* lang_manifests_dir,
                              const char* src_path, bool is_gog_exe, const char* lang,
                              Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);
bool ja2c_import_ub_base(const char* game_dir, const char* manifests_dir,
                         const char* src_path, bool is_gog_exe,
                         Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);
bool ja2c_find_data_root(const char* top_dir, char* out_root, size_t outsz, bool* out_is_wildfire_dlc, char* err, size_t errsz);
void ja2c_auto_detect_sources(Ja2DetectedSources* out);
bool ja2c_classify_langs(const char* orig_root, const char* lang_manifests_dir, bool has_lang[5], char* auto_lang, size_t al_sz); /* index 0:en 1:de 2:fr 3:pl 4:ru */
bool ja2c_verify_base_dir(const char* orig_root, const char* manifests_dir, bool quick, char* edition_out, size_t edsz, char* err, size_t errsz);
bool ja2c_extract_gog_installer(const char* exe_path, const char* dest_dir, Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);
bool ja2c_check_disk_space(const char* prefix_dir, const char* mod_mode, uint64_t* avail_bytes, uint64_t* need_bytes);

bool ja2c_run_install(const Ja2InstallOpts* opts, char* err, size_t errsz);
bool ja2c_run_uninstall(const Ja2InstallOpts* opts, char* err, size_t errsz);

bool ja2c_install_mod_component_from_path(const Ja2Component* comp, const char* explicit_path,
    const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only,
    const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb,
    Ja2LogCb log_cb, void* userdata, char* out_sha, size_t out_sha_sz, char* err, size_t errsz);
bool ja2c_install_legion2_languages_from_path(const Ja2Component* comp, const char* explicit_path,
    const char* game_dir, const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
    Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);

bool ja2c_write_platform_shortcuts(const Ja2InstallOpts* opts, const char* lang, char* err, size_t errsz);
bool ja2c_remove_platform_shortcuts(const Ja2InstallOpts* opts);
bool ja2c_launch_installed_prefix(const char* prefix_dir, char* err, size_t errsz);

#ifdef __cplusplus
}
#endif

#endif /* JA2C_INSTALL_H */
