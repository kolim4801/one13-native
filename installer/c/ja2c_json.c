#include "ja2c_json.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char* p;
    char* err;
    size_t errsz;
} Parser;

static void set_err(Parser* ctx, const char* msg) {
    if (ctx->err && ctx->errsz > 0 && ctx->err[0] == '\0') {
        snprintf(ctx->err, ctx->errsz, "%s", msg);
    }
}

static void skip_ws(Parser* ctx) {
    while (*ctx->p == ' ' || *ctx->p == '\t' || *ctx->p == '\n' || *ctx->p == '\r') {
        ctx->p++;
    }
}

static Ja2Json* node_alloc(Ja2JsonType type) {
    Ja2Json* n = (Ja2Json*)calloc(1, sizeof(Ja2Json));
    if (n) {
        n->type = type;
    }
    return n;
}

static int append_item(Ja2Json* parent, char* key, Ja2Json* child) {
    if (!parent || !child) return 0;
    if (parent->len >= parent->cap) {
        size_t ncap = parent->cap ? parent->cap * 2 : 8;
        Ja2Json** nitems = (Ja2Json**)realloc(parent->items, ncap * sizeof(Ja2Json*));
        if (!nitems) return 0;
        parent->items = nitems;
        if (parent->type == JA2J_OBJ) {
            char** nkeys = (char**)realloc(parent->keys, ncap * sizeof(char*));
            if (!nkeys) return 0;
            parent->keys = nkeys;
        }
        parent->cap = ncap;
    }
    if (parent->type == JA2J_OBJ) {
        parent->keys[parent->len] = key;
    }
    parent->items[parent->len] = child;
    parent->len++;
    return 1;
}

static void append_buf(char** buf, size_t* len, size_t* cap, const char* bytes, size_t count) {
    if (*len + count + 1 > *cap) {
        size_t ncap = *cap ? *cap * 2 : 32;
        while (*len + count + 1 > ncap) ncap *= 2;
        char* nbuf = (char*)realloc(*buf, ncap);
        if (!nbuf) return;
        *buf = nbuf;
        *cap = ncap;
    }
    memcpy(*buf + *len, bytes, count);
    *len += count;
    (*buf)[*len] = '\0';
}

static void append_utf8(char** buf, size_t* len, size_t* cap, uint32_t cp) {
    char b[4];
    size_t n = 0;
    if (cp <= 0x7F) {
        b[0] = (char)cp;
        n = 1;
    } else if (cp <= 0x7FF) {
        b[0] = (char)(0xC0 | (cp >> 6));
        b[1] = (char)(0x80 | (cp & 0x3F));
        n = 2;
    } else if (cp <= 0xFFFF) {
        b[0] = (char)(0xE0 | (cp >> 12));
        b[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        b[2] = (char)(0x80 | (cp & 0x3F));
        n = 3;
    } else if (cp <= 0x10FFFF) {
        b[0] = (char)(0xF0 | (cp >> 18));
        b[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
        b[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
        b[3] = (char)(0x80 | (cp & 0x3F));
        n = 4;
    } else {
        b[0] = '?';
        n = 1;
    }
    append_buf(buf, len, cap, b, n);
}

static int parse_hex4(const char* p, uint32_t* out) {
    uint32_t val = 0;
    for (int i = 0; i < 4; i++) {
        char c = p[i];
        val <<= 4;
        if (c >= '0' && c <= '9') val |= (uint32_t)(c - '0');
        else if (c >= 'a' && c <= 'f') val |= (uint32_t)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') val |= (uint32_t)(c - 'A' + 10);
        else return 0;
    }
    *out = val;
    return 1;
}

static char* parse_raw_string(Parser* ctx) {
    if (*ctx->p != '"') {
        set_err(ctx, "Expected string opening quote");
        return NULL;
    }
    ctx->p++;
    size_t len = 0, cap = 0;
    char* buf = NULL;
    append_buf(&buf, &len, &cap, "", 0);

    while (*ctx->p) {
        char c = *ctx->p++;
        if (c == '"') {
            return buf;
        }
        if (c == '\\') {
            if (!*ctx->p) {
                set_err(ctx, "Unterminated string escape");
                free(buf);
                return NULL;
            }
            char esc = *ctx->p++;
            switch (esc) {
                case '"': append_buf(&buf, &len, &cap, "\"", 1); break;
                case '\\': append_buf(&buf, &len, &cap, "\\", 1); break;
                case '/': append_buf(&buf, &len, &cap, "/", 1); break;
                case 'b': append_buf(&buf, &len, &cap, "\b", 1); break;
                case 'f': append_buf(&buf, &len, &cap, "\f", 1); break;
                case 'n': append_buf(&buf, &len, &cap, "\n", 1); break;
                case 'r': append_buf(&buf, &len, &cap, "\r", 1); break;
                case 't': append_buf(&buf, &len, &cap, "\t", 1); break;
                case 'u': {
                    uint32_t u1 = 0;
                    if (!parse_hex4(ctx->p, &u1)) {
                        set_err(ctx, "Invalid unicode escape sequence");
                        free(buf);
                        return NULL;
                    }
                    ctx->p += 4;
                    if (u1 >= 0xD800 && u1 <= 0xDBFF) {
                        if (ctx->p[0] == '\\' && ctx->p[1] == 'u') {
                            uint32_t u2 = 0;
                            if (parse_hex4(ctx->p + 2, &u2) && u2 >= 0xDC00 && u2 <= 0xDFFF) {
                                ctx->p += 6;
                                uint32_t cp = 0x10000 + (((u1 & 0x3FF) << 10) | (u2 & 0x3FF));
                                append_utf8(&buf, &len, &cap, cp);
                                break;
                            }
                        }
                    }
                    append_utf8(&buf, &len, &cap, u1);
                    break;
                }
                default:
                    set_err(ctx, "Invalid escape character");
                    free(buf);
                    return NULL;
            }
        } else {
            append_buf(&buf, &len, &cap, &c, 1);
        }
    }
    set_err(ctx, "Unterminated string");
    free(buf);
    return NULL;
}

static Ja2Json* parse_value(Parser* ctx);

static Ja2Json* parse_array(Parser* ctx) {
    ctx->p++; // skip '['
    Ja2Json* arr = node_alloc(JA2J_ARR);
    if (!arr) return NULL;
    skip_ws(ctx);
    if (*ctx->p == ']') {
        ctx->p++;
        return arr;
    }
    while (*ctx->p) {
        Ja2Json* val = parse_value(ctx);
        if (!val) {
            ja2_json_free(arr);
            return NULL;
        }
        if (!append_item(arr, NULL, val)) {
            ja2_json_free(val);
            ja2_json_free(arr);
            return NULL;
        }
        skip_ws(ctx);
        if (*ctx->p == ']') {
            ctx->p++;
            return arr;
        }
        if (*ctx->p == ',') {
            ctx->p++;
            skip_ws(ctx);
        } else {
            set_err(ctx, "Expected ',' or ']' in array");
            ja2_json_free(arr);
            return NULL;
        }
    }
    set_err(ctx, "Unterminated array");
    ja2_json_free(arr);
    return NULL;
}

static Ja2Json* parse_object(Parser* ctx) {
    ctx->p++; // skip '{'
    Ja2Json* obj = node_alloc(JA2J_OBJ);
    if (!obj) return NULL;
    skip_ws(ctx);
    if (*ctx->p == '}') {
        ctx->p++;
        return obj;
    }
    while (*ctx->p) {
        if (*ctx->p != '"') {
            set_err(ctx, "Expected string key in object");
            ja2_json_free(obj);
            return NULL;
        }
        char* key = parse_raw_string(ctx);
        if (!key) {
            ja2_json_free(obj);
            return NULL;
        }
        skip_ws(ctx);
        if (*ctx->p != ':') {
            set_err(ctx, "Expected ':' after object key");
            free(key);
            ja2_json_free(obj);
            return NULL;
        }
        ctx->p++;
        skip_ws(ctx);
        Ja2Json* val = parse_value(ctx);
        if (!val) {
            free(key);
            ja2_json_free(obj);
            return NULL;
        }
        if (!append_item(obj, key, val)) {
            free(key);
            ja2_json_free(val);
            ja2_json_free(obj);
            return NULL;
        }
        skip_ws(ctx);
        if (*ctx->p == '}') {
            ctx->p++;
            return obj;
        }
        if (*ctx->p == ',') {
            ctx->p++;
            skip_ws(ctx);
        } else {
            set_err(ctx, "Expected ',' or '}' in object");
            ja2_json_free(obj);
            return NULL;
        }
    }
    set_err(ctx, "Unterminated object");
    ja2_json_free(obj);
    return NULL;
}

static Ja2Json* parse_value(Parser* ctx) {
    skip_ws(ctx);
    if (!*ctx->p) {
        set_err(ctx, "Unexpected end of input");
        return NULL;
    }
    if (*ctx->p == '{') return parse_object(ctx);
    if (*ctx->p == '[') return parse_array(ctx);
    if (*ctx->p == '"') {
        char* s = parse_raw_string(ctx);
        if (!s) return NULL;
        Ja2Json* node = node_alloc(JA2J_STR);
        if (node) node->sval = s;
        else free(s);
        return node;
    }
    if (strncmp(ctx->p, "true", 4) == 0) {
        ctx->p += 4;
        Ja2Json* node = node_alloc(JA2J_BOOL);
        if (node) node->bval = true;
        return node;
    }
    if (strncmp(ctx->p, "false", 5) == 0) {
        ctx->p += 5;
        Ja2Json* node = node_alloc(JA2J_BOOL);
        if (node) node->bval = false;
        return node;
    }
    if (strncmp(ctx->p, "null", 4) == 0) {
        ctx->p += 4;
        return node_alloc(JA2J_NULL);
    }
    if (*ctx->p == '-' || (*ctx->p >= '0' && *ctx->p <= '9')) {
        char* endp = NULL;
        double d = strtod(ctx->p, &endp);
        int64_t i = (int64_t)strtoll(ctx->p, NULL, 10);
        if (endp == ctx->p) {
            set_err(ctx, "Invalid number format");
            return NULL;
        }
        ctx->p = endp;
        Ja2Json* node = node_alloc(JA2J_NUM);
        if (node) {
            node->nval = d;
            node->ival = i;
        }
        return node;
    }
    set_err(ctx, "Unexpected token");
    return NULL;
}

void ja2_json_free(Ja2Json* v) {
    if (!v) return;
    if (v->keys) {
        for (size_t i = 0; i < v->len; i++) {
            free(v->keys[i]);
        }
        free(v->keys);
    }
    if (v->items) {
        for (size_t i = 0; i < v->len; i++) {
            ja2_json_free(v->items[i]);
        }
        free(v->items);
    }
    free(v->sval);
    free(v);
}

Ja2Json* ja2_json_parse(const char* text, char* err, size_t errsz) {
    if (err && errsz > 0) err[0] = '\0';
    if (!text) {
        if (err && errsz > 0) snprintf(err, errsz, "Null input string");
        return NULL;
    }
    Parser ctx = { text, err, errsz };
    Ja2Json* root = parse_value(&ctx);
    if (!root) return NULL;
    skip_ws(&ctx);
    if (*ctx.p != '\0') {
        set_err(&ctx, "Trailing non-whitespace characters");
        ja2_json_free(root);
        return NULL;
    }
    return root;
}

Ja2Json* ja2_json_parse_file(const char* path, char* err, size_t errsz) {
    size_t sz = 0;
    char* text = ja2c_read_file(path, &sz);
    if (!text) {
        if (err && errsz > 0) {
            snprintf(err, errsz, "Cannot read file: %s", path ? path : "");
        }
        return NULL;
    }
    Ja2Json* json = ja2_json_parse(text, err, errsz);
    free(text);
    return json;
}

const Ja2Json* ja2_json_get(const Ja2Json* obj, const char* key) {
    if (!obj || !key || obj->type != JA2J_OBJ || !obj->keys) return NULL;
    for (size_t i = 0; i < obj->len; i++) {
        if (obj->keys[i] && strcmp(obj->keys[i], key) == 0) {
            return obj->items[i];
        }
    }
    return NULL;
}

const char* ja2_json_str(const Ja2Json* obj, const char* key, const char* defval) {
    const Ja2Json* item = ja2_json_get(obj, key);
    if (item && item->type == JA2J_STR && item->sval) return item->sval;
    return defval;
}

bool ja2_json_bool(const Ja2Json* obj, const char* key, bool defval) {
    const Ja2Json* item = ja2_json_get(obj, key);
    if (item && item->type == JA2J_BOOL) return item->bval;
    return defval;
}

int64_t ja2_json_i64(const Ja2Json* obj, const char* key, int64_t defval) {
    const Ja2Json* item = ja2_json_get(obj, key);
    if (item && item->type == JA2J_NUM) return item->ival;
    return defval;
}

uint64_t ja2_json_u64(const Ja2Json* obj, const char* key, uint64_t defval) {
    const Ja2Json* item = ja2_json_get(obj, key);
    if (item && item->type == JA2J_NUM) return (uint64_t)item->ival;
    return defval;
}

void ja2_json_escape(Ja2StrBuf* sb, const char* s) {
    if (!sb) return;
    ja2c_sb_append_n(sb, "\"", 1);
    if (!s) {
        ja2c_sb_append_n(sb, "\"", 1);
        return;
    }
    const unsigned char* p = (const unsigned char*)s;
    while (*p) {
        unsigned char c = *p;
        if (c == '"') {
            ja2c_sb_append_n(sb, "\\\"", 2);
        } else if (c == '\\') {
            ja2c_sb_append_n(sb, "\\\\", 2);
        } else if (c == '\n') {
            ja2c_sb_append_n(sb, "\\n", 2);
        } else if (c == '\r') {
            ja2c_sb_append_n(sb, "\\r", 2);
        } else if (c == '\t') {
            ja2c_sb_append_n(sb, "\\t", 2);
        } else if (c == '\b') {
            ja2c_sb_append_n(sb, "\\b", 2);
        } else if (c == '\f') {
            ja2c_sb_append_n(sb, "\\f", 2);
        } else if (c < 0x20) {
            ja2c_sb_appendf(sb, "\\u%04x", (unsigned int)c);
        } else {
            ja2c_sb_append_n(sb, (const char*)p, 1);
        }
        p++;
    }
    ja2c_sb_append_n(sb, "\"", 1);
}
