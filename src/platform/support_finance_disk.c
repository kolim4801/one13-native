#ifndef _WIN32
#define _DARWIN_C_SOURCE

#define _POSIX_C_SOURCE 200809L
#endif

#include "support_finance_disk.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <fcntl.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <io.h>
#include <wchar.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

enum { BALANCE_SIZE = 4, RECORD_SIZE = 14 };

static uint32_t read_le32(const unsigned char bytes[4])
{
    return (uint32_t)bytes[0] | (uint32_t)bytes[1] << 8 |
           (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

static int64_t read_signed_le32(const unsigned char bytes[4])
{
    const int64_t value = read_le32(bytes);
    return value > INT32_MAX ? value - (INT64_C(1) << 32) : value;
}

static void write_le32(unsigned char bytes[4], uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i) bytes[i] = (unsigned char)(value >> (8 * i));
}

#ifdef _WIN32
static FILE *open_ledger(const wchar_t *path)
{
    DWORD attrs = GetFileAttributesW(path);
    if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)))
        return NULL;
    return _wfopen(path, L"rb");
}

static FILE *open_replacement(const wchar_t *path, wchar_t **temp)
{
    size_t capacity = wcslen(path) + 52;
    *temp = malloc(capacity * sizeof(**temp));
    if (!*temp) return NULL;
    for (unsigned i = 0; i < 32; ++i) {
        if (swprintf(*temp, capacity, L"%ls.support-%lu-%u", path, (unsigned long)GetCurrentProcessId(), i) < 0)
            break;
        int fd = _wopen(*temp, _O_BINARY | _O_WRONLY | _O_CREAT | _O_EXCL, _S_IREAD | _S_IWRITE);
        if (fd < 0) continue;
        FILE *file = _fdopen(fd, "wb");
        if (file) return file;
        _close(fd);
        DeleteFileW(*temp);
        break;
    }
    free(*temp);
    *temp = NULL;
    return NULL;
}

static bool sync_output(FILE *file) { return _commit(_fileno(file)) == 0; }
static void remove_replacement(const wchar_t *temp) { DeleteFileW(temp); }

static Ja2SupportCreditResult install_replacement(const wchar_t *temp, const wchar_t *path)
{
    return MoveFileExW(temp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) ?
        JA2N_SUPPORT_BOOKED : JA2N_SUPPORT_NOT_BOOKED;
}
#else
static FILE *open_ledger(const char *path)
{
    int fd = open(path, O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
    if (fd < 0) return NULL;
    struct stat attr;
    FILE *file = fstat(fd, &attr) == 0 && S_ISREG(attr.st_mode) ? fdopen(fd, "rb") : NULL;
    if (!file) close(fd);
    return file;
}

static FILE *open_replacement(const char *path, char **temp)
{
    static const char suffix[] = ".support-XXXXXX";
    size_t path_len = strlen(path);
    *temp = malloc(path_len + sizeof(suffix));
    if (!*temp) return NULL;

    memcpy(*temp, path, path_len);
    memcpy(*temp + path_len, suffix, sizeof(suffix));
    int fd = mkstemp(*temp);
    if (fd >= 0) {
        FILE *file = fdopen(fd, "wb");
        if (file) return file;
        close(fd);
        unlink(*temp);
    }
    free(*temp);
    *temp = NULL;
    return NULL;
}

static bool sync_output(FILE *file) { return fsync(fileno(file)) == 0; }
static void remove_replacement(const char *temp) { unlink(temp); }

static Ja2SupportCreditResult install_replacement(const char *temp, const char *path)
{
    const char *slash = strrchr(path, '/');
    char *parent = slash && slash != path ? strndup(path, (size_t)(slash - path)) : NULL;
    if (slash && slash != path && !parent) return JA2N_SUPPORT_NOT_BOOKED;
    int dir = open(parent ? parent : (slash ? "/" : "."), O_RDONLY | O_DIRECTORY);
    free(parent);
    if (dir < 0) return JA2N_SUPPORT_NOT_BOOKED;
    Ja2SupportCreditResult result = JA2N_SUPPORT_NOT_BOOKED;
    if (rename(temp, path) == 0)
        result = fsync(dir) == 0 ? JA2N_SUPPORT_BOOKED : JA2N_SUPPORT_BOOKED_UNSYNCED;
    close(dir);
    return result;
}
#endif

static long ledger_size(FILE *file)
{
    if (fseek(file, 0, SEEK_END) != 0) return -1;
    long size = ftell(file);
    if (size < BALANCE_SIZE || size > INT32_MAX - RECORD_SIZE ||
        (size - BALANCE_SIZE) % RECORD_SIZE || fseek(file, 0, SEEK_SET) != 0) return -1;
    return size;
}

bool ja2n_finance_read_summary(const Ja2FinancePathChar *path, uint32_t world_minute,
                               uint8_t silver_code, uint8_t gold_code, Ja2FinanceSummary *summary)
{
    if (!path || !summary) return false;
    FILE *file = open_ledger(path);
    if (!file) return false;
    unsigned char header[BALANCE_SIZE];
    const long size = ledger_size(file);
    if (size < 0 || fread(header, 1, sizeof(header), file) != sizeof(header)) {
        fclose(file);
        return false;
    }

    Ja2FinanceSummary result = {0};
    result.opening_balance = result.current_balance = read_signed_le32(header);
    const uint32_t today = world_minute / 1440;
    unsigned char entry[RECORD_SIZE];
    for (long offset = BALANCE_SIZE; offset < size; offset += RECORD_SIZE) {
        if (fread(entry, 1, sizeof(entry), file) != sizeof(entry)) {
            fclose(file);
            return false;
        }
        const uint32_t day = read_le32(entry + 2) / 1440;
        const int64_t amount = read_signed_le32(entry + 6);
        if (day >= today) result.opening_balance -= amount;
        Ja2FinanceDay *bucket = day == today ? &result.today :
                                day + 1 == today ? &result.yesterday : NULL;
        if (!bucket) continue;
        if (amount < 0) bucket->expenses -= amount;
        else if (entry[0] == silver_code || entry[0] == gold_code) bucket->mine_income += amount;
        else bucket->other_income += amount;
    }
    if (fclose(file) != 0) return false;
    *summary = result;
    return true;
}
static bool write_ledger(FILE *in, FILE *out, long remaining, uint8_t code,
                         uint8_t second_code, int32_t amount, uint32_t world_minute, int32_t balance)
{
    unsigned char header[BALANCE_SIZE];
    unsigned char record[RECORD_SIZE] = {code, second_code};
    write_le32(header, (uint32_t)balance);
    write_le32(record + 2, world_minute);
    write_le32(record + 6, (uint32_t)amount);
    write_le32(record + 10, (uint32_t)balance);
    if (fwrite(header, 1, sizeof(header), out) != sizeof(header)) return false;

    unsigned char old_records[16384];
    while (remaining > 0) {
        size_t chunk = remaining < (long)sizeof(old_records) ? (size_t)remaining : sizeof(old_records);
        if (fread(old_records, 1, chunk, in) != chunk ||
            fwrite(old_records, 1, chunk, out) != chunk) return false;
        remaining -= (long)chunk;
    }
    return fgetc(in) == EOF && !ferror(in) &&
           fwrite(record, 1, sizeof(record), out) == sizeof(record) &&
           fflush(out) == 0 && sync_output(out);
}

Ja2SupportCreditResult ja2n_mine_patch_ledger(const Ja2FinancePathChar *path, uint8_t code,
                                            uint8_t second_code, int32_t amount, uint32_t world_minute,
                                            Ja2SupportLedger *ledger)
{
    if (!path || !ledger || !amount)
        return JA2N_SUPPORT_NOT_BOOKED;
    FILE *input = open_ledger(path);
    if (!input) return JA2N_SUPPORT_NOT_BOOKED;

    Ja2SupportCreditResult result = JA2N_SUPPORT_NOT_BOOKED;
    Ja2FinancePathChar *temp = NULL;
    long size = ledger_size(input);
    unsigned char header[BALANCE_SIZE];
    if (size < 0 || fread(header, 1, sizeof(header), input) != sizeof(header)) goto done;

    const int64_t previous = read_signed_le32(header);
    if (previous + amount > INT32_MAX || (amount < 0 && previous + amount < 0)) goto done;
    int32_t balance = (int32_t)(previous + amount);

    FILE *output = open_replacement(path, &temp);
    if (!output) goto done;
    bool ok = write_ledger(input, output, size - BALANCE_SIZE, code, second_code, amount, world_minute, balance);
    if (fclose(output) != 0) ok = false;
    if (fclose(input) != 0) ok = false;
    input = NULL;
    if (!ok) goto done;

    result = install_replacement(temp, path);
    if (result != JA2N_SUPPORT_NOT_BOOKED) {
        ledger->balance = balance;
        ledger->records = (uint32_t)((size - BALANCE_SIZE) / RECORD_SIZE) + 1;
    }

done:
    if (input) fclose(input);
    if (temp && result == JA2N_SUPPORT_NOT_BOOKED) remove_replacement(temp);
    free(temp);
    return result;
}

Ja2SupportCreditResult ja2n_support_patch_ledger(const Ja2FinancePathChar *path, uint8_t code,
                                                int32_t amount, uint32_t world_minute,
                                                Ja2SupportLedger *ledger)
{
    if (amount <= 0 || amount > JA2N_SUPPORT_MAX_CREDIT)
        return JA2N_SUPPORT_NOT_BOOKED;
    return ja2n_mine_patch_ledger(path, code, 0, amount, world_minute, ledger);
}
