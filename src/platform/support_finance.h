#ifndef JA2N_SUPPORT_FINANCE_H
#define JA2N_SUPPORT_FINANCE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { JA2N_SUPPORT_MAX_CREDIT = 10000 };

typedef enum {
    JA2N_SUPPORT_NOT_BOOKED = 0,
    JA2N_SUPPORT_BOOKED = 1,
    JA2N_SUPPORT_BOOKED_UNSYNCED = 2,
} Ja2SupportCreditResult;

/* Call on the game thread while serialized with ordinary finance and save
 * operations. The amount is in game dollars and the time must match the game
 * clock. Either booked result means the native balance and record changed.
 * UNSYNCED means a replacement occurred but its durability was unconfirmed.
 * The caller owns cross-save claim reservation and duplicate detection. */
Ja2SupportCreditResult ja2n_support_book_credit(int32_t amount, uint32_t world_minute);
Ja2SupportCreditResult ja2n_book_mine_income(int32_t amount, uint32_t world_minute);
Ja2SupportCreditResult ja2n_book_mine_contribution(uint8_t mine, int32_t amount, uint32_t due);

#ifdef __cplusplus
}
#endif

#endif
