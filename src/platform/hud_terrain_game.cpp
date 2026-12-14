#include "hud_terrain_vfs.h"
#include "hud_art.h"

#include "Types.h"
#include "Campaign Types.h"
#include "GameSettings.h"
#include "Map Information.h"
#include "Map Screen Interface Map.h"
#include "Tactical Save.h"
#include "environment.h"
#include "lighting.h"
#include "strategicmap.h"
#include "worlddef.h"
#ifdef JA2UBMAPS
#include "WorldDat.h"
#endif

#include <cstdlib>
#include <memory>
#include <string>

namespace {
std::unique_ptr<Ja2HudTerrainRules, decltype(&ja2_hud_terrain_free_rules)> rules(nullptr, ja2_hud_terrain_free_rules);
std::string campaign;

bool valid_sector(int x, int y, int depth)
{
    return x >= 1 && x <= 16 && y >= 1 && y <= 16
        && depth >= 0 && depth <= MAXIMUM_VALID_Z_COORDINATE;
}

Ja2HudWeather current_weather()
{
    if (!gGameExternalOptions.gfAllowRain)
        return JA2_HUD_WEATHER_CLEAR;
    if (guiEnvWeather & WEATHER_FORECAST_THUNDERSHOWERS)
        return gGameExternalOptions.gfAllowLightning ? JA2_HUD_WEATHER_THUNDER : JA2_HUD_WEATHER_RAIN;
    if (guiEnvWeather & WEATHER_FORECAST_SHOWERS)
        return JA2_HUD_WEATHER_RAIN;
    return JA2_HUD_WEATHER_CLEAR;
}
}

void ja2_hud_terrain_load_rules(void)
{
    const char *id = std::getenv("JA2N_CAMPAIGN_ID");
    campaign = id ? id : "";
    rules.reset(ja2_hud_terrain_rules_from_vfs());
    ja2_hud_art_reload();
}

Ja2HudTerrainTheme ja2_hud_terrain_current_post(const Ja2HudPostLocation *location)
{
    const bool loaded = gfWorldLoaded && location->x == gWorldSectorX && location->y == gWorldSectorY
        && location->depth == gbWorldSectorZ;
    const int ambient = location->depth > 0 ? (loaded ? LightGetAmbient() : 6) :
        loaded ? GetTimeOfDayAmbientLightLevel() : gubEnvLightValue;
    return ja2_hud_terrain_command_post(rules.get(), campaign.c_str(), location, ambient,
        loaded ? current_weather() : JA2_HUD_WEATHER_UNKNOWN);
}

Ja2HudTerrainTheme ja2_hud_terrain_current(bool strategic, int x, int y, int depth)
{
    if (!strategic) {
        x = gWorldSectorX;
        y = gWorldSectorY;
        depth = gbWorldSectorZ;
    }
    const bool loaded = gfWorldLoaded && x == gWorldSectorX && y == gWorldSectorY
        && depth == gbWorldSectorZ && gzLastLoadedFile[0];

    Ja2HudTerrainContext input{};
    input.campaign = campaign.c_str();
#ifdef JA2UBMAPS
    input.tileset_space = JA2_HUD_TILESETS_UB;
#endif
    input.x = x;
    input.y = y;
    input.depth = depth;
    input.tileset = -1;
    input.terrain = -1;
    input.outdoor_light = -1;
    input.map_light = -1;
    if (!valid_sector(x, y, depth) || (!strategic && !loaded))
        return ja2_hud_terrain_resolve(rules.get(), &input);
    if (strategic && !IsTheCursorAllowedToHighLightThisSector(x, y))
        return ja2_hud_terrain_resolve(rules.get(), &input);

    if (depth == 0) {
        input.terrain = SectorInfo[SECTOR(x, y)].ubTraversability[THROUGH_STRATEGIC_MOVE];
        input.accessible = loaded || (input.terrain != GROUNDBARRIER && input.terrain != EDGEOFWORLD);
    } else {
        input.accessible = loaded || GetSectorFlagStatus(x, y, depth, SF_ALREADY_VISITED);
    }

    if (loaded) {
        input.map_file = gzLastLoadedFile;
        input.tileset = giCurrentTilesetID;
#ifdef JA2UBMAPS
        constexpr const CHAR16 *snow_names[] = {u"HEAVY SNOW", u"MIXED SNOW", u"GRASS & SNOW"};
        const auto snow_index = static_cast<unsigned>(input.tileset - DEFAULT_JA25_TILESET);
        if (snow_index < sizeof(snow_names) / sizeof(snow_names[0]) && input.tileset < gubNumSets) {
            input.stock_ub_snow = wcscmp(gTilesets[input.tileset].zName, snow_names[snow_index]) == 0;
        }
#endif
        if (gfCaves)
            input.exposure = JA2_HUD_EXPOSURE_CAVE;
        else if (gfBasement || depth > 0)
            input.exposure = JA2_HUD_EXPOSURE_SHELTERED;
        input.map_light = LightGetAmbient();
        input.outdoor_light = GetTimeOfDayAmbientLightLevel();
        input.weather = current_weather();
    } else if (depth == 0) {
        input.outdoor_light = gubEnvLightValue;
    }
    return ja2_hud_terrain_resolve(rules.get(), &input);
}
