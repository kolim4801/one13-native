// Modified 2026-12-13 by the JA2 Native Port contributors: rebuild AIMNAS Alma H13 from the installed original maps and tilesets.
#include "aimnas_map_tools.h"
#include "ja2_msvc_rand.h"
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

void ResizeOwnedAlma()
{
    if (!LoadWorld("H13.dat") || WORLD_ROWS != 160 || WORLD_COLS != 160)
        throw std::runtime_error("cannot load original H13");
    const auto original = SnapshotMap(160);
    const auto authoredLand = CaptureOriginalLand();
    JA2_srand(2066624095u);
    gfResizeMapOnLoading = TRUE;
    iNewMapWorldRows = iNewMapWorldCols = 360;
    if (!LoadWorld("H13.dat") || WORLD_ROWS != 360 || WORLD_COLS != 360)
        throw std::runtime_error("cannot enlarge H13");
    if (!SetGeneratedBase(authoredLand, false))
        throw std::runtime_error("stock land stack changed during resize");
    VerifyPreservedContent(original, SnapshotMap(360));
    if (!SaveWorld("AIMQA.dat") || !LoadWorld("AIMQA.dat") || WORLD_ROWS != 360 || WORLD_COLS != 360)
        throw std::runtime_error("cannot save/reload expanded H13");
    VerifyPreservedContent(original, SnapshotMap(360));
}

int PlantAlmaVerge()
{
    std::vector<UINT16> nativeTrees;
    for (int y = 175; y <= 240; ++y) {
        for (int x = 145; x <= 217; ++x) {
            for (const auto *node = gpWorldLevelData[y * WORLD_COLS + x].pStructHead; node; node = node->pNext) {
                if (node->usIndex >= giNumberOfTiles)
                    continue;
                const auto *tile = gTileDatabase[node->usIndex].pDBStructureRef;
                if (tile && tile->pDBStructure->ubNumberOfTiles == 1 &&
                    (tile->pDBStructure->fFlags & STRUCTURE_TREE))
                    nativeTrees.push_back(node->usIndex);
            }
        }
    }
    std::sort(nativeTrees.begin(), nativeTrees.end());
    nativeTrees.erase(std::unique(nativeTrees.begin(), nativeTrees.end()), nativeTrees.end());
    if (nativeTrees.empty())
        return -1;

    // Grove positions leave both shoulders and the full southern insertion area clear.
    constexpr int plants[][2] = {
        {221, 216}, {225, 214}, {226, 218}, {232, 214}, {229, 210},
        {236, 213}, {240, 210}, {238, 216}, {227, 233}, {230, 235},
        {235, 230}, {250, 239}, {252, 235}, {252, 240}, {255, 237},
        {274, 218}, {277, 221}, {275, 225}, {279, 228}, {279, 231},
        {282, 231}, {274, 238}, {276, 244}, {280, 241},
        {256, 248}, {252, 250}, {251, 254}, {257, 255}, {256, 259},
        {274, 252}, {275, 255}, {274, 259}
    };
    int placed = 0;
    for (const auto &point : plants) {
        const int x = point[0], y = point[1];
        const int grid = y * WORLD_COLS + x;
        const auto &land = gpWorldLevelData[grid];
        if (!GridNoOnVisibleWorldTile(grid) || gusWorldRoomInfo[grid] ||
            land.pStructHead || land.pObjectHead || land.pRoofHead)
            continue;
        const auto image = nativeTrees[(x * 17 + y * 31 + x * y) % nativeTrees.size()];
        if (AddStructToHead(grid, image))
            ++placed;
    }
    std::fprintf(stderr, "ALMA verge %d native trees across %zu original tree images\n", placed, nativeTrees.size());
    return placed;
}

static void BuildSouthRoad()
{
    if (!LoadWorld("AIMQA.dat") || WORLD_ROWS != 360 || WORLD_COLS != 360 || giCurrentTilesetID != 26)
        throw std::runtime_error("the resized AIMNAS Alma fixture is missing");
    const auto original = SnapshotMap(360);
    struct RoadTile {
        int grid;
        UINT16 image;
    };
    std::vector<RoadTile> extension;
    const auto suggest = [&](int x, int y, int sourceX, int sourceY) {
        const auto image = RoadPieceAt(sourceX, sourceY);
        const int grid = y * WORLD_COLS + x;
        // Empty cells form part of the curved shoulder in the original stamp.
        if (image == NO_TILE || RoadPieceAt(x, y) != NO_TILE)
            return true;
        const auto &land = gpWorldLevelData[grid];
        if (land.sHeight || gusWorldRoomInfo[grid] || land.pStructHead || land.pObjectHead || land.pRoofHead) {
            std::fprintf(stderr, "ALMA conflict on %d,%d height=%d room=%d structure=%d object=%d roof=%d\n",
                x, y, land.sHeight, gusWorldRoomInfo[grid], !!land.pStructHead, !!land.pObjectHead, !!land.pRoofHead);
            return false;
        }
        extension.push_back({grid, image});
        return true;
    };
    // Continue the eastern arm of Alma's road with its existing three-column
    // pattern, then reuse the existing bend and straight lane from the town.
    for (int y = 220; y <= 225; ++y) {
        for (int x = 217; x < 263; ++x)
            if (!suggest(x, y, 182 + (x - 182) % 3, y - 30))
                throw std::runtime_error("Alma straight road overlaps the old map");
        for (int x = 263; x <= 268; ++x)
            if (!suggest(x, y, x - 78, y - 30))
                throw std::runtime_error("Alma corner overlaps the old map");
    }
    // The target center column aligns with I13's existing north road.
    const int center = 266;
    int last = 226;
    while (GridNoOnVisibleWorldTile((last + 1) * WORLD_COLS + center))
        ++last;
    for (int y = 226; y <= last + 8; ++y)
        for (int x = 263; x <= 268; ++x)
            if (!suggest(x, y, x - 78, 196 + (y - 226) % 3))
                throw std::runtime_error("Alma south road overlaps the old map");

    for (const auto &tile : extension)
        if (!AddObjectToHead(tile.grid, tile.image))
            throw std::runtime_error("could not place a road piece");
    if (PlantAlmaVerge() <= 0)
        throw std::runtime_error("no native plants were added to the verge");
    const auto entry = (last - 3) * WORLD_COLS + center;
    gMapInformation.sSouthGridNo = entry;
    CompileWorldTerrainIDs();
    CompileWorldMovementCosts();
    GenerateMapEdgepoints(TRUE);
    if (!gus1stSouthEdgepointArraySize || GetTerrainType(entry) != DIRT_ROAD)
        throw std::runtime_error("Alma south edge is not connected");
    std::fprintf(stderr, "ALMA extension %zu road pieces, south entry %d,%d, southern visible road through %d,%d, edgepoints %u\n",
        extension.size(), center, last - 3, center, last, gus1stSouthEdgepointArraySize);
    if (!SaveWorld("ALMARDQA.dat") || !LoadWorld("ALMARDQA.dat"))
        throw std::runtime_error("Alma road could not be saved and loaded");
    auto reloaded = SnapshotMap(360);
    reloaded.entries[2] = original.entries[2];
    VerifyPreservedContent(original, reloaded);
    if (gMapInformation.sSouthGridNo != entry)
        throw std::runtime_error("Alma south entry changed after reloading");
    for (const auto &tile : extension)
        if (RoadPieceAt(tile.grid % WORLD_COLS, tile.grid / WORLD_COLS) != tile.image)
            throw std::runtime_error("a road piece changed after reloading");
    std::fprintf(stderr, "ALMA road and original map structures preserved after save and reload\n");
}

static UINT16 RoadSubtype(int x, int y)
{
    const UINT16 image = RoadPieceAt(x, y);
    UINT16 index;
    return image != NO_TILE && GetTypeSubIndexFromTileIndex(ROADPIECES, image, &index) ? index : 0;
}

static bool NewApproachTile(int x, int y)
{
    // Keep landscaping outside of the translated 160x160 map core.
    if (x >= 100 && x < 260 && y >= 100 && y < 260)
        return false;
    const int grid = y * WORLD_COLS + x;
    const auto &land = gpWorldLevelData[grid];
    return land.sHeight == 0 && !gusWorldRoomInfo[grid] && !land.pStructHead &&
           !land.pObjectHead && !land.pRoofHead;
}

static int PaintNorthTrack()
{
    std::vector<int> track;
    for (int y = 33; y < 100; ++y) {
        for (int x = 113; x < 174; ++x) {
            const int depth = x + y - 172;
            if (depth < 0 || depth > 98 || !NewApproachTile(x, y))
                continue;
            const int rock = 80 + depth * depth / 260;
            const int width = depth < 76 ? 5 : 4 - (depth - 76) / 7;
            const int fromCenter = std::abs(x - y - rock);
            if (fromCenter > width || (fromCenter == width && TerrainNoise(x, y) % 4 == 0))
                continue;
            UINT16 tile;
            const auto variation = 1 + TerrainNoise(x, y) % 10;
            const int grid = y * WORLD_COLS + x;
            if (GetTileIndexFromTypeSubIndex(SEVENTHTEXTURE, variation, &tile) &&
                SetLandIndex(grid, tile, SEVENTHTEXTURE, FALSE))
                track.push_back(grid);
        }
    }
    for (const int grid : track) {
        UINT16 tile;
        if (SmoothTerrainLayer(grid, SEVENTHTEXTURE, tile))
            SetLandIndex(grid, tile, SEVENTHTEXTURE, FALSE);
    }
    return track.size();
}

static int PlantApproachGroves()
{
    std::vector<UINT16> tall, low;
    for (int y = 175; y <= 240; ++y) {
        for (int x = 145; x <= 217; ++x) {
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
                auto &palette = artwork.usHeight >= 55 ? tall : low;
                if (std::find(palette.begin(), palette.end(), node->usIndex) == palette.end())
                    palette.push_back(node->usIndex);
            }
        }
    }
    if (tall.empty() || low.empty())
        return -1;

    struct Grove { int x, y, radius; };
    constexpr Grove groves[] = {
        {114, 281, 7}, {124, 282, 7}, {137, 283, 6}, {125, 304, 8}, {143, 304, 7},
        {141, 266, 8}, {164, 282, 8}, {165, 269, 7}, {143, 250, 7}, {164, 252, 7},
        {126, 62, 7}, {131, 76, 8}, {144, 54, 7}, {154, 63, 8}, {159, 74, 7},
        {146, 86, 8}, {168, 89, 8}, {223, 53, 7}, {216, 63, 8}, {227, 83, 8},
        {236, 76, 7}, {248, 76, 8}, {233, 43, 7}, {239, 51, 7}, {204, 88, 8}
    };
    int placed = 0;
    for (const auto &grove : groves) {
        for (int y = grove.y - grove.radius; y <= grove.y + grove.radius; ++y) {
            for (int x = grove.x - grove.radius; x <= grove.x + grove.radius; ++x) {
                const int dx = x - grove.x, dy = y - grove.y;
                const unsigned sample = TerrainNoise(x, y);
                if (dx * dx + dy * dy > grove.radius * grove.radius || sample % 19 > 2 ||
                    !NewApproachTile(x, y))
                    continue;
                const int grid = y * WORLD_COLS + x;
                UINT16 existing;
                if (!GridNoOnVisibleWorldTile(grid) || TypeExistsInLandLayer(grid, SEVENTHTEXTURE, &existing) ||
                    (y >= 288 && y <= 299 && x < 159) || (x >= 148 && x <= 159 && y >= 231 && y < 300) ||
                    (x >= 210 && y < 100 && (std::abs(x + y - 302) <= 6 || std::abs(x + y - 286) <= 5)))
                    continue;
                const auto &palette = sample % 19 == 0 ? tall : low;
                const auto image = palette[(sample >> 8) % palette.size()];
                if (AddStructToHead(grid, image))
                    ++placed;
            }
        }
    }
    return placed;
}

static void BuildRemainingApproaches()
{
    // The warehouse loop provides the matching native corner geometry.
    if (!LoadWorld("H14.dat") || WORLD_COLS != 160 || giCurrentTilesetID != 28)
        throw std::runtime_error("the original warehouse road is missing");
    UINT16 corner[6][6];
    for (int dy = 0; dy < 6; ++dy)
        for (int dx = 0; dx < 6; ++dx)
            corner[dy][dx] = RoadSubtype(88 + dx, 134 + dy);
    if (corner[0][0] != 144 || corner[5][0] != 139 || corner[3][5] != 135)
        throw std::runtime_error("the warehouse road uses an unexpected corner");

    if (!LoadWorld("ALMARDQA.dat") || WORLD_COLS != 360 || WORLD_ROWS != 360 || giCurrentTilesetID != 26)
        throw std::runtime_error("the expanded Alma road fixture is missing");
    const auto original = SnapshotMap(360);
    constexpr int westY = 293;
    int westLimit = 151;
    while (GridNoOnVisibleWorldTile(westY * WORLD_COLS + westLimit - 1))
        --westLimit;

    struct RoadTile {
        int grid;
        UINT16 image;
    };
    std::vector<RoadTile> pieces;
    const auto stamp = [&](int x, int y, UINT16 index) {
        if (!index || RoadPieceAt(x, y) != NO_TILE)
            return true;
        const int grid = y * WORLD_COLS + x;
        const auto &cell = gpWorldLevelData[grid];
        if (cell.sHeight || gusWorldRoomInfo[grid] || cell.pStructHead || cell.pObjectHead || cell.pRoofHead) {
            std::fprintf(stderr, "ALMA conflict on %d,%d height=%d room=%d structure=%d object=%d roof=%d\n",
                x, y, cell.sHeight, gusWorldRoomInfo[grid], !!cell.pStructHead, !!cell.pObjectHead, !!cell.pRoofHead);
            return false;
        }
        UINT16 image;
        if (!GetTileIndexFromTypeSubIndex(ROADPIECES, index, &image))
            return false;
        pieces.push_back({grid, image});
        return true;
    };
    // Finish the original south-going arm in the town's existing palette.
    for (int y = 232; y < 291; ++y)
        for (int x = 151; x <= 156; ++x)
            if (!stamp(x, y, RoadSubtype(x, 226 + (y - 226) % 3)))
                throw std::runtime_error("Alma western arm overlaps the core map");
    for (int y = 291; y <= 296; ++y) {
        for (int x = westLimit - 8; x < 151; ++x)
            if (!stamp(x, y, RoadSubtype(166 + (x + 2) % 3, 220 + y - 291)))
                throw std::runtime_error("Alma west road overlaps the core map");
        for (int x = 151; x <= 156; ++x)
            if (!stamp(x, y, corner[y - 291][x - 151]))
                throw std::runtime_error("Alma west bend overlaps the core map");
    }

    for (const auto &piece : pieces)
        if (!AddObjectToHead(piece.grid, piece.image))
            throw std::runtime_error("Alma west road could not be placed");
    const int track = PaintNorthTrack();
    const int groves = PlantApproachGroves();
    if (!track || groves <= 0)
        throw std::runtime_error("north track or native groves could not be painted");
    std::fprintf(stderr, "ALMA landscaped %d rocky track tiles and %d native trees and shrubs\n", track, groves);

    // Match the projected lane of the neighboring south, west and east entries.
    // Only the west approach has a road on both sides.
    int north = 133 + 54 * WORLD_COLS;
    int east = 238 + 64 * WORLD_COLS;
    int west = westLimit + 3 + westY * WORLD_COLS;
    gMapInformation.sNorthGridNo = north;
    gMapInformation.sEastGridNo = east;
    gMapInformation.sWestGridNo = west;
    CompileWorldTerrainIDs();
    CompileWorldMovementCosts();
    GenerateMapEdgepoints(TRUE);
    if (!GridNoOnVisibleWorldTile(north) || !GridNoOnVisibleWorldTile(east) ||
        !gus1stNorthEdgepointArraySize || !gus1stEastEdgepointArraySize ||
        !gus1stWestEdgepointArraySize || GetTerrainType(west) != DIRT_ROAD)
        throw std::runtime_error("Alma entries are not connected to their edge");
    std::fprintf(stderr, "ALMA entries N=%d,%d E=%d,%d W=%d,%d west-pieces=%zu counts=%u,%u,%u\n",
        north % WORLD_COLS, north / WORLD_COLS, east % WORLD_COLS, east / WORLD_COLS,
        west % WORLD_COLS, west / WORLD_COLS, pieces.size(), gus1stNorthEdgepointArraySize,
        gus1stEastEdgepointArraySize, gus1stWestEdgepointArraySize);
    ClearSerializedPadding();
    if (!SaveWorld("ALMAALLQA.dat") || !LoadWorld("ALMAALLQA.dat"))
        throw std::runtime_error("Alma approaches could not be saved and loaded");
    for (const auto &piece : pieces)
        if (RoadPieceAt(piece.grid % WORLD_COLS, piece.grid / WORLD_COLS) != piece.image)
            throw std::runtime_error("a west road piece failed to round-trip");
    auto reloaded = SnapshotMap(360);
    for (int direction : {0, 1, 3})
        reloaded.entries[direction] = original.entries[direction];
    VerifyPreservedContent(original, reloaded);
    if (gMapInformation.sNorthGridNo != north || gMapInformation.sEastGridNo != east ||
        gMapInformation.sWestGridNo != west)
        throw std::runtime_error("Alma approaches changed after reloading");
    std::fprintf(stderr, "ALMA west road pieces and map objects preserved after save and reload\n");
}

} // namespace

void RebuildH13()
{
    ResizeOwnedAlma();
    BuildSouthRoad();
    BuildRemainingApproaches();
}

} // namespace aimnas_map
