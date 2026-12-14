// Modified 2026-12-13 by the JA2 Native Port contributors: rebuild the AIMNAS Alma I14 mine surface and reconnect the I14_b1 mine exit.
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
#include "Exit Grids.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <vector>

void CompileWorldTerrainIDs();

namespace aimnas_map {
namespace {

using Rooms = std::array<UINT16, 160 * 160>;

Rooms ReadOriginalRooms(int offset)
{
    Rooms roomIds{};
    for (int y = 0; y < 160; ++y)
        std::copy_n(gusWorldRoomInfo + (y + offset) * WORLD_COLS + offset, 160, roomIds.begin() + y * 160);
    return roomIds;
}

int PrisonCoreDistance(int x, int y)
{
    const int diagonal = x + y;
    return std::max({286 - diagonal, diagonal - 436, std::abs(x - y) - 77});
}

bool PrisonFringeTile(int x, int y)
{
    return PrisonCoreDistance(x, y) > 0 && GridNoOnVisibleWorldTile(y * WORLD_COLS + x);
}

bool PrisonLandClear(int grid)
{
    const auto &land = gpWorldLevelData[grid];
    return !gusWorldRoomInfo[grid] && !land.pStructHead &&
        !land.pObjectHead && !land.pRoofHead && !land.pStructureHead;
}

bool PrisonClearing(int x, int y)
{
    if (x + y < 240 && std::abs(x - y - 52) <= 8)
        return true;
    if (x >= 329 && y >= 164 && y <= 174 && std::abs(x + y - 509) <= 9)
        return true;
    UINT16 trail;
    return TypeExistsInLandLayer(y * WORLD_COLS + x, SEVENTHTEXTURE, &trail);
}

int PaintPrisonGround()
{
    constexpr std::array<UINT32, 3> types = {SECONDTEXTURE, THIRDTEXTURE, FOURTHTEXTURE};
    constexpr int thresholds[] = {132, 166, 207};
    std::vector<std::pair<int, UINT32>> layers;
    for (int y = 2; y < WORLD_ROWS - 2; ++y) {
        for (int x = 2; x < WORLD_COLS - 2; ++x) {
            const int grid = y * WORLD_COLS + x;
            if (!PrisonFringeTile(x, y) || !PrisonLandClear(grid))
                continue;
            const auto seed = TerrainNoise(x + 62, y + 34);
            const int density = MeadowDensity(x + 62, y + 34, 20) * 4 / 5 + MeadowDensity(x, y, 7) / 3;
            const int variation = (MeadowDensity(x + 34, y, 4) - 128) / 4 + static_cast<int>(seed % 15) - 7;
            const int distance = std::min(PrisonCoreDistance(x, y), 15);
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
    return static_cast<int>(layers.size());
}

void BuildPrisonBase()
{
    char source[] = "I14.dat";
    if (!LoadWorld(source) || WORLD_COLS != 160 || WORLD_ROWS != 160 || giCurrentTilesetID != 29)
        throw std::runtime_error("the native 160 by 160 prison map is missing");
    const auto original = SnapshotMap(160);
    const auto authoredLand = CaptureOriginalLand();
    const auto rooms = ReadOriginalRooms(0);
    gfResizeMapOnLoading = TRUE;
    iNewMapWorldRows = iNewMapWorldCols = 360;
    if (!LoadWorld(source) || WORLD_COLS != 360 || WORLD_ROWS != 360 ||
        giCurrentTilesetID != 29 || !SetGeneratedBase(authoredLand, true))
        throw std::runtime_error("the native editor could not expand the prison");
    VerifyPreservedContent(original, SnapshotMap(360));
    if (rooms != ReadOriginalRooms(100))
        throw std::runtime_error("prison room allocation changed");
}

std::pair<int, int> ScatterPrisonLandscape()
{
    std::vector<UINT16> trees, shrubs, detail;
    for (int y = 122; y <= 244; ++y) {
        for (int x = 119; x <= 251; ++x) {
            for (auto *node = gpWorldLevelData[y * WORLD_COLS + x].pStructHead; node; node = node->pNext) {
                if (node->usIndex >= giNumberOfTiles)
                    continue;
                UINT32 type;
                if (!GetTileType(node->usIndex, &type) ||
                    !((type >= FIRSTOSTRUCT && type <= FOURTHOSTRUCT) ||
                      (type >= FIRSTFULLSTRUCT && type <= FOURTHFULLSTRUCT)))
                    continue;
                const auto &tile = gTileDatabase[node->usIndex];
                const auto *structure = tile.pDBStructureRef;
                ETRLEObject artwork{};
                if (!structure || !(structure->pDBStructure->fFlags & STRUCTURE_TREE) ||
                    !tile.hTileSurface || tile.usRegionIndex >= tile.hTileSurface->usNumberOfObjects ||
                    !GetVideoObjectETRLEProperties(tile.hTileSurface, &artwork, tile.usRegionIndex) ||
                    !UsableSceneryDetail(node->usIndex, artwork))
                    continue;
                auto &group = artwork.usHeight >= 72 ? trees : shrubs;
                if (std::find(group.begin(), group.end(), node->usIndex) == group.end())
                    group.push_back(node->usIndex);
            }
        }
    }
    for (const UINT32 type : {DEBRISGRASS, DEBRISWEEDS, DEBRISROCKS}) {
        for (int sub = 1; sub <= 12; ++sub) {
            UINT16 image;
            UINT32 actual;
            if (!GetTileIndexFromTypeSubIndex(type, sub, &image) ||
                !GetTileType(image, &actual) || actual != type)
                continue;
            const auto &tile = gTileDatabase[image];
            ETRLEObject art{};
            if (tile.pDBStructureRef || !tile.hTileSurface || tile.ubTerrainID != NO_TERRAIN ||
                tile.usRegionIndex >= tile.hTileSurface->usNumberOfObjects ||
                !GetVideoObjectETRLEProperties(tile.hTileSurface, &art, tile.usRegionIndex) ||
                art.usHeight < 4 || art.usHeight > 42 || art.usWidth > 57 ||
                !UsableSceneryDetail(image, art))
                continue;
            detail.push_back(image);
        }
    }

    int plants = 0, details = 0;
    for (int y = 2; y < WORLD_ROWS - 2; ++y) {
        for (int x = 2; x < WORLD_COLS - 2; ++x) {
            const int grid = y * WORLD_COLS + x;
            if (!PrisonFringeTile(x, y) || !PrisonLandClear(grid) || PrisonClearing(x, y))
                continue;
            const auto seed = TerrainNoise(x + 314, y + 147);
            const int density = MeadowDensity(x + 21, y + 31, 16);
            const bool nearRoad = RoadPieceAt(x - 2, y) != NO_TILE || RoadPieceAt(x + 2, y) != NO_TILE ||
                RoadPieceAt(x, y - 2) != NO_TILE || RoadPieceAt(x, y + 2) != NO_TILE ||
                RoadPieceAt(x - 1, y - 1) != NO_TILE || RoadPieceAt(x + 1, y + 1) != NO_TILE;
            const bool tall = shrubs.empty() || (seed >> 14) % 4 == 0;
            const auto &palette = tall && !trees.empty() ? trees : shrubs;
            if (!palette.empty() && !nearRoad && PrisonCoreDistance(x, y) > 2 &&
                static_cast<int>(seed % 100) < std::max(0, density - 119) / 4) {
                const auto image = palette[(seed >> 8) % palette.size()];
                const auto *structure = gTileDatabase[image].pDBStructureRef;
                bool safe = true;
                for (int tile = 0; tile < structure->pDBStructure->ubNumberOfTiles && safe; ++tile) {
                    const auto *piece = structure->ppTile[tile];
                    const int col = x + piece->bXPosRelToBase, row = y + piece->bYPosRelToBase;
                    safe = PrisonFringeTile(col, row) && !PrisonClearing(col, row) &&
                        PrisonLandClear(row * WORLD_COLS + col) &&
                        gpWorldLevelData[row * WORLD_COLS + col].sHeight == gpWorldLevelData[grid].sHeight;
                }
                if (safe && AddStructToHead(grid, image))
                    ++plants;
                continue;
            }
            if (!detail.empty() && (seed >> 7) % 100 < static_cast<unsigned>(3 + density / 22) &&
                AddObjectToHead(grid, detail[(seed >> 17) % detail.size()]))
                ++details;
        }
    }
    return {plants, details};
}

bool ExtendMineRidge()
{
    const auto placeCliff = [](int x, int y, UINT16 image) {
        const int grid = y * WORLD_COLS + x;
        if (PrisonCoreDistance(x, y) <= 0)
            return false;
        return AddStructToHead(grid, image) && AddObjectToHead(grid, FIRSTCLIFFHANG1 + image - FIRSTCLIFF1);
    };
    constexpr int firstCrest[] = {193, 194, 195, 196, 197, 197, 197, 198, 200, 200, 200, 200, 201};
    for (int y = 0; y <= 154; ++y) {
        int start = 260;
        if (y < 109) {
            const int pattern = (108 - y) / 13 + 1;
            start = firstCrest[y + pattern * 13 - 109] - pattern * 10;
        } else if (y >= 151) {
            start = 228;
        }
        for (int x = start; x < WORLD_COLS; ++x)
            if (PrisonCoreDistance(x, y) > 0)
                gpWorldLevelData[y * WORLD_COLS + x].sHeight = WORLD_CLIFF_HEIGHT;
    }
    for (int band = 1; band <= 11; ++band) {
        const int x = 193 - 10 * band, y = 115 - 13 * band;
        if (x + y < 162 || y < 8)
            break;
        if (!placeCliff(x, y, FIRSTCLIFF15) || !placeCliff(x + 2, y + 5, FIRSTCLIFF11) ||
            !placeCliff(x + 4, y + 7, FIRSTCLIFF12))
            return false;
    }
    for (int x = 232; x < WORLD_COLS; x += 4)
        if (!placeCliff(x, 154, TerrainNoise(x, 154) % 4 == 0 ? FIRSTCLIFF8 : FIRSTCLIFF7))
            return false;
    return true;
}

void FinishMineApproaches()
{
    char output[] = "ALMAI14QA.dat";
    if (WORLD_COLS != 360 || WORLD_ROWS != 360 || giCurrentTilesetID != 29)
        throw std::runtime_error("the native expanded Alma mine is missing");
    auto original = SnapshotMap(360);
    const auto rooms = ReadOriginalRooms(100);

    if (!ExtendMineRidge())
        throw std::runtime_error("native cliff extension could not be placed");
    int road = 0;
    const auto place = [&](int x, int y, int subtype) {
        if (!subtype || RoadPieceAt(x, y) != NO_TILE)
            return true;
        const int grid = y * WORLD_COLS + x;
        if (!PrisonLandClear(grid))
            return false;
        UINT16 image;
        UINT32 actual;
        if (!GetTileIndexFromTypeSubIndex(ROADPIECES, subtype, &image) ||
            !GetTileType(image, &actual) || actual != ROADPIECES ||
            gTileDatabase[image].ubTerrainID != DIRT_ROAD || !AddObjectToHead(grid, image))
            return false;
        ++road;
        return true;
    };
    constexpr int westBend[6][6] = {
        {144, 150, 156, 129, 134, 138},
        {143, 149, 155, 128, 133, 137},
        {142, 148, 154, 127, 132, 136},
        {141, 147, 153, 126, 131, 135},
        {140, 146, 152, 125, 130, 0},
        {139, 145, 151, 124, 0, 0}
    };
    for (int y = 220; y < 262; ++y)
        for (int x = 140; x <= 145; ++x)
            if (!place(x, y, 3 - (y + 2) % 3 + (x - 140) * 3))
                throw std::runtime_error("the west approach conflicts with the original mine");
    constexpr int edgePieces[] = {30, 29, 28, 21, 20, 19};
    for (int row = 0; row < 6; ++row) {
        for (int x = 84; x < 140; ++x)
            if (!place(x, 262 + row, edgePieces[row] + ((x - 84) % 3) * 3))
                throw std::runtime_error("the road to I13 conflicts with the new verge");
        for (int column = 0; column < 6; ++column)
            if (!place(140 + column, 262 + row, westBend[row][column]))
                throw std::runtime_error("the west road bend could not be placed");
        for (int x = 215; x <= 318; ++x)
            if (!place(x, 219 + row, edgePieces[row] + ((x - 215) % 3) * 3))
                throw std::runtime_error("the road to J14 conflicts with the original mine");
    }

    constexpr TrailKnot east[] = {{245, 160}, {257, 163}, {271, 166}, {285, 172},
        {297, 176}, {313, 178}, {328, 175}, {343, 167}};
    const int painted = PaintPrisonGround();
    const int trail = PaintTrail(east, sizeof(east) / sizeof(*east), 3, true);
    std::vector<int> trailEdge;
    for (int y = 159; y <= 183; ++y) {
        for (int x = 310; x < WORLD_COLS; ++x) {
            const int distance = x - y;
            if (distance <= 143)
                continue;
            const int grid = y * WORLD_COLS + x;
            UINT16 gravel;
            if (!TypeExistsInLandLayer(grid, SEVENTHTEXTURE, &gravel))
                continue;
            const auto noise = TerrainNoise(x + 197, y + 71);
            const int cover = std::max(3, 92 - 3 * (distance - 143));
            if (noise % 100 >= static_cast<unsigned>(cover))
                RemoveLand(grid, gravel);
            else
                trailEdge.push_back(grid);
        }
    }
    for (const int grid : trailEdge) {
        UINT16 image;
        if (SmoothTerrainLayer(grid, SEVENTHTEXTURE, image))
            SetLandIndex(grid, image, SEVENTHTEXTURE, FALSE);
    }
    const auto landscape = ScatterPrisonLandscape();
    const int plants = landscape.first;
    const int detail = landscape.second;

    const std::array<int, 4> entries = {
        120 + 68 * WORLD_COLS, 343 + 168 * WORLD_COLS,
        309 + 224 * WORLD_COLS, 90 + 264 * WORLD_COLS
    };
    gMapInformation.sNorthGridNo = entries[0];
    gMapInformation.sEastGridNo = entries[1];
    gMapInformation.sSouthGridNo = entries[2];
    gMapInformation.sWestGridNo = entries[3];
    constexpr int mineExits[] = {56025, 56026};
    constexpr int originalMineArrival = 7960;
    constexpr int expandedMineArrival =
        (originalMineArrival / 160 + 100) * 360 + originalMineArrival % 160 + 100;
    for (const int grid : mineExits) {
        EXITGRID exit;
        if (!GetExitGrid(grid, &exit) || exit.ubGotoSectorX != 14 || exit.ubGotoSectorY != 9 ||
            exit.ubGotoSectorZ != 1 || exit.usGridNo != originalMineArrival)
            throw std::runtime_error("the mine surface exit differs from the original");
        exit.usGridNo = expandedMineArrival;
        RemoveExitGridFromWorld(grid);
        AddExitGridToWorld(grid, &exit);
        if (!GetExitGrid(grid, &exit) || exit.usGridNo != expandedMineArrival)
            throw std::runtime_error("could not update the mine surface exit");
    }
    for (auto &entry : original.exits) {
        const int src = std::get<0>(entry);
        if (src == 8925 || src == 8926)
            std::get<1>(entry) = expandedMineArrival;
    }
    CompileWorldTerrainIDs();
    CompileWorldMovementCosts();
    GenerateMapEdgepoints(TRUE);
    const std::array<unsigned, 4> edgepoints = {
        gus1stNorthEdgepointArraySize, gus1stEastEdgepointArraySize,
        gus1stSouthEdgepointArraySize, gus1stWestEdgepointArraySize
    };
    for (size_t side = 0; side < entries.size(); ++side) {
        const int tile = entries[side];
        if (!edgepoints[side] || !GridNoOnVisibleWorldTile(tile) ||
            (side >= 2 && GetTerrainType(tile) != DIRT_ROAD))
            throw std::runtime_error("a mine approach is missing or on the wrong surface");
    }
    if (!road || !trail || !painted || !plants || !detail)
        throw std::runtime_error("mine scenery is incomplete");
    ClearSerializedPadding();
    if (!SaveWorld(output) || !LoadWorld(output) || WORLD_COLS != 360 || WORLD_ROWS != 360)
        throw std::runtime_error("the mine draft could not round-trip");
    auto reloaded = SnapshotMap(360);
    for (size_t side = 0; side < entries.size(); ++side) {
        if (reloaded.entries[side] != -1000000 - entries[side])
            throw std::runtime_error("a mine entry did not survive reloading");
        reloaded.entries[side] = original.entries[side];
    }
    VerifyPreservedContent(original, reloaded);
    if (rooms != ReadOriginalRooms(100))
        throw std::runtime_error("a mine room changed");
}

} // namespace

void RebuildI14()
{
    BuildPrisonBase();
    FinishMineApproaches();
}

void RebuildI14B1()
{
    char source[] = "I14_b1.dat";
    char output[] = "ALMAI14B1QA.dat";
    if (!LoadWorld(source) || WORLD_COLS != 160 || WORLD_ROWS != 160)
        throw std::runtime_error("the original mine level is missing");
    auto expected = SnapshotMap(160);
    const auto rooms = ReadOriginalRooms(0);
    constexpr int exitGrid = 7639;
    constexpr int originalEntrance = 9086;
    constexpr int expandedEntrance = (originalEntrance / 160 + 100) * 360 + originalEntrance % 160 + 100;
    EXITGRID exit;
    if (!GetExitGrid(exitGrid, &exit) || exit.ubGotoSectorX != 14 || exit.ubGotoSectorY != 9 ||
        exit.ubGotoSectorZ || exit.usGridNo != originalEntrance)
        throw std::runtime_error("the mine surface exit differs from the original");
    exit.usGridNo = expandedEntrance;
    RemoveExitGridFromWorld(exitGrid);
    AddExitGridToWorld(exitGrid, &exit);
    if (!GetExitGrid(exitGrid, &exit) || exit.usGridNo != expandedEntrance)
        throw std::runtime_error("could not update the mine surface exit");
    for (auto &entry : expected.exits)
        if (std::get<0>(entry) == exitGrid)
            std::get<1>(entry) = expandedEntrance;
    ClearSerializedPadding();
    if (!SaveWorld(output) || !LoadWorld(output) || WORLD_COLS != 160 || WORLD_ROWS != 160)
        throw std::runtime_error("the mine return could not round-trip");
    VerifyPreservedContent(expected, SnapshotMap(160));
    if (rooms != ReadOriginalRooms(0))
        throw std::runtime_error("the underground layout changed");
}

} // namespace aimnas_map
