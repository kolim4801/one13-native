#include "campaign_map_data.h"
#include "ja2c_json.h"

#include <string.h>

static int sector_index(const Ja2Json *value)
{
    if (value->type != JA2J_STR) return -1;
    const char *name = value->sval;
    const int row = name[0] - 'A';
    if (row < 0 || row >= JA2_TOWN_GRID || name[1] < '1' || name[1] > '9') return -1;
    int column = name[1] - '0';
    if (name[2]) {
        if (name[2] < '0' || name[2] > '9' || name[3]) return -1;
        column = 10 * column + name[2] - '0';
    }
    return column <= JA2_TOWN_GRID ? JA2_TOWN_GRID * row + column - 1 : -1;
}

static int integer(const Ja2Json *value, int minimum, int maximum)
{
    if (!value || value->type != JA2J_NUM || value->ival < minimum ||
        value->ival > maximum || value->nval != (double)value->ival)
        return -1;
    return (int)value->ival;
}

static bool read_town(const Ja2Json *entry, const Ja2Json *names, Ja2CampaignTowns *towns)
{
    const int id = integer(ja2_json_get(entry, "townId"), 1, JA2_TOWN_SLOTS - 1);
    if (id < 1 || (size_t)id >= names->len || towns->town[id].name[0]) return false;
    const Ja2Json *name = names->items[id];
    const Ja2Json *sectors = ja2_json_get(entry, "sectors");
    const Ja2Json *point = ja2_json_get(entry, "townPoint");
    const Ja2Json *militia = ja2_json_get(entry, "isMilitiaTrainingAllowed");
    if (name->type != JA2J_STR || !sectors || sectors->type != JA2J_ARR ||
        !sectors->len || !militia || militia->type != JA2J_BOOL)
        return false;
    const size_t length = strlen(name->sval);
    Ja2TownDefinition *town = &towns->town[id];
    town->x = integer(ja2_json_get(point, "x"), 0, 10 * JA2_TOWN_GRID);
    town->y = integer(ja2_json_get(point, "y"), 0, 10 * JA2_TOWN_GRID);
    if (!length || length >= sizeof town->name || town->x < 0 || town->y < 0) return false;
    memcpy(town->name, name->sval, length + 1);
    town->militia = militia->bval;
    for (size_t i = 0; i < sectors->len; ++i) {
        const int sector = sector_index(sectors->items[i]);
        if (sector < 0 || towns->sector[sector]) return false;
        towns->sector[sector] = (uint8_t)id;
    }
    return true;
}

bool ja2_campaign_towns_parse(const char *town_text, const char *name_text, Ja2CampaignTowns *out)
{
    Ja2Json *towns = ja2_json_parse_with_comments(town_text, NULL, 0);
    Ja2Json *names = ja2_json_parse_with_comments(name_text, NULL, 0);
    bool ok = towns && names && towns->type == JA2J_ARR && names->type == JA2J_ARR &&
        towns->len > 0 && towns->len < JA2_TOWN_SLOTS;
    Ja2CampaignTowns parsed = {0};
    for (size_t i = 0; ok && i < towns->len; ++i)
        ok = read_town(towns->items[i], names, &parsed);
    ja2_json_free(towns);
    ja2_json_free(names);
    if (ok) *out = parsed;
    return ok;
}

static int terrain_code(const Ja2Json *value)
{
    /* Stracciatella's default terrain vocabulary. Older mod files omit the mapping. */
    static const char *const code[] = {
        "X", "R", "P", "A", "S", "D", "W", "WT", "H", "G", "N", NULL, "E",
        "T", "F", "PR", "SR", "FR", "TR", "DR", "C", "HR", "CR", "AR", "WR"
    };
    if (value->type == JA2J_STR) {
        for (int i = 0; i <= JA2_MAP_TERRAIN_LAST; ++i)
            if (code[i] && strcmp(value->sval, code[i]) == 0) return i;
    }
    return -1;
}

static bool read_travel_grid(const Ja2Json *root, const char *key, unsigned height,
                             unsigned width, bool ratings, uint8_t *grid)
{
    const Ja2Json *rows = ja2_json_get(root, key);
    const Ja2Json *mapping = ja2_json_get(root, "mapping");
    if (!rows || rows->type != JA2J_ARR || rows->len != height) return false;
    for (unsigned y = 0; y < height; ++y) {
        const Ja2Json *row = rows->items[y];
        if (row->type != JA2J_ARR || row->len != width) return false;
        for (unsigned x = 0; x < width; ++x) {
            const Ja2Json *value = row->items[x];
            int kind = -1;
            if (ratings)
                kind = integer(value, 0, UINT8_MAX);
            else if (!mapping)
                kind = terrain_code(value);
            else if (value->type == JA2J_STR)
                kind = integer(ja2_json_get(mapping, value->sval), 0, JA2_MAP_TERRAIN_LAST);
            if (kind < 0) return false;
            grid[y * width + x] = (uint8_t)kind;
        }
    }
    return true;
}

bool ja2_campaign_travel_parse(const char *text, Ja2SectorTravel out[JA2_TOWN_GRID * JA2_TOWN_GRID])
{
    enum { side = JA2_TOWN_GRID, edges = side + 1 };
    uint8_t east[side * edges], south[edges * side], through[side * side], rating[side * side];
    Ja2Json *root = ja2_json_parse_with_comments(text, NULL, 0);
    const bool ok = root &&
        read_travel_grid(root, "traverseWE", side, edges, false, east) &&
        read_travel_grid(root, "traverseNS", edges, side, false, south) &&
        read_travel_grid(root, "traverseThrough", side, side, false, through) &&
        read_travel_grid(root, "travelRatings", side, side, true, rating);
    ja2_json_free(root);
    if (!ok) return false;
    for (int i = 0; i < side; ++i) {
        if (east[i * edges] != JA2_MAP_TERRAIN_EDGE ||
            east[i * edges + side] != JA2_MAP_TERRAIN_EDGE ||
            south[i] != JA2_MAP_TERRAIN_EDGE || south[side * side + i] != JA2_MAP_TERRAIN_EDGE)
            return false;
    }
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const int sector = y * side + x;
            out[sector] = (Ja2SectorTravel){
                south[sector], east[y * edges + x + 1], south[sector + side],
                east[y * edges + x], through[sector], rating[sector]
            };
        }
    }
    return true;
}
