#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif
#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#endif

#include "ja2c_core.h"

#include <errno.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <process.h>
#include <sys/stat.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

void ja2c_normalize_slashes(char* path) {
    if (!path) return;
    for (char* p = path; *p; ++p) {
        if (*p == '\\') *p = '/';
    }
}

void ja2c_path_join(char* dst, size_t size, const char* a, const char* b) {
    if (!a || !*a) { snprintf(dst, size, "%s", b ? b : ""); return; }
    if (!b || !*b) { snprintf(dst, size, "%s", a); return; }
    size_t alen = strlen(a);
    while (alen > 1 && (a[alen - 1] == '/' || a[alen - 1] == '\\')) --alen;
    while (*b == '/' || *b == '\\') ++b;
    if (alen == 1 && (a[0] == '/' || a[0] == '\\')) {
        snprintf(dst, size, "/%s", b);
    } else {
        snprintf(dst, size, "%.*s/%s", (int)alen, a, b);
    }
}

void ja2c_parent_dir(char* dst, size_t size, const char* path) {
    char tmp[JA2C_MAX_PATH];
    snprintf(tmp, sizeof(tmp), "%s", path ? path : "");
    size_t len = strlen(tmp);
    while (len > 1 && (tmp[len - 1] == '/' || tmp[len - 1] == '\\')) tmp[--len] = '\0';
    char* s1 = strrchr(tmp, '/');
    char* s2 = strrchr(tmp, '\\');
    char* sep = (s1 && s2) ? (s1 > s2 ? s1 : s2) : (s1 ? s1 : s2);
    if (!sep) {
        snprintf(dst, size, ".");
    } else if (sep == tmp) {
        snprintf(dst, size, "/");
    } else if (sep == tmp + 2 && tmp[1] == ':') {
        sep[1] = '\0';
        snprintf(dst, size, "%s", tmp);
    } else {
        *sep = '\0';
        snprintf(dst, size, "%s", tmp);
    }
}

const char* ja2c_basename(const char* path) {
    if (!path) return "";
    const char* s1 = strrchr(path, '/');
    const char* s2 = strrchr(path, '\\');
    const char* sep = (s1 && s2) ? (s1 > s2 ? s1 : s2) : (s1 ? s1 : s2);
    return sep ? (sep + 1) : path;
}

bool ja2c_is_symlink(const char* path) {
    if (!path || !*path) return false;
#ifdef _WIN32
    DWORD attr = GetFileAttributesA(path);
    return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0);
#else
    struct stat st;
    return lstat(path, &st) == 0 && S_ISLNK(st.st_mode);
#endif
}

bool ja2c_file_exists(const char* path) {
    if (!path || !*path) return false;
#ifdef _WIN32
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
#else
    struct stat st;
    return stat(path, &st) == 0 || lstat(path, &st) == 0;
#endif
}

bool ja2c_is_dir(const char* path) {
    if (!path || !*path || ja2c_is_symlink(path)) return false;
#ifdef _WIN32
    DWORD attr = GetFileAttributesA(path);
    return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
#else
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

static bool mkdir_one(const char* p) {
    if (ja2c_is_dir(p)) return true;
#ifdef _WIN32
    return _mkdir(p) == 0 || errno == EEXIST || ja2c_is_dir(p);
#else
    return mkdir(p, 0755) == 0 || errno == EEXIST || ja2c_is_dir(p);
#endif
}

bool ja2c_mkdir_p(const char* path) {
    if (!path || !*path) return false;
    char tmp[JA2C_MAX_PATH];
    snprintf(tmp, sizeof(tmp), "%s", path);
    size_t len = strlen(tmp);
    while (len > 1 && (tmp[len - 1] == '/' || tmp[len - 1] == '\\')) {
        if (len == 3 && tmp[1] == ':') break;
        tmp[--len] = '\0';
    }
    if (strcmp(tmp, ".") == 0 || strcmp(tmp, "/") == 0 || (len == 3 && tmp[1] == ':')) return true;
    for (char* p = tmp + 1; *p; ++p) {
        if (*p == '/' || *p == '\\') {
            if (p == tmp + 2 && tmp[1] == ':') continue;
            char sv = *p;
            *p = '\0';
            if (!mkdir_one(tmp)) return false;
            *p = sv;
        }
    }
    return mkdir_one(tmp);
}

uint64_t ja2c_file_size(const char* path) {
    if (!path) return 0;
#ifdef _WIN32
    WIN32_FILE_ATTRIBUTE_DATA fad;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &fad)) return 0;
    return ((uint64_t)fad.nFileSizeHigh << 32) | (uint64_t)fad.nFileSizeLow;
#else
    struct stat st;
    return (stat(path, &st) == 0 && S_ISREG(st.st_mode)) ? (uint64_t)st.st_size : 0;
#endif
}

char* ja2c_read_file(const char* path, size_t* out_len) {
    if (out_len) *out_len = 0;
    if (!path || !*path) return NULL;
    FILE* f = fopen(path, "rb");
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0 || fseek(f, 0, SEEK_SET) != 0) { fclose(f); return NULL; }
    char* buf = (char*)malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return NULL; }
    size_t n = sz > 0 ? fread(buf, 1, (size_t)sz, f) : 0;
    fclose(f);
    if (n != (size_t)sz) { free(buf); return NULL; }
    buf[n] = '\0';
    if (out_len) *out_len = n;
    return buf;
}

static bool atomic_replace(const char* tmp, const char* dst) {
#ifdef _WIN32
    if (MoveFileExA(tmp, dst, MOVEFILE_REPLACE_EXISTING)) return true;
    DeleteFileA(tmp);
    return false;
#else
    if (rename(tmp, dst) == 0) return true;
    unlink(tmp);
    return false;
#endif
}

static void make_tmp_path(char* tmp, size_t sz, const char* path) {
#ifdef _WIN32
    int pid = _getpid();
#else
    int pid = (int)getpid();
#endif
    static _Atomic unsigned long long tmp_seq = 0;
    unsigned long long seq = atomic_fetch_add_explicit(&tmp_seq, 1ULL, memory_order_relaxed);
    snprintf(tmp, sz, "%s.ja2n-tmp.%d.%llu", path ? path : "", pid, seq);
}

bool ja2c_write_file_atomic(const char* path, const void* data, size_t len) {
    if (!path || !*path || (len > 0 && !data)) return false;
    char parent[JA2C_MAX_PATH], tmp[JA2C_MAX_PATH];
    ja2c_parent_dir(parent, sizeof(parent), path);
    if (!ja2c_mkdir_p(parent)) return false;
    make_tmp_path(tmp, sizeof(tmp), path);
    FILE* f = fopen(tmp, "wb");
    if (!f) return false;
    bool ok = (len == 0) || (fwrite(data, 1, len, f) == len);
    if (fclose(f) != 0) ok = false;
    if (!ok) { remove(tmp); return false; }
    return atomic_replace(tmp, path);
}

bool ja2c_copy_file_atomic(const char* src, const char* dst) {
    if (!src || !*src || !dst || !*dst) return false;
    char parent[JA2C_MAX_PATH], tmp[JA2C_MAX_PATH];
    ja2c_parent_dir(parent, sizeof(parent), dst);
    if (!ja2c_mkdir_p(parent)) return false;
    FILE* in = fopen(src, "rb");
    if (!in) return false;
    make_tmp_path(tmp, sizeof(tmp), dst);
    FILE* out = fopen(tmp, "wb");
    if (!out) { fclose(in); return false; }
    unsigned char buf[65536];
    bool ok = true;
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
        if (fwrite(buf, 1, n, out) != n) { ok = false; break; }
    }
    if (ferror(in)) ok = false;
    fclose(in);
    if (fclose(out) != 0) ok = false;
    if (!ok) { remove(tmp); return false; }
    return atomic_replace(tmp, dst);
}

bool ja2c_symlink_atomic(const char* target, const char* linkpath) {
#ifdef _WIN32
    return ja2c_copy_file_atomic(target, linkpath);
#else
    char parent[JA2C_MAX_PATH], tmp[JA2C_MAX_PATH];
    ja2c_parent_dir(parent, sizeof(parent), linkpath);
    if (!ja2c_mkdir_p(parent)) return false;
    make_tmp_path(tmp, sizeof(tmp), linkpath);
    unlink(tmp);
    if (symlink(target, tmp) != 0) return false;
    return atomic_replace(tmp, linkpath);
#endif
}

bool ja2c_remove_tree(const char* path) {
    if (!path || !*path) return true;
#ifdef _WIN32
    DWORD attr = GetFileAttributesA(path);
    if (attr == INVALID_FILE_ATTRIBUTES) return true;
    if ((attr & FILE_ATTRIBUTE_REPARSE_POINT) || !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        if (attr & FILE_ATTRIBUTE_READONLY) SetFileAttributesA(path, attr & ~FILE_ATTRIBUTE_READONLY);
        if ((attr & FILE_ATTRIBUTE_REPARSE_POINT) && (attr & FILE_ATTRIBUTE_DIRECTORY)) {
            return RemoveDirectoryA(path) != 0 || DeleteFileA(path) != 0;
        }
        return DeleteFileA(path) != 0;
    }
    char pattern[JA2C_MAX_PATH];
    ja2c_path_join(pattern, sizeof(pattern), path, "*");
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
            char child[JA2C_MAX_PATH];
            ja2c_path_join(child, sizeof(child), path, fd.cFileName);
            ja2c_remove_tree(child);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    return RemoveDirectoryA(path) != 0;
#else
    struct stat st;
    if (lstat(path, &st) != 0) return true;
    if (S_ISLNK(st.st_mode) || !S_ISDIR(st.st_mode)) {
        return unlink(path) == 0;
    }
    DIR* d = opendir(path);
    if (d) {
        struct dirent* e;
        while ((e = readdir(d)) != NULL) {
            if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
            char child[JA2C_MAX_PATH];
            ja2c_path_join(child, sizeof(child), path, e->d_name);
            ja2c_remove_tree(child);
        }
        closedir(d);
    }
    return rmdir(path) == 0;
#endif
}
