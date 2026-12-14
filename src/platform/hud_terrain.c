#include "hud_terrain.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { TOKEN_SIZE = 64 };

typedef enum {
    RULE_STYLE, RULE_TILESET, RULE_MAP, RULE_STRATEGY_START, RULE_STRATEGY_POST, RULE_STRATEGY_SECTOR
} RuleKind;

typedef struct {
    RuleKind kind;
    char campaign[TOKEN_SIZE];
    char map[JA2_HUD_MAP_NAME_MAX];
    int index;
    char landscape[TOKEN_SIZE];
    char landmark[TOKEN_SIZE];
    Ja2HudExposure exposure;
    Ja2HudCommandPost post;
    size_t line;
} TerrainRule;

struct Ja2HudTerrainRules {
    TerrainRule *entries;
    size_t count;
};

typedef struct {
    const char *landscape;
    const char *landmark;
    Ja2HudExposure exposure;
} TerrainTheme;

#define SCENE(landscape, landmark) {landscape, landmark, JA2_HUD_EXPOSURE_UNKNOWN}
#define SHELTER(landscape, landmark) {landscape, landmark, JA2_HUD_EXPOSURE_SHELTERED}
#define CAVE(landscape, landmark) {landscape, landmark, JA2_HUD_EXPOSURE_CAVE}

/* Campaign Types.h traversability order. The extra UB text categories follow the JA2 entries. */
static const TerrainTheme strategic_terrain[] = {
    SCENE("town", NULL),                    /* TOWN */
    SCENE("plains", "road"),                /* ROAD */
    SCENE("plains", NULL),                  /* PLAINS */
    SCENE("desert", NULL),                  /* SAND */
    SCENE("forest", "sparse"),              /* SPARSE */
    SCENE("forest", "dense"),               /* DENSE */
    SCENE("swamp", NULL),                   /* SWAMP */
    SCENE("coast", "water"),                /* WATER */
    SCENE("mountains", "hills"),            /* HILLS */
    SCENE(NULL, NULL),                      /* GROUNDBARRIER */
    SCENE("coast", "north-south-river"),    /* NS_RIVER */
    SCENE("coast", "east-west-river"),      /* EW_RIVER */
    SCENE(NULL, NULL),                      /* EDGEOFWORLD */
    SCENE("tropics", NULL),                 /* TROPICS */
    SCENE("fields", NULL),                  /* FARMLAND */
    SCENE("plains", "road"),                /* PLAINS_ROAD */
    SCENE("forest", "sparse-road"),         /* SPARSE_ROAD */
    SCENE("fields", "road"),                /* FARMLAND_ROAD */
    SCENE("tropics", "road"),               /* TROPICS_ROAD */
    SCENE("forest", "dense-road"),          /* DENSE_ROAD */
    SCENE("coast", NULL),                   /* COASTAL */
    SCENE("mountains", "hill-road"),        /* HILLS_ROAD */
    SCENE("coast", "road"),                 /* COASTAL_ROAD */
    SCENE("desert", "road"),                /* SAND_ROAD */
    SCENE("swamp", "road"),                 /* SWAMP_ROAD */
    SCENE("military", "sam"),               /* SPARSE_SAM_SITE */
    SCENE("military", "sam"),               /* SAND_SAM_SITE */
    SCENE("military", "sam"),               /* TROPICS_SAM_SITE */
    SCENE("military", "sam"),               /* MEDUNA_SAM_SITE */
    SCENE("clinic", "hospital"),            /* CAMBRIA_HOSPITAL_SITE */
    SCENE("airfield", "airport"),           /* DRASSEN_AIRPORT_SITE */
    SCENE("airfield", "airport"),           /* MEDUNA_AIRPORT_SITE */
    SCENE("military", "sam"),               /* SAM_SITE */
    SCENE("military", "refuel"),            /* REFUEL_SITE */
    SHELTER("cellar", "rebel-hideout"),     /* REBEL_HIDEOUT */
    SHELTER("prison-dungeon", "dungeon"),    /* TIXA_DUNGEON */
    CAVE("cave", "creature-lair"),          /* CREATURE_LAIR */
    SHELTER("cellar", "orta"),              /* ORTA_BASEMENT */
    SHELTER("cellar", "tunnel"),            /* TUNNEL */
    SHELTER("cellar", "shelter"),           /* SHELTER */
    CAVE("cave", "abandoned-mine"),         /* ABANDONED_MINE */
    SHELTER("cellar", "final-complex"),     /* UB FINAL_COMPLEX */
    SCENE("military", "guard-post"),        /* UB GUARD_POST_TYPE */
    SCENE("ruins", "crash-site"),           /* UB CRASH_SITE_TYPE */
    SCENE("industry", "power-plant"),       /* UB POWER_PLANT_TYPE */
    SCENE("mountains", NULL),               /* UB MOUNTAINS_TYPE */
    SCENE(NULL, NULL)                       /* UB UNKNOWN_TYPE */
};

/* World Tileset Enums.h. Generic/placeholder IDs intentionally defer to sector terrain. */
static const TerrainTheme ja2_tilesets[] = {
    [1] = CAVE("cave", NULL),
    [2] = SCENE("desert", NULL),
    [3] = SCENE("forest", "lush"),
    [4] = SCENE("tropics", NULL),
    [5] = SCENE("mountains", NULL),
    [6] = SCENE("coast", NULL),
    [7] = SCENE("swamp", NULL),
    [8] = SCENE("fields", NULL),
    [9] = SCENE("town", "omerta"),
    [11] = SCENE("fields", "plantation"),
    [12] = SCENE("prison", "prison"),
    [13] = SCENE("clinic", "hospital"),
    [14] = SHELTER("cellar", NULL),
    [15] = SCENE("ruins", "burnt-forest"),
    [16] = SCENE("town", "lawless"),
    [17] = SCENE("airfield", "airstrip"),
    [18] = SCENE("town", "lawless"),
    [19] = SCENE("airfield", "abandoned-airstrip"),
    [20] = SHELTER("cellar", NULL),
    [21] = SCENE("town", "lawless"),
    [22] = SHELTER("prison-dungeon", "dungeon"),
    [23] = SCENE("town", "drassen"),
    [24] = SCENE("military", "sam"),
    [25] = SCENE("forest", "lush"),
    [26] = SCENE("military", "military-base"),
    [27] = SCENE("prison", "military-jail"),
    [28] = SCENE("military", "military-depot"),
    [29] = SCENE("town", "military-town"),
    [30] = SCENE("town", "school"),
    [31] = SCENE("town", "shops"),
    [32] = SCENE("town", "homes"),
    [33] = SCENE("town", "palace"),
    [34] = SCENE("military", "sam"),
    [35] = SCENE("industry", "grumm"),
    [36] = SCENE("industry", "grumm"),
    [37] = SCENE("town", "balime"),
    [38] = SCENE("town", "museum"),
    [39] = SCENE("military", "sam"),
    [40] = SCENE("industry", "orta"),
    [41] = SHELTER("cellar", "orta"),
    [42] = SCENE("swamp", "dead-trees"),
    [43] = SCENE("ruins", "scrapyard"),
    [44] = SCENE("prison", "prison"),
    [45] = SCENE("tropics", "military-town"),
    [46] = SCENE("town", "meduna"),
    [47] = SCENE("military", "sam"),
    [48] = SCENE("airfield", "airport"),
    [50] = SCENE("snow", "heavy"),
    [51] = SCENE("snow", "mixed"),
    [52] = SCENE("snow", "grass"),
    [53] = SCENE("town", "autumn"),
    [54] = SCENE("industry", "mining-town"),
    [55] = SCENE("industry", "power-plant"),
    [56] = SHELTER("cellar", "sewer"),
    [57] = SHELTER("cellar", "underground-complex"),
    [58] = SHELTER("cellar", "upper-complex"),
    [59] = SHELTER("cellar", "lowest-complex")
};

#undef SCENE
#undef SHELTER
#undef CAVE

static char ascii_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return (char)(c + ('a' - 'A'));
    return c;
}

static bool digit(char c)
{
    return c >= '0' && c <= '9';
}

static bool slug_character(char c)
{
    return (c >= 'a' && c <= 'z') || digit(c) || c == '-';
}

static bool slug(const char *token)
{
    size_t size = strlen(token);
    if (size == 0 || size >= TOKEN_SIZE || token[0] == '-')
        return false;
    for (size_t i = 0; i < size; ++i)
        if (!slug_character(token[i]))
            return false;
    return true;
}

bool ja2_hud_terrain_map_name(const char *name, char key[JA2_HUD_MAP_NAME_MAX],
                              int *x, int *y, int *depth)
{
    size_t length = name ? strlen(name) : 0;
    if (length < 6 || length >= JA2_HUD_MAP_NAME_MAX)
        return false;
    char lower[JA2_HUD_MAP_NAME_MAX];
    for (size_t i = 0; i <= length; ++i)
        lower[i] = ascii_lower(name[i]);
    if (strcmp(lower + length - 4, ".dat") != 0 || lower[0] < 'a' || lower[0] > 'p'
        || lower[1] < '1' || lower[1] > '9')
        return false;
    size_t pos = 2;
    int column = lower[1] - '0';
    if (digit(lower[pos]))
        column = 10 * column + lower[pos++] - '0';
    if (column > 16)
        return false;

    int level = 0;
    size_t suffix_end = length - 4;
    if (lower[pos] == '_' && lower[pos + 1] == 'b' && digit(lower[pos + 2])) {
        level = lower[pos + 2] - '0';
        if (level < 1 || level > 3)
            return false;
        pos += 3;
    }
    while (pos < suffix_end) {
        if (lower[pos++] != '_' || !slug_character(lower[pos]))
            return false;
        while (pos < suffix_end && slug_character(lower[pos]))
            ++pos;
    }
    if (key)
        memcpy(key, lower, length + 1);
    if (x)
        *x = column;
    if (y)
        *y = lower[0] - 'a' + 1;
    if (depth)
        *depth = level;
    return true;
}

static int compare_rule(const void *left, const void *right)
{
    const TerrainRule *a = left, *b = right;
    int campaign = strcmp(a->campaign, b->campaign);
    if (campaign != 0)
        return campaign;
    if (a->kind != b->kind)
        return (int)a->kind - (int)b->kind;
    if (a->kind == RULE_TILESET || a->kind == RULE_STRATEGY_POST || a->kind == RULE_STRATEGY_SECTOR)
        return (a->index > b->index) - (a->index < b->index);
    return strcmp(a->map, b->map);
}

static bool parse_tileset(const char *token, int *tileset)
{
    int value = 0;
    if (!*token)
        return false;
    for (; *token; ++token) {
        if (!digit(*token) || value > (INT_MAX - (*token - '0')) / 10)
            return false;
        value = value * 10 + (*token - '0');
    }
    *tileset = value;
    return true;
}

static bool parse_exposure(const char *token, Ja2HudExposure *exposure)
{
    static const char *const names[] = { "auto", "surface", "sheltered", "cave" };
    for (size_t i = 0; i < sizeof(names) / sizeof(*names); ++i) {
        if (strcmp(token, names[i]) == 0) {
            *exposure = (Ja2HudExposure)i;
            return true;
        }
    }
    return false;
}

static bool parse_post(const char *token, Ja2HudCommandPost *post)
{
    static const char *const names[JA2_HUD_POST_COUNT] = {
        "hq", "tent", "town", "cave", "bunker", "helicopter", "parachute", "plane",
        "helicopter-crash", "ground"
    };
    for (unsigned i = 0; i < JA2_HUD_POST_COUNT; ++i) {
        if (strcmp(token, names[i]) == 0) {
            *post = (Ja2HudCommandPost)i;
            return true;
        }
    }
    return false;
}

static int strategy_sector_index(int x, int y, int depth, Ja2HudCommandPost post)
{
    return (((depth * 16 + y - 1) * 16) + x - 1) * JA2_HUD_POST_COUNT + (int)post;
}

static bool parse_rule(char *line, size_t number, TerrainRule *rule)
{
    const char *tokens[6];
    size_t count = 0;
    while (*line) {
        line += strspn(line, " \t\r");
        if (*line == '#' || *line == '\0')
            break;
        if (count == sizeof(tokens) / sizeof(*tokens))
            return false;
        tokens[count++] = line;
        line += strcspn(line, " \t\r");
        if (*line)
            *line++ = '\0';
    }
    if (count == 0)
        return true;
    if (count < 3 || !slug(tokens[1]))
        return false;

    if (strcmp(tokens[0], "style") == 0) {
        if (count != 3 || !slug(tokens[2]))
            return false;
        rule->kind = RULE_STYLE;
        strcpy(rule->landscape, tokens[2]);
    } else if (strcmp(tokens[0], "strategy-start") == 0) {
        if (count != 3 || !parse_post(tokens[2], &rule->post) || rule->post < JA2_HUD_POST_HELICOPTER)
            return false;
        rule->kind = RULE_STRATEGY_START;
    } else if (strcmp(tokens[0], "strategy-post") == 0) {
        if (count != 4 || !parse_post(tokens[2], &rule->post) || !slug(tokens[3]))
            return false;
        rule->kind = RULE_STRATEGY_POST;
        rule->index = rule->post;
        strcpy(rule->landscape, tokens[3]);
    } else if (strcmp(tokens[0], "strategy-sector") == 0) {
        int x, y, depth;
        if (count != 5 || !ja2_hud_terrain_map_name(tokens[2], NULL, &x, &y, &depth) ||
            !parse_post(tokens[3], &rule->post) || rule->post <= JA2_HUD_POST_HQ ||
            rule->post >= JA2_HUD_POST_HELICOPTER || !slug(tokens[4]))
            return false;
        const char *suffix = strchr(tokens[2], '_');
        if (suffix && (depth == 0 || suffix[3] != '.'))
            return false;
        rule->kind = RULE_STRATEGY_SECTOR;
        rule->index = strategy_sector_index(x, y, depth, rule->post);
        strcpy(rule->landscape, tokens[4]);
    } else {
        if (count != 6 || !slug(tokens[3])
            || (strcmp(tokens[4], "-") != 0 && !slug(tokens[4]))
            || !parse_exposure(tokens[5], &rule->exposure))
            return false;
        if (strcmp(tokens[0], "sector") == 0) {
            rule->kind = RULE_MAP;
            if (!ja2_hud_terrain_map_name(tokens[2], rule->map, NULL, NULL, NULL))
                return false;
        } else if (strcmp(tokens[0], "tileset") == 0) {
            rule->kind = RULE_TILESET;
            if (!parse_tileset(tokens[2], &rule->index))
                return false;
        } else {
            return false;
        }
        strcpy(rule->landscape, tokens[3]);
        if (strcmp(tokens[4], "-") != 0)
            strcpy(rule->landmark, tokens[4]);
    }
    strcpy(rule->campaign, tokens[1]);
    rule->line = number;
    return true;
}

Ja2HudTerrainRules *ja2_hud_terrain_parse_rules(const char *text, size_t size, size_t *bad_line)
{
    if (bad_line)
        *bad_line = 0;
    if (!text || size > JA2_HUD_RULES_MAX_BYTES || memchr(text, '\0', size))
        return NULL;
    Ja2HudTerrainRules *rules = calloc(1, sizeof(*rules));
    char *copy = malloc(size + 1);
    if (!rules || !copy)
        goto invalid;
    memcpy(copy, text, size);
    copy[size] = '\0';
    size_t capacity = 0;
    size_t number = 1;
    for (char *line = copy; line;) {
        char *next = strchr(line, '\n');
        if (next)
            *next++ = '\0';
        TerrainRule rule = {0};
        if (!parse_rule(line, number, &rule)) {
            if (bad_line)
                *bad_line = number;
            goto invalid;
        }
        if (rule.line) {
            if (capacity == rules->count) {
                capacity = capacity ? capacity * 2 : 16;
                TerrainRule *entries = realloc(rules->entries, capacity * sizeof(*entries));
                if (!entries)
                    goto invalid;
                rules->entries = entries;
            }
            rules->entries[rules->count++] = rule;
        }
        line = next;
        ++number;
    }
    if (rules->count > 1)
        qsort(rules->entries, rules->count, sizeof(*rules->entries), compare_rule);
    for (size_t i = 1; i < rules->count; ++i) {
        const TerrainRule *a = &rules->entries[i - 1], *b = &rules->entries[i];
        if (compare_rule(a, b) == 0) {
            if (bad_line)
                *bad_line = a->line > b->line ? a->line : b->line;
            goto invalid;
        }
    }
    free(copy);
    return rules;

invalid:
    free(copy);
    ja2_hud_terrain_free_rules(rules);
    return NULL;
}

void ja2_hud_terrain_free_rules(Ja2HudTerrainRules *rules)
{
    if (rules) {
        free(rules->entries);
        free(rules);
    }
}

static const TerrainRule *find_rule(const Ja2HudTerrainRules *rules, const char *campaign,
                                   RuleKind kind, int index, const char *map)
{
    if (!rules || !rules->count || !campaign || strlen(campaign) >= TOKEN_SIZE)
        return NULL;
    TerrainRule key = { .kind = kind, .index = index };
    strcpy(key.campaign, campaign);
    if (map)
        strcpy(key.map, map);
    return bsearch(&key, rules->entries, rules->count, sizeof(*rules->entries), compare_rule);
}

static const TerrainTheme *builtin_tileset(const Ja2HudTerrainContext *input)
{
    if (!input->campaign || input->tileset < 0)
        return NULL;
    unsigned id = (unsigned)input->tileset;
    if (input->tileset_space == JA2_HUD_TILESETS_UB) {
        /* These three named UB tilesets also use the original snow art. */
        if (input->stock_ub_snow && id >= 50 && id <= 52)
            return &ja2_tilesets[id];
        /* UB shares 0–19 except temporary slot 14. */
        if (strcmp(input->campaign, "tracona-ub") != 0 || id >= 20 || id == 14)
            return NULL;
    } else if (strcmp(input->campaign, "ja2-113") != 0) {
        return NULL;
    }
    if (id >= sizeof(ja2_tilesets) / sizeof(*ja2_tilesets))
        return NULL;
    if (!ja2_tilesets[id].landscape && !ja2_tilesets[id].landmark)
        return NULL;
    return &ja2_tilesets[id];
}

static void apply_light(Ja2HudTerrainTheme *theme, const Ja2HudTerrainContext *input)
{
    const bool outside = theme->exposure == JA2_HUD_EXPOSURE_SURFACE;
    int ambient = outside ? input->outdoor_light : input->map_light;
    if (ambient > 0) {
        /* NORMAL_LIGHTLEVEL_DAY and NORMAL_LIGHTLEVEL_NIGHT in environment.h. */
        int span = ambient < 3 ? 0 : ambient > 12 ? 9 : ambient - 3;
        theme->night_mix = (unsigned)(span * 255 + 4) / 9;
        theme->light = outside ? JA2_HUD_LIGHT_OUTDOOR : JA2_HUD_LIGHT_MAP;
    }
    theme->weather = outside ? input->weather : JA2_HUD_WEATHER_UNKNOWN;
}

Ja2HudTerrainTheme ja2_hud_terrain_command_post(const Ja2HudTerrainRules *rules, const char *campaign,
    const Ja2HudPostLocation *location, int ambient_light, Ja2HudWeather weather)
{
    static const char *const tokens[JA2_HUD_POST_COUNT] = {
        "strategy-hq", "strategy-tent", "strategy-town", "strategy-cave", "strategy-bunker",
        "strategy-helicopter", "strategy-parachute", "strategy-plane",
        "strategy-helicopter-crash", "strategy-ground"
    };
    Ja2HudCommandPost post = location && (unsigned)location->post < JA2_HUD_POST_COUNT ?
        location->post : JA2_HUD_POST_HQ;
    const TerrainRule *start = location && location->insertion ?
        find_rule(rules, campaign, RULE_STRATEGY_START, -1, NULL) : NULL;
    if (start)
        post = start->post;
    const TerrainRule *scenery = NULL;
    if (location && !location->insertion && post > JA2_HUD_POST_HQ && post < JA2_HUD_POST_HELICOPTER &&
        location->x >= 1 && location->x <= 16 && location->y >= 1 && location->y <= 16 &&
        location->depth >= 0 && location->depth <= 3) {
        const int index = strategy_sector_index(location->x, location->y, location->depth, post);
        scenery = find_rule(rules, campaign, RULE_STRATEGY_SECTOR, index, NULL);
    }
    if (!scenery)
        scenery = find_rule(rules, campaign, RULE_STRATEGY_POST, post, NULL);
    Ja2HudTerrainTheme theme = {
        .landscape = scenery ? scenery->landscape : tokens[post],
        .source = JA2_HUD_THEME_COMMAND_POST,
        .exposure = post == JA2_HUD_POST_TENT ? JA2_HUD_EXPOSURE_SURFACE :
                    post == JA2_HUD_POST_CAVE ? JA2_HUD_EXPOSURE_CAVE : JA2_HUD_EXPOSURE_SHELTERED
    };
    const TerrainRule *style = find_rule(rules, campaign, RULE_STYLE, -1, NULL);
    if (style)
        theme.style = style->landscape;
    const Ja2HudTerrainContext light = {
        .outdoor_light = ambient_light, .map_light = ambient_light, .weather = weather
    };
    apply_light(&theme, &light);
    if (post == JA2_HUD_POST_TOWN)
        theme.weather = weather;
    return theme;
}

Ja2HudTerrainTheme ja2_hud_terrain_resolve(const Ja2HudTerrainRules *rules, const Ja2HudTerrainContext *input)
{
    Ja2HudTerrainTheme result = { .landscape = "neutral" };
    if (!input)
        return result;
    const TerrainRule *style = find_rule(rules, input->campaign, RULE_STYLE, -1, NULL);
    if (style)
        result.style = style->landscape;
    if (!input->accessible || input->x < 1 || input->x > 16 || input->y < 1 || input->y > 16
        || input->depth < 0 || input->depth > 3)
        return result;

    char map[JA2_HUD_MAP_NAME_MAX] = {0};
    int x, y, depth;
    if (input->map_file
        && (!ja2_hud_terrain_map_name(input->map_file, map, &x, &y, &depth) || x != input->x
            || y != input->y || depth != input->depth))
        return result;

    TerrainTheme base = {0};
    int terrain = input->terrain;
    if (terrain >= 0 && (size_t)terrain < sizeof(strategic_terrain) / sizeof(*strategic_terrain)) {
        const TerrainTheme *row = &strategic_terrain[terrain];
        /* A surface traversal category cannot identify a corresponding basement. */
        if (input->depth == 0 || row->exposure != JA2_HUD_EXPOSURE_UNKNOWN)
            base = *row;
    }

    TerrainTheme chosen = base;
    if (base.landscape || base.landmark)
        result.source = JA2_HUD_THEME_TERRAIN;
    const TerrainRule *rule = map[0] ? find_rule(rules, input->campaign, RULE_MAP, -1, map) : NULL;
    if (rule) {
        result.source = JA2_HUD_THEME_MAP;
    } else if (input->tileset >= 0) {
        rule = find_rule(rules, input->campaign, RULE_TILESET, input->tileset, NULL);
        if (rule) {
            result.source = JA2_HUD_THEME_CAMPAIGN_TILESET;
        } else {
            const TerrainTheme *builtin = builtin_tileset(input);
            if (builtin) {
                chosen = *builtin;
                result.source = JA2_HUD_THEME_BUILTIN_TILESET;
            }
        }
    }
    if (rule) {
        chosen.landscape = rule->landscape;
        chosen.landmark = rule->landmark[0] ? rule->landmark : NULL;
        chosen.exposure = rule->exposure;
    }

    result.exposure = input->exposure != JA2_HUD_EXPOSURE_UNKNOWN ? input->exposure : chosen.exposure;
    if (input->depth > 0 && result.exposure != JA2_HUD_EXPOSURE_CAVE)
        result.exposure = JA2_HUD_EXPOSURE_SHELTERED;
    if (result.exposure == JA2_HUD_EXPOSURE_UNKNOWN)
        result.exposure = JA2_HUD_EXPOSURE_SURFACE;
    result.landmark = chosen.landmark;
    if (chosen.landscape)
        result.landscape = chosen.landscape;
    else if (base.landscape)
        result.landscape = base.landscape;
    else if (result.exposure == JA2_HUD_EXPOSURE_CAVE)
        result.landscape = "cave";
    else if (result.exposure == JA2_HUD_EXPOSURE_SHELTERED)
        result.landscape = "cellar";

    if (result.source == JA2_HUD_THEME_NEUTRAL && strcmp(result.landscape, "neutral") != 0)
        result.source = JA2_HUD_THEME_TERRAIN;
    apply_light(&result, input);
    return result;
}

static uint32_t read_le_u32(const unsigned char *data)
{
    return (uint32_t)data[0] | (uint32_t)data[1] << 8 | (uint32_t)data[2] << 16 | (uint32_t)data[3] << 24;
}

bool ja2_hud_terrain_map_header(const unsigned char *data, size_t size, size_t file_size,
                                Ja2HudMapHeader *header)
{
    if (!data || !header || size < 17)
        return false;
    /* The on-disk major version is a positive IEEE 754 little-endian float, 4.0–7.0. */
    const uint32_t major = read_le_u32(data);
    if (major < UINT32_C(0x40800000) || major > UINT32_C(0x40e00000))
        return false;

    const bool has_dimensions = major == UINT32_C(0x40e00000);
    const size_t base = has_dimensions ? 13 : 5;
    if (size < base + 12)
        return false;
    uint32_t rows = has_dimensions ? read_le_u32(data + 5) : 160;
    uint32_t columns = has_dimensions ? read_le_u32(data + 9) : 160;
    if (rows == 0 || rows > 2000 || columns == 0 || columns > 2000)
        return false;

    uint32_t tileset = read_le_u32(data + base + 4);
    if (tileset > INT_MAX || file_size < base + 12 + rows * columns * 6)
        return false;
    *header = (Ja2HudMapHeader) {
        .tileset = (int)tileset, .rows = (int)rows, .columns = (int)columns,
        .saved_ambient = (read_le_u32(data + base) & 0x80) != 0
    };
    return true;
}
