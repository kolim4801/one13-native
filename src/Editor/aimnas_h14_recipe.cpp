// Modified 2026-12-13 by the JA2 Native Port contributors: rebuild the original AIMNAS warehouse and its approaches.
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

using CoreRooms = std::array<UINT16, 160 * 160>;

CoreRooms ReadWarehouseRooms(int offset)
{
    CoreRooms rooms{};
    for (int y = 0; y < 160; ++y) {
        const auto *row = gusWorldRoomInfo + (y + offset) * WORLD_COLS + offset;
        std::copy_n(row, 160, rooms.begin() + y * 160);
    }
    return rooms;
}

void BuildWarehouseBase()
{
    char source[] = "H14.dat";
    char destination[] = "ALMAH14BASE.dat";
    if (!LoadWorld(source) || WORLD_COLS != 160 || WORLD_ROWS != 160 || giCurrentTilesetID != 28)
        throw std::runtime_error("the original warehouse must be the 160 by 160 AIMNAS map");
    const auto original = SnapshotMap(160);
    const auto land = CaptureOriginalLand();
    const auto rooms = ReadWarehouseRooms(0);

    gfResizeMapOnLoading = TRUE;
    iNewMapWorldRows = iNewMapWorldCols = 360;
    if (!LoadWorld(source) || WORLD_COLS != 360 || WORLD_ROWS != 360)
        throw std::runtime_error("native editor could not expand the warehouse");
    if (!SetGeneratedBase(land, true))
        throw std::runtime_error("warehouse authored land changed during resize");
    VerifyPreservedContent(original, SnapshotMap(360));
    if (!SaveWorld(destination) || !LoadWorld(destination) || WORLD_COLS != 360 || WORLD_ROWS != 360)
        throw std::runtime_error("expanded warehouse could not round-trip");
    VerifyPreservedContent(original, SnapshotMap(360));

    if (rooms != ReadWarehouseRooms(100))
        throw std::runtime_error("warehouse room allocation changed");
    const auto total = std::count_if(rooms.begin(), rooms.end(), [](UINT16 room) { return room != 0; });
    std::fprintf(stderr, "H14-BASE native save and reload preserves %zu room tiles\n", static_cast<size_t>(total));
}

static bool IsWarehouseFringe(int x, int y)
{
    if (x >= 100 && x < 260 && y >= 100 && y < 260)
        return false;
    const int grid = y * WORLD_COLS + x;
    const auto &land = gpWorldLevelData[grid];
    return !land.sHeight && !gusWorldRoomInfo[grid] && !land.pStructHead &&
           !land.pObjectHead && !land.pRoofHead;
}

static bool IsWarehouseApproach(int x, int y)
{
    return (x >= 97 && x < 115 && y < 143) ||
           (x < 140 && std::abs(x + y - 302) <= 11) ||
           (x > 215 && y < 125 && std::abs(x + y - 344) <= 12) ||
           (x > 235 && y > 188 && std::abs(x - y - 52) <= 11);
}

static int WarehouseCoreDistance(int x, int y)
{
    return std::max(std::max(100 - x, x - 259), std::max(100 - y, y - 259));
}

static int NorthRoadVerge(int x, int y)
{
    if (x < 99 || x > 158 || y < 70 || y > 136)
        return 0;
    for (int distance = 1; distance <= 4; ++distance) {
        for (int dy = -distance; dy <= distance; ++dy) {
            const int dx = distance - std::abs(dy);
            if (RoadPieceAt(x + dx, y + dy) != NO_TILE || RoadPieceAt(x - dx, y + dy) != NO_TILE)
                return (5 - distance) * 9;
        }
    }
    return 0;
}

static int PaintWarehouseGround()
{
    // The warehouse's first four ground sheets are the same soil with increasing cover.
    // Add each intermediate sheet under the next so native masked edges have matching ground below.
    struct Tone { UINT32 tileType; int threshold; };
    constexpr Tone tones[] = {{SECONDTEXTURE, 151}, {THIRDTEXTURE, 184}, {FOURTHTEXTURE, 228}};
    std::vector<std::pair<int, UINT32>> ground;
    std::array<unsigned, 3> used{};
    for (int y = 44; y <= 312; ++y) {
        for (int x = 40; x <= 320; ++x) {
            if (!IsWarehouseFringe(x, y))
                continue;
            const int grid = y * WORLD_COLS + x;
            if (!GridNoOnVisibleWorldTile(grid))
                continue;
            const auto variation = TerrainNoise(x, y);
            const int density = MeadowDensity(x, y, 19) * 4 / 5 + MeadowDensity(x, y, 7) / 3;
            const int uneven = (MeadowDensity(x, y, 3) - 128) / 5 + static_cast<int>(variation % 13) - 6;
            const int fringe = std::min(WarehouseCoreDistance(x, y), 12);
            const int grade = 132 + (density + uneven - 132) * fringe / 12;
            const int verge = NorthRoadVerge(x, y);
            for (size_t layer = 0; layer < used.size(); ++layer) {
                const auto tone = tones[layer];
                const int strength = grade + verge / static_cast<int>(layer + 1);
                if (strength < tone.threshold)
                    continue;
                UINT16 image;
                if (GetTileIndexFromTypeSubIndex(tone.tileType, 1 + variation % 10, &image) &&
                    SetLandIndex(grid, image, tone.tileType, FALSE)) {
                    ground.emplace_back(grid, tone.tileType);
                    ++used[layer];
                }
            }
        }
    }
    for (const auto &patch : ground) {
        UINT16 image;
        if (SmoothTerrainLayer(patch.first, patch.second, image))
            SetLandIndex(patch.first, image, patch.second, FALSE);
    }
    std::fprintf(stderr, "H14 soil pass light=%u grassy=%u darker=%u\n", used[0], used[1], used[2]);
    return ground.size();
}

static int PlantWarehouseFringe()
{
    std::vector<UINT16> tall, low;
    for (int y = 119; y <= 242; ++y) {
        for (int x = 112; x <= 251; ++x) {
            for (const auto *node = gpWorldLevelData[y * WORLD_COLS + x].pStructHead; node; node = node->pNext) {
                if (node->usIndex >= giNumberOfTiles)
                    continue;
                const auto &tile = gTileDatabase[node->usIndex];
                const auto *structure = tile.pDBStructureRef;
                if (!structure || structure->pDBStructure->ubNumberOfTiles != 1 ||
                    !(structure->pDBStructure->fFlags & STRUCTURE_TREE))
                    continue;
                ETRLEObject artwork{};
                if (!GetVideoObjectETRLEProperties(tile.hTileSurface, &artwork, tile.usRegionIndex))
                    continue;
                auto &palette = artwork.usHeight >= 72 ? tall : low;
                if (std::find(palette.begin(), palette.end(), node->usIndex) == palette.end())
                    palette.push_back(node->usIndex);
            }
        }
    }
    std::fprintf(stderr, "H14-ACCESS local palette tall=%zu low=%zu\n", tall.size(), low.size());
    if (tall.empty() && low.empty())
        return -1;

    struct Grove { int x, y, radius; };
    constexpr Grove groves[] = {
        {94, 98, 12}, {123, 80, 16}, {125, 108, 16}, {143, 111, 12},
        {152, 74, 16}, {168, 68, 13}, {183, 63, 18}, {204, 76, 15}, {215, 83, 14},
        {245, 90, 14}, {249, 70, 15}, {267, 101, 15}, {270, 69, 13}, {279, 87, 12},
        {282, 123, 16}, {287, 146, 12}, {292, 169, 16}, {311, 171, 13},
        {271, 195, 15}, {279, 220, 14}, {288, 246, 15}, {299, 227, 12},
        {271, 247, 13}, {259, 271, 16}, {231, 278, 17}, {226, 299, 13},
        {206, 292, 13}, {188, 284, 16}, {160, 278, 12}, {137, 269, 17},
        {116, 288, 12}, {106, 259, 16}, {91, 250, 13}, {68, 252, 14},
        {71, 220, 14}, {84, 212, 17}, {76, 191, 14}, {81, 170, 15},
        {91, 156, 17}, {84, 136, 14}, {91, 118, 13}
    };
    int placed = 0;
    for (const auto &grove : groves) {
        for (int y = grove.y - grove.radius; y <= grove.y + grove.radius; ++y) {
            for (int x = grove.x - grove.radius; x <= grove.x + grove.radius; ++x) {
                const int dx = x - grove.x, dy = y - grove.y;
                const auto sample = TerrainNoise(x, y);
                if (dx * dx + dy * dy > grove.radius * grove.radius || sample % 31 > 2 ||
                    IsWarehouseApproach(x, y) || !IsWarehouseFringe(x, y))
                    continue;
                const int grid = y * WORLD_COLS + x;
                if (!GridNoOnVisibleWorldTile(grid))
                    continue;
                const bool chooseTall = !tall.empty() && (low.empty() || sample % 31 == 0);
                const auto &palette = chooseTall ? tall : low;
                const auto image = palette[(sample >> 8) % palette.size()];
                if (AddStructToHead(grid, image))
                    ++placed;
            }
        }
    }
    return placed;
}

static int ScatterWarehouseGroundDetail()
{
    const auto palette = [](std::initializer_list<UINT32> types) {
        std::vector<UINT16> pieces;
        for (const auto type : types) {
            for (int sub = 1; sub <= 12; ++sub) {
                UINT16 image;
                ETRLEObject artwork{};
                if (!GetTileIndexFromTypeSubIndex(type, sub, &image))
                    continue;
                UINT32 actualType;
                if (!GetTileType(image, &actualType) || actualType != type)
                    continue;
                const auto &tile = gTileDatabase[image];
                if (!tile.hTileSurface || tile.pDBStructureRef || tile.ubTerrainID != NO_TERRAIN ||
                    tile.usRegionIndex >= tile.hTileSurface->usNumberOfObjects ||
                    !GetVideoObjectETRLEProperties(tile.hTileSurface, &artwork, tile.usRegionIndex))
                    continue;
                if (artwork.usHeight >= 4 && artwork.usHeight <= 42 && artwork.usWidth <= 57 &&
                    UsableSceneryDetail(image, artwork))
                    pieces.push_back(image);
            }
        }
        return pieces;
    };
    const auto grass = palette({DEBRISGRASS, DEBRISWEEDS});
    const auto stones = palette({DEBRISROCKS});
    if (grass.empty() && stones.empty())
        return -1;

    int tufts = 0, rocks = 0;
    for (int y = 52; y <= 307; ++y) {
        for (int x = 44; x <= 311; ++x) {
            const auto variation = TerrainNoise(x + 411, y + 230);
            const int fieldDensity = MeadowDensity(x + 221, y, 13);
            const int chance = 3 + fieldDensity / 21;
            if (variation % 100 >= static_cast<unsigned>(chance) || !IsWarehouseFringe(x, y) ||
                IsWarehouseApproach(x, y) || WarehouseCoreDistance(x, y) < 3)
                continue;
            const int grid = y * WORLD_COLS + x;
            if (!GridNoOnVisibleWorldTile(grid))
                continue;
            bool nearScenery = false;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    const auto &neighbor = gpWorldLevelData[grid + dy * WORLD_COLS + dx];
                    nearScenery |= neighbor.pStructHead || neighbor.pObjectHead;
                }
            }
            if (nearScenery)
                continue;
            const bool stone = !stones.empty() && (grass.empty() || (variation >> 7) % 8 == 0);
            const auto &choices = stone ? stones : grass;
            if (AddObjectToHead(grid, choices[(variation >> 11) % choices.size()]))
                ++(stone ? rocks : tufts);
        }
    }
    std::fprintf(stderr, "H14 scenery details: %d low plants and %d small stones\n", tufts, rocks);
    return tufts + rocks;
}

void BuildWarehouseApproaches()
{
    if (!LoadWorld("ALMAH14BASE.dat") || WORLD_ROWS != 360 || WORLD_COLS != 360 || giCurrentTilesetID != 28)
        throw std::runtime_error("resized warehouse fixture missing");
    const auto original = SnapshotMap(360);
    const auto rooms = ReadWarehouseRooms(100);

    struct RoadTile { int grid; UINT16 image; };
    std::vector<RoadTile> pieces;
    const auto suggest = [&](int x, int y, int sourceX, int sourceY) {
        const auto image = RoadPieceAt(sourceX, sourceY);
        if (image == NO_TILE || RoadPieceAt(x, y) != NO_TILE)
            return true;
        const int grid = y * WORLD_COLS + x;
        const auto &land = gpWorldLevelData[grid];
        if (land.sHeight || gusWorldRoomInfo[grid] || land.pStructHead || land.pObjectHead || land.pRoofHead) {
            std::fprintf(stderr, "H14 conflict at %d,%d for road from %d,%d height=%d room=%d structure=%d object=%d\n",
                x, y, sourceX, sourceY, land.sHeight, gusWorldRoomInfo[grid], !!land.pStructHead, !!land.pObjectHead);
            return false;
        }
        pieces.push_back({grid, image});
        return true;
    };

    if (RoadPieceAt(158, 234) == NO_TILE || RoadPieceAt(163, 239) == NO_TILE ||
        RoadPieceAt(162, 127) == NO_TILE) {
        std::fprintf(stderr, "H14-ACCESS road templates %u %u %u\n",
            RoadPieceAt(158, 234), RoadPieceAt(163, 239), RoadPieceAt(162, 127));
        throw std::runtime_error("the native road template is incomplete");
    }
    for (int y = 127; y <= 132; ++y) {
        for (int x = 109; x <= 154; ++x)
            if (!suggest(x, y, 162 + (x - 109) % 3, y))
                throw std::runtime_error("warehouse road collides with existing scenery");
        for (int x = 103; x <= 108; ++x)
            if (!suggest(x, y, x + 55, y + 107))
                throw std::runtime_error("warehouse road bend collides with existing scenery");
    }
    for (int y = 70; y <= 126; ++y)
        for (int x = 103; x <= 108; ++x)
            if (!suggest(x, y, x + 55, 231 + y % 3))
                throw std::runtime_error("warehouse north leg collides with existing scenery");
    for (const auto &piece : pieces)
        if (!AddObjectToHead(piece.grid, piece.image))
            throw std::runtime_error("could not place warehouse road artwork");

    const int ground = PaintWarehouseGround();
    const int trees = PlantWarehouseFringe();
    const int details = ScatterWarehouseGroundDetail();
    if (trees <= 0 || !ground || details <= 0) {
        std::fprintf(stderr, "H14-ACCESS landscape ground=%d trees=%d details=%d\n", ground, trees, details);
        throw std::runtime_error("warehouse landscape missing native assets");
    }

    const int north = 108 + 80 * WORLD_COLS;
    const int east = 259 + 85 * WORLD_COLS;
    const int south = 291 + 239 * WORLD_COLS;
    const int west = 65 + 239 * WORLD_COLS;
    gMapInformation.sNorthGridNo = north;
    gMapInformation.sEastGridNo = east;
    gMapInformation.sSouthGridNo = south;
    gMapInformation.sWestGridNo = west;
    CompileWorldTerrainIDs();
    CompileWorldMovementCosts();
    GenerateMapEdgepoints(TRUE);
    std::fprintf(stderr, "H14-ACCESS visible=%d,%d,%d,%d edgepoints=%u,%u,%u,%u\n",
        GridNoOnVisibleWorldTile(north), GridNoOnVisibleWorldTile(east),
        GridNoOnVisibleWorldTile(south), GridNoOnVisibleWorldTile(west),
        gus1stNorthEdgepointArraySize, gus1stEastEdgepointArraySize,
        gus1stSouthEdgepointArraySize, gus1stWestEdgepointArraySize);
    if (!GridNoOnVisibleWorldTile(north) || !GridNoOnVisibleWorldTile(east) ||
        !GridNoOnVisibleWorldTile(south) || !GridNoOnVisibleWorldTile(west) ||
        !gus1stNorthEdgepointArraySize || !gus1stEastEdgepointArraySize ||
        !gus1stSouthEdgepointArraySize || !gus1stWestEdgepointArraySize)
        throw std::runtime_error("one warehouse approach does not reach the tactical map edge");
    std::fprintf(stderr, "H14-ACCESS road=%zu ground=%d plants=%d N/E/S/W edgepoints=%u,%u,%u,%u\n",
        pieces.size(), ground, trees, gus1stNorthEdgepointArraySize, gus1stEastEdgepointArraySize,
        gus1stSouthEdgepointArraySize, gus1stWestEdgepointArraySize);
    ClearSerializedPadding();
    if (!SaveWorld("ALMAH14QA.dat") || !LoadWorld("ALMAH14QA.dat") ||
        WORLD_COLS != 360 || WORLD_ROWS != 360)
        throw std::runtime_error("warehouse approaches could not be saved and loaded");
    for (const auto &piece : pieces)
        if (RoadPieceAt(piece.grid % WORLD_COLS, piece.grid / WORLD_COLS) != piece.image)
            throw std::runtime_error("warehouse road artwork changed on reload");
    auto reloaded = SnapshotMap(360);
    for (int direction : {0, 1, 2, 3})
        reloaded.entries[direction] = original.entries[direction];
    VerifyPreservedContent(original, reloaded);
    if (rooms != ReadWarehouseRooms(100))
        throw std::runtime_error("warehouse room allocation changed after landscaping");
    if (gMapInformation.sNorthGridNo != north || gMapInformation.sEastGridNo != east ||
        gMapInformation.sSouthGridNo != south || gMapInformation.sWestGridNo != west)
        throw std::runtime_error("warehouse approach went missing on reload");
    std::fprintf(stderr, "H14-ACCESS warehouse contents and entrances verified after save and reload\n");
}

} // namespace

void RebuildH14()
{
    BuildWarehouseBase();
    BuildWarehouseApproaches();
}

} // namespace aimnas_map
