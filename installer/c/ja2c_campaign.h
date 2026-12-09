#ifndef JA2C_CAMPAIGN_H
#define JA2C_CAMPAIGN_H

#include "ja2c_mod.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char last_campaign[64];
    char last_engine[16];      /* "plus-ai", "classic", or "auto" */
    char plus_ai_artillery[16]; /* "balanced" or "full" */
    bool mute_unfocused;
    bool sector_autosave;
    bool rumble;
    char display_mode[16];     /* "linear", "sharp", "integer", "crt" */
    bool first_run_done;
    char classic_source[JA2C_MAX_PATH];
    bool classic_source_is_gog;
    char ub_source[JA2C_MAX_PATH];
    bool ub_source_is_gog;
    char mods_dir[JA2C_MAX_PATH];
} Ja2LauncherPrefs;

typedef struct {
    char id[64];
    char name[128];
    char engine[32];
    char kind[32];
    char version[64];
    char authors[512];
    char sectors_note[256];
    char component_id[64];
    bool installed;
    bool completed;
    bool recommended;
    bool last_played;
    bool ngplus_compatible;
    bool mod_installed;
    bool needs_classic_base;
    bool needs_ub_base;
    bool has_engine;
    int save_count;
} Ja2CampaignStatus;

typedef struct {
    char kind[32];
    char label[256];
    char path[JA2C_MAX_PATH];
} Ja2CarryoverInfo;

typedef struct {
    Ja2CampaignStatus campaigns[64];
    size_t count;
    Ja2CarryoverInfo carryovers[64];
    size_t carryover_count;
    char recommendation[64];
    char recommendation_label[32];
    char ngplus_file[JA2C_MAX_PATH];
    bool classic_base_ok;
    bool ub_base_ok;
    bool ai_payload_ok;
} Ja2CampaignState;

void ja2c_load_launcher_prefs(const char* game_dir, Ja2LauncherPrefs* prefs);
bool ja2c_save_launcher_prefs(const char* game_dir, const Ja2LauncherPrefs* prefs);
bool ja2c_sync_native_ini_prefs(const char* game_dir, const Ja2LauncherPrefs* prefs);

bool ja2c_find_engine_binary(const char* bin_dir, const char* base_engine,
                             const char* lang, const char* variant,
                             bool ai_payload, char* out_bin, size_t outsz,
                             bool* out_plus_ai);

bool ja2c_scan_campaigns(const char* game_dir, const char* bin_dir,
                         const char* lang, const char* variant,
                         const Ja2Catalog* cat, Ja2CampaignState* state);

bool ja2c_prepare_campaign(const char* game_dir, const char* campaign_id,
                           const Ja2Catalog* cat, bool plus_ai,
                           const char* plus_ai_artillery,
                           const Ja2LauncherPrefs* prefs,
                           char* out_vfs_path, size_t vfs_sz,
                           char* err, size_t errsz);

int ja2c_launch_campaign(const char* game_dir, const char* bin_dir,
                         const char* campaign_id, const Ja2Catalog* cat,
                         const char* lang, const char* variant,
                         const char* plus_ai_artillery,
                         const char* ngplus_path, bool pad_mapper,
                         bool dry_run, char* err, size_t errsz);

bool ja2c_install_single_campaign_mod(const char* game_dir, const char* manifests_dir,
                                      const char* campaign_id, const char* mods_dir,
                                      bool offline_only, Ja2HttpProgressCb dl_cb,
                                      Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb,
                                      void* userdata, char* err, size_t errsz);

bool ja2c_install_all_mods(const char* game_dir, const char* manifests_dir,
                           const char* mods_dir, bool offline_only,
                           Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb,
                           Ja2LogCb log_cb, void* userdata,
                           int* installed_count, char* err, size_t errsz);

#ifdef __cplusplus
}
#endif

#endif /* JA2C_CAMPAIGN_H */
