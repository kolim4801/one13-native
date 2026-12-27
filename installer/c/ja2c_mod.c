#include "ja2c_iov.h"
#include "ja2c_mod.h"
#include "ja2c_core.h"
#include "ja2c_json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.7.5"
#endif

static void join_str_or_arr(const Ja2Json* obj, const char* key, char* dst, size_t dst_sz) {
    const Ja2Json* val = ja2_json_get(obj, key);
    if (dst_sz > 0) dst[0] = '\0';
    if (!val) return;
    if (val->type == JA2J_STR) {
        snprintf(dst, dst_sz, "%s", val->sval);
    } else if (val->type == JA2J_ARR) {
        size_t written = 0;
        for (size_t i = 0; i < val->len; ++i) {
            if (i > 0) {
                if (written + 2 < dst_sz) {
                    strcat(dst, ", ");
                    written += 2;
                }
            }
            if (val->items[i] && val->items[i]->type == JA2J_STR && val->items[i]->sval) {
                size_t l = strlen(val->items[i]->sval);
                if (written + l < dst_sz) {
                    strcat(dst, val->items[i]->sval);
                    written += l;
                }
            }
        }
    }
}

bool ja2c_catalog_load(Ja2Catalog* cat, const char* manifests_dir, char* err, size_t errsz) {
    memset(cat, 0, sizeof(*cat));
    char path[JA2C_MAX_PATH];

    snprintf(path, sizeof(path), "%s/components.json", manifests_dir);
    Ja2Json* comp_root = ja2_json_parse_file(path, err, errsz);
    if (!comp_root) return false;

    const Ja2Json* comp_arr = ja2_json_get(comp_root, "components");
    if (!comp_arr || comp_arr->type != JA2J_ARR) {
        ja2_json_free(comp_root);
        snprintf(err, errsz, "components.json: missing or invalid components array");
        return false;
    }

    cat->comp_count = comp_arr->len;
    cat->components = calloc(cat->comp_count, sizeof(Ja2Component));
    if (cat->comp_count > 0 && !cat->components) {
        ja2_json_free(comp_root);
        snprintf(err, errsz, "Out of memory allocating components array");
        return false;
    }
    for (size_t i = 0; i < cat->comp_count; ++i) {
        const Ja2Json* c = comp_arr->items[i];
        Ja2Component* comp = &cat->components[i];
        snprintf(comp->id, sizeof(comp->id), "%s", ja2_json_str(c, "id", ""));
        snprintf(comp->name, sizeof(comp->name), "%s", ja2_json_str(c, "name", ""));
        snprintf(comp->campaign_id, sizeof(comp->campaign_id), "%s", ja2_json_str(c, "campaign_id", ""));
        join_str_or_arr(c, "authors", comp->authors, sizeof(comp->authors));
        join_str_or_arr(c, "urls", comp->urls, sizeof(comp->urls));
        snprintf(comp->archive, sizeof(comp->archive), "%s", ja2_json_str(c, "archive", ""));
        comp->size = ja2_json_u64(c, "size", 0);
        snprintf(comp->sha256, sizeof(comp->sha256), "%s", ja2_json_str(c, "sha256", ""));
        snprintf(comp->permission, sizeof(comp->permission), "%s", ja2_json_str(c, "permission", ""));
        snprintf(comp->mode, sizeof(comp->mode), "%s", ja2_json_str(c, "mode", ""));
        snprintf(comp->download_layout, sizeof(comp->download_layout), "%s", ja2_json_str(c, "download_layout", ""));
        snprintf(comp->download_archive, sizeof(comp->download_archive), "%s", ja2_json_str(c, "download_archive", ""));
        snprintf(comp->download_url, sizeof(comp->download_url), "%s", ja2_json_str(c, "download_url", ""));
        comp->download_size = ja2_json_u64(c, "download_size", 0);
        snprintf(comp->download_sha256, sizeof(comp->download_sha256), "%s", ja2_json_str(c, "download_sha256", ""));
        comp->is_default = ja2_json_bool(c, "default", false);
        snprintf(comp->root_marker, sizeof(comp->root_marker), "%s", ja2_json_str(c, "root_marker", ""));
        // Layers
        const Ja2Json* layers = ja2_json_get(c, "layers");
        if (layers && layers->type == JA2J_ARR) {
            comp->layer_count = layers->len > 16 ? 16 : layers->len;
            for (size_t j = 0; j < comp->layer_count; ++j) {
                if (layers->items[j] && layers->items[j]->type == JA2J_STR && layers->items[j]->sval) {
                    snprintf(comp->layers[j], sizeof(comp->layers[j]), "%s", layers->items[j]->sval);
                }
            }
        }
        const Ja2Json* opt_layers = ja2_json_get(c, "optional_layers");
        if (opt_layers && opt_layers->type == JA2J_ARR) {
            comp->opt_layer_count = opt_layers->len > 8 ? 8 : opt_layers->len;
            for (size_t j = 0; j < comp->opt_layer_count; ++j) {
                if (opt_layers->items[j] && opt_layers->items[j]->type == JA2J_STR && opt_layers->items[j]->sval) {
                    snprintf(comp->optional_layers[j], sizeof(comp->optional_layers[j]), "%s", opt_layers->items[j]->sval);
                }
            }
        }
        snprintf(comp->archive_subpath, sizeof(comp->archive_subpath), "%s", ja2_json_str(c, "archive_subpath", ""));
        snprintf(comp->target_dir, sizeof(comp->target_dir), "%s", ja2_json_str(c, "target_dir", ""));
        snprintf(comp->converter, sizeof(comp->converter), "%s", ja2_json_str(c, "converter", ""));
        const Ja2Json* esubs = ja2_json_get(c, "extra_subpaths");
        if (esubs && esubs->type == JA2J_ARR) {
            size_t lim = esubs->len > 16 ? 16 : esubs->len;
            for (size_t j = 0; j < lim; ++j) {
                const Ja2Json* it = esubs->items[j];
                const char* esrc = NULL;
                const char* edst = NULL;
                if (it && it->type == JA2J_STR && it->sval && it->sval[0]) {
                    esrc = it->sval;
                } else if (it && it->type == JA2J_OBJ) {
                    esrc = ja2_json_str(it, "src", "");
                    edst = ja2_json_str(it, "dst", "");
                }
                if (esrc && esrc[0]) {
                    size_t k = comp->extra_subpath_count++;
                    snprintf(comp->extra_src[k], sizeof(comp->extra_src[k]), "%s", esrc);
                    for (char* p = comp->extra_src[k]; *p; ++p) if (*p == '\\') *p = '/';
                    if (edst && edst[0]) snprintf(comp->extra_dst[k], sizeof(comp->extra_dst[k]), "%s", edst);
                    else snprintf(comp->extra_dst[k], sizeof(comp->extra_dst[k]), "%s", ja2c_basename(comp->extra_src[k]));
                }
            }
        }
        const Ja2Json* efiles = ja2_json_get(c, "extra_files");
        if (efiles && efiles->type == JA2J_ARR) {
            size_t lim = efiles->len > 8 ? 8 : efiles->len;
            for (size_t j = 0; j < lim; ++j) {
                if (efiles->items[j] && efiles->items[j]->type == JA2J_STR && efiles->items[j]->sval && efiles->items[j]->sval[0]) {
                    size_t k = comp->extra_file_count++;
                    snprintf(comp->extra_files[k], sizeof(comp->extra_files[k]), "%s", efiles->items[j]->sval);
                    for (char* p = comp->extra_files[k]; *p; ++p) if (*p == '\\') *p = '/';
                }
            }
        }
    }
    ja2_json_free(comp_root);

    snprintf(path, sizeof(path), "%s/campaigns.json", manifests_dir);
    cat->raw_campaigns_json = ja2_json_parse_file(path, err, errsz);
    if (!cat->raw_campaigns_json) {
        ja2c_catalog_free(cat);
        return false;
    }

    const Ja2Json* camp_arr = ja2_json_get(cat->raw_campaigns_json, "campaigns");
    if (!camp_arr || camp_arr->type != JA2J_ARR) {
        ja2c_catalog_free(cat);
        snprintf(err, errsz, "campaigns.json: missing or invalid campaigns array");
        return false;
    }

    cat->camp_count = camp_arr->len;
    cat->campaigns = calloc(cat->camp_count, sizeof(Ja2CampaignMeta));
    if (cat->camp_count > 0 && !cat->campaigns) {
        ja2c_catalog_free(cat);
        snprintf(err, errsz, "Out of memory allocating campaigns array");
        return false;
    }
    for (size_t i = 0; i < cat->camp_count; ++i) {
        const Ja2Json* c = camp_arr->items[i];
        Ja2CampaignMeta* camp = &cat->campaigns[i];
        snprintf(camp->id, sizeof(camp->id), "%s", ja2_json_str(c, "id", ""));
        snprintf(camp->name, sizeof(camp->name), "%s", ja2_json_str(c, "name", ""));
        join_str_or_arr(c, "authors", camp->authors, sizeof(camp->authors));
        snprintf(camp->version, sizeof(camp->version), "%s", ja2_json_str(c, "version", ""));
        snprintf(camp->component_id, sizeof(camp->component_id), "%s", ja2_json_str(c, "component_id", ""));
        snprintf(camp->act, sizeof(camp->act), "%s", ja2_json_str(c, "act", ""));
        snprintf(camp->kind, sizeof(camp->kind), "%s", ja2_json_str(c, "kind", ""));
        snprintf(camp->engine, sizeof(camp->engine), "%s", ja2_json_str(c, "engine", ""));
        // requires_base
        const Ja2Json* reqs = ja2_json_get(c, "requires_base");
        if (reqs && reqs->type == JA2J_ARR) {
            camp->requires_base_count = reqs->len > 4 ? 4 : reqs->len;
            for (size_t j = 0; j < camp->requires_base_count; ++j) {
                if (reqs->items[j] && reqs->items[j]->type == JA2J_STR && reqs->items[j]->sval) {
                    snprintf(camp->requires_base[j], sizeof(camp->requires_base[j]), "%s", reqs->items[j]->sval);
                }
            }
        }
        // mod_layers
        const Ja2Json* mlayers = ja2_json_get(c, "mod_layers");
        if (mlayers && mlayers->type == JA2J_ARR) {
            camp->mod_layer_count = mlayers->len > 16 ? 16 : mlayers->len;
            for (size_t j = 0; j < camp->mod_layer_count; ++j) {
                if (mlayers->items[j] && mlayers->items[j]->type == JA2J_STR && mlayers->items[j]->sval) {
                    snprintf(camp->mod_layers[j], sizeof(camp->mod_layers[j]), "%s", mlayers->items[j]->sval);
                }
            }
        }
        // opt_layers
        const Ja2Json* olayers = ja2_json_get(c, "optional_layers");
        if (olayers && olayers->type == JA2J_ARR) {
            camp->opt_layer_count = olayers->len > 8 ? 8 : olayers->len;
            for (size_t j = 0; j < camp->opt_layer_count; ++j) {
                if (olayers->items[j] && olayers->items[j]->type == JA2J_STR && olayers->items[j]->sval) {
                    snprintf(camp->optional_layers[j], sizeof(camp->optional_layers[j]), "%s", olayers->items[j]->sval);
                }
            }
        }
        snprintf(camp->profile_dir, sizeof(camp->profile_dir), "%s", ja2_json_str(c, "profile_dir", ""));
        snprintf(camp->vfs_config, sizeof(camp->vfs_config), "%s", ja2_json_str(c, "vfs_config", ""));
        join_str_or_arr(c, "source_urls", camp->source_urls, sizeof(camp->source_urls));
        snprintf(camp->sectors_note, sizeof(camp->sectors_note), "%s", ja2_json_str(c, "sectors_note", ""));
        snprintf(camp->default_next, sizeof(camp->default_next), "%s", ja2_json_str(c, "default_next", ""));
        camp->pin_unified_pool = ja2_json_bool(c, "pin_unified_pool", false);
        camp->ngplus_compatible = ja2_json_bool(c, "ngplus_compatible", false);
        camp->optional = ja2_json_bool(c, "optional", false);
        // ub_options_overrides
        const Ja2Json* ub_opts = ja2_json_get(c, "ub_options_overrides");
        if (ub_opts && ub_opts->type == JA2J_OBJ) {
            camp->ub_opt_count = ub_opts->len > 8 ? 8 : ub_opts->len;
            for (size_t j = 0; j < camp->ub_opt_count; ++j) {
                const char* uk = (ub_opts->keys && ub_opts->keys[j]) ? ub_opts->keys[j] : "";
                snprintf(camp->ub_opt_keys[j], sizeof(camp->ub_opt_keys[j]), "%s", uk);
                const Ja2Json* ov = ub_opts->items ? ub_opts->items[j] : NULL;
                const char* sval = !ov ? "" : ((ov->type == JA2J_BOOL) ? (ov->bval ? "TRUE" : "FALSE") : (ov->sval ? ov->sval : ""));
                snprintf(camp->ub_opt_vals[j], sizeof(camp->ub_opt_vals[j]), "%s", sval);
            }
        }
    }

    for (size_t i = 0; i < cat->comp_count; ++i) {
        Ja2Component* comp = &cat->components[i];
        if (comp->archive_subpath[0] && !comp->target_dir[0]) {
            const Ja2CampaignMeta* camp = comp->campaign_id[0] ? ja2c_find_campaign(cat, comp->campaign_id) : NULL;
            if (camp && camp->mod_layer_count > 0 && camp->mod_layers[camp->mod_layer_count - 1][0]) {
                snprintf(comp->target_dir, sizeof(comp->target_dir), "%s", camp->mod_layers[camp->mod_layer_count - 1]);
            } else {
                char norm[256];
                snprintf(norm, sizeof(norm), "%s", comp->archive_subpath);
                for (char* p = norm; *p; ++p) if (*p == '\\') *p = '/';
                snprintf(comp->target_dir, sizeof(comp->target_dir), "%s", ja2c_basename(norm));
            }
        }
    }

    return true;
}

void ja2c_catalog_free(Ja2Catalog* cat) {
    if (!cat) return;
    if (cat->components) free(cat->components);
    if (cat->campaigns) free(cat->campaigns);
    if (cat->raw_campaigns_json) ja2_json_free(cat->raw_campaigns_json);
    memset(cat, 0, sizeof(*cat));
}

const Ja2Component* ja2c_find_component(const Ja2Catalog* cat, const char* id) {
    if (!cat || !id) return NULL;
    for (size_t i = 0; i < cat->comp_count; ++i) {
        if (strcmp(cat->components[i].id, id) == 0) return &cat->components[i];
    }
    return NULL;
}

const Ja2Component* ja2c_find_component_by_campaign(const Ja2Catalog* cat, const char* campaign_id) {
    if (!cat || !campaign_id) return NULL;
    for (size_t i = 0; i < cat->comp_count; ++i) {
        if (strcmp(cat->components[i].campaign_id, campaign_id) == 0) return &cat->components[i];
    }
    const Ja2CampaignMeta* camp = ja2c_find_campaign(cat, campaign_id);
    if (camp && camp->component_id[0]) {
        return ja2c_find_component(cat, camp->component_id);
    }
    return NULL;
}

const Ja2CampaignMeta* ja2c_find_campaign(const Ja2Catalog* cat, const char* id) {
    if (!cat || !id) return NULL;
    for (size_t i = 0; i < cat->camp_count; ++i) {
        if (strcmp(cat->campaigns[i].id, id) == 0) return &cat->campaigns[i];
    }
    return NULL;
}

typedef struct {
    Ja2HashSet* set;
} BaseHashCtx;

static bool base_hash_walk_cb(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* userdata) {
    (void)size;
    if (is_dir || is_symlink) return true;
    const char* bn = ja2c_basename(rel_path);
    if (strncmp(bn, "base-", 5) == 0 && strstr(bn, ".json") != NULL) {
        BaseHashCtx* ctx = (BaseHashCtx*)userdata;
        char err[128];
        Ja2Json* root = ja2_json_parse_file(full_path, err, sizeof(err));
        if (!root) return true;
        const Ja2Json* files = ja2_json_get(root, "files");
        if (files && files->type == JA2J_ARR) {
            for (size_t i = 0; i < files->len; ++i) {
                const char* sha = ja2_json_str(files->items[i], "sha256", "");
                if (strlen(sha) == 64) {
                    bool exists = false;
                    for (size_t j = 0; j < ctx->set->count; ++j) {
                        if (ja2c_strcasecmp(ctx->set->hashes[j], sha) == 0) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        void* tmp = realloc(ctx->set->hashes, (ctx->set->count + 1) * 65);
                        if (tmp) {
                            ctx->set->hashes = tmp;
                            memcpy(ctx->set->hashes[ctx->set->count], sha, 65);
                            ctx->set->count++;
                        }
                    }
                }
            }
        }
        ja2_json_free(root);
    }
    return true;
}

bool ja2c_load_base_hashes(const char* manifests_dir, Ja2HashSet* out_set) {
    memset(out_set, 0, sizeof(*out_set));
    BaseHashCtx ctx = { .set = out_set };
    return ja2c_walk_dir(manifests_dir, base_hash_walk_cb, &ctx);
}

void ja2c_free_hash_set(Ja2HashSet* set) {
    if (set && set->hashes) {
        free(set->hashes);
        set->hashes = NULL;
        set->count = 0;
    }
}

char* ja2c_format_credits(const Ja2Catalog* cat) {
    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    ja2c_sb_append(&sb, "Jagged Alliance 2 Native Port v" JA2N_VERSION " — Credits & Attribution\n\n");
    ja2c_sb_append(&sb, "Original Game / SFI-SCLA credit\n");
    ja2c_sb_append(&sb, "Sir-Tech Canada / Strategy First Inc. (SFI Source Code License Agreement, non-commercial)\n\n");
    ja2c_sb_append(&sb, "Core Engine & AI\n");
    ja2c_sb_append(&sb, "JA2 v1.13 Team & Bear's Pit Community\n");
    ja2c_sb_append(&sb, "sevenfm (Ja2_AI)\n");
    ja2c_sb_append(&sb, "travnik (Ja2_AI_travnik)\n");
    ja2c_sb_append(&sb, "smeagol & tais (AIMNAS Bigmaps)\n");
    ja2c_sb_append(&sb, "JA2 Native Port (goodoldgames.dev, Michael & contributors)\n\n");

    if (cat && cat->camp_count > 0) {
        ja2c_sb_append(&sb, "Campaigns & Verified Mods\n");
        for (size_t i = 0; i < cat->camp_count; ++i) {
            ja2c_sb_appendf(&sb, "%s (%s) — By: %s\n", cat->campaigns[i].name, cat->campaigns[i].id, cat->campaigns[i].authors);
        }
        ja2c_sb_append(&sb, "\n");
    }

    ja2c_sb_append(&sb, "Third-Party Libraries\n");
    ja2c_sb_append(&sb, "SDL2\n");
    ja2c_sb_append(&sb, "SDL_GameControllerDB contributors\n");

    if (!sb.data) {
        char* empty = malloc(1);
        if (empty) *empty = 0;
        return empty;
    }
    return sb.data;
}

static bool path_has_symlink_under(const char* root, const char* full_path) {
    if (!root || !root[0] || !full_path || !full_path[0] || ja2c_is_symlink(root)) return true;
    size_t root_len = strlen(root);
    while (root_len > 1 && (root[root_len - 1] == '/'
#ifdef _WIN32
                           || root[root_len - 1] == '\\'
#endif
                           )) --root_len;
    if (strncmp(root, full_path, root_len) != 0 ||
        (root[root_len - 1] != '/' && full_path[root_len] != '\0' &&
         full_path[root_len] != '/')) return true;

    char current[JA2C_MAX_PATH];
    if (root_len >= sizeof(current)) return true;
    memcpy(current, root, root_len);
    current[root_len] = '\0';
    const char* part = full_path + root_len;
    while (*part == '/') ++part;
    while (*part) {
        const char* end = strchr(part, '/');
        size_t part_len = end ? (size_t)(end - part) : strlen(part);
        size_t current_len = strlen(current);
        if (part_len == 0 || current_len + 1 + part_len >= sizeof(current)) return true;
        if (current[current_len - 1] != '/') current[current_len++] = '/';
        memcpy(current + current_len, part, part_len);
        current[current_len + part_len] = '\0';
        if (ja2c_is_symlink(current)) return true;
        if (!end) break;
        part = end + 1;
        while (*part == '/') ++part;
    }
    return false;
}

static bool is_regular_non_symlink(const char* path) {
    if (ja2c_is_symlink(path)) return false;
#ifdef _WIN32
    struct _stat st;
    return _stat(path, &st) == 0 && (st.st_mode & _S_IFMT) == _S_IFREG;
#else
    struct stat st;
    return stat(path, &st) == 0 && S_ISREG(st.st_mode);
#endif
}

typedef struct {
    char* rel_path;
    uint64_t size;
    char sha256[65];
} IovTableEntry;

typedef struct {
    IovTableEntry* entries;
    size_t count;
    size_t cap;
} IovTableEntries;

static bool iov_collect_table_entry(const char* rel_path, const char* full_path, bool is_dir,
                                    bool is_symlink, uint64_t size, void* userdata) {
    if (is_symlink) return false;
    if (is_dir || !is_regular_non_symlink(full_path)) return true;

    IovTableEntries* table = userdata;
    if (table->count == table->cap) {
        if (table->cap > SIZE_MAX / sizeof(*table->entries) / 2) return false;
        size_t cap = table->cap ? table->cap * 2 : 64;
        IovTableEntry* entries = realloc(table->entries, cap * sizeof(*entries));
        if (!entries) return false;
        table->entries = entries;
        table->cap = cap;
    }

    IovTableEntry* entry = &table->entries[table->count];
    if (!ja2c_sha256_file(full_path, entry->sha256)) return false;
    size_t path_len = strlen(rel_path) + 1;
    entry->rel_path = malloc(path_len);
    if (!entry->rel_path) return false;
    memcpy(entry->rel_path, rel_path, path_len);
    entry->size = size;
    ++table->count;
    return true;
}

static int iov_compare_table_entries(const void* lhs, const void* rhs) {
    const IovTableEntry* a = lhs;
    const IovTableEntry* b = rhs;
    return strcmp(a->rel_path, b->rel_path);
}

static bool iov_table_fingerprint(const char* root, char digest[65]) {
    char table_data[JA2C_MAX_PATH];
    bool found = ja2c_ci_find(root, "TableData", table_data, sizeof(table_data));
    if (found && ja2c_is_symlink(table_data)) return false;
    if (!found || !ja2c_is_dir(table_data)) {
        ja2c_sha256_bytes("no-tabledata", sizeof("no-tabledata") - 1, digest);
        return true;
    }

    IovTableEntries table = { 0 };
    bool ok = ja2c_walk_dir(table_data, iov_collect_table_entry, &table);
    if (ok) {
        if (table.count > 1)
            qsort(table.entries, table.count, sizeof(*table.entries), iov_compare_table_entries);
        ja2c_sha256_bytes("tabledata", sizeof("tabledata") - 1, digest);
        for (size_t i = 0; i < table.count; ++i) {
            const IovTableEntry* entry = &table.entries[i];
            /* Fixed-width digests and size followed by the relative path. */
            uint8_t input[64 + 64 + 8 + JA2C_MAX_PATH];
            memcpy(input, digest, 64);
            memcpy(input + 64, entry->sha256, 64);
            for (size_t j = 0; j < 8; ++j)
                input[128 + j] = (uint8_t)(entry->size >> (56 - 8 * j));
            size_t path_len = strlen(entry->rel_path);
            memcpy(input + 136, entry->rel_path, path_len);
            ja2c_sha256_bytes(input, 136 + path_len, digest);
        }
    }
    for (size_t i = 0; i < table.count; ++i) free(table.entries[i].rel_path);
    free(table.entries);
    return ok;
}

bool ja2c_iov_input_fingerprint(const char* game_dir, const char* stock_dir, const char* iov_src,
                                  const char* cjson, const char* base_dir,
                                  char fp[13]) {
    const char* roots[] = { stock_dir, iov_src };
    char digests[5 * 64 + 1];
    for (size_t i = 0; i < sizeof(roots) / sizeof(roots[0]); ++i) {
        if (path_has_symlink_under(game_dir, roots[i]) ||
            !iov_table_fingerprint(roots[i], digests + i * 64)) return false;
    }
    if (!is_regular_non_symlink(cjson) || !ja2c_sha256_file(cjson, digests + 2 * 64)) return false;
    ja2c_sha256_bytes(JA2C_IOV_REVISION, sizeof(JA2C_IOV_REVISION) - 1, digests + 3 * 64);
    if (base_dir) {
        if (path_has_symlink_under(game_dir, base_dir)) return false;
        if (!iov_table_fingerprint(base_dir, digests + 4 * 64)) return false;
    } else {
        ja2c_sha256_bytes("no-base", sizeof("no-base") - 1, digests + 4 * 64);
    }

    char hash[65];
    ja2c_sha256_bytes(digests, sizeof(digests) - 1, hash);
    memcpy(fp, hash, 12);
    fp[12] = '\0';
    return true;
}
