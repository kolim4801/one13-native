// JA2 Native Port: New Game Plus carry-over file (BACKLOG NG-1, NG-2c; docs/plan/new-game-plus.md). Own code.
// Pure data + text format, no game headers (the game-side collector is ngplus_game.cpp). Format 1, UTF-8, LF:
//   # comment lines
//   format=1
//   run=<n>                 1 = exported from a normal campaign; importing run n starts run n+1 (NG-2c)
//   items=<16 hex>          FNV-1a 64 of the mod item table (class + name per item); mismatch = drop unknown items
//   [money=<n>]             bank balance at export (NG-3; optional, older files lack it)
//   merc id=<profile> status=alive|dead imp=0|1 rpc=0|1 level=<1..10> stats=<11 values> traits=<v,...> char=<n>
//        [gain=<11 values>] [days=<n>] [rec=<hex>] [owner=<1..6>] [arrival=<contract days>]
//        [full=<hex of UTF-8 full name>] name=<rest of line>
//   item merc=<profile> slot=<n> item=<id> n=<count> status=<0..100> shots=<n> ammo=<item id> attach=<item>@<status>,...
//        [depth=<1..4>] marks an LBE pocket item, with slot holding the pocket index. Children follow their parent.
//   blob merc=<profile> ver=<save version> hex=<hex>   (I.M.P. only: the game's own profile record, identity/face/voice)
//   waiting-begin / waiting-end enclose a roster whose original campaign supplies its profile and item numbers.
// stats order: life,lifemax,agility,dexterity,strength,leadership,wisdom,marksmanship,mechanical,explosive,medical.
// gain order (progress toward the next point, the "experience"): explevel, then the stats order without lifemax.
// rec = the merc's records (kills, assists, battles, ...) as raw bytes; size-checked on import.
// gain/days/rec/blob are optional (older format-1 files lack them). owner is the local co-op player the merc
// belongs to (CO-13, 1..kMaxOwner, only I.M.P. main mercs get one); optional like the others, so older format-1
// files (co-op off, no owners) stay valid and byte-identical, and files without it import as unowned as before.
// One `item` line per stacked object (n > 1 only for profile-stored stacks).
// A waiting roster holds unresolved records until a later campaign can use them.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace ja2n { namespace ngplus {
constexpr int kFormat = 1;
constexpr int kStats = 11;
constexpr int kMaxOwner = 6;  // co-op player ids (coop.h kMaxPlayers); owner 0 = unassigned/none
constexpr int kMaxArrivalContractDays = 127;  // active contract length also passes through the signed profile status
constexpr int kMaxPocketDepth = 4;
constexpr size_t kMaxFullNameBytes = 120;  // 30 profile characters, up to 4 bytes each in UTF-8
struct Attach { int item = 0, status = 0; };
struct Obj {
  int slot = 0, item = 0, n = 1, status = 0, shots = 0, ammo = 0;
  std::vector<Attach> attach;
  std::vector<Obj> pockets;
};
struct Merc {
  int id = 0; bool dead = false, imp = false, rpc = false; int level = 1; int stats[kStats] = {};
  std::vector<int> traits; int character = 0; int owner = 0; std::string name; std::vector<Obj> inv;
  std::vector<int> gain; int days = 0; std::string rec;  // rec: lowercase hex, empty = none
  int blob_ver = 0; std::string blob;                    // blob: lowercase hex, empty = none
  int arrival_days = 0;  // a living team member scheduled for the next campaign's initial arrival
  std::string full_name;  // optional identity for matching profiles across campaigns
};
std::string to_hex(const void *p, size_t n);
bool from_hex(const std::string &h, std::string *bytes);  // false on odd length / non-hex
struct ItemName { int id = 0; uint32_t cls = 0; std::string name; };
struct CampaignRoster {
  std::string campaign, items;
  std::vector<Merc> mercs;
  std::vector<ItemName> item_names;
};
struct CarryOver : CampaignRoster {
  int format = kFormat; int run = 1; int money = -1;  // money -1 = not recorded
  std::vector<std::string> completed;
  std::vector<CampaignRoster> waiting;
};

struct RosterProfile { bool imp = false; std::string nickname, full_name; };
// The target array is indexed by game profile number. Results follow the input merc order.
// Each target can be used once. Missing or ambiguous identities have result -1.
std::vector<int> match_profiles(const std::vector<Merc> &mercs, const std::vector<RosterProfile> &target,
                                bool same_campaign);

// NG-3 import choices ([Native] ngplus_money= / ngplus_dead=, env JA2N_NGPLUS_MONEY / JA2N_NGPLUS_DEAD win).
// Defaults: no money carried, dead mercs stay dead; quests, facts, sectors and town loyalty are always fresh.
struct Choices { int money_pct = 0; bool revive_dead = false; };
// Empty or null = default. money: 0..100 (percent, optional trailing '%'); dead: stay | revive. False + *err on bad
// input (the bad value keeps its default, the others still apply).
bool parse_choices(const char *money, const char *dead, Choices *c, std::string *err);
// Balance the new run starts with on top of the normal start cash: pct of the recorded money (0 if not recorded).
constexpr int kMaxMoney = 2000000000;  // money= upper bound (parse, export, import clamp)
int carried_money(const CarryOver &c, const Choices &ch);

std::string write(const CarryOver &c);
// Strict parse: unknown keys/lines, a newer format, out-of-range ids or values are errors (line number in *err).
bool parse(const std::string &text, CarryOver *c, std::string *err);
bool equal(const CarryOver &a, const CarryOver &b);  // field-wise (for the chain test)
// FNV-1a 64 accumulator for the item-table hash.
struct Fnv { uint64_t h = 1469598103934665603ull; void add(const void *p, size_t n); std::string hex() const; };
}}  // namespace ja2n::ngplus
