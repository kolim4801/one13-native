// Modified 2026-12-13 by the JA2 Native Port contributors: share the native Alma map transforms and content checks.
#pragma once

#include "Types.h"
#include <array>
#include <cstddef>
#include <tuple>
#include <vector>

struct tagETRLEObject;

namespace aimnas_map {

using OriginalLand = std::vector<std::vector<UINT16>>;

struct AuditMap {
    std::array<int, 6> entries;
    std::vector<std::tuple<int, int, int>> items;
    std::vector<std::tuple<int, int, int>> placements;
    std::vector<std::tuple<int, int, int, int, int>> exits;
    std::vector<std::tuple<int, int, int>> doors;
    std::vector<std::tuple<int, int, int, int, int, int>> schedules;
    bool operator==(const AuditMap& rhs) const {
        return entries == rhs.entries && items == rhs.items && placements == rhs.placements
            && exits == rhs.exits && doors == rhs.doors && schedules == rhs.schedules;
    }
};

unsigned TerrainNoise(int x, int y);
int MeadowDensity(int x, int y, int spacing);
bool UsableSceneryDetail(UINT16 tileIndex, const tagETRLEObject &art);
bool SmoothWaterLayer(int grid, UINT32 type, UINT16 &image);
OriginalLand CaptureOriginalLand();
bool SetGeneratedBase(const OriginalLand &original, bool replaceExterior);
bool SmoothTerrainLayer(int grid, UINT32 type, UINT16 &image);
void ClearSerializedPadding();
AuditMap SnapshotMap(int mapSize);
void VerifyPreservedContent(const AuditMap& expected, const AuditMap& actual);
UINT16 RoadPieceAt(int x, int y);

struct TrailKnot { int x, y; };
int PaintTrail(const TrailKnot *knots, int count, int centerWidth, bool softEnd);

void RebuildH13();
void RebuildH14();
void RebuildH15();
void RebuildI14();
void RebuildI14B1();
void RunAimnasBatch();
size_t NormalizeGeneratedMapHeader(const char *path, size_t expectedSize, int rows, int cols);

} // namespace aimnas_map
