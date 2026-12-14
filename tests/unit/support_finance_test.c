#define _DARWIN_C_SOURCE

#define _POSIX_C_SOURCE 200809L
#include "support_finance_disk.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void write_bytes(const char *file, const unsigned char *data, size_t size)
{
    FILE *stream = fopen(file, "wb");
    assert(stream);
    assert(fwrite(data, 1, size, stream) == size);
    assert(fclose(stream) == 0);
}

static void expect_bytes(const char *file, const unsigned char *expected, size_t size)
{
    unsigned char actual[64];
    assert(size <= sizeof(actual));
    FILE *stream = fopen(file, "rb");
    assert(stream);
    assert(fread(actual, 1, sizeof(actual), stream) == size);
    assert(!ferror(stream));
    assert(fclose(stream) == 0);
    assert(memcmp(expected, actual, size) == 0);
}

static void check_daily_summary(const char *file)
{
    const unsigned char opening[] = {0xb0, 0x04, 0, 0}; /* 1200 carried into this ledger */
    const uint32_t day = 1440;
    const uint8_t silver = 17, gold = 16, donation = 35, other = 1;
    Ja2SupportLedger result = {0};
    Ja2FinanceSummary summary = {0};
    write_bytes(file, opening, sizeof(opening));
    assert(ja2n_mine_patch_ledger(file, other, 0, 100, day + 9 * 60, &result) == JA2N_SUPPORT_BOOKED);
    assert(ja2n_mine_patch_ledger(file, silver, 0, 2250, 31 * day, &result) == JA2N_SUPPORT_BOOKED);
    assert(ja2n_mine_patch_ledger(file, donation, 2, -75, 31 * day + 7 * 60, &result) == JA2N_SUPPORT_BOOKED);
    assert(ja2n_finance_read_summary(file, 31 * day + 7 * 60, silver, gold, &summary));
    assert(summary.yesterday.mine_income == 0 && summary.yesterday.other_income == 0 && summary.yesterday.expenses == 0);
    assert(summary.today.mine_income == 2250 && summary.today.other_income == 0 && summary.today.expenses == 75);
    assert(summary.opening_balance == 1300 && summary.current_balance == 3475);

    /* A delayed entry for yesterday still belongs to yesterday. */
    assert(ja2n_mine_patch_ledger(file, gold, 0, 300, 31 * day - 1, &result) == JA2N_SUPPORT_BOOKED);
    assert(ja2n_mine_patch_ledger(file, other, 0, 40, 31 * day - 10, &result) == JA2N_SUPPORT_BOOKED);
    assert(ja2n_finance_read_summary(file, 31 * day + 7 * 60, silver, gold, &summary));
    assert(summary.yesterday.mine_income == 300 && summary.yesterday.other_income == 40 && summary.yesterday.expenses == 0);
    assert(summary.today.mine_income == 2250 && summary.today.other_income == 0 && summary.today.expenses == 75);
    assert(summary.opening_balance == 1640 && summary.current_balance == 3815);

    const unsigned char corrupt[] = {1, 0, 0, 0, 35};
    write_bytes(file, corrupt, sizeof(corrupt));
    assert(!ja2n_finance_read_summary(file, 31 * day, silver, gold, &summary));
    assert(summary.current_balance == 3815);
}

int main(void)
{
    char dir[] = "/tmp/ja2-support-finance.XXXXXX";
    assert(mkdtemp(dir));
    char path[128];
    assert(snprintf(path, sizeof(path), "%s/finances.dat", dir) > 0);

    const unsigned char entry[] = {
        0xe8, 0x03, 0, 0,                    /* balance = 1000 */
        1, 0, 0xe0, 0x01, 0, 0,              /* original record, time = 480 */
        0xe8, 0x03, 0, 0, 0xe8, 0x03, 0, 0, /* amount and balance */
    };
    const unsigned char credited[] = {
        0x4c, 0x04, 0, 0,                    /* balance = 1100 */
        1, 0, 0xe0, 0x01, 0, 0,
        0xe8, 0x03, 0, 0, 0xe8, 0x03, 0, 0,
        34, 0, 0x90, 0x05, 0, 0,             /* support fund, time = 1424 */
        100, 0, 0, 0, 0x4c, 0x04, 0, 0,
    };

    Ja2SupportLedger result = {0};
    write_bytes(path, entry, sizeof(entry));
    assert(ja2n_support_patch_ledger(path, 34, 100, 1424, &result) == JA2N_SUPPORT_BOOKED);
    assert(result.balance == 1100 && result.records == 2);
    expect_bytes(path, credited, sizeof(credited));

    assert(ja2n_support_patch_ledger(path, 34, 0, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    assert(ja2n_support_patch_ledger(path, 34, -1, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    assert(ja2n_support_patch_ledger(path, 34, JA2N_SUPPORT_MAX_CREDIT + 1, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    expect_bytes(path, credited, sizeof(credited));

    const unsigned char contributed[] = {
        0xe7, 0x03, 0, 0,                    /* balance = 999 */
        1, 0, 0xe0, 0x01, 0, 0,
        0xe8, 0x03, 0, 0, 0xe8, 0x03, 0, 0,
        35, 3, 0x90, 0x05, 0, 0,             /* mine 3, time = 1424 */
        0xff, 0xff, 0xff, 0xff, 0xe7, 0x03, 0, 0,
    };
    write_bytes(path, entry, sizeof(entry));
    assert(ja2n_mine_patch_ledger(path, 35, 3, -1001, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    expect_bytes(path, entry, sizeof(entry));
    assert(ja2n_mine_patch_ledger(path, 35, 3, -1, 1424, &result) == JA2N_SUPPORT_BOOKED);
    assert(result.balance == 999 && result.records == 2);
    expect_bytes(path, contributed, sizeof(contributed));

    const unsigned char capped[] = {0xff, 0xff, 0xff, 0x7f};
    write_bytes(path, capped, sizeof(capped));
    assert(ja2n_support_patch_ledger(path, 34, 1, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    assert(result.balance == 999 && result.records == 2);
    expect_bytes(path, capped, sizeof(capped));

    write_bytes(path, entry, sizeof(entry) - 1);
    assert(ja2n_support_patch_ledger(path, 34, 100, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    expect_bytes(path, entry, sizeof(entry) - 1);

    check_daily_summary(path);
    assert(unlink(path) == 0);
    assert(ja2n_support_patch_ledger(path, 34, 100, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    assert(access(path, F_OK) != 0);

    assert(symlink("missing-ledger", path) == 0);
    assert(ja2n_support_patch_ledger(path, 34, 100, 1424, &result) == JA2N_SUPPORT_NOT_BOOKED);
    assert(unlink(path) == 0);
    assert(rmdir(dir) == 0);
    return 0;
}
