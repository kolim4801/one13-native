// Modified 2026-12-13 by the JA2 Native Port contributors: rebuild the original AIMNAS H15 wetland and its shorelines.
#include "aimnas_map_tools.h"
#include "worlddef.h"
#include "worldman.h"
#include "Structure Internals.h"
#include "vobject.h"
#include "Map Information.h"
#include "Map Edgepoints.h"
#include "editscreen.h"
#include "EditorMapInfo.h"
#include "Render Fun.h"
#include "tiledef.h"
#include "Isometric Utils.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

void CompileWorldTerrainIDs();

namespace aimnas_map {
namespace {

static int CoreDistance(int x, int y)
{
    const int diagonal = x + y;
    return std::max({286 - diagonal, diagonal - 436, std::abs(x - y) - 77});
}

static bool FringeTile(int x, int y)
{
    return CoreDistance(x, y) > 0 && GridNoOnVisibleWorldTile(y * WORLD_COLS + x);
}

static bool LandClear(int grid)
{
    const auto &land = gpWorldLevelData[grid];
    return !gusWorldRoomInfo[grid] && !land.pStructHead &&
        !land.pObjectHead && !land.pRoofHead && !land.pStructureHead;
}

static int PaintWetlandGround()
{
    constexpr std::array<UINT32, 3> types = {SECONDTEXTURE, THIRDTEXTURE, FOURTHTEXTURE};
    constexpr int thresholds[] = {132, 166, 207};
    std::vector<std::pair<int, UINT32>> layers;
    for (int y = 2; y < WORLD_ROWS - 2; ++y) {
        for (int x = 2; x < WORLD_COLS - 2; ++x) {
            const int grid = y * WORLD_COLS + x;
            if (!FringeTile(x, y) || !LandClear(grid))
                continue;
            const auto seed = TerrainNoise(x + 62, y + 34);
            const int density = MeadowDensity(x + 62, y + 34, 20) * 4 / 5 + MeadowDensity(x, y, 7) / 3;
            const int variation = (MeadowDensity(x + 34, y, 4) - 128) / 4 + static_cast<int>(seed % 15) - 7;
            const int distance = std::min(CoreDistance(x, y), 15);
            const int grade = 112 + (density + variation - 112) * distance / 15;
            for (size_t layer = 0; layer < types.size(); ++layer) {
                if (grade < thresholds[layer])
                    break;
                UINT16 image;
                UINT32 actual;
                if (GetTileIndexFromTypeSubIndex(types[layer], 1 + seed % 10, &image) &&
                    GetTileType(image, &actual) && actual == types[layer] &&
                    SetLandIndex(grid, image, types[layer], FALSE))
                    layers.emplace_back(grid, types[layer]);
            }
        }
    }
    for (const auto &layer : layers) {
        UINT16 image;
        if (SmoothTerrainLayer(layer.first, layer.second, image))
            SetLandIndex(layer.first, image, layer.second, FALSE);
    }
    return layers.size();
}


struct RiverBend {
    int sum, center, halfWidth;
};

struct Point { int x, y; };

struct RegionalRoute {
    std::array<Point, 4> points;
};
using RegionalRoutes = std::array<RegionalRoute, 4>;

static int DistanceToRiver(int x, int y, const RiverBend *bends, size_t count)
{
    const int sum = x + y;
    for (size_t i = 1; i < count; ++i) {
        const auto &a = bends[i - 1], &b = bends[i];
        if (sum < a.sum || sum > b.sum)
            continue;
        const int distance = sum - a.sum, span = b.sum - a.sum;
        const int center = (a.center * (span - distance) + b.center * distance) / span;
        const int width = (a.halfWidth * (span - distance) + b.halfWidth * distance + span / 2) / span;
        return std::abs(x - y - center) - width;
    }
    return 32;
}

static int PaintRegionalWater(const RiverBend *bends, size_t count)
{
    std::vector<std::pair<int, int>> shallows;
    for (int y = 2; y < WORLD_ROWS - 2; ++y) {
        for (int x = 2; x < WORLD_COLS - 2; ++x) {
            const int grid = y * WORLD_COLS + x;
            if (CoreDistance(x, y) <= 0 || !LandClear(grid))
                continue;
            const int bank = DistanceToRiver(x, y, bends, count);
            if (bank > 0) {
                if (bank > 7 || !FringeTile(x, y))
                    continue;
                UINT16 image;
                UINT32 actual;
                const int cover = 62 - bank * 7;
                if (static_cast<int>(TerrainNoise(x + 187, y + 21) % 100) < cover &&
                    GetTileIndexFromTypeSubIndex(FOURTHTEXTURE, 1 + (x * 5 + y * 3) % 10, &image) &&
                    GetTileType(image, &actual) && actual == FOURTHTEXTURE)
                    SetLandIndex(grid, image, FOURTHTEXTURE, FALSE);
                continue;
            }
            UINT16 image;
            UINT32 actual;
            if (!GetTileIndexFromTypeSubIndex(REGWATERTEXTURE, 1 + (x * 7 + y * 3) % 10, &image) ||
                !GetTileType(image, &actual) || actual != REGWATERTEXTURE ||
                !SetLandIndex(grid, image, REGWATERTEXTURE, FALSE))
                return -1;
            shallows.emplace_back(grid, bank);
        }
    }

    for (const auto &cell : shallows) {
        UINT16 image;
        if (SmoothWaterLayer(cell.first, REGWATERTEXTURE, image))
            SetLandIndex(cell.first, image, REGWATERTEXTURE, FALSE);
        const int deepMargin = 6 + MeadowDensity(cell.first % 360 + 12, cell.first / 360 + 93, 7) / 42;
        if (cell.second > -deepMargin || !TypeExistsInLandLayer(cell.first, REGWATERTEXTURE, &image) ||
            !gTileDatabase[image].ubFullTile)
            continue;
        if (!GetTileIndexFromTypeSubIndex(DEEPWATERTEXTURE, 1 + cell.first % 10, &image) ||
            !SetLandIndex(cell.first, image, DEEPWATERTEXTURE, FALSE))
            return -1;
    }
    return static_cast<int>(shallows.size());
}

static bool DryRegionTile(int x, int y)
{
    if (!FringeTile(x, y))
        return false;
    const int grid = y * WORLD_COLS + x;
    UINT16 water;
    return LandClear(grid) &&
        !TypeExistsInLandLayer(grid, REGWATERTEXTURE, &water) &&
        !TypeExistsInLandLayer(grid, DEEPWATERTEXTURE, &water);
}

static bool InRegionalRoute(int x, int y, const RegionalRoutes &routes, int halfWidth = 5)
{
    for (const auto &route : routes) {
        for (size_t i = 1; i < route.points.size(); ++i) {
            const auto &a = route.points[i - 1], &b = route.points[i];
            const int dx = b.x - a.x, dy = b.y - a.y;
            const int length = dx * dx + dy * dy;
            if (!length)
                continue;
            const int pos = std::min(length, std::max(0, (x - a.x) * dx + (y - a.y) * dy));
            const int cx = a.x + dx * pos / length, cy = a.y + dy * pos / length;
            if ((cx - x) * (cx - x) + (cy - y) * (cy - y) <= halfWidth * halfWidth)
                return true;
        }
    }
    return false;
}

static std::pair<int, int> ScatterRegionalPlants(const RegionalRoutes &routes)
{
    std::vector<UINT16> upright, deadwood, details;
    for (int y = 102; y < 258; ++y) {
        for (int x = 102; x < 258; ++x) {
            const int grid = y * WORLD_COLS + x;
            if (CoreDistance(x, y) > 0)
                continue;
            for (auto *node = gpWorldLevelData[grid].pStructHead; node; node = node->pNext) {
                if (node->usIndex >= giNumberOfTiles)
                    continue;
                const auto &tile = gTileDatabase[node->usIndex];
                const auto *structure = tile.pDBStructureRef;
                ETRLEObject artwork{};
                if (!structure || !(structure->pDBStructure->fFlags & STRUCTURE_TREE) ||
                    !tile.hTileSurface || tile.usRegionIndex >= tile.hTileSurface->usNumberOfObjects ||
                    !GetVideoObjectETRLEProperties(tile.hTileSurface, &artwork, tile.usRegionIndex) ||
                    !UsableSceneryDetail(node->usIndex, artwork))
                    continue;
                auto &group = artwork.usHeight >= 72 ? upright : deadwood;
                if (std::find(group.begin(), group.end(), node->usIndex) == group.end())
                    group.push_back(node->usIndex);
            }
        }
    }
    for (const UINT32 group : {DEBRISGRASS, DEBRISWEEDS, DEBRISROCKS}) {
        for (int sub = 1; sub <= 12; ++sub) {
            UINT16 image;
            UINT32 actual;
            if (!GetTileIndexFromTypeSubIndex(group, sub, &image) ||
                !GetTileType(image, &actual) || actual != group)
                continue;
            const auto &tile = gTileDatabase[image];
            ETRLEObject art{};
            if (!tile.pDBStructureRef && tile.hTileSurface && tile.ubTerrainID == NO_TERRAIN &&
                tile.usRegionIndex < tile.hTileSurface->usNumberOfObjects &&
                GetVideoObjectETRLEProperties(tile.hTileSurface, &art, tile.usRegionIndex) &&
                art.usHeight >= 4 && art.usHeight <= 42 && art.usWidth <= 57 &&
                UsableSceneryDetail(image, art))
                details.push_back(image);
        }
    }
    int trees = 0, ground = 0;
    for (int y = 2; y < WORLD_ROWS - 2; ++y) {
        for (int x = 2; x < WORLD_COLS - 2; ++x) {
            if (!DryRegionTile(x, y))
                continue;
            const int grid = y * WORLD_COLS + x;
            const auto seed = TerrainNoise(x + 710, y + 593);
            const int cover = MeadowDensity(x + 71, y + 369, 17) + MeadowDensity(x, y, 7) / 3;
            const bool track = InRegionalRoute(x, y, routes);
            const auto &palette = !upright.empty() && (deadwood.empty() || (seed >> 14) % 4 != 0) ? upright : deadwood;
            if (!track && !palette.empty() && CoreDistance(x, y) > 2 &&
                static_cast<int>(seed % 100) < std::max(0, cover - 127) / 5) {
                const auto image = palette[(seed >> 8) % palette.size()];
                const auto *structure = gTileDatabase[image].pDBStructureRef;
                bool safe = true;
                for (int i = 0; i < structure->pDBStructure->ubNumberOfTiles && safe; ++i) {
                    const auto *piece = structure->ppTile[i];
                    const int col = x + piece->bXPosRelToBase, row = y + piece->bYPosRelToBase;
                    safe = DryRegionTile(col, row) && !InRegionalRoute(col, row, routes) &&
                        gpWorldLevelData[row * WORLD_COLS + col].sHeight == gpWorldLevelData[grid].sHeight;
                }
                if (safe && AddStructToHead(grid, image))
                    ++trees;
                continue;
            }
            if (!details.empty() && (seed >> 7) % 100 < static_cast<unsigned>(track ? 5 : 6 + cover / 22) &&
                AddObjectToHead(grid, details[(seed >> 17) % details.size()]))
                ++ground;
        }
    }
    std::fprintf(stderr, "H15 vegetation palette tree=%zu short=%zu ground=%zu\n",
        upright.size(), deadwood.size(), details.size());
    return {trees, ground};
}

using Rooms = std::array<UINT16, 160 * 160>;

Rooms ReadOriginalRooms(int offset)
{
    Rooms roomIds{};
    for (int y = 0; y < 160; ++y)
        std::copy_n(gusWorldRoomInfo + (y + offset) * WORLD_COLS + offset, 160, roomIds.begin() + y * 160);
    return roomIds;
}

void BuildWetlandBase()
{
    char source[] = "H15.dat";
    if (!LoadWorld(source) || WORLD_COLS != 160 || WORLD_ROWS != 160 || giCurrentTilesetID != 7)
        throw std::runtime_error("expected the original 160 by 160 wetland map");
    const auto original = SnapshotMap(160);
    const auto authoredLand = CaptureOriginalLand();
    const auto rooms = ReadOriginalRooms(0);
    gfResizeMapOnLoading = TRUE;
    iNewMapWorldRows = iNewMapWorldCols = 360;
    if (!LoadWorld(source) || WORLD_COLS != 360 || WORLD_ROWS != 360 ||
        !SetGeneratedBase(authoredLand, true))
        throw std::runtime_error("native editor could not expand the wetland");
    VerifyPreservedContent(original, SnapshotMap(360));
    if (rooms != ReadOriginalRooms(100))
        throw std::runtime_error("wetland room layout changed during resize");
}

} // namespace

void RebuildH15()
{
    BuildWetlandBase();
    char destination[] = "ALMAH15QA.dat";
    const auto original = SnapshotMap(360);
    const auto rooms = ReadOriginalRooms(100);

    constexpr RiverBend north[] = {
        {176, -45, 9}, {197, -45, 9}, {209, -40, 8}, {225, -32, 7},
        {242, -43, 10}, {256, -39, 9}, {269, -30, 7}, {286, -27, 5}
    };
    constexpr RiverBend south[] = {
        {436, 29, 11}, {448, 32, 11}, {465, 46, 14}, {478, 57, 14},
        {492, 52, 16}, {510, 62, 18}, {525, 69, 17}, {548, 69, 16}
    };

    const RegionalRoutes routes = {{
        {{{{120, 170}, {92, 161}, {66, 153}, {36, 152}}}},
        {{{{223, 148}, {238, 128}, {245, 111}, {268, 94}}}},
        {{{{196, 234}, {201, 252}, {221, 280}, {237, 298}}}},
        {{{{134, 210}, {125, 232}, {104, 246}, {86, 260}}}}
    }};
    const int painted = PaintWetlandGround();
    const int northWater = PaintRegionalWater(north, sizeof(north) / sizeof(*north));
    const int southWater = PaintRegionalWater(south, sizeof(south) / sizeof(*south));
    if (painted <= 0 || northWater <= 0 || southWater <= 0)
        throw std::runtime_error("native wetland textures could not be painted");
    const auto [plants, detail] = ScatterRegionalPlants(routes);
    if (!plants || !detail)
        throw std::runtime_error("the wetland vegetation could not be painted");

    std::array<int, 4> entries;
    for (size_t side = 0; side < entries.size(); ++side) {
        const auto &p = routes[side].points.back();
        entries[side] = p.y * WORLD_COLS + p.x;
    }
    gMapInformation.sNorthGridNo = entries[0];
    gMapInformation.sEastGridNo = entries[1];
    gMapInformation.sSouthGridNo = entries[2];
    gMapInformation.sWestGridNo = entries[3];
    CompileWorldTerrainIDs();
    CompileWorldMovementCosts();
    GenerateMapEdgepoints(TRUE);
    const unsigned counts[] = {gus1stNorthEdgepointArraySize, gus1stEastEdgepointArraySize,
        gus1stSouthEdgepointArraySize, gus1stWestEdgepointArraySize};
    for (size_t side = 0; side < entries.size(); ++side) {
        const int grid = entries[side];
        const auto terrain = GetTerrainType(grid);
        std::fprintf(stderr, "H15 entry %c=%d,%d terrain=%d edgepoints=%u\n", "NESW"[side],
            grid % WORLD_COLS, grid / WORLD_COLS, terrain, counts[side]);
        if (!counts[side] || !GridNoOnVisibleWorldTile(grid) ||
            terrain == LOW_WATER || terrain == MED_WATER || terrain == DEEP_WATER)
            throw std::runtime_error("wetland exit is wet or unreachable");
    }
    ClearSerializedPadding();
    if (!SaveWorld(destination) || !LoadWorld(destination))
        throw std::runtime_error("the wetland could not be saved and reloaded");
    auto reloaded = SnapshotMap(360);
    for (size_t side = 0; side < entries.size(); ++side) {
        const auto grid = entries[side];
        const int x = grid % WORLD_COLS, y = grid / WORLD_COLS;
        const int normalized = (x < 100 || x >= 260 || y < 100 || y >= 260) ?
            -1000000 - grid : (y - 100) * 160 + x - 100;
        if (reloaded.entries[side] != normalized)
            throw std::runtime_error("wetland entry moved in the saved map");
        reloaded.entries[side] = original.entries[side];
    }
    VerifyPreservedContent(original, reloaded);
    if (rooms != ReadOriginalRooms(100))
        throw std::runtime_error("an original wetland room changed");
    std::fprintf(stderr, "H15 wetland north=%d south=%d ground=%d vegetation=%d detail=%d\n",
        northWater, southWater, painted, plants, detail);
}

} // namespace aimnas_map
