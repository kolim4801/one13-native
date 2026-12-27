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
    {nullptr, false, {57, 58, 59, 60, 61, 62, 63, 64, 66, 67, 69, 73, 74, 81, 88, 90, 96, 97,
                      101, 106, 114, 118, 119, 136, 137, 139, 148, 149, 156, 157, 158}},
    {"tc-arulco-vacations", false, {65, 210}},
    {"tc-urban-chaos", false, {65, 68, 71}},
    {"tc-vengeance", false, {65, 68, 71, 72, 84, 109, 215}},
    {"tc-renegade-republic", false, {65, 68, 70, 71, 72}},
    {"tc-bloody-grounds", false, {72}},
    {"tc-san-amaro", false, {65, 71, 165, 166, 167, 168}},
    {"tc-sweet-revenge", false, {65, 71}},
    {"tc-biohazard", false, {65, 71}},
    {"tc-night-ops", false, {65, 71}},
    {"tc-legion2", false, {68, 70, 72, 191}},
    {nullptr, true, {60, 61, 62, 63, 64, 73, 74, 75, 76, 77, 229}},
    {"ub-b2b", true, {66, 67, 69, 70, 71}},
    {"ub-sierra-gorda", true, {66, 67, 68, 69, 70, 72}},
    {"ub-sog69", true, {66, 67, 68, 69, 70, 72, 118}},
    {"ub-hard-to-die", true, {66, 67, 68, 69, 70, 71, 72}},
    {"ub-shady-job", true, {66, 67}},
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
bool ja2n_ngplus_has_imp();
void ja2n_register_guest_small_face(uint8_t slot, uint16_t eyesX, uint16_t eyesY, uint16_t mouthX, uint16_t mouthY);
bool ja2n_ngplus_format_extract_prompt(bool tactical, char *buf, std::size_t cap, bool *can_extract);
bool ja2n_ngplus_preview_import(char *buf, std::size_t cap, bool *should_prompt);

#endif
