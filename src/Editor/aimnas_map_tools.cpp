// Modified 2026-12-13 by the JA2 Native Port contributors: verify and prepare relocated original map data.
#include "aimnas_map_tools.h"
#include "worlddef.h"
#include "worldman.h"
#include "vobject.h"
#include "tiledef.h"
#include "smooth.h"
#include "Map Information.h"
#include "Soldier Init List.h"
#include "World Items.h"
#include "Exit Grids.h"
#include "Scheduling.h"
#include "Keys.h"
#include "Render Fun.h"
#include <algorithm>
#include <cstdlib>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <stdexcept>

extern INT16 gbSmoothStruct[];
extern INT16 gbSmoothWaterStruct[];

namespace aimnas_map {

unsigned TerrainNoise(int x, int y)
{
    unsigned value = static_cast<unsigned>(x) * 15731u ^ static_cast<unsigned>(y) * 789221u;
    value = (value ^ (value >> 13)) * 1274126177u;
    return value ^ (value >> 16);
}

int MeadowDensity(int x, int y, int spacing)
{
    const int column = x / spacing, row = y / spacing;
    const int offsetX = x % spacing, offsetY = y % spacing;
    const auto value = [](int a, int b) { return static_cast<int>(TerrainNoise(a, b) & 255); };
    const int top = value(column, row) * (spacing - offsetX) + value(column + 1, row) * offsetX;
    const int bottom = value(column, row + 1) * (spacing - offsetX) + value(column + 1, row + 1) * offsetX;
    return (top * (spacing - offsetY) + bottom * offsetY) / (spacing * spacing);
}

bool UsableSceneryDetail(UINT16 tileIndex, const ETRLEObject &art)
{
    const auto *image = gTileDatabase[tileIndex].hTileSurface;
    if (!image || !image->pPaletteEntry || !image->pPixData || art.uiDataOffset > image->uiSizePixData ||
        art.uiDataLength > image->uiSizePixData - art.uiDataOffset)
        return false;
    const auto *data = reinterpret_cast<const unsigned char *>(image->pPixData) + art.uiDataOffset;
    const auto *end = data + art.uiDataLength;
    unsigned opaque = 0, vivid = 0, pale = 0;
    while (data < end) {
        const auto run = *data++;
        if (run & 128)
            continue;
        if (end - data < run)
            return false;
        for (unsigned i = 0; i < run; ++i) {
            const auto &pixel = image->pPaletteEntry[*data++];
            vivid += pixel.peRed > 155 && pixel.peRed * 2 > pixel.peGreen * 3 && pixel.peRed * 2 > pixel.peBlue * 3;
            pale += pixel.peRed > 150 && pixel.peGreen > 150 && pixel.peBlue > 150;
            ++opaque;
        }
    }
    // Missing slots in this palette can use a bright red-on-white editor marker.
    return opaque && !(vivid * 45 > opaque && pale * 7 > opaque);
}

bool SmoothWaterLayer(int grid, UINT32 type, UINT16 &image)
{
    UINT16 originalImage = 0, originalSubtype = 0;
    if (!TypeExistsInLandLayer(grid, type, &originalImage) ||
        !GetTypeSubIndexFromTileIndex(type, originalImage, &originalSubtype))
        return false;

    const int x = grid % WORLD_COLS, y = grid / WORLD_COLS;
    // Bit layout shared with the editor's water edge table, including diagonal neighbors.
    unsigned mask = 2;
    unsigned present = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx, mask <<= 1) {
            const int column = x + dx, row = y + dy;
            UINT16 neighbor;
            if (column >= 0 && column < WORLD_COLS && row >= 0 && row < WORLD_ROWS &&
                TypeExistsInLandLayer(row * WORLD_COLS + column, type, &neighbor))
                present |= mask;
        }
    }

    const unsigned variation = TerrainNoise(x, y) >> 16;
    UINT16 choice = originalSubtype <= 10 ? originalSubtype : 1 + variation % 10;
    for (const auto *row = gbSmoothWaterStruct; row[0] != -1; row += 4) {
        if (static_cast<unsigned>(row[0]) != present)
            continue;
        choice = originalSubtype == row[2] || originalSubtype == row[3] ?
            originalSubtype : row[2 + variation % row[1]];
        break;
    }
    return GetTileIndexFromTypeSubIndex(type, choice, &image);
}

OriginalLand CaptureOriginalLand()
{
    OriginalLand old(160 * 160);
    for (size_t grid = 0; grid < old.size(); ++grid)
        for (auto *node = gpWorldLevelData[grid].pLandHead; node; node = node->pNext)
            old[grid].push_back(node->usIndex);
    return old;
}

bool SetGeneratedBase(const OriginalLand &old, bool replaceExterior)
{
    size_t translated = 0, exterior = 0;
    for (int y = 0; y < 360; ++y) {
        for (int x = 0; x < 360; ++x) {
            const bool inside = x >= 100 && x < 260 && y >= 100 && y < 260;
            auto *node = gpWorldLevelData[360 * y + x].pLandHead;
            if (inside) {
                for (const auto originalIndex : old[160 * (y - 100) + x - 100]) {
                    if (!node || node->usIndex != originalIndex) return false;
                    node = node->pNext;
                }
            }

            // The editor fills the expanded exterior and appends exactly one base
            // tile behind each original stack. The original source itself is intact.
            UINT32 tileType = 0;
            UINT16 subtype = 0, newTile = 0;
            if (!node || node->pNext || !GetTileType(node->usIndex, &tileType) ||
                tileType != FIRSTTEXTURE ||
                !GetTypeSubIndexFromTileIndex(FIRSTTEXTURE, node->usIndex, &subtype) ||
                subtype == 0 || subtype > 10 ||
                !GetTileIndexFromTypeSubIndex(FIRSTTEXTURE, 1 + TerrainNoise(x, y) % 10, &newTile))
                return false;
            if (inside || replaceExterior)
                node->usIndex = newTile;
            if (inside) {
                ++translated;
            } else {
                ++exterior;
            }
        }
    }
    std::fprintf(stderr, "AIMNAS verified generated base on %zu translated and %zu exterior tiles\n", translated, exterior);
    return true;
}

bool SmoothTerrainLayer(int grid, UINT32 type, UINT16 &image)
{
    UINT16 originalImage = 0, originalSubtype = 0, neighbor = 0;
    if (!TypeExistsInLandLayer(grid, type, &originalImage) ||
        !GetTypeSubIndexFromTileIndex(type, originalImage, &originalSubtype))
        return false;
    const int x = grid % WORLD_COLS, y = grid / WORLD_COLS;
    const int north = y > 0 && !TypeExistsInLandLayer(grid - WORLD_COLS, type, &neighbor) ? 3 : 0;
    const int east = x + 1 < WORLD_COLS && !TypeExistsInLandLayer(grid + 1, type, &neighbor) ? 5 : 0;
    const int south = y + 1 < WORLD_ROWS && !TypeExistsInLandLayer(grid + WORLD_COLS, type, &neighbor) ? 7 : 0;
    const int west = x > 0 && !TypeExistsInLandLayer(grid - 1, type, &neighbor) ? 11 : 0;
    const int edgeMask = north + east + south + west;
    const unsigned variation = TerrainNoise(x, y) >> 16;
    UINT16 choice = originalSubtype <= 10 ? originalSubtype : 1 + variation % 10;
    for (const auto *row = gbSmoothStruct; row[0] != -1; row += 6) {
        if (row[0] != edgeMask) continue;
        choice = originalSubtype == row[2] || originalSubtype == row[3] ?
            originalSubtype : row[2 + variation % row[1]];
        break;
    }
    return GetTileIndexFromTypeSubIndex(type, choice, &image);
}

void ClearSerializedPadding()
{
    using WorldItem = WORLDITEM;
    for (auto &item : gWorldItems) {
        if (!item.fExists) continue;
        auto *bytes = reinterpret_cast<unsigned char *>(&item);
        const auto afterExists = offsetof(WorldItem,fExists) + sizeof(WorldItem::fExists);
        const auto afterLevel = offsetof(WorldItem,ubLevel) + sizeof(WorldItem::ubLevel);
        std::memset(bytes + afterExists, 0, offsetof(WorldItem,sGridNo) - afterExists);
        std::memset(bytes + afterLevel, 0, offsetof(WorldItem,usFlags) - afterLevel);
    }
    using Basic = BASIC_SOLDIERCREATE_STRUCT;
    for (auto *node = gSoldierInitHead; node; node = node->next) {
        auto *bytes = reinterpret_cast<unsigned char *>(node->pBasicPlacement);
        const auto initial = offsetof(Basic,fDetailedPlacement) + sizeof(Basic::fDetailedPlacement);
        const auto beforePatrol = offsetof(Basic,bBodyType) + sizeof(Basic::bBodyType);
        const auto last = offsetof(Basic,fHasKeys) + sizeof(Basic::fHasKeys);
        std::memset(bytes + initial, 0, offsetof(Basic,usStartingGridNo) - initial);
        std::memset(bytes + beforePatrol, 0, offsetof(Basic,sPatrolGrid) - beforePatrol);
        std::memset(bytes + last, 0, sizeof(Basic) - last);
    }
}

AuditMap SnapshotMap(int mapSize)
{
    auto originalGrid = [mapSize](int grid) {
        if (grid < 0 || mapSize == 160)
            return grid;
        const int row = grid / mapSize - 100, col = grid % mapSize - 100;
        return row < 0 || col < 0 || row >= 160 || col >= 160 ? -1000000 - grid : row * 160 + col;
    };
    AuditMap map;
    map.entries = {originalGrid(gMapInformation.sNorthGridNo), originalGrid(gMapInformation.sEastGridNo),
        originalGrid(gMapInformation.sSouthGridNo), originalGrid(gMapInformation.sWestGridNo),
        originalGrid(gMapInformation.sCenterGridNo), originalGrid(gMapInformation.sIsolatedGridNo)};
    for (const auto& item : gWorldItems)
        if (item.fExists)
            map.items.emplace_back(originalGrid(item.sGridNo), item.object.usItem, item.ubLevel);
    for (auto* soldier = gSoldierInitHead; soldier; soldier = soldier->next)
        map.placements.emplace_back(originalGrid(soldier->pBasicPlacement->usStartingGridNo),
            soldier->pBasicPlacement->bTeam, soldier->pDetailedPlacement ? int(soldier->pDetailedPlacement->ubProfile) : -1);
    // The native editor omits orphaned door records when serializing.
    for (unsigned i = 0; i < gubNumDoors; ++i)
        if (OpenableAtGridNo(DoorTable[i].sGridNo))
            map.doors.emplace_back(originalGrid(DoorTable[i].sGridNo), DoorTable[i].ubLockID, DoorTable[i].ubTrapID);
    for (int grid = 0; grid < WORLD_MAX; ++grid) {
        EXITGRID exit;
        if (GetExitGrid(grid, &exit))
            map.exits.emplace_back(originalGrid(grid), exit.usGridNo, exit.ubGotoSectorX, exit.ubGotoSectorY, exit.ubGotoSectorZ);
    }
    for (auto* node = gpScheduleList; node; node = node->next)
        for (int action = 0; action < MAX_SCHEDULE_ACTIONS; ++action)
            map.schedules.emplace_back(node->ubScheduleID, action, node->ubAction[action], node->usTime[action],
                originalGrid(static_cast<INT32>(node->usData1[action])), originalGrid(static_cast<INT32>(node->usData2[action])));
    std::sort(map.items.begin(), map.items.end());
    std::sort(map.placements.begin(), map.placements.end());
    std::sort(map.exits.begin(), map.exits.end());
    std::sort(map.doors.begin(), map.doors.end());
    return map;
}

void VerifyPreservedContent(const AuditMap& expected, const AuditMap& actual)
{
    if (expected == actual)
        return;
    std::fprintf(stderr, "AIM-EDITOR mismatch entries=%d items=%d placements=%d exits=%d doors=%d schedules=%d\n",
        expected.entries != actual.entries, expected.items != actual.items,
        expected.placements != actual.placements, expected.exits != actual.exits, expected.doors != actual.doors, expected.schedules != actual.schedules);
    throw std::runtime_error("map content changed");
}

UINT16 RoadPieceAt(int x, int y)
{
    for (const auto *node = gpWorldLevelData[y * WORLD_COLS + x].pObjectHead; node; node = node->pNext) {
        UINT32 type;
        if (GetTileType(node->usIndex, &type) && type == ROADPIECES)
            return node->usIndex;
    }
    return NO_TILE;
}

int PaintTrail(const TrailKnot *knots, int count, int centerWidth, bool softEnd)
{
    std::vector<int> painted;
    std::vector<bool> used(WORLD_MAX);
    for (int leg = 1; leg < count; ++leg) {
        const auto start = knots[leg - 1];
        const auto end = knots[leg];
        const int steps = std::max(std::abs(end.x - start.x), std::abs(end.y - start.y));
        if (!steps)
            continue;
        for (int step = 0; step <= steps; ++step) {
            const int x = start.x + (end.x - start.x) * step / steps;
            const int y = start.y + (end.y - start.y) * step / steps;
            const bool taper = softEnd && leg + 1 == count;
            const int width = taper ? std::max(1, centerWidth * (steps - step) / steps) : centerWidth;
            for (int dy = -width; dy <= width; ++dy) {
                for (int dx = -width; dx <= width; ++dx) {
                    if (dx * dx + dy * dy > width * width)
                        continue;
                    const int col = x + dx, row = y + dy;
                    if (col < 0 || row < 0 || col >= WORLD_COLS || row >= WORLD_ROWS)
                        continue;
                    const int grid = row * WORLD_COLS + col;
                    if (used[grid] || gusWorldRoomInfo[grid] || gpWorldLevelData[grid].sHeight ||
                        gpWorldLevelData[grid].pRoofHead || gpWorldLevelData[grid].pObjectHead)
                        continue;
                    UINT16 water;
                    if (TypeExistsInLandLayer(grid, REGWATERTEXTURE, &water) ||
                        TypeExistsInLandLayer(grid, DEEPWATERTEXTURE, &water))
                        continue;
                    const unsigned noise = TerrainNoise(col, row);
                    if ((dx * dx + dy * dy == width * width || (taper && step * 2 > steps)) &&
                        noise % 5 == 0)
                        continue;
                    UINT16 image;
                    if (GetTileIndexFromTypeSubIndex(SEVENTHTEXTURE, 1 + noise % 10, &image) &&
                        SetLandIndex(grid, image, SEVENTHTEXTURE, FALSE)) {
                        used[grid] = true;
                        painted.push_back(grid);
                    }
                }
            }
        }
    }
    for (const int grid : painted) {
        UINT16 image;
        if (SmoothTerrainLayer(grid, SEVENTHTEXTURE, image))
            SetLandIndex(grid, image, SEVENTHTEXTURE, FALSE);
    }
    return static_cast<int>(painted.size());
}

} // namespace aimnas_map
