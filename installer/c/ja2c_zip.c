#if defined(_WIN32)
#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#else
#if defined(__linux__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif
#if defined(__APPLE__)
#if !defined(_DARWIN_C_SOURCE)
#define _DARWIN_C_SOURCE
#endif
#else
#define _XOPEN_SOURCE 700
#define _POSIX_C_SOURCE 200809L
#endif
#define _FILE_OFFSET_BITS 64
#endif

#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdatomic.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#define FSEEK(f, off, origin) _fseeki64(f, (int64_t)(off), origin)
#define FTELL(f) ((uint64_t)_ftelli64(f))
#define FTELL_I64(f) ((int64_t)_ftelli64(f))
#else
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#if defined(__linux__)
#include <limits.h>
#ifdef __has_include
#if __has_include(<sys/syscall.h>)
/* This header supplies SYS_openat2 when the libc headers support it. */
#include <sys/syscall.h>
#endif
#endif
#endif
#if defined(__linux__) && defined(SYS_openat2)
#ifdef __has_include
#if __has_include(<linux/openat2.h>)
#include <linux/openat2.h>
#define ZIP_HAVE_OPENAT2 1
#endif
#endif
#endif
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

static char* normalize_zip_name(char* name) {
    ja2c_normalize_slashes(name);
    while (strncmp(name, "./", 2) == 0) name += 2;
    return name;
}

static bool has_dot_segment(const char* name) {
    for (const char* p = name; *p; ) {
        size_t len = strcspn(p, "/");
        size_t trimmed = len;
        while (trimmed && p[trimmed - 1] == ' ') --trimmed;
        if ((trimmed == 1 && p[0] == '.') ||
            (trimmed == 2 && p[0] == '.' && p[1] == '.')) return true;
        p += len;
        if (*p) ++p;
    }
    return false;
}

static size_t trimmed_zip_length(const char* name, size_t len) {
    while (len && (name[len - 1] == ' ' || name[len - 1] == '.')) --len;
    return len;
}

static bool is_reserved_dos_name(const char* rel_name) {
    for (const char* p = rel_name; *p; ) {
        size_t len = strcspn(p, "/");
        size_t stem = trimmed_zip_length(p, len);
        const char* dot = memchr(p, '.', stem);
        if (dot) stem = trimmed_zip_length(p, (size_t)(dot - p));
        if (stem == 3 && (ja2c_strncasecmp(p, "CON", 3) == 0 ||
                          ja2c_strncasecmp(p, "PRN", 3) == 0 ||
                          ja2c_strncasecmp(p, "AUX", 3) == 0 ||
                          ja2c_strncasecmp(p, "NUL", 3) == 0)) return true;
        if (stem == 4 && p[3] >= '1' && p[3] <= '9' &&
            (ja2c_strncasecmp(p, "COM", 3) == 0 ||
             ja2c_strncasecmp(p, "LPT", 3) == 0)) return true;
        p += len;
        if (*p) ++p;
    }
    return false;
}

static bool has_zip_extension(const char* name, size_t len, const char* extension) {
    return len >= 4 && ja2c_strncasecmp(name + len - 4, extension, 4) == 0;
}

static bool is_forbidden_data_slf(const char* rel_name) {
    size_t segments = 0;
    bool ends_in_slf = false;
    for (const char* p = rel_name; *p; ) {
        size_t len = strcspn(p, "/");
        size_t trimmed = trimmed_zip_length(p, len);
        if (trimmed) {
            if (segments == 0 && (trimmed != 4 || ja2c_strncasecmp(p, "Data", 4) != 0)) return false;
            ++segments;
            ends_in_slf = has_zip_extension(p, trimmed, ".slf");
        }
        p += len;
        if (*p) ++p;
    }
    return segments >= 2 && ends_in_slf;
}

static const char* zip_relative_name(Ja2ZipEntry* e, const char* subpath, size_t subpath_len) {
    const char* name = normalize_zip_name(e->name);
    if (subpath) {
        if (ja2c_strncasecmp(name, subpath, subpath_len) != 0 || name[subpath_len] != '/') return NULL;
        name += subpath_len + 1;
        while (strncmp(name, "./", 2) == 0) name += 2;
    }
    return name;
}

typedef struct ZipUndo {
    struct ZipUndo* next;
    const char* relative;
    char backup_name[32];
    char* original;
    bool backed_up;
    bool published;
} ZipUndo;

static bool zip_save_original_name(ZipUndo* undo, const char* name) {
    size_t size = strlen(name) + 1;
    undo->original = malloc(size);
    if (!undo->original) return false;
    memcpy(undo->original, name, size);
    return true;
}

#if defined(_WIN32)
static bool has_symlink_component(char* path) {
    for (char* p = path + 1; ; ++p) {
        char ch = *p;
        if (ch && ch != '/' && ch != '\\') continue;
        *p = '\0';
        bool is_link = ja2c_is_symlink(path);
        *p = ch;
        if (is_link || !ch) return is_link;
    }
}

static bool zip_final_path(HANDLE handle, char path[JA2C_MAX_PATH]) {
    DWORD len = GetFinalPathNameByHandleA(handle, path, JA2C_MAX_PATH,
                                          FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (!len || len >= JA2C_MAX_PATH) return false;
    ja2c_normalize_slashes(path);
    if (ja2c_strncasecmp(path, "//?/UNC/", 8) == 0) {
        memmove(path + 2, path + 8, len - 8 + 1);
    } else if (strncmp(path, "//?/", 4) == 0) {
        memmove(path, path + 4, len - 4 + 1);
    }
    return true;
}

static size_t zip_windows_root_length(const char* root) {
    size_t len = strlen(root);
    while (len && root[len - 1] == '/') --len;
    return len;
}

static bool zip_handle_inside(HANDLE handle, const char* root) {
    char path[JA2C_MAX_PATH];
    size_t len = zip_windows_root_length(root);
    return zip_final_path(handle, path) && strlen(path) > len + 1 &&
           ja2c_strncasecmp(path, root, len) == 0 && path[len] == '/';
}

static HANDLE zip_open_windows_dir(const char* path) {
    HANDLE dir = CreateFileA(path, FILE_TRAVERSE | FILE_READ_ATTRIBUTES,
                             FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
                             FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (dir == INVALID_HANDLE_VALUE) return dir;
    BY_HANDLE_FILE_INFORMATION info;
    if (GetFileInformationByHandle(dir, &info) &&
        (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
        !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) return dir;
    CloseHandle(dir);
    return INVALID_HANDLE_VALUE;
}

static bool zip_publish_windows_file(HANDLE file, HANDLE dir, const char* bname, size_t len) {
    /* Win32 FileRenameInfo expects a full path and a NULL RootDirectory.
       Resolve the pinned directory, including for rollback backups. */
    WCHAR parent[JA2C_MAX_PATH];
    DWORD n = GetFinalPathNameByHandleW(dir, parent, JA2C_MAX_PATH,
                                       FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (!n || n >= JA2C_MAX_PATH || !len || len >= JA2C_MAX_PATH) return false;
    if (parent[n - 1] != L'\\') parent[n++] = L'\\';
    size_t size = sizeof(FILE_RENAME_INFO) + (n + len + 1) * sizeof(WCHAR);
    FILE_RENAME_INFO* rename_info = calloc(1, size);
    if (!rename_info) return false;
    memcpy(rename_info->FileName, parent, n * sizeof(WCHAR));
    int chars = MultiByteToWideChar(CP_ACP, 0, bname, (int)len, rename_info->FileName + n, (int)len);
    rename_info->ReplaceIfExists = TRUE;
    rename_info->RootDirectory = NULL;
    rename_info->FileNameLength = (DWORD)((n + chars) * sizeof(WCHAR));
    bool ok = chars > 0 && SetFileInformationByHandle(file, FileRenameInfo, rename_info, (DWORD)size);
    free(rename_info);
    return ok;
}

static bool zip_write_windows_file(HANDLE dir, const char* parent, const char* root,
                                   const char* bname, const uint8_t* buf, size_t len,
                                   HANDLE backup_dir, ZipUndo* undo) {
    size_t name_len = trimmed_zip_length(bname, strlen(bname));
    if (!name_len || strlen(parent) + 1 + strlen(bname) >= JA2C_MAX_PATH) return false;
    char path[JA2C_MAX_PATH];
    ja2c_path_join(path, sizeof(path), parent, bname);
    if (ja2c_is_symlink(path)) return false;

    static _Atomic unsigned long long tmp_seq = 0;
    char tmpname[64];
    HANDLE file;
    for (;;) {
        unsigned long long seq = atomic_fetch_add_explicit(&tmp_seq, 1ULL, memory_order_relaxed);
        snprintf(tmpname, sizeof(tmpname), ".ja2n-tmp.%lu.%llu", (unsigned long)GetCurrentProcessId(), seq);
        size_t tmp_len = strlen(tmpname);
        if (tmp_len == name_len && ja2c_strncasecmp(tmpname, bname, name_len) == 0) continue;
        if (strlen(parent) + 1 + tmp_len >= JA2C_MAX_PATH) return false;
        ja2c_path_join(path, sizeof(path), parent, tmpname);
        file = CreateFileA(path, GENERIC_WRITE | DELETE, 0, NULL, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
        if (file != INVALID_HANDLE_VALUE) break;
        DWORD error = GetLastError();
        if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS) return false;
    }

    char final_parent[JA2C_MAX_PATH];
    bool ok = zip_handle_inside(file, root) && zip_final_path(dir, final_parent) &&
              zip_handle_inside(file, final_parent);
    while (ok && len) {
        DWORD chunk = len > 65536 ? 65536 : (DWORD)len;
        DWORD n;
        ok = WriteFile(file, buf, chunk, &n, NULL) && n > 0;
        if (ok) {
            buf += n;
            len -= n;
        }
    }
    if (ok && undo) {
        ja2c_path_join(path, sizeof(path), parent, bname);
        HANDLE original = CreateFileA(path, DELETE | FILE_READ_ATTRIBUTES,
                                      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                      NULL, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, NULL);
        if (original == INVALID_HANDLE_VALUE) {
            ok = GetLastError() == ERROR_FILE_NOT_FOUND;
        } else {
            BY_HANDLE_FILE_INFORMATION info;
            char actual[JA2C_MAX_PATH];
            ok = GetFileInformationByHandle(original, &info) &&
                 !(info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT |
                                            FILE_ATTRIBUTE_READONLY)) &&
                 zip_handle_inside(original, final_parent) && zip_final_path(original, actual) &&
                 zip_save_original_name(undo, ja2c_basename(actual)) &&
                 zip_publish_windows_file(original, backup_dir, undo->backup_name, strlen(undo->backup_name));
            undo->backed_up = ok;
            CloseHandle(original);
        }
    }
    if (ok) {
        ok = zip_publish_windows_file(file, dir, bname, name_len);
        if (undo) undo->published = ok;
    }
    if (!ok) {
        FILE_DISPOSITION_INFO disposition = { TRUE };
        SetFileInformationByHandle(file, FileDispositionInfo, &disposition, sizeof(disposition));
    }
    CloseHandle(file);
    return ok;
}

static bool zip_extract_windows_file(HANDLE root_handle, const char* root, const char* rel_parent,
                                     const char* bname, const uint8_t* buf, size_t len,
                                     HANDLE backup_dir, const char* backup_path, ZipUndo* undo,
                                     bool rollback) {
    char parent[JA2C_MAX_PATH];
    ja2c_ci_dst(root, strcmp(rel_parent, ".") == 0 ? "" : rel_parent, parent, sizeof(parent));
    if (!parent[0]) return false;

    /* Hold each directory open without delete sharing while resolving its children. */
    HANDLE dirs[JA2C_MAX_PATH / 2];
    size_t count = 0;
    bool ok = false;
    char* p = parent + zip_windows_root_length(root);
    while (*p == '/' && p[1]) {
        char* end = p + 1 + strcspn(p + 1, "/");
        char saved = *end;
        *end = '\0';
        if (!rollback && !CreateDirectoryA(parent, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) goto done;
        HANDLE dir = zip_open_windows_dir(parent);
        if (dir == INVALID_HANDLE_VALUE) goto done;
        dirs[count++] = dir;
        char actual[JA2C_MAX_PATH];
        if (!zip_handle_inside(dir, root) ||
            (undo && (!zip_final_path(dir, actual) || ja2c_strcasecmp(actual, backup_path) == 0))) goto done;
        *end = saved;
        p = end;
    }
    HANDLE dir = count ? dirs[count - 1] : root_handle;
    if (!rollback) {
        ok = zip_write_windows_file(dir, parent, root, bname, buf, len, backup_dir, undo);
    } else {
        char target[JA2C_MAX_PATH], backup[JA2C_MAX_PATH];
        if (strlen(parent) + 1 + strlen(bname) >= sizeof(target)) goto done;
        ja2c_path_join(target, sizeof(target), parent, bname);
        if (undo->published && !DeleteFileA(target) && GetLastError() != ERROR_FILE_NOT_FOUND) goto done;
        if (undo->backed_up) {
            if (strlen(parent) + 1 + strlen(undo->original) >= sizeof(target)) goto done;
            ja2c_path_join(target, sizeof(target), parent, undo->original);
            ja2c_path_join(backup, sizeof(backup), backup_path, undo->backup_name);
            if (!MoveFileExA(backup, target, 0)) goto done;
        }
        ok = true;
    }
done:
    while (count) CloseHandle(dirs[--count]);
    return ok;
}
#else
static bool zip_ci_match_at(int dirfd, const char* name, char match[JA2C_MAX_PATH]) {
    match[0] = '\0';
    /* Open an independent directory stream so scans don't share an offset. */
    int scanfd = openat(dirfd, ".", O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
    if (scanfd < 0) return false;
    DIR* dir = fdopendir(scanfd);
    if (!dir) {
        close(scanfd);
        return false;
    }
    struct dirent* entry;
    errno = 0;
    while ((entry = readdir(dir)) != NULL) {
        bool exact = strcmp(entry->d_name, name) == 0;
        if (exact || (!match[0] && ja2c_strcasecmp(entry->d_name, name) == 0)) {
            memcpy(match, entry->d_name, strlen(name) + 1);
            if (exact) break;
        }
        errno = 0;
    }
    bool ok = entry != NULL || errno == 0;
    if (closedir(dir) != 0) ok = false;
    return ok;
}

static bool zip_same_inode(const struct stat* a, const struct stat* b) {
    return a->st_dev == b->st_dev && a->st_ino == b->st_ino;
}

static bool zip_stat_dir(int fd, struct stat* st) {
    return fstat(fd, st) == 0 && S_ISDIR(st->st_mode) && st->st_nlink != 0 &&
           (st->st_uid == geteuid() || st->st_uid == 0);
}

static bool zip_root_matches(int rootfd, const char* dst_dir) {
    struct stat root, resolved;
    if (!zip_stat_dir(rootfd, &root)) return false;
    char* path = realpath(dst_dir, NULL);
    if (!path) return false;
    bool ok = lstat(path, &resolved) == 0 && S_ISDIR(resolved.st_mode) &&
              zip_same_inode(&root, &resolved);
    free(path);
    return ok;
}

#if defined(__linux__)
static int zip_read_fd_path(int fd, char path[PATH_MAX]) {
    char link[64];
    snprintf(link, sizeof(link), "/proc/self/fd/%d", fd);
    ssize_t len = readlink(link, path, PATH_MAX);
    if (len < 0) return errno;
    if (len == 0 || len >= PATH_MAX) return EINVAL;
    path[len] = '\0';
    return strstr(path, " (deleted)") == NULL ? 0 : EINVAL;
}
#endif

/* Callers extract into private 0700 staging directories (ja2c_mkdtemp),
   where concurrent writers are not expected. */
static bool zip_dir_within_root(int rootfd, int dirfd) {
#if defined(__linux__)
    char root_path[PATH_MAX], dir_path[PATH_MAX];
    int err = zip_read_fd_path(rootfd, root_path);
    if (err == 0) err = zip_read_fd_path(dirfd, dir_path);
    if (err == 0) {
        if (strcmp(root_path, "/") == 0) return dir_path[0] == '/';
        size_t root_len = strlen(root_path);
        if (root_path[root_len - 1] == '/') root_path[--root_len] = '\0';
        return strcmp(dir_path, root_path) == 0 ||
               (strncmp(dir_path, root_path, root_len) == 0 && dir_path[root_len] == '/');
    }
    if (err != ENOENT && err != ENOTDIR && err != EACCES) return false;
#endif
    struct stat sr, sd;
    return fstat(rootfd, &sr) == 0 && fstat(dirfd, &sd) == 0;
}

static int zip_open_dir_at(int rootfd, const char* path, int dirfd, const char* name) {
    const int flags = O_RDONLY | O_DIRECTORY | O_NOFOLLOW;
#if defined(ZIP_HAVE_OPENAT2)
    if (rootfd >= 0) {
        const struct open_how how = {
            .flags = flags,
            .resolve = RESOLVE_BENEATH | RESOLVE_NO_SYMLINKS,
        };
        int fd = (int)syscall(SYS_openat2, rootfd, path, &how, sizeof(how));
        if (fd >= 0 || (errno != ENOSYS && errno != EINVAL)) return fd;
    }
#else
    (void)rootfd;
    (void)path;
#endif
    return openat(dirfd, name, flags);
}

/* The caller retains rootfd. The returned descriptor belongs to the caller. */
static int zip_walk_dirs(int rootfd, char* path, bool match_case, bool create) {
    struct stat st;
    if (!zip_stat_dir(rootfd, &st)) return -1;
    int dirfd = dup(rootfd);
    if (dirfd < 0) return -1;
    char relative[JA2C_MAX_PATH];
    size_t used = 0;
    /* Archive parents are relative to the extraction root. A user-specified
       destination can include ".." when walking from the current directory. */
    int anchor = match_case ? rootfd : -1;
    char* rest;
    for (char* name = strtok_r(path, "/", &rest); name; name = strtok_r(NULL, "/", &rest)) {
        size_t len = strlen(name);
        if (used) {
            if (used == sizeof(relative) - 1) goto fail;
            relative[used++] = '/';
        }
        if (len >= sizeof(relative) - used) goto fail;
        memcpy(relative + used, name, len + 1);
        char* component = relative + used;
        int next = zip_open_dir_at(anchor, relative, dirfd, name);
        if (next < 0 && errno == ENOENT) {
            char match[JA2C_MAX_PATH];
            match[0] = '\0';
            if (match_case && !zip_ci_match_at(dirfd, name, match)) goto fail;
            if (match[0]) {
                memcpy(component, match, len + 1);
                next = zip_open_dir_at(anchor, relative, dirfd, match);
            } else {
                if (!create) goto fail;
                if (match_case && used) {
                    /* Recheck the open parent against its rooted path before mkdirat. */
                    relative[used - 1] = '\0';
                    int checkfd = zip_open_dir_at(anchor, relative, dirfd, ".");
                    relative[used - 1] = '/';
                    if (checkfd < 0) goto fail;
                    struct stat check;
                    bool same = zip_stat_dir(checkfd, &check) && zip_same_inode(&st, &check);
                    close(checkfd);
                    if (!same) goto fail;
                }
                if (match_case && !zip_dir_within_root(rootfd, dirfd)) goto fail;
                if (mkdirat(dirfd, name, 0755) != 0 && errno != EEXIST) goto fail;
                next = zip_open_dir_at(anchor, relative, dirfd, name);
            }
        }
        if (next < 0) goto fail;
        struct stat entry;
        bool same = zip_stat_dir(next, &st) &&
                    fstatat(dirfd, component, &entry, AT_SYMLINK_NOFOLLOW) == 0 &&
                    zip_same_inode(&st, &entry);
        close(dirfd);
        dirfd = next;
        if (!same) goto fail;
        used += len;
    }
    if (match_case && !zip_dir_within_root(rootfd, dirfd)) goto fail;
    return dirfd;

fail:
    close(dirfd);
    return -1;
}

static bool zip_temp_matches(int fd, int dirfd, const struct stat* parent, const char* name) {
    struct stat st_dir, st_fd, st_name;
    return zip_stat_dir(dirfd, &st_dir) && zip_same_inode(parent, &st_dir) &&
           fstat(fd, &st_fd) == 0 && S_ISREG(st_fd.st_mode) &&
           fstatat(dirfd, name, &st_name, AT_SYMLINK_NOFOLLOW) == 0 &&
           zip_same_inode(&st_fd, &st_name);
}

static bool zip_write_file_at(int rootfd, int dirfd, const char* bname, const uint8_t* buf, size_t len,
                              bool* published_out, int backupfd, ZipUndo* undo) {
    *published_out = false;
    struct stat parent, original_collision = {0};
    if (!zip_stat_dir(dirfd, &parent)) return false;
    char collision[JA2C_MAX_PATH];
    if (!zip_ci_match_at(dirfd, bname, collision)) return false;
    bool has_collision = collision[0] && strcmp(collision, bname) != 0;
    if (has_collision &&
        (fstatat(dirfd, collision, &original_collision, AT_SYMLINK_NOFOLLOW) != 0 ||
         S_ISDIR(original_collision.st_mode))) return false;

    const int flags = O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW;
    int fd = -1;
    static _Atomic unsigned long long tmp_seq = 0;
    char tmpname[64];
    while (fd < 0) {
        unsigned long long seq = atomic_fetch_add_explicit(&tmp_seq, 1ULL, memory_order_relaxed);
        snprintf(tmpname, sizeof(tmpname), ".ja2n-tmp.%jd.%llu", (intmax_t)getpid(), seq);
        if (ja2c_strcasecmp(tmpname, bname) == 0) continue;
        fd = openat(dirfd, tmpname, flags, 0644);
        if (fd < 0 && errno != EEXIST) return false;
    }

    if (!zip_temp_matches(fd, dirfd, &parent, tmpname)) goto fail;
    while (len) {
        ssize_t n = write(fd, buf, len);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) break;
        buf += n;
        len -= (size_t)n;
    }
    if (len || !zip_temp_matches(fd, dirfd, &parent, tmpname)) goto fail;
    if (undo && collision[0]) {
        struct stat original;
        if (!zip_dir_within_root(rootfd, dirfd) ||
            fstatat(dirfd, collision, &original, AT_SYMLINK_NOFOLLOW) != 0 || S_ISDIR(original.st_mode) ||
            !zip_save_original_name(undo, collision) ||
            renameat(dirfd, collision, backupfd, undo->backup_name) != 0) goto fail;
        undo->backed_up = true;
        has_collision = false;
    }
    if (!zip_dir_within_root(rootfd, dirfd) || renameat(dirfd, tmpname, dirfd, bname) != 0)
        goto fail;
    if (undo) undo->published = true;
    if (!zip_temp_matches(fd, dirfd, &parent, bname)) goto fail;
    *published_out = true;
    bool ok = true;
    if (has_collision) {
        struct stat current_collision, published;
        if (fstat(fd, &published) != 0 ||
            fstatat(dirfd, collision, &current_collision, AT_SYMLINK_NOFOLLOW) != 0) {
            ok = false;
        } else if (zip_same_inode(&current_collision, &published)) {
            ok = zip_dir_within_root(rootfd, dirfd) && renameat(dirfd, collision, dirfd, bname) == 0;
        } else {
            ok = zip_same_inode(&current_collision, &original_collision) &&
                 unlinkat(dirfd, collision, 0) == 0;
        }
    }
    return close(fd) == 0 && ok;

fail:
    if (zip_temp_matches(fd, dirfd, &parent, tmpname)) unlinkat(dirfd, tmpname, 0);
    close(fd);
    return false;
}
#endif

static bool extract_zip(const char* zip_path, const char* subpath, const char* dst_dir,
                        bool block_data_slfs, const Ja2HashSet* base_hashes,
                        int* files_written_out, Ja2ZipExtractCb cb, void* userdata,
                        char* err, size_t errsz) {
    char dummy_err[1];
    if (!err || !errsz) { err = dummy_err; errsz = sizeof(dummy_err); }
    if (files_written_out) *files_written_out = 0;
    if (!dst_dir || !dst_dir[0]) {
        snprintf(err, errsz, "Invalid destination directory");
        return false;
    }
    size_t subpath_len = subpath ? strlen(subpath) : 0;
#if defined(_WIN32)
    char dst[JA2C_MAX_PATH];
    int n = snprintf(dst, sizeof(dst), "%s", dst_dir);
    if (n < 0 || (size_t)n >= sizeof(dst) || has_symlink_component(dst)) {
        snprintf(err, errsz, "Invalid destination directory: %s", dst_dir);
        return false;
    }
#endif
    Ja2ZipArchive za;
    if (!ja2c_zip_open(&za, zip_path, err, errsz)) return false;
    FILE* zf = NULL;
    uint8_t* buf = NULL;
    int written = 0;
    bool success = false;
    bool restored = true;
    ZipUndo* undo = NULL;
    char backup_path[JA2C_MAX_PATH] = "";
#if defined(_WIN32)
    HANDLE root_handle = INVALID_HANDLE_VALUE;
    HANDLE backup_dir = INVALID_HANDLE_VALUE;
#else
    int rootfd = -1;
    int backupfd = -1;
#endif

    size_t matched_files = 0;
    for (size_t i = 0; i < za.count; ++i) {
        Ja2ZipEntry* e = &za.entries[i];
        const char* rel_name = zip_relative_name(e, subpath, subpath_len);
        if (!rel_name) continue;
        if (!e->is_dir) ++matched_files;
        /* A root directory marker has no relative component to extract. */
        if (e->is_dir && !e->is_symlink && (!*rel_name || (!subpath && strcmp(rel_name, ".") == 0))) continue;
        if (e->is_symlink || !*rel_name || *rel_name == '/' || strchr(rel_name, ':') ||
            has_dot_segment(rel_name) || is_reserved_dos_name(rel_name)) {
            snprintf(err, errsz, "Security violation: %s", rel_name);
            goto fail;
        }
        if (e->is_dir) continue;

        const char* chk_name = rel_name;
        size_t name_len = strlen(chk_name);
        size_t chk_len = trimmed_zip_length(chk_name, name_len);
        const char* end = chk_name + name_len;
        while (end > chk_name && end[-1] == '/') --end;
        const char* bname = end;
        while (bname > chk_name && bname[-1] != '/') --bname;
        size_t basename_len = trimmed_zip_length(bname, (size_t)(end - bname));
        if (has_zip_extension(chk_name, chk_len, ".exe") || has_zip_extension(chk_name, chk_len, ".dll") ||
            has_zip_extension(bname, basename_len, ".exe") || has_zip_extension(bname, basename_len, ".dll")) {
            snprintf(err, errsz, "Forbidden extension: %s", rel_name);
            goto fail;
        }
        if (block_data_slfs && is_forbidden_data_slf(rel_name)) {
            snprintf(err, errsz, "Forbidden SLF: %s", rel_name);
            goto fail;
        }
    }
    if (subpath && matched_files == 0) {
        snprintf(err, errsz, "No files found under archive subpath");
        goto fail;
    }

    zf = fopen(za.path, "rb");
    if (!zf) {
        snprintf(err, errsz, "Failed to open ZIP: %s", za.path);
        goto fail;
    }
    if (FSEEK(zf, 0, SEEK_END) != 0) {
        snprintf(err, errsz, "Seek failed");
        goto fail;
    }
    int64_t fsz_i = FTELL_I64(zf);
    if (fsz_i < 0) {
        snprintf(err, errsz, "Tell failed");
        goto fail;
    }
    uint64_t file_size = (uint64_t)fsz_i;
#if defined(_WIN32)
    char root_path[JA2C_MAX_PATH];
    if (!ja2c_is_dir(dst) && !ja2c_mkdir_p(dst)) {
        snprintf(err, errsz, "Failed creating directory: %s", dst);
        goto fail;
    }
    root_handle = zip_open_windows_dir(dst);
    if (root_handle == INVALID_HANDLE_VALUE || has_symlink_component(dst) ||
        !zip_final_path(root_handle, root_path)) {
        snprintf(err, errsz, "Invalid destination directory: %s", dst);
        goto fail;
    }
#else
    char root_path[JA2C_MAX_PATH];
    int root_len = snprintf(root_path, sizeof(root_path), "%s", dst_dir);
    if (root_len < 0 || (size_t)root_len >= sizeof(root_path)) {
        snprintf(err, errsz, "Destination path too long: %s", dst_dir);
        goto fail;
    }
    /* Walk and create the destination itself without following ancestor symlinks. */
    int startfd = open(*root_path == '/' ? "/" : ".", O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
    if (startfd >= 0) {
        rootfd = zip_walk_dirs(startfd, root_path, false, true);
        close(startfd);
    }
    if (rootfd < 0 || !zip_root_matches(rootfd, dst_dir)) {
        snprintf(err, errsz, "Invalid destination directory: %s", dst_dir);
        goto fail;
    }
#endif

    if (!subpath && matched_files) {
#if defined(_WIN32)
        const char* backup_root = root_path;
#else
        const char* backup_root = dst_dir;
#endif
        const char* template = ".ja2n-zip-bak.XXXXXX";
        if (strlen(backup_root) + 1 + strlen(template) >= sizeof(backup_path)) {
            snprintf(err, errsz, "ZIP backup path too long");
            goto fail;
        }
        ja2c_path_join(backup_path, sizeof(backup_path), backup_root, template);
        if (!ja2c_mkdtemp(backup_path)) {
            backup_path[0] = '\0';
            snprintf(err, errsz, "Cannot create ZIP backup directory");
            goto fail;
        }
#if defined(_WIN32)
        backup_dir = zip_open_windows_dir(backup_path);
        if (backup_dir == INVALID_HANDLE_VALUE || !zip_handle_inside(backup_dir, root_path)) {
#else
        backupfd = openat(rootfd, ja2c_basename(backup_path), O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
        if (backupfd < 0) {
#endif
            snprintf(err, errsz, "Cannot open ZIP backup directory");
            goto fail;
        }
    }

    for (size_t i = 0; i < za.count; ++i) {
        Ja2ZipEntry* e = &za.entries[i];
        const char* rel_name = zip_relative_name(e, subpath, subpath_len);
        if (!rel_name || !*rel_name) continue;
        if (e->is_dir) continue;
        if (!read_entry_fp(zf, file_size, e, &buf, err, errsz)) goto fail;
        const char* bname = ja2c_basename(rel_name);
        size_t len = trimmed_zip_length(bname, strlen(bname));
        if (base_hashes && base_hashes->count > 0 &&
            (has_zip_extension(bname, len, ".slf") || has_zip_extension(bname, len, ".dat"))) {
            char hex[65]; ja2c_sha256_bytes(buf, (size_t)e->uncomp_size, hex);
            bool found = false;
            for (size_t j = 0; j < base_hashes->count; j++) if (strcmp(hex, base_hashes->hashes[j]) == 0) { found = true; break; }
            if (found) { free(buf); buf = NULL; continue; }
        }
        char rel_parent[JA2C_MAX_PATH]; ja2c_parent_dir(rel_parent, sizeof(rel_parent), rel_name);
        ZipUndo* item = NULL;
        if (backup_path[0]) {
            const char* backup_name = ja2c_basename(backup_path);
            size_t top_len = strcspn(rel_name, "/");
            if (top_len == strlen(backup_name) && ja2c_strncasecmp(rel_name, backup_name, top_len) == 0) {
                snprintf(err, errsz, "ZIP entry conflicts with backup directory: %s", rel_name);
                goto fail;
            }
            item = calloc(1, sizeof(*item));
            if (!item) {
                snprintf(err, errsz, "Cannot record ZIP file rollback");
                goto fail;
            }
            item->next = undo;
            item->relative = rel_name;
            snprintf(item->backup_name, sizeof(item->backup_name), "%zu", i);
            undo = item;
        }
#if defined(_WIN32)
        if (!zip_extract_windows_file(root_handle, root_path, rel_parent, bname,
                                      buf, (size_t)e->uncomp_size, backup_dir, backup_path, item, false)) {
            snprintf(err, errsz, "Failed writing file under destination: %s", rel_name);
            goto fail;
        }
        written++;
#else
        int dirfd = zip_root_matches(rootfd, dst_dir) ?
                    zip_walk_dirs(rootfd, rel_parent, true, true) : -1;
        if (dirfd < 0) {
            snprintf(err, errsz, "Failed opening destination directory for: %s", rel_name);
            goto fail;
        }
        bool published = false;
        bool ok = zip_root_matches(rootfd, dst_dir) &&
                  zip_write_file_at(rootfd, dirfd, bname, buf, (size_t)e->uncomp_size, &published,
                                    backupfd, item);
        close(dirfd);
        if (published) written++;
        if (!ok) {
            snprintf(err, errsz, "Failed writing file: %s", rel_name);
            goto fail;
        }
#endif
        if (cb) cb(i, za.count, rel_name, userdata);
        free(buf);
        buf = NULL;
    }
    success = true;

fail:
    /* Reverse publication order so duplicate archive entries unwind correctly. */
    while (undo) {
        ZipUndo* item = undo;
        undo = item->next;
        if (!success && (item->published || item->backed_up)) {
            const char* bname = ja2c_basename(item->relative);
            char parent[JA2C_MAX_PATH];
            ja2c_parent_dir(parent, sizeof(parent), item->relative);
#if defined(_WIN32)
            if (!zip_extract_windows_file(root_handle, root_path, parent, bname, NULL, 0,
                                          backup_dir, backup_path, item, true)) restored = false;
#else
            int dirfd = zip_root_matches(rootfd, dst_dir) ?
                        zip_walk_dirs(rootfd, parent, true, false) : -1;
            if (dirfd < 0) {
                restored = false;
            } else {
                if (item->published && unlinkat(dirfd, bname, 0) != 0 && errno != ENOENT) restored = false;
                if (item->backed_up && renameat(backupfd, item->backup_name, dirfd, item->original) != 0)
                    restored = false;
                close(dirfd);
            }
#endif
        }
        free(item->original);
        free(item);
    }
#if defined(_WIN32)
    if (backup_dir != INVALID_HANDLE_VALUE) CloseHandle(backup_dir);
    if (root_handle != INVALID_HANDLE_VALUE) CloseHandle(root_handle);
#else
    if (backupfd >= 0) close(backupfd);
    if (rootfd >= 0) close(rootfd);
#endif
    if (backup_path[0]) {
        if (restored) ja2c_remove_tree(backup_path);
        else snprintf(err, errsz, "ZIP rollback failed; remaining backups in %s", backup_path);
    }
    if (files_written_out) *files_written_out = written;
    free(buf);
    if (zf) fclose(zf);
    ja2c_zip_close(&za);
    return success;
}

bool ja2c_zip_extract_direct_layers(const char* zip_path, const char* dst_dir,
                                     bool block_data_slfs, const Ja2HashSet* base_hashes,
                                     int* files_written_out, Ja2ZipExtractCb cb, void* userdata,
                                     char* err, size_t errsz) {
    return extract_zip(zip_path, NULL, dst_dir, block_data_slfs, base_hashes,
                       files_written_out, cb, userdata, err, errsz);
}

bool ja2c_zip_extract_subpath(const char* zip_path, const char* subpath,
                             const char* dst_dir, bool block_data_slfs, const Ja2HashSet* base_hashes,
                             int* files_written_out, Ja2ZipExtractCb cb, void* userdata,
                             char* err, size_t errsz) {
    if (files_written_out) *files_written_out = 0;
    char path[JA2C_MAX_PATH];
    if (subpath && strlen(subpath) < sizeof(path)) {
        strcpy(path, subpath);
        char* norm = normalize_zip_name(path);
        size_t len = strlen(norm);
        while (len && norm[len - 1] == '/') norm[--len] = '\0';
        if (len && *norm != '/' && !strchr(norm, ':') && !has_dot_segment(norm)) {
            return extract_zip(zip_path, norm, dst_dir, block_data_slfs, base_hashes,
                               files_written_out, cb, userdata, err, errsz);
        }
    }
    if (err && errsz) snprintf(err, errsz, "Invalid archive subpath");
    return false;
}
