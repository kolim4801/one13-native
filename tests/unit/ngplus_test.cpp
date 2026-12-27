// Unit test for the New Game Plus carry-over format (src/platform/ngplus.*, BACKLOG NG-1, NG-2c, CO-13). Own code.
// Build: c++ -std=c++17 -I src/platform tests/unit/ngplus_test.cpp src/platform/ngplus.cpp
// `ngplus_test <file>` checks an exported file instead: strict parse + write/parse round trip.
#include "ngplus.h"
#include "campaign_profiles.h"
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace ja2n::ngplus;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)
static bool bad(const std::string &t, const char *why) { CarryOver c; std::string e; bool ok = parse(t, &c, &e); if (!ok) printf("  rejected (%s): %s\n", why, e.c_str()); return !ok; }
static int check_file(const char *path) {
  std::ifstream f(path, std::ios::binary); std::stringstream ss; ss << f.rdbuf();
  CarryOver c, d; std::string e;
  if (!f || !parse(ss.str(), &c, &e)) { printf("%s: INVALID: %s\n", path, e.c_str()); return 1; }
  size_t n = 0; for (auto &m : c.mercs) n += m.inv.size();
  bool rt = parse(write(c), &d, &e) && equal(c, d);
  printf("%s: valid format %d run %d, %zu mercs, %zu items, round trip %s\n", path, c.format, c.run, c.mercs.size(), n, rt ? "ok" : "FAILED");
  return rt ? 0 : 1;
}
int main(int argc, char **argv) {
  if (argc > 1) return check_file(argv[1]);
  for (int slot : {202, 219, 254}) CHECK(ja2n_is_valid_guest_slot(slot));
  for (int slot : {200, 201, 220, 229, 255}) CHECK(!ja2n_is_valid_guest_slot(slot));

  for (int slot : {59, 81, 96, 101, 106, 114, 136, 137, 139, 148, 149, 156, 157, 158})
    CHECK(ja2n_is_story_protected_slot(slot, nullptr, false));
  for (int slot : {68, 70, 72, 229}) CHECK(!ja2n_is_story_protected_slot(slot, nullptr, false));
  CHECK(ja2n_is_story_protected_slot(72, "tc-bloody-grounds", false));
  for (int slot : {65, 210}) CHECK(ja2n_is_story_protected_slot(slot, "tc-arulco-vacations", false));
  for (int slot : {68, 71, 81}) CHECK(ja2n_is_story_protected_slot(slot, "tc-urban-chaos", false));
  for (int slot : {68, 70, 72, 191}) CHECK(ja2n_is_story_protected_slot(slot, "tc-legion2", false));
  for (int slot : {68, 72, 215}) CHECK(ja2n_is_story_protected_slot(slot, "tc-vengeance", false));
  for (int slot : {165, 168}) CHECK(ja2n_is_story_protected_slot(slot, "tc-san-amaro", false));

  for (int slot : {60, 61, 62, 63, 64, 73, 74, 75, 76, 77, 229})
    CHECK(ja2n_is_story_protected_slot(slot, nullptr, true));
  for (int slot : {68, 70, 72}) CHECK(!ja2n_is_story_protected_slot(slot, nullptr, true));
  for (int slot : {68, 72}) CHECK(ja2n_is_story_protected_slot(slot, "ub-rubicon", true));
  CHECK(!ja2n_is_story_protected_slot(70, "ub-rubicon", true));
  CHECK(ja2n_is_story_protected_slot(76, "ub-shady-job", true));
  for (int slot : {66, 67, 70}) CHECK(ja2n_is_story_protected_slot(slot, "ub-b2b", true));
  for (int slot : {68, 70, 72}) CHECK(ja2n_is_story_protected_slot(slot, "ub-hard-to-die", true));
  for (int slot : {68, 70}) CHECK(ja2n_is_story_protected_slot(slot, "ub-sierra-gorda", true));
  for (int slot : {68, 70}) CHECK(ja2n_is_story_protected_slot(slot, "ub-sog69", true));
  CHECK(ja2n_is_story_protected_slot(76, "ub-critical-edge", true));

  CarryOver c; Fnv h; h.add("items", 5); c.items = h.hex();
  Merc imp; imp.id = 51; imp.imp = true; imp.level = 4; for (int i = 0; i < kStats; ++i) imp.stats[i] = 60 + i;
  imp.traits = {1, 0, 7}; imp.character = 2; imp.name = "Gus Two Words";
  Obj gun; gun.slot = 5; gun.item = 1234; gun.status = 97; gun.shots = 25; gun.ammo = 911; gun.attach = {{301, 100}, {302, 88}};
  Obj kit; kit.slot = 9; kit.item = 201; kit.n = 3; kit.status = 100; imp.inv = {gun, kit};
  Merc dead; dead.id = 7; dead.dead = true; dead.level = 3; for (int &s : dead.stats) s = 50;
  Merc rpc; rpc.id = 60; rpc.rpc = true; for (int &s : rpc.stats) s = 70; rpc.name = "";
  rpc.imp = false; rpc.blob = "deadbeef"; rpc.blob_ver = 101;
  c.mercs = {imp, dead, rpc};
  std::string t = write(c); CarryOver r; std::string err;
  CHECK(parse(t, &r, &err) && equal(c, r));
  CHECK(r.mercs.size() == 3 && r.mercs[2].rpc && !r.mercs[2].imp &&
        r.mercs[2].blob == "deadbeef" && r.mercs[2].blob_ver == 101);
  CHECK(r.mercs[0].name == "Gus Two Words" && r.mercs[0].inv[0].attach.size() == 2 && r.mercs[0].inv[1].n == 3 && r.mercs[1].dead);
  CHECK(r.mercs[0].arrival_days == 0);
  {
    CarryOver journey = c;
    journey.campaign = "wildfire";
    CampaignRoster absent;
    absent.campaign = "aimnas";
    absent.items = "0123456789abcdef";
    absent.mercs = {rpc};
    absent.mercs[0].id = dead.id;  // A different person occupies the same slot in the active roster.
    absent.mercs[0].arrival_days = 4;
    absent.mercs[0].inv = {gun};
    absent.item_names = {{1234, 2, "Source carbine"}, {911, 16, "Source magazine"},
                         {301, 8, "Sling"}, {302, 8, "Sight"}};
    journey.waiting.push_back(absent);
    auto other = absent;
    other.campaign = "legion";
    other.item_names[0].name = "Different carbine";
    journey.waiting.push_back(other);
    CarryOver next;
    CHECK(parse(write(journey), &next, &err) && equal(journey, next));
    CHECK(next.waiting.size() == 2 && next.waiting[0].mercs[0].arrival_days == 4 &&
          next.waiting[0].mercs[0].inv[0].attach[1].item == 302 &&
          next.waiting[0].item_names[0].name == "Source carbine" &&
          next.waiting[1].item_names[0].name == "Different carbine");
    const std::string start = "format=1\nwaiting-begin\n";
    CHECK(bad(start, "unterminated reserve"));
    CHECK(bad(start + "format=1\nwaiting-end\n", "empty reserve"));
    CHECK(bad(start + "format=1\nwaiting-begin\nwaiting-end\nwaiting-end\n", "nested reserve"));
    CHECK(bad(write(journey) + "campaign=extra\n", "main headers after reserve"));
  }
  {
    Merc moved; moved.id = 1; moved.name = "Grizzly"; moved.full_name = "Frank \"Grizzly\" Miller";
    Merc dead_alias; dead_alias.id = 4; dead_alias.name = "Doc"; dead_alias.dead = true;
    dead_alias.full_name = "Charles Williams";
    Merc legacy; legacy.id = 2; legacy.name = "Barry";
    Merc template_merc; template_merc.id = 5; template_merc.imp = true;
    std::vector<RosterProfile> profiles(6);
    profiles[1] = {false, "Doc", "Another Doctor"};
    profiles[2] = {false, "barry", "Barry Unger"};
    profiles[3] = {false, "Bear", " FRANK \"GRIZZLY\" MILLER "};
    profiles[4] = {false, "Doc", "Another Doctor"};
    profiles[5] = {true, "Unnamed", ""};
    std::vector<Merc> source = {moved, dead_alias, legacy, template_merc};
    CHECK((match_profiles(source, profiles, false) == std::vector<int>{3, -1, 2, 5}));
    CHECK((match_profiles(source, profiles, true) == std::vector<int>{3, -1, 2, 5}));
    profiles[2].nickname = "Someone else";
    CHECK(match_profiles(source, profiles, true)[2] == -1);
    profiles[1].full_name = moved.full_name;
    CHECK(match_profiles(source, profiles, false)[0] == -1);  // two possible destinations
    CHECK(match_profiles(source, profiles, true)[0] == 1);    // original slot still holds that identity
    profiles[1].full_name.clear();
    dead_alias.full_name = moved.full_name;
    CHECK((match_profiles({moved, dead_alias}, profiles, false) == std::vector<int>{-1, -1}));
    CHECK(match_profiles({moved}, {{true, moved.name, moved.full_name}}, false)[0] == -1);

    CarryOver named = c;
    named.mercs[1].full_name = "Éric \"Doc\" René";
    CarryOver restored;
    CHECK(parse(write(named), &restored, &err) && equal(named, restored));
    CHECK(restored.mercs[1].full_name == named.mercs[1].full_name);
    named.mercs[1].full_name.assign(kMaxFullNameBytes + 1, 'a');
    CHECK(bad(write(named), "full name exceeds profile size"));
  }
  {
    Merc ub_imp;
    ub_imp.id = 57;
    ub_imp.imp = true;
    std::vector<RosterProfile> target(58);
    target[51].imp = true;
    target[57] = {false, "Miguel", "Miguel Cordona"};
    CHECK(match_profiles({ub_imp}, target, false)[0] == 51);
    target[52].imp = true;
    CHECK((match_profiles({ub_imp, imp}, target, false) == std::vector<int>{52, 51}));
  }
  {
    Merc story; story.id = 1; story.name = "Story NPC"; story.full_name = "Story Character";
    std::vector<RosterProfile> profiles(2);
    profiles[story.id] = {false, story.name, story.full_name};
    auto cross_campaign_profiles = profiles;
    cross_campaign_profiles[story.id] = {};
    CHECK(match_profiles({story}, profiles, false)[0] == story.id);
    CHECK(match_profiles({story}, cross_campaign_profiles, false)[0] == -1);
    CHECK(match_profiles({story}, profiles, true)[0] == story.id);
  }
  {
    CarryOver roster = c;
    roster.mercs[0].arrival_days = 4;
    roster.mercs[2].arrival_days = 2;
    CarryOver restored;
    CHECK(parse(write(roster), &restored, &err) && equal(roster, restored));
    CHECK(restored.mercs[0].arrival_days == 4 && restored.mercs[1].arrival_days == 0 &&
          restored.mercs[2].arrival_days == 2);
    roster.mercs[1].arrival_days = 1;
    CHECK(bad(write(roster), "a casualty cannot be scheduled to arrive"));
    roster.mercs[1].arrival_days = 0;
    roster.mercs[0].arrival_days = kMaxArrivalContractDays + 1;
    CHECK(bad(write(roster), "arrival contract length exceeds format limit"));
  }
  // NG-2c chain: export -> import (run+1) -> export, 20 times: data equal, size stable, counter 21
  CarryOver k = c; size_t size0 = write(k).size();
  for (int i = 0; i < 20; ++i) { CarryOver in; CHECK(parse(write(k), &in, &err)); in.run += 1; k = in; }
  CHECK(k.run == 21 && write(k).size() == size0 + 1);  // "run=1" -> "run=21": one more digit, nothing else grows
  k.run = 1; CHECK(equal(k, c));
  // rejects
  CHECK(bad("run=1\n", "no format first"));
  CHECK(bad("format=2\n", "newer format"));
  CHECK(bad("format=1\nmerc id=5 status=alive stats=1,2\n", "short stats"));
  CHECK(bad("format=1\nmerc id=5 status=zombie stats=1,1,1,1,1,1,1,1,1,1,1\n", "bad status"));
  CHECK(bad("format=1\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,101\n", "stat > 100"));
  CHECK(bad("format=1\nitem merc=5 slot=1 item=3\n", "item without merc"));
  CHECK(bad("format=1\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,1 foo=1\n", "unknown key"));
  CHECK(bad("format=1\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,1\nmerc id=5 status=dead stats=1,1,1,1,1,1,1,1,1,1,1\n", "duplicate"));
  CHECK(bad("format=1\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,1\nitem merc=5 slot=1 item=3 attach=4\n", "attach without @"));
  CHECK(bad("", "empty"));
  CHECK(parse("format=1\r\nrun=3\r\n", &r, &err) && r.run == 3);  // CRLF tolerated
  {  // NG-1 gaps: gains (XP progress), days served, records, I.M.P. profile blob
    CarryOver g; g.run = 2; g.items = "abc"; Merc m; m.id = 51; m.imp = true; m.level = 4; m.name = "MercOne";
    for (int i = 0; i < kStats; ++i) { m.stats[i] = 50 + i; m.gain.push_back(i - 3); }
    m.days = 17; unsigned char rec[6] = {1, 0, 255, 16, 0, 7}; m.rec = to_hex(rec, sizeof rec);
    unsigned char prof[5] = {0, 1, 2, 0xfe, 0x80}; m.blob = to_hex(prof, sizeof prof); m.blob_ver = 9999;
    Obj o; o.slot = 2; o.item = 10; m.inv.push_back(o); g.mercs.push_back(m);
    CarryOver back; CHECK(parse(write(g), &back, &err) && equal(g, back));
    CHECK(back.mercs[0].gain.size() == (size_t)kStats && back.mercs[0].gain[0] == -3 && back.mercs[0].days == 17);
    std::string bytes; CHECK(from_hex(back.mercs[0].rec, &bytes) && bytes.size() == 6 && (unsigned char)bytes[2] == 255);
    CHECK(from_hex(back.mercs[0].blob, &bytes) && bytes.size() == 5 && (unsigned char)bytes[4] == 0x80 && back.mercs[0].blob_ver == 9999);
    const char *M = "format=1\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,1";
    CHECK(bad(std::string(M) + " gain=1,2\n", "short gain"));
    CHECK(bad(std::string(M) + " rec=abc\n", "odd hex"));
    CHECK(bad(std::string(M) + " rec=zz\n", "non-hex"));
    CHECK(bad(std::string(M) + " id=6\n", "duplicate key"));
    CHECK(bad(std::string(M) + "\nblob merc=6 ver=1 hex=00\n", "blob for another merc"));
    CHECK(bad(std::string(M) + "\nblob merc=5 ver=1 hex=00\nblob merc=5 ver=1 hex=00\n", "two blobs"));
    CHECK(bad(std::string(M) + "\nblob merc=5 ver=1 hex=0g\n", "blob non-hex"));
    CHECK(bad("format=1\nblob merc=5 ver=1 hex=00\n", "blob without merc"));
    CHECK(bad(std::string(M) + " imp=2\n", "imp out of range"));
    CHECK(bad(std::string(M) + " rpc=x\n", "rpc not a number"));
  }
  {  // CO-13: per-player main-merc owner in the merc line (format v1, optional key like money/gain/blob)
    CarryOver g; g.items = "abc";
    for (int p = 1; p <= 6; ++p) {  // up to 6 I.M.P., one per co-op player
      Merc m; m.id = 50 + p; m.imp = true; m.level = 3; m.owner = p; m.name = "P" + std::to_string(p);
      for (int &s : m.stats) s = 55;
      g.mercs.push_back(m);
    }
    Merc solo; solo.id = 70; for (int &s : solo.stats) s = 60; g.mercs.push_back(solo);  // no owner: nothing written
    CarryOver back; std::string t = write(g);
    CHECK(parse(t, &back, &err) && equal(g, back));
    for (int p = 1; p <= 6; ++p) CHECK(back.mercs[p - 1].imp && back.mercs[p - 1].owner == p);
    CHECK(back.mercs[6].owner == 0);
    size_t p70 = t.find("id=70"), e70 = t.find('\n', p70);
    CHECK(t.find("owner=", p70) > e70);  // an unowned merc writes no owner= (v1 files stay byte-identical)
    // an older format-1 file (no owner key anywhere) still parses; owners default to unowned
    CHECK(parse("format=1\nrun=2\nitems=ab\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,1 name=Old\n", &back, &err) &&
          back.mercs[0].owner == 0 && back.mercs[0].name == "Old");
    const char *M = "format=1\nmerc id=5 status=alive stats=1,1,1,1,1,1,1,1,1,1,1";
    CHECK(bad(std::string(M) + " owner=0\n", "owner 0 is absent, not a value"));
    CHECK(bad(std::string(M) + " owner=7\n", "owner > 6"));
    CHECK(bad(std::string(M) + " owner=x\n", "owner not a number"));
    CHECK(bad(std::string(M) + " owner=1 owner=2\n", "duplicate owner"));
    CarryOver k = g;  // owners persist across the chain (D-036d/CO-13)
    for (int i = 0; i < 20; ++i) { CarryOver in; CHECK(parse(write(k), &in, &err)); in.run += 1; k = in; }
    CHECK(k.run == 21 && k.mercs[2].owner == 3 && k.mercs[5].owner == 6 && k.mercs[6].owner == 0);
    CHECK(k.mercs[0].name == "P1");  // and the per-player array itself survives re-exports
  }
  {  // NG-3: money line and import choices
    CarryOver g; g.items = "abc"; g.money = 123456; CarryOver back;
    CHECK(parse(write(g), &back, &err) && back.money == 123456 && equal(g, back));
    CHECK(parse("format=1\nrun=2\n", &back, &err) && back.money == -1);  // older file: not recorded
    CHECK(bad("format=1\nmoney=-5\n", "negative money"));
    CHECK(bad("format=1\nmoney=1\nmoney=2\n", "two money lines"));
    CHECK(bad("format=1\nmoney=x\n", "money not a number"));
    Choices ch;
    CHECK(parse_choices(nullptr, nullptr, &ch, &err) && ch.money_pct == 0 && !ch.revive_dead);  // defaults
    CHECK(parse_choices("", "", &ch, &err) && ch.money_pct == 0 && !ch.revive_dead);
    CHECK(parse_choices("50%", "revive", &ch, &err) && ch.money_pct == 50 && ch.revive_dead);
    CHECK(parse_choices("100", "stay", &ch, &err) && ch.money_pct == 100 && !ch.revive_dead);
    CHECK(!parse_choices("150", "revive", &ch, &err) && ch.money_pct == 0 && ch.revive_dead && !err.empty());
    CHECK(!parse_choices("25", "zombie", &ch, &err) && ch.money_pct == 25 && !ch.revive_dead);
    CHECK(!parse_choices("-1", "maybe", &ch, &err) && err.find("; ") != std::string::npos);
    Choices half; half.money_pct = 50;
    CHECK(carried_money(g, half) == 61728 && carried_money(g, Choices()) == 0);
    CarryOver none; CHECK(carried_money(none, half) == 0);  // not recorded
    CarryOver big; big.money = 2000000000; Choices all; all.money_pct = 100; CHECK(carried_money(big, all) == 2000000000);
  }
  {
    CarryOver g;
    g.campaign = "arulco";
    g.completed = {"arulco", "tracona"};
    g.item_names = {{10, 2, "M4A1 Carbine"}, {25, 16, "5.56mm NATO"}};
    CarryOver back;
    const std::string encoded = write(g);
    CHECK(parse(encoded, &back, &err) && equal(g, back));
    CHECK(bad("format=1\ncampaign=bad space\n", "campaign with a space"));
    const size_t first = encoded.find("itemname id=10 ");
    CHECK(first != std::string::npos);
    if (first != std::string::npos) {
      const std::string row = encoded.substr(first, encoded.find('\n', first) - first);
      CHECK(bad("format=1\n" + row + "\n" + row + "\n", "duplicate itemname ID"));
      const size_t name = row.find(" name=");
      CHECK(name != std::string::npos);
      if (name != std::string::npos)
        CHECK(bad("format=1\n" + row.substr(0, name + 6) + "\n", "empty itemname name"));
    }
  }
  if (!fails) printf("ngplus_test: all passed\n");
  return fails ? 1 : 0;
}
