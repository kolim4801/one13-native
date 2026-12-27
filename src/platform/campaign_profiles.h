#ifndef JA2_CAMPAIGN_PROFILES_H
#define JA2_CAMPAIGN_PROFILES_H

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

struct SOLDIERTYPE;

constexpr uint8_t urbanChaosSkitzProfile = 66;
constexpr uint8_t agencySkitzProfile = 179;

bool UrbanChaosHasSkitzAliases();

inline bool ja2n_is_valid_guest_slot(int slot) {
  return (slot >= 202 && slot <= 219) || slot == 254;
}

inline bool ja2n_is_story_protected_slot(int slot, const char *campaign_id, bool is_ub) {
  struct ProtectedSlots {
    const char *campaign;
    bool ub;
    std::initializer_list<int> slots;
  };
  static const ProtectedSlots protected_slots[] = {
    {nullptr, false, {57, 58, 59, 60, 61, 62, 63, 64, 66, 67, 69, 73, 74, 88, 90, 97, 118, 119}},
    {"tc-arulco-vacations", false, {65}},
    {"tc-urban-chaos", false, {57, 59, 60, 66, 81}},
    {"tc-vengeance", false, {59}},
    {"tc-renegade-republic", false, {57, 58, 59, 101}},
    {"tc-bloody-grounds", false, {72, 101}},
    {"tc-san-amaro", false, {57, 59, 60, 65, 66, 71}},
    {nullptr, true, {60, 61, 62, 63, 64}},
    {"ub-b2b", true, {66}},
    {"ub-sierra-gorda", true, {60, 69, 73}},
    {"ub-sog69", true, {60, 66, 69, 118}},
    {"ub-hard-to-die", true, {60, 66, 69, 73}},
    {"ub-shady-job", true, {76}},
    {"ub-rubicon", true, {62, 65, 67, 68, 69, 71, 72, 78, 79, 80, 81, 83, 85, 89, 90, 91,
                          97, 102, 103, 105, 108, 111, 114, 118, 119, 120, 121, 123, 129,
                          131, 133, 136, 140, 141, 142, 143, 144, 150, 161}},
  };
  if (!campaign_id) campaign_id = "";
  for (const ProtectedSlots &entry : protected_slots) {
    if (entry.ub != is_ub || (entry.campaign && std::strcmp(entry.campaign, campaign_id) != 0)) continue;
    for (int protected_slot : entry.slots)
      if (slot == protected_slot) return true;
  }
  return false;
}

bool ja2n_is_extractable_soldier(const SOLDIERTYPE *p);
bool ja2n_ngplus_format_extract_prompt(bool tactical, char *buf, std::size_t cap, bool *can_extract);
bool ja2n_ngplus_preview_import(char *buf, std::size_t cap, bool *should_prompt);

#endif
