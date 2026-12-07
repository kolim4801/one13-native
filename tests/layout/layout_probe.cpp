// JA2 Native Port: save-layout probe (S-3, DECISIONS D-023).
// Not part of the game build. tools/layout-oracle.sh compiles this file with
// clang -fsyntax-only -Xclang -fdump-record-layouts for the Windows reference ABI
// (i686-pc-windows-msvc, the ABI of the r7609 ja2.exe) and for the native target,
// then compares the sizes and field offsets of every struct listed in JA2N_SAVE_STRUCTS.
// Headers are the ones SaveLoadGame.cpp uses (non-precompiled branch).
	#include "Types.h"
	#include "Soldier Profile.h"
	#include "FileMan.h"
	#include <string.h>
	#include <stdio.h>
	#include "DEBUG.H"
	#include "Overhead.h"
	#include "Keys.h"
	#include "finances.h"
	#include "history.h"
	#include "files.h"
	#include "laptop.h"
	#include "INIReader.h"
	#include "email.h"
	#include "strategicmap.h"
	#include "Game Events.h"
	#include "Game Clock.h"
	#include "Soldier Create.h"
	#include "worlddef.h"
	#include "LaptopSave.h"
	#include "strategicmap.h"
	#include "Queen Command.h"
	#include "SaveLoadGame.h"
	#include "Tactical Save.h"
	#include "Squads.h"
	#include "environment.h"
	#include "lighting.h"
	#include "Strategic Movement.h"
	#include "strategic.h"
	#include "Isometric Utils.h"
	#include "Quests.h"
	#include "opplist.h"
	#include "message.h"
	#include "NPC.h"
	#include "Merc Hiring.h"
	#include "SaveLoadScreen.h"
	#include "GameVersion.h"
	#include "GameSettings.h"
	#include "Music Control.h"
	#include "Options Screen.h"
	#include "ai.h"
	#include "renderworld.h"
	#include "SmokeEffects.h"
	#include "random.h"
	#include "Map Screen Interface.h"
	#include "Map Screen Interface Border.h"
	#include "Map Screen Interface Bottom.h"
	#include "Interface.h"
	#include "Map Screen Helicopter.h"
	#include "environment.h"
	#include "Arms Dealer Init.h"
	#include "Tactical Placement GUI.h"
	#include "Strategic Mines.h"
	#include "Strategic Town Loyalty.h"
	#include "Vehicles.h"
	#include "Merc Contract.h"
	#include "Bullets.h"
	#include "Air Raid.h"
	#include "physics.h"
	#include "Strategic Pathing.h"
	#include "TeamTurns.h"
	#include "Explosion Control.h"
	#include "Creature Spreading.h"
	#include "Strategic Status.h"
	#include "PreBattle Interface.h"
	#include "Boxing.h"
	#include "Strategic AI.h"
	#include "Map Screen Interface Map.h"
	#include "Meanwhile.h"
	#include "Dialogue Control.h"
	#include "Text.h"
	#include	"Map Screen Interface.h"
	#include	"LightEffects.h"
	#include "HelpScreen.h"
	#include "BobbyRMailOrder.h"
	#include "PMC.h"
	#include "PostalService.h"
	#include "DynamicDialogue.h"
	#include "himage.h"
	#include "Animated ProgressBar.h"
	#include "MercTextBox.h"
	#include "Render Dirty.h"
	#include "Map Information.h"
	#include "Interface Items.h"
	#include "Civ Quotes.h"
	#include "Scheduling.h"
	#include "Animation Data.h"
	#include "Game Init.h"
	#include "Cheats.h"
	#include "Strategic Event Handler.h"
	#include "Interface Panels.h"
	#include "interface Dialogue.h"
	#include "Assignments.h"
	#include "Interface Items.h"
	#include "ShopKeeper Interface.h"
	#include "PostalService.h"
	#include "MilitiaSquads.h"
	#include "Facilities.h"
	#include "Town Militia.h"
	#include "Items.h"
	#include "Encyclopedia_new.h"
	#include "CampaignStats.h"		// added by Flugente
	#include "DynamicDialogue.h"	// added by Flugente
	#include "PMC.h"				// added by Flugente
#include		"BobbyR.h"
#include		"IMP Portraits.h"
#include		"Loading Screen.h"
#include		"Interface Utils.h"
#include		"Squads.h"
#include		"IMP Confirm.h"
#include "Enemy Soldier Save.h"
#include "BobbyRMailOrder.h"
#include "mercs.h"
#include "INIReader.h"
#include "mercs.h"
#include "Soldier Profile.h"
#include "LuaInitNPCs.h"
#include "Vehicles.h"
#include "BriefingRoom_Data.h"
#include "Map Screen Interface Map Inventory.h"//dnl ch51 081009
#include "Sys Globals.h"//dnl ch74 201013
#include "Ambient Control.h"		// added by Flugente for HandleNewSectorAmbience(...)
#include "Rotting Corpses.h"
#include "SaveLoadMap.h"
#include "Ambient Types.h"
#include "Structure Internals.h"
#include "Strategic Mines.h"
#include "Handle Items.h"
#include "Campaign Types.h"
#include "Soldier Control.h"
#include "soldier profile type.h"
#include "physics.h"
#include "Arms Dealer Init.h"
#include "ShopKeeper Interface.h"
#include "World Items.h"
#include "Item Types.h"
#include "CampaignStats.h"

// Structs written to or read from saves/maps as raw images (FileWrite/FileRead with sizeof).
#define JA2N_SAVE_STRUCTS(X) \
	X(SAVED_GAME_HEADER) X(GAME_OPTIONS) X(SOLDIERTYPE) X(MERCPROFILESTRUCT) X(OBJECTTYPE) \
	X(WORLDITEM) X(GROUP) X(PLAYERGROUP) X(WAYPOINT) X(ENEMYGROUP) X(STRATEGICEVENT) \
	X(SECTORINFO) X(UNDERGROUND_SECTORINFO) X(STRATEGIC_STATUS) X(TOWN_LOYALTY) \
	X(MINE_STATUS_TYPE) X(HEAD_MINER_TYPE) X(GARRISON_GROUP) X(PATROL_GROUP) X(ARMY_COMPOSITION) \
	X(VEHICLETYPE) X(CONTRACT_NEWAL_LIST_NODE) X(ROTTING_CORPSE_DEFINITION) X(MEANWHILE_DEFINITION) \
	X(KEY_ON_RING) X(KEY) X(DOOR) X(DOOR_STATUS) X(SMOKEEFFECT) X(LIGHTEFFECT) X(LIGHT_NODE) \
	X(LIGHT_SPRITE) X(BULLET) X(EXPLOSIONTYPE) X(BASIC_SOLDIERCREATE_STRUCT) X(MODIFY_MAP) \
	X(AMBIENTDATA_STRUCT) X(STRUCTURE_FILE_HEADER) \
	X(REAL_OBJECT) X(MERCPROFILEGEAR) X(DEALER_SPECIAL_ITEM) X(INVENTORY_IN_SLOT) X(SOLDIERCREATE_STRUCT) \
	X(LBENODE) X(ObjectData) X(StackedObjectData) X(Incident_Stats) X(Campaign_Stats) \
	X(LaptopSaveInfoStruct) X(LIFE_INSURANCE_PAYOUT) X(BobbyRayOrderStruct) X(NewBobbyRayOrderStruct) \
	X(PMCGlobalData) X(PMCReinforcesHireEvent) X(STRUCT_Records) X(SavedEmailStruct) \
	X(ShipmentListSaveFileDataHeaderStruct) X(ShipmentPackageStruct) X(ShipmentSaveFileDataStruct) \
	X(TacticalStatusType) X(NPCQuoteInfo) X(ExplosionQueueElement) X(AssociatedMineSector) \
	X(DynamicOpinionSpeechEvent) X(DynamicOpinionSpeechEvent_EventData) X(SGPPaletteEntry) X(PathSt)

// Save structs defined inside a .cpp (not visible here): tools/layout-oracle.sh probes them by
// compiling '<file>.cpp + JA2N_PROBE(T)'. Listed for the report only; never expanded in this file.
#define JA2N_SAVE_STRUCTS_IN_CPP(X) X(GENERAL_SAVE_INFO) X(AIR_RAID_SAVE_STRUCT) X(TEAM_TURN_SAVE_STRUCT) X(StringSaveStruct)

// Each struct is wrapped so that clang dumps its layout under a unique name (typedef names of
// tagged or anonymous structs are not printed); sizeof forces the layout.
#define JA2N_PROBE(T) struct ja2n_wrap_##T { T v; }; extern const unsigned int ja2n_sizeof_##T = sizeof(ja2n_wrap_##T);
JA2N_SAVE_STRUCTS(JA2N_PROBE)
