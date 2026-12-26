/* Merchants use free slots. Campaign choices retain stock order before imported guns. */
static void merchants(Merge *m) {
    const char *names[] = {"Tony", "Devin", "Franz", "Keith", "Jake", "Betty", "Perko"};
    const int categories[][4] = {{GUNS, MAGS, ATTACHMENTS, 0}, {EXPLOSIVES, 0}, {ARMOURS, ATTACHMENTS, 0}};
    for (int j = 0; j < 7; j++) {
        const char *rel = fmt(m, "TableData/NPCInventory/%sInventory.xml", names[j]);
        const char *path = stock_file(m, rel);
        if (!path)
            continue;
        Node *root = parse(m, path, "");
        bool used[LIMIT] = {0}, seen[LIMIT] = {0};
        EACH(r, root) {
            int i = readnum(r, "uiIndex", -1), id = num(r, "sItemIndex");
            if (valid(i))
                used[i] = true;
            if (valid(id))
                seen[id] = true;
        }
        int index = 0;
        for (const int *k = categories[j > 2 ? 2 : j]; *k; k++)
            for (int i = m->first; i < m->next; i++) {
                if (m->category[i] != *k || seen[i] || (*k == GUNS && !m->valid[i]))
                    continue;
                while (index < LIMIT && used[index])
                    index++;
                if (index == LIMIT)
                    break;
                Node *r = push(root, node(m, "INVENTORY"));
                put(m, r, "uiIndex", index++);
                put(m, r, "sItemIndex", i);
                put(m, r, "ubOptimalNumber", *k == MAGS ? 3 : 1);
            }
        save(m, rel, root);
    }
}
typedef struct {
    const char *name;
    int count, ids[CHOICES];
} Choices;
typedef struct {
    char hash[65];
    int id, tier;
} Candidate;
typedef struct {
    bool selected[LIMIT];
    const char *id;
} Signature;
static int compare_guns(const void *a, const void *b) {
    return strcmp(((const Candidate *)a)->hash, ((const Candidate *)b)->hash);
}
static bool contains(Choices *c, int id) {
    for (int i = 0; i < c->count; i++)
        if (c->ids[i] == id)
            return true;
    return false;
}
static const char *inventory_files[] = {"EnemyGunChoices.xml",          "GunChoices_Enemy_Admin.xml",
                                        "GunChoices_Enemy_Regular.xml", "GunChoices_Enemy_Elite.xml",
                                        "GunChoices_Militia_Green.xml", "GunChoices_Militia_Regular.xml",
                                        "GunChoices_Militia_Elite.xml", "EnemyItemChoices.xml"};
static const char *row_tag(int file) { return file == 7 ? "ENEMYITEMCHOICES" : "ENEMYGUNCHOICES"; }
static int stock_choices(Merge *m, int file, Choices *rows, int limit) {
    const char *rel = fmt(m, "TableData/Inventory/%s", inventory_files[file]);
    int high = -1;
    for (int side = 0; side < 2 && high < 0; side++) {
        Node *root = parse(m, find_file(m, side ? m->base : m->stock, rel), "LIST");
        EACH(r, root) {
            int i = readnum(r, "uiIndex", -1);
            if (i < 0 || i >= limit || !SAME(r->tag, row_tag(file)))
                continue;
            if (i > high)
                high = i;
            Choices *c = &rows[i];
            c->name = get(r, "name");
            c->count = 0;
            int n = clamp(num(r, "ubChoices"), 0, CHOICES);
            for (int j = 1; j <= n; j++) {
                int id = readnum(r, fmt(m, "bItemNo%d", j), -1);
                if (valid(id) && (file == 7 || (id && m->valid[id])))
                    c->ids[c->count++] = id;
            }
        }
    }
    return high + 1;
}
static void save_choices(Merge *m, const char *dest, int file, Choices *rows, int n) {
    const char *tag = row_tag(file);
    Buffer *b = &m->xml;
    xml_start(m);
    add(m, b, fmt(m, "<%sLIST>\n", tag));
    for (int i = 0; i < n; i++) {
        Choices *c = &rows[i];
        add(m, b, fmt(m, "  <%s>\n    <uiIndex>%d</uiIndex>\n", tag, i));
        if (c->name && *c->name) {
            add(m, b, "    <name>");
            escape(m, c->name);
            add(m, b, "</name>\n");
        } else
            add(m, b, "    <name />\n");
        add(m, b, fmt(m, "    <ubChoices>%d</ubChoices>\n", c->count));
        for (int j = 0; j < CHOICES; j++) {
            char line[80];
            int size = snprintf(line, sizeof line, "    <bItemNo%d>%d</bItemNo%d>\n", j + 1,
                                j < c->count ? c->ids[j] : 0, j + 1);
            if (size < 0 || (size_t)size >= sizeof line)
                fail(m, "choice format");
            append(m, b, line, (size_t)size);
        }
        add(m, b, fmt(m, "  </%s>\n", tag));
    }
    add(m, b, fmt(m, "</%sLIST>\n", tag));
    write_data(m, fmt(m, "%s/TableData/Inventory/%s", dest, inventory_files[file]), b->s, b->len);
}
static bool used_signature(Signature *all, int index) {
    for (int i = 1; i < index; i++)
        if (!memcmp(all[index].selected, all[i].selected, sizeof all[i].selected))
            return true;
    return false;
}
/* Starting with the largest preferred subset, try combinations in stable hash order.
 * Only prior campaigns can block a combination, including in very small mod pools. */
static void select_guns(Merge *m, Signature *all, int index, Candidate *pool, int n) {
    bool *chosen = all[index].selected;
    int size = n <= 12 ? n : n < 18 ? 12 : n - 6;
    int pos[LEVELS * 40];
    for (int k = size; k > 0; k--) {
        for (int j = 0; j < k; j++)
            pos[j] = j;
        for (;;) {
            memset(chosen, 0, sizeof(all[index].selected));
            for (int j = 0; j < k; j++)
                chosen[pool[pos[j]].id] = true;
            if (!used_signature(all, index))
                return;
            int j = k - 1;
            while (j >= 0 && pos[j] == n - k + j)
                j--;
            if (j < 0)
                break;
            pos[j]++;
            for (j++; j < k; j++)
                pos[j] = pos[j - 1] + 1;
        }
    }
    memset(chosen, 0, sizeof(all[index].selected));
    for (int j = 0; j < size; j++)
        chosen[pool[j].id] = true;
    if (used_signature(all, index))
        warn_import(m, "No unused themed weapon subset for %s", all[index].id);
}
static void campaign(Merge *m, Signature *all, int index, Choices stock[7][LEVELS], Choices *items,
                     int nitems, Candidate *pool) {
    static const Theme defaults = {"default", {"tropical_guerilla", "modern_pmc"}};
    const char *id = all[index].id;
    const Theme *t = &defaults;
    for (size_t i = 0; i < LENGTH(campaigns); i++)
        if (SAME(id, campaigns[i].name))
            t = &campaigns[i];
    unsigned mask = 0;
    for (int j = 0; t->words[j]; j++)
        mask |= theme_bit(t->words[j]);
    int n = 0;
    for (int i = m->first; i < m->next; i++) {
        if (!m->valid[i] || !(mask & m->themes[i]))
            continue;
        Candidate *c = &pool[n++];
        c->id = i;
        c->tier = clamp(num(m->dst[ITEM].id[i], "ubCoolness") - 1, 0, LEVELS - 1);
        char *key = fmt(m, "%s:%d", id, i);
        ja2c_sha256_bytes(key, strlen(key), c->hash);
    }
    qsort(pool, n, sizeof *pool, compare_guns);
    int counts[LEVELS] = {0}, eligible = 0;
    for (int i = 0; i < n; i++)
        if (counts[pool[i].tier]++ < 40)
            pool[eligible++] = pool[i];
    select_guns(m, all, index, pool, eligible);
    Choices tiers[LEVELS] = {0};
    int first = 0;
    for (int i = 0; i < eligible; i++)
        if (all[index].selected[pool[i].id]) {
            Choices *c = &tiers[pool[i].tier];
            c->ids[c->count++] = pool[i].id;
            if (!first)
                first = pool[i].id;
        }
    const char *dest = index ? fmt(m, "%s/%s", m->drops, id) : m->pool;
    bool used[LIMIT] = {0};
    int tier_counts[LEVELS];
    for (int file = 0; file < 7; file++) {
        int fallback = first;
        if (!fallback && stock[file][0].count)
            fallback = stock[file][0].ids[0];
        for (int f = 0; !fallback && f < 7; f++)
            for (int i = 0; !fallback && i < LEVELS; i++)
                if (stock[f][i].count)
                    fallback = stock[f][i].ids[0];
        if (!fallback)
            fail(m, "no legal gun choices");
        Choices output[LEVELS];
        memcpy(output, stock[file], sizeof output);
        for (int i = 0; i < LEVELS; i++) {
            Choices *c = &output[i], *tier = &tiers[i];
            int extra[40], count = 0;
            for (int j = 0; j < tier->count; j++)
                if (!contains(c, tier->ids[j]))
                    extra[count++] = tier->ids[j];
            if (c->count + count > CHOICES)
                c->count = CHOICES - count;
            for (int j = 0; j < count; j++) {
                c->ids[c->count++] = extra[j];
                used[extra[j]] = true;
            }
            if (!c->count) {
                c->ids[c->count++] = fallback;
                if (first)
                    used[first] = true;
            }
            if (!file)
                tier_counts[i] = c->count;
        }
        save_choices(m, dest, file, output, LEVELS);
    }
    save_choices(m, dest, 7, items, nitems);
    if (!index)
        return;
    Buffer *b = &m->report;
    if (index > 1)
        add(m, b, ",");
    quote(m, b, id);
    add(m, b, ":{\"themes\":[");
    for (int i = 0; t->words[i]; i++) {
        if (i)
            add(m, b, ",");
        quote(m, b, t->words[i]);
    }
    add(m, b, "],\"tiers\":[");
    for (int i = 0; i < LEVELS; i++)
        add(m, b, fmt(m, "%s%d", i ? "," : "", tier_counts[i]));
    add(m, b, "],\"unique_gun_ids\":[");
    int total = 0;
    for (int i = 0; i < m->next; i++)
        if (used[i])
            add(m, b, fmt(m, "%s%d", total++ ? "," : "", i));
    add(m, b, fmt(m, "],\"added_guns\":%d}", total));
}
static void inventories(Merge *m) {
    const Ja2Json *list = ja2_json_get(m->catalog, "campaigns");
    if (!list || list->type != JA2J_ARR || list->len > 512)
        fail(m, "invalid campaigns");
    Signature *all = alloc_bytes(m, (list->len + 1) * sizeof *all);
    all[0].id = "default";
    for (size_t i = 1; i <= list->len; i++) {
        const char *id = all[i].id = ja2_json_str(list->items[i - 1], "id", "");
        if (!isalnum((unsigned char)*id) || strlen(id) > 128)
            fail(m, "invalid campaign ID");
        for (const unsigned char *p = (const unsigned char *)id; *p; p++)
            if (!isalnum(*p) && *p != '_' && *p != '-')
                fail(m, "invalid campaign ID");
        for (size_t j = 0; j < i; j++)
            if (!ja2c_strcasecmp(id, all[j].id))
                fail(m, "duplicate campaign ID");
    }
    merchants(m);
    Choices stock[7][LEVELS] = {0};
    for (int i = 0; i < 7; i++)
        if (!stock_choices(m, i, stock[i], LEVELS) && i)
            memcpy(stock[i], stock[0], sizeof stock[0]);
    Choices *items = alloc_bytes(m, LIMIT * sizeof *items);
    int nitems = clamp(stock_choices(m, 7, items, LIMIT), 21, LIMIT);
    for (int i = 0; i < nitems; i++) {
        Choices *c = &items[i];
        if (i == 19) {
            c->count = 0;
            for (int j = 0; j < 256 && c->count < CHOICES; j++)
                if (m->dst[AMMO].id[j])
                    c->ids[c->count++] = j;
        } else if (i == 1 || i == 3 || i == 17) {
            int category = i == 1 ? ARMOURS : i == 3 ? EXPLOSIVES : ATTACHMENTS;
            for (int j = m->first; j < m->next && c->count < CHOICES; j++)
                if (m->category[j] == category && !contains(c, j))
                    c->ids[c->count++] = j;
        }
    }
    Candidate *pool = alloc_bytes(m, LIMIT * sizeof *pool);
    add(m, &m->report, "\"campaigns\":{");
    for (size_t i = 0; i <= list->len; i++)
        campaign(m, all, (int)i, stock, items, nitems, pool);
    add(m, &m->report, "},");
}
