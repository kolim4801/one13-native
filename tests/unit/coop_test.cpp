// Unit test for src/platform/coop.* (BACKLOG CO-6: join/leave/restore by GUID, pass-through). Own code.
// Build: c++ -std=c++17 -I src/platform tests/unit/coop_test.cpp src/platform/coop.cpp -o /tmp/coop_test && /tmp/coop_test
#include "coop.h"
#include <cstdio>
#include <string>
using namespace ja2n::coop;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)
int main() {
  Arbiter a;
  // 0 pads: pass-through, holder = player 1 (keyboard), unknown pads allowed
  CHECK(a.pass_through() && a.holder() == 1 && a.pad_allowed(7));
  // a pad that is only plugged in does not join
  CHECK(a.pad_added(10, "guid-A") == 0 && a.connected() == 0);
  // first press joins as P1 (slate-blue); 1 player = pass-through
  CHECK(a.pad_button(10, "guid-A") == 1 && a.player(1)->color == 0x5C99 && a.pass_through());
  CHECK(a.pad_button(10, "guid-A") == 1);  // further presses do not rejoin
  // second pad joins as P2 (terracotta-rust); now only the holder's pad passes
  CHECK(a.pad_button(11, "guid-B") == 2 && a.player(2)->color == 0xCACA && !a.pass_through());
  CHECK(a.pad_allowed(10) && !a.pad_allowed(11) && !a.pad_allowed(99));
  CHECK(a.set_holder(2) && a.pad_allowed(11) && !a.pad_allowed(10));
  CHECK(!a.set_holder(5) && a.holder() == 2);
  // the holder's pad leaves: slot kept, holder unchanged (keyboard drives it), back to pass-through
  a.pad_removed(11);
  CHECK(a.connected() == 1 && a.holder() == 2 && a.player(2) && a.player(2)->instance == -1 && a.pass_through());
  // a third controller joins P3 (P2's slot is reserved for its GUID)
  CHECK(a.pad_button(12, "guid-C") == 3);
  // re-plug with a new instance id restores P2 by GUID
  CHECK(a.pad_added(20, "guid-B") == 2 && a.player_of(20) == 2 && a.connected() == 3);
  // missed add event: first press of a known GUID still restores, does not take a new slot
  a.pad_removed(12);
  CHECK(a.pad_button(21, "guid-C") == 3 && a.player_of(21) == 3);
  // fill to 6, a 7th controller is refused
  CHECK(a.pad_button(13, "guid-D") == 4 && a.pad_button(14, "guid-E") == 5 && a.pad_button(15, "guid-F") == 6);
  CHECK(a.player(6)->color == 0xAB95 && a.pad_button(16, "guid-G") == 0 && a.connected() == 6);
  // an empty GUID never matches a reserved slot
  a.pad_removed(15);
  CHECK(a.pad_added(30, "") == 0);
  // hand-over cycles connected players only, wraps, skips disconnected slots
  ja2n::coop::Arbiter h;
  CHECK(h.handover() == 1);  // nobody connected: unchanged
  CHECK(h.pad_button(1, "g1") == 1 && h.pad_button(2, "g2") == 2 && h.pad_button(3, "g3") == 3);
  CHECK(h.handover() == 2 && h.handover() == 3 && h.handover() == 1);
  h.pad_removed(2);
  CHECK(h.handover() == 3 && h.handover() == 1);
  // Identical GUIDs do not identify a device. Slot selection keeps ownership on the chosen player.
  ja2n::coop::Arbiter b;
  CHECK(b.pad_button(1, "same") == 1 && b.pad_button(2, "same") == 2);
  b.set_owner(51, 2);
  b.pad_removed(1);
  CHECK(b.reconnect_mask("same") == 1u && !b.pad_added(3, "same") && !b.pad_button(3, "same"));
  CHECK(!b.confirm_reconnect(3, "same", 2) && !b.confirm_reconnect(3, "other", 1));
  b.pad_removed(2);
  CHECK(b.reconnect_mask("same") == 3u && b.owner(51) == 2);
  CHECK(b.confirm_reconnect(3, "same", 2) && b.player_of(3) == 2 && b.holder() == 2);
  CHECK(!b.confirm_reconnect(3, "same", 1) && b.confirm_reconnect(4, "same", 1));
  CHECK(b.player_of(4) == 1 && b.reconnect_mask("same") == 0 && b.owner(51) == 2);
  // holder's pad leaves with 3 joined: pad.cpp hands over to the next connected player, who is then allowed
  Arbiter r; r.pad_button(10, "g"); r.pad_button(11, "g"); r.pad_button(12, "g");
  CHECK(r.holder() == 1 && !r.pad_allowed(11));
  int pl = r.player_of(10); r.pad_removed(10); if (pl == r.holder()) r.handover();
  CHECK(r.holder() == 2 && r.pad_allowed(11) && !r.pad_allowed(12));
  // dialog ownership: an open box keeps its holder (hand-over and set_holder refused); a leaving holder still hands over
  Arbiter d; d.pad_button(1, "g"); d.pad_button(2, "g"); d.pad_button(3, "g");
  d.set_dialog(true);
  CHECK(d.handover() == 1 && !d.set_holder(2) && d.holder() == 1 && !d.pad_allowed(2));
  d.pad_removed(1); CHECK(d.handover(true) == 2 && d.pad_allowed(2));
  d.set_dialog(false);
  CHECK(d.handover() == 3 && d.set_holder(2) && d.holder() == 2);
  // overlapping modal UIs: a message box over the sector-exit menu; the lock holds until both are closed
  d.set_dialog(true, Arbiter::kSectorExit); d.set_dialog(true, Arbiter::kMessageBox); d.set_dialog(false, Arbiter::kMessageBox);
  CHECK(d.dialog() && d.dialog(Arbiter::kSectorExit) && !d.dialog(Arbiter::kMessageBox) && d.handover() == 2);
  d.set_dialog(false, Arbiter::kSectorExit); d.set_dialog(false, 40); d.set_dialog(true, -1);
  CHECK(!d.dialog() && d.handover() == 3);
  // dialog open while pads leave down to one and zero: pass-through again, keyboard keeps the holder
  d.set_dialog(true); d.pad_removed(3); d.handover(true);
  CHECK(d.connected() == 1 && d.pass_through() && d.pad_allowed(2));
  d.pad_removed(2); CHECK(d.connected() == 0 && d.handover(true) >= 1 && d.dialog());
  d.set_dialog(false); CHECK(!d.dialog());
  // CO-12 .coopmeta: round trip of players, holder and owners
  {
    Arbiter s; s.pad_button(1, "gA"); s.pad_button(2, "gB"); s.pad_button(3, ""); s.set_holder(2);
    s.set_owner(51, 1); s.set_owner(52, 2); s.set_owner(7, 3); s.set_owner(300, 1); s.set_owner(8, 9);
    CHECK(s.owner(51) == 1 && s.owner(7) == 3 && s.owner(300) == 0 && s.owner(8) == 0 && s.owner_count() == 3);
    s.set_owner(7, 0); CHECK(s.owner(7) == 0 && s.owner_count() == 2);
    std::string t = write_meta(s.save_meta());
    CHECK(t == "JA2NCOOP\nformat=1\nholder=2\nplayer=1 gA\nplayer=2 gB\nplayer=3 \nowner=51 1\nowner=52 2\n");
    Meta m; std::string err, warn;
    CHECK(parse_meta("# save=abc\n" + t, &m, &err, &warn) && warn.empty() && m.holder == 2 && m.players.size() == 3);
    CHECK(m.players[2].first == 3 && m.players[2].second.empty() && m.owners.size() == 2 && m.owners[52] == 2);
    // Load into a running session where gA's pad is live as P1: keep the seat and restore saved owners.
    Arbiter l; l.pad_button(9, "gA"); l.set_owner(99, 1);
    CHECK(l.load_meta(m) == 2 && l.player(1)->guid == "gA" && l.player(1)->instance == 9);
    CHECK(l.player(2) && l.player(2)->instance == -1 && l.player(2)->guid == "gB" && l.player(3) && l.holder() == 1);
    CHECK(l.owner(99) == 0 && l.owner(51) == 1 && l.owner(52) == 2 && l.connected() == 1 && l.pass_through());
    CHECK(l.pad_added(10, "gB") == 2 && l.connected() == 2);  // unique GUID gets the reserved P2 back
    CHECK(l.holder() == 1 && l.pad_allowed(9) && !l.pad_allowed(10));
    // P1 can bind before the saved holder during a load.
    for (bool keep_live : {false, true}) {
      for (bool holder_present : {false, true}) {
        Arbiter restored;
        CHECK(restored.pad_button(9, "gA") == 1);
        CHECK(restored.load_meta(m, keep_live, true) == (keep_live ? 2 : 3));
        CHECK(restored.pad_added(9, "gA", true) == 1 && restored.holder() == 2);
        if (holder_present) CHECK(restored.pad_added(10, "gB", true) == 2);
        restored.fix_holder();
        CHECK(restored.holder() == (holder_present ? 2 : 1));
      }
    }
    // Missing metadata keeps live pads while discarding old seats and owners.
    { Arbiter fallback; fallback.pad_button(9, "live");
      Meta old; old.players = {{2, "reserved"}}; old.holder = 2; old.owners[51] = 2;
      fallback.load_meta(old, true, true);
      CHECK(fallback.player(2) && fallback.holder() == 2 && fallback.owner(51) == 2);
      Meta empty; empty.holder = fallback.holder();
      CHECK(fallback.load_meta(empty, true, true) == 0);
      CHECK(fallback.player_of(9) == 1 && fallback.connected() == 1 && !fallback.player(2) && fallback.owner_count() == 0);
      fallback.fix_holder(); CHECK(fallback.holder() == 1 && fallback.pad_allowed(9)); }
    // a later load drops the slots reserved for the earlier save (P3), live pads keep theirs
    { Meta b; b.players = {{2, "gD"}}; CHECK(l.load_meta(b) == 0 && !l.player(3) && l.player(2)->instance == 10); }
    // A controller that had the provisional P1 menu seat must still confirm its slot from the first save.
    { Meta q; q.players = {{1, "s"}, {2, "s"}}; q.holder = 2; Arbiter g;
      CHECK(g.pad_button(6, "s") == 1 && g.load_meta(q, false) == 2 && g.holder() == 2);
      CHECK(!g.pad_added(5, "s") && !g.pad_added(6, "s") && !g.connected());
      CHECK(g.confirm_reconnect(6, "s", 2) && g.confirm_reconnect(5, "s", 1) && g.holder() == 2);
      CHECK(g.load_meta(q) == 0 && g.player_of(6) == 2 && g.player_of(5) == 1); }
    // a saved holder that is disconnected never locks out two live pads
    { Meta q; q.players = {{3, "c"}}; q.holder = 3; Arbiter h; h.pad_button(1, "a"); h.pad_button(2, "b");
      CHECK(h.load_meta(q) == 1 && !h.pass_through() && h.player(h.holder())->instance >= 0 && h.pad_allowed(1));
      Arbiter k; k.pad_button(1, "a"); Meta q2; q2.players = {{2, "x"}}; q2.holder = 2; k.load_meta(q2);
      CHECK(k.pad_button(3, "y") == 3 && !k.pass_through() && k.holder() == 1 && k.pad_allowed(1)); }
    // holder of an unknown player is not applied
    Meta u; u.holder = 5; Arbiter v; v.pad_button(1, "g"); v.load_meta(u); CHECK(v.holder() == 1);
    // tolerated: newer format, unknown key, CRLF; failures: magic, bad numbers, duplicates
    CHECK(parse_meta("JA2NCOOP\r\nformat=2\r\nfuture=1\r\nholder=3\r\n", &m, &err, &warn) && m.holder == 3 && m.format == 2);
    CHECK(warn.find("format 2") != std::string::npos && warn.find("'future'") != std::string::npos);
    CHECK(parse_meta("JA2NCOOP\n", &m, &err, &warn) && warn.empty());  // no stale warnings from the earlier call
    CHECK(!parse_meta("", &m, &err) && err.find("magic") != std::string::npos);
    CHECK(!parse_meta("format=1\nJA2NCOOP\n", &m, &err));
    CHECK(!parse_meta("JA2NCOOP\nholder=7\n", &m, &err) && err == "line 2: bad holder");
    CHECK(!parse_meta("JA2NCOOP\nholder=-1\n", &m, &err) && !parse_meta("JA2NCOOP\nformat=x\n", &m, &err));
    CHECK(!parse_meta("JA2NCOOP\nplayer=0 g\n", &m, &err) && !parse_meta("JA2NCOOP\nplayer=1 g h\n", &m, &err));
    CHECK(!parse_meta("JA2NCOOP\nplayer=1 a\nplayer=1 b\n", &m, &err) && err.find("duplicate") != std::string::npos);
    CHECK(!parse_meta("JA2NCOOP\nowner=255 1\n", &m, &err) && !parse_meta("JA2NCOOP\nowner=5 0\n", &m, &err));
    CHECK(!parse_meta("JA2NCOOP\nowner=5 1\nowner=5 2\n", &m, &err) && !parse_meta("JA2NCOOP\nowner=5\n", &m, &err));
    CHECK(!parse_meta("JA2NCOOP\nholder=99999999999\n", &m, &err));
  }
  // CO-8 owner rules
  {
    Arbiter team;
    CHECK(!team.assign_owner(42, 0));
    CHECK(team.pad_button(1, "same") == 1 && team.pad_button(2, "same") == 2);
    CHECK(team.assign_owner(42, 2) && team.owner(42) == 2 && team.holder() == 1);
    CHECK(!team.assign_owner(255, 1) && !team.assign_owner(42, 6));
    team.set_dialog(true);
    CHECK(!team.assign_owner(42, 1) && team.owner(42) == 2);
    team.set_dialog(false);
    team.set_ai_turn(true);
    CHECK(!team.assign_owner(42, 0) && team.owner(42) == 2);
    team.set_ai_turn(false);
    team.pad_removed(2);
    CHECK(!team.assign_owner(43, 2) && team.owner(43) == 0);
    Meta state;
    std::string err;
    CHECK(parse_meta(write_meta(team.save_meta()), &state, &err) && state.owners[42] == 2);
    CHECK(team.assign_owner(42, 0) && team.owner(42) == 0);
  }
  {
    Arbiter a; a.pad_button(1, "a");
    CHECK(a.merc_selected(50) == 1 && a.owner(50) == 0);  // pass-through: no claim
    a.merc_joined(51); CHECK(a.owner(51) == 0);
    a.pad_button(2, "b"); CHECK(!a.pass_through() && a.holder() == 1);
    CHECK(a.merc_selected(50) == 1 && a.owner(50) == 1);  // P1 claims
    CHECK(a.handover() == 2 && a.merc_selected(52) == 2 && a.owner(52) == 2);  // P2 claims another
    CHECK(a.merc_selected(50) == 1 && a.owner(50) == 1);  // P2 selects P1's merc -> P1 holds
    a.merc_joined(53); CHECK(a.owner(53) == 1);  // hired by the holder
    a.set_dialog(true); CHECK(a.merc_selected(52) == 1); a.set_dialog(false);  // no hand-over under a dialog
    a.merc_left(53); CHECK(a.owner(53) == 0);
    CHECK(a.merc_selected(-1) == 1 && a.merc_selected(255) == 1 && a.owner_count() == 2);
    a.pad_button(3, "c"); CHECK(a.handover() == 2 && a.handover() == 3);  // P3 owns nothing (spectator)
    CHECK(a.merc_selected(52) == 2);  // a spectator selecting an owned merc hands control to its owner
    a.pad_removed(1); CHECK(a.merc_selected(50) == 2 && a.owner(50) == 1);  // fallback: P1's merc kept for P1
    a.set_owner(54, 6); CHECK(a.merc_selected(54) == 2 && a.owner(54) == 2);  // owner slot gone -> reclaimed
  }
  // CO-8 / D-037d item rule
  {
    Arbiter a; a.pad_button(1, "a"); a.set_owner(60, 1);
    CHECK(a.item_move_ok(60, 61));  // pass-through: anything goes
    a.pad_button(2, "b"); a.set_owner(61, 2); a.set_owner(62, 1);
    CHECK(a.holder() == 1 && a.item_move_ok(60, 62) && a.item_move_ok(60, 70));  // own and unassigned
    CHECK(!a.item_move_ok(60, 61) && !a.item_move_ok(61, 60));  // other player's merc, both ways
    CHECK(a.handover() == 2 && a.item_move_ok(61, 70) && !a.item_move_ok(61, 62));
    a.pad_button(3, "c"); a.pad_removed(1);  // P1 gone: P2 may drive P1's mercs (fallback)
    CHECK(a.holder() == 2 && a.item_move_ok(61, 60) && a.item_move_ok(60, 62));
    a.set_owner(63, 3); CHECK(!a.item_move_ok(61, 63));  // P3 is connected
  }
  // CO-9 enemy/AI turn lock
  {
    Arbiter a; a.pad_button(1, "a"); a.set_ai_turn(true);
    CHECK(a.pad_allowed(1));  // pass-through: the engine's own UI freeze is enough
    a.pad_button(2, "b"); CHECK(!a.pad_allowed(1) && !a.pad_allowed(2));  // co-op: every pad locked
    a.set_dialog(true); CHECK(a.pad_allowed(1) && !a.pad_allowed(2));  // CO-9 review: the holder answers its box
    a.set_dialog(false); CHECK(!a.pad_allowed(1));
    a.set_ai_turn(false); CHECK(a.pad_allowed(1) && !a.pad_allowed(2) && a.holder() == 1);  // holder kept
  }
  // CO-8 review: a join without a live co-op holder drops a stale owner
  {
    Arbiter a; a.pad_button(1, "a"); a.set_owner(60, 1);
    a.merc_joined(60); CHECK(a.owner(60) == 0);  // pass-through
    a.pad_button(2, "b"); a.merc_joined(61); CHECK(a.owner(61) == 1);
  }
  // CO-11 one I.M.P. per player
  {
    Arbiter a; a.pad_button(1, "a");
    CHECK(a.imp_allowed(0, 1, 6, {}) && !a.imp_allowed(1, 1, 6, {51}));  // pass-through: the game's option
    a.pad_button(2, "b"); a.set_owner(51, 1);
    CHECK(!a.imp_allowed(1, 1, 6, {51}));  // P1 already has one
    CHECK(a.handover() == 2 && a.imp_allowed(1, 1, 6, {51}));  // cap grows to 2 players
    a.set_owner(52, 2); CHECK(!a.imp_allowed(2, 1, 6, {51, 52}));
    a.pad_button(3, "c"); CHECK(a.handover() == 3 && a.imp_allowed(2, 1, 6, {51, 52}));
    CHECK(!a.imp_allowed(2, 1, 2, {51, 52}));  // capped by the profile slots
    CHECK(a.imp_allowed(2, 4, 2, {51, 52}));   // a larger game option still applies (min with slots is for growth only)
  }
  // CO-11 review 2: unowned filled slots count against the player quota
  {
    Arbiter a; a.pad_button(1, "a"); a.merc_joined(51); CHECK(a.owner(51) == 0);  // made in pass-through
    a.pad_button(2, "b");
    CHECK(a.imp_allowed(1, 1, 6, {51}));            // one quota left (P2 can still claim 51 by selecting it)
    a.set_owner(52, 1);
    CHECK(a.handover() == 2 && !a.imp_allowed(2, 1, 6, {51, 52}));  // P1 cannot take P2's quota via the unowned one
    CHECK(!a.imp_allowed(2, 4, 6, {51, 52}));       // also with a larger game option
    a.set_owner(51, 2); a.merc_left(51);            // dismissed: unowned, slot still filled
    CHECK(!a.imp_allowed(2, 1, 6, {51, 52}));
  }
  // CO-11 six players (the JA2N_VPAD=6 run, tests/coop-imp6.sh): 6 pads join (a 7th is refused), each player
  // creates one owned I.M.P. via a ring of hand-overs, the quota covers all six (cap = player count), a repeat
  // for any player is refused, and with 6 in use nobody gets a 7th (base option 3, 11 AR profile slots)
  {
    Arbiter a;
    for (int p = 1; p <= 6; ++p) CHECK(a.pad_button(p, "g6") == p);
    CHECK(a.connected() == 6 && !a.pass_through() && a.holder() == 1 && a.pad_button(7, "g7") == 0);
    std::vector<int> profiles;  // I.M.P. profiles in use, one added per hire
    for (int p = 1, prof = 51; p <= 6; ++p, ++prof) {
      CHECK(a.holder() == p && a.imp_allowed((int)profiles.size(), 3, 11, profiles));
      a.merc_joined(prof); CHECK(a.owner(prof) == p);  // hired for Pp
      profiles.push_back(prof);
      CHECK(!a.imp_allowed((int)profiles.size(), 3, 11, profiles));  // one per player
      CHECK(a.handover() == (p < 6 ? p + 1 : 1));  // ring hand-over, wraps to P1 after P6
    }
    CHECK(a.owner_count() == 6 && a.holder() == 1);
    CHECK(!a.imp_allowed(6, 3, 11, profiles));  // quota = 6 players exhausted, P1's second entry refused
  }
  // CO-10-Rest owner marks + TEAM_PANEL portrait trims + hand-over toast geometry
  {
    Mark m[2];
    CHECK(merc_marks(2, 300, 200, 280, 140, m, 2) == 2 && merc_marks(0, 0, 0, 0, 0, m, 2) == 0 &&
          merc_marks(7, 0, 0, 0, 0, m, 2) == 0 && merc_marks(2, 0, 0, 0, 0, m, 1) == 0);  // bad player, no room
    for (int i = 0; i < 2; ++i) CHECK(m[i].player == 2 && m[i].w > 0 && m[i].h > 0);
    // subtle recessed 8x2 boot ground pip under the feet (300,200) inside a 10x4 dark slate bevel
    CHECK(m[0].color == kShadow565 && m[0].x == 295 && m[0].y == 202 && m[0].w == 10 && m[0].h == 4);
    CHECK(m[1].color == 0xCACA && m[1].x == 296 && m[1].y == 203 && m[1].w == 8 && m[1].h == 2);
    // a different owner keeps the geometry but shows its own muted colour (P3 olive-sage)
    Mark m3[2];
    CHECK(merc_marks(3, 300, 200, 280, 140, m3, 2) == 2 && m3[0].color == kShadow565 &&
          m3[1].color == 0x6D8D && m3[1].x == m[1].x);
    // TEAM_PANEL bottom portrait trim: 1px dark separator + 2px accent bar along the bottom edge
    Mark p[2];
    CHECK(portrait_marks(0, 13, 366, 48, 43, p, 2) == 0 && portrait_marks(7, 13, 366, 48, 43, p, 2) == 0 &&
          portrait_marks(2, 13, 366, 0, 43, p, 2) == 0 && portrait_marks(2, 13, 366, 48, 2, p, 2) == 0 &&
          portrait_marks(2, 13, 366, 48, 43, p, 1) == 0);
    CHECK(portrait_marks(4, 13, 366, 48, 43, p, 2) == 2);
    CHECK(p[0].player == 4 && p[0].color == kShadow565 && p[0].x == 13 && p[0].y == 406 && p[0].w == 48 && p[0].h == 1);
    CHECK(p[1].player == 4 && p[1].color == 0xD56A && p[1].x == 13 && p[1].y == 407 && p[1].w == 48 && p[1].h == 2);
    // CO-10-Panel: clip to the tactical viewport (0,0)-(640,360), the engine's gsVIEWPORT_* = INTERFACE_START_Y
    {
      Mark in[2];
      for (int i = 0; i < 2; ++i) in[i] = m[i];
      CHECK(clip_marks(in, 2, 0, 0, 640, 360) == 2);  // merc mid-view: nothing changes
      for (int i = 0; i < 2; ++i) CHECK(in[i].x == m[i].x && in[i].y == m[i].y && in[i].w == m[i].w && in[i].h == m[i].h);
      // merc standing on the bottom panel edge (feet y 357 -> bevel y 359..363, accent y 360..362):
      // bevel shrinks to the 1px inside viewport, accent clipped completely out
      Mark mp[2];
      CHECK(merc_marks(2, 300, 357, 280, 297, mp, 2) == 2);
      int c = clip_marks(mp, 2, 0, 0, 640, 360);
      CHECK(c == 1 && mp[0].color == kShadow565 && mp[0].y == 359 && mp[0].h == 1);
      // merc half off the left edge: bevel and accent shortened cleanly to x=0
      Mark mo[2];
      CHECK(merc_marks(2, 2, 200, -18, 140, mo, 2) == 2);
      c = clip_marks(mo, 2, 0, 0, 640, 360);
      CHECK(c == 2 && mo[0].x == 0 && mo[0].w == 7 && mo[1].x == 0 && mo[1].w == 6);
      // a degenerate clip rect fails open (marks untouched, count kept)
      Mark md[2];
      for (int i = 0; i < 2; ++i) md[i] = m[i];
      CHECK(clip_marks(md, 2, 300, 200, 300, 360) == 2 && md[0].x == m[0].x);
    }
    // toast: compact top-centre pill in the logical width, same geometry for every player (the colour says who)
    ToastRect t = toast_rect(640);
    CHECK(t.w == 36 && t.h == 3 && t.x == 302 && t.y == 15);
    ToastRect tn = toast_rect(20);
    CHECK(tn.x == 0 && tn.w == 36);  // narrower than the pill: still 36 wide, x clamped to 0 (clipped right)
    CHECK(kToastMs == 900);
  }
  if (!fails) printf("coop_test: all passed\n");
  return fails ? 1 : 0;
}
