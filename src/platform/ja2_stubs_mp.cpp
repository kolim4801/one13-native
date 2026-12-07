// ja2_stubs_mp.cpp - native build with JA2_NO_MULTIPLAYER (BACKLOG A-8, D-018).
// Multiplayer/*.cpp (RakNet) and the MP*Screen.cpp lobby screens are not compiled. This file defines
// the globals and entry points the single-player code still references, with values that mean
// "not networked": every MP flag false/0 and every send_* a no-op, so single-player paths run unchanged.
#include "builddefines.h"
#include "Types.h"
#include "connect.h"
#include "MPJoinScreen.h"
#include "screenids.h"
#include "random.h"
#include <vector>

// ---- globals from Multiplayer/client.cpp and server.cpp (values: MP inactive)
bool isOwnTeamWipedOut = false, is_connected = false, is_connecting = false, is_client = false,
     is_server = false, is_networked = false, is_host = false, recieved_settings = false,
     recieved_transfer_settings = false, is_game_started = false, allowlaptop = false,
     auto_retry = false, getReal = false;
INT16 serverSyncClientsDirectory = 0;
int CLIENT_NUM = 0 /* PLAYER_TEAM_TIMER_SEC_PER_TICKS: Interface.cpp */, giNumTries = 0;
UINT8 gEnemyEnabled, gCreatureEnabled, gMilitiaEnabled, gCivEnabled, cMaxClients, cSameMercAllowed,
      cGameType, netbTeam, ubID_prefix, gRandomStartingEdge, gRandomMercs, gMaxEnemiesEnabled,
      cAllowMercEquipment, cMaxMercs, cWeaponReadyBonus, cDisableSpectatorMode, cDisableMorale;
FLOAT cDamageMultiplier = 1.0f;
STRING512 gCurrentTransferFilename;
INT32 gCurrentTransferBytes = 0, gTotalTransferBytes = 0;
UINT32 crate_usMapPos = 0;
char client_names[4][30];
int client_ready[4], client_teams[4], client_edges[5], client_downloading[4], client_progress[4];
char cServerName[30];
player_stats gMPPlayerStats[5];
BOOLEAN fClientReceivedAllFiles = FALSE;
int numreadyteams = 0;
int readyteamreg[10];
BOOLEAN gfInChatBox = FALSE; // MPChatScreen.cpp
// Same table as Multiplayer/client.cpp; turn-bar team names are also shown in single player.
CHAR16 TeamNameStrings[][30] =
{
	u"You", u"AI", u"Creature", u"Militia", u"Civilian", u"Player_Plan",
	u"Client #1", u"Client #2", u"Client #3", u"Client #4",
};

// ---- functions (signatures as defined in Multiplayer/client.cpp / server.cpp)
// lockui(): defined in Tactical Placement GUI.cpp
void start_battle(void) {}
void grid_display(void) {}
void send_loaded(void) {}
void send_donegui(UINT8) {}
UINT8 numenemyLAN(UINT8, UINT8) { return 0; }
void client_packet(void) {}
void server_packet(void) {}
void NetworkAutoStart() {}
void server_disconnect(void) {}
void client_disconnect(void) {}
void send_path(SOLDIERTYPE *, INT32, UINT16, BOOLEAN, BOOLEAN) {}
void send_stance(SOLDIERTYPE *, UINT8) {}
void send_dir(SOLDIERTYPE *, UINT16) {}
void send_fire(SOLDIERTYPE *, INT32) {}
void send_hit(EV_S_WEAPONHIT *) {}
void send_bullet(BULLET *, UINT16) {}
void send_hire(UINT8, UINT8, INT16, BOOLEAN) {}
void send_dismiss(UINT8) {}
void send_gui_pos(SOLDIERTYPE *, FLOAT, FLOAT) {}
void send_gui_dir(SOLDIERTYPE *, UINT16) {}
void send_EndTurn(UINT8) {}
void send_AI(SOLDIERCREATE_STRUCT *, UINT8 *) {}
void send_stop(EV_S_STOP_MERC *) {}
void send_interrupt(SOLDIERTYPE *) {}
void send_grenade(OBJECTTYPE *, float, float, float, float, float, float, float, UINT32, UINT8, UINT8, UINT32, INT32, bool) {}
void send_grenade_result(float, float, float, INT32, UINT8, INT32, bool) {}
void send_plant_explosive(UINT8, UINT16, UINT8, UINT16, UINT32, UINT8, UINT32) {}
void send_detonate_explosive(UINT32, UINT8) {}
void send_spreadeffect(INT32, UINT8, UINT16, UINT8, BOOLEAN, INT8, INT32) {}
void send_newsmokeeffect(INT32, UINT16, INT8, UINT8, INT32) {}
void send_gasdamage(SOLDIERTYPE *, UINT16, INT16, BOOLEAN, INT16, INT16, UINT8) {}
void send_explosivedamage(UINT8, UINT8, INT32, INT16, INT16, UINT32, UINT16, INT16) {}
void send_disarm_explosive(UINT32, UINT32, UINT8) {}
void OpenChatMsgBox(void) {}
void send_mapchange() {}
void send_teamchange(int) {}
void send_edgechange(int) {}
bool can_teamchange() { return false; }
bool can_edgechange() { return false; }
void game_over(void) {}
// declared ad hoc by their callers
void teamwiped(void) {}
void kick_player(void) {}
void overide_turn(void) {}
BOOLEAN check_status(void) { return FALSE; }
void intAI(SOLDIERTYPE *) {}
void startCombat(UINT8) {}
void end_interrupt(BOOLEAN) {}
void sendRT(void) {}
void send_door(SOLDIERTYPE *, INT32, BOOLEAN) {}
void send_death(SOLDIERTYPE *) {}
void send_heal(SOLDIERTYPE *) {}
void send_changestate(EV_S_CHANGESTATE *) {}
void send_fireweapon(EV_S_FIREWEAPON *) {}
void send_hitstruct(EV_S_STRUCTUREHIT *) {}
void send_hitwindow(EV_S_WINDOWHIT *) {}
void send_miss(EV_S_MISS *) {}
void UpdateSoldierToNetwork(SOLDIERTYPE *) {}

// ---- MP screens (Screens.cpp table): never entered natively; fall back to the main menu
#define JA2_MP_SCREEN_STUB(n) \
	UINT32 n##ScreenInit(void) { return TRUE; } \
	UINT32 n##ScreenHandle(void) { return MAINMENU_SCREEN; } \
	UINT32 n##ScreenShutdown(void) { return TRUE; }
JA2_MP_SCREEN_STUB(MPChat)
JA2_MP_SCREEN_STUB(MPConnect)
JA2_MP_SCREEN_STUB(MPHost)
JA2_MP_SCREEN_STUB(MPJoin)
JA2_MP_SCREEN_STUB(MPScore)

// Same as MPJoinScreen.cpp; sgp.cpp uses it outside multiplayer.
void CUniqueServerId::uniqueRandomString(vfs::String& str)
{
	std::vector<wchar_t> r(30, 0);
	int pos = 0;
	for (int block = 0; block < 5; ++block)
	{
		for (int i = 0; i < 5; ++i)
		{
			int c = Random(36);
			r[pos++] = (wchar_t)(c < 10 ? c + L'0' : c - 10 + L'A');
		}
		r[pos++] = L'-';
	}
	str.r_wcs().assign(&r[0], 29);
}
