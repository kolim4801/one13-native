// JA2 Native Port: New Game Plus carry-over file format (BACKLOG NG-1). Own code; see ngplus.h.
#include "ngplus.h"
#include <cstdio>
#include <cstdlib>
#include <set>
#include <sstream>

namespace ja2n { namespace ngplus {
namespace {
std::string line_value(std::string value) {
  for (char &ch : value) {
    if (ch == '\r' || ch == '\n' || ch == '\t') ch = ' ';
  }
  return value;
}

std::string fold_profile_name(std::string name) {
  for (char &ch : name) {
    if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
  }
  const size_t start = name.find_first_not_of(" \t");
  if (start == std::string::npos) return {};
  return name.substr(start, name.find_last_not_of(" \t") - start + 1);
}

bool valid_token(const std::string &s) {
  if (s.empty() || s.size() > 64) return false;
  return s.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-") == std::string::npos;
}
bool to_uint32(const std::string &s, uint32_t *out) {
  if (s.empty()) return false;
  uint64_t value = 0;
  for (char ch : s) {
    if (ch < '0' || ch > '9') return false;
    value = value * 10 + (ch - '0');
    if (value > UINT32_MAX) return false;
  }
  *out = static_cast<uint32_t>(value);
  return true;
}
std::string ints(const int *v, size_t n) { std::string s; for (size_t i = 0; i < n; ++i) s += (i ? "," : "") + std::to_string(v[i]); return s; }
bool to_int(const std::string &s, int lo, int hi, int *out) {
  if (s.empty()) return false;
  char *e = nullptr; long v = strtol(s.c_str(), &e, 10);
  if (e != s.c_str() + s.size() || v < lo || v > hi) return false;
  *out = (int)v; return true;
}
bool int_list(const std::string &s, int lo, int hi, std::vector<int> *out) {
  out->clear(); if (s.empty()) return true; std::stringstream in(s); std::string t;
  while (std::getline(in, t, ',')) { int v; if (!to_int(t, lo, hi, &v)) return false; out->push_back(v); }
  return true;
}
}  // namespace

std::string to_hex(const void *p, size_t n) {
  static const char d[] = "0123456789abcdef"; const unsigned char *b = (const unsigned char *)p; std::string s(n * 2, '0');
  for (size_t i = 0; i < n; ++i) { s[2 * i] = d[b[i] >> 4]; s[2 * i + 1] = d[b[i] & 15]; }
  return s;
}
bool from_hex(const std::string &h, std::string *out) {
  if (h.size() % 2) return false;
  out->assign(h.size() / 2, 0);
  auto v = [](char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; };
  for (size_t i = 0; i < out->size(); ++i) { int a = v(h[2 * i]), b = v(h[2 * i + 1]); if (a < 0 || b < 0) return false; (*out)[i] = (char)(a * 16 + b); }
  return true;
}

void Fnv::add(const void *p, size_t n) { const unsigned char *b = (const unsigned char *)p; for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; } }
std::string Fnv::hex() const { char b[17]; snprintf(b, sizeof b, "%016llx", (unsigned long long)h); return b; }

static void write_item(std::string &s, int owner, const Obj &o, int depth = 0) {
  s += "item merc=" + std::to_string(owner) + " slot=" + std::to_string(o.slot) + " item=" + std::to_string(o.item) +
       " n=" + std::to_string(o.n) + " status=" + std::to_string(o.status) + " shots=" + std::to_string(o.shots) +
       " ammo=" + std::to_string(o.ammo) + " attach=";
  for (size_t i = 0; i < o.attach.size(); ++i) s += (i ? "," : "") + std::to_string(o.attach[i].item) + "@" + std::to_string(o.attach[i].status);
  if (depth) s += " depth=" + std::to_string(depth);
  s += "\n";
  if (depth < kMaxPocketDepth)
    for (const Obj &pocket : o.pockets) write_item(s, owner, pocket, depth + 1);
}

static void write_roster_entries(std::string &s, const CampaignRoster &c) {
  for (const ItemName &item : c.item_names) {
    s += "itemname id=" + std::to_string(item.id) + " cls=" + std::to_string(item.cls) + " name=" + line_value(item.name) + "\n";
  }
  for (const Merc &m : c.mercs) {
    s += "merc id=" + std::to_string(m.id) + " status=" + (m.dead ? "dead" : "alive") + " imp=" + (m.imp ? "1" : "0") +
         " rpc=" + (m.rpc ? "1" : "0") + " level=" + std::to_string(m.level) + " stats=" + ints(m.stats, kStats) +
         " traits=" + ints(m.traits.data(), m.traits.size()) + " char=" + std::to_string(m.character);
    if (!m.gain.empty()) s += " gain=" + ints(m.gain.data(), m.gain.size());
    if (m.days) s += " days=" + std::to_string(m.days);
    if (!m.rec.empty()) s += " rec=" + line_value(m.rec);
    if (m.owner) s += " owner=" + std::to_string(m.owner);  // CO-13: co-op player (absent = unowned, as before)
    if (m.arrival_days) s += " arrival=" + std::to_string(m.arrival_days);
    if (!m.full_name.empty()) s += " full=" + to_hex(m.full_name.data(), m.full_name.size());
    s += " name=" + line_value(m.name) + "\n";
    if (!m.blob.empty()) s += "blob merc=" + std::to_string(m.id) + " ver=" + std::to_string(m.blob_ver) + " hex=" + line_value(m.blob) + "\n";
    for (const Obj &o : m.inv) write_item(s, m.id, o);
  }
}

std::string write(const CarryOver &c) {
  std::string s = "# JA2 Native Port New Game Plus carry-over (docs/plan/new-game-plus.md)\n";
  s += "format=" + std::to_string(c.format) + "\nrun=" + std::to_string(c.run) + "\nitems=" + line_value(c.items) + "\n";
  if (c.money >= 0) s += "money=" + std::to_string(c.money) + "\n";
  if (!c.campaign.empty()) s += "campaign=" + line_value(c.campaign) + "\n";
  if (!c.completed.empty()) {
    s += "completed=";
    for (size_t i = 0; i < c.completed.size(); ++i) {
      if (i) s += ',';
      s += line_value(c.completed[i]);
    }
    s += '\n';
  }
  write_roster_entries(s, c);
  for (const CampaignRoster &roster : c.waiting) {
    s += "waiting-begin\nformat=" + std::to_string(kFormat) + "\nitems=" + line_value(roster.items) + "\n";
    if (!roster.campaign.empty()) s += "campaign=" + line_value(roster.campaign) + "\n";
    write_roster_entries(s, roster);
    s += "waiting-end\n";
  }
  return s;
}

static bool parse_document(std::istream &in, CarryOver *c, std::string *err, bool allow_waiting) {
  *c = CarryOver(); c->format = 0; std::string line; int n = 0; bool waiting_started = false;
  std::set<int> item_name_ids;
  auto fail = [&](const std::string &why) { *err = "line " + std::to_string(n) + ": " + why; return false; };
  while (std::getline(in, line)) {
    ++n; if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    if (waiting_started && line != "waiting-begin") return fail("waiting rosters must follow the main roster");
    if (!line.compare(0, 7, "format=")) {
      if (!to_int(line.substr(7), 1, 1000000, &c->format)) return fail("bad format");
      if (c->format > kFormat) return fail("format " + std::to_string(c->format) + " is newer than this build (" + std::to_string(kFormat) + ")");
      continue;
    }
    if (!c->format) return fail("format= must come first");
    if (line == "waiting-begin") {
      if (!allow_waiting) return fail("nested waiting roster");
      const int start = n;
      std::stringstream document;
      while (std::getline(in, line)) {
        ++n;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "waiting-end") break;
        document << line << '\n';
      }
      if (line != "waiting-end") return fail("unterminated waiting roster");
      CarryOver roster;
      std::string error;
      if (!parse_document(document, &roster, &error, false) || roster.mercs.empty() ||
          roster.run != 1 || roster.money >= 0 || !roster.completed.empty()) {
        n = start;
        return fail(error.empty() ? "bad waiting roster" : "waiting roster: " + error);
      }
      c->waiting.push_back(std::move(static_cast<CampaignRoster &>(roster)));
      waiting_started = true;
      continue;
    }
    if (!line.compare(0, 4, "run=")) { if (!to_int(line.substr(4), 1, 1000000, &c->run)) return fail("bad run"); continue; }
    if (!line.compare(0, 6, "items=")) { c->items = line.substr(6); continue; }
    if (!line.compare(0, 6, "money=")) { if (c->money >= 0 || !to_int(line.substr(6), 0, kMaxMoney, &c->money)) return fail("bad money"); continue; }
    if (!line.compare(0, 9, "campaign=")) {
      std::string token = line.substr(9);
      if (!c->campaign.empty() || !valid_token(token)) return fail("bad campaign");
      c->campaign = token;
      continue;
    }
    if (!line.compare(0, 10, "completed=")) {
      if (!c->completed.empty()) return fail("duplicate completed");
      size_t start = 10;
      for (;;) {
        size_t end = line.find(',', start);
        std::string token = line.substr(start, end == std::string::npos ? end : end - start);
        if (!valid_token(token)) return fail("bad completed token");
        c->completed.push_back(token);
        if (end == std::string::npos) break;
        start = end + 1;
      }
      continue;
    }
    if (!line.compare(0, 12, "itemname id=")) {
      size_t cls = line.find(" cls=", 12);
      if (cls == std::string::npos) return fail("bad itemname line");
      size_t name = line.find(" name=", cls + 5);
      ItemName item;
      uint32_t id;
      if (name == std::string::npos || name + 6 == line.size() ||
          !to_uint32(line.substr(12, cls - 12), &id) || id < 1 || id > 65535 ||
          !to_uint32(line.substr(cls + 5, name - (cls + 5)), &item.cls)) return fail("bad itemname line");
      item.id = static_cast<int>(id);
      if (!item_name_ids.insert(item.id).second) return fail("duplicate itemname id");
      item.name = line.substr(name + 6);
      c->item_names.push_back(item);
      continue;
    }
    if (!line.compare(0, 5, "blob ")) {  // blob merc=<id> ver=<n> hex=<hex>, must follow its merc line
      std::istringstream f(line.substr(5)); std::string a, b, h, bytes; int owner = -1, ver = 0;
      if (!(f >> a >> b >> h) || (f >> bytes) || a.compare(0, 5, "merc=") || b.compare(0, 4, "ver=") || h.compare(0, 4, "hex=") ||
          !to_int(a.substr(5), 0, 254, &owner) || !to_int(b.substr(4), 1, 1000000000, &ver) || h.size() <= 4 ||
          h.size() > 4 + (1u << 21) || !from_hex(h.substr(4), &bytes)) return fail("bad blob line");
      if (c->mercs.empty() || c->mercs.back().id != owner || !c->mercs.back().blob.empty()) return fail("blob must follow its merc line (once)");
      c->mercs.back().blob_ver = ver; c->mercs.back().blob = h.substr(4); continue;
    }
    bool merc = !line.compare(0, 5, "merc "), item = !line.compare(0, 5, "item ");
    if (!merc && !item) return fail("unknown line");
    std::string rest = line.substr(5), name; bool has_name = false;
    if (merc) { size_t p = rest.find(" name="); if (p != std::string::npos) { name = rest.substr(p + 6); rest.erase(p); has_name = true; } }
    std::istringstream f(rest); std::string kv; Merc m; Obj o; int owner = -1, depth = 0;
    bool got[16] = {};
    static const char *mk[] = {"id", "status", "imp", "rpc", "level", "stats", "traits", "char", "gain", "days", "rec", "owner", "arrival", "full"};
    static const char *ik[] = {"merc", "slot", "item", "n", "status", "shots", "ammo", "attach", "depth"};
    const int nk = merc ? sizeof(mk) / sizeof(*mk) : sizeof(ik) / sizeof(*ik);
    while (f >> kv) {
      size_t e = kv.find('='); if (e == std::string::npos) return fail("expected key=value: " + kv);
      std::string k = kv.substr(0, e), v = kv.substr(e + 1); int idx = -1;
      for (int i = 0; i < nk; ++i) if (k == (merc ? mk : ik)[i]) idx = i;
      if (idx < 0) return fail("unknown key " + k);
      if (got[idx]) return fail("duplicate key " + k);
      got[idx] = true; bool ok = true;
      if (merc) switch (idx) {
        case 0: ok = to_int(v, 0, 254, &m.id); break;
        case 1: ok = v == "alive" || v == "dead"; m.dead = v == "dead"; break;
        case 2: case 3: { int b = 0; ok = to_int(v, 0, 1, &b); if (ok) (idx == 2 ? m.imp : m.rpc) = b; break; }
        case 4: ok = to_int(v, 1, 10, &m.level); break;
        case 5: { std::vector<int> s; ok = int_list(v, 0, 100, &s) && s.size() == (size_t)kStats; if (ok) for (int i = 0; i < kStats; ++i) m.stats[i] = s[i]; break; }
        case 6: ok = int_list(v, -128, 127, &m.traits) && m.traits.size() <= 30; break;
        case 7: ok = to_int(v, -128, 127, &m.character); break;
        case 8: ok = int_list(v, -32768, 32767, &m.gain) && m.gain.size() == (size_t)kStats; break;
        case 9: ok = to_int(v, 0, 65535, &m.days); break;
        case 10: { std::string b; ok = !v.empty() && v.size() <= 4096 && from_hex(v, &b); m.rec = v; break; }
        case 11: ok = to_int(v, 1, kMaxOwner, &m.owner); break;  // CO-13: 0 is "absent", not a value
        case 12: ok = to_int(v, 1, kMaxArrivalContractDays, &m.arrival_days); break;
        case 13: ok = !v.empty() && v.size() <= 2 * kMaxFullNameBytes && from_hex(v, &m.full_name); break;
      } else switch (idx) {
        case 0: ok = to_int(v, 0, 254, &owner); break;
        case 1: ok = to_int(v, 0, 255, &o.slot); break;
        case 2: ok = to_int(v, 1, 65535, &o.item); break;
        case 3: ok = to_int(v, 1, 255, &o.n); break;
        case 4: ok = to_int(v, -32768, 32767, &o.status); break;
        case 5: ok = to_int(v, -1, 65535, &o.shots); break;  // -1 marks an explicitly empty gun
        case 6: ok = to_int(v, 0, 65535, &o.ammo); break;
        case 7: { std::stringstream a(v); std::string t;
          while (ok && std::getline(a, t, ',')) { size_t at = t.find('@'); Attach x;
            ok = at != std::string::npos && to_int(t.substr(0, at), 1, 65535, &x.item) && to_int(t.substr(at + 1), -32768, 32767, &x.status);
            o.attach.push_back(x); } break; }
        case 8: ok = to_int(v, 1, kMaxPocketDepth, &depth); break;
      }
      if (!ok) return fail("bad value " + kv);
    }
    if (merc) {
      if (!got[0] || !got[1] || !got[5]) return fail("merc needs id, status and stats");
      if (m.dead && m.arrival_days) return fail("dead merc cannot be scheduled to arrive");
      for (const Merc &x : c->mercs) if (x.id == m.id) return fail("duplicate merc " + std::to_string(m.id));
      if (has_name) m.name = name;
      c->mercs.push_back(m);
    } else {
      if (!got[0] || !got[1] || !got[2]) return fail("item needs merc, slot and item");
      if (c->mercs.empty() || c->mercs.back().id != owner) return fail("item must follow its merc line");
      auto *items = &c->mercs.back().inv;
      for (int level = 0; level < depth; ++level) {
        if (items->empty() || items->back().n != 1) return fail("pocket item needs a single parent object");
        items = &items->back().pockets;
      }
      items->push_back(std::move(o));
    }
  }
  if (!c->format) { n = 0; return fail("missing format="); }
  return true;
}

bool parse(const std::string &text, CarryOver *c, std::string *err) {
  std::istringstream in(text);
  return parse_document(in, c, err, true);
}

bool equal(const CarryOver &a, const CarryOver &b) { return write(a) == write(b); }

std::vector<int> match_profiles(const std::vector<Merc> &mercs, const std::vector<RosterProfile> &target,
                                bool same_campaign) {
  std::vector<int> matches(mercs.size(), -1);
  std::vector<int> count(target.size(), 0);
  std::vector<bool> imp_claimed(target.size(), false);
  std::vector<std::string> full_names;
  for (const RosterProfile &p : target) full_names.push_back(fold_profile_name(p.full_name));

  for (size_t i = 0; i < mercs.size(); ++i) {
    const Merc &m = mercs[i];
    const bool slot_valid = m.id >= 0 && static_cast<size_t>(m.id) < target.size() && target[m.id].imp == m.imp;
    int match = -1;
    if (m.imp) {
      if (slot_valid) {
        match = m.id;
        imp_claimed[match] = true;
      }
    } else if (m.full_name.empty()) {
      // Old exports only identify the original slot and its nickname.
      const std::string nick = fold_profile_name(m.name);
      if (slot_valid) {
        const bool same_identity = nick.empty() ? same_campaign : nick == fold_profile_name(target[m.id].nickname);
        if (same_identity) match = m.id;
      }
    } else {
      const std::string full = fold_profile_name(m.full_name);
      if (full.empty()) continue;
      if (same_campaign && slot_valid && full_names[m.id] == full) {
        match = m.id;
      } else {
        for (size_t id = 0; id < target.size(); ++id) {
          if (target[id].imp || full_names[id] != full) continue;
          if (match >= 0) {
            match = -1;
            break;
          }
          match = static_cast<int>(id);
        }
      }
    }
    if (match < 0) continue;
    matches[i] = match;
    ++count[match];
  }
  for (size_t i = 0; i < mercs.size(); ++i) {
    if (!mercs[i].imp || matches[i] >= 0) continue;
    for (size_t id = 0; id < target.size(); ++id) {
      if (!target[id].imp || imp_claimed[id]) continue;
      matches[i] = static_cast<int>(id);
      ++count[id];
      imp_claimed[id] = true;
      break;
    }
  }
  for (int &id : matches) {
    if (id >= 0 && count[id] > 1) id = -1;
  }
  return matches;
}

bool parse_choices(const char *money, const char *dead, Choices *c, std::string *err) {
  *c = Choices(); err->clear();
  if (money && *money) {
    std::string m = money; if (m.back() == '%') m.pop_back();
    if (!to_int(m, 0, 100, &c->money_pct)) { c->money_pct = 0; *err = "ngplus_money must be 0..100 (percent), got '" + std::string(money) + "'"; }
  }
  if (dead && *dead) {
    std::string d = dead;
    if (d == "revive") c->revive_dead = true;
    else if (d != "stay") *err += (err->empty() ? "" : "; ") + std::string("ngplus_dead must be stay or revive, got '") + dead + "'";
  }
  return err->empty();
}
int carried_money(const CarryOver &c, const Choices &ch) {
  if (c.money <= 0 || ch.money_pct <= 0) return 0;
  return (int)((long long)c.money * (ch.money_pct > 100 ? 100 : ch.money_pct) / 100);
}
}}  // namespace ja2n::ngplus
