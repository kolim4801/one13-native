#include "ja2c_core.h"
#include <stdio.h>
#include <string.h>

/* Write a tiny stored ZIP with all eight required dialogue files. */
static void le(FILE* out, unsigned long value, unsigned bytes) {
    for (unsigned i = 0; i < bytes; ++i) {
        fputc((int)(value & 255), out);
        value >>= 8;
    }
}

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    FILE* out = fopen(argv[1], "wb");
    if (!out) return 1;
    const char* const languages[] = {"English", "German", "Polish", "Russian"};
    const char data[] = "original dialogue\n";
    const unsigned length = sizeof(data) - 1;
    uint32_t crc = ja2c_crc32_bytes(data, length);
    char names[8][96];
    long offsets[8];
    for (unsigned i = 0; i < 8; ++i) {
        snprintf(names[i], sizeof(names[i]), "Data-Legion2-Language/%s/NPCData/%s.EDT",
                 languages[i / 2], i % 2 ? "101" : "060");
        offsets[i] = ftell(out);
        le(out, 0x04034b50, 4); le(out, 20, 2);
        le(out, 0, 2); le(out, 0, 2); le(out, 0, 4);
        le(out, crc, 4); le(out, length, 4); le(out, length, 4);
        le(out, strlen(names[i]), 2); le(out, 0, 2);
        fputs(names[i], out); fwrite(data, 1, length, out);
    }
    long central = ftell(out);
    for (unsigned i = 0; i < 8; ++i) {
        le(out, 0x02014b50, 4); le(out, 20, 2); le(out, 20, 2);
        le(out, 0, 2); le(out, 0, 2); le(out, 0, 4);
        le(out, crc, 4); le(out, length, 4); le(out, length, 4);
        le(out, strlen(names[i]), 2); le(out, 0, 2); le(out, 0, 2);
        le(out, 0, 2); le(out, 0, 2); le(out, 0, 4); le(out, (unsigned long)offsets[i], 4);
        fputs(names[i], out);
    }
    long end = ftell(out);
    le(out, 0x06054b50, 4); le(out, 0, 2); le(out, 0, 2);
    le(out, 8, 2); le(out, 8, 2);
    le(out, (unsigned long)(end - central), 4); le(out, (unsigned long)central, 4); le(out, 0, 2);
    int failed = ferror(out);
    if (fclose(out) != 0 || failed) return 1;
    char hash[65];
    if (!ja2c_sha256_file(argv[1], hash)) return 1;
    printf("%ld %s\n", end + 22, hash);
    return 0;
}
