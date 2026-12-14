#include "hud_terrain.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

static void check_resolution(void)
{
    const char manifest[] =
        "# JA2 terrain themes 1\r\n"
        "style tc-night-ops blue-steel\r\n"
        "sector tc-night-ops A9_a.DAT tropics sam surface\n"
        "sector tc-night-ops A9_b1.DAT cellar shelter sheltered\n"
        "tileset tc-night-ops 50 forest burnt surface\n";
    size_t bad_line = 999;
    Ja2HudTerrainRules *rules = ja2_hud_terrain_parse_rules(manifest, sizeof(manifest) - 1, &bad_line);
    assert(rules && bad_line == 0);

    Ja2HudTerrainContext input = {
        .campaign = "tc-night-ops", .map_file = "a9_A.dat", .tileset = 50, .terrain = 4,
        .x = 9, .y = 1, .depth = 0, .accessible = true,
        .exposure = JA2_HUD_EXPOSURE_SURFACE, .outdoor_light = 8, .map_light = -1,
        .weather = JA2_HUD_WEATHER_THUNDER
    };
    Ja2HudTerrainTheme theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_MAP && strcmp(theme.style, "blue-steel") == 0);
    assert(strcmp(theme.landscape, "tropics") == 0 && strcmp(theme.landmark, "sam") == 0);
    assert(theme.light == JA2_HUD_LIGHT_OUTDOOR && theme.night_mix == 142);
    assert(theme.weather == JA2_HUD_WEATHER_THUNDER);

    input.map_file = "A9.dat";
    input.weather = JA2_HUD_WEATHER_RAIN;
    input.outdoor_light = 3;
    theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_CAMPAIGN_TILESET && strcmp(theme.landscape, "forest") == 0);
    assert(theme.weather == JA2_HUD_WEATHER_RAIN && theme.night_mix == 0);

    input.tileset = -1;
    input.weather = JA2_HUD_WEATHER_UNKNOWN;
    theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landscape, "forest") == 0);
    assert(theme.weather == JA2_HUD_WEATHER_UNKNOWN);

    input.map_file = "A9_b1.DAT";
    input.depth = 1;
    input.weather = JA2_HUD_WEATHER_THUNDER;
    input.map_light = 12;
    theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_MAP && strcmp(theme.landscape, "cellar") == 0);
    assert(theme.exposure == JA2_HUD_EXPOSURE_SHELTERED && theme.weather == JA2_HUD_WEATHER_UNKNOWN);
    assert(theme.light == JA2_HUD_LIGHT_MAP && theme.night_mix == 255);

    input.map_file = "H10.DAT";  /* Placeholder for an inaccessible sector. */
    theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_NEUTRAL && theme.light == JA2_HUD_LIGHT_UNKNOWN);

    input.map_file = NULL;
    input.accessible = false;
    theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_NEUTRAL && strcmp(theme.landscape, "neutral") == 0);
    ja2_hud_terrain_free_rules(rules);
}

static void check_builtin_fallback(void)
{
    Ja2HudTerrainContext input = {
        .campaign = "ja2-113", .map_file = "A9.dat", .tileset = 50, .terrain = 2,
        .x = 9, .y = 1, .accessible = true, .outdoor_light = 12, .map_light = -1
    };
    Ja2HudTerrainTheme theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_BUILTIN_TILESET && strcmp(theme.landscape, "snow") == 0);

    input.tileset_space = JA2_HUD_TILESETS_UB;
    input.campaign = "tracona-ub";
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landscape, "plains") == 0);

    input.campaign = "ub-shady-job";
    input.stock_ub_snow = true;
    for (input.tileset = 50; input.tileset <= 52; ++input.tileset) {
        theme = ja2_hud_terrain_resolve(NULL, &input);
        assert(theme.source == JA2_HUD_THEME_BUILTIN_TILESET && strcmp(theme.landscape, "snow") == 0);
    }
    const char custom[] = "tileset ub-shady-job 50 mountains - surface";
    Ja2HudTerrainRules *rules = ja2_hud_terrain_parse_rules(custom, sizeof(custom) - 1, NULL);
    assert(rules);
    input.tileset = 50;
    theme = ja2_hud_terrain_resolve(rules, &input);
    assert(theme.source == JA2_HUD_THEME_CAMPAIGN_TILESET && strcmp(theme.landscape, "mountains") == 0);
    ja2_hud_terrain_free_rules(rules);
    input.stock_ub_snow = false;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landscape, "plains") == 0);

    input.tileset_space = JA2_HUD_TILESETS_JA2;
    input.campaign = "new-mod";
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landscape, "plains") == 0);

    input.tileset = 0;
    input.campaign = "ja2-113";
    input.terrain = 29;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landmark, "hospital") == 0);
    assert(strcmp(theme.landscape, "clinic") == 0);

    input.terrain = 30;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landscape, "airfield") == 0);
    input.tileset = 48;
    input.terrain = 2;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_BUILTIN_TILESET && strcmp(theme.landscape, "airfield") == 0);
    assert(strcmp(theme.landmark, "airport") == 0);
    input.tileset = 24;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_BUILTIN_TILESET && strcmp(theme.landscape, "military") == 0);
    assert(strcmp(theme.landmark, "sam") == 0);
    input.campaign = "tc-renegade-republic";
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_TERRAIN && strcmp(theme.landscape, "plains") == 0);
}

static void check_sheltered_and_unknown_sceneries(void)
{
    Ja2HudTerrainContext input = {
        .campaign = "ja2-113", .map_file = "J9_b1.dat", .tileset = 22, .terrain = 2,
        .x = 9, .y = 10, .depth = 1, .accessible = true,
        .outdoor_light = 3, .map_light = 12, .weather = JA2_HUD_WEATHER_THUNDER
    };
    Ja2HudTerrainTheme theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(strcmp(theme.landscape, "prison-dungeon") == 0);
    assert(theme.light == JA2_HUD_LIGHT_MAP && theme.night_mix == 255);
    assert(theme.weather == JA2_HUD_WEATHER_UNKNOWN && theme.exposure == JA2_HUD_EXPOSURE_SHELTERED);

    input.map_file = "J9.dat";
    input.depth = 0;
    input.tileset = 12;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(strcmp(theme.landscape, "prison") == 0);
    assert(theme.light == JA2_HUD_LIGHT_OUTDOOR && theme.night_mix == 0);
    assert(theme.weather == JA2_HUD_WEATHER_THUNDER);

    input.campaign = "unmapped-campaign";
    input.terrain = -1;
    input.outdoor_light = 8;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_NEUTRAL && strcmp(theme.landscape, "neutral") == 0);
    assert(theme.light == JA2_HUD_LIGHT_OUTDOOR && theme.night_mix == 142);
    assert(theme.weather == JA2_HUD_WEATHER_THUNDER);

    input.accessible = false;
    theme = ja2_hud_terrain_resolve(NULL, &input);
    assert(theme.source == JA2_HUD_THEME_NEUTRAL && theme.light == JA2_HUD_LIGHT_UNKNOWN);
    assert(theme.weather == JA2_HUD_WEATHER_UNKNOWN);
}

static void check_command_posts(void)
{
    const char manifest[] =
        "strategy-start my-mod parachute\n"
        "strategy-post my-mod parachute custom-jump\n"
        "strategy-post my-mod town remote-garrison\n"
        "strategy-post my-mod tent mountain-camp\n"
        "strategy-sector my-mod H7.DAT tent snowy-camp\n"
        "strategy-sector my-mod H7_b1.dat cave closed-shelter\n"
        "strategy-start ground-mod ground\n"
        "strategy-post ground-mod ground supply-road\n"
        "strategy-start airport-mod plane\n"
        "strategy-post airport-mod plane airport-flight\n"
        "strategy-post ub-mod helicopter-crash mountain-crash\n";
    Ja2HudTerrainRules *rules = ja2_hud_terrain_parse_rules(manifest, sizeof(manifest) - 1, NULL);
    assert(rules);
    Ja2HudPostLocation spot = {.post = JA2_HUD_POST_HQ};
    Ja2HudTerrainTheme theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 3, JA2_HUD_WEATHER_RAIN);
    assert(theme.source == JA2_HUD_THEME_COMMAND_POST && !strcmp(theme.landscape, "strategy-hq"));
    assert(theme.weather == JA2_HUD_WEATHER_UNKNOWN && theme.night_mix == 0);
    spot.insertion = true;
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "custom-jump"));
    spot.post = JA2_HUD_POST_HELICOPTER;
    theme = ja2_hud_terrain_command_post(rules, "airport-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "airport-flight"));
    theme = ja2_hud_terrain_command_post(rules, "ground-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "supply-road"));
    spot.post = JA2_HUD_POST_HELICOPTER_CRASH;
    theme = ja2_hud_terrain_command_post(rules, "ub-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "mountain-crash"));
    spot.insertion = false;
    spot.post = JA2_HUD_POST_TOWN;
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 12, JA2_HUD_WEATHER_RAIN);
    assert(!strcmp(theme.landscape, "remote-garrison") && theme.night_mix == 255);
    assert(theme.weather == JA2_HUD_WEATHER_RAIN && theme.exposure == JA2_HUD_EXPOSURE_SHELTERED);
    spot.post = JA2_HUD_POST_BUNKER;
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 6, JA2_HUD_WEATHER_RAIN);
    assert(!strcmp(theme.landscape, "strategy-bunker") && theme.weather == JA2_HUD_WEATHER_UNKNOWN);
    spot = (Ja2HudPostLocation){.post = JA2_HUD_POST_TENT, .x = 7, .y = 8, .depth = 0};
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 12, JA2_HUD_WEATHER_RAIN);
    assert(!strcmp(theme.landscape, "snowy-camp") && theme.night_mix == 255);
    assert(theme.weather == JA2_HUD_WEATHER_RAIN && theme.exposure == JA2_HUD_EXPOSURE_SURFACE);
    theme = ja2_hud_terrain_command_post(rules, "other-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "strategy-tent"));
    spot.insertion = true;
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "custom-jump"));
    spot.insertion = false;
    spot.x = 8;
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 3, JA2_HUD_WEATHER_CLEAR);
    assert(!strcmp(theme.landscape, "mountain-camp"));
    spot = (Ja2HudPostLocation){.post = JA2_HUD_POST_CAVE, .x = 7, .y = 8, .depth = 1};
    theme = ja2_hud_terrain_command_post(rules, "my-mod", &spot, 6, JA2_HUD_WEATHER_RAIN);
    assert(!strcmp(theme.landscape, "closed-shelter") && theme.weather == JA2_HUD_WEATHER_UNKNOWN);
    ja2_hud_terrain_free_rules(rules);
}

static void check_manifest_rejects_bad_rows(void)
{
    const char duplicate[] = "sector my-mod A9_a.DAT forest - auto\nsector my-mod a9_A.dat snow - auto";
    const char traversal[] = "tileset my-mod 4 ../forest - auto";
    const char bad_number[] = "tileset my-mod -1 swamp - auto";
    const char bad_sector[] = "strategy-sector my-mod H7_b1_a.dat cave closed-shelter";
    const char bad_sector_post[] = "strategy-sector my-mod H7.dat plane airport-flight";
    const char duplicate_sector[] =
        "strategy-sector my-mod H7.DAT tent snowy-camp\nstrategy-sector my-mod h7.dat tent mountain-camp";
    const char extra[] = "style my-mod bronze extra";
    const char invalid[] = "style my-mod br\0onze";
    size_t line = 0;
    assert(!ja2_hud_terrain_parse_rules(duplicate, sizeof(duplicate) - 1, &line) && line == 2);
    assert(!ja2_hud_terrain_parse_rules(traversal, sizeof(traversal) - 1, &line) && line == 1);
    assert(!ja2_hud_terrain_parse_rules(bad_number, sizeof(bad_number) - 1, &line) && line == 1);
    assert(!ja2_hud_terrain_parse_rules(bad_sector, sizeof(bad_sector) - 1, &line) && line == 1);
    assert(!ja2_hud_terrain_parse_rules(bad_sector_post, sizeof(bad_sector_post) - 1, &line) && line == 1);
    assert(!ja2_hud_terrain_parse_rules(duplicate_sector, sizeof(duplicate_sector) - 1, &line) && line == 2);
    assert(!ja2_hud_terrain_parse_rules(extra, sizeof(extra) - 1, &line) && line == 1);
    assert(!ja2_hud_terrain_parse_rules(invalid, sizeof(invalid) - 1, &line));
}

static void check_map_inventory_parsing(void)
{
    char name[JA2_HUD_MAP_NAME_MAX];
    int x, y, depth;
    assert(ja2_hud_terrain_map_name("P16_b3_a.DAT", name, &x, &y, &depth));
    assert(x == 16 && y == 16 && depth == 3 && strcmp(name, "p16_b3_a.dat") == 0);
    assert(!ja2_hud_terrain_map_name("P17_b3_a.DAT", name, &x, &y, &depth));
    assert(!ja2_hud_terrain_map_name("A9_b0.DAT", name, &x, &y, &depth));
    assert(!ja2_hud_terrain_map_name("A09.DAT", name, &x, &y, &depth));
    assert(!ja2_hud_terrain_map_name("MAPS/A9.DAT", name, &x, &y, &depth));

    Ja2HudMapHeader parsed;
    const unsigned char old_header[] = {
        0, 0, 0xc0, 0x40, 26, 0x80, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 0
    };
    const unsigned char large_header[] = {
        0, 0, 0xe0, 0x40, 31, 0x58, 2, 0, 0, 0x90, 1, 0, 0, 0, 0, 0, 0,
        78, 0, 0, 0, 0, 0, 0, 0
    };
    assert(ja2_hud_terrain_map_header(old_header, sizeof(old_header), 153617, &parsed));
    assert(parsed.rows == 160 && parsed.columns == 160 && parsed.tileset == 24 && parsed.saved_ambient);
    assert(ja2_hud_terrain_map_header(large_header, sizeof(large_header), 1440025, &parsed));
    assert(parsed.rows == 600 && parsed.columns == 400 && parsed.tileset == 78 && !parsed.saved_ambient);
    assert(!ja2_hud_terrain_map_header(large_header, sizeof(large_header) - 1, 1440025, &parsed));
    assert(!ja2_hud_terrain_map_header(large_header, sizeof(large_header), 1440024, &parsed));
}

int main(void)
{
    check_resolution();
    check_builtin_fallback();
    check_sheltered_and_unknown_sceneries();
    check_command_posts();
    check_manifest_rejects_bad_rows();
    check_map_inventory_parsing();
    return 0;
}
