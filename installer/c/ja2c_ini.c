#include "ja2c_json.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char* trim_trailing_comments_and_space(char* s) {
    return ja2c_trim_inplace(s);
}

bool ja2c_ini_get(const char* ini_path, const char* section, const char* key, char* out, size_t cap) {
    if (!ini_path || !key || !out || cap == 0) return false;
    out[0] = '\0';
    size_t len = 0;
    char* content = ja2c_read_file(ini_path, &len);
    if (!content) return false;

    const char* ptr = content;
    if (len >= 3 && (unsigned char)content[0] == 0xEF &&
        (unsigned char)content[1] == 0xBB && (unsigned char)content[2] == 0xBF) {
        ptr += 3;
    }

    const char* sec_target = section ? section : "";
    char current_sec[128] = "";
    bool found = false;

    while (*ptr) {
        const char* line_start = ptr;
        while (*ptr && *ptr != '\n' && *ptr != '\r') {
            ptr++;
        }
        const char* line_end = ptr;
        if (*ptr == '\r') ptr++;
        if (*ptr == '\n') ptr++;

        size_t line_len = (size_t)(line_end - line_start);
        char* temp_line = malloc(line_len + 1);
        if (!temp_line) continue;
        memcpy(temp_line, line_start, line_len);
        temp_line[line_len] = '\0';

        char* trimmed = ja2c_trim_inplace(temp_line);
        if (trimmed[0] == '\0' || trimmed[0] == ';' || trimmed[0] == '#') {
            free(temp_line);
            continue;
        }

        if (trimmed[0] == '[') {
            char* end_b = strchr(trimmed, ']');
            if (end_b) {
                *end_b = '\0';
                char* sec_name = ja2c_trim_inplace(trimmed + 1);
                snprintf(current_sec, sizeof(current_sec), "%s", sec_name);
            }
            free(temp_line);
            continue;
        }

        bool match_sec = false;
        if (sec_target[0] == '\0') {
            match_sec = (current_sec[0] == '\0');
        } else {
            match_sec = (ja2c_strcasecmp(current_sec, sec_target) == 0);
        }

        if (match_sec) {
            char* eq = strchr(trimmed, '=');
            if (eq) {
                *eq = '\0';
                char* k = ja2c_trim_inplace(trimmed);
                if (ja2c_strcasecmp(k, key) == 0) {
                    char* v = trim_trailing_comments_and_space(eq + 1);
                    snprintf(out, cap, "%s", v);
                    found = true;
                }
            }
        }
        free(temp_line);
    }

    free(content);
    return found;
}

static char* ini_set_value(const char* content, size_t* len, const char* sec_name, const char* key, const char* value) {
    Ja2StrBuf sb;
    ja2c_sb_init(&sb);

    const char* ptr = content ? content : "";
    if (content && *len >= 3 && (unsigned char)content[0] == 0xEF &&
        (unsigned char)content[1] == 0xBB && (unsigned char)content[2] == 0xBF) {
        ptr += 3;
        ja2c_sb_append(&sb, "\xEF\xBB\xBF");
    }

    bool sectionless = (sec_name[0] == '\0');
    bool in_target_sec = sectionless;
    bool sec_found = sectionless;
    bool key_replaced = false;
    char current_sec[128] = "";
    const char* eol = "\n";
    if (content && strstr(content, "\r\n")) eol = "\r\n";

    while (*ptr) {
        const char* line_start = ptr;
        while (*ptr && *ptr != '\n' && *ptr != '\r') {
            ptr++;
        }
        const char* line_end = ptr;

        const char* line_eol = "";
        if (*ptr == '\r' && ptr[1] == '\n') { line_eol = "\r\n"; ptr += 2; }
        else if (*ptr == '\n') { line_eol = "\n"; ptr++; }
        else if (*ptr == '\r') { line_eol = "\r"; ptr++; }

        size_t line_len = (size_t)(line_end - line_start);
        char* temp_line = malloc(line_len + 1);
        if (temp_line) {
            memcpy(temp_line, line_start, line_len);
            temp_line[line_len] = '\0';
        }

        char* trimmed = temp_line ? ja2c_trim_inplace(temp_line) : NULL;

        if (trimmed && trimmed[0] == '[') {
            char* end_b = strchr(trimmed, ']');
            if (end_b) {
                if (in_target_sec && !key_replaced) {
                    ja2c_sb_append(&sb, key);
                    ja2c_sb_append(&sb, " = ");
                    ja2c_sb_append(&sb, value);
                    ja2c_sb_append(&sb, eol);
                    key_replaced = true;
                }
                *end_b = '\0';
                char* parsed_sec = ja2c_trim_inplace(trimmed + 1);
                snprintf(current_sec, sizeof(current_sec), "%s", parsed_sec);
                if (sectionless) {
                    in_target_sec = false;
                } else if (ja2c_strcasecmp(current_sec, sec_name) == 0) {
                    in_target_sec = true;
                    sec_found = true;
                } else {
                    in_target_sec = false;
                }
            }
        } else if (in_target_sec && trimmed && trimmed[0] != ';' && trimmed[0] != '#') {
            char* eq = strchr(trimmed, '=');
            if (eq) {
                *eq = '\0';
                char* k = ja2c_trim_inplace(trimmed);
                if (ja2c_strcasecmp(k, key) == 0) {
                    if (!key_replaced) {
                        ja2c_sb_append(&sb, key);
                        ja2c_sb_append(&sb, " = ");
                        ja2c_sb_append(&sb, value);
                        ja2c_sb_append(&sb, line_eol[0] ? line_eol : eol);
                        key_replaced = true;
                    }
                    free(temp_line);
                    continue;
                }
            }
        }

        ja2c_sb_append_n(&sb, line_start, line_len);
        ja2c_sb_append(&sb, line_eol);
        free(temp_line);
    }

    if (!sec_found) {
        if (sb.len > 0 && sb.data[sb.len - 1] != '\n') ja2c_sb_append(&sb, eol);
        ja2c_sb_append(&sb, "[");
        ja2c_sb_append(&sb, sec_name);
        ja2c_sb_append(&sb, "]");
        ja2c_sb_append(&sb, eol);
        ja2c_sb_append(&sb, key);
        ja2c_sb_append(&sb, " = ");
        ja2c_sb_append(&sb, value);
        ja2c_sb_append(&sb, eol);
    } else if (!key_replaced) {
        if (sb.len > 0 && sb.data[sb.len - 1] != '\n') ja2c_sb_append(&sb, eol);
        ja2c_sb_append(&sb, key);
        ja2c_sb_append(&sb, " = ");
        ja2c_sb_append(&sb, value);
        ja2c_sb_append(&sb, eol);
    }

    *len = sb.len;
    return sb.data;
}

static bool ini_set_entries(const char* ini_path, const char* section, const char* const sections[],
                            const char* const keys[], const char* const values[], size_t count) {
    if (!ini_path || !count) return false;
    size_t len = 0;
    char* content = ja2c_read_file(ini_path, &len);
    if (!content && ja2c_file_exists(ini_path)) return false;
    for (size_t i = 0; i < count; ++i) {
        const char* target = sections ? sections[i] : section;
        char* updated = keys[i] && values[i] ? ini_set_value(content, &len, target ? target : "", keys[i], values[i]) : NULL;
        free(content);
        if (!updated) return false;
        content = updated;
    }
    bool ok = ja2c_write_file_atomic(ini_path, content, len);
    free(content);
    return ok;
}

bool ja2c_ini_set_entries(const char* ini_path, const char* section,
                         const char* const keys[], const char* const values[], size_t count) {
    return ini_set_entries(ini_path, section, NULL, keys, values, count);
}

bool ja2c_ini_set_entries_in_sections(const char* ini_path, const char* const sections[],
                                     const char* const keys[], const char* const values[], size_t count) {
    return ini_set_entries(ini_path, NULL, sections, keys, values, count);
}

bool ja2c_ini_set(const char* ini_path, const char* section, const char* key, const char* value) {
    return ja2c_ini_set_entries(ini_path, section, &key, &value, 1);
}

bool ja2c_ini_remove(const char* ini_path, const char* section, const char* key) {
    if (!ini_path || !key) return false;
    const char* sec_name = section ? section : "";
    size_t orig_len = 0;
    char* content = ja2c_read_file(ini_path, &orig_len);
    if (!content) return false;

    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    const char* ptr = content;

    if (orig_len >= 3 && (unsigned char)content[0] == 0xEF &&
        (unsigned char)content[1] == 0xBB && (unsigned char)content[2] == 0xBF) {
        ptr += 3;
        ja2c_sb_append(&sb, "\xEF\xBB\xBF");
    }

    bool sectionless = (sec_name[0] == '\0');
    bool in_target_sec = sectionless;
    bool modified = false;
    char current_sec[128] = "";

    while (*ptr) {
        const char* line_start = ptr;
        while (*ptr && *ptr != '\n' && *ptr != '\r') {
            ptr++;
        }
        const char* line_end = ptr;

        const char* line_eol = "";
        if (*ptr == '\r' && ptr[1] == '\n') { line_eol = "\r\n"; ptr += 2; }
        else if (*ptr == '\n') { line_eol = "\n"; ptr++; }
        else if (*ptr == '\r') { line_eol = "\r"; ptr++; }

        size_t line_len = (size_t)(line_end - line_start);
        char* temp_line = malloc(line_len + 1);
        if (temp_line) {
            memcpy(temp_line, line_start, line_len);
            temp_line[line_len] = '\0';
        }

        char* trimmed = temp_line ? ja2c_trim_inplace(temp_line) : NULL;

        if (trimmed && trimmed[0] == '[') {
            char* end_b = strchr(trimmed, ']');
            if (end_b) {
                *end_b = '\0';
                char* parsed_sec = ja2c_trim_inplace(trimmed + 1);
                snprintf(current_sec, sizeof(current_sec), "%s", parsed_sec);
                if (sectionless) {
                    in_target_sec = false;
                } else {
                    in_target_sec = (ja2c_strcasecmp(current_sec, sec_name) == 0);
                }
            }
        } else if (in_target_sec && trimmed && trimmed[0] != ';' && trimmed[0] != '#') {
            char* eq = strchr(trimmed, '=');
            if (eq) {
                *eq = '\0';
                char* k = ja2c_trim_inplace(trimmed);
                if (ja2c_strcasecmp(k, key) == 0) {
                    modified = true;
                    free(temp_line);
                    continue;
                }
            }
        }

        ja2c_sb_append_n(&sb, line_start, line_len);
        ja2c_sb_append(&sb, line_eol);
        free(temp_line);
    }

    bool ok = true;
    if (modified) {
        ok = ja2c_write_file_atomic(ini_path, sb.data ? sb.data : "", sb.len);
    }
    ja2c_sb_free(&sb);
    free(content);
    return ok;
}

typedef struct {
    char key[600];
    char val[512];
} StateEntry;

bool ja2c_ini_apply_preset(const char* game_dir, const char* preset_path, const Ja2PresetRule* extra_rules, size_t extra_count, bool update_mode, bool dry_run, int* changes_out) {
    if (changes_out) *changes_out = 0;
    if (!game_dir) return false;

    size_t rule_cap = 32;
    size_t rule_count = 0;
    Ja2PresetRule* rules = malloc(rule_cap * sizeof(Ja2PresetRule));
    if (!rules) return false;

    if (preset_path && preset_path[0]) {
        size_t p_len = 0;
        char* p_text = ja2c_read_file(preset_path, &p_len);
        if (p_text) {
            const char* ptr = p_text;
            if (p_len >= 3 && (unsigned char)p_text[0] == 0xEF &&
                (unsigned char)p_text[1] == 0xBB && (unsigned char)p_text[2] == 0xBF) {
                ptr += 3;
            }

            while (*ptr) {
                const char* line_start = ptr;
                while (*ptr && *ptr != '\n' && *ptr != '\r') {
                    ptr++;
                }
                const char* line_end = ptr;
                if (*ptr == '\r') ptr++;
                if (*ptr == '\n') ptr++;

                size_t line_len = (size_t)(line_end - line_start);
                char* temp_line = malloc(line_len + 1);
                if (!temp_line) continue;
                memcpy(temp_line, line_start, line_len);
                temp_line[line_len] = '\0';

                char* trimmed = ja2c_trim_inplace(temp_line);
                if (trimmed[0] == '\0' || trimmed[0] == '#' || trimmed[0] == ';') {
                    free(temp_line);
                    continue;
                }

                char* b_open = strchr(trimmed, '[');
                char* b_close = b_open ? strchr(b_open, ']') : NULL;
                char* eq = b_close ? strchr(b_close, '=') : NULL;

                if (b_open && b_close && eq && b_open < b_close && b_close < eq) {
                    *b_open = '\0';
                    *b_close = '\0';
                    *eq = '\0';

                    char* rel = ja2c_trim_inplace(trimmed);
                    char* sec = ja2c_trim_inplace(b_open + 1);
                    char* k = ja2c_trim_inplace(b_close + 1);
                    char* v = ja2c_trim_inplace(eq + 1);

                    if (rule_count == rule_cap) {
                        size_t new_cap = rule_cap * 2;
                        Ja2PresetRule* new_rules = realloc(rules, new_cap * sizeof(Ja2PresetRule));
                        if (!new_rules) {
                            free(temp_line);
                            free(p_text);
                            free(rules);
                            return false;
                        }
                        rules = new_rules;
                        rule_cap = new_cap;
                    }

                    snprintf(rules[rule_count].rel_file, sizeof(rules[rule_count].rel_file), "%s", rel);
                    snprintf(rules[rule_count].section, sizeof(rules[rule_count].section), "%s", sec);
                    snprintf(rules[rule_count].key, sizeof(rules[rule_count].key), "%s", k);
                    snprintf(rules[rule_count].value, sizeof(rules[rule_count].value), "%s", v);
                    rule_count++;
                }
                free(temp_line);
            }
            free(p_text);
        }
    }

    if (extra_rules) {
        for (size_t i = 0; i < extra_count; i++) {
            if (rule_count == rule_cap) {
                size_t new_cap = rule_cap * 2;
                Ja2PresetRule* new_rules = realloc(rules, new_cap * sizeof(Ja2PresetRule));
                if (!new_rules) {
                    free(rules);
                    return false;
                }
                rules = new_rules;
                rule_cap = new_cap;
            }
            rules[rule_count++] = extra_rules[i];
        }
    }

    char state_path[JA2C_MAX_PATH];
    ja2c_path_join(state_path, sizeof(state_path), game_dir, ".preset-applied.json");
    char jerr[128] = "";
    Ja2Json* state_json = ja2_json_parse_file(state_path, jerr, sizeof(jerr));

    StateEntry* new_state = calloc(rule_count ? rule_count : 1, sizeof(StateEntry));
    if (!new_state) {
        if (state_json) ja2_json_free(state_json);
        free(rules);
        return false;
    }
    size_t state_count = 0;

    bool success = true;

    for (size_t i = 0; i < rule_count; i++) {
        char c_key[600];
        snprintf(c_key, sizeof(c_key), "%.255s|%.127s|%.127s", rules[i].rel_file, rules[i].section, rules[i].key);

        char target_path[JA2C_MAX_PATH];
        ja2c_ci_dst(game_dir, rules[i].rel_file, target_path, sizeof(target_path));

        char cur_val[512] = "";
        bool cur_exists = ja2c_ini_get(target_path, rules[i].section, rules[i].key, cur_val, sizeof(cur_val));

        const char* prev_val = state_json ? ja2_json_str(state_json, c_key, NULL) : NULL;

        const char* final_val = rules[i].value;
        bool resolution_setting = ja2c_strcasecmp(rules[i].rel_file, "Ja2.ini") == 0 &&
            ja2c_strcasecmp(rules[i].section, "Ja2 Settings") == 0 &&
            (ja2c_strcasecmp(rules[i].key, "SCREEN_RESOLUTION") == 0 ||
             ja2c_strcasecmp(rules[i].key, "CUSTOM_SCREEN_RESOLUTION_X") == 0 ||
             ja2c_strcasecmp(rules[i].key, "CUSTOM_SCREEN_RESOLUTION_Y") == 0);
        bool display_setting = ja2c_strcasecmp(rules[i].rel_file, "Ja2.ini") == 0 &&
            ja2c_strcasecmp(rules[i].section, "Native") == 0 &&
            (ja2c_strcasecmp(rules[i].key, "filter") == 0 ||
             ja2c_strcasecmp(rules[i].key, "integer_scale") == 0 ||
             ja2c_strcasecmp(rules[i].key, "xbr_lv2_noblend") == 0 ||
             ja2c_strcasecmp(rules[i].key, "crt") == 0 ||
             ja2c_strcasecmp(rules[i].key, "crt_scanlines") == 0 ||
             ja2c_strcasecmp(rules[i].key, "arcade_curve") == 0);
        /* Missing screen effects in an older profile can carry legacy meaning. */
        if (update_mode && display_setting && !cur_exists) continue;
        if (update_mode && cur_exists && (resolution_setting || display_setting)) {
            final_val = cur_val;
        } else if (update_mode && prev_val && cur_exists && strcmp(cur_val, prev_val) != 0) {
            final_val = prev_val;
        } else if (!cur_exists || strcmp(cur_val, rules[i].value) != 0) {
            if (changes_out) (*changes_out)++;
            if (!dry_run) {
                if (!ja2c_ini_set(target_path, rules[i].section, rules[i].key, rules[i].value)) {
                    success = false;
                }
            }
            final_val = rules[i].value;
        }

        snprintf(new_state[state_count].key, sizeof(new_state[state_count].key), "%s", c_key);
        snprintf(new_state[state_count].val, sizeof(new_state[state_count].val), "%s", final_val);
        state_count++;
    }

    if (state_json) ja2_json_free(state_json);

    if (success && !dry_run) {
        Ja2StrBuf sb;
        ja2c_sb_init(&sb);
        ja2c_sb_append(&sb, "{\n");
        for (size_t i = 0; i < state_count; i++) {
            ja2c_sb_append(&sb, "  ");
            ja2_json_escape(&sb, new_state[i].key);
            ja2c_sb_append(&sb, ": ");
            ja2_json_escape(&sb, new_state[i].val);
            ja2c_sb_append(&sb, (i + 1 < state_count) ? ",\n" : "\n");
        }
        ja2c_sb_append(&sb, "}\n");
        if (!ja2c_write_file_atomic(state_path, sb.data ? sb.data : "", sb.len)) {
            success = false;
        }
        ja2c_sb_free(&sb);
    }

    free(new_state);
    free(rules);
    return success;
}
