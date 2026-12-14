#ifndef JA2C_JSON_H
#define JA2C_JSON_H

#include "ja2c_core.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    JA2J_NULL = 0,
    JA2J_BOOL,
    JA2J_NUM,
    JA2J_STR,
    JA2J_ARR,
    JA2J_OBJ
} Ja2JsonType;

typedef struct Ja2Json Ja2Json;

struct Ja2Json {
    Ja2JsonType type;
    bool bval;
    double nval;
    int64_t ival;
    uint64_t uval;
    bool is_neg;
    char* sval;
    char** keys;
    Ja2Json** items;
    size_t len, cap;
};

Ja2Json* ja2_json_parse(const char* text, char* err, size_t errsz);
Ja2Json* ja2_json_parse_with_comments(const char* text, char* err, size_t errsz);
Ja2Json* ja2_json_parse_file(const char* path, char* err, size_t errsz);
void ja2_json_free(Ja2Json* v);

const Ja2Json* ja2_json_get(const Ja2Json* obj, const char* key);
const char* ja2_json_str(const Ja2Json* obj, const char* key, const char* defval);
bool ja2_json_bool(const Ja2Json* obj, const char* key, bool defval);
int64_t ja2_json_i64(const Ja2Json* obj, const char* key, int64_t defval);
uint64_t ja2_json_u64(const Ja2Json* obj, const char* key, uint64_t defval);
void ja2_json_escape(Ja2StrBuf* sb, const char* s);

/* INI & preset API */
bool ja2c_ini_get(const char* ini_path, const char* section, const char* key, char* out, size_t cap);
bool ja2c_ini_set(const char* ini_path, const char* section, const char* key, const char* value);
bool ja2c_ini_set_entries(const char* ini_path, const char* section,
                         const char* const keys[], const char* const values[], size_t count);
bool ja2c_ini_set_entries_in_sections(const char* ini_path, const char* const sections[],
                                     const char* const keys[], const char* const values[], size_t count);
bool ja2c_ini_remove(const char* ini_path, const char* section, const char* key);

typedef struct {
    char rel_file[256];
    char section[128];
    char key[128];
    char value[512];
} Ja2PresetRule;

bool ja2c_ini_apply_preset(const char* game_dir, const char* preset_path, const Ja2PresetRule* extra_rules, size_t extra_count, bool update_mode, bool dry_run, int* changes_out);

#ifdef __cplusplus
}
#endif

#endif /* JA2C_JSON_H */
