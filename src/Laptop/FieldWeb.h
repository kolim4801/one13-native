// Modified 2026-12-15 by the JA2 Native Port contributors: declare conquest arrival recording.
// Modified 2026-12-12 by the JA2 Native Port contributors: connect campaign notices to strategic events.
#ifndef JA2N_FIELD_WEB_H
#define JA2N_FIELD_WEB_H

#include <cstdint>

void EnterFieldWebHomeLink();
void InitFieldWebRunId();
void ResumeFieldWebDailyGame(uint64_t legacy_seed = 0);
void SaveFieldWebDailyGame();
void RecordFieldWebEncounter(uint8_t npc, uint8_t merc, int8_t approach);
void RecordFieldWebSectorReturn(int16_t x, int16_t y, int8_t level);
void RecordFieldWebGroundArrival(uint8_t from, uint8_t to);
#ifdef JA2UB
void RecordFieldWebConquestArrivals(int16_t x, int16_t y, int8_t z);
#endif
void RecordFieldWebRepair(int16_t x, int16_t y, int8_t level);
void RecordFieldWebLocalTraining(int16_t x, int16_t y, int8_t level);
bool HasFieldWebEncounter(uint8_t npc);
struct FieldWebMailReceipt {
    int choice;
    uint32_t minute;
};
bool ReadFieldWebMailReply(uint64_t key, FieldWebMailReceipt &receipt);
bool RecordFieldWebMailReply(uint64_t key, int context, int choice, FieldWebMailReceipt &receipt);
bool PayFieldWebMineContribution(uint8_t mine, uint32_t due, int32_t amount);
void RecordFieldWebMineCancellation(uint8_t mine, uint32_t due);
void BeginFieldWebMilitiaTraining(uint8_t sector, bool recruiting, bool mobile);
void EndFieldWebMilitiaTraining(uint8_t sector, bool mobile);
void ExpireFieldWebPickup();
unsigned FieldWebMilitiaTrainingProgress(uint8_t sector, uint16_t points, bool mobile);
void ExitFieldWebHomeLink();
void RenderFieldWebHomeLink();
void EnterFieldWeb();
void ExitFieldWeb();
void RenderFieldWeb();
void HandleFieldWeb();
const char16_t *FieldWebTitle();

#endif
