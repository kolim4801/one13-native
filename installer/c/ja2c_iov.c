/* IoV arsenal import shared by setup and campaign preparation. */
#include "ja2c_iov.h"
#include "ja2c_json.h"
#include <expat.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
enum { ITEM, WEAPON, MAG, CAL, AMMO, ATT, ARMOUR, EXPLOSIVE, TABLES };
enum { GUNS = 1, MAGS, ATTACHMENTS, ARMOURS, EXPLOSIVES };
enum { LIMIT = 16000, SAMPLES = 5000, CHOICES = 120, LEVELS = 11 };
static const char *files[] = {"Items",     "Weapons",     "Magazines", "AmmoStrings",
                              "AmmoTypes", "Attachments", "Armours",   "Explosives"};
static const char *tags[] = {"ITEM",     "WEAPON",     "MAGAZINE", "AMMO",
                             "AMMOTYPE", "ATTACHMENT", "ARMOUR",   "EXPLOSIVE"};
#define EACH(n, r) for (Node *n = (r)->child; n; n = n->next)
#define SAME(a, b) (strcmp((a), (b)) == 0)
#define LENGTH(a) (sizeof(a) / sizeof((a)[0]))
typedef struct Node {
    const char *tag, *text;
    struct Node *child, *last, *next;
} Node;
typedef struct {
    Node *root, *id[LIMIT];
    int high;
} Table;
typedef struct {
    const char *name[SAMPLES];
    int map[SAMPLES], count, fallback;
} Sounds;
typedef struct Block {
    struct Block *prev;
    size_t left;
    unsigned char *cursor;
} Block;
typedef struct {
    char *s;
    size_t len, cap;
} Buffer;
typedef struct {
    const char *stock, *iov, *base, *pool, *drops;
    jmp_buf error;
    Block *blocks;
    size_t allocated;
    Ja2Json *catalog;
    XML_Parser parser;
    char *input;
    Node *stack[32], *root;
    int depth;
    Buffer xml, report, warnings;
    Table dst[TABLES], src[TABLES];
    int first, next, category[LIMIT], counts[6], remap[LIMIT], cal[LIMIT], ammo[LIMIT];
    unsigned themes[LIMIT];
    bool excluded[LIMIT], placeholder[LIMIT], valid[LIMIT];
    const char *names[LIMIT], *source_names[LIMIT];
    int fallbacks, duplicates, transforms, placeholders;
    Sounds sound[2];
} Merge;
static _Noreturn void fail(Merge *m, const char *msg) {
    fprintf(stderr, "IoV import failed: %s\n", msg);
    longjmp(m->error, 1);
}
/* All transient allocations belong to one import, including parser callbacks. */
static void *alloc_bytes(Merge *m, size_t n) {
    const size_t page = 256 * 1024;
    if (n > 512 * 1024 * 1024)
        fail(m, "oversized record");
    n = (n + 7) & ~(size_t)7;
    Block *b = m->blocks;
    if (!b || b->left < n) {
        size_t size = n > page ? n : page;
        if ((m->allocated += size) > 768 * 1024 * 1024)
            fail(m, "memory limit");
        b = calloc(1, sizeof *b + size);
        if (!b)
            fail(m, "out of memory");
        b->left = size;
        b->cursor = (unsigned char *)(b + 1);
        b->prev = m->blocks;
        m->blocks = b;
    }
    void *p = b->cursor;
    b->cursor += n;
    b->left -= n;
    return p;
}
static char *format(Merge *m, const char *pattern, va_list args) {
    va_list copy;
    va_copy(copy, args);
    int n = vsnprintf(NULL, 0, pattern, copy);
    va_end(copy);
    if (n < 0)
        fail(m, "format error");
    char *s = alloc_bytes(m, (size_t)n + 1);
    vsnprintf(s, (size_t)n + 1, pattern, args);
    return s;
}
static JA2C_PRINTF_ATTR(2, 3) char *fmt(Merge *m, const char *pattern, ...) {
    va_list a;
    va_start(a, pattern);
    char *s = format(m, pattern, a);
    va_end(a);
    return s;
}
static void append(Merge *m, Buffer *b, const void *p, size_t n) {
    if (b->len + n >= b->cap) {
        b->cap = 2 * (b->len + n + 64);
        char *s = alloc_bytes(m, b->cap);
        if (b->len)
            memcpy(s, b->s, b->len);
        b->s = s;
    }
    if (n)
        memcpy(b->s + b->len, p, n);
    b->len += n;
    b->s[b->len] = 0;
}
static void add(Merge *m, Buffer *b, const char *s) { append(m, b, s, strlen(s)); }
static void quote(Merge *m, Buffer *b, const char *s) {
    add(m, b, "\"");
    for (; *s; s++) {
        if (*s == '"' || *s == '\\')
            add(m, b, "\\");
        if ((unsigned char)*s < 32)
            add(m, b, fmt(m, "\\u%04x", (unsigned char)*s));
        else
            append(m, b, s, 1);
    }
    add(m, b, "\"");
}
static JA2C_PRINTF_ATTR(2, 3) void warn_import(Merge *m, const char *pattern, ...) {
    va_list args;
    va_start(args, pattern);
    char *s = format(m, pattern, args);
    va_end(args);
    if (m->warnings.len)
        add(m, &m->warnings, ",");
    quote(m, &m->warnings, s);
}
static int clamp(int x, int a, int b) { return x < a ? a : x > b ? b : x; }
static bool valid(int i) { return i >= 0 && i < LIMIT; }
static Node *node(Merge *m, const char *tag) {
    Node *n = alloc_bytes(m, sizeof *n);
    n->tag = tag;
    n->text = "";
    return n;
}
static Node *push(Node *r, Node *n) {
    if (r->last)
        r->last->next = n;
    else
        r->child = n;
    r->last = n;
    return n;
}
static Node *clone_node(Merge *m, Node *r) {
    Node *n = node(m, r->tag);
    n->text = r->text;
    EACH(c, r) push(n, clone_node(m, c));
    return n;
}
static Node *child(Node *r, const char *tag) {
    if (r) {
        EACH(c, r) if (SAME(c->tag, tag)) return c;
    }
    return NULL;
}
static void remove_tag(Node *r, const char *tag) {
    Node *p = NULL;
    EACH(c, r) {
        if (SAME(c->tag, tag)) {
            if (p)
                p->next = c->next;
            else
                r->child = c->next;
        } else
            p = c;
    }
    r->last = p;
}
static const char *get(Node *r, const char *tag) {
    Node *c = child(r, tag);
    return c ? c->text : "";
}
static int number(const char *s, int fallback) {
    while (isspace((unsigned char)*s))
        s++;
    char *end;
    long v = strtol(s, &end, !ja2c_strncasecmp(s, "0x", 2) ? 16 : 10);
    if (end == s || v < INT_MIN || v > INT_MAX)
        return fallback;
    while (isspace((unsigned char)*end))
        end++;
    return *end ? fallback : (int)v;
}
static int readnum(Node *r, const char *tag, int d) { return number(get(r, tag), d); }
static int num(Node *r, const char *tag) { return readnum(r, tag, 0); }
static void set(Merge *m, Node *r, const char *tag, const char *v) {
    Node *c = child(r, tag);
    if (!c)
        c = push(r, node(m, tag));
    c->text = v;
}
static void put(Merge *m, Node *r, const char *tag, int v) { set(m, r, tag, fmt(m, "%d", v)); }
static char *trim(Merge *m, const char *s) { return ja2c_trim_inplace(fmt(m, "%s", s)); }

static const char *find_file(Merge *m, const char *root, const char *rel) {
    if (!root || !*rel)
        return NULL;
    char *s = fmt(m, "%s", rel);
    ja2c_normalize_slashes(s);
    const char *p = root;
    while (*s) {
        char *sep = strchr(s, '/');
        if (sep)
            *sep = 0;
        if (!*s || SAME(s, "..") || SAME(s, ".") || strchr(s, ':') ||
            strlen(p) + strlen(s) + 2 > JA2C_MAX_PATH)
            fail(m, "unsafe asset path");
        char path[JA2C_MAX_PATH];
        ja2c_path_join(path, sizeof path, p, s);
        if (!ja2c_file_exists(path) && !ja2c_ci_find(p, s, path, sizeof path))
            return NULL;
        if (ja2c_is_symlink(path))
            return NULL;
        p = fmt(m, "%s", path);
        if (!sep)
            break;
        s = sep + 1;
    }
    return p;
}
static const char *stock_file(Merge *m, const char *rel) {
    const char *p = find_file(m, m->stock, rel);
    return p ? p : find_file(m, m->base, rel);
}
static void write_data(Merge *m, const char *path, const void *data, size_t size) {
    if (strlen(path) >= JA2C_MAX_PATH || !ja2c_write_file_atomic(path, data, size))
        fail(m, path);
}
static void copy_asset(Merge *m, const char *src, const char *rel) {
    char *dst = fmt(m, "%s/%s", m->pool, rel);
    ja2c_normalize_slashes(dst);
    if (strlen(dst) >= JA2C_MAX_PATH || !ja2c_copy_file_atomic(src, dst))
        fail(m, dst);
}
static void XMLCALL start_tag(void *ctx, const char *tag, const char **attrs) {
    Merge *m = ctx;
    if (m->depth >= 32 || attrs[0])
        fail(m, "unsupported nested or attributed XML");
    Node *n = node(m, fmt(m, "%s", tag));
    if (m->depth)
        push(m->stack[m->depth - 1], n);
    else
        m->root = n;
    m->stack[m->depth++] = n;
}
static void XMLCALL end_tag(void *ctx, const char *tag) {
    Merge *m = ctx;
    (void)tag;
    m->depth--;
}
static void XMLCALL content(void *ctx, const char *s, int len) {
    Merge *m = ctx;
    if (!m->depth)
        return;
    Node *n = m->stack[m->depth - 1];
    if (n->child || m->depth == 1)
        return;
    n->text = fmt(m, "%s%.*s", n->text, len, s);
}
static void XMLCALL reject_dtd(void *ctx, const char *name, const char *sys, const char *pub, int subset) {
    (void)name;
    (void)sys;
    (void)pub;
    (void)subset;
    fail(ctx, "DTD not supported");
}
static Node *parse(Merge *m, const char *path, const char *def) {
    if (!path)
        return node(m, def);
    size_t size;
    if (ja2c_file_size(path) > 64 * 1024 * 1024)
        fail(m, path);
    m->input = ja2c_read_file(path, &size);
    m->parser = XML_ParserCreate(NULL);
    if (!m->parser || !m->input || size > INT_MAX)
        fail(m, path);
    XML_SetUserData(m->parser, m);
    XML_SetElementHandler(m->parser, start_tag, end_tag);
    XML_SetCharacterDataHandler(m->parser, content);
    XML_SetStartDoctypeDeclHandler(m->parser, reject_dtd);
    if (!XML_Parse(m->parser, m->input, (int)size, 1))
        fail(m, path);
    XML_ParserFree(m->parser);
    m->parser = NULL;
    free(m->input);
    m->input = NULL;
    return m->root;
}
static void escape(Merge *m, const char *s) {
    for (; *s; s++) {
        if (*s == '&')
            add(m, &m->xml, "&amp;");
        else if (*s == '<')
            add(m, &m->xml, "&lt;");
        else if (*s == '>')
            add(m, &m->xml, "&gt;");
        else
            append(m, &m->xml, s, 1);
    }
}
static void emit(Merge *m, Node *n, int depth) {
    Buffer *b = &m->xml;
    if (!*n->tag)
        return;
    for (int i = 0; i < depth; i++)
        add(m, b, "  ");
    add(m, b, "<");
    add(m, b, n->tag);
    if (!n->child && !*n->text) {
        add(m, b, " />\n");
        return;
    }
    if (n->child) {
        add(m, b, ">\n");
        EACH(c, n) emit(m, c, depth + 1);
        for (int i = 0; i < depth; i++)
            add(m, b, "  ");
    } else {
        add(m, b, ">");
        escape(m, n->text);
    }
    add(m, b, "</");
    add(m, b, n->tag);
    add(m, b, ">\n");
}
static void xml_start(Merge *m) {
    m->xml.len = 0;
    add(m, &m->xml, "<?xml version='1.0' encoding='utf-8'?>\n");
}
static void save(Merge *m, const char *rel, Node *r) {
    xml_start(m);
    emit(m, r, 0);
    write_data(m, fmt(m, "%s/%s", m->pool, rel), m->xml.s, m->xml.len);
}
static char *table_path(Merge *m, int k) { return fmt(m, "TableData/Items/%s.xml", files[k]); }
static void load_tables(Merge *m) {
    for (int side = 0; side < 2; side++)
        for (int k = 0; k < TABLES; k++) {
            Table *t = side ? &m->src[k] : &m->dst[k];
            const char *p = find_file(m, side ? m->iov : m->stock, table_path(m, k));
            if (!p)
                fail(m, files[k]);
            t->root = parse(m, p, "");
            if (!SAME(t->root->tag, fmt(m, "%sLIST", tags[k])))
                fail(m, p);
            t->high = -1;
            int pos = 0;
            EACH(n, t->root) {
                if (!SAME(n->tag, tags[k]))
                    continue;
                int i = k == CAL && !side ? pos : readnum(n, "uiIndex", k == CAL ? pos : -1);
                pos++;
                if (!valid(i))
                    continue;
                t->id[i] = n;
                if (i > t->high)
                    t->high = i;
            }
        }
}

#include "ja2c_iov_themes.inc"
static bool wordchar(char c) { return isalnum((unsigned char)c) || c == '_'; }
static bool starts_word(const char *s, const char *w) {
    return !strncmp(s, w, strlen(w)) && !wordchar(s[strlen(w)]);
}
static const char *canonical(Merge *m, const char *raw, bool model) {
    char *s = fmt(m, "%s", raw);
    for (char *p = s; *p; p++)
        *p = (char)tolower((unsigned char)*p);
    static const char *skip[] = {"unfolded", "folded", "foldstock", "folding", "extended",
                                 "stock",    "camo",   "tan",       "od",      "blk",
                                 "fde",      "black",  "olive",     "desert",  "silenced"};
    static const char *brands[] = {"fn",        "hk",      "h k",     "colt",      "cz",
                                   "sig sauer", "sig",     "steyr",   "remington", "ruger",
                                   "s w",       "barrett", "benelli", "mossberg",  "izhmash"};
    static const char *shorts[] = {"glock", "g", "spas", "p", "cz", "beretta", "ak", "mp"};
    char *out = alloc_bytes(m, strlen(s) + 1);
    size_t n = 0;
    for (char *p = s; *p;) {
        if (*p == '(') {
            char *end = strchr(p, ')');
            if (end) {
                char *mode = trim(m, fmt(m, "%.*s", (int)(end - p - 1), p + 1));
                if (SAME(mode, "auto") || SAME(mode, "burst") || SAME(mode, "<") || SAME(mode, ">") ||
                    SAME(mode, "high rpm")) {
                    p = end + 1;
                    continue;
                }
            }
        }
        if (!isalnum((unsigned char)*p)) {
            p++;
            continue;
        }
        char *word = p;
        while (isalnum((unsigned char)*p))
            p++;
        char *w = fmt(m, "%.*s", (int)(p - word), word);
        if (SAME(w, "w")) {
            char *t = p;
            while (*t == ' ')
                t++;
            if (*t == '/')
                break;
            if (*t == '.') {
                t++;
                while (*t == ' ')
                    t++;
                if (starts_word(t, "fold stock") || starts_word(t, "folding stock") ||
                    starts_word(t, "foldstock")) {
                    p = t + (starts_word(t, "folding stock") ? 13 : starts_word(t, "fold stock") ? 10 : 9);
                    continue;
                }
            }
        }
        if (SAME(w, "desert")) {
            char *t = p;
            while (*t && !isalnum((unsigned char)*t))
                t++;
            if (starts_word(t, "eagle")) {
                w = "deagle";
                p = t + 5;
            }
        }
        bool ignore = false;
        for (size_t i = 0; i < LENGTH(skip); i++)
            if (SAME(w, skip[i]))
                ignore = true;
        if (ignore)
            continue;
        if (n)
            out[n++] = ' ';
        memcpy(out + n, w, strlen(w));
        n += strlen(w);
    }
    if (model)
        for (size_t i = 0; i < LENGTH(brands); i++) {
            size_t k = strlen(brands[i]);
            if (!strncmp(out, brands[i], k) && out[k] == ' ' && isalpha((unsigned char)out[k + 1])) {
                if (SAME(brands[i], "sig") && starts_word(out + k + 1, "sauer"))
                    continue;
                out += k + 1;
                break;
            }
        }
    char *dst = out, *last = out;
    for (char *p = out; *p; p++) {
        if (*p == ' ') {
            bool join = model && isalpha((unsigned char)p[-1]) && isdigit((unsigned char)p[1]);
            if (isdigit((unsigned char)p[1]))
                for (size_t k = 0; k < LENGTH(shorts); k++)
                    if ((size_t)(dst - last) == strlen(shorts[k]) && !memcmp(last, shorts[k], dst - last))
                        join = true;
            if (dst - last == 3 && !memcmp(last, "mp5", 3) && starts_word(p + 1, "a3"))
                join = true;
            if (join)
                continue;
            last = dst + 1;
        }
        *dst++ = *p;
    }
    *dst = 0;
    const char *phrases[] = {"fa mas", "f a m a s", "f al", "f a l"};
    for (size_t i = 0; i < LENGTH(phrases); i++)
        for (char *p = out; (p = strstr(p, phrases[i])); p++) {
            if ((p == out || p[-1] == ' ') && starts_word(p, phrases[i])) {
                const char *replacement = i < 2 ? "famas" : "fal";
                memcpy(p, replacement, strlen(replacement));
                memmove(p + strlen(replacement), p + strlen(phrases[i]), strlen(p + strlen(phrases[i])) + 1);
            }
        }
    n = strlen(out);
    if (n >= 9 && SAME(out + n - 9, " tactical"))
        out[n - 9] = 0;
    return SAME(out, "beretta92f") ? "beretta92" : out;
}
static const char *alias(Merge *m, const char *raw, bool cal) {
    char *s = alloc_bytes(m, strlen(raw) + 1);
    size_t n = 0;
    bool space = false;
    for (const unsigned char *p = (const unsigned char *)raw; *p; p++) {
        if (isspace(*p)) {
            space = true;
            continue;
        }
        char v = (char)tolower(*p);
        if (cal && *p == 0xc3 && p[1] == 0x97) {
            v = 'x';
            p++;
        }
        if (n && space &&
            !(cal && ((isdigit((unsigned char)s[n - 1]) &&
                       (v == 'x' || !ja2c_strncasecmp((const char *)p, "mm", 2))) ||
                      (s[n - 1] == 'x' && isdigit(*p)))))
            s[n++] = ' ';
        s[n++] = v;
        space = false;
    }
    const Alias *aliases = cal ? cal_alias : ammo_alias;
    for (size_t i = 0; i < (cal ? LENGTH(cal_alias) : LENGTH(ammo_alias)); i++)
        if (SAME(aliases[i].from, s))
            return aliases[i].to;
    return s;
}
static unsigned theme_bit(const char *name) {
    for (size_t k = 0; k < LENGTH(keywords); k++)
        if (SAME(name, keywords[k].name))
            return 1u << k;
    return 0;
}
static unsigned classify(Merge *m, Node *item, int cal) {
    char *s = fmt(m, "%s %s %s", canonical(m, get(item, "szItemName"), false),
                  canonical(m, get(item, "szItemDesc"), false),
                  alias(m, get(m->dst[CAL].id[cal], "AmmoCaliber"), true));
    unsigned bits = 0;
    for (size_t i = 0; i < LENGTH(keywords); i++)
        for (int j = 0; keywords[i].words[j]; j++) {
            const char *w = keywords[i].words[j];
            for (char *p = s; (p = strstr(p, w)); p++) {
                const char *end = p + strlen(w);
                if ((p == s || !wordchar(p[-1])) && (!wordchar(*end) || starts_word(end, "mm"))) {
                    bits |= 1u << i;
                    break;
                }
            }
        }
    return bits ? bits : theme_bit("tropical_guerilla") | theme_bit("modern_pmc");
}
static int mapped(const int *map, int i) { return valid(i) ? map[i] : -1; }
static void merge_types(Merge *m, int k, int *map) {
    Table *t = &m->dst[k];
    const char *names[256] = {0};
    const char *tag = k == CAL ? "AmmoCaliber" : "name";
    for (int i = 0; i < 256; i++)
        if (t->id[i])
            names[i] = alias(m, get(t->id[i], tag), k == CAL);
    for (int i = 0; i < LIMIT; i++) {
        map[i] = -1;
        Node *r = m->src[k].id[i];
        if (!r || (k == CAL && !i))
            continue;
        const char *name = alias(m, get(r, tag), k == CAL);
        int j = 0;
        for (; j < 256; j++)
            if (*name && names[j] && SAME(name, names[j]))
                break;
        if (j == 256) {
            if (t->high >= 255)
                continue;
            j = ++t->high;
            names[j] = name;
            t->id[j] = push(t->root, clone_node(m, r));
            put(m, t->id[j], "uiIndex", j);
        }
        map[i] = j;
    }
}

#include "ja2c_iov_assets.inc"
#include "ja2c_iov_items.inc"
#include "ja2c_iov_drops.inc"

static void report(Merge *m) {
    Buffer *b = &m->report;
    int duplicates = 0, stock = 0, total = 0, maxsize = 0, lo = 4, hi = -4;
    bool comma = false;
    add(m, b, "\"iov_gun_ids\":[");
    for (int i = 0; i < m->next; i++) {
        Node *r = m->dst[ITEM].id[i];
        if (!r)
            continue;
        total++;
        if (i < m->first) {
            stock++;
            continue;
        }
        int size = num(r, "ItemSize");
        if (size != 99 && size > maxsize)
            maxsize = size;
        if (m->category[i] != GUNS)
            continue;
        if (lookup(m, m->names[i], true) != i)
            duplicates++;
        int v = num(r, "bReliability");
        if (v < lo)
            lo = v;
        if (v > hi)
            hi = v;
        add(m, b, fmt(m, "%s%d", comma ? "," : "", i));
        comma = true;
    }
    if (!comma)
        lo = hi = 0;
    add(m, b,
        fmt(m, "],\"stock_items\":%d,\"total_items\":%d,\"reliability_range\":[%d,%d],\"itemsize_max\":%d,",
            stock, total, lo, hi, maxsize));
    add(m, b,
        fmt(m, "\"sound_count\":%d,\"burst_sound_count\":%d,\"sound_fallbacks\":%d,", m->sound[0].count,
            m->sound[1].count, m->fallbacks));
    add(m, b,
        fmt(m,
            "\"added_guns\":%d,\"added_mags\":%d,\"added_attachments\":%d,\"added_armours\":%d,\"added_"
            "explosives\":%d,\"added_misc\":0,",
            m->counts[GUNS], m->counts[MAGS], m->counts[ATTACHMENTS], m->counts[ARMOURS],
            m->counts[EXPLOSIVES]));
    add(m, b,
        fmt(m,
            "\"duplicate_weapons\":%d,\"stock_duplicate_weapons\":%d,\"excluded_transform_guns\":%d,"
            "\"excluded_placeholder_items\":%d,\"warnings\":[",
            duplicates, m->duplicates, m->transforms, m->placeholders));
    if (m->warnings.len)
        add(m, b, m->warnings.s);
    add(m, b, "]}\n");
    write_data(m, fmt(m, "%s/.iov-arsenal-v1", m->pool), b->s, b->len);
}
bool ja2c_iov_merge(const char *stock, const char *iov, const char *base, const char *catalog,
                    const char *pool, const char *drops) {
    if (!stock || !iov || !base || !catalog || !pool || !drops || !*pool || !*drops ||
        !ja2c_strcasecmp(pool, drops) || ja2c_file_exists(pool) || ja2c_file_exists(drops))
        return false;
    Merge *m = calloc(1, sizeof *m);
    if (!m)
        return false;
    m->stock = stock;
    m->base = base;
    m->iov = iov;
    m->pool = pool;
    m->drops = drops;
    volatile bool ok = false;
    if (!setjmp(m->error)) {
        char error[256] = {0};
        m->catalog = ja2_json_parse_file(catalog, error, sizeof error);
        if (!m->catalog)
            fail(m, error);
        add(m, &m->report, "{");
        load_tables(m);
        sounds(m);
        import_items(m);
        graphics(m);
        inventories(m);
        for (int k = 0; k < TABLES; k++)
            save(m, table_path(m, k), m->dst[k].root);
        report(m);
        ok = true;
    }
    if (m->parser)
        XML_ParserFree(m->parser);
    free(m->input);
    ja2_json_free(m->catalog);
    while (m->blocks) {
        Block *b = m->blocks;
        m->blocks = b->prev;
        free(b);
    }
    free(m);
    return ok;
}
