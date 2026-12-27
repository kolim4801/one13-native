// Modified 2026-12-26 by the JA2 Native Port contributors: validate shipping destinations and find walkable delivery grids. Modified 2026-12-27: protect live destinations and shipping fees, and defer unloaded crate handling.
// Modified 2026-10-30 by the JA2 Native Port contributors: iterator references bound to temporaries, include paths in on-disk case; see git log.
#include "SaveLoadMap.h"
#include "Structure Wrap.h"
#include "Tactical Save.h"
#include "PostalService.h"
#include "strategic.h"
#include "strategicmap.h"
#include "random.h"
#include "Game Clock.h"
#include "GameSettings.h"
#include "SaveLoadGame.h"
#include "GameVersion.h"
#include "Campaign Types.h"
#include "Facilities.h"
#include "Text.h"
#include "Handle Items.h"
#include "Map Information.h"
#include "Overhead.h"
#include "Render Fun.h"
#include "Isometric Utils.h"
#include "structure.h"
#include "worlddef.h"
#include "worldman.h"
#include "Food.h"
#include "WorldDat.h"
#include "World Tileset Enums.h"
#include <list>
#include <string>
#include <iostream>
#include "Quests.h"
#include "Strategic Town Loyalty.h"
#include "email.h"
#include "BobbyRMailOrder.h"
#include "PATHAI.H"
#include "Keys.h"
#include <algorithm>
#include <cstdlib>
#include <map>
#include <vector>

// WANNE - MP: Used for multiplayer
#include "connect.h"
#include "Strategic Event Handler.h"

#ifdef JA2UB
#include "ub_config.h"
#endif

using namespace std;

/************************************************************************************/
/* New shipping system															    */
/* ===================																*/
/*																					*/
/*	Old C-functions used:															*/
/*	- GridNoInVisibleWorldTile()													*/
/*	- SetOpenableStructureToClosed()												*/
/*	- ChangeStatusOfOpenableStructInUnloadedSector()								*/
/*	- CreateItem()																	*/
/*	- CreateItems()																	*/
/*	- AddItemToPool()																*/
/*	- AddItemsToUnLoadedSector()													*/
/*	- Random()																		*/
/*	- AddFutureDayStrategicEvent()													*/
/*																					*/
/*	Old defines/macros:																*/
/*	- CALCULATE_STRATEGIC_INDEX()													*/
/*	- Assert() (for debugging)														*/
/*																					*/
/*	Old structs:																	*/
/*	- OBJECTTYPE																	*/
/*																					*/
/*	Old globals:																	*/
/*	- StrategicMapElement StrategicMap[]											*/
/************************************************************************************/

extern StrategicMapElement StrategicMap[];

extern INT16 gusCurShipmentDestinationID;



/////////////////////////////////////////////////////
// CShipmentManipulator member implementation
/////////////////////////////////////////////////////
CShipmentManipulator::CShipmentManipulator(PCPostalService Owner, PShipmentStruct Shipment)
{
	this->_Shipment = Shipment;
	this->_fContinueCallbackChain = TRUE;
	this->_PostalService = Owner;
}

INT16 CShipmentManipulator::GetSenderID(void)
{
	return _Shipment->sSenderID;
}

RefToDestinationStruct CShipmentManipulator::GetDestination(void) const
{
	return *_Shipment->pDestination;
}

void CShipmentManipulator::ContinueCallbackChain(BOOLEAN fContinue)
{
	_fContinueCallbackChain = fContinue;
}

void CShipmentManipulator::CancelDelivery(void)
{
	_Shipment->ShipmentStatus = SHIPMENT_CANCEL_DELIVERY;
}

//////////////////////////////////////////
// CPostalService member implementation
/////////////////////////////////////////

DestinationList CPostalService::_Destinations;
DestinationList CPostalService::_XmlDestinations;
static std::vector<DestinationDeliveryInfoTable> sXmlDeliveryInfos;
static DestinationList sRestoredPendingDestinations;
static std::map<UINT16, UINT32> sLastCallbackSector;
static std::map<UINT16, UINT16> sUnresolvedDestinationIDs;
static constexpr INT16 POSTAL_SWEETSPOT_RECEIVER_TAG = 0x4000;
static constexpr INT16 POSTAL_CALLBACK_SECTOR_TAG = 0x2000;

static UINT16 MaxXmlDestinationID(const DestinationList &xmlDestinations)
{
	UINT16 maxID = 0;
	for (const auto &dest : xmlDestinations)
		maxID = std::max(maxID, dest.usID);
	return maxID;
}

BOOLEAN CPostalService::_fXmlDestinationsSnapshotted = FALSE;
vector<BOOLEAN> CPostalService::_UsedDestinationIDList;
OBJECTTYPE	CPostalService::tempObject;

CPostalService::CPostalService()
{
}

void CPostalService::Clear(bool clearDataOnly)
{
	_Shipments.clear();
	_UsedShipmentIDList.clear();
	sRestoredPendingDestinations.clear();
	sLastCallbackSector.clear();
	sUnresolvedDestinationIDs.clear();

	if (!clearDataOnly)
	{
		_DeliveryCallbacks.clear();
		_Destinations.clear();
		_XmlDestinations.clear();
		sXmlDeliveryInfos.clear();
		_fXmlDestinationsSnapshotted = FALSE;
		_UsedDestinationIDList.clear();
		_DeliveryMethods.clear();	
	}
}

UINT16 CPostalService::CreateNewShipment(UINT16 usDestinationID, UINT8  ubDeliveryMethodIndex, INT16 sSenderID)
{
	if(	usDestinationID >= _UsedDestinationIDList.size() ||
		!_UsedDestinationIDList[usDestinationID] ||
		ubDeliveryMethodIndex >= _DeliveryMethods.size() )
	{
		Assert(0);
		return 0;
	}

	_Destinations.sort(DESTINATION_LIST_ASCENDING);
	auto dli = _Destinations.begin();
	
	while(DESTINATION(dli).usID != usDestinationID)
	{
		if(dli == _Destinations.end())
		{
			Assert(0);
			return 0;
		}
		dli++;
	}

	UINT16 usNewID = 1;
	if(_UsedShipmentIDList.empty())
	{
		_UsedShipmentIDList.push_back(FALSE);
		_UsedShipmentIDList.push_back(TRUE);
	}
	else
	{
		while(1)
		{
			if(usNewID == _UsedShipmentIDList.size() - 1)	// All IDs assigned, add a new one
			{
				usNewID++;
				_UsedShipmentIDList.push_back(TRUE);
				break;
			}

			if(!_UsedShipmentIDList[usNewID])	// Found an ID that is not assigned
			{
				_UsedShipmentIDList[usNewID] = TRUE;
				break;	
			}

			usNewID++;
		}
	}

	ShipmentStruct shs;
	shs.usID			= usNewID;
	shs.pDestination	= &(DESTINATION(dli));
	shs.pDestinationDeliveryInfo = &(_DeliveryMethods[ubDeliveryMethodIndex].pDestinationDeliveryInfos->at(DESTINATION(dli).usID));
	shs.sSenderID		= sSenderID;
	shs.sReceiverID		= 0;
	shs.ShipmentStatus	= SHIPMENT_STATIONARY;
	shs.uiOrderDate		= GetWorldDay();

	_Shipments.push_back(shs);

	return usNewID;
}

BOOLEAN CPostalService::AddPackageToShipment(UINT16 usShipmentID, UINT16 usItemIndex, UINT8 ubNumber, INT8 bItemQuality)
{
	if(	usShipmentID >= _UsedShipmentIDList.size() ||
		!_UsedShipmentIDList[usShipmentID])
	{
		Assert(0);
		return FALSE;
	}

	_Shipments.sort(SHIPMENT_LIST_ASCENDING);
	auto sli = _Shipments.begin();

	while(SHIPMENT(sli).usID != usShipmentID)
	{
		if(sli == _Shipments.end())
		{
			Assert(0);
			return FALSE;
		}
		sli++;
	}

	ShipmentPackageStruct sps;
	sps.usItemIndex = usItemIndex;
	sps.ubNumber = ubNumber;
	sps.bItemQuality = bItemQuality;

	SHIPMENT(sli).ShipmentPackages.push_back(sps);

	return TRUE;
}

BOOLEAN CPostalService::SendShipment(UINT16 usShipmentID)
{
	BOOLEAN BR_FAST_SHIP = gGameExternalOptions.fBobbyRayFastShipments;
	if( usShipmentID >= _UsedShipmentIDList.size() ||
		!_UsedShipmentIDList[usShipmentID])
	{
		Assert(0);
		return FALSE;
	}

	auto sli = _Shipments.begin();

	while(SHIPMENT(sli).usID != usShipmentID)
	{
		if(sli == _Shipments.end())
		{
			Assert(0);
			return FALSE;
		}
		sli++;
	}

	SHIPMENT(sli).ShipmentStatus = SHIPMENT_INTRANSIT;

	if (is_networked)
	{
		if (is_client)
		{
			this->DeliverShipmentForMultiplayer(usShipmentID);
		}
	}
	else
	{	
		//JMich
		//Jenilee: now faster shipments
		if (!BR_FAST_SHIP)
		{
			AddFutureDayStrategicEvent( EVENT_POSTAL_SERVICE_SHIPMENT, (8 + Random(4) ) * 60, usShipmentID, SHIPMENT(sli).pDestinationDeliveryInfo->bDaysAhead);
		}
		else
		{
			AddStrategicEvent(EVENT_POSTAL_SERVICE_SHIPMENT, GetWorldTotalMin() + ((SHIPMENT(sli).pDestinationDeliveryInfo->bDaysAhead * (5 + Random(3))) * 60), usShipmentID);
		}
	}

	return TRUE;
}

static BOOLEAN DestMapExists(UINT8 x, UINT8 y, UINT8 z);
static void SetFallbackDeliveryInfo(DeliveryMethodTable &deliveryMethods, ShipmentList &shipments,
	size_t usedDestinationCount, UINT16 id);

static bool IsPostalCrateTile(UINT16 index)
{
	if (giCurrentTilesetID < 0 || giCurrentTilesetID >= MAX_TILESETS || giCurrentTilesetID >= gubNumSets)
		return false;
	UINT16 sub = 0;
	if (index >= NUMBEROFTILES || !GetSubIndexFromTileIndex(index, &sub))
		return false;
	const UINT32 type = gTileDatabase[index].fType;
	if (type >= NUMBEROFTILETYPES)
		return false;
	const char *name = gTilesets[giCurrentTilesetID].TileSurfaceFilenames[type];
	if (!*name)
		name = gTilesets[TLS_GENERIC_1].TileSurfaceFilenames[type];
	if (ClassifyKitchenTile(name, sub) == KITCHEN_FIXTURE_OUTPOST_CRATE)
		return true;
	const char *base = name;
	for (const char *p = name; *p; ++p)
		if (*p == '/' || *p == '\\') base = p + 1;
	std::string lower;
	for (const char *p = base; *p; ++p)
		lower.push_back((*p >= 'A' && *p <= 'Z') ? (char)(*p + ('a' - 'A')) : *p);
	return lower.find("crate") != std::string::npos ||
		(lower.find("cargo") != std::string::npos && lower.find("pln") == std::string::npos);
}

BOOLEAN HasPostalDeliveryCrateAtGrid(INT32 gridNo)
{
	if (TileIsOutOfBounds(gridNo) || !GridNoOnVisibleWorldTile(gridNo))
		return FALSE;
	STRUCTURE *pOpen = FindStructure(gridNo, STRUCTURE_OPENABLE);
	if (!pOpen || pOpen->sCubeOffset != STRUCTURE_ON_GROUND ||
		(pOpen->fFlags & (STRUCTURE_ANYDOOR | STRUCTURE_WALLSTUFF | STRUCTURE_SWITCH)))
		return FALSE;
	STRUCTURE *pBase = FindBaseStructure(pOpen);
	if (!pBase || TileIsOutOfBounds(pBase->sGridNo))
		return FALSE;
	LEVELNODE *pNode = FindLevelNodeBasedOnStructure(pBase->sGridNo, pBase);
	return (pNode && IsPostalCrateTile(pNode->usIndex)) ? TRUE : FALSE;
}

static INT32 FindReachableWalkableGrid(INT32 startGrid, BOOLEAN fPreferOutdoor)
{
	const auto hasGroundBlocker = [](INT32 grid, bool ignoreDoors)
	{
		const UINT32 ignored = STRUCTURE_PERSON | STRUCTURE_CORPSE | (ignoreDoors ? STRUCTURE_ANYDOOR : 0);
		for (STRUCTURE *s = FindStructure(grid, STRUCTURE_BLOCKSMOVES); s; s = FindNextStructure(s, STRUCTURE_BLOCKSMOVES))
			if (s->sCubeOffset == STRUCTURE_ON_GROUND && !(s->fFlags & ignored))
				return true;
		return false;
	};
	const auto isWalkable = [&](INT32 grid, bool ignoreDoors = false)
	{
		return !TileIsOutOfBounds(grid) && GridNoOnVisibleWorldTile(grid) &&
			!Water(grid) && !TERRAIN_IS_WATER(GetTerrainType(grid)) && !hasGroundBlocker(grid, ignoreDoors);
	};
	const auto passableNeighbor = [&](INT32 grid, UINT8 dir) -> INT32
	{
		const INT32 next = grid + DirectionInc(dir);
		if (TileIsOutOfBounds(next) || std::abs(next % WORLD_COLS - grid % WORLD_COLS) > 1)
			return NOWHERE;

		// PATHAI stores the cost to enter the destination tile in this direction.
		const UINT8 cost = gubWorldMovementCosts[next][dir][0];
		bool passable = cost < TRAVELCOST_BLOCKED && cost != TRAVELCOST_FENCE;
		bool isDoorway = false;
		if (cost >= TRAVELCOST_DOOR_OPEN_HERE && cost <= TRAVELCOST_DOOR_OPEN_NW_W)
		{
			passable = true;
			isDoorway = true;
		}
		else if (cost == TRAVELCOST_DOOR_CLOSED_HERE || cost == TRAVELCOST_DOOR_CLOSED_N ||
			cost == TRAVELCOST_DOOR_CLOSED_W || cost == TRAVELCOST_DOOR)
		{
			INT32 doorGrid = next;
			if (cost == TRAVELCOST_DOOR_CLOSED_N)
				doorGrid += DirectionInc(NORTH);
			else if (cost == TRAVELCOST_DOOR_CLOSED_W)
				doorGrid += DirectionInc(WEST);
			DOOR *pDoor = TileIsOutOfBounds(doorGrid) ? NULL : FindDoorInfoAtGridNo(doorGrid);
			passable = !pDoor || !pDoor->fLocked;
			isDoorway = passable;
		}
		if (!passable || !isWalkable(next, isDoorway))
			return NOWHERE;
		return next;
	};

	std::vector<UINT8> visited(WORLD_MAX, 0);
	std::vector<INT32> reachable;
	const auto enqueue = [&](INT32 grid)
	{
		visited[grid] = 1;
		reachable.push_back(grid);
	};

	const auto &team = gTacticalStatus.Team[OUR_TEAM];
	for (INT32 i = team.bFirstID; i <= team.bLastID; ++i)
	{
		const SOLDIERTYPE *merc = MercPtrs[i];
		if (merc && merc->bActive && merc->bInSector && merc->pathing.bLevel == 0 && merc->stats.bLife >= OKLIFE &&
			isWalkable(merc->sGridNo) && !visited[merc->sGridNo])
			enqueue(merc->sGridNo);
	}

	if (reachable.empty())
	{
		const INT32 entries[] = { gMapInformation.sCenterGridNo, gMapInformation.sNorthGridNo,
			gMapInformation.sEastGridNo, gMapInformation.sSouthGridNo, gMapInformation.sWestGridNo };
		for (INT32 entry : entries)
			if (isWalkable(entry) && !visited[entry])
				enqueue(entry);
	}

	if (reachable.empty())
	{
		for (INT32 grid = 0; grid < WORLD_MAX; ++grid)
			if (isWalkable(grid) && gusWorldRoomInfo[grid] == NO_ROOM)
			{
				const INT32 x = grid % WORLD_COLS;
				const INT32 y = grid / WORLD_COLS;
				if (x == 0 || x == WORLD_COLS - 1 || y == 0 || y == WORLD_ROWS - 1 ||
					!GridNoOnVisibleWorldTile(grid - 1) || !GridNoOnVisibleWorldTile(grid + 1) ||
					!GridNoOnVisibleWorldTile(grid - WORLD_COLS) || !GridNoOnVisibleWorldTile(grid + WORLD_COLS))
					enqueue(grid);
			}
	}

	if (TileIsOutOfBounds(startGrid) || !GridNoOnVisibleWorldTile(startGrid))
		startGrid = (WORLD_ROWS / 2) * WORLD_COLS + WORLD_COLS / 2;
	const INT32 startX = startGrid % WORLD_COLS;
	const INT32 startY = startGrid / WORLD_COLS;
	INT32 bestGrid = NOWHERE;
	INT32 bestDistance = 0;
	bool bestOutdoor = false;
	for (size_t i = 0; i < reachable.size(); ++i)
	{
		const INT32 grid = reachable[i];
		if (isWalkable(grid, false))
		{
			if (grid == startGrid)
				return grid;
			const bool outdoor = gusWorldRoomInfo[grid] == NO_ROOM;
		const INT32 dx = grid % WORLD_COLS - startX;
		const INT32 dy = grid / WORLD_COLS - startY;
		const INT32 distance = dx * dx + dy * dy;
		if (fPreferOutdoor ?
			(bestGrid == NOWHERE || (outdoor && !bestOutdoor) ||
				(outdoor == bestOutdoor && distance < bestDistance)) :
			(bestGrid == NOWHERE || distance < bestDistance))
		{
			bestGrid = grid;
			bestDistance = distance;
			bestOutdoor = outdoor;
			}
		}

		for (UINT8 dir = 0; dir < 8; ++dir)
		{
			const INT32 next = passableNeighbor(grid, dir);
			if (next == NOWHERE || visited[next])
				continue;
			if ((dir & 1) && (passableNeighbor(grid, dir - 1) == NOWHERE ||
				passableNeighbor(grid, (dir + 1) % 8) == NOWHERE))
				continue;
			enqueue(next);
		}
	}
	return bestGrid;
}

INT32 FindDeliveryWalkableGrid(INT32 startGrid)
{
	return FindReachableWalkableGrid(startGrid, TRUE);
}

INT32 FindNearestReachableWalkableGrid(INT32 startGrid)
{
	return FindReachableWalkableGrid(startGrid, FALSE);
}

BOOLEAN CPostalService::DeliverShipment(UINT16 usShipmentID)
{
	UINT32	uiChanceOfTheft;
	static UINT8 ubShipmentsSinceNoBribes = 0;
	BOOLEAN		fPablosStoleLastItem = FALSE;
	UINT32	uiStolenCount = 0;
	UINT32 sMapPos;
	BOOLEAN		fPablosStoleSomething = FALSE;

	if(	usShipmentID >= _UsedShipmentIDList.size() ||
		!_UsedShipmentIDList[usShipmentID])
	{
		Assert(0);
		return FALSE;
	}

	const auto findShipment = [&]()
	{
		return std::find_if(_Shipments.begin(), _Shipments.end(), [&](const ShipmentStruct &shipment)
		{
			return shipment.usID == usShipmentID;
		});
	};
	auto sli = findShipment();
	if (sli == _Shipments.end())
	{
		Assert(0);
		return FALSE;
	}

	if(SHIPMENT(sli).ShipmentStatus == SHIPMENT_STATIONARY)
	{
		return FALSE;
	}
	
	const auto hasValidDestination = [](const ShipmentStruct &shipment)
	{
		const auto dest = shipment.pDestination;
		return dest && DestMapExists(dest->ubMapX, dest->ubMapY, dest->ubMapZ);
	};
	const auto delayShipment = [&]() -> BOOLEAN
	{
		AddStrategicEvent(EVENT_POSTAL_SERVICE_SHIPMENT, GetWorldTotalMin() + 60, usShipmentID);
		return FALSE;
	};
	const auto findFriendlyMappedSector = [](UINT8 &fx, UINT8 &fy)
	{
		const UINT8 ax = gGameExternalOptions.ubDefaultArrivalSectorX;
		const UINT8 ay = gGameExternalOptions.ubDefaultArrivalSectorY;
		const auto isFriendlyMappedSector = [](UINT8 x, UINT8 y)
		{
			return DestMapExists(x, y, 0) &&
				!StrategicMap[CALCULATE_STRATEGIC_INDEX(x, y)].fEnemyControlled;
		};

		fx = 0;
		fy = 0;
		if (isFriendlyMappedSector(ax, ay))
		{
			fx = ax;
			fy = ay;
			return true;
		}
		for (UINT8 y = 1; y <= 16; ++y)
			for (UINT8 x = 1; x <= 16; ++x)
				if (isFriendlyMappedSector(x, y))
				{
					fx = x;
					fy = y;
					return true;
				}
		return false;
	};

	DestinationStruct fallbackDest = {};
	PDestinationStruct activeDest = sli->pDestination;
	const bool hadInvalidDestination = !hasValidDestination(*sli);
	if (hadInvalidDestination)
	{
		ValidateAndRepairDestinations(true);
		sli = findShipment();
		if (sli == _Shipments.end())
		{
			Assert(0);
			return FALSE;
		}
		activeDest = sli->pDestination;
		if (!hasValidDestination(*sli))
		{
			const UINT8 ax = gGameExternalOptions.ubDefaultArrivalSectorX;
			const UINT8 ay = gGameExternalOptions.ubDefaultArrivalSectorY;
			UINT8 fx = 0, fy = 0;
			if (!findFriendlyMappedSector(fx, fy))
				return delayShipment();

			fallbackDest.ubMapX = fx;
			fallbackDest.ubMapY = fy;
			fallbackDest.ubMapZ = 0;
			fallbackDest.usID = sli->pDestination ? sli->pDestination->usID : 0;
			fallbackDest.sGridNo = (fx == ax && fy == ay && gGameExternalOptions.iInitialMercArrivalLocation > 0)
				? (UINT32)gGameExternalOptions.iInitialMercArrivalLocation : 12880;
			fallbackDest.fUseSweetspot = TRUE;
			activeDest = &fallbackDest;
		}
	}
	if (hasValidDestination(*sli) && (sli->pDestination->fUseSweetspot || hadInvalidDestination) &&
		StrategicMap[CALCULATE_STRATEGIC_INDEX(sli->pDestination->ubMapX, sli->pDestination->ubMapY)].fEnemyControlled)
	{
		bool redirected = false;
		for (auto &d : _Destinations)
		{
			if (d.fUseSweetspot && d.ubMapZ == 0 && DestMapExists(d.ubMapX, d.ubMapY, d.ubMapZ) &&
				!StrategicMap[CALCULATE_STRATEGIC_INDEX(d.ubMapX, d.ubMapY)].fEnemyControlled)
			{
				activeDest = &d;
				redirected = true;
				break;
			}
		}
		if (!redirected)
		{
			UINT8 fx = 0, fy = 0;
			if (findFriendlyMappedSector(fx, fy))
			{
				fallbackDest.ubMapX = fx;
				fallbackDest.ubMapY = fy;
				fallbackDest.ubMapZ = 0;
			fallbackDest.usID = sli->pDestination ? sli->pDestination->usID : 0;
				fallbackDest.sGridNo = (fx == gGameExternalOptions.ubDefaultArrivalSectorX && fy == gGameExternalOptions.ubDefaultArrivalSectorY && gGameExternalOptions.iInitialMercArrivalLocation > 0)
					? (UINT32)gGameExternalOptions.iInitialMercArrivalLocation : 12880;
				fallbackDest.fUseSweetspot = TRUE;
				activeDest = &fallbackDest;
			}
			else return delayShipment();
		}
	}
	PDestinationStruct origDest = sli->pDestination;
	const auto persistDelayedDestination = [&]()
	{
		if (activeDest == origDest)
			return;
		const size_t method = sli->pDestinationDeliveryInfo
			? sli->pDestinationDeliveryInfo->ubParentDeliveryMethodIndex : 0;
		if (activeDest != &fallbackDest)
		{
			sli->pDestination = activeDest;
			if (method < _DeliveryMethods.size() && _DeliveryMethods[method].pDestinationDeliveryInfos &&
				activeDest->usID < _DeliveryMethods[method].pDestinationDeliveryInfos->size())
				sli->pDestinationDeliveryInfo = &_DeliveryMethods[method].pDestinationDeliveryInfos->at(activeDest->usID);
			return;
		}
		sRestoredPendingDestinations.push_back(*activeDest);
		auto &savedDest = sRestoredPendingDestinations.back();
		savedDest.usID = 0;
		savedDest.fUseSweetspot = TRUE;
		if (savedDest.uiIndex != 2 && savedDest.uiIndex != 7)
			savedDest.uiIndex = 2;
		SetFallbackDeliveryInfo(_DeliveryMethods, _Shipments, _UsedDestinationIDList.size(), 0);
		sli->pDestination = &savedDest;
		if (method < _DeliveryMethods.size() && _DeliveryMethods[method].pDestinationDeliveryInfos &&
			!_DeliveryMethods[method].pDestinationDeliveryInfos->empty())
			sli->pDestinationDeliveryInfo = &_DeliveryMethods[method].pDestinationDeliveryInfos->at(0);
	};
	sli->pDestination = activeDest;
	const UINT32 destSectorKey = (static_cast<UINT32>(activeDest->ubMapZ) << 16) | (static_cast<UINT32>(activeDest->ubMapY) << 8) | static_cast<UINT32>(activeDest->ubMapX);
	if (gWorldSectorX == activeDest->ubMapX && gWorldSectorY == activeDest->ubMapY && gbWorldSectorZ == activeDest->ubMapZ &&
		!StrategicMap[CALCULATE_STRATEGIC_INDEX(activeDest->ubMapX, activeDest->ubMapY)].fEnemyControlled &&
		!(!activeDest->fUseSweetspot && HasPostalDeliveryCrateAtGrid(activeDest->sGridNo)))
	{
		if (TileIsOutOfBounds(FindDeliveryWalkableGrid(activeDest->sGridNo)))
		{
			if (activeDest != origDest) sli->pDestination = origDest;
			return delayShipment();
		}
	}

	BOOLEAN fSectorLoaded = FALSE;
	BOOLEAN fHasCrate = FALSE;
	INT32 walkableGrid = 0;

	CShipmentManipulator ShipmentManipulator(this, &SHIPMENT(sli));

	const auto prevCb = sLastCallbackSector.find(usShipmentID);
	const bool callbacksRanForSector = (SHIPMENT(sli).ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS) &&
		prevCb != sLastCallbackSector.end() && prevCb->second == destSectorKey;
	if (!callbacksRanForSector)
	{
		if (!_DeliveryCallbacks.empty() && _DeliveryCallbacks[0].DeliveryCallbackFunc)
			_DeliveryCallbacks[0].DeliveryCallbackFunc(ShipmentManipulator);

		if (ShipmentManipulator._fContinueCallbackChain &&
			SHIPMENT(sli).sSenderID >= 0 &&
			SHIPMENT(sli).sSenderID + 2 <= (INT16)_DeliveryCallbacks.size() &&
			_DeliveryCallbacks[SHIPMENT(sli).sSenderID + 1].DeliveryCallbackFunc)
		{
			// WANNE: This calls the BobbyRDeliveryCallback() method in BobbyRMailOrder.cpp
			_DeliveryCallbacks[SHIPMENT(sli).sSenderID + 1].DeliveryCallbackFunc(ShipmentManipulator);
		}
		sLastCallbackSector[usShipmentID] = destSectorKey;
	}
	else if (SHIPMENT(sli).sSenderID == BOBBYR_SENDER_ID && sli->pDestination)
		gusCurShipmentDestinationID = sli->pDestination->usID;

	if (SHIPMENT(sli).ShipmentStatus == SHIPMENT_CANCEL_DELIVERY)
	{
		if (activeDest != origDest) sli->pDestination = origDest;
		SHIPMENT(sli).ShipmentStatus = SHIPMENT_STATIONARY;
		sLastCallbackSector.erase(usShipmentID);
		sUnresolvedDestinationIDs.erase(usShipmentID);
		return FALSE;
	}

	RefToShipmentStruct shs = SHIPMENT(sli);
	// Clear shipments destined for an enemy-controlled sector.
	if( StrategicMap[ CALCULATE_STRATEGIC_INDEX( shs.pDestination->ubMapX, shs.pDestination->ubMapY ) ].fEnemyControlled )
	{
		shs.ShipmentPackages.clear();
		shs.pDestination = NULL;
		shs.pDestinationDeliveryInfo = NULL;
		shs.ShipmentStatus = SHIPMENT_STATIONARY;
		_UsedShipmentIDList[usShipmentID] = FALSE;
		sLastCallbackSector.erase(usShipmentID);
		sUnresolvedDestinationIDs.erase(usShipmentID);

		_Shipments.erase(sli);

		return TRUE;
	}

	if( (shs.pDestination->ubMapX > 0) && 
		(shs.pDestination->ubMapX < MAP_WORLD_X - 1) &&
		(shs.pDestination->ubMapY > 0) && 
		(shs.pDestination->ubMapY < MAP_WORLD_Y - 1) ) //&& 
		//GridNoOnVisibleWorldTile(shs.pDestination->sGridNo) )
		// silversurfer: wtf? This test checked if the delivery tile was valid for the currently loaded sector
		// which is not necessarily the delivery sector
		// if we are currently below ground it will crash the game...
	{
		fSectorLoaded = (gWorldSectorX == shs.pDestination->ubMapX) &&
			(gWorldSectorY == shs.pDestination->ubMapY) && (gbWorldSectorZ == shs.pDestination->ubMapZ);
		if (fSectorLoaded && !shs.pDestination->fUseSweetspot && HasPostalDeliveryCrateAtGrid(shs.pDestination->sGridNo))
			fHasCrate = TRUE;
		if (fSectorLoaded && !fHasCrate)
		{
			walkableGrid = FindDeliveryWalkableGrid(shs.pDestination->sGridNo);
			if (TileIsOutOfBounds(walkableGrid))
			{
				persistDelayedDestination();
				shs.ShipmentStatus = SHIPMENT_DELAYED_AFTER_CALLBACKS;
				return delayShipment();
			}
		}

		// WDS - Option to turn off stealing
		// check for potential theft
		if (gGameExternalOptions.fStealingDisabled ||
			CheckFact( FACT_PABLO_WONT_STEAL, 0 ))
		{
			uiChanceOfTheft = 0;
		}
		else if (CheckFact( FACT_PABLOS_BRIBED, 0 ))
		{
			// Since Pablo has some money, reduce record of # of shipments since last bribed...
			ubShipmentsSinceNoBribes /= 2;
			uiChanceOfTheft = 0;
		}
		else
		{
			ubShipmentsSinceNoBribes++;
			// this chance might seem high but it's only applied at most to every second item
			uiChanceOfTheft = 12 + Random( 4 * ubShipmentsSinceNoBribes );
		}
	
		// Shipment from John Kulba can never be lost, only from Bobby Ray
		if (shs.sSenderID == BOBBYR_SENDER_ID)
		{
			// The whole shipment will be lost
			if (Random( 100 ) < gGameExternalOptions.gubChanceOfShipmentLost)
			{
				// lose the whole shipment!
				// Delete the shipments!
				shs.ShipmentPackages.clear();
				shs.pDestination = NULL;
				shs.pDestinationDeliveryInfo = NULL;
				shs.ShipmentStatus = SHIPMENT_STATIONARY;
				_UsedShipmentIDList[usShipmentID] = FALSE;
				sLastCallbackSector.erase(usShipmentID);
				sUnresolvedDestinationIDs.erase(usShipmentID);

				_Shipments.erase(sli);

				SetFactTrue( FACT_LAST_SHIPMENT_CRASHED );

				return TRUE;
			}
		}

		if (fHasCrate)
		{
			SetOpenableStructureToClosed( shs.pDestination->sGridNo, 0 );
		}

		UINT16 usNumberOfItems=0;
		for(int i = 0; i < (int)shs.ShipmentPackages.size(); i++)
		{
			usNumberOfItems += shs.ShipmentPackages[i].ubNumber;
		}

		OBJECTTYPE *pObject;
		OBJECTTYPE *pStolenObject;
		if(!fSectorLoaded)
		{
			pObject = new OBJECTTYPE[usNumberOfItems];
			pStolenObject = new OBJECTTYPE[ usNumberOfItems ];

			if(!pObject || !pStolenObject)
			{
				delete[] pObject;
				delete[] pStolenObject;
				Assert(0);
				if (activeDest != origDest) sli->pDestination = origDest;
				return FALSE;
			}
		}

		UINT		uiCount=0;
		UINT8		ubItemsDelivered, ubTempNumItems;
		UINT16		usItem;
		
		// Loop through the packages of the order.
		// A package is the sum of the same items (e.g: 5 Colts = 1 package, 2 Colts & 1 legging = 2 packages)
		std::vector<INT32> placedItemIndices;
		for(int i=0; i < (int)shs.ShipmentPackages.size(); i++)
		{
			// Wie viele items sollen geliefert werden ?
			ubItemsDelivered = shs.ShipmentPackages[i].ubNumber;
			
			// das aktuelle item
			usItem = shs.ShipmentPackages[i].usItemIndex;

			CreateItem(usItem, 100, &tempObject);

			// if it's a gun
			if (Item [ usItem ].usItemClass == IC_GUN )
			{
				// Empty out the bullets put in by CreateItem().	We now sell all guns empty of bullets.	This is done for BobbyR
				// simply to be consistent with the dealers in Arulco, who must sell guns empty to prevent ammo cheats by players.
				tempObject[0]->data.gun.ubGunShotsLeft = 0;
			}

			UINT8 cnt = -1;
			// Loop through the items of a package
			while ( ubItemsDelivered )
			{
				cnt++;

				// Check how many items we can group together on one stack
				if (UsingNewInventorySystem() == false)
				{
					ubTempNumItems = __min( ubItemsDelivered, ItemSlotLimit(&tempObject, BIGPOCK1POS) );
				}
				else
				{
					ubTempNumItems = __min( ubItemsDelivered, ItemSlotLimit(&tempObject, STACK_SIZE_LIMIT) );
				}
				
				// Create all the items that are grouped together
				CreateItems( usItem, shs.ShipmentPackages[i].bItemQuality, ubTempNumItems, &tempObject );

				if( fSectorLoaded )
				{
					// Pablo has stolen the item
					if ( !fPablosStoleLastItem && uiChanceOfTheft > 0 && Random( 100 ) < (uiChanceOfTheft + cnt) )
					{
						uiStolenCount++;
						sMapPos = PABLOS_STOLEN_DEST_GRIDNO; // off screen!
						fPablosStoleSomething = TRUE;
						fPablosStoleLastItem = TRUE;
					}
					// Item not stolen
					else
					{
						sMapPos = shs.pDestination->sGridNo;
						fPablosStoleLastItem = FALSE;
					}

					// Add the single item to the pool (the Crate or Pablose stolen grid no)
					INT32 iPlacedIndex = -1;
					BOOLEAN fPlaced = FALSE;
					if (fPablosStoleLastItem || fHasCrate)
					{
						fPlaced = AddItemToPoolAndGetIndex(sMapPos, &tempObject, -1, 0, 0, 0, -1, &iPlacedIndex) && iPlacedIndex >= 0;
					}
					else
					{
						fPlaced = AddItemToPoolAndGetIndex(walkableGrid, &tempObject, VISIBLE, 0, 0, 0, -1, &iPlacedIndex) && iPlacedIndex >= 0;
					}
					if (fPlaced)
					{
						placedItemIndices.push_back(iPlacedIndex);
					}
					else
					{
						for (auto it = placedItemIndices.rbegin(); it != placedItemIndices.rend(); ++it)
							RemoveItemFromPool(gWorldItems[*it].sGridNo, *it, gWorldItems[*it].ubLevel);
						persistDelayedDestination();
						shs.ShipmentStatus = SHIPMENT_DELAYED_AFTER_CALLBACKS;
						return delayShipment();
					}
				}
				else
				{
					// Pablo steals the item
					if ( !fPablosStoleLastItem && uiChanceOfTheft > 0 && Random( 100 ) < (uiChanceOfTheft + cnt) )
					{
						pStolenObject[ uiStolenCount ] = tempObject;
						uiStolenCount++;
						fPablosStoleSomething = TRUE;
						fPablosStoleLastItem = TRUE;
					}
					else
					{
						pObject[ uiCount ] = tempObject;
						uiCount++;
					}
				}

				// Substract the number of items we already placed from the total number of items of this package
				ubItemsDelivered -= ubTempNumItems;
			}
		}

		if( !fSectorLoaded )
		{
			// Successfull delivered items into the crate
			if (uiCount > 0)
			{
				if( !AddItemsToUnLoadedSector(	shs.pDestination->ubMapX, shs.pDestination->ubMapY, 
					shs.pDestination->ubMapZ, shs.pDestination->sGridNo, uiCount, pObject, 0,
					WORLD_ITEM_POSTAL_CRATE_FALLBACK,
					0, shs.pDestination->fUseSweetspot ? VISIBLE : -1, FALSE ) )
				{
					delete[]( pObject );
					delete[]( pStolenObject );
					persistDelayedDestination();
					shs.ShipmentStatus = SHIPMENT_DELAYED_AFTER_CALLBACKS;
					return delayShipment();
				}
			}
			delete[]( pObject );
			pObject = NULL;

			// Stolen items by Pablo
			if (uiStolenCount > 0)
			{
				// Delivered items
				if( !AddItemsToUnLoadedSector(	shs.pDestination->ubMapX, shs.pDestination->ubMapY, 
					shs.pDestination->ubMapZ, PABLOS_STOLEN_DEST_GRIDNO, uiStolenCount, pStolenObject, 0, 0, 0, -1, FALSE ) )
				{
					Assert( 0 );
				}
			}
			delete[]( pStolenObject );
			pStolenObject = NULL;
		}

		if (fPablosStoleSomething)
		{
			SetFactTrue( FACT_PABLOS_STOLE_FROM_LATEST_SHIPMENT );
		}
		else
		{
			SetFactFalse( FACT_PABLOS_STOLE_FROM_LATEST_SHIPMENT );
		}

		SetFactFalse( FACT_PLAYER_FOUND_ITEMS_MISSING );
		SetFactFalse( FACT_LARGE_SIZED_OLD_SHIPMENT_WAITING );

		// WANNE - MP: Do not send email notification from Bobby Ray in a multiplayer game
		if (!is_networked)
		{
		
		StopTimeCompression();
#ifdef JA2UB

//no UB		
	if ( gGameUBOptions.fBobbyRSite == TRUE )
	{
			// Shipment from Bobby Ray
			if (shs.sSenderID == BOBBYR_SENDER_ID)
				AddBobbyREmailJA2( 198, 4, BOBBY_R, GetWorldTotalMin(), -1, gusCurShipmentDestinationID, TYPE_EMAIL_BOBBY_R_EMAIL_JA2_EDT);	
				// Shipment from John Kulba
			//else
			//	AddEmail( JOHN_KULBA_GIFT_IN_DRASSEN, JOHN_KULBA_GIFT_IN_DRASSEN_LENGTH, JOHN_KULBA, GetWorldTotalMin(), -1, gusCurShipmentDestinationID, TYPE_EMAIL_EMAIL_EDT);
	}
#else

			// Shipment from Bobby Ray
			if (shs.sSenderID == BOBBYR_SENDER_ID)
				AddEmail( BOBBYR_SHIPMENT_ARRIVED, BOBBYR_SHIPMENT_ARRIVED_LENGTH, BOBBY_R, GetWorldTotalMin(), -1, gusCurShipmentDestinationID, TYPE_EMAIL_EMAIL_EDT);	
			// Shipment from John Kulba
			else
				AddEmail( JOHN_KULBA_GIFT_IN_DRASSEN, JOHN_KULBA_GIFT_IN_DRASSEN_LENGTH, JOHN_KULBA, GetWorldTotalMin(), -1, gusCurShipmentDestinationID, TYPE_EMAIL_EMAIL_EDT);
#endif
		}

		shs.ShipmentPackages.clear();
		shs.pDestination = NULL;
		shs.pDestinationDeliveryInfo = NULL;
		shs.ShipmentStatus = SHIPMENT_STATIONARY;
		_UsedShipmentIDList[usShipmentID] = FALSE;
		sLastCallbackSector.erase(usShipmentID);
		sUnresolvedDestinationIDs.erase(usShipmentID);

		_Shipments.erase(sli);

		return TRUE;
	}
	if (activeDest != origDest) sli->pDestination = origDest;
	Assert(0);
	return FALSE;
}

BOOLEAN CPostalService::DeliverShipmentForMultiplayer(UINT16 usShipmentID)
{
	if(	usShipmentID >= _UsedShipmentIDList.size() ||
		!_UsedShipmentIDList[usShipmentID])
	{
		Assert(0);
		return FALSE;
	}

	auto sli = _Shipments.begin();

	while(SHIPMENT(sli).usID != usShipmentID)
	{
		if(sli == _Shipments.end())
		{
			Assert(0);
			return FALSE;
		}
		sli++;
	}

	if(SHIPMENT(sli).ShipmentStatus == SHIPMENT_STATIONARY)
	{
		return FALSE;
	}
	if (!SHIPMENT(sli).pDestination) return FALSE;
	
	CShipmentManipulator ShipmentManipulator(this, &SHIPMENT(sli));

	// Delivery callback code goes here
	if(_DeliveryCallbacks[0].DeliveryCallbackFunc)
	{
		_DeliveryCallbacks[0].DeliveryCallbackFunc(ShipmentManipulator);
	}

	if(ShipmentManipulator._fContinueCallbackChain)
	{
		if( SHIPMENT(sli).sSenderID + 2 <= (INT16)_DeliveryCallbacks.size() &&
			_DeliveryCallbacks[SHIPMENT(sli).sSenderID + 1].DeliveryCallbackFunc)
		{
			_DeliveryCallbacks[SHIPMENT(sli).sSenderID + 1].DeliveryCallbackFunc(ShipmentManipulator);
		}
	}
	

	if(SHIPMENT(sli).ShipmentStatus == SHIPMENT_CANCEL_DELIVERY)
	{
		SHIPMENT(sli).ShipmentStatus = SHIPMENT_STATIONARY;
		return FALSE;
	}


	RefToShipmentStruct shs = SHIPMENT(sli);

	if( (shs.pDestination->ubMapX > 0) && 
		(shs.pDestination->ubMapX < MAP_WORLD_X - 1) &&
		(shs.pDestination->ubMapY > 0) && 
		(shs.pDestination->ubMapY < MAP_WORLD_Y - 1) && 
		GridNoOnVisibleWorldTile(shs.pDestination->sGridNo) )
	{
		BOOLEAN fSectorLoaded = ( gWorldSectorX == shs.pDestination->ubMapX ) && 
								( gWorldSectorY == shs.pDestination->ubMapY ) && 
								( gbWorldSectorZ == shs.pDestination->ubMapZ);

		if(fSectorLoaded)
		{
			SetOpenableStructureToClosed( shs.pDestination->sGridNo, 0 );
		}
		else
		{
			ChangeStatusOfOpenableStructInUnloadedSector(	shs.pDestination->ubMapX, shs.pDestination->ubMapY, 
															shs.pDestination->ubMapZ, shs.pDestination->sGridNo, FALSE );
		}

		UINT16 usNumberOfItems=0;
		for(int i = 0; i < (int)shs.ShipmentPackages.size(); i++)
		{
			usNumberOfItems += shs.ShipmentPackages[i].ubNumber;
		}

		OBJECTTYPE *pObject;
		if(!fSectorLoaded)
		{
			pObject = new OBJECTTYPE[usNumberOfItems];

			if(!pObject)
			{
				Assert(0);
				return FALSE;
			}
		}

		UINT		uiCount=0;
		UINT8		ubItemsDelivered, ubTempNumItems;
		UINT16		usItem;
		
		for(int i=0; i < (int)shs.ShipmentPackages.size(); i++)
		{
			ubItemsDelivered = shs.ShipmentPackages[i].ubNumber;
			usItem = shs.ShipmentPackages[i].usItemIndex;

			CreateItem(usItem, 100, &tempObject);

			while ( ubItemsDelivered )
			{
				if (UsingNewInventorySystem() == false)
				{
					ubTempNumItems = __min( ubItemsDelivered, ItemSlotLimit(&tempObject, BIGPOCK1POS) );
				}
				else
				{
					ubTempNumItems = __min( ubItemsDelivered, ItemSlotLimit(&tempObject, STACK_SIZE_LIMIT) );
				}
				
				CreateItems( usItem, shs.ShipmentPackages[i].bItemQuality, ubTempNumItems, &tempObject );

				if( fSectorLoaded )
				{
					AddItemToPool( 12880, &tempObject, 1, 0, WOLRD_ITEM_FIND_SWEETSPOT_FROM_GRIDNO | WORLD_ITEM_REACHABLE, 0 );
				}
				else
				{
					pObject[ uiCount ] = tempObject;
					uiCount++;
				}

				ubItemsDelivered -= ubTempNumItems;
			}
		}

		if( !fSectorLoaded )
		{
			if( !AddItemsToUnLoadedSector(	gsMercArriveSectorX, gsMercArriveSectorY, 
				0, 12880, uiCount, pObject, 0, WOLRD_ITEM_FIND_SWEETSPOT_FROM_GRIDNO | WORLD_ITEM_REACHABLE, 0, 1, FALSE ) )
			{
				Assert( 0 );
			}
			delete[]( pObject );
			pObject = NULL;
		}

		shs.ShipmentPackages.clear();
		shs.pDestination = NULL;
		shs.pDestinationDeliveryInfo = NULL;
		shs.ShipmentStatus = SHIPMENT_STATIONARY;
		_UsedShipmentIDList[usShipmentID] = FALSE;

		_Shipments.erase(sli);

		return TRUE;
	}
	else
		Assert(0);

	return FALSE;
}

BOOLEAN CPostalService::RegisterDeliveryCallback(INT16 sSenderID, PtrToDeliveryCallbackFunc DeliveryCallbackFunc)
{
	if(sSenderID < - 1 || !DeliveryCallbackFunc)
	{
		Assert(0);
		return 0;
	}

	DeliveryCallbackDataStruct dcd;
	
	dcd.sSenderID=-1;
	dcd.DeliveryCallbackFunc = NULL;
	if(_DeliveryCallbacks.empty())
	{
		_DeliveryCallbacks.push_back(dcd);
	}

	if(sSenderID == -1)
	{
		dcd.DeliveryCallbackFunc = DeliveryCallbackFunc;
		_DeliveryCallbacks[0].DeliveryCallbackFunc = DeliveryCallbackFunc;
	}
	else
	{
		// Note: For size comparsions, sSenderID has to be offset by 2, as index 0 of the callback vector is used by the default callback,
		//		 taking up 1 element already
		if(sSenderID + 2 > (INT16)_DeliveryCallbacks.size())
		{
			_DeliveryCallbacks.resize(sSenderID+2);
			_DeliveryCallbacks[sSenderID+1].DeliveryCallbackFunc = DeliveryCallbackFunc;
			_DeliveryCallbacks[sSenderID+1].sSenderID = sSenderID;
		}
		else
		{
			_DeliveryCallbacks[sSenderID+1].sSenderID = sSenderID;
			_DeliveryCallbacks[sSenderID+1].DeliveryCallbackFunc = DeliveryCallbackFunc;
		}
	}

	return TRUE;
}

static BOOLEAN DestHasFacility(UINT8 x, UINT8 y);
static std::u16string FormatSectorDropName(UINT8 x, UINT8 y, bool isPrimary);

static void FindGeneratedDropSectors(UINT8 &px, UINT8 &py, UINT8 &sx, UINT8 &sy)
{
	px = py = sx = sy = 0;
	const UINT8 ax = gGameExternalOptions.ubDefaultArrivalSectorX;
	const UINT8 ay = gGameExternalOptions.ubDefaultArrivalSectorY;
	if (DestMapExists(ax, ay, 0))
	{
		px = ax;
		py = ay;
	}
	for (UINT8 y = 1; y <= 16 && !px; ++y)
		for (UINT8 x = 1; x <= 16; ++x)
			if (DestMapExists(x, y, 0)) { px = x; py = y; break; }
	if (!px) return;

	// Prefer towns with facilities, then the closest town.
	int bestScore = -1;
	for (UINT8 y = 1; y <= 16; ++y)
		for (UINT8 x = 1; x <= 16; ++x)
		{
			if ((x == px && y == py) || GetTownIdForSector(x, y) == BLANK_SECTOR || !DestMapExists(x, y, 0)) continue;
			int distance = (x > px ? x - px : px - x) + (y > py ? y - py : py - y);
			int score = (DestHasFacility(x, y) ? 100 : 0) + 32 - distance;
			if (score > bestScore) { bestScore = score; sx = x; sy = y; }
		}
#ifdef JA2UB
	for (UINT8 x = 10; x <= 11 && !sx; ++x)
		if ((x != px || 9 != py) && DestMapExists(x, 9, 0)) { sx = x; sy = 9; }
#endif
	for (UINT8 y = 1; y <= 16 && !sx; ++y)
		for (UINT8 x = 1; x <= 16; ++x)
			if ((x != px || y != py) && DestHasFacility(x, y) && DestMapExists(x, y, 0)) { sx = x; sy = y; break; }
	for (UINT8 y = 1; y <= 16 && !sx; ++y)
		for (UINT8 x = 1; x <= 16; ++x)
			if (((x > px ? x - px : px - x) + (y > py ? y - py : py - y)) >= 2 && DestMapExists(x, y, 0)) { sx = x; sy = y; break; }
}

static UINT32 GeneratedDropGrid(UINT8 x, UINT8 y, bool isPrimary)
{
	return (isPrimary && x == gGameExternalOptions.ubDefaultArrivalSectorX &&
		y == gGameExternalOptions.ubDefaultArrivalSectorY && gGameExternalOptions.iInitialMercArrivalLocation > 0)
		? (UINT32)gGameExternalOptions.iInitialMercArrivalLocation : 12880;
}

static PDestinationStruct FindDestinationByID(DestinationList &destinations, UINT16 id)
{
	for (auto &dest : destinations)
		if (dest.usID == id)
			return &dest;
	return NULL;
}

static PDestinationStruct EnsureGeneratedDropZone(DestinationList &destinations, vector<BOOLEAN> &usedIDs,
	UINT16 id, UINT32 uiIndex, UINT8 x, UINT8 y, UINT32 gridNo, bool isPrimary)
{
	if (usedIDs.size() <= id)
		usedIDs.resize(id + 1);
	usedIDs[id] = TRUE;

	auto dest = FindDestinationByID(destinations, id);
	if (!dest)
	{
		destinations.push_back(DestinationStruct{});
		dest = &destinations.back();
		dest->usID = id;
	}
	dest->uiIndex = uiIndex;
	dest->ubMapX = x;
	dest->ubMapY = y;
	dest->ubMapZ = 0;
	dest->sGridNo = gridNo;
	dest->fUseSweetspot = TRUE;
	dest->wstrName = FormatSectorDropName(x, y, isPrimary);
	return dest;
}

static void SetFallbackDeliveryInfo(DeliveryMethodTable &deliveryMethods, ShipmentList &shipments,
	size_t usedDestinationCount, UINT16 id)
{
	for (size_t m = 0; m < deliveryMethods.size(); ++m)
	{
		auto infos = deliveryMethods[m].pDestinationDeliveryInfos;
		if (!infos)
			continue;

		const size_t oldSize = infos->size();
		const size_t newSize = std::max(usedDestinationCount, static_cast<size_t>(id) + 1);
		if (newSize > infos->capacity() && !shipments.empty())
		{
			DestinationDeliveryInfoTable grownInfos(newSize);
			std::copy(infos->begin(), infos->end(), grownInfos.begin());
			for (auto &shipment : shipments)
				for (size_t d = 0; d < infos->size(); ++d)
					if (shipment.pDestinationDeliveryInfo == &(*infos)[d])
					{
						shipment.pDestinationDeliveryInfo = &grownInfos[d];
						break;
					}
			infos->swap(grownInfos);
		}
		else if (newSize > oldSize)
			infos->resize(newSize);

		const UINT16 fee = (UINT16)(200 - (m < 2 ? m * 50 : 100));
		const INT8 daysAhead = (INT8)(m + 1);
		if (id < oldSize && (infos->at(id).usDestinationFee > 0 || infos->at(id).bDaysAhead > 0))
			continue;
		infos->at(id) = { (UINT8)m, fee, daysAhead };
	}
}

BOOLEAN CPostalService::LoadShipmentListFromSaveGameFile(HWFILE hFile)
{
	UINT32 uiBytesRead=0;
	ShipmentListSaveFileDataHeaderStruct sls;
	// Read in shipment list data header

	_Shipments.clear();
	_UsedShipmentIDList.clear();
	sRestoredPendingDestinations.clear();
	sLastCallbackSector.clear();
	sUnresolvedDestinationIDs.clear();

	FileRead(hFile, &sls, sizeof(ShipmentListSaveFileDataHeaderStruct), &uiBytesRead);
	if(uiBytesRead != sizeof(ShipmentListSaveFileDataHeaderStruct))
	{
		return FALSE;
	}
		
	ValidateAndRepairDestinations(false);
	const UINT16 maxXmlID = MaxXmlDestinationID(_XmlDestinations);
	bool hasValidXmlDest = false;
	for (const auto &xml : _XmlDestinations)
	{
		if (DestMapExists(xml.ubMapX, xml.ubMapY, xml.ubMapZ))
		{
			hasValidXmlDest = true;
			break;
		}
	}
	const auto restoreGeneratedDropZone = [&](UINT8 x, UINT8 y, bool isPrimary) -> PDestinationStruct
	{
		const UINT32 uiIndex = isPrimary ? 2 : 7;
		for (auto &dest : _Destinations)
			if (dest.fUseSweetspot && dest.ubMapX == x && dest.ubMapY == y && dest.ubMapZ == 0 && dest.uiIndex == uiIndex)
				return &dest;
		for (auto &dest : sRestoredPendingDestinations)
			if (dest.ubMapX == x && dest.ubMapY == y && dest.uiIndex == uiIndex)
				return &dest;

		sRestoredPendingDestinations.push_back(DestinationStruct{});
		auto &dest = sRestoredPendingDestinations.back();
		dest.usID = 0;
		dest.uiIndex = uiIndex;
		dest.ubMapX = x;
		dest.ubMapY = y;
		dest.ubMapZ = 0;
		dest.sGridNo = GeneratedDropGrid(x, y, isPrimary);
		dest.fUseSweetspot = TRUE;
		dest.wstrName = FormatSectorDropName(x, y, isPrimary);
		SetFallbackDeliveryInfo(_DeliveryMethods, _Shipments, _UsedDestinationIDList.size(), 0);
		return &dest;
	};

	ShipmentPackageStruct		sps;	
	std::vector<UINT8> loadedMethods;
	std::vector<UINT32> loadedCallbackSectors;
		
	for(int i = 0; i < (int)sls.uiNumberOfShipments; i++)
	{
		ShipmentSaveFileDataStruct	sfs;

		// Read in shipment data header
		memset(&sfs, 0, sizeof(ShipmentSaveFileDataStruct));
		uiBytesRead = 0;
		FileRead(hFile, &sfs, sizeof(ShipmentSaveFileDataStruct), &uiBytesRead);
		if(uiBytesRead != sizeof(ShipmentSaveFileDataStruct))
		{
			return FALSE;
		}
		
		// WANNE: Bugfix: Fixed CTD in VS 2008 Release EXE (by birdflu) -> This leads to item duplication!!!
		//memset(&shs, 0, sizeof(ShipmentStruct));		

		// WANNE: This is the fix for the item duplication!
		ShipmentStruct	shs;

		shs.pDestination = NULL;
		shs.sReceiverID = sfs.sReceiverID;
		UINT32 loadedCallbackSector = 0;
		// The encoding uses only the low 11 bits and the tag. Older saves can have unused receiver values.
		if (sfs.usDestinationID == 0 && (sfs.sReceiverID & 0xF800) == POSTAL_SWEETSPOT_RECEIVER_TAG)
		{
			const UINT8 gx = (UINT8)(sfs.sReceiverID & 0x1F);
			const UINT8 gy = (UINT8)((sfs.sReceiverID >> 5) & 0x1F);
			const bool isPrimary = ((sfs.sReceiverID >> 10) & 1) == 0;
			if (gx >= 1 && gx <= 16 && gy >= 1 && gy <= 16 && DestMapExists(gx, gy, 0))
				shs.pDestination = restoreGeneratedDropZone(gx, gy, isPrimary);
			if (sfs.ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS && gx >= 1 && gx <= 16 && gy >= 1 && gy <= 16)
				loadedCallbackSector = (static_cast<UINT32>(gy) << 8) | gx;
			shs.sReceiverID = -1;
		}
		else
		{
			shs.pDestination = FindDestinationByID(_Destinations, sfs.usDestinationID);
			// Validation clears the coordinates of unavailable destinations.
			if (shs.pDestination && shs.pDestination->ubMapX == 0 && shs.pDestination->ubMapY == 0)
				shs.pDestination = NULL;
			if (!hasValidXmlDest &&
				(sfs.usDestinationID == maxXmlID + 1 || sfs.usDestinationID == maxXmlID + 2) &&
				(!shs.pDestination || !shs.pDestination->fUseSweetspot))
			{
				UINT8 px, py, sx, sy;
				FindGeneratedDropSectors(px, py, sx, sy);
				const bool isPrimary = (sfs.usDestinationID == maxXmlID + 1);
				const UINT8 gx = isPrimary ? px : sx;
				const UINT8 gy = isPrimary ? py : sy;
				if (gx && gy && DestMapExists(gx, gy, 0))
					shs.pDestination = restoreGeneratedDropZone(gx, gy, isPrimary);
			}
			if (sfs.usDestinationID >= 1 && !shs.pDestination)
				sUnresolvedDestinationIDs[sfs.usID] = sfs.usDestinationID;
		}
		if (sfs.ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS && sfs.usDestinationID >= 1 &&
			(sfs.sReceiverID & 0xF000) == POSTAL_CALLBACK_SECTOR_TAG)
		{
			const UINT8 cbX = (UINT8)(sfs.sReceiverID & 0x1F);
			const UINT8 cbY = (UINT8)((sfs.sReceiverID >> 5) & 0x1F);
			const UINT8 cbZ = (UINT8)((sfs.sReceiverID >> 10) & 0x3);
			if (cbX >= 1 && cbX <= 16 && cbY >= 1 && cbY <= 16)
			{
				loadedCallbackSector = (static_cast<UINT32>(cbZ) << 16) |
					(static_cast<UINT32>(cbY) << 8) | cbX;
				shs.sReceiverID = -1;
			}
		}

		shs.pDestinationDeliveryInfo = NULL;
		if (shs.pDestination && sfs.ubDeliveryMethodIndex < _DeliveryMethods.size())
		{
			auto infos = _DeliveryMethods[sfs.ubDeliveryMethodIndex].pDestinationDeliveryInfos;
			const UINT16 id = shs.pDestination->usID;
			if (infos && id < infos->size())
				shs.pDestinationDeliveryInfo = &infos->at(id);
		}
		shs.ShipmentStatus	= sfs.ShipmentStatus;
		shs.sSenderID		= sfs.sSenderID;
		shs.usID			= sfs.usID;
		shs.uiOrderDate		= sfs.uiOrderDate;
				
		if (_UsedShipmentIDList.size() <= sfs.usID)
			_UsedShipmentIDList.resize(sfs.usID + 1, FALSE);
		_UsedShipmentIDList[sfs.usID] = TRUE;

		for(int j=0; j < (int)sfs.uiNumberOfPackages; j++)
		{
			uiBytesRead=0;
			memset(&sps, 0, sizeof(ShipmentPackageStruct));
			FileRead(hFile, &sps, sizeof(ShipmentPackageStruct), &uiBytesRead);
			if(uiBytesRead != sizeof(ShipmentPackageStruct))
			{
				return FALSE;
			}
			shs.ShipmentPackages.push_back(sps);			
		}
		loadedMethods.push_back(sfs.ubDeliveryMethodIndex);
		loadedCallbackSectors.push_back(loadedCallbackSector);
		_Shipments.push_back(shs);		
	}

	ValidateAndRepairDestinations(true);
	size_t idx = 0;
	for (auto &sh : _Shipments)
	{
		if (sh.ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS && idx < loadedCallbackSectors.size() &&
			loadedCallbackSectors[idx] != 0)
			sLastCallbackSector[sh.usID] = loadedCallbackSectors[idx];
		const UINT8 method = idx < loadedMethods.size() ? loadedMethods[idx] : 0;
		++idx;
		const UINT16 infoIndex = sh.pDestination ? sh.pDestination->usID : 0;
		if (method < _DeliveryMethods.size() && _DeliveryMethods[method].pDestinationDeliveryInfos)
		{
			auto infos = _DeliveryMethods[method].pDestinationDeliveryInfos;
			if (infoIndex == 0 && 0 < infos->size() &&
				infos->at(0).usDestinationFee == 0 && infos->at(0).bDaysAhead == 0)
				infos->at(0) = { method, (UINT16)(200 - (method < 2 ? method * 50 : 100)), (INT8)(method + 1) };
			if (infoIndex < infos->size())
				sh.pDestinationDeliveryInfo = &infos->at(infoIndex);
		}
	}
	return TRUE;
}

BOOLEAN CPostalService::SaveShipmentListToSaveGameFile(HWFILE hFile)
{
	ShipmentListSaveFileDataHeaderStruct sls;

	sls.uiNumberOfShipments = _Shipments.size();
	sls.uiPackageDataSize	= sizeof(ShipmentPackageStruct);
	sls.uiShipmentDataSize	= sizeof(ShipmentSaveFileDataStruct);

	UINT32 uiBytesWritten=0;
	FileWrite(hFile, &sls, sizeof(ShipmentListSaveFileDataHeaderStruct), &uiBytesWritten);
	if(uiBytesWritten != sizeof(ShipmentListSaveFileDataHeaderStruct))
	{
		return FALSE;
	}

	if(_Shipments.empty())
	{
		return TRUE;
	}

	auto sli = _Shipments.begin();
	ShipmentSaveFileDataStruct	sfs;
	ShipmentPackageStruct		sps;

	while(sli != _Shipments.end() )
	{
		memset(&sfs, 0, sizeof(ShipmentSaveFileDataStruct));
		uiBytesWritten = 0;

		sfs.ShipmentStatus			= SHIPMENT(sli).ShipmentStatus;
		const auto &shs = SHIPMENT(sli);
		const auto dest = shs.pDestination;
		if (dest && dest->fUseSweetspot && dest->ubMapX >= 1 && dest->ubMapX <= 16 &&
			dest->ubMapY >= 1 && dest->ubMapY <= 16)
		{
			if (shs.ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS)
			{
				const auto cb = sLastCallbackSector.find(shs.usID);
				const UINT32 destKey = (static_cast<UINT32>(dest->ubMapZ) << 16) | (static_cast<UINT32>(dest->ubMapY) << 8) | dest->ubMapX;
				if (cb == sLastCallbackSector.end() || cb->second != destKey)
					sfs.ShipmentStatus = SHIPMENT_INTRANSIT;
			}
			sfs.usDestinationID = 0;
			sfs.sReceiverID = (INT16)(POSTAL_SWEETSPOT_RECEIVER_TAG | ((dest->uiIndex == 7 ? 1 : 0) << 10) |
				((dest->ubMapY & 0x1F) << 5) | (dest->ubMapX & 0x1F));
		}
		else
		{
			if (shs.pDestination)
				sfs.usDestinationID = shs.pDestination->usID;
			else
			{
				const auto unresolved = sUnresolvedDestinationIDs.find(shs.usID);
				sfs.usDestinationID = (unresolved != sUnresolvedDestinationIDs.end()) ? unresolved->second : 0;
			}
			sfs.sReceiverID = shs.sReceiverID;
			if (shs.ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS)
			{
				const auto cb = sLastCallbackSector.find(shs.usID);
				if (cb != sLastCallbackSector.end())
				{
					const UINT32 cbX = cb->second & 0xFF;
					const UINT32 cbY = (cb->second >> 8) & 0xFF;
					const UINT32 cbZ = (cb->second >> 16) & 0xFF;
					if (cbX >= 1 && cbX <= 16 && cbY >= 1 && cbY <= 16 && cbZ <= 3)
						sfs.sReceiverID = (INT16)(POSTAL_CALLBACK_SECTOR_TAG | ((cbZ & 0x3) << 10) |
							((cbY & 0x1F) << 5) | (cbX & 0x1F));
				}
			}
		}
		sfs.sSenderID				= SHIPMENT(sli).sSenderID;
		sfs.ubDeliveryMethodIndex	= SHIPMENT(sli).pDestinationDeliveryInfo ? SHIPMENT(sli).pDestinationDeliveryInfo->ubParentDeliveryMethodIndex : 0;
		sfs.uiNumberOfPackages		= SHIPMENT(sli).ShipmentPackages.size();
		sfs.usID					= SHIPMENT(sli).usID;
		sfs.uiOrderDate				= SHIPMENT(sli).uiOrderDate;
		
		FileWrite(hFile, &sfs, sizeof(ShipmentSaveFileDataStruct), &uiBytesWritten);		
		if(uiBytesWritten != sizeof(ShipmentSaveFileDataStruct))
		{
			return FALSE;
		}

		for(int i = 0; i < (int)SHIPMENT(sli).ShipmentPackages.size(); i++)
		{
			memset(&sps, 0, sizeof(ShipmentPackageStruct));
			uiBytesWritten = 0;

			sps.bItemQuality	= SHIPMENT(sli).ShipmentPackages[i].bItemQuality;
			sps.ubNumber		= SHIPMENT(sli).ShipmentPackages[i].ubNumber;
			sps.usItemIndex		= SHIPMENT(sli).ShipmentPackages[i].usItemIndex;
			FileWrite(hFile, &sps, sizeof(ShipmentPackageStruct), &uiBytesWritten);
			if(uiBytesWritten != sizeof(ShipmentPackageStruct))
			{
				return FALSE;
			}
		}

		sli++;
	}

	return TRUE;
}

static BOOLEAN DestMapExists(UINT8 x, UINT8 y, UINT8 z)
{
	if (x < 1 || x > 16 || y < 1 || y > 16 || z > 16)
		return FALSE;
	CHAR8 bFile[260];
	const BOOLEAN savedAlternate = gfUseAlternateMap;
	gfUseAlternateMap = GetSectorFlagStatus(x, y, z, SF_USE_ALTERNATE_MAP);
	GetMapFileName(x, y, z, bFile, FALSE, TRUE);
	gfUseAlternateMap = savedAlternate;
	return MapExists((UINT8*)bFile);
}

static BOOLEAN DestHasFacility(UINT8 x, UINT8 y)
{
	return SectorHasXmlFacility(SECTOR(x, y));
}

static std::u16string FormatSectorDropName(UINT8 x, UINT8 y, bool isPrimary)
{
	std::u16string sector;
	sector += (CHAR16)(u'A' + y - 1);
	if (x >= 10) sector += (CHAR16)(u'0' + x / 10);
	sector += (CHAR16)(u'0' + x % 10);
	UINT8 town = GetTownIdForSector(x, y);
	if (town != BLANK_SECTOR && town < MAX_TOWNS && pTownNames[town][0])
	{
		std::u16string name;
		for (const CHAR16 *letter = pTownNames[town]; *letter; ++letter)
			name += static_cast<char16_t>(*letter);
		return name + u" (" + sector + u")";
	}
#if defined(GERMAN)
	return sector + (isPrimary ? u" (Abwurfzone)" : u" (Versorgungsabwurf)");
#elif defined(FRENCH)
	return sector + (isPrimary ? u" (Zone de largage)" : u" (Ravitaillement)");
#elif defined(POLISH)
	return sector + (isPrimary ? u" (Strefa zrzutu)" : u" (Zrzut zaopatrzenia)");
#elif defined(RUSSIAN)
	return sector + (isPrimary ? u" (Зона сброса)" : u" (Сброс снабжения)");
#else
	return sector + (isPrimary ? u" (Drop Zone)" : u" (Supply Drop)");
#endif
}

void CPostalService::SnapshotXmlDestinations(void)
{
	if (_fXmlDestinationsSnapshotted)
		return;
	_XmlDestinations = _Destinations;
	sXmlDeliveryInfos.clear();
	sXmlDeliveryInfos.reserve(_DeliveryMethods.size());
	for (const auto &method : _DeliveryMethods)
		sXmlDeliveryInfos.push_back(method.pDestinationDeliveryInfos ? *method.pDestinationDeliveryInfos : DestinationDeliveryInfoTable());
	_fXmlDestinationsSnapshotted = TRUE;
}

void CPostalService::ValidateAndRepairDestinations(bool shipmentsLoaded)
{
	(void)shipmentsLoaded;
	const UINT16 maxXmlID = MaxXmlDestinationID(_XmlDestinations);
	const auto setFallbackDeliveryInfo = [&](UINT16 id)
	{
		SetFallbackDeliveryInfo(_DeliveryMethods, _Shipments, _UsedDestinationIDList.size(), id);
	};
	const auto ensureGeneratedDropZone = [&](UINT16 id, UINT32 uiIndex, UINT8 x, UINT8 y, UINT32 gridNo, bool isPrimary)
	{
		if (id <= maxXmlID)
			return;
		EnsureGeneratedDropZone(_Destinations, _UsedDestinationIDList, id, uiIndex, x, y, gridNo, isPrimary);
		setFallbackDeliveryInfo(id);
	};
	auto repairShipments = [&]()
	{
		PDestinationStruct friendlyDest = NULL;
		for (auto &dest : _Destinations)
			if (DestMapExists(dest.ubMapX, dest.ubMapY, dest.ubMapZ) &&
				!StrategicMap[CALCULATE_STRATEGIC_INDEX(dest.ubMapX, dest.ubMapY)].fEnemyControlled) { friendlyDest = &dest; break; }
		for (auto &shipment : _Shipments)
		{
			if (shipment.pDestination != NULL)
				sUnresolvedDestinationIDs.erase(shipment.usID);
			else
			{
				const auto unresolved = sUnresolvedDestinationIDs.find(shipment.usID);
				if (unresolved != sUnresolvedDestinationIDs.end())
				{
					const auto restored = FindDestinationByID(_Destinations, unresolved->second);
					if (restored && DestMapExists(restored->ubMapX, restored->ubMapY, restored->ubMapZ))
					{
						shipment.pDestination = restored;
						sUnresolvedDestinationIDs.erase(unresolved);
					}
					else
						continue;
				}
			}
			const auto dest = shipment.pDestination;
			const bool destValid = dest && DestMapExists(dest->ubMapX, dest->ubMapY, dest->ubMapZ);
			if (destValid && shipment.pDestinationDeliveryInfo)
				continue;

			PDestinationStruct targetDest = destValid ? dest : (friendlyDest ? friendlyDest : dest);

			const size_t method = shipment.pDestinationDeliveryInfo
				? shipment.pDestinationDeliveryInfo->ubParentDeliveryMethodIndex : 0;
			const bool destinationChanged = shipment.pDestination != targetDest;
			if (destinationChanged && shipment.ShipmentStatus == SHIPMENT_DELAYED_AFTER_CALLBACKS)
			{
				shipment.ShipmentStatus = SHIPMENT_INTRANSIT;
				sLastCallbackSector.erase(shipment.usID);
			}
			shipment.pDestination = targetDest;
			const size_t repairMethod = (method < _DeliveryMethods.size() && _DeliveryMethods[method].pDestinationDeliveryInfos) ? method : 0;
			const UINT16 infoIndex = targetDest ? targetDest->usID : 0;
			if ((destinationChanged || !shipment.pDestinationDeliveryInfo) &&
				repairMethod < _DeliveryMethods.size() && _DeliveryMethods[repairMethod].pDestinationDeliveryInfos)
			{
				auto infos = _DeliveryMethods[repairMethod].pDestinationDeliveryInfos;
				if (infoIndex >= infos->size() || (infoIndex == 0 && infos->at(0).usDestinationFee == 0 && infos->at(0).bDaysAhead == 0))
					setFallbackDeliveryInfo(infoIndex);
				if (infoIndex < infos->size())
					shipment.pDestinationDeliveryInfo = &infos->at(infoIndex);
			}
		}
	};
	// Save loading calls this before reading its shipment list. Keep the live destinations
	// when either that save or the current game can still reference their IDs.
	const bool loadingSave = (gTacticalStatus.uiFlags & LOADING_SAVED_GAME) != 0;
	const bool canRestoreXml = _Shipments.empty() && (!loadingSave || !shipmentsLoaded);
	if (canRestoreXml)
	{
		for (size_t m = 0; m < _DeliveryMethods.size(); ++m)
			if (m < sXmlDeliveryInfos.size() && _DeliveryMethods[m].pDestinationDeliveryInfos)
				*_DeliveryMethods[m].pDestinationDeliveryInfos = sXmlDeliveryInfos[m];

		for (auto &dest : _Destinations)
		{
			if (dest.usID <= maxXmlID)
			{
				const auto xml = FindDestinationByID(_XmlDestinations, dest.usID);
				if (xml)
					dest = *xml;
			}
			else
			{
				dest.ubMapX = dest.ubMapY = dest.ubMapZ = 0;
				dest.sGridNo = 0;
				dest.fUseSweetspot = FALSE;
			}
		}
	}

	if (!canRestoreXml)
	{
		for (auto &dest : _Destinations)
		{
			if (dest.usID > maxXmlID || dest.ubMapX != 0 || dest.ubMapY != 0 || dest.ubMapZ != 0)
				continue;
			for (const auto &xml : _XmlDestinations)
				if (dest.usID == xml.usID && DestMapExists(xml.ubMapX, xml.ubMapY, xml.ubMapZ))
				{
					dest = xml;
					break;
				}
		}
	}

	unsigned validCount = 0;
	for (auto &dest : _Destinations)
	{
		if (dest.ubMapX == 0 && dest.ubMapY == 0 && dest.ubMapZ == 0)
			continue;

		const BOOLEAN valid = DestMapExists(dest.ubMapX, dest.ubMapY, dest.ubMapZ);
		if (valid)
		{
			++validCount;
		}
		else
		{
			dest.ubMapX = dest.ubMapY = dest.ubMapZ = 0;
			dest.sGridNo = 0;
			dest.fUseSweetspot = FALSE;
		}
	}
	if (validCount != 0) { repairShipments(); return; }

	UINT8 px, py, sx, sy;
	FindGeneratedDropSectors(px, py, sx, sy);
	if (px)
	{
		const UINT16 primaryId = (UINT16)(maxXmlID + 1);
		ensureGeneratedDropZone(primaryId, 2, px, py, GeneratedDropGrid(px, py, true), true);
		if (sx)
		{
			const UINT16 secondaryId = (UINT16)(maxXmlID + 2);
			ensureGeneratedDropZone(secondaryId, 7, sx, sy, 12880, false);
		}
	}
	repairShipments();
}

UINT16 CPostalService::AddDestination(UINT32 uiIndex, UINT8 ubMapX, UINT8 ubMapY, UINT8 ubMapZ, UINT32 sGridNo, STR16 pszName)
{
	UINT16	usNewID=1;
	// We need to find an ID first
	if(_UsedDestinationIDList.empty())	// No IDs assigned yet
	{
		_UsedDestinationIDList.push_back(FALSE);	// We're not using ID 0 to avoid confusion
		_UsedDestinationIDList.push_back(TRUE);		// This is the very first Destination so we use ID 1
	}
	else	// There are IDs assigned, let's see if there are any gaps
	{
		while(1)
		{
			if(usNewID == _UsedDestinationIDList.size() - 1)	// All IDs assigned, add a new one
			{
				usNewID++;
				_UsedDestinationIDList.push_back(TRUE);
				break;
			}

			if(!_UsedDestinationIDList[usNewID])	// Found an ID that is not assigned
			{
				_UsedDestinationIDList[usNewID] = TRUE;
				break;	
			}

			usNewID++;
		}
	}

	// Alright, we've found a suitable ID, let's add the destination
	DestinationStruct newDestination;

	newDestination.fUseSweetspot = FALSE;
	newDestination.sGridNo	=	sGridNo;
	for (const CHAR16 *letter = pszName; *letter; ++letter)
		newDestination.wstrName += static_cast<char16_t>(*letter);
	newDestination.uiIndex	=	uiIndex;
	newDestination.ubMapX	=	ubMapX;
	newDestination.ubMapY	=	ubMapY;
	newDestination.ubMapZ	=	ubMapZ;
	newDestination.usID		=	usNewID;

	_Destinations.push_back(newDestination);

	return usNewID;
}

RefToDestinationList CPostalService::LookupDestinationList(void) const
{
	return _Destinations;
}

UINT16 CPostalService::RemoveDestination(UINT16 usDestinationID)
{
	if( _Destinations.empty() || usDestinationID >= _UsedDestinationIDList.size() || _UsedDestinationIDList[usDestinationID] == FALSE )
	{
		// ID is not in use or unknown or the list is actually empty
		Assert(0);
		return 0;
	}
	// ID  is known and in use
	_Destinations.sort(DESTINATION_LIST_ASCENDING);
	DestinationList::iterator dli = _Destinations.begin();

	while( ( (RefToDestinationStruct)*dli ).usID != usDestinationID )
		dli++;

	_Destinations.erase(dli);
	_UsedDestinationIDList[usDestinationID] = FALSE;

	// TO-DO: Add some lines to check and clean up the used destination ID list, i.e. remove empty elements at the end of the list

	return usDestinationID;
}

// WANNE: This method returns, if a given sector (x, y, z) is a shipment destination sector
BOOLEAN CPostalService::IsSectorAShipmentSector(UINT8 ubMapX, UINT8 ubMapY, UINT8 ubMapZ)
{
	BOOLEAN isShipmentSector = FALSE;

	vector<PDestinationStruct> destinations;
	auto dli = LookupDestinationList().begin();

	while (dli != LookupDestinationList().end())
	{
		destinations.push_back(&DESTINATION(dli));
		dli++;
	}

	for (unsigned int i = 0; i < destinations.size(); i++)
	{
		PDestinationStruct destStruct = destinations.at(i);
		if (destStruct)
		{
			if (destStruct->ubMapX == ubMapX &&
				destStruct->ubMapY == ubMapY &&
				destStruct->ubMapZ == ubMapZ)
			{
				isShipmentSector = TRUE;
				break;
			}
		}
	}

	return isShipmentSector;
}

UINT16 CPostalService::GetShipmentCount(SHIPMENT_STATUS TargetedShipmentStatus)
{
	if(_Shipments.empty())
	{
		return 0;
	}

	auto sli = _Shipments.begin();
	
	UINT16 usCnt=0;
	while(sli != _Shipments.end())
	{
		usCnt += (TargetedShipmentStatus == SHIPMENT_INTRANSIT
			? IsShipmentInTransit(SHIPMENT(sli).ShipmentStatus)
			: SHIPMENT(sli).ShipmentStatus == TargetedShipmentStatus);
		sli++;
	}
	return usCnt;
}

RefToShipmentList CPostalService::LookupShipmentList(void) const
{
	return (RefToShipmentList)_Shipments;
}

RefToDestinationStruct CPostalService::GetDestination(UINT16 usDestinationID) const
{
	if(	usDestinationID >= _UsedDestinationIDList.size() ||
		!_UsedDestinationIDList[usDestinationID])
	{
		Assert(0);
		return DESTINATION(_Destinations.end());
	}

	DestinationList::const_iterator dli = _Destinations.begin();

	while(DESTINATION(dli).usID != usDestinationID)
	{
		if(dli == _Destinations.end())
		{
			Assert(0);
			return DESTINATION(_Destinations.end());
		}
		dli++;
	}

	return DESTINATION(dli);
}

UINT8 CPostalService::AddDeliveryMethod(STR16 pszDescription)
{
	DeliveryMethodStruct dms;

	dms.wstrDescription = pszDescription;
	dms.pDestinationDeliveryInfos = new DestinationDeliveryInfoTable;

	_DeliveryMethods.push_back(dms);

	return _DeliveryMethods.size() - 1;
}

UINT16 CPostalService::SetDestinationDeliveryInfo(UINT8 ubDeliveryMethodIndex, UINT32 uiDestinationIndex, UINT16 usDestinationFee, INT8 bDaysAhead)
{
	if( (ubDeliveryMethodIndex > _DeliveryMethods.size() - 1) )
	{
		Assert(0);
		return 0;
	}

	_DeliveryMethods[ubDeliveryMethodIndex].pDestinationDeliveryInfos->resize(_UsedDestinationIDList.size());

	_Destinations.sort(DESTINATION_LIST_ASCENDING);

	auto dli = _Destinations.begin();

	while( DESTINATION(dli).uiIndex != uiDestinationIndex)
	{
		if(dli == _Destinations.end() )
		{
			Assert(0);
			return 0;	// No destination with the specified index found
		}
		dli++;
	}

	_DeliveryMethods[ubDeliveryMethodIndex].pDestinationDeliveryInfos->at(DESTINATION(dli).usID).ubParentDeliveryMethodIndex = ubDeliveryMethodIndex;
	_DeliveryMethods[ubDeliveryMethodIndex].pDestinationDeliveryInfos->at(DESTINATION(dli).usID).usDestinationFee = usDestinationFee;
	_DeliveryMethods[ubDeliveryMethodIndex].pDestinationDeliveryInfos->at(DESTINATION(dli).usID).bDaysAhead = bDaysAhead;
	
	return uiDestinationIndex;
}

UINT16 CPostalService::GetDestinationFee(UINT8 ubDeliveryMethodIndex, UINT16 usDestinationID)
{
	if(_UsedDestinationIDList.empty() || 
		usDestinationID >= _UsedDestinationIDList.size() ||
		!_UsedDestinationIDList[usDestinationID] ||
		ubDeliveryMethodIndex >= _DeliveryMethods.size())
	{
		Assert(0);
		return 0;
	}

	return _DeliveryMethods[ubDeliveryMethodIndex].pDestinationDeliveryInfos->at(usDestinationID).usDestinationFee;
}

RefToDestinationStruct CPostalService::_GetDestination(UINT16 usDestinationID)
{
	if(	usDestinationID >= _UsedDestinationIDList.size() ||
		!_UsedDestinationIDList[usDestinationID])
	{
		Assert(0);
		return DESTINATION(_Destinations.end());
	}

	auto dli = _Destinations.begin();

	while(DESTINATION(dli).usID != usDestinationID)
	{
		if(dli == _Destinations.end())
		{
			Assert(0);
			return DESTINATION(_Destinations.end());
		}
		dli++;
	}

	return DESTINATION(dli);
}
