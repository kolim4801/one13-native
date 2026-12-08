#define _POSIX_C_SOURCE 200809L
#define _FILE_OFFSET_BITS 64

#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define SLF_FSEEK(f, off, w) _fseeki64(f, off, w)
#define SLF_FTELL(f) _ftelli64(f)
#else
#define SLF_FSEEK(f, off, w) fseeko(f, off, w)
#define SLF_FTELL(f) ftello(f)
#endif

static void normalize_path_slashes(char* p) {
    for (; *p; ++p) if (*p == '\\') *p = '/';
}

static bool read_u32le(FILE* f, uint32_t* val) {
    uint8_t buf[4];
    if (fread(buf, 1, 4, f) != 4) return false;
    *val = (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
    return true;
}

static bool read_u16le(FILE* f, uint16_t* val) {
    uint8_t buf[2];
    if (fread(buf, 1, 2, f) != 2) return false;
    *val = (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
    return true;
}

static bool get_slf_header(FILE* f, uint64_t fsize, uint32_t* num_entries, uint64_t* dir_start, size_t* stride) {
    if (fsize < 532) return false;
    if (SLF_FSEEK(f, 512, SEEK_SET) != 0) return false;
    if (!read_u32le(f, num_entries)) return false;
    if (*num_entries == 0 || *num_entries >= 500000) return false;
    if (SLF_FSEEK(f, 522, SEEK_SET) != 0) return false;
    uint16_t version_raw;
    if (!read_u16le(f, &version_raw)) return false;
    uint16_t ver = (version_raw >> 8) ? (version_raw >> 8) : version_raw;
    *stride = (ver <= 1) ? 276u : 280u;
    uint64_t dir_bytes = (uint64_t)*num_entries * (uint64_t)*stride;
    if (dir_bytes > fsize - 532) return false;
    *dir_start = fsize - dir_bytes;
    return true;
}

bool ja2c_slf_valid(const char* slf_path) {
    FILE* f = fopen(slf_path, "rb");
    if (!f) return false;
    SLF_FSEEK(f, 0, SEEK_END);
    uint64_t fsize = (uint64_t)SLF_FTELL(f);
    uint32_t num_entries;
    uint64_t dir_start;
    size_t stride;
    if (!get_slf_header(f, fsize, &num_entries, &dir_start, &stride)) { fclose(f); return false; }
    SLF_FSEEK(f, dir_start, SEEK_SET);
    for (uint32_t i = 0; i < num_entries; ++i) {
        char ename[257];
        if (fread(ename, 1, 256, f) != 256) { fclose(f); return false; }
        ename[256] = '\0';
        normalize_path_slashes(ename);
        uint32_t offset, length;
        if (!read_u32le(f, &offset) || !read_u32le(f, &length)) { fclose(f); return false; }
        uint8_t state;
        if (fread(&state, 1, 1, f) != 1) { fclose(f); return false; }
        SLF_FSEEK(f, stride - 265, SEEK_CUR);
        if (state == 0) {
            if (ename[0] == '\0') { fclose(f); return false; }
            if (strstr(ename, "..") || ename[0] == '/' || strchr(ename, ':')) { fclose(f); return false; }
            if (offset < 532 || offset > dir_start || length > dir_start - offset) { fclose(f); return false; }
        } else if (state != 1 && state != 0xfe && state != 0xff) { fclose(f); return false; }
    }
    fclose(f);
    return true;
}

bool ja2c_slf_extract_entry(const char* slf_path, const char* wanted_rel, uint8_t** out_buf, size_t* out_len) {
    *out_buf = NULL; if (out_len) *out_len = 0;
    FILE* f = fopen(slf_path, "rb");
    if (!f) return false;
    SLF_FSEEK(f, 0, SEEK_END);
    uint64_t fsize = (uint64_t)SLF_FTELL(f);
    uint32_t num_entries;
    uint64_t dir_start;
    size_t stride;
    if (!get_slf_header(f, fsize, &num_entries, &dir_start, &stride)) { fclose(f); return false; }

    char want[256];
    strncpy(want, wanted_rel, 255); want[255] = '\0';
    ja2c_normalize_slashes(want);
    if (want[0] == '.') {
        if (want[1] == '/') memmove(want, want + 2, strlen(want) - 1);
    }
    SLF_FSEEK(f, dir_start, SEEK_SET);
    for (uint32_t i = 0; i < num_entries; ++i) {
        char ename[257];
        if (fread(ename, 1, 256, f) != 256) { break; }
        ename[256] = '\0';
        normalize_path_slashes(ename);
        uint32_t offset, length;
        if (!read_u32le(f, &offset) || !read_u32le(f, &length)) { break; }
        uint8_t state;
        if (fread(&state, 1, 1, f) != 1) { break; }
        SLF_FSEEK(f, stride - 265, SEEK_CUR);
        if (state == 0) {
            char normalized[257];
            strncpy(normalized, ename, 256); normalized[256] = '\0';
            ja2c_normalize_slashes(normalized);
            bool match = (ja2c_strcasecmp(normalized, want) == 0);
            if (!match) {
                char* last_slash = strrchr(normalized, '/');
                if (last_slash && ja2c_strcasecmp(last_slash + 1, want) == 0) match = true;
            }
            if (match) {
                if (offset >= 532 && offset <= dir_start && length <= (dir_start - offset) && length <= 256*1024*1024) {
                    *out_buf = malloc(length ? length : 1);
                    if (!*out_buf) { fclose(f); return false; }
                    SLF_FSEEK(f, offset, SEEK_SET);
                    if (length > 0 && fread(*out_buf, 1, length, f) != length) { free(*out_buf); *out_buf = NULL; fclose(f); return false; }
                    *out_len = length;
                    fclose(f);
                    return true;
                }
            }
        }
    }
    fclose(f);
    return false;
}

int ja2c_slf_extract_imp_faces(const char* faces_slf_path, const char* dst_impfaces_dir) {
    FILE* f = fopen(faces_slf_path, "rb");
    if (!f) return 0;
    SLF_FSEEK(f, 0, SEEK_END);
    uint64_t fsize = (uint64_t)SLF_FTELL(f);
    uint32_t num_entries;
    uint64_t dir_start;
    size_t stride;
    if (!get_slf_header(f, fsize, &num_entries, &dir_start, &stride)) { fclose(f); return 0; }
    int extracted = 0;
    SLF_FSEEK(f, dir_start, SEEK_SET);
    for (uint32_t i = 0; i < num_entries; ++i) {
        char ename[257];
        if (fread(ename, 1, 256, f) != 256) break;
        ename[256] = '\0';
        normalize_path_slashes(ename);
        uint32_t offset, length;
        if (!read_u32le(f, &offset) || !read_u32le(f, &length)) break;
        uint8_t state;
        if (fread(&state, 1, 1, f) != 1) break;
        SLF_FSEEK(f, stride - 265, SEEK_CUR);
        if (state == 0 && !strstr(ename, "..") && ename[0] != '/' && !strchr(ename, ':')) {
            char* bn = (char*)ja2c_basename(ename);
            if (strlen(bn) == 7 && ja2c_strcasecmp(bn + 3, ".sti") == 0 && bn[0] == '2' && (bn[1] == '0' || bn[1] == '1') && bn[2] >= '0' && bn[2] <= '9') {
                if (offset >= 532 && offset <= dir_start && length <= dir_start - offset && length <= 64u * 1024u * 1024u) {
                    char out_path[JA2C_MAX_PATH];
                    ja2c_ci_dst(dst_impfaces_dir, ename, out_path, sizeof(out_path));
                    if (!ja2c_file_exists(out_path)) {
                        char dir[JA2C_MAX_PATH];
                        ja2c_parent_dir(dir, sizeof(dir), out_path);
                        ja2c_mkdir_p(dir);
                        uint8_t* buf = malloc(length ? length : 1);
                        if (buf) {
                            uint64_t pos = (uint64_t)SLF_FTELL(f);
                            SLF_FSEEK(f, offset, SEEK_SET);
                            if (fread(buf, 1, length, f) == length) {
                                if (ja2c_write_file_atomic(out_path, buf, length)) extracted++;
                            }
                            SLF_FSEEK(f, pos, SEEK_SET);
                            free(buf);
                        }
                    }
                }
            }
        }
    }
    fclose(f);
    return extracted;
}
