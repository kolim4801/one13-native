#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#define _FILE_OFFSET_BITS 64
#endif

#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#define FSEEK(f, off, origin) _fseeki64(f, (int64_t)(off), origin)
#define FTELL(f) ((uint64_t)_ftelli64(f))
#define FTELL_I64(f) ((int64_t)_ftelli64(f))
#else
#include <unistd.h>
#include <sys/stat.h>
#define FSEEK(f, off, origin) fseeko(f, (off_t)(off), origin)
#define FTELL(f) ((uint64_t)ftello(f))
#define FTELL_I64(f) ((int64_t)ftello(f))
#endif

static uint16_t read_u16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static uint32_t read_u32(const uint8_t* p) {
    return (uint32_t)((uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24));
}
static uint64_t read_u64(const uint8_t* p) {
    return (uint64_t)read_u32(p) | ((uint64_t)read_u32(p + 4) << 32);
}

void ja2c_zip_close(Ja2ZipArchive* za) {
    if (za->entries) {
        free(za->entries);
    }
    memset(za, 0, sizeof(*za));
}

bool ja2c_zip_open(Ja2ZipArchive* za, const char* path, char* err, size_t errsz) {
    char dummy_err[1];
    if (!err || errsz == 0) { err = dummy_err; errsz = sizeof(dummy_err); }
    if (!za || !path || !path[0]) { snprintf(err, errsz, "Invalid ZIP arguments"); return false; }
    if (strlen(path) >= JA2C_MAX_PATH) { snprintf(err, errsz, "ZIP path too long"); return false; }
    memset(za, 0, sizeof(*za));
    snprintf(za->path, sizeof(za->path), "%s", path);

    FILE* f = fopen(path, "rb");
    if (!f) {
        snprintf(err, errsz, "Failed to open ZIP: %s", path);
        return false;
    }

    if (FSEEK(f, 0, SEEK_END) != 0) {
        snprintf(err, errsz, "Seek to end failed");
        fclose(f);
        return false;
    }
    int64_t fsz_i = FTELL_I64(f);
    if (fsz_i < 0) {
        snprintf(err, errsz, "Tell failed");
        fclose(f);
        return false;
    }
    uint64_t file_size = (uint64_t)fsz_i;
    if (file_size < 22) {
        snprintf(err, errsz, "ZIP too small");
        fclose(f);
        return false;
    }

    uint64_t scan_size = (file_size < 65536u + 22u) ? file_size : (65536u + 22u);
    uint64_t scan_start = file_size - scan_size;
    uint8_t* buf = malloc(scan_size ? (size_t)scan_size : 1);
    if (!buf) { fclose(f); return false; }
    if (FSEEK(f, scan_start, SEEK_SET) != 0) {
        snprintf(err, errsz, "Seek failed");
        free(buf);
        fclose(f);
        return false;
    }
    if (fread(buf, 1, (size_t)scan_size, f) != (size_t)scan_size) {
        snprintf(err, errsz, "Failed reading tail");
        free(buf);
        fclose(f);
        return false;
    }

    int64_t eocd_pos = -1;
    for (int64_t i = (int64_t)scan_size - 22; i >= 0; --i) {
        if (buf[i] == 0x50 && buf[i + 1] == 0x4b && buf[i + 2] == 0x05 && buf[i + 3] == 0x06) {
            uint16_t cmlen = read_u16(buf + i + 20);
            if ((uint64_t)scan_start + (uint64_t)i + 22u + (uint64_t)cmlen == file_size) {
                eocd_pos = (int64_t)scan_start + i;
                break;
            }
        }
    }
    free(buf);

    if (eocd_pos < 0) {
        snprintf(err, errsz, "EOCD not found");
        fclose(f);
        return false;
    }

    uint8_t eocd[22];
    if (FSEEK(f, eocd_pos, SEEK_SET) != 0) { snprintf(err, errsz, "Seek failed"); fclose(f); return false; }
    if (fread(eocd, 1, 22, f) != 22) { snprintf(err, errsz, "Failed reading EOCD"); fclose(f); return false; }

    uint64_t cd_entries = read_u16(eocd + 10);
    uint64_t cd_size = read_u32(eocd + 12);
    uint64_t cd_offset = read_u32(eocd + 16);

    bool z64_ok = false;
    if (eocd_pos >= 20) {
        uint8_t loc[20];
        if (FSEEK(f, eocd_pos - 20, SEEK_SET) == 0) {
            if (fread(loc, 1, 20, f) == 20 && read_u32(loc) == 0x07064b50u) {
                uint64_t z64_off = read_u64(loc + 8);
                if (file_size >= 56 && z64_off <= file_size - 56) {
                    uint8_t z64[56];
                    if (FSEEK(f, z64_off, SEEK_SET) == 0) {
                        if (fread(z64, 1, 56, f) == 56 && read_u32(z64) == 0x06064b50u) {
                            cd_entries = read_u64(z64 + 32);
                            cd_size = read_u64(z64 + 40);
                            cd_offset = read_u64(z64 + 48);
                            z64_ok = true;
                        }
                    }
                }
            }
        }
    }

    if (cd_entries == 0xFFFFu || cd_size == 0xFFFFFFFFu || cd_offset == 0xFFFFFFFFu) {
        if (!z64_ok) {
            snprintf(err, errsz, "ZIP64 required but missing or invalid");
            fclose(f);
            return false;
        }
    }

    if (cd_size > 256u * 1024u * 1024u || cd_offset > file_size || cd_size > file_size - cd_offset) {
        snprintf(err, errsz, "Invalid CD bounds");
        fclose(f);
        return false;
    }
    if (cd_entries > cd_size / 46u || cd_entries > (uint64_t)(SIZE_MAX / sizeof(Ja2ZipEntry))) {
        snprintf(err, errsz, "Invalid CD entry count");
        fclose(f);
        return false;
    }

    uint8_t* cd_buf = malloc(cd_size ? (size_t)cd_size : 1);
    if (!cd_buf) { fclose(f); return false; }
    if (FSEEK(f, cd_offset, SEEK_SET) != 0) { snprintf(err, errsz, "Seek failed"); free(cd_buf); fclose(f); return false; }
    if (cd_size > 0 && fread(cd_buf, 1, (size_t)cd_size, f) != (size_t)cd_size) { free(cd_buf); fclose(f); return false; }
    fclose(f);

    za->entries = calloc(cd_entries ? (size_t)cd_entries : 1, sizeof(Ja2ZipEntry));
    if (!za->entries) { free(cd_buf); return false; }
    za->count = 0;
    size_t pos = 0;
    for (uint64_t i = 0; i < cd_entries; ++i) {
        if (pos + 46 > (size_t)cd_size || read_u32(cd_buf + pos) != 0x02014b50u) {
            snprintf(err, errsz, "Corrupt central directory");
            ja2c_zip_close(za);
            free(cd_buf);
            return false;
        }
        uint16_t name_len = read_u16(cd_buf + pos + 28);
        uint16_t extra_len = read_u16(cd_buf + pos + 30);
        uint16_t comment_len = read_u16(cd_buf + pos + 32);
        if (pos + 46 + name_len + extra_len + comment_len > (size_t)cd_size) { ja2c_zip_close(za); free(cd_buf); return false; }
        if (name_len >= JA2C_MAX_PATH) { ja2c_zip_close(za); free(cd_buf); return false; }
        if (memchr(cd_buf + pos + 46, '\0', name_len) != NULL) { ja2c_zip_close(za); free(cd_buf); return false; }
        Ja2ZipEntry* e = &za->entries[za->count++];
        memset(e, 0, sizeof(*e));
        e->method = read_u16(cd_buf + pos + 10);
        e->crc32 = read_u32(cd_buf + pos + 16);
        e->comp_size = read_u32(cd_buf + pos + 20);
        e->uncomp_size = read_u32(cd_buf + pos + 24);
        e->ext_attr = read_u32(cd_buf + pos + 38);
        e->local_header_offset = read_u32(cd_buf + pos + 42);
        memcpy(e->name, cd_buf + pos + 46, name_len);
        e->name[name_len] = '\0';
        size_t extra_pos = pos + 46 + name_len;
        size_t extra_end = extra_pos + extra_len;
        while (extra_pos + 4 <= extra_end) {
            uint16_t tag = read_u16(cd_buf + extra_pos);
            uint16_t size = read_u16(cd_buf + extra_pos + 2);
            if (extra_pos + 4 + size > extra_end) break;
            if (tag == 0x0001) {
                size_t field_pos = extra_pos + 4;
                size_t field_end = field_pos + size;
                if (e->uncomp_size == 0xFFFFFFFFu && field_pos + 8 <= field_end) { e->uncomp_size = read_u64(cd_buf + field_pos); field_pos += 8; }
                if (e->comp_size == 0xFFFFFFFFu && field_pos + 8 <= field_end) { e->comp_size = read_u64(cd_buf + field_pos); field_pos += 8; }
                if (e->local_header_offset == 0xFFFFFFFFu && field_pos + 8 <= field_end) { e->local_header_offset = read_u64(cd_buf + field_pos); field_pos += 8; }
            }
            extra_pos += 4 + size;
        }
        e->is_symlink = ((e->ext_attr >> 16) & 0xF000u) == 0xA000u;
        e->is_dir = (name_len > 0 && (e->name[name_len - 1] == '/' || e->name[name_len - 1] == '\\'));
        pos += 46 + name_len + extra_len + comment_len;
    }
    free(cd_buf);
    return true;
}

static bool read_entry_fp(FILE* f, uint64_t file_size, const Ja2ZipEntry* e, uint8_t** out_buf, char* err, size_t errsz) {
    char dummy_err[1];
    if (!err || errsz == 0) { err = dummy_err; errsz = sizeof(dummy_err); }
    *out_buf = NULL;
    if (e->comp_size > 512u * 1024u * 1024u || e->uncomp_size > 512u * 1024u * 1024u) {
        snprintf(err, errsz, "ZIP entry too large");
        return false;
    }
    if (e->local_header_offset >= file_size) {
        snprintf(err, errsz, "Invalid local header offset");
        return false;
    }
    if (FSEEK(f, e->local_header_offset, SEEK_SET) != 0) {
        snprintf(err, errsz, "Seek to local header failed");
        return false;
    }
    uint8_t lfh[30];
    if (fread(lfh, 1, 30, f) != 30) {
        snprintf(err, errsz, "Failed reading local header");
        return false;
    }
    if (read_u32(lfh) != 0x04034b50u) {
        snprintf(err, errsz, "Invalid ZIP local header signature");
        return false;
    }
    if (read_u16(lfh + 6) & 1u) {
        snprintf(err, errsz, "Encrypted ZIP entry unsupported");
        return false;
    }
    uint64_t data_off = e->local_header_offset + 30 + read_u16(lfh + 26) + read_u16(lfh + 28);
    if (data_off > file_size || e->comp_size > file_size - data_off) {
        snprintf(err, errsz, "Invalid ZIP entry data offset");
        return false;
    }
    uint8_t* comp = malloc(e->comp_size ? (size_t)e->comp_size : 1);
    if (!comp) return false;
    if (e->comp_size > 0) {
        if (FSEEK(f, data_off, SEEK_SET) != 0 || fread(comp, 1, (size_t)e->comp_size, f) != (size_t)e->comp_size) {
            snprintf(err, errsz, "Failed reading ZIP entry data");
            free(comp);
            return false;
        }
    }
    if (e->method == 0) {
        if (e->comp_size != e->uncomp_size) {
            snprintf(err, errsz, "Stored ZIP size mismatch");
            free(comp);
            return false;
        }
        *out_buf = comp;
    } else if (e->method == 8) {
        if (!ja2c_inflate_raw(comp, (size_t)e->comp_size, out_buf, (size_t)e->uncomp_size, err, errsz)) {
            free(comp);
            return false;
        }
        free(comp);
    } else {
        snprintf(err, errsz, "Unsupported ZIP compression method %u", (unsigned)e->method);
        free(comp);
        return false;
    }
    if (ja2c_crc32_bytes(*out_buf, (size_t)e->uncomp_size) != e->crc32) {
        snprintf(err, errsz, "ZIP CRC32 mismatch");
        free(*out_buf);
        *out_buf = NULL;
        return false;
    }
    return true;
}

bool ja2c_zip_read_entry(const Ja2ZipArchive* za, const Ja2ZipEntry* e, uint8_t** out_buf, char* err, size_t errsz) {
    if (!za || !e || !out_buf) return false;
    FILE* f = fopen(za->path, "rb");
    if (!f) {
        if (err && errsz) snprintf(err, errsz, "Failed to open ZIP: %s", za->path);
        return false;
    }
    if (FSEEK(f, 0, SEEK_END) != 0) {
        if (err && errsz) snprintf(err, errsz, "Seek failed");
        fclose(f);
        return false;
    }
    int64_t fsz_i = FTELL_I64(f);
    if (fsz_i < 0) {
        if (err && errsz) snprintf(err, errsz, "Tell failed");
        fclose(f);
        return false;
    }
    bool ok = read_entry_fp(f, (uint64_t)fsz_i, e, out_buf, err, errsz);
    fclose(f);
    return ok;
}

bool ja2c_zip_extract_direct_layers(const char* zip_path, const char* dst_dir, bool block_data_slfs, const Ja2HashSet* base_hashes, int* files_written_out, Ja2ZipExtractCb cb, void* userdata, char* err, size_t errsz) {
    if (files_written_out) *files_written_out = 0;
    if (!dst_dir || !dst_dir[0]) {
        if (err && errsz) snprintf(err, errsz, "Invalid destination directory");
        return false;
    }
    Ja2ZipArchive za;
    if (!ja2c_zip_open(&za, zip_path, err, errsz)) return false;
    FILE* zf = fopen(za.path, "rb");
    if (!zf) {
        if (err && errsz) snprintf(err, errsz, "Failed to open ZIP: %s", za.path);
        ja2c_zip_close(&za);
        return false;
    }
    if (FSEEK(zf, 0, SEEK_END) != 0) {
        if (err && errsz) snprintf(err, errsz, "Seek failed");
        fclose(zf); ja2c_zip_close(&za);
        return false;
    }
    int64_t fsz_i = FTELL_I64(zf);
    if (fsz_i < 0) {
        if (err && errsz) snprintf(err, errsz, "Tell failed");
        fclose(zf); ja2c_zip_close(&za);
        return false;
    }
    uint64_t file_size = (uint64_t)fsz_i;
    char last_rel_parent[JA2C_MAX_PATH] = "";
    char last_parent[JA2C_MAX_PATH] = "";
    bool has_last_parent = false;
    int written = 0;
    for (size_t i = 0; i < za.count; ++i) {
        Ja2ZipEntry* e = &za.entries[i];
        for (char* p = e->name; *p; p++) if (*p == '\\') *p = '/';
        while (strncmp(e->name, "./", 2) == 0) memmove(e->name, e->name + 2, strlen(e->name) - 1);
        if ((e->name[0] == '\0' && e->is_dir) || strcmp(e->name, ".") == 0) continue;
        bool has_dot_dot = false;
        for (const char* p = e->name; *p; ) {
            if (strncmp(p, "..", 2) == 0) {
                if ((p == e->name || *(p - 1) == '/') && (p[2] == '/' || p[2] == '\0')) { has_dot_dot = true; break; }
            }
            while (*p && *p != '/') p++;
            if (*p == '/') p++;
        }
        if (e->is_symlink || e->name[0] == '\0' || e->name[0] == '/' || strchr(e->name, ':') || has_dot_dot) {
            if (err && errsz) snprintf(err, errsz, "Security violation: %s", e->name);
            fclose(zf); ja2c_zip_close(&za); return false;
        }
        if (e->is_dir) continue;
        char chk_name[JA2C_MAX_PATH];
        snprintf(chk_name, sizeof(chk_name), "%s", e->name);
        size_t len = strlen(chk_name);
        while (len > 0 && (chk_name[len - 1] == ' ' || chk_name[len - 1] == '.')) chk_name[--len] = '\0';
        if (len >= 4 && (ja2c_strcasecmp(chk_name + len - 4, ".exe") == 0 || ja2c_strcasecmp(chk_name + len - 4, ".dll") == 0)) {
            if (err && errsz) snprintf(err, errsz, "Forbidden extension: %s", e->name);
            fclose(zf); ja2c_zip_close(&za); return false;
        }
        if (block_data_slfs && len >= 9 && ja2c_strncasecmp(chk_name, "Data/", 5) == 0 && ja2c_strcasecmp(chk_name + len - 4, ".slf") == 0) {
            if (err && errsz) snprintf(err, errsz, "Forbidden SLF: %s", e->name);
            fclose(zf); ja2c_zip_close(&za); return false;
        }
        uint8_t* buf = NULL;
        if (!read_entry_fp(zf, file_size, e, &buf, err, errsz)) { fclose(zf); ja2c_zip_close(&za); return false; }
        if (base_hashes && base_hashes->count > 0 && len >= 4 &&
            (ja2c_strcasecmp(chk_name + len - 4, ".slf") == 0 || ja2c_strcasecmp(chk_name + len - 4, ".dat") == 0)) {
            char hex[65]; ja2c_sha256_bytes(buf, (size_t)e->uncomp_size, hex);
            bool found = false;
            for (size_t j = 0; j < base_hashes->count; j++) if (strcmp(hex, base_hashes->hashes[j]) == 0) { found = true; break; }
            if (found) { free(buf); continue; }
        }
        char rel_parent[JA2C_MAX_PATH]; ja2c_parent_dir(rel_parent, sizeof(rel_parent), e->name);
        if (!has_last_parent || strcmp(rel_parent, last_rel_parent) != 0) {
            if (rel_parent[0] && strcmp(rel_parent, ".") != 0) {
                ja2c_ci_dst(dst_dir, rel_parent, last_parent, sizeof(last_parent));
                if (!last_parent[0]) {
                    if (err && errsz) snprintf(err, errsz, "Destination path too long: %s", e->name);
                    free(buf); fclose(zf); ja2c_zip_close(&za); return false;
                }
            } else {
                int pn = snprintf(last_parent, sizeof(last_parent), "%s", dst_dir);
                if (pn < 0 || (size_t)pn >= sizeof(last_parent)) {
                    if (err && errsz) snprintf(err, errsz, "Destination path too long: %s", e->name);
                    free(buf); fclose(zf); ja2c_zip_close(&za); return false;
                }
            }
            if (!ja2c_mkdir_p(last_parent)) {
                if (err && errsz) snprintf(err, errsz, "Failed creating directory: %s", last_parent);
                free(buf); fclose(zf); ja2c_zip_close(&za); return false;
            }
            snprintf(last_rel_parent, sizeof(last_rel_parent), "%s", rel_parent);
            has_last_parent = true;
        }
        const char* bname = ja2c_basename(e->name);
        if (strlen(last_parent) + 1 + strlen(bname) >= JA2C_MAX_PATH) {
            if (err && errsz) snprintf(err, errsz, "Destination file path too long: %s", e->name);
            free(buf); fclose(zf); ja2c_zip_close(&za); return false;
        }
        char dst_path[JA2C_MAX_PATH];
        ja2c_path_join(dst_path, sizeof(dst_path), last_parent, bname);
#if !defined(_WIN32)
        char collision[JA2C_MAX_PATH];
        bool has_collision = ja2c_ci_find(last_parent, bname, collision, sizeof(collision)) && strcmp(collision, dst_path) != 0;
#endif
        if (ja2c_write_file_atomic(dst_path, buf, (size_t)e->uncomp_size)) {
#if !defined(_WIN32)
            if (has_collision) {
                struct stat st_c, st_d;
                if (lstat(collision, &st_c) == 0 && lstat(dst_path, &st_d) == 0) {
                    if (st_c.st_dev != st_d.st_dev || st_c.st_ino != st_d.st_ino) remove(collision);
                    else rename(collision, dst_path);
                }
            }
#endif
            written++;
            if (cb) cb(i, za.count, e->name, userdata);
        } else {
            if (err && errsz) snprintf(err, errsz, "Failed writing file: %s", dst_path);
            fclose(zf); ja2c_zip_close(&za); free(buf); return false;
        }
        free(buf);
    }
    fclose(zf);
    if (files_written_out) *files_written_out = written;
    ja2c_zip_close(&za);
    return true;
}

