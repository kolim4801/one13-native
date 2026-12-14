#ifndef JA2N_SUPPORT_FINANCE_DISK_H
#define JA2N_SUPPORT_FINANCE_DISK_H

#include "support_finance.h"
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
typedef wchar_t Ja2FinancePathChar;
#else
typedef char Ja2FinancePathChar;
#endif

typedef struct {
    int32_t balance;
    uint32_t records;
} Ja2SupportLedger;

typedef struct {
    int64_t mine_income, other_income, expenses;
} Ja2FinanceDay;

typedef struct {
    Ja2FinanceDay today, yesterday;
    int64_t opening_balance, current_balance;
} Ja2FinanceSummary;

bool ja2n_finance_read_summary(const Ja2FinancePathChar *path, uint32_t world_minute,
                               uint8_t silver_code, uint8_t gold_code, Ja2FinanceSummary *summary);

/* Private disk operation for an existing ledger in the writable campaign
 * profile. Leaves the result object unchanged if the ledger was not replaced. */
Ja2SupportCreditResult ja2n_support_patch_ledger(const Ja2FinancePathChar *path, uint8_t code,
                                                int32_t amount, uint32_t world_minute,
                                                Ja2SupportLedger *ledger);
Ja2SupportCreditResult ja2n_mine_patch_ledger(const Ja2FinancePathChar *path, uint8_t code,
                                            uint8_t mine, int32_t amount, uint32_t world_minute,
                                            Ja2SupportLedger *ledger);

#ifdef __cplusplus
}
#endif

#endif
