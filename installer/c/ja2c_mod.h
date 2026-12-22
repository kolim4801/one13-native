#ifndef JA2C_MOD_H
#define JA2C_MOD_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "ja2c_json.h"
#include "ja2c_zip.h"

#define JA2C_HUD_SCENERY_COMPONENT "hud-scenery"
#define JA2C_LEGION2_LANGUAGE_COMPONENT "legion2-languages"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char id[64];
    char name[160];
    char campaign_id[64];
    char authors[512];
    char urls[512];
    char archive[128];
    uint64_t size;
    char sha256[65];
    char permission[32];
    char mode[32];
    char download_layout[32];
    char download_archive[128];
    char download_url[320];
    uint64_t download_size;
    char download_sha256[65];
    bool is_default;
    char root_marker[64];
    char layers[16][64];
    size_t layer_count;
    char optional_layers[8][64];
    size_t opt_layer_count;
    char archive_subpath[256];
    char target_dir[64];
    char converter[128];
    char extra_src[16][256];
    char extra_dst[16][64];
    size_t extra_subpath_count;
    char extra_files[8][256];
    size_t extra_file_count;
} Ja2Component;

typedef struct {
    char id[64];
    char name[128];
    char authors[512];
    char version[64];
    char component_id[64];
    char act[32];
    char kind[32];
    char engine[32];
    char requires_base[4][32];
    size_t requires_base_count;
    char mod_layers[16][64];
    size_t mod_layer_count;
    char optional_layers[8][64];
    size_t opt_layer_count;
    char profile_dir[128];
    char vfs_config[128];
    char source_urls[512];
    char sectors_note[256];
    char default_next[64];
    bool pin_unified_pool;
    bool ngplus_compatible;
    bool optional;
    char ub_opt_keys[8][64];
    char ub_opt_vals[8][32];
    size_t ub_opt_count;
} Ja2CampaignMeta;

typedef struct {
    Ja2Component* components;
    size_t comp_count;
    Ja2CampaignMeta* campaigns;
    size_t camp_count;
    Ja2Json* raw_campaigns_json;
} Ja2Catalog;

typedef struct {
    char dirs[16][JA2C_MAX_PATH];
    size_t count;
} Ja2SearchDirs;

typedef void (*Ja2HttpProgressCb)(uint64_t downloaded, uint64_t total, void* userdata);
typedef void (*Ja2LogCb)(const char* msg, void* userdata);

bool ja2c_catalog_load(Ja2Catalog* cat, const char* manifests_dir, char* err, size_t errsz);
void ja2c_catalog_free(Ja2Catalog* cat);
const Ja2Component* ja2c_find_component(const Ja2Catalog* cat, const char* id);
const Ja2Component* ja2c_find_component_by_campaign(const Ja2Catalog* cat, const char* campaign_id);
const Ja2CampaignMeta* ja2c_find_campaign(const Ja2Catalog* cat, const char* id);

bool ja2c_load_base_hashes(const char* manifests_dir, Ja2HashSet* out_set);
void ja2c_free_hash_set(Ja2HashSet* set);

void ja2c_default_mod_search_dirs(Ja2SearchDirs* out, const char* explicit_dir, const char* pkg_root, const char* prefix_dir);
bool ja2c_find_local_mod(const char* archive_name, const Ja2SearchDirs* dirs, uint64_t expected_size, const char* expected_sha256, char* out_path, size_t outsz);
bool ja2c_has_offline_all_mods(const Ja2Catalog* cat, const Ja2SearchDirs* dirs);
bool ja2c_iov_input_fingerprint(const char* game_dir, const char* stock_dir, const char* iov_src, const char* cjson, const char* merger, const char* base_dir, char fp[13]);
bool ja2c_install_staged_hud_scenery(const Ja2Component* component, const char* game_dir,
                                    const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
                                    Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);
bool ja2c_install_staged_legion2_languages(const Ja2Component* component, const char* game_dir,
                                         const Ja2SearchDirs* dirs, const Ja2HashSet* base_hashes,
                                         Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);

bool ja2c_download_verified(const char* url, const char* dst_path, uint64_t expected_size, const char* expected_sha256, Ja2HttpProgressCb cb, void* userdata, char* err, size_t errsz);

bool ja2c_install_mod_component(const Ja2Component* comp, const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only, const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata, char* err, size_t errsz);
bool ja2c_install_mod_component_sha(const Ja2Component* comp, const char* game_dir, const Ja2SearchDirs* dirs, const char* cache_dir, bool offline_only, const Ja2HashSet* base_hashes, Ja2HttpProgressCb dl_cb, Ja2ZipExtractCb ex_cb, Ja2LogCb log_cb, void* userdata, char* out_sha, size_t out_sha_sz, char* err, size_t errsz);

bool ja2c_record_installed_mod(const char* game_dir, const char* campaign_id, const char* sha256_hex);
bool ja2c_is_mod_recorded(const char* game_dir, const char* campaign_id, char* out_sha, size_t outsz);

char* ja2c_format_credits(const Ja2Catalog* cat);

#ifdef __cplusplus
}
#endif

#endif /* JA2C_MOD_H */
