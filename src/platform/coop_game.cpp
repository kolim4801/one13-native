// JA2 Native Port: co-op save companion <save>.coopmeta (BACKLOG CO-12, D-037c; format in coop.h). Own code.
// SaveGame success: with co-op on, players/holder/owners are written next to the save, stamped with the save hash
// like <save>.ngplus (a stale companion never applies to another save); with co-op off a leftover is removed.
// LoadSavedGame success: with co-op on, a matching companion restores them; none (or another save's) resets the
// owners (every merc defaults to the holder). With co-op off it is ignored. The .sav itself is never touched.
#include "Types.h"
#include "FileMan.h"
#include "Overhead.h"
#include "Soldier macros.h"
#include "Interface Control.h"
#include "Interface.h"
#include "Interface Items.h"
#include "Interface Panels.h"
#include "Tactical Placement GUI.h"
#include "overhead map.h"
#include "Map Information.h"
#include "worlddef.h"
#include "GameSettings.h"
#include "Squads.h"
#include "screenids.h"
#include "local.h"
#include "coop.h"
#include "pad_mapper.h"
#include <algorithm>
#include <cstdio>
#include <string>

std::string save_stamp(const char *save);                             // ngplus_game.cpp: "# save=<hash>\n"
bool write_text(const char *save, const char *suffix, const std::string &text);  // ngplus_game.cpp
ja2n::coop::Arbiter *ja2n_coop_arbiter();                             // pad.cpp: nullptr while co-op is off
void ja2n_coop_rebind();                                                // pad.cpp: bind open pads to reserved slots
int ja2n_coop_take_pending_select();

namespace {
std::string companion(const char *save) { return std::string(save) + ".coopmeta"; }
int pending_select = 0;
bool in_game_seats = false;

void clear_pending_select() {
  ja2n_coop_take_pending_select();
  pending_select = 0;
}
}  // namespace

bool ja2n_coop_after_save(const char *save) {
  ja2n::coop::Arbiter *a = ja2n_coop_arbiter();
  if (!save) return !a;
  const std::string c = companion(save);
  if (!a) {
    try {
      if (!FileExistsNoDB((STR)c.c_str()) || FileDelete((STR)c.c_str())) return true;
    } catch (...) {
      // VFS can throw when deleting the underlying file fails.
    }
    fprintf(stderr, "[ja2n] coop: cannot remove stale %s\n", c.c_str());
    return false;
  }
  std::string st = save_stamp(save);
  ja2n::coop::Meta m = a->save_meta();
  const std::string records = "# records=" + std::to_string(m.players.size() + m.owners.size()) + "\n";
  if (st.empty() || !write_text(save, ".coopmeta", st + records + ja2n::coop::write_meta(m))) {
    fprintf(stderr, "[ja2n] coop: writing %s FAILED (owners not saved)\n", c.c_str());
    return false;
  }
  fprintf(stderr, "[ja2n] coop: %s saved (%zu players, holder P%d, %zu owners)\n", c.c_str(), m.players.size(), m.holder, m.owners.size());
  return true;
}

void ja2n_coop_loading(int on);  // pad.cpp (CO-8)
void ja2n_coop_after_load(const char *save) {
  clear_pending_select();
  ja2n_coop_loading(0);
  ja2n::coop::Arbiter *a = ja2n_coop_arbiter();
  if (!a || !save) return;
  std::string c = companion(save), st = save_stamp(save), t, err, warn;
  HWFILE f = FileExistsNoDB((STR)c.c_str()) ? FileOpen((STR)c.c_str(), FILE_ACCESS_READ, FALSE) : 0;
  bool ok = false;
  if (f) {
    UINT32 n = FileGetSize(f), got = 0;
    if (n > 0 && n <= 64 * 1024) {
      t.assign(n, 0);
      ok = FileRead(f, &t[0], n, &got) && got == n;
    }
    FileClose(f);
  }
  ja2n::coop::Meta m;
  if (!f) fprintf(stderr, "[ja2n] coop: no %s, owners reset\n", c.c_str());
  else if (!ok || st.empty() || t.compare(0, st.size(), st)) fprintf(stderr, "[ja2n] coop: %s belongs to another save, owners reset\n", c.c_str());
  else if (!ja2n::coop::parse_meta(t, &m, &err, &warn)) fprintf(stderr, "[ja2n] coop: %s unreadable (%s), owners reset\n", c.c_str(), err.c_str());
  else {
    if (!warn.empty()) fprintf(stderr, "[ja2n] coop: %s: %s\n", c.c_str(), warn.c_str());
    int r = a->load_meta(m, in_game_seats, true);
    in_game_seats = true;
    ja2n_coop_rebind();
    fprintf(stderr, "[ja2n] coop: %s restored (%zu players, %d reserved, holder P%d, %zu owners)\n", c.c_str(), m.players.size(), r, a->holder(), a->owner_count());
    return;
  }
  ja2n::coop::Meta none; none.holder = a->holder();
  a->load_meta(none, true, true);  // also drops slots reserved for an earlier save
  in_game_seats = true;
  ja2n_coop_rebind();
}

// New game (InitNewGame): owners and slots reserved for a loaded save belong to that game, not to the new one.
void ja2n_coop_new_game() {
  clear_pending_select();
  ja2n::coop::Arbiter *a = ja2n_coop_arbiter();
  if (!a) return;
  size_t n = a->owner_count();
  ja2n::coop::Meta none; none.holder = a->holder();
  a->load_meta(none);
  in_game_seats = true;
  if (n) fprintf(stderr, "[ja2n] coop: new game, %zu owners reset\n", n);
}

// CO-9 (pad.cpp polls it): an enemy/AI team acts in turn-based combat, so every co-op pad is locked. The current team
// follows interrupts (StartInterrupt/EndInterrupt set it), so a player interrupt unlocks and its end locks again.
// Only on the tactical screen (flags can stay set after leaving it) and not while an NPC talks (talk panel answers).
extern UINT32 guiCurrentScreen;

namespace {
bool mapper_merc(const SOLDIERTYPE *soldier) {
  return soldier && soldier->bActive && soldier->bTeam == gbPlayerNum && soldier->stats.bLife > 0 &&
         soldier->ubProfile != NO_PROFILE && soldier->ubProfile <= 254 &&
         !(soldier->flags.uiStatusFlags & (SOLDIER_DEAD | SOLDIER_VEHICLE));
}

bool mapper_check_merc(int profile, bool tactical, bool *selected) {
  if (guiCurrentScreen != OPTIONS_SCREEN) return false;
  const UINT32 flags = gTacticalStatus.uiFlags;
  if (flags & LOADING_SAVED_GAME) return false;
  if (tactical && ((flags & ENGAGED_IN_CONV) || (guiTacticalInterfaceFlags & INTERFACE_SHOPKEEP_INTERFACE) ||
      ((flags & TURNBASED) && (flags & INCOMBAT) && gTacticalStatus.ubCurrentTeam != gbPlayerNum)))
    return false;
  for (int id = 0; id < TOTAL_SOLDIERS; ++id) {
    const auto *soldier = MercPtrs[id];
    if (mapper_merc(soldier) && soldier->ubProfile == profile) {
      *selected = tactical && id == gusSelectedSoldier;
      return true;
    }
  }
  return false;
}
}  // namespace

Ja2nPadMapperTeam ja2n_coop_mapper_team(bool tactical) {
  Ja2nPadMapperTeam result;
  if (!ja2n_coop_arbiter()) return result;
  result.tactical = tactical;
  result.can_change = mapper_check_merc;
  for (int id = 0; id < TOTAL_SOLDIERS; ++id) {
    auto *soldier = MercPtrs[id];
    if (mapper_merc(soldier))
      result.mercs.push_back({soldier->ubProfile, soldier->GetName()});
  }
  return result;
}

int ja2n_coop_ai_turn() {
  const UINT32 f = gTacticalStatus.uiFlags;
  if (guiCurrentScreen != GAME_SCREEN || (f & ENGAGED_IN_CONV)) return 0;
  return (f & TURNBASED) && (f & INCOMBAT) && gTacticalStatus.ubCurrentTeam != gbPlayerNum;
}

// CO-10-Rest: owner colours on the merc rings/health bars. coop.h's merc_marks() turns positions into
// rects; this collects the owned, on-screen mercs of the player team (sdl_win.cpp calls it per present, on
// the same thread as the game loop, so the positions match the frame being presented). Only on the tactical
// screen; 0 marks in pass-through play (no merc is owned then, so this falls out by itself).
extern void GetSoldierScreenPos(SOLDIERTYPE *pSoldier, INT16 *psScreenX, INT16 *psScreenY);
extern void GetSoldierAnimOffsets(SOLDIERTYPE *pSoldier, INT16 *sOffsetX, INT16 *sOffsetY);  // Soldier Find.h
extern INT16 gsVIEWPORT_START_X, gsVIEWPORT_START_Y, gsVIEWPORT_END_X, gsVIEWPORT_END_Y;  // renderworld.cpp
extern INT16 sTEAMFacesXY[NUMBER_OF_SOLDIERS_PER_SQUAD * 2];
extern int TM_FACE_WIDTH, TM_FACE_HEIGHT;
int ja2n_coop_marks(ja2n::coop::Mark *out, int max) {
  ja2n::coop::Arbiter *a = ja2n_coop_arbiter();
  if (!out || max < 2 || !a || guiCurrentScreen != GAME_SCREEN || !gfWorldLoaded ||
      (guiTacticalInterfaceFlags & INTERFACE_SHOPKEEP_INTERFACE) || gfTacticalPlacementGUIActive)
    return 0;
  int x0 = std::max<int>(0, gsVIEWPORT_START_X);
  int y0 = std::max<int>(0, gsVIEWPORT_START_Y);
  int x1 = std::min<int>(SCREEN_WIDTH, gsVIEWPORT_END_X);
  int panel_top = gsCurInterfacePanel == SM_PANEL ? INV_INTERFACE_START_Y : INTERFACE_START_Y;
  int y1 = std::min<int>(gsVIEWPORT_END_Y, panel_top);
  int n = 0;
  const bool draw_boot_pips = !InOverheadMap();
  for (int i = 0; draw_boot_pips && x0 < x1 && y0 < y1 && i < TOTAL_SOLDIERS && n <= max - 2; ++i) {
    SOLDIERTYPE *s = &Menptr[i];
    if (!s->bActive || !s->bInSector || s->bTeam != gbPlayerNum || s->stats.bLife <= 0 ||
        (s->flags.uiStatusFlags & (SOLDIER_DEAD | SOLDIER_OFF_MAP))) continue;
    int pl = a->owner(s->ubProfile);
    if (!pl) continue;  // unassigned mercs get no mark (CO-8: normal in pass-through and until first select)
    // GetSoldierScreenPos adds the sprite/animation offsets; subtract them so the boot pip sits at the feet anchor.
    INT16 fx = 0, fy = 0, ox = 0, oy = 0;
    GetSoldierScreenPos(s, &fx, &fy);
    GetSoldierAnimOffsets(s, &ox, &oy);
    int c = ja2n::coop::merc_marks(pl, fx - ox, fy - oy, 0, 0, out + n, max - n);
    n += ja2n::coop::clip_marks(out + n, c, x0, y0, x1, y1);
  }
  if (gsCurInterfacePanel == TEAM_PANEL) {
    int limit = (int)gGameOptions.ubSquadSize;
    if (limit > NUM_TEAM_SLOTS) limit = NUM_TEAM_SLOTS;
    if (limit > NUMBER_OF_SOLDIERS_PER_SQUAD) limit = NUMBER_OF_SOLDIERS_PER_SQUAD;
    for (int slot = 0; slot < limit && n <= max - 2; ++slot) {
      if (!gTeamPanel[slot].fOccupied || gTeamPanel[slot].ubID == NOBODY || gTeamPanel[slot].ubID >= TOTAL_SOLDIERS) continue;
      SOLDIERTYPE *s = MercPtrs[gTeamPanel[slot].ubID];
      if (!s || !s->bActive || s->bTeam != gbPlayerNum) continue;
      int pl = a->owner(s->ubProfile);
      if (!pl) continue;
      int c = ja2n::coop::portrait_marks(pl, sTEAMFacesXY[slot * 2], sTEAMFacesXY[slot * 2 + 1], TM_FACE_WIDTH, TM_FACE_HEIGHT, out + n, max - n);
      n += ja2n::coop::clip_marks(out + n, c, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    }
  }
  return n;
}

// Deferred tactical selection after pad hand-over / holder disconnect (pad.cpp -> GameLoop()).
void ja2n_coop_tick() {
  if (int request = ja2n_coop_take_pending_select()) pending_select = request;
  int pl = pending_select;
  if (!pl) return;
  ja2n::coop::Arbiter *a = ja2n_coop_arbiter();
  if (!a || a->pass_through() || a->holder() != pl) {
    pending_select = 0;
    return;
  }
  if (a->dialog()) return;
  const UINT32 f = gTacticalStatus.uiFlags;
  if (guiCurrentScreen != GAME_SCREEN) {
    pending_select = 0;
    return;
  }
  if ((f & ENGAGED_IN_CONV) || (guiTacticalInterfaceFlags & INTERFACE_SHOPKEEP_INTERFACE) || ja2n_coop_ai_turn())
    return;
  if (!gfWorldLoaded || InOverheadMap() || gfTacticalPlacementGUIActive || gpItemPointer != NULL ||
      InItemDescriptionBox() || InItemStackPopup() || InKeyRingPopup())
    return;
  pending_select = 0;
  auto eligible = [&](SOLDIERTYPE *s) {
    return s && OK_CONTROLLABLE_MERC(s) && OK_INTERRUPT_MERC(s) &&
           !(s->flags.uiStatusFlags & (SOLDIER_DEAD | SOLDIER_OFF_MAP | SOLDIER_VEHICLE)) &&
           !s->bCollapsed && !s->bBreathCollapsed && a->owner(s->ubProfile) == pl;
  };
  if (gusSelectedSoldier != NOBODY) {
    if (gusSelectedSoldier >= TOTAL_SOLDIERS || !MercPtrs[gusSelectedSoldier] ||
        eligible(MercPtrs[gusSelectedSoldier])) return;
  }
  UINT16 best = NOBODY;
  bool in_combat = (f & INCOMBAT) != 0;
  for (int i = 0; i < TOTAL_SOLDIERS; ++i) {
    SOLDIERTYPE *s = MercPtrs[i];
    if (!eligible(s)) continue;
    if (best == NOBODY) best = i;
    if (!in_combat || s->bActionPoints > 0) { best = i; break; }
  }
  if (best != NOBODY) {
    SelectSoldier(best, FALSE, FALSE);
    if (gusSelectedSoldier != best) return;
    LocateSoldier(best, FALSE);
    fprintf(stderr, "[ja2n] coop: hand-over selected merc %d (slot %u) for P%d\n",
            MercPtrs[best]->ubProfile, (unsigned)best, pl);
  }
}
