#include "campaign_map_game.h"
#include "campaign_map_data.h"

#include "sgp.h"
#include "Campaign Types.h"
#include "Map Screen Interface Map.h"
#include "Strategic Movement.h"
#include "Text.h"
#include "strategic.h"
#include "strategicmap.h"

#include <vfs/Core/vfs_file_raii.h>

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <string>

extern CHAR16 gzSectorNames[256][4][MAX_SECTOR_NAME_LENGTH];
extern BOOLEAN sBadSectorsList[WORLD_MAP_X][WORLD_MAP_X];

namespace {
constexpr int sector_count = JA2_TOWN_GRID * JA2_TOWN_GRID;
static_assert(JA2_TOWN_SLOTS == MAX_TOWNS, "Campaign and engine town IDs must agree");
static_assert(MAX_SECTOR_NAME_LENGTH >= MAX_TOWN_NAME_LENGHT, "Town names must fit in sector labels");
static_assert(TOWN == 0 && EDGEOFWORLD == static_cast<int>(JA2_MAP_TERRAIN_EDGE) &&
    SWAMP_ROAD == static_cast<int>(JA2_MAP_TERRAIN_LAST), "Campaign and engine travel codes must agree");
bool active;
bool travel_loaded;
std::array<INT8, sector_count> town_map{};
std::array<Ja2SectorTravel, sector_count> travel_map{};

std::string read_metadata(const char *name)
{
    try {
        vfs::COpenReadFile file{vfs::Path(name)};
        const auto size = file->getSize();
        if (!size || size > 128 * 1024) return {};
        std::string text(size, '\0');
        if (file->read(reinterpret_cast<vfs::Byte *>(&text[0]), size) == size &&
            text.find('\0') == std::string::npos)
            return text;
    } catch (const std::exception &) {
        return {};
    }
    return {};
}

int map_index(int sector)
{
    const int x = sector % JA2_TOWN_GRID + 1;
    const int y = sector / JA2_TOWN_GRID + 1;
    return CALCULATE_STRATEGIC_INDEX(x, y);
}
}

void ja2_campaign_map_load()
{
    active = false;
    travel_loaded = false;
    const char *campaign = std::getenv("JA2N_CAMPAIGN_ID");
    if (!campaign || std::strcmp(campaign, "tc-san-amaro") != 0) return;

    const auto towns = read_metadata("strategic-map-towns.json");
    const auto names = read_metadata("strings/strategic-map-town-names-eng.json");
    Ja2CampaignTowns data;
    if (!ja2_campaign_towns_parse(towns.c_str(), names.c_str(), &data)) {
        std::fprintf(stderr, "JA2: Return to San Amaro town metadata is missing or invalid\n");
        return;
    }

    CHAR16 text[MAX_TOWNS][MAX_TOWN_NAME_LENGHT]{};
    for (int id = 1; id < MAX_TOWNS; ++id) {
        if (!data.town[id].name[0]) continue;
        const char *name = data.town[id].name;
        if (MultiByteToWideChar(CP_UTF8, 0, name, -1, text[id], MAX_TOWN_NAME_LENGHT) <= 1) {
            std::fprintf(stderr, "JA2: Invalid name for Return to San Amaro town %d\n", id);
            return;
        }
    }

    town_map.fill(-1);
    for (int sector = 0; sector < sector_count; ++sector) {
        auto &cell = StrategicMap[map_index(sector)];
        const auto id = data.sector[sector];
        if (id && (id != cell.bNameId || wcscmp(text[id], pTownNames[id]) != 0)) {
            for (auto &label : gzSectorNames[sector])
                wcscpy(label, text[id]);
        }
        if (id || (cell.bNameId > 0 && cell.bNameId < MAX_TOWNS && data.town[cell.bNameId].name[0])) {
            cell.bNameId = id;
            town_map[sector] = id;
        }
    }

    for (int id = 1; id < MAX_TOWNS; ++id) {
        const auto &town = data.town[id];
        if (!town.name[0]) continue;
        wcscpy(pTownNames[id], text[id]);
        pTownPoints[id].x = town.x;
        pTownPoints[id].y = town.y;
        gfMilitiaAllowedInTown[id] = town.militia;
        if (id >= NUM_TOWNS) NUM_TOWNS = id + 1;
    }
    active = true;
    const auto travel = read_metadata("strategic-map-movement-costs.json");
    travel_loaded = ja2_campaign_travel_parse(travel.c_str(), travel_map.data());
    if (!travel_loaded)
        std::fprintf(stderr, "JA2: Return to San Amaro travel metadata is missing or invalid\n");
    ja2_campaign_map_apply_travel();
}

void ja2_campaign_map_restore_after_load()
{
    if (!active) return;
    for (int sector = 0; sector < sector_count; ++sector) {
        if (town_map[sector] >= 0)
            StrategicMap[map_index(sector)].bNameId = town_map[sector];
    }
    ja2_campaign_map_apply_travel();
}

void ja2_campaign_map_apply_travel()
{
    if (!travel_loaded) return;
    for (int sector = 0; sector < sector_count; ++sector) {
        const auto &cost = travel_map[sector];
        auto &info = SectorInfo[sector];
        info.ubTraversability[NORTH_STRATEGIC_MOVE] = cost.north;
        info.ubTraversability[EAST_STRATEGIC_MOVE] = cost.east;
        info.ubTraversability[SOUTH_STRATEGIC_MOVE] = cost.south;
        info.ubTraversability[WEST_STRATEGIC_MOVE] = cost.west;
        info.ubTraversability[THROUGH_STRATEGIC_MOVE] = cost.through;
        info.ubTravelRating = cost.rating;
        const int x = sector % JA2_TOWN_GRID + 1;
        const int y = sector / JA2_TOWN_GRID + 1;
        sBadSectorsList[x][y] = cost.through == EDGEOFWORLD || cost.through == GROUNDBARRIER;
    }
}
