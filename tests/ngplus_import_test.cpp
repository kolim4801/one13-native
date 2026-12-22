// NG-4: production NG+ hooks and inventory creation with synthetic in-memory tables.
#include "Types.h"
#include "Soldier Profile.h"
#include "Items.h"
#include "Overhead.h"
#include "Weapons.h"
#include "ngplus.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void ja2n_ngplus_after_load(const char *save);
void ja2n_ngplus_new_game();
bool ja2n_ngplus_active();
void ja2n_ngplus_on_join(SOLDIERTYPE *soldier);

#define CHECK(condition) do { \
  if (!(condition)) { \
    fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #condition); \
    return 1; \
  } \
} while (0)

namespace {
constexpr UINT8 profile_id = 23;
constexpr UINT8 combat_profile_id = 24;
constexpr UINT8 dead_profile_id = 25;
constexpr unsigned default_slot = SECONDHANDPOS;
constexpr UINT16 gun_id = 1000;
constexpr UINT16 default_magazine_id = 1001;
constexpr UINT16 carried_magazine_id = 1002;
constexpr UINT16 attachment_id = 1003;
constexpr UINT16 last_item_id = 1004;
constexpr UINT16 carried_shots = 7;
constexpr INT16 gun_status = 81;
constexpr INT16 attachment_status = 47;
struct Gear { unsigned slot; UINT16 id; INT16 status; UINT8 count; };
constexpr Gear carry_gear[] = {
  {HANDPOS, 1, 73, 1},
  {BIGPOCK1POS, 2, 64, 2},
  {SMALLPOCK1POS, 3, 55, 1},
  {SMALLPOCK2POS, last_item_id, 46, 1},
};
using Stats = std::array<int, ja2n::ngplus::kStats>;

template <std::size_t N>
void set_item_name(UINT16 id, const CHAR16 (&name)[N]) {
  static_assert(N <= sizeof(Item[id].szItemName) / sizeof(CHAR16));
  std::copy_n(name, N, Item[id].szItemName);
}
}

int main(int argc, char **argv) {
  CHECK(argc == 2);
  const bool mismatch = strcmp(argv[1], "mismatch") == 0;
  const bool missing_magazine = strcmp(argv[1], "missing-magazine") == 0;
  const bool missing_magazine_entry = strcmp(argv[1], "missing-magazine-entry") == 0;
  const bool missing_attachment = strcmp(argv[1], "missing-attachment") == 0;
  const bool invalid_magazine_index = strcmp(argv[1], "invalid-magazine-index") == 0;
  const bool unavailable_magazine = missing_magazine || missing_magazine_entry || invalid_magazine_index;
  CHECK(mismatch || unavailable_magazine || missing_attachment || strcmp(argv[1], "match") == 0);

  // The exporter derives the fixture's hash from the original table.
  gMAXITEMS_READ = last_item_id + 1;
  for (const Gear &item : carry_gear) {
    Item[item.id].usItemClass = IC_MISC;
    Item[item.id].ubPerPocket = 4;
  }
  set_item_name(1, u"Item1");
  set_item_name(2, u"Item2");
  set_item_name(3, u"Item3");
  set_item_name(last_item_id, u"Item1004");
  MERCPROFILESTRUCT &profile = gMercProfiles[profile_id];
  profile.bLife = 65;
  profile.bLifeMax = 91;
  profile.bAgility = 82;
  profile.bDexterity = 73;
  profile.bStrength = 64;
  profile.bLeadership = 55;
  profile.bWisdom = 86;
  profile.bMarksmanship = 77;
  profile.bMechanical = 48;
  profile.bExplosive = 39;
  profile.bMedical = 20;
  profile.bExpLevel = 6;
  profile.usTotalDaysServed = 8;
  for (const Gear &item : carry_gear) {
    profile.inv[item.slot] = item.id;
    profile.bInvStatus[item.slot] = item.status;
    profile.bInvNumber[item.slot] = item.count;
  }

  constexpr UINT8 calibre = 1;
  constexpr UINT16 capacity = 15;
  Item[gun_id].usItemClass = IC_GUN;
  Item[gun_id].ubClassIndex = gun_id;
  Weapon[gun_id].ubCalibre = calibre;
  Weapon[gun_id].ubMagSize = capacity;
  AmmoTypes[AMMO_REGULAR].standardIssue = TRUE;
  Magazine[0] = {calibre, capacity, AMMO_REGULAR, 0, 0};
  Magazine[1] = {calibre, capacity, AMMO_AP, 0, 1};
  Magazine[2].ubCalibre = NOAMMO;
  Item[default_magazine_id].usItemClass = IC_AMMO;
  Item[default_magazine_id].ubClassIndex = 0;
  Item[carried_magazine_id].usItemClass = IC_AMMO;
  Item[carried_magazine_id].ubClassIndex = 1;
  Item[attachment_id].usItemClass = IC_MISC;
  set_item_name(gun_id, u"Gun1000");
  set_item_name(default_magazine_id, u"Mag1001");
  set_item_name(carried_magazine_id, u"Mag1002");
  set_item_name(attachment_id, u"Attach1003");
  Attachment[0][0] = attachment_id;
  Attachment[0][1] = gun_id;

  SOLDIERTYPE &source = Menptr[0];
  source.ubProfile = combat_profile_id;
  source.bActive = TRUE;
  source.stats.bLife = 80;
  source.stats.bLifeMax = 80;
  gMercProfiles[combat_profile_id].bLife = 80;
  gMercProfiles[combat_profile_id].bLifeMax = 80;
  MercPtrs[0] = &source;
  gTacticalStatus.Team[0].bLastID = 1;
  OBJECTTYPE &source_gun = source.inv[HANDPOS];
  CHECK(CreateItem(gun_id, gun_status, &source_gun));
  auto &source_ammo = source_gun[0]->data.gun;
  CHECK(source_ammo.usGunAmmoItem == default_magazine_id && source_ammo.ubGunShotsLeft == capacity);
  source_ammo.usGunAmmoItem = carried_magazine_id;
  source_ammo.ubGunAmmoType = AMMO_AP;
  source_ammo.ubGunShotsLeft = carried_shots;
  OBJECTTYPE attachment;
  CHECK(CreateItem(attachment_id, attachment_status, &attachment));
  CHECK(source_gun.AttachObject(nullptr, &attachment, FALSE));

  gProfilesAIM[dead_profile_id].ProfilId = dead_profile_id;
  MERCPROFILESTRUCT &dead_profile = gMercProfiles[dead_profile_id];
  dead_profile.bMercStatus = MERC_IS_DEAD;
  dead_profile.usTotalDaysServed = 3;
  dead_profile.inv[HANDPOS] = carry_gear[0].id;
  dead_profile.bInvStatus[HANDPOS] = carry_gear[0].status;
  dead_profile.bInvNumber[HANDPOS] = carry_gear[0].count;

  CHECK(setenv("JA2N_NGPLUS_EXPORT", "carry.txt", 1) == 0);
  ja2n_ngplus_after_load(nullptr);
  DeleteObj(&source.inv[HANDPOS]);
  source.bActive = FALSE;

  profile.initialize();
  dead_profile.initialize();
  CHECK(dead_profile.bMercStatus != MERC_IS_DEAD);
  if (mismatch) {
    Item[2].usItemClass = 0;        // Unpopulated slot in a sparse Items.xml table.
    Item[3].usItemClass = IC_NONE;  // Placeholder entry.
    --gMAXITEMS_READ;               // Last gear ID is outside the active table.
  }
  if (missing_magazine) Item[carried_magazine_id].usItemClass = 0;
  if (missing_magazine_entry) Magazine[1] = {};
  if (missing_attachment) Item[attachment_id].usItemClass = 0;
  if (invalid_magazine_index) Item[carried_magazine_id].ubClassIndex = MAXITEMS + 1;
  CHECK(setenv("JA2N_NGPLUS_IMPORT", "carry.txt", 1) == 0);
  CHECK(setenv("JA2N_NGPLUS_DEAD", "stay", 1) == 0);
  ja2n_ngplus_new_game();
  CHECK(ja2n_ngplus_active());
  CHECK(profile.bExpLevel == 0);  // Applied only when the merc joins.
  CHECK(dead_profile.bMercStatus == MERC_IS_DEAD);

  SOLDIERTYPE dead_merc;
  dead_merc.ubProfile = dead_profile_id;
  CHECK(CreateItem(1, 100, &dead_merc.inv[default_slot]));
  ja2n_ngplus_on_join(&dead_merc);
  CHECK(!dead_merc.inv[HANDPOS].exists());
  CHECK(dead_merc.inv[default_slot].exists() && dead_merc.inv[default_slot].usItem == 1);

  SOLDIERTYPE soldier;
  soldier.ubProfile = profile_id;
  CHECK(CreateItem(1, 100, &soldier.inv[default_slot]));
  ja2n_ngplus_on_join(&soldier);

  const Stats expected = {91, 91, 82, 73, 64, 55, 86, 77, 48, 39, 20};  // Healed at campaign start.
  const Stats profile_stats = {profile.bLife, profile.bLifeMax, profile.bAgility, profile.bDexterity,
    profile.bStrength, profile.bLeadership, profile.bWisdom, profile.bMarksmanship,
    profile.bMechanical, profile.bExplosive, profile.bMedical};
  const auto &stats = soldier.stats;
  const Stats soldier_stats = {stats.bLife, stats.bLifeMax, stats.bAgility, stats.bDexterity,
    stats.bStrength, stats.bLeadership, stats.bWisdom, stats.bMarksmanship,
    stats.bMechanical, stats.bExplosive, stats.bMedical};
  CHECK(profile_stats == expected);
  CHECK(soldier_stats == expected);
  CHECK(profile.bExpLevel == 6 && stats.bExpLevel == 6);
  CHECK(!soldier.inv[default_slot].exists());

  unsigned occupied = 0;
  for (unsigned slot = 0; slot < soldier.inv.size(); ++slot)
    if (soldier.inv[slot].exists()) ++occupied;
  CHECK(occupied == (mismatch ? 1u : 4u));
  for (const Gear &item : carry_gear) {
    OBJECTTYPE &object = soldier.inv[item.slot];
    if (mismatch && item.id != 1) {
      CHECK(!object.exists());
      continue;
    }
    CHECK(object.exists() && object.usItem == item.id && object.ubNumberOfObjects == item.count);
    for (unsigned i = 0; i < item.count; ++i)
      CHECK(object[i] && object[i]->data.objectStatus == item.status);
  }

  SOLDIERTYPE *combat_merc = FindSoldierByProfileID(combat_profile_id, TRUE);
  CHECK(combat_merc != nullptr);
  OBJECTTYPE &imported_gun = combat_merc->inv[HANDPOS];
  CHECK(imported_gun.exists() && imported_gun.usItem == gun_id && imported_gun.ubNumberOfObjects == 1);
  CHECK(imported_gun[0] && imported_gun[0]->data.objectStatus == gun_status);
  const auto &ammo = imported_gun[0]->data.gun;
  if (unavailable_magazine) {
    CHECK(ammo.ubGunShotsLeft == 0 && ammo.usGunAmmoItem == NONE && ammo.ubGunAmmoType == 0);
    CHECK(!(ammo.ubGunState & GS_CARTRIDGE_IN_CHAMBER));
  } else {
    CHECK(ammo.ubGunShotsLeft == carried_shots);
    CHECK(ammo.usGunAmmoItem == carried_magazine_id);
    CHECK(ammo.ubGunAmmoType == AMMO_AP);
  }
  auto &attachments = imported_gun[0]->attachments;
  CHECK(attachments.size() == (missing_attachment ? 0u : 1u));
  if (!missing_attachment) {
    OBJECTTYPE &restored = attachments.front();
    CHECK(restored.exists() && restored.usItem == attachment_id && restored.ubNumberOfObjects == 1);
    CHECK(restored[0] && restored[0]->data.objectStatus == attachment_status);
  }
  return 0;
}
