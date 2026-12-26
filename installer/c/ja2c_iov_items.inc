/* Map source class indices to free stock slots without renumbering existing items. */
typedef struct {
    double median, lo, hi;
} Heat;
typedef struct {
    int cal, size, ammo, kind, id;
} Magazine;
typedef struct {
    int cal, size;
    bool missing;
    Node *item, *mag;
} Pair;
typedef struct {
    Heat heat[2][257][3];
    bool standard[256];
    int ball, nmag, nneeded, missing, free_slots;
    Magazine mags[LIMIT];
    Pair needed[LIMIT];
} Arsenal;
static const char *heat_tags[] = {"usOverheatingJamThreshold", "usOverheatingDamageThreshold",
                                  "usOverheatingSingleShotTemperature"};
static int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}
static double heat_value(Node *w, int index) {
    char *end;
    double x = strtod(get(w, heat_tags[index]), &end);
    return isfinite(x) && x > 0 && !*end ? x : 0;
}
static void heat_stats(Arsenal *a, Table *t, int side) {
    static const Heat defaults[] = {{30000, 4000, 60000}, {13500, 2100, 65535}, {124, 40, 4000}};
    bool seen[257] = {0};
    seen[256] = true;
    for (int i = 0; i <= t->high; i++)
        if (t->id[i])
            seen[clamp(num(t->id[i], "ubWeaponType"), 0, 255)] = true;
    double values[LIMIT];
    for (int kind = 256; kind >= 0; kind--)
        for (int k = 0; k < 3; k++) {
            int n = 0;
            if (seen[kind])
                for (int i = 0; i <= t->high; i++) {
                    Node *w = t->id[i];
                    if (!w || (kind != 256 && num(w, "ubWeaponType") != kind))
                        continue;
                    double x = heat_value(w, k);
                    if (x > 0)
                        values[n++] = x;
                }
            Heat *h = &a->heat[side][kind][k];
            if (!n)
                *h = kind == 256 ? defaults[k] : a->heat[side][256][k];
            else {
                qsort(values, n, sizeof(double), cmp_double);
                *h = (Heat){(values[(n - 1) / 2] + values[n / 2]) / 2, values[0], values[n - 1]};
            }
        }
}
static void normalize_weapon(Merge *m, Arsenal *a, Node *w, int id, int cal) {
    Node *h = child(w, "HeavyWeapon");
    if (h)
        h->tag = "HeavyGun";
    int kind = clamp(num(w, "ubWeaponType"), 0, 255);
    for (int k = 0; k < 3; k++) {
        Heat d = a->heat[0][kind][k], src = a->heat[1][kind][k];
        double x = heat_value(w, k);
        x = (x ? x : src.median) * d.median / src.median;
        put(m, w, heat_tags[k], (int)nearbyint(fmin(65535, fmax(d.lo, fmin(d.hi, x)))));
    }
    put(m, w, "ubCalibre", cal);
    static const char *sound_tags[] = {"sSound",        "sReloadSound", "sLocknLoadSound",
                                       "SilencedSound", "sBurstSound",  "sSilencedBurstSound"};
    for (size_t k = 0; k < LENGTH(sound_tags); k++) {
        const char *t = sound_tags[k];
        if (!child(w, t))
            continue;
        int raw = num(w, t);
        Sounds *s = &m->sound[k >= 4];
        put(m, w, t, !raw ? 0 : raw > 0 && raw < SAMPLES ? s->map[raw] : s->fallback);
    }
    put(m, w, "uiIndex", id);
}
static Node *record(Table *t, int i, Node *item) {
    int id = readnum(item, "ubClassIndex", i);
    return valid(id) ? t->id[id] : NULL;
}
static bool blank(const char *s) { return !*s || SAME(s, "."); }
static bool skip_item(Merge *m, int i) {
    Node *r = m->src[ITEM].id[i];
    if (!blank(trim(m, get(r, "szItemDesc"))) || !blank(trim(m, get(r, "szBRDesc"))) ||
        !blank(trim(m, get(r, "szBRName"))))
        return false;
    if (!m->placeholder[i]) {
        m->placeholder[i] = true;
        m->placeholders++;
    }
    return true;
}
static Node *import_item(Merge *m, Node *src, int category, int class_id) {
    int id = m->next++;
    if (!valid(id))
        fail(m, "item limit");
    Node *r = clone_node(m, src);
    m->category[id] = category;
    m->counts[category]++;
    remove_tag(r, "fAllowClimbing");
    remove_tag(r, "sBackpackWeightModifier");
    Node *h = child(r, "HeavyWeapon");
    if (h)
        h->tag = "HeavyGun";
    put(m, r, "bReliability", clamp((int)nearbyint((num(r, "bReliability") - 3.0) * 4 / 7), -4, 4));
    put(m, r, "bRepairEase", clamp(num(r, "bRepairEase"), -4, 4));
    int size = num(r, "ItemSize");
    if (size < 0 || size > 99)
        put(m, r, "ItemSize", size < 0 ? 0 : 34);
    else if (size > 34 && size < 99)
        put(m, r, "ItemSize", (int)nearbyint(1 + (clamp(size, 35, 74) - 35) * 33.0 / 39));
    int cool = clamp(num(r, "ubCoolness"), 1, 10);
    put(m, r, "BigGunList", 1);
    put(m, r, "NotInEditor", 0);
    put(m, r, "ubCoolness", cool);
    put(m, r, "usPrice", clamp(num(r, "usPrice"), cool * 250, INT_MAX));
    put(m, r, "ubClassIndex", class_id);
    const char *br[] = {"BR_NewInventory", "BR_UsedInventory", "BR_ROF"};
    for (int k = 0; k < 3; k++)
        put(m, r, br[k], clamp(num(r, br[k]), 1, INT_MAX));
    const char *name = trim(m, get(r, "szLongItemName")), *desc = trim(m, get(r, "szBRDesc")),
               *info = trim(m, get(r, "szItemDesc"));
    if (blank(name))
        name = trim(m, get(r, "szItemName"));
    if (blank(trim(m, get(r, "szBRName"))))
        set(m, r, "szBRName", name);
    if (blank(desc) || ja2c_strcasestr(desc, "not for sale") || ja2c_strcasestr(desc, "not buyable"))
        set(m, r, "szBRDesc", blank(info) ? name : info);
    put(m, r, "uiIndex", id);
    m->names[id] = canonical(m, get(r, "szItemName"), true);
    m->dst[ITEM].id[id] = push(m->dst[ITEM].root, r);
    return r;
}
static int lookup(Merge *m, const char *name, bool guns_only) {
    for (int i = m->next - 1; i > 0; i--)
        if (m->names[i] && SAME(name, m->names[i])) {
            Node *r = m->dst[ITEM].id[i];
            if (!guns_only || ((num(r, "usItemClass") & 254) && record(&m->dst[WEAPON], i, r)))
                return i;
        }
    return 0;
}
static int resolve(Merge *m, int id) {
    if (!valid(id) || m->excluded[id] || !m->source_names[id])
        return 0;
    return m->remap[id] ? m->remap[id] : lookup(m, m->source_names[id], false);
}
static int slot(Table *t) {
    for (int i = 0; i < LIMIT; i++)
        if (!t->id[i])
            return i;
    return -1;
}
static Magazine magazine(Node *r, int id) {
    return (Magazine){num(r, "ubCalibre"), num(r, "ubMagSize"), num(r, "ubAmmoType"), num(r, "ubMagType"),
                      id};
}
static bool standard(Arsenal *a, Magazine mag) {
    return mag.kind < 2 && mag.ammo >= 0 && mag.ammo < 256 && a->standard[mag.ammo];
}
static Pair *pair_for(Arsenal *a, int cal, int size) {
    for (int j = 0; j < a->nneeded; j++)
        if (a->needed[j].cal == cal && a->needed[j].size == size)
            return &a->needed[j];
    return NULL;
}
static int compare_pairs(const void *x, const void *y) {
    const Pair *a = x, *b = y;
    return a->cal != b->cal ? a->cal - b->cal : (a->size > b->size) - (a->size < b->size);
}
static void import_mag(Merge *m, Arsenal *a, Pair *p, Node *item, Node *src, Magazine mag) {
    Table *t = &m->dst[MAG];
    int index = slot(t);
    if (index < 0 || a->nmag >= LIMIT)
        fail(m, "magazine limit");
    Node *r = import_item(m, item, MAGS, index);
    put(m, r, "BR_NewInventory", 6);
    put(m, r, "BR_UsedInventory", 0);
    put(m, r, "BigGunList", 0);
    put(m, r, "SciFi", 0);
    put(m, r, "NewInv", 0);
    put(m, r, "AttachmentSystem", 0);
    put(m, r, "ItemSize", clamp(num(r, "ItemSize"), 0, 34));
    Node *n = t->id[index] = push(t->root, clone_node(m, src));
    put(m, n, "uiIndex", index);
    put(m, n, "ubCalibre", mag.cal);
    put(m, n, "ubMagSize", mag.size);
    put(m, n, "ubAmmoType", mag.ammo);
    put(m, n, "ubMagType", mag.kind);
    mag.id = m->next - 1;
    a->mags[a->nmag++] = mag;
    a->free_slots--;
    if (p->missing && standard(a, mag)) {
        p->missing = false;
        a->missing--;
    }
}

static bool named(const char *s) { return *s && ja2c_strcasecmp(s, "nothing") && ja2c_strcasecmp(s, "nada"); }
static void init_arsenal(Merge *m, Arsenal *a) {
    merge_types(m, CAL, m->cal);
    merge_types(m, AMMO, m->ammo);
    a->ball = -1;
    int fallback = -1;
    for (int i = 0; i < 256; i++) {
        Node *r = m->dst[AMMO].id[i];
        if (!r)
            continue;
        if (SAME(alias(m, get(r, "name"), false), "ball")) {
            if (a->ball < 0)
                a->ball = i;
            if (!num(r, "standardIssue"))
                put(m, r, "standardIssue", 1);
        }
        if (num(r, "standardIssue")) {
            a->standard[i] = true;
            if (fallback < 0)
                fallback = i;
        }
    }
    if (a->ball < 0)
        a->ball = fallback;
    heat_stats(a, &m->dst[WEAPON], 0);
    heat_stats(a, &m->src[WEAPON], 1);
    Node *transforms = parse(m, find_file(m, m->iov, "TableData/Items/Item_Transformations.xml"), "LIST");
    EACH(r, transforms) if (SAME(r->tag, "TRANSFORM")) for (int j = 1; j <= 10; j++) {
        int id = num(r, fmt(m, "usResult%d", j));
        if (valid(id) && id)
            m->excluded[id] = true;
    }
    for (int i = 0; i < LIMIT; i++) {
        if (!m->dst[MAG].id[i])
            a->free_slots++;
        Node *src = m->src[ITEM].id[i];
        if (src)
            m->source_names[i] = canonical(m, get(src, "szItemName"), true);
        Node *r = m->dst[ITEM].id[i];
        if (!r)
            continue;
        int type = num(r, "usItemClass");
        const char *name = canonical(m, get(r, "szItemName"), true);
        if ((type & 254) && record(&m->dst[WEAPON], i, r) && named(trim(m, get(r, "szItemName"))) &&
            lookup(m, name, true))
            m->duplicates++;
        m->names[i] = name;
        m->next = i + 1;
        if (i && type == 1024 && num(r, "ubCoolness") > 0) {
            Node *mag = record(&m->dst[MAG], i, r);
            if (mag)
                a->mags[a->nmag++] = magazine(mag, i);
        }
    }
    m->first = m->next = clamp(m->next, m->dst[WEAPON].high + 1, LIMIT);
}
static void import_weapons(Merge *m, Arsenal *a) {
    for (int i = 0; i <= m->src[ITEM].high; i++) {
        Node *r = m->src[ITEM].id[i];
        if (!(num(r, "usItemClass") & 254))
            continue;
        Node *w = record(&m->src[WEAPON], i, r);
        const char *name = trim(m, get(r, "szItemName"));
        if (!w || !named(name))
            continue;
        if (m->excluded[i]) {
            m->transforms++;
            continue;
        }
        if (skip_item(m, i))
            continue;
        int raw = num(w, "ubCalibre"), cal = raw > 0 ? mapped(m->cal, raw) : 0, size = num(w, "ubMagSize");
        if (cal < 0) {
            warn_import(m, "Skipping IoV gun %d (%s): unmapped calibre %d", i, name, raw);
            continue;
        }
        if (lookup(m, m->source_names[i], true))
            continue;
        Pair *p = pair_for(a, cal, size);
        bool missing = cal && !p;
        for (int j = 0; missing && j < a->nmag; j++) {
            Magazine mag = a->mags[j];
            if (mag.cal == cal && mag.size == size && standard(a, mag))
                missing = false;
        }
        int reserve = a->missing + missing;
        if (m->next + reserve >= LIMIT || reserve > a->free_slots)
            continue;
        if (cal && !p) {
            a->needed[a->nneeded++] = (Pair){cal, size, missing, NULL, NULL};
            a->missing = reserve;
        }
        int id = m->next;
        m->remap[i] = id;
        import_item(m, r, GUNS, id);
        w = clone_node(m, w);
        normalize_weapon(m, a, w, id, cal);
        m->dst[WEAPON].id[id] = push(m->dst[WEAPON].root, w);
        m->themes[id] = classify(m, r, cal);
    }
}
static void import_magazines(Merge *m, Arsenal *a) {
    for (int i = 0; i <= m->src[ITEM].high; i++) {
        Node *r = m->src[ITEM].id[i];
        if (num(r, "usItemClass") != 1024)
            continue;
        Node *src = record(&m->src[MAG], i, r);
        if (!src)
            continue;
        Magazine mag = magazine(src, 0);
        mag.cal = mapped(m->cal, mag.cal);
        mag.ammo = mapped(m->ammo, mag.ammo);
        Pair *p = pair_for(a, mag.cal, mag.size);
        if (!p || skip_item(m, i))
            continue;
        if (mag.kind < 2 && !p->item) {
            p->item = r;
            p->mag = src;
        }
        if (mag.ammo < 0 || mag.ammo >= 256 || mag.kind < 0 || mag.kind > 3)
            continue;
        int reserve = a->missing - (p->missing && standard(a, mag));
        for (int j = a->nmag - 1; j >= 0; j--) {
            Magazine b = a->mags[j];
            if (b.cal == mag.cal && b.size == mag.size && b.ammo == mag.ammo && b.kind == mag.kind) {
                m->remap[i] = b.id;
                break;
            }
        }
        if (!m->remap[i] && m->next + reserve < LIMIT && a->free_slots > reserve) {
            m->remap[i] = m->next;
            import_mag(m, a, p, r, src, mag);
        }
    }
    qsort(a->needed, a->nneeded, sizeof(Pair), compare_pairs);
    for (int j = 0; j < a->nneeded; j++) {
        Pair *p = &a->needed[j];
        if (!p->missing)
            continue;
        if (a->ball < 0) {
            for (int i = 0; i <= m->src[ITEM].high; i++) {
                int id = m->remap[i];
                if (!id || m->category[id] != GUNS)
                    continue;
                Node *w = m->dst[WEAPON].id[id];
                if (num(w, "ubCalibre") != p->cal || num(w, "ubMagSize") != p->size)
                    continue;
                Node *r = m->dst[ITEM].id[id];
                warn_import(m,
                            "Removing IoV gun %d (%s): no standard-issue magazine or ammo type for calibre "
                            "%d, size %d",
                            i, get(r, "szItemName"), p->cal, p->size);
                r->tag = w->tag = "";
                m->dst[ITEM].id[id] = m->dst[WEAPON].id[id] = NULL;
                m->category[id] = m->remap[i] = 0;
                m->names[id] = NULL;
                m->counts[GUNS]--;
            }
            continue;
        }
        if (!p->item) {
            p->item = node(m, "ITEM");
            put(m, p->item, "usItemClass", 1024);
            p->mag = node(m, "MAGAZINE");
        }
        import_mag(m, a, p, p->item, p->mag, (Magazine){p->cal, p->size, a->ball, 0, 0});
        const char *ammo = get(m->dst[AMMO].id[a->ball], "name");
        if (SAME(alias(m, ammo, false), "ball"))
            ammo = "Ball";
        const char *name =
            trim(m, fmt(m, "%s %drd %s", get(m->dst[CAL].id[p->cal], "AmmoCaliber"), p->size, ammo));
        Node *r = m->dst[ITEM].id[m->next - 1];
        set(m, r, "szItemName", name);
        set(m, r, "szLongItemName", name);
        set(m, r, "szBRName", name);
        m->names[m->next - 1] = canonical(m, name, true);
    }
}
static void import_classes(Merge *m, int table, int category, int mask) {
    Table *t = &m->dst[table];
    for (int i = 0; i <= m->src[ITEM].high && m->next < LIMIT; i++) {
        Node *r = m->src[ITEM].id[i];
        if (!(num(r, "usItemClass") & mask))
            continue;
        const char *name = m->source_names[i];
        Node *src = record(&m->src[table], i, r);
        if (!*name || lookup(m, name, false) || !src || skip_item(m, i))
            continue;
        int id = slot(t);
        if (id < 0)
            break;
        Node *row = t->id[id] = push(t->root, clone_node(m, src));
        remove_tag(row, "bIndoorModifier");
        put(m, row, "uiIndex", id);
        m->remap[i] = m->next;
        import_item(m, r, category, id);
    }
}
static void import_attachments(Merge *m) {
    Node *root = m->dst[ATT].root;
    /* Track attachment pairs in a bounded bitset, indexed by destination item. */
    unsigned char **pairs = alloc_bytes(m, LIMIT * sizeof(*pairs));
    int count = 0;
    EACH(r, root) {
        int x = num(r, "attachmentIndex"), y = num(r, "itemIndex");
        count++;
        if (!valid(x) || !valid(y))
            continue;
        if (!pairs[y])
            pairs[y] = alloc_bytes(m, LIMIT / 8);
        pairs[y][x / 8] |= 1u << (x % 8);
    }
    EACH(r, m->src[ATT].root) {
        if (count >= 29998)
            break;
        if (!SAME(r->tag, "ATTACHMENT") || (child(r, "NASOnly") && !SAME(trim(m, get(r, "NASOnly")), "0")))
            continue;
        int i = readnum(r, "attachmentIndex", -1), target = readnum(r, "itemIndex", -1);
        int y = resolve(m, target);
        if (!y || !valid(i) || !m->source_names[i] || m->excluded[i])
            continue;
        int x = resolve(m, i);
        if (!x) {
            Node *src = m->src[ITEM].id[i];
            if (!*m->source_names[i] || m->next >= LIMIT || (num(src, "usItemClass") & 4094) ||
                skip_item(m, i))
                continue;
            x = m->remap[i] = m->next;
            import_item(m, src, ATTACHMENTS, x);
        }
        if (!pairs[y])
            pairs[y] = alloc_bytes(m, LIMIT / 8);
        if (pairs[y][x / 8] & (1u << (x % 8)))
            continue;
        pairs[y][x / 8] |= 1u << (x % 8);
        count++;
        Node *c = push(root, clone_node(m, r));
        remove_tag(c, "NASOnly");
        put(m, c, "attachmentIndex", x);
        put(m, c, "itemIndex", y);
    }
    add(m, &m->report, fmt(m, "\"total_attachments\":%d,", count));
}
static void import_items(Merge *m) {
    Arsenal *a = alloc_bytes(m, sizeof *a);
    init_arsenal(m, a);
    import_weapons(m, a);
    import_magazines(m, a);
    import_classes(m, ARMOUR, ARMOURS, 2048);
    import_classes(m, EXPLOSIVE, EXPLOSIVES, 768);
    import_attachments(m);
    const char *refs[] = {"DefaultAttachment", "BloodiedItem", "DiscardedLauncherItem", "buddyitem",
                          "randomitem"};
    for (int i = 0; i < m->next; i++) {
        Node *r = m->dst[ITEM].id[i];
        if (!r)
            continue;
        m->valid[i] = num(r, "usItemClass") == 2 && record(&m->dst[WEAPON], i, r);
        if (i < m->first)
            continue;
        EACH(c, r) for (size_t k = 0; k < LENGTH(refs); k++) if (SAME(c->tag, refs[k])) {
            int id = number(c->text, 0);
            int dest = id > 0 ? resolve(m, id) : 0;
            if (dest)
                c->text = fmt(m, "%d", dest);
            else
                c->tag = "";
        }
    }
}
