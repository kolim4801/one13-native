// JA2 Native Port: local co-op player/controller model (BACKLOG CO-6). Own code; see coop.h.
#include "coop.h"
#include <algorithm>
#include <cstdlib>
#include <set>
#include <sstream>

namespace ja2n { namespace coop {

int Arbiter::player_of(int instance) const {
  if (instance < 0) return 0;
  for (const Player &p : p_) if (p.id && p.instance == instance) return p.id;
  return 0;
}

int Arbiter::connected() const {
  int n = 0;
  for (const Player &p : p_) n += p.id && p.instance >= 0;
  return n;
}

int Arbiter::pad_added(int instance, const std::string &guid, bool defer_fix) {
  if (instance < 0) return 0;
  if (int id = player_of(instance)) return id;
  if (guid.empty()) return 0;
  Player *match = nullptr;
  for (Player &p : p_)
    if (p.id && p.guid == guid) {
      if (match) return 0;
      match = &p;
    }
  if (!match || match->instance >= 0) return 0;
  match->instance = instance;
  if (!defer_fix) fix_holder();
  return match->id;
}

unsigned Arbiter::reconnect_mask(const std::string &guid) const {
  if (guid.empty()) return 0;
  unsigned vacant = 0;
  int matches = 0;
  for (const Player &p : p_)
    if (p.id && p.guid == guid) {
      ++matches;
      if (p.instance < 0) vacant |= 1u << (p.id - 1);
    }
  return matches > 1 ? vacant : 0;
}

bool Arbiter::confirm_reconnect(int instance, const std::string &guid, int id) {
  if (instance < 0 || player_of(instance) || id < 1 || id > kMaxPlayers ||
      !(reconnect_mask(guid) & (1u << (id - 1)))) return false;
  p_[id - 1].instance = instance;
  fix_holder();
  return true;
}

void Arbiter::pad_removed(int instance) {
  if (instance < 0) return;
  for (Player &p : p_) if (p.id && p.instance == instance) p.instance = -1;
}

int Arbiter::pad_button(int instance, const std::string &guid) {
  if (instance < 0) return 0;
  if (int id = player_of(instance)) return id;
  if (reconnect_mask(guid)) return 0;
  if (int id = pad_added(instance, guid)) return id;  // replug whose add event was missed
  for (int i = 0; i < kMaxPlayers; ++i) {
    Player &p = p_[i];
    if (p.id) continue;
    p.id = i + 1; p.color = kColor565[i]; p.guid = guid; p.instance = instance;
    fix_holder(); return p.id;
  }
  return 0;  // all slots belong to other controllers (connected or waiting for a re-plug)
}

bool Arbiter::pad_allowed(int instance) const {
  if (pass_through()) return true;
  if (ai_turn_ && !dialog()) return false;  // CO-9 (a modal box opened during the enemy turn stays answerable by its holder)
  int id = player_of(instance);
  return id && id == holder_;
}

int Arbiter::handover(bool force) {
  if (!force && (dialog() || (ai_turn_ && !pass_through()))) return holder_;
  for (int k = 1; k < kMaxPlayers; ++k) {
    const Player &p = p_[(holder_ - 1 + k) % kMaxPlayers];
    if (p.id && p.instance >= 0) { holder_ = p.id; break; }
  }
  return holder_;
}

void Arbiter::fix_holder() {
  const Player *h = player(holder_);
  if (!h || h->instance < 0) handover(true);  // a saved or lost holder must not lock out the connected pads
}

bool Arbiter::set_holder(int id) {
  const Player *p = player(id);
  if (!p || p->instance < 0 || dialog() || (ai_turn_ && !pass_through())) return false;
  holder_ = id;
  return true;
}

namespace {
bool num(const std::string &s, int lo, int hi, int *out) {
  if (s.empty() || s.size() > 10) return false;
  for (char ch : s) if (ch < '0' || ch > '9') return false;
  long v = strtol(s.c_str(), nullptr, 10);
  if (v < lo || v > hi) return false;
  *out = (int)v; return true;
}
void add(std::string *to, const std::string &msg) { if (to) { if (!to->empty()) *to += "; "; *to += msg; } }
}  // namespace

std::string write_meta(const Meta &m) {
  std::ostringstream o;
  o << "JA2NCOOP\nformat=1\nholder=" << m.holder << "\n";
  for (const auto &p : m.players) o << "player=" << p.first << " " << p.second << "\n";
  for (const auto &w : m.owners) o << "owner=" << w.first << " " << w.second << "\n";
  return o.str();
}

bool parse_meta(const std::string &text, Meta *m, std::string *err, std::string *warn) {
  if (err) err->clear();
  if (warn) warn->clear();
  Meta r; std::istringstream in(text); std::string line; bool magic = false; std::set<int> ids;
  bool format = false, holder = false;
  int records = -1;
  int n = 0;
  auto fail = [&](const std::string &e) { if (err) *err = "line " + std::to_string(n) + ": " + e; return false; };
  if (!m) return fail("no metadata destination");
  while (std::getline(in, line)) {
    ++n;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.find_first_of("\r\0", 0, 2) != std::string::npos) return fail("invalid control character");
    if (!magic && line.compare(0, 10, "# records=") == 0) {
      if (records >= 0 || !num(line.substr(10), 0, kMaxPlayers + 255, &records)) return fail("bad record count");
      continue;
    }
    if (line.empty() || line[0] == '#') continue;
    if (in.eof()) return fail("unterminated record");
    if (!magic) { if (line != "JA2NCOOP") return fail("no JA2NCOOP magic"); magic = true; continue; }
    size_t eq = line.find('=');
    std::string k = eq == std::string::npos ? line : line.substr(0, eq), v = eq == std::string::npos ? "" : line.substr(eq + 1);
    size_t sp = v.find(' ');
    std::string a = v.substr(0, sp), b = sp == std::string::npos ? "" : v.substr(sp + 1);
    int x = 0, y = 0;
    if (k == "format") {
      if (format || !num(v, 1, 1000000, &r.format)) return fail("bad format");
      format = true;
      if (r.format > 1) add(warn, "format " + v + " is newer than 1, reading what is known");
    } else if (k == "holder") {
      if (holder || !num(v, 1, kMaxPlayers, &r.holder)) return fail("bad holder");
      holder = true;
    } else if (k == "player") {
      if (sp == std::string::npos || !num(a, 1, kMaxPlayers, &x) ||
          b.find_first_of(" \t\v\f") != std::string::npos) return fail("bad player");
      if (!ids.insert(x).second) return fail("duplicate player " + a);
      r.players.emplace_back(x, b);
    } else if (k == "owner") {
      if (!num(a, 0, 254, &x) || !num(b, 1, kMaxPlayers, &y)) return fail("bad owner");
      if (!r.owners.emplace(x, y).second) return fail("duplicate owner " + a);
    } else {
      add(warn, "unknown key '" + k + "' ignored");
    }
  }
  if (!magic) return fail("no JA2NCOOP magic");
  if (records >= 0 && (!format || !holder || static_cast<size_t>(records) != r.players.size() + r.owners.size()))
    return fail("incomplete metadata");
  *m = r; return true;
}

int Arbiter::merc_selected(int profile) {
  if (profile < 0 || profile > 254 || pass_through()) return holder_;
  const Player *h = player(holder_);
  if (!h || h->instance < 0) return holder_;
  int o = owner(profile);
  const Player *p = o ? player(o) : nullptr;
  if (!p) set_owner(profile, holder_);  // claim
  else if (o != holder_ && p->instance >= 0 && !dialog()) holder_ = o;
  return holder_;
}

bool Arbiter::assign_owner(int profile, int id) {
  if (profile < 0 || profile > 254 || !connected() || dialog() || ai_turn_) return false;
  const Player *target = player(id);
  if (id && (!target || target->instance < 0)) return false;
  set_owner(profile, id);
  return true;
}

void Arbiter::merc_joined(int profile) {
  const Player *h = pass_through() ? nullptr : player(holder_);
  set_owner(profile, h && h->instance >= 0 ? holder_ : 0);  // no live holder: unowned, a stale entry is dropped
}

bool Arbiter::item_move_ok(int from_profile, int to_profile) const {
  if (pass_through()) return true;
  const Player *h = player(holder_);
  if (!h || h->instance < 0) return true;
  auto drivable = [&](int profile) {
    int o = owner(profile);
    const Player *p = o ? player(o) : nullptr;
    return !p || o == holder_ || p->instance < 0;
  };
  return drivable(from_profile) && drivable(to_profile);
}

bool Arbiter::imp_allowed(int filled, int base, int slots, const std::vector<int> &profiles) const {
  if (pass_through()) return filled < base;
  int cap = std::max(base, std::min(slots, connected()));
  if (filled >= cap) return false;
  // Each filled slot uses one player's quota: owned ones by their owner, unowned ones (made in pass-through or
  // dismissed while the slot stays filled) by someone unknown. Unowned I.M.P.s stay claimable by selection (CO-8).
  std::set<int> owners;
  int unowned = 0;
  for (int pr : profiles) {
    int o = owner(pr);
    if (o == holder_) return false;
    if (o) owners.insert(o); else ++unowned;
  }
  return (int)owners.size() + unowned < connected();
}

Meta Arbiter::save_meta() const {
  Meta m; m.holder = holder_; m.owners = owners_;
  for (const Player &p : p_) if (p.id) m.players.emplace_back(p.id, p.guid);
  return m;
}

int Arbiter::load_meta(const Meta &m, bool keep_live, bool defer_fix) {
  for (Player &p : p_) if (!keep_live || p.instance < 0) p = Player();
  int reserved = 0;
  for (const auto &sp : m.players) {
    if (sp.first < 1 || sp.first > kMaxPlayers) continue;
    Player &p = p_[sp.first - 1];
    if (p.id) continue;  // a pad that is live now keeps the slot
    p.id = sp.first; p.color = kColor565[sp.first - 1]; p.guid = sp.second; p.instance = -1;
    ++reserved;
  }
  owners_.clear();
  for (const auto &w : m.owners) if (player(w.second)) set_owner(w.first, w.second);
  if (player(m.holder)) holder_ = m.holder;
  if (!defer_fix) fix_holder();
  return reserved;
}

// CO-10-Rest geometry: replace the noisy 40x18 neon boxes and floating head bars with a subtle recessed 8x2
// boot ground pip beneath the feet wrapped in a 10x4 dark slate bevel (bars_x/bars_y kept unused).
int merc_marks(int player, int feet_x, int feet_y, int bars_x, int bars_y, Mark *out, int max) {
  (void)bars_x; (void)bars_y;
  if (!out || max < 2 || player < 1 || player > kMaxPlayers) return 0;
  out[0] = Mark{player, kShadow565, feet_x - 5, feet_y + 2, 10, 4};
  out[1] = Mark{player, kColor565[player - 1], feet_x - 4, feet_y + 3, 8, 2};
  return 2;
}
int portrait_marks(int player, int face_x, int face_y, int face_w, int face_h, Mark *out, int max) {
  if (!out || max < 2 || player < 1 || player > kMaxPlayers || face_w <= 0 || face_h < 3) return 0;
  out[0] = Mark{player, kShadow565, face_x, face_y + face_h - 3, face_w, 1};
  out[1] = Mark{player, kColor565[player - 1], face_x, face_y + face_h - 2, face_w, 2};
  return 2;
}

// CO-10-Panel: plain rect intersection with the viewport, see coop.h. Shortened rects keep player/colour;
// fully hidden ones (behind the bottom team/SM panel or off a side edge) vanish so no half bracket remains.
int clip_marks(Mark *m, int n, int x0, int y0, int x1, int y1) {
  if (!m || n <= 0 || x0 >= x1 || y0 >= y1) return n;
  int k = 0;
  for (int i = 0; i < n; ++i) {
    int l = std::max(m[i].x, x0), t = std::max(m[i].y, y0);
    if (m[i].w <= 0 || m[i].h <= 0) continue;
    int r = static_cast<int>(std::min<int64_t>(static_cast<int64_t>(m[i].x) + m[i].w, x1));
    int b = static_cast<int>(std::min<int64_t>(static_cast<int64_t>(m[i].y) + m[i].h, y1));
    if (l >= r || t >= b) continue;
    m[k] = m[i]; m[k].x = l; m[k].y = t; m[k].w = r - l; m[k].h = b - t; ++k;
  }
  return k;
}

ToastRect toast_rect(int logical_w) {
  const int w = 36, h = 3;
  ToastRect r;
  r.x = (logical_w > w ? logical_w : w) / 2 - w / 2;  // centred; x stays >= 0 below 36 (pill clipped right)
  r.y = 15;
  r.w = w; r.h = h;
  return r;
}

}} // namespace ja2n::coop
