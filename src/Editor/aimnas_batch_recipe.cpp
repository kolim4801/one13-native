// Modified 2026-12-13 by the JA2 Native Port contributors: native AIMNAS 94-map batch recipe.
#include "aimnas_map_tools.h"
#include "aimnas_batch_codec.h"
#include "aimnas_ancillary_data.h"
#include "aimnas_recipe_workspace.h"

#include "Screens.h"
#include "LoadScreen.h"
#include "editscreen.h"
#include "worlddef.h"
#include "worldman.h"
#include "structure.h"
#include "Structure Internals.h"
#include "tiledef.h"
#include "Tile Cache.h"
#include "renderworld.h"
#include "Render Fun.h"
#include "EditorMapInfo.h"
#include "EditorBuildings.h"
#include "Map Information.h"
#include "environment.h"
#include "lighting.h"
#include "Exit Grids.h"
#include "Keys.h"
#include "World Items.h"
#include "Handle Items.h"
#include "Item Types.h"
#include "Soldier Create.h"
#include "Soldier Init List.h"
#include "Scheduling.h"
#include "ja2_msvc_rand.h"
#include "MemMan.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_profile.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

void CompileWorldTerrainIDs();
extern UINT32 guiLevelNodes;
extern bool gAimnasBatchPreserveRawLayers;
extern BOOLEAN LoadMapWorldItem(WORLDITEM& item, INT8** buffer, const INT8* end, float major, UINT8 minor, bool resolveRandom, std::unordered_set<UINT32>& ids);

namespace aimnas_map {
namespace {

bool ContainsBigmapsCaseInsensitive(const std::string &s)
{
    static constexpr const char needle[] = "bigmaps";
    auto it = std::search(
        s.begin(), s.end(),
        needle, needle + sizeof(needle) - 1,
        [](char a, char b) {
            return std::tolower(static_cast<unsigned char>(a)) ==
                   std::tolower(static_cast<unsigned char>(b));
        });
    return it != s.end();
}

struct LoadProfileGuard {
    UINT32 savedScreen;
    CHAR8 savedProfile[FILENAME_BUFLEN]{};
    bool active;

    LoadProfileGuard() : savedScreen(guiCurrentScreen), active(false)
    {
#ifdef USE_VFS
        std::snprintf(savedProfile, sizeof(savedProfile), "%s", gzProfileName);
#endif
    }

    void activate(const std::string &profName)
    {
        active = true;
        guiCurrentScreen = LOADSAVE_SCREEN;
#ifdef USE_VFS
        std::snprintf(gzProfileName, sizeof(gzProfileName), "%s", profName.c_str());
#else
        (void)profName;
#endif
    }

    ~LoadProfileGuard()
    {
        if (active) {
            guiCurrentScreen = savedScreen;
#ifdef USE_VFS
            std::snprintf(gzProfileName, sizeof(gzProfileName), "%s", savedProfile);
#endif
        }
    }
};

std::string FindNonBigmapsProfileForMap(const std::string &mapName)
{
    vfs::CVirtualFileSystem *vfs = getVFS();
    if (!vfs || !vfs->getProfileStack()) {
        return {};
    }

    std::vector<vfs::CVirtualProfile *> profiles;
    for (auto it = vfs->getProfileStack()->begin(); !it.end(); it.next()) {
        if (it.value()) {
            profiles.push_back(it.value());
        }
    }

    const vfs::Path upperPath("MAPS/" + mapName);
    const vfs::Path lowerPath("maps/" + mapName);

    for (auto rit = profiles.rbegin(); rit != profiles.rend(); ++rit) {
        vfs::CVirtualProfile *prof = *rit;
        if (!prof || prof->cWritable) {
            continue;
        }
        const std::string nameUtf8 = prof->cName.utf8();
        const std::string rootStr = prof->cRoot.to_string();
        if (ContainsBigmapsCaseInsensitive(nameUtf8) || ContainsBigmapsCaseInsensitive(rootStr)) {
            continue;
        }
        if (prof->getFile(upperPath) != nullptr || prof->getFile(lowerPath) != nullptr) {
            return nameUtf8;
        }
    }
    return {};
}

bool GetMapTileIndex(UINT8 type, UINT16 subIndex, UINT16 *tileIndex)
{
    if (type >= NUMBEROFTILETYPES || subIndex == 0) {
        return false;
    }
    const UINT32 index = static_cast<UINT32>(gTileTypeStartIndex[type]) + subIndex - 1;
    if (index >= static_cast<UINT32>(gTileDatabaseSize) || gTileDatabase[index].fType != type) {
        return false;
    }
    *tileIndex = static_cast<UINT16>(index);
    return true;
}

void UnlinkAndFreeLevelNode(LEVELNODE *&head, LEVELNODE *node)
{
    if (head == node) {
        head = node->pNext;
        if (head != nullptr) {
            head->pPrevNode = nullptr;
        }
    } else {
        LEVELNODE *prev = head;
        while (prev != nullptr && prev->pNext != node) {
            prev = prev->pNext;
        }
        if (prev == nullptr) {
            return;
        }
        prev->pNext = node->pNext;
        if (node->pNext != nullptr) {
            node->pNext->pPrevNode = prev;
        }
    }
    CheckForAndDeleteTileCacheStructInfo(node, node->usIndex);
    MemFree(node);
    --guiLevelNodes;
}

bool IsInner160(uint32_t idx)
{
    const int x = static_cast<int>(idx % 360u);
    const int y = static_cast<int>(idx / 360u);
    return x >= 100 && x < 260 && y >= 100 && y < 260;
}

void NormalizeResizedLandHead(bool prepCore)
{
    for (int y = 100; y < 260; ++y) {
        for (int x = 100; x < 260; ++x) {
            const int idx = y * 360 + x;
            LEVELNODE *head = gpWorldLevelData[idx].pLandHead;
            if (!head) {
                continue;
            }
            if (prepCore) {
                LEVELNODE *tail = head;
                while (tail->pNext != nullptr) {
                    tail = tail->pNext;
                }
                UINT32 t = 0;
                if (GetTileType(tail->usIndex, &t) && t == FIRSTTEXTURE) {
                    UINT16 subIdx = 0;
                    if (GetTileIndexFromTypeSubIndex(FIRSTTEXTURE, static_cast<UINT16>(1 + TerrainNoise(x, y) % 10), &subIdx)) {
                        tail->usIndex = subIdx;
                    }
                }
            } else {
                if (head->pNext != nullptr) {
                    LEVELNODE *tail = head;
                    while (tail->pNext != nullptr) {
                        tail = tail->pNext;
                    }
                    tail->pPrevNode->pNext = nullptr;
                    if (gpWorldLevelData[idx].pLandStart == tail) {
                        LEVELNODE *newStart = nullptr;
                        for (LEVELNODE *n = gpWorldLevelData[idx].pLandHead; n != nullptr; n = n->pNext) {
                            if (n->usIndex < giNumberOfTiles && gTileDatabase[n->usIndex].ubFullTile) {
                                newStart = n;
                                break;
                            }
                        }
                        gpWorldLevelData[idx].pLandStart = newStart;
                    }
                    MemFree(tail);
                    --guiLevelNodes;
                }
            }
        }
    }
}

void ApplyTileChunks(const aimnas_batch_codec::An94TileChunks &tc, bool exteriorOnly)
{
    const auto validateIndexes = [](const auto &entries) {
        for (const auto &entry : entries) {
            if (entry.first >= static_cast<uint32_t>(WORLD_MAX)) {
                throw std::runtime_error("AN94 grid index out of range");
            }
        }
    };
    validateIndexes(tc.heights);
    validateIndexes(tc.flagsNib);
    validateIndexes(tc.lands);
    validateIndexes(tc.objs);
    validateIndexes(tc.structs);
    validateIndexes(tc.shadows);
    validateIndexes(tc.roofs);
    validateIndexes(tc.onroofs);
    validateIndexes(tc.rooms);
    for (const auto &entry : tc.heights) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        gpWorldLevelData[idx].sHeight = static_cast<UINT8>(entry.second & 0xFFu);
        gpWorldLevelData[idx].ubAdjacentSoldierCnt =
            static_cast<UINT8>((static_cast<uint16_t>(entry.second) >> 8) & 0xFFu);
    }

    for (const auto &entry : tc.flagsNib) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        gpWorldLevelData[idx].uiFlags = (gpWorldLevelData[idx].uiFlags & ~0x0Cu) | (entry.second & 0x0Cu);
    }

    for (const auto &entry : tc.lands) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        DeleteAllLandLayers(static_cast<INT32>(idx));
        const auto &land = entry.second;
        for (std::size_t k = 0; k < land.size(); ++k) {
            const uint8_t type = land[k].first;
            const uint8_t sub = land[k].second;
            UINT16 tileIdx = 0;
            bool ok = false;
            if (type == 0 && sub == 0) {
                const int x = static_cast<int>(idx % 360u);
                const int y = static_cast<int>(idx / 360u);
                ok = GetMapTileIndex(0, static_cast<UINT16>(1 + TerrainNoise(x, y) % 10), &tileIdx);
            } else {
                ok = GetMapTileIndex(type, sub, &tileIdx);
            }
            if (ok) {
                AddLandToHead(static_cast<INT32>(idx), tileIdx);
            }
        }
    }

    for (const auto &entry : tc.objs) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        for (LEVELNODE *node = gpWorldLevelData[idx].pObjectHead; node != nullptr;) {
            LEVELNODE *next = node->pNext;
            if (!(node->uiFlags & LEVELNODE_ITEM)) {
                UnlinkAndFreeLevelNode(gpWorldLevelData[idx].pObjectHead, node);
            }
            node = next;
        }
        const auto &objs = entry.second;
        for (std::size_t k = 0; k < objs.size(); ++k) {
            UINT16 tileIdx = 0;
            if (GetMapTileIndex(objs[k].first, objs[k].second, &tileIdx)) {
                AddObjectToTail(static_cast<INT32>(idx), tileIdx);
            }
        }
    }

    // Structs: two-pass
    for (const auto &entry : tc.structs) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        for (LEVELNODE *node = gpWorldLevelData[idx].pStructHead; node != nullptr;) {
            LEVELNODE *next = node->pNext;
            if (!(node->uiFlags & LEVELNODE_ITEM)) {
                if (!RemoveStruct(static_cast<INT32>(idx), node->usIndex)) {
                    UnlinkAndFreeLevelNode(gpWorldLevelData[idx].pStructHead, node);
                }
            }
            node = next;
        }
    }
    for (const auto &entry : tc.structs) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        const auto &structs = entry.second;
        for (std::size_t k = 0; k < structs.size(); ++k) {
            UINT16 tileIdx = 0;
            if (GetMapTileIndex(structs[k].first, structs[k].second, &tileIdx)) {
                if (!AddStructToTail(static_cast<INT32>(idx), tileIdx)) {
                    ForceStructToTail(static_cast<INT32>(idx), tileIdx);
                }
            }
        }
    }

    for (const auto &entry : tc.shadows) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        for (LEVELNODE *node = gpWorldLevelData[idx].pShadowHead; node != nullptr;) {
            LEVELNODE *next = node->pNext;
            if (!(node->uiFlags & (LEVELNODE_EXITGRID | LEVELNODE_BUDDYSHADOW))) {
                UnlinkAndFreeLevelNode(gpWorldLevelData[idx].pShadowHead, node);
            }
            node = next;
        }
        const auto &shadows = entry.second;
        for (std::size_t k = 0; k < shadows.size(); ++k) {
            UINT16 tileIdx = 0;
            if (GetMapTileIndex(shadows[k].first, shadows[k].second, &tileIdx)) {
                AddShadowToTail(static_cast<INT32>(idx), tileIdx);
            }
        }
    }

    // Roofs: two-pass
    for (const auto &entry : tc.roofs) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        for (LEVELNODE *node = gpWorldLevelData[idx].pRoofHead; node != nullptr;) {
            LEVELNODE *next = node->pNext;
            if (node->usIndex != SLANTROOFCEILING1) {
                if (!RemoveRoof(static_cast<INT32>(idx), node->usIndex)) {
                    UnlinkAndFreeLevelNode(gpWorldLevelData[idx].pRoofHead, node);
                }
            }
            node = next;
        }
    }
    for (const auto &entry : tc.roofs) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        const auto &roofs = entry.second;
        for (std::size_t k = 0; k < roofs.size(); ++k) {
            UINT16 tileIdx = 0;
            if (GetMapTileIndex(roofs[k].first, roofs[k].second, &tileIdx)) {
                AddRoofToTail(static_cast<INT32>(idx), tileIdx);
            }
        }
    }

    for (const auto &entry : tc.onroofs) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        for (LEVELNODE *node = gpWorldLevelData[idx].pOnRoofHead; node != nullptr;) {
            LEVELNODE *next = node->pNext;
            if (!RemoveOnRoof(static_cast<INT32>(idx), node->usIndex)) {
                UnlinkAndFreeLevelNode(gpWorldLevelData[idx].pOnRoofHead, node);
            }
            node = next;
        }
        const auto &onroofs = entry.second;
        for (std::size_t k = 0; k < onroofs.size(); ++k) {
            UINT16 tileIdx = 0;
            if (GetMapTileIndex(onroofs[k].first, onroofs[k].second, &tileIdx)) {
                if (!AddOnRoofToTail(static_cast<INT32>(idx), tileIdx)) {
                    ForceOnRoofToTail(static_cast<INT32>(idx), tileIdx);
                }
            }
        }
    }

    for (const auto &entry : tc.rooms) {
        const uint32_t idx = entry.first;
        if (exteriorOnly && IsInner160(idx)) {
            continue;
        }
        const UINT16 room = entry.second;
        gusWorldRoomInfo[idx] = room;
        if (room >= gusMaxRoomNumber && room < 65535) {
            gusMaxRoomNumber = static_cast<UINT16>(room + 1);
        }
    }
}

void AddPlacementFromBytes(const std::vector<uint8_t> &raw)
{
    INT8 *p = reinterpret_cast<INT8 *>(const_cast<uint8_t *>(raw.data()));
    const INT8 *end = p + raw.size();
    BASIC_SOLDIERCREATE_STRUCT bp{};
    if (!bp.Load(&p, end, 7.0f)) {
        throw std::runtime_error("BASIC_SOLDIERCREATE_STRUCT::Load failed");
    }
    SOLDIERINITNODE *node = AddBasicPlacementToSoldierInitList(&bp);
    if (!node) {
        throw std::runtime_error("AddBasicPlacementToSoldierInitList failed");
    }
    if (bp.fDetailedPlacement) {
        SOLDIERCREATE_STRUCT dp;
        if (!dp.Load(&p, end, 7.0f, 31)) {
            throw std::runtime_error("SOLDIERCREATE_STRUCT::Load failed");
        }
        node->pDetailedPlacement = new SOLDIERCREATE_STRUCT(dp);
    }
}

bool ScheduleMatches(const SCHEDULENODE *node, const aimnas_batch_codec::An94ScheduleEntry &e)
{
    if (node->ubScheduleID != e.ubScheduleID || node->usFlags != e.usFlags) {
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        if (node->usTime[i] != e.usTime[i] ||
            node->usData1[i] != static_cast<UINT32>(e.usData1[i]) ||
            node->usData2[i] != static_cast<UINT32>(e.usData2[i]) ||
            node->ubAction[i] != e.ubAction[i]) {
            return false;
        }
    }
    return true;
}

INT32 ResolveItemRelocatedGridNo(INT32 gridNo, UINT8 ubLevel, UINT16 usItem)
{
    if (gridNo < 0 || gridNo >= WORLD_MAX) {
        return gridNo;
    }
    if (usItem == OWNERSHIP || usItem == ACTION_ITEM) {
        return gridNo;
    }
    if (gpWorldLevelData[gridNo].pStructureHead == nullptr) {
        return gridNo;
    }
    const INT32 sDesiredLevel = ubLevel ? STRUCTURE_ON_ROOF : STRUCTURE_ON_GROUND;
    INT32 newGrid = gridNo;
    for (STRUCTURE *pStructure = FindStructure(gridNo, STRUCTURE_BLOCKSMOVES);
         pStructure != nullptr;
         pStructure = FindNextStructure(pStructure, STRUCTURE_BLOCKSMOVES)) {
        if (!(pStructure->fFlags & (STRUCTURE_PERSON | STRUCTURE_CORPSE)) &&
            pStructure->sCubeOffset == sDesiredLevel) {
            STRUCTURE *pBase = FindBaseStructure(pStructure);
            if (pBase) {
                newGrid = pBase->sGridNo;
            }
            if (pStructure->fFlags & (STRUCTURE_OPENABLE | STRUCTURE_GENERIC)) {
                break;
            }
        }
    }
    return newGrid;
}

void ApplyEntityDeltas(const aimnas_batch_codec::An94MapRecord &rec, const std::vector<INT32> &relocatedRemGrids)
{
    if ((rec.hf & 4) != 0) {
        gMapInformation.sNorthGridNo = rec.mapGridInfos[0];
        gMapInformation.sEastGridNo = rec.mapGridInfos[1];
        gMapInformation.sSouthGridNo = rec.mapGridInfos[2];
        gMapInformation.sWestGridNo = rec.mapGridInfos[3];
        gMapInformation.sCenterGridNo = rec.mapGridInfos[4];
        gMapInformation.sIsolatedGridNo = rec.mapGridInfos[5];
        gMapInformation.ubRestrictedScrollID = rec.mapInfoU8[0];
        gMapInformation.ubEditorSmoothingType = rec.mapInfoU8[1];
        InitRenderParams(gMapInformation.ubRestrictedScrollID);
    }

    if ((rec.hf & 8) != 0) {
        if (rec.hasAmbientValues) {
            gfBasement = rec.ambient[0];
            gfCaves = rec.ambient[1];
            ubAmbientLightLevel = rec.ambient[2];
        } else {
            gfBasement = FALSE;
            gfCaves = FALSE;
            ubAmbientLightLevel = 4;
        }
        LightSetBaseLevel(ubAmbientLightLevel);
    }

    if ((rec.hf & 16) != 0) {
        SGPPaletteEntry lc{};
        lc.peRed = rec.lightColor[0];
        lc.peGreen = rec.lightColor[1];
        lc.peBlue = rec.lightColor[2];
        lc.peFlags = rec.lightColor[3];
        LightSetColors(&lc, 1);
    }

    for (const int32_t gridNo : rec.exRem) {
        RemoveExitGridFromWorld(gridNo);
    }
    for (const auto &e : rec.exAdd) {
        EXITGRID eg{};
        eg.usGridNo = e.destGridNo;
        eg.ubGotoSectorX = e.x;
        eg.ubGotoSectorY = e.y;
        eg.ubGotoSectorZ = e.z;
        AddExitGridToWorld(e.gridNo, &eg);
    }

    for (const int32_t gridNo : rec.drRem) {
        RemoveDoorInfoFromTable(gridNo);
    }
    for (const auto &e : rec.drAdd) {
        DOOR d{};
        d.sGridNo = e.gridNo;
        d.fLocked = e.u8[0];
        d.ubTrapLevel = e.u8[1];
        d.ubTrapID = e.u8[2];
        d.ubLockID = e.u8[3];
        d.bPerceivedLocked = e.i8[0];
        d.bPerceivedTrapped = e.i8[1];
        d.bLockDamage = e.i8[2];
        AddDoorInfoToTable(&d);
    }

    if (!rec.iMod.empty()) {
        std::vector<bool> used(guiNumWorldItems, false);
        for (const auto &m : rec.iMod) {
            std::size_t exactIdx = gWorldItems.size();
            std::size_t sameChanceIdx = gWorldItems.size();
            std::size_t fallbackIdx = gWorldItems.size();
            for (std::size_t k = 0; k < guiNumWorldItems && k < gWorldItems.size(); ++k) {
                if (gWorldItems[k].fExists && !used[k] &&
                    gWorldItems[k].sGridNo == m.gridNo &&
                    gWorldItems[k].ubLevel == m.ubLevel &&
                    gWorldItems[k].object.usItem == m.usItem) {
                    if (gWorldItems[k].bVisible == m.bVisible &&
                        gWorldItems[k].ubNonExistChance == m.ubNonExist) {
                        exactIdx = k;
                        break;
                    }
                    if (sameChanceIdx == gWorldItems.size() &&
                        gWorldItems[k].ubNonExistChance == m.ubNonExist) {
                        sameChanceIdx = k;
                    }
                    if (fallbackIdx == gWorldItems.size()) {
                        fallbackIdx = k;
                    }
                }
            }
            if (exactIdx < gWorldItems.size()) {
                used[exactIdx] = true;
            } else if (sameChanceIdx < gWorldItems.size()) {
                gWorldItems[sameChanceIdx].bVisible = m.bVisible;
                used[sameChanceIdx] = true;
            } else if (fallbackIdx < gWorldItems.size()) {
                gWorldItems[fallbackIdx].bVisible = m.bVisible;
                gWorldItems[fallbackIdx].ubNonExistChance = m.ubNonExist;
                used[fallbackIdx] = true;
            }
        }
    }

    for (std::size_t ri = 0; ri < rec.iRem.size(); ++ri) {
        const auto &r = rec.iRem[ri];
        std::size_t matchedIdx = gWorldItems.size();
        INT32 matchedGrid = r.gridNo;
        for (std::size_t k = 0; k < guiNumWorldItems && k < gWorldItems.size(); ++k) {
            if (gWorldItems[k].fExists &&
                gWorldItems[k].sGridNo == r.gridNo &&
                gWorldItems[k].ubLevel == r.ubLevel &&
                gWorldItems[k].object.usItem == r.usItem) {
                matchedIdx = k;
                break;
            }
        }
        if (matchedIdx == gWorldItems.size() &&
            ri < relocatedRemGrids.size() &&
            relocatedRemGrids[ri] != r.gridNo) {
            matchedGrid = relocatedRemGrids[ri];
            for (std::size_t k = 0; k < guiNumWorldItems && k < gWorldItems.size(); ++k) {
                if (gWorldItems[k].fExists &&
                    gWorldItems[k].sGridNo == matchedGrid &&
                    gWorldItems[k].ubLevel == r.ubLevel &&
                    gWorldItems[k].object.usItem == r.usItem) {
                    matchedIdx = k;
                    break;
                }
            }
        }
        if (matchedIdx < gWorldItems.size()) {
            RemoveItemFromPool(matchedGrid, static_cast<INT32>(matchedIdx), r.ubLevel);
            gWorldItems[matchedIdx].fExists = FALSE;
        }
    }

    if (!rec.iAdd.empty()) {
        std::unordered_set<UINT32> lbeIDs;
        for (const auto &node : LBEArray) {
            if (node.uniqueID != 0) {
                lbeIDs.insert(node.uniqueID);
            }
        }
        for (const auto &raw : rec.iAdd) {
            INT8 *p = reinterpret_cast<INT8 *>(const_cast<uint8_t *>(raw.data()));
            const INT8 *end = p + raw.size();
            WORLDITEM wi{};
            if (!LoadMapWorldItem(wi, &p, end, 7.0f, 31, true, lbeIDs)) {
                throw std::runtime_error("LoadMapWorldItem failed for " + rec.name);
            }
            INT32 idx = -1;
            AddItemToPoolAndGetIndex(wi.sGridNo, &wi.object, wi.bVisible, wi.ubLevel, wi.usFlags, wi.bRenderZHeightAboveLevel, wi.soldierID, &idx);
            if (idx >= 0 && static_cast<std::size_t>(idx) < gWorldItems.size()) {
                gWorldItems[idx].bVisible = wi.bVisible;
                gWorldItems[idx].ubNonExistChance = wi.ubNonExistChance;
                gWorldItems[idx].usFlags = wi.usFlags;
            }
        }
    }

    for (const auto &k : rec.pRem) {
        for (SOLDIERINITNODE *node = gSoldierInitHead; node != nullptr; node = node->next) {
            if (node->pBasicPlacement &&
                node->pBasicPlacement->usStartingGridNo == k.gridNo &&
                node->pBasicPlacement->bTeam == k.bTeam) {
                RemoveSoldierNodeFromInitList(node);
                break;
            }
        }
    }

    for (const auto &m : rec.pMod) {
        for (SOLDIERINITNODE *node = gSoldierInitHead; node != nullptr; node = node->next) {
            if (node->pBasicPlacement &&
                node->pBasicPlacement->usStartingGridNo == m.gridNo &&
                node->pBasicPlacement->bTeam == m.bTeam) {
                RemoveSoldierNodeFromInitList(node);
                break;
            }
        }
        AddPlacementFromBytes(m.rawSlice);
    }

    for (const auto &raw : rec.pAdd) {
        AddPlacementFromBytes(raw);
    }

    for (const auto &e : rec.scRem) {
        SCHEDULENODE *prev = nullptr;
        for (SCHEDULENODE *curr = gpScheduleList; curr != nullptr; prev = curr, curr = curr->next) {
            if (ScheduleMatches(curr, e)) {
                if (prev == nullptr) {
                    gpScheduleList = curr->next;
                } else {
                    prev->next = curr->next;
                }
                MemFree(curr);
                break;
            }
        }
    }

    for (const auto &e : rec.scAdd) {
        auto *node = static_cast<SCHEDULENODE *>(MemAlloc(sizeof(SCHEDULENODE)));
        if (!node) {
            throw std::runtime_error("MemAlloc failed for SCHEDULENODE");
        }
        std::memset(node, 0, sizeof(SCHEDULENODE));
        for (int i = 0; i < 4; ++i) {
            node->usTime[i] = e.usTime[i];
            node->usData1[i] = static_cast<UINT32>(e.usData1[i]);
            node->usData2[i] = static_cast<UINT32>(e.usData2[i]);
            node->ubAction[i] = e.ubAction[i];
        }
        node->ubScheduleID = e.ubScheduleID;
        node->usFlags = e.usFlags;
        node->ubSoldierID = NOBODY;
        node->next = nullptr;

        if (!gpScheduleList) {
            gpScheduleList = node;
        } else {
            SCHEDULENODE *tail = gpScheduleList;
            while (tail->next != nullptr) {
                tail = tail->next;
            }
            tail->next = node;
        }
        if (e.ubScheduleID >= gubScheduleID && e.ubScheduleID < 255) {
            gubScheduleID = static_cast<UINT8>(e.ubScheduleID + 1);
        }
    }

    for (const auto &e : rec.ltRem) {
        for (INT32 cnt = 0; cnt < MAX_LIGHT_SPRITES; ++cnt) {
            const LIGHT_SPRITE &ls = LightSprites[cnt];
            if ((ls.uiFlags & LIGHT_SPR_ACTIVE) &&
                ls.iX == e.sX &&
                ls.iY == e.sY &&
                (ls.uiFlags & (LIGHT_PRIMETIME | LIGHT_NIGHTTIME)) == (e.uiFlags & (LIGHT_PRIMETIME | LIGHT_NIGHTTIME)) &&
                ls.uiLightType == e.uiLightType &&
                ls.iTemplate >= 0 && ls.iTemplate < MAX_LIGHT_TEMPLATES &&
                pLightNames[ls.iTemplate] != nullptr &&
                std::string(pLightNames[ls.iTemplate]) == e.name) {
                LightSpriteDestroy(cnt);
                break;
            }
        }
    }

    for (const auto &e : rec.ltAdd) {
        const INT32 id = LightSpriteCreate(const_cast<STR8>(e.name.c_str()), e.uiLightType);
        if (id != -1) {
            LightSpritePower(id, TRUE);
            LightSpritePosition(id, e.sX, e.sY);
            LightSprites[id].uiFlags |= (e.uiFlags & (LIGHT_PRIMETIME | LIGHT_NIGHTTIME));
        }
    }
}

struct PreserveRawLayersGuard {
    PreserveRawLayersGuard() { gAimnasBatchPreserveRawLayers = true; }
    ~PreserveRawLayersGuard() { gAimnasBatchPreserveRawLayers = false; }
};

} // namespace

void RunAimnasBatch()
{
    PreserveRawLayersGuard preserveGuard;
    const auto container = aimnas_batch_codec::DecodeAimnasContainer();

    for (std::size_t mapIdx = 0; mapIdx < container.maps.size(); ++mapIdx) {
        const auto &rec = container.maps[mapIdx];
        LoadProfileGuard guard;
        if (!rec.bigmapsParent()) {
            const std::string profName = FindNonBigmapsProfileForMap(rec.name);
            if (profName.empty()) {
                throw std::runtime_error("Non-bigmaps VFS profile not found for " + rec.name);
            }
            guard.activate(profName);
        }

        JA2_srand(2066624095u);
        gfResizeMapOnLoading = TRUE;
        iNewMapWorldRows = iNewMapWorldCols = 360;

        if (!LoadWorld(const_cast<STR8>(rec.name.c_str())) || WORLD_ROWS != 360 || WORLD_COLS != 360) {
            throw std::runtime_error("LoadWorld failed or dimensions != 360 for " + rec.name);
        }
        std::vector<INT32> relocatedRemGrids;
        relocatedRemGrids.reserve(rec.iRem.size());
        for (const auto &r : rec.iRem) {
            relocatedRemGrids.push_back(ResolveItemRelocatedGridNo(r.gridNo, r.ubLevel, r.usItem));
        }
        const bool wasResized = (gMapTrn.IsTrn() != FALSE);

        if (wasResized) {
            NormalizeResizedLandHead(rec.prepCore());
        }

        if ((rec.hf & 1) != 0) {
            if (!LoadMapTileset(rec.iTilesetID)) {
                throw std::runtime_error("LoadMapTileset failed for " + rec.name);
            }
        }

        if (wasResized && rec.tplId() > 0) {
            if (rec.tplId() > container.templates.size()) {
                throw std::runtime_error("AN94 template id out of range");
            }
            ApplyTileChunks(container.templates[rec.tplId() - 1], true);
        }
        ApplyTileChunks(rec.tiles, false);

        ApplyEntityDeltas(rec, relocatedRemGrids);

        CompileWorldTerrainIDs();
        ClearSerializedPadding();

        char tmpName[32], tmpVfsPath[40];
        std::snprintf(tmpName, sizeof(tmpName), "ABAT%03zu.dat", mapIdx);
        std::snprintf(tmpVfsPath, sizeof(tmpVfsPath), "MAPS/%s", tmpName);
        if (!SaveWorld(tmpName)) {
            throw std::runtime_error("SaveWorld failed for " + rec.name);
        }
        NormalizeGeneratedMapHeader(tmpVfsPath, 0, 360, 360);
        if (!ja2n_aimnas_batch_publish_map(tmpVfsPath, rec.name.c_str())) {
            throw std::runtime_error("publish failed for " + rec.name);
        }
    }

    for (std::size_t i = 0; i < kAimnasAncillaryFileCount; ++i) {
        const auto &f = kAimnasAncillaryFiles[i];
        if (!ja2n_aimnas_batch_write_file(f.rel_path, f.data, f.size)) {
            throw std::runtime_error(std::string("ja2n_aimnas_batch_write_file failed for ") + f.rel_path);
        }
    }
}

} // namespace aimnas_map
