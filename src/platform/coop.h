// JA2 Native Port: local co-op player/controller model (BACKLOG CO-6, D-037; plan docs/plan/coop.md §2).
// Pure logic, no SDL: the pad layer feeds it SDL instance ids and GUID strings. Not wired into pump() yet
// (CO-7). With 0 or 1 connected players it is a pass-through: every pad is allowed, play is unchanged.
#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace ja2n { namespace coop {

constexpr int kMaxPlayers = 6;
// Subtle tactical military-palette player accents (RGB565): slate-blue, terracotta-rust, olive-sage, khaki-amber, steel-teal, muted plum
constexpr uint16_t kColor565[kMaxPlayers] = {0x5C99, 0xCACA, 0x6D8D, 0xD56A, 0x5D55, 0xAB95};
constexpr uint16_t kShadow565 = 0x1082;  // dark slate bevel for 1-px framing without harsh neon contrast

struct Player {
  int id = 0;          // 1..6, 0 = free slot
  uint16_t color = 0;  // RGB565
  std::string guid;    // SDL_JoystickGetGUIDString; survives unplug/replug, but is per model, not per device
  int instance = -1;   // live SDL instance id, -1 = disconnected (slot kept for restore by GUID)
  unsigned gone = 0;   // disconnect order stamp: identical pads (same GUID) restore the most recently lost slot
};

// Save companion <save>.coopmeta (CO-12, D-037c): a text file next to the save, so the .sav stays byte-identical.
//   JA2NCOOP                 magic, first non-comment line ("# ..." lines are comments, e.g. the save stamp)
//   format=1
//   holder=<1..6>
//   player=<id> <guid>       one per known player (guid may be empty)
//   owner=<profile> <player> sparse merc ownership (0..254 -> 1..6; filled by CO-8)
// The stamped save companion includes a "# records=<count>" comment before the magic to detect incomplete writes.
// A higher format= or an unknown key is tolerated with a warning in *warn. Malformed or duplicate records fail.
struct Meta {
  int format = 1;
  int holder = 1;
  std::vector<std::pair<int, std::string>> players;  // id, guid
  std::map<int, int> owners;                          // profile -> player
};
std::string write_meta(const Meta &m);
bool parse_meta(const std::string &text, Meta *m, std::string *err, std::string *warn = nullptr);

// CO-10-Rest: present-time co-op marks, drawn by sdl_win over the finished frame like the CO-7 badge (the
// game surface is untouched). Pure geometry, no SDL, so it is unit-testable headless; coop_game.cpp feeds it
// the merc screen positions (GetSoldierScreenPos, logical 640x480 coords).
struct Mark {
  int player = 0;         // 1..6, whose colour this mark is
  uint16_t color = 0;     // RGB565, kColor565[player-1] or kShadow565
  int x = 0, y = 0, w = 0, h = 0;  // logical screen rect (w/h > 0)
};
// One owned merc -> 2 marks: a recessed 8x2 boot ground pip under the feet wrapped in a 10x4 dark bevel
// shadow (bars_x/bars_y unused, kept for signature compatibility). 0 marks if max < 2.
int merc_marks(int player, int feet_x, int feet_y, int bars_x, int bars_y, Mark *out, int max);
// One TEAM_PANEL portrait slot -> 2 marks: a subtle 2-px owner trim strip along the bottom edge of the
// portrait framed with a 1-px dark bevel shadow above it. 0 marks if max < 2 or invalid args.
int portrait_marks(int player, int face_x, int face_y, int face_w, int face_h, Mark *out, int max);
// CO-10-Panel: clip marks to the tactical viewport (x0,y0)-(x1,y1), logical coords, right/bottom exclusive —
// the engine cuts merc sprites at the viewport edge, so without this a mark of a merc standing behind the
// bottom team/SM panel (y >= INTERFACE_START_Y) would float over that panel. Rects partially outside are
// shortened in place, fully hidden ones are dropped (the rest compacted, order kept). Returns the new count;
// a degenerate clip rect leaves the marks untouched (fail-open, like the toast clamp).
int clip_marks(Mark *marks, int n, int x0, int y0, int x1, int y1);
// Hand-over toast: a compact beveled top-centre pill in the new holder's colour (the blinking badge covers lockouts).
struct ToastRect { int x, y, w, h; };
ToastRect toast_rect(int logical_w);  // centred in the logical screen width (>= 36)
constexpr unsigned kToastMs = 900;    // how long the toast stays up

class Arbiter {
 public:
  // Hotplug add: a pad whose GUID belongs to a known (disconnected) player gets that player back.
  // Several disconnected slots with the same GUID (identical pads): the most recently disconnected wins;
  // players of identical pads can still swap when several are re-plugged in a different order.
  // Returns the restored player id, or 0 (the pad stays unbound until its first button press).
  int pad_added(int instance, const std::string &guid);
  // Hotplug remove: the player keeps its id/colour/GUID for a later re-plug. If it was the holder,
  // keyboard/mouse/touch keep driving that holder (never a null holder).
  void pad_removed(int instance);
  // First button press of an unbound pad: auto-join with the lowest free id. Returns the player id
  // (existing or new), or 0 when all 6 slots are taken by other GUIDs.
  int pad_button(int instance, const std::string &guid);
  // Gate for pad events (CO-7): pass-through with <= 1 connected player; otherwise only the holder's pad.
  // An unbound pad is not allowed in co-op (its first press joins instead).
  bool pad_allowed(int instance) const;
  bool pass_through() const { return connected() <= 1; }
  int connected() const;
  int player_of(int instance) const;
  const Player *player(int id) const { return id >= 1 && id <= kMaxPlayers && p_[id - 1].id ? &p_[id - 1] : nullptr; }
  int holder() const { return holder_; }
  bool set_holder(int id);  // requires a connected pad and an unlocked UI
  // Hand-over (CO-7): the next player id after the holder (wrapping) whose pad is connected becomes holder.
  // Returns the new holder. Forced disconnect recovery can bypass dialog and AI-turn locks.
  int handover(bool force = false);
  // Dialog ownership (coop.md section 4): an open message box belongs to the holder who triggered it; hand-over and
  // set_holder are refused until it closes, so the others stay locked out of it. A leaving holder still hands over
  // (handover(true)), or nobody could answer the box. Several modal UIs can overlap (a message box over the
  // sector-exit menu), so each source has its own bit; the lock holds while any is open.
  enum DialogSource { kMessageBox = 0, kSectorExit = 1 };
  void set_dialog(bool open, int source = kMessageBox) {
    if (source < 0 || source > 31) return;
    if (open) dialogs_ |= 1u << source; else dialogs_ &= ~(1u << source); }
  bool dialog() const { return dialogs_ != 0; }
  bool dialog(int source) const { return source >= 0 && source <= 31 && (dialogs_ >> source & 1u); }
  // Merc ownership (CO-8 fills it, CO-12 saves it): profile 0..254 -> player 1..6, 0 = unassigned.
  int owner(int profile) const { auto it = owners_.find(profile); return it == owners_.end() ? 0 : it->second; }
  void set_owner(int profile, int player) {
    if (profile < 0 || profile > 254) return;
    if (player >= 1 && player <= kMaxPlayers) owners_[profile] = player; else owners_.erase(profile); }
  void clear_owners() { owners_.clear(); }
  // CO-8 owner rules; all are no-ops in pass-through (0-1 connected: normal play, mercs stay unassigned/claimable).
  // A merc was selected (tactical select; a vehicle counts as its driver): an unassigned merc (or one whose owner's
  // slot is gone) is claimed by the holder; a merc of another connected player hands control to that owner (unless a
  // dialog is open); a merc of a disconnected owner stays with the holder as fallback and keeps its owner.
  // Returns the holder afterwards.
  int merc_selected(int profile);
  void merc_joined(int profile);  // hired/recruited: owner = live holder, else unowned (drops a stale entry)
  void merc_left(int profile) { set_owner(profile, 0); }  // died/left: owner freed (even in pass-through)
  // D-037d item rule: items move only between mercs the holder may drive (own, unassigned, gone or disconnected
  // owner). Cross-owner trade goes via the ground, one holder at a time. Always true in pass-through.
  bool item_move_ok(int from_profile, int to_profile) const;
  // CO-9: during an enemy/AI turn (turn-based combat, current team not the player's) no pad drives the UI; the engine
  // freezes its interface as well. Ignored in pass-through. Interrupts and the start of the player turn select a merc
  // (SelectSoldier), so the CO-8 select rule hands control to the interrupter's / selected merc's owner.
  void set_ai_turn(bool on) { ai_turn_ = on; }
  bool ai_turn() const { return ai_turn_; }
  // CO-11 (D-037): may the holder create an I.M.P. now? filled = I.M.P. slots in use, base = the game's max-I.M.P.
  // option, slots = I.M.P. profile slots, profiles = the profiles in use. Pass-through: the game rule filled < base.
  // Co-op: one I.M.P. per player (the holder owns none of them) and the cap grows to the player count, up to slots.
  bool imp_allowed(int filled, int base, int slots, const std::vector<int> &profiles) const;
  size_t owner_count() const { return owners_.size(); }
  Meta save_meta() const;
  // Loading a save: slots reserved for an earlier save are dropped; pads that are live now keep their slots; a
  // saved player whose slot is free is reserved (disconnected, GUID kept) so its pad restores it on re-plug (identical
  // pads in player order); owners are replaced by the saved map; the saved holder is restored if that player is known,
  // but a disconnected holder gives way to a connected player. Returns the number of reserved slots.
  int load_meta(const Meta &m);

 private:
  void fix_holder();
  Player p_[kMaxPlayers];
  unsigned gone_seq_ = 0;
  int holder_ = 1;
  unsigned dialogs_ = 0;  // open modal UIs, one bit per DialogSource
  bool ai_turn_ = false;  // CO-9 enemy/AI turn: all pads locked
  std::map<int, int> owners_;
};

}} // namespace ja2n::coop
