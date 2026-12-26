/* Sound IDs are positions in two independent lists sharing one file namespace. */
typedef struct Entry {
    const char *name;
    struct Entry *next;
} Entry;
static bool remember(Merge *m, Entry **list, const char *name) {
    for (Entry *e = *list; e; e = e->next)
        if (!ja2c_strcasecmp(e->name, name))
            return false;
    Entry *e = alloc_bytes(m, sizeof *e);
    e->name = name;
    e->next = *list;
    *list = e;
    return true;
}
static const char *sound_path(Merge *m, const char *raw) {
    char *s = trim(m, raw);
    ja2c_normalize_slashes(s);
    Buffer b = {0};
    add(m, &b, "Sounds");
    bool first = true;
    while (*s) {
        char *end = strchr(s, '/');
        if (end)
            *end = 0;
        if (*s && !SAME(s, ".")) {
            if (SAME(s, "..") || strchr(s, ':'))
                fail(m, "unsafe sound path");
            if (!first || ja2c_strcasecmp(s, "Sounds")) {
                add(m, &b, "\\");
                add(m, &b, s);
            }
            first = false;
        }
        if (!end)
            break;
        s = end + 1;
    }
    return b.len > 6 ? b.s : "";
}
static const char *variant(Merge *m, const char *path, int n) {
    const char *p = strstr(path, "%d");
    return p ? fmt(m, "%.*s%d%s", (int)(p - path), path, n, p + 2) : path;
}
static const char *sample(Merge *m, const char *path) {
    const char *p = stock_file(m, path);
    return p && !ja2c_is_dir(p) ? p : NULL;
}
static void sounds(Merge *m) {
    const char *paths[] = {"TableData/Sounds/Sounds.xml", "TableData/Sounds/BurstSounds.xml"};
    Entry *written = NULL;
    Node *roots[2];
    bool available[2][SAMPLES] = {{false}};
    for (int b = 0; b < 2; b++) {
        Sounds *t = &m->sound[b];
        bool found = false, named_sample = false;
        roots[b] = parse(m, stock_file(m, paths[b]), "SOUNDLIST");
        EACH(r, roots[b]) {
            if (!SAME(r->tag, "SOUND"))
                continue;
            if (t->count == SAMPLES)
                fail(m, "stock sample limit");
            int i = t->count++;
            const char *path = t->name[i] = sound_path(m, r->text);
            if (!*path)
                continue;
            if (!named_sample) {
                t->fallback = i;
                named_sample = true;
            }
            int n = b && strstr(path, "%d") ? 20 : 1;
            for (int k = 1; k <= n; k++) {
                const char *v = n == 1 ? path : variant(m, path, k);
                if (sample(m, v)) {
                    remember(m, &written, v);
                    available[b][i] = true;
                    if (!found) {
                        t->fallback = i;
                        found = true;
                    }
                }
            }
        }
    }
    for (int b = 0; b < 2; b++) {
        Sounds *t = &m->sound[b];
        for (int i = 0; i < SAMPLES; i++)
            t->map[i] = t->fallback;
        Node *src = parse(m, find_file(m, m->iov, paths[b]), "SOUNDLIST");
        int index = 0;
        EACH(r, src) {
            if (!SAME(r->tag, "SOUND"))
                continue;
            if (index >= SAMPLES)
                fail(m, "IoV sample limit");
            int i = index++;
            const char *path = sound_path(m, r->text);
            int j = 0;
            while (j < t->count && (!*path || ja2c_strcasecmp(t->name[j], path)))
                j++;
            bool match = j < t->count && available[b][j];
            int n = b && strstr(path, "%d") ? 20 : 1;
            if (match && n == 1) {
                t->map[i] = j;
                continue;
            }
            const char *variants[21], *sources[21];
            bool any = false;
            for (int k = 1; k <= n; k++) {
                variants[k] = n == 1 ? path : variant(m, path, k);
                const char *p = find_file(m, m->iov, variants[k]);
                sources[k] = p && !ja2c_is_dir(p) ? p : NULL;
                if (sources[k])
                    any = true;
            }
            if (any && j < SAMPLES) {
                for (int k = 1; k <= n; k++) {
                    if (k > 9 && (match || !sources[k]))
                        continue;
                    if ((j < t->count && n > 1 && sample(m, variants[k])) ||
                        !remember(m, &written, variants[k]))
                        continue;
                    int best = 0;
                    for (int z = 1; z <= n; z++)
                        if (sources[z] && (!best || abs(z - k) < abs(best - k)))
                            best = z;
                    copy_asset(m, sources[best], variants[k]);
                }
                if (j == t->count) {
                    push(roots[b], node(m, "SOUND"))->text = path;
                    t->name[t->count++] = path;
                }
                t->map[i] = j;
            } else if (match)
                t->map[i] = j;
            else
                m->fallbacks++;
        }
        save(m, paths[b], roots[b]);
    }
}
/* Indexed STCI uses little-endian 16-byte descriptors followed by ETRLE runs. */
typedef unsigned char Byte;
typedef struct {
    Byte *data, *pixels, *app;
    int count;
    size_t app_size;
} Sheet;
static unsigned le16(const Byte *p) { return p[0] | ((unsigned)p[1] << 8); }
static unsigned le32(const Byte *p) { return le16(p) | (le16(p + 2) << 16); }
static void store16(Byte *p, unsigned v) {
    p[0] = (Byte)v;
    p[1] = (Byte)(v >> 8);
}
static void store32(Byte *p, unsigned v) {
    store16(p, v);
    store16(p + 2, v >> 16);
}
static Byte *descriptor(Sheet s, int i) { return s.data + 832 + i * 16; }
static Sheet read_sheet(Merge *m, const char *path) {
    size_t len;
    if (ja2c_file_size(path) > 64 * 1024 * 1024)
        fail(m, path);
    m->input = ja2c_read_file(path, &len);
    if (!m->input || len < 832)
        fail(m, path);
    Byte *p = alloc_bytes(m, len);
    memcpy(p, m->input, len);
    free(m->input);
    m->input = NULL;
    if (memcmp(p, "STCI", 4) || (le32(p + 16) & 60) != 40 || p[44] != 8 || le32(p + 24) != 256)
        fail(m, path);
    int n = (int)le16(p + 28);
    size_t start = 832 + n * 16, bytes = le32(p + 8), app = le32(p + 48);
    if (start + bytes + app > len)
        fail(m, path);
    Sheet s = {p, p + start, p + start + bytes, n, app};
    for (int i = 0; i < n; i++) {
        Byte *d = descriptor(s, i);
        if ((size_t)le32(d) + le32(d + 4) > bytes)
            fail(m, path);
    }
    return s;
}
static void write_sheet(Merge *m, const char *rel, Sheet dst, Sheet src, int *frames, int count) {
    Byte lut[256] = {0};
    for (int i = 1; i < 256; i++) {
        int best = INT_MAX;
        for (int j = 1; j < 256; j++) {
            int dist = 0;
            for (int k = 0; k < 3; k++) {
                int delta = src.data[64 + i * 3 + k] - dst.data[64 + j * 3 + k];
                dist += delta * delta;
            }
            if (dist < best) {
                best = dist;
                lut[i] = (Byte)j;
            }
        }
    }
    Buffer b = {0};
    size_t start = 832 + 16 * count;
    append(m, &b, dst.data, 832);
    append(m, &b, alloc_bytes(m, start - 832), start - 832);
    uint64_t area = 0;
    for (int i = 0; i < count; i++) {
        Byte *row = (Byte *)b.s + 832 + 16 * i;
        store32(row, (unsigned)(b.len - start));
        bool imported = i >= dst.count && frames[i] >= 0;
        if (i >= dst.count && !imported) {
            store32(row + 4, 2);
            store16(row + 12, 1);
            store16(row + 14, 1);
            area++;
            append(m, &b, "\x81\0", 2);
            continue;
        }
        Sheet s = imported ? src : dst;
        Byte *d = descriptor(s, imported ? frames[i] : i);
        memcpy(row + 4, d + 4, 12);
        area += le16(d + 12) * le16(d + 14);
        size_t pos = b.len;
        append(m, &b, s.pixels + le32(d), le32(d + 4));
        if (imported)
            while (pos < b.len) {
                Byte run = (Byte)b.s[pos++];
                if (run & 128)
                    continue;
                if (run > b.len - pos)
                    fail(m, "truncated ETRLE literal");
                while (run--) {
                    b.s[pos] = (char)lut[(Byte)b.s[pos]];
                    pos++;
                }
            }
    }
    if (area > UINT32_MAX)
        fail(m, "STCI dimensions");
    size_t end = b.len;
    append(m, &b, dst.app, dst.app_size);
    if (dst.app_size && dst.count && dst.app_size % dst.count == 0) {
        size_t pad = (dst.app_size / dst.count) * (count - dst.count);
        if (pad)
            append(m, &b, alloc_bytes(m, pad), pad);
    }
    Byte *p = (Byte *)b.s;
    store32(p + 4, (unsigned)area);
    store32(p + 8, (unsigned)(end - start));
    store16(p + 28, count);
    store32(p + 48, (unsigned)(b.len - end));
    write_data(m, fmt(m, "%s/%s", m->pool, rel), b.s, b.len);
}

typedef struct {
    Merge *m;
    Entry *names;
} Graphics;
static bool copy_big(const char *rel, const char *full, bool dir, bool link, uint64_t size, void *data) {
    (void)size;
    Graphics *g = data;
    Merge *m = g->m;
    size_t n = strlen(rel);
    if (!dir && !link && !strpbrk(rel, "/\\:") && n > 4 && !ja2c_strcasecmp(rel + n - 4, ".sti") &&
        remember(m, &g->names, fmt(m, "%s", rel)))
        copy_asset(m, full, fmt(m, "BigItems/%s", rel));
    return true;
}
static void graphics(Merge *m) {
    static const char *sheets[][3] = {{"Interface/MDGUNS.sti", "tilesets/0/smguns.sti", "gun"},
                                      {"Interface/MDP1ITEMS.sti", "tilesets/0/SMP1ITEMS.STI", "p1item"},
                                      {"Interface/MDP2ITEMS.STI", "tilesets/0/SMP2ITEMS.STI", "p2item"},
                                      {"Interface/MDP3ITEMS.STI", "tilesets/0/SMP3ITEMS.STI", "p3item"}};
    Graphics g = {m, NULL};
    bool comma = false;
    add(m, &m->report, "\"sheets\":{");
    for (int k = 0; k < 4; k++) {
        Sheet stock[2] = {{0}}, src[2] = {{0}};
        bool present = true;
        int count = 0, added = 0;
        for (int j = 0; j < 2; j++) {
            const char *path = stock_file(m, sheets[k][j]), *iov = find_file(m, m->iov, sheets[k][j]);
            if (!path || !iov) {
                present = false;
                continue;
            }
            stock[j] = read_sheet(m, path);
            src[j] = read_sheet(m, iov);
            if (stock[j].count > count)
                count = stock[j].count;
        }
        int *frames = alloc_bytes(m, 65536 * sizeof(int)), *indices = alloc_bytes(m, 65536 * sizeof(int));
        for (int i = 0; i < 65536; i++)
            frames[i] = indices[i] = -1;
        for (int i = m->first; i < m->next; i++) {
            Node *r = m->dst[ITEM].id[i];
            if (!r || num(r, "ubGraphicType") != k)
                continue;
            if (!present) {
                put(m, r, "ubGraphicNum", 0);
                warn_import(m, "Item %d: missing STCI sheet for graphic type %d; using frame 0", i, k);
                continue;
            }
            int index = readnum(r, "ubGraphicNum", readnum(r, "ubGraphicIndex", -1)), id = 0;
            if (index < 0 || index >= src[0].count || index >= src[1].count)
                warn_import(m, "Item %d: IoV graphic index %d out of range for type %d; using frame 0", i,
                            index, k);
            else if (indices[index] >= 0)
                id = indices[index];
            else if (count >= 65535)
                warn_import(m, "Item %d: STCI sheet for graphic type %d is full; using frame 0", i, k);
            else {
                const char *rel = fmt(m, "BigItems/%s%02d.sti", sheets[k][2], index);
                const char *big = find_file(m, m->iov, rel);
                if (!big)
                    big = stock_file(m, fmt(m, "BigItems/%s00.sti", sheets[k][2]));
                if (!big)
                    warn_import(m, "Item %d: missing BigItems graphic %s; using frame 0", i, rel);
                else {
                    id = indices[index] = count;
                    frames[count++] = index;
                    added++;
                    const char *name = fmt(m, "%s%02d.sti", sheets[k][2], id);
                    remember(m, &g.names, name);
                    copy_asset(m, big, fmt(m, "BigItems/%s", name));
                }
            }
            put(m, r, "ubGraphicNum", id);
            if (child(r, "ubGraphicIndex"))
                put(m, r, "ubGraphicIndex", id);
        }
        if (!present)
            continue;
        if (added)
            for (int j = 0; j < 2; j++)
                write_sheet(m, sheets[k][j], stock[j], src[j], frames, count);
        add(m, &m->report,
            fmt(m,
                "%s\"%d\":{\"stock_md\":%d,\"stock_sm\":%d,\"appended\":%d,\"merged_md\":%d,\"merged_sm\":%"
                "d}",
                comma ? "," : "", k, stock[0].count, stock[1].count, added, added ? count : stock[0].count,
                added ? count : stock[1].count));
        comma = true;
    }
    add(m, &m->report, "},");
    for (int i = 0; i < 2; i++) {
        const char *dir = find_file(m, i ? m->base : m->stock, "BigItems");
        if (dir && !ja2c_walk_dir(dir, copy_big, &g))
            fail(m, dir);
    }
}
