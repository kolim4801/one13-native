#if !defined(_WIN32) && !defined(__APPLE__)
#define _XOPEN_SOURCE 700
#endif
#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#endif
#include "ja2c_core.h"

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <io.h>
#else
#include <dirent.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool copy_str(char* dst, size_t sz, const char* s) {
    int n = snprintf(dst, sz, "%s", s ? s : "");
    return n >= 0 && (size_t)n < sz;
}

static bool join_checked(char* dst, size_t sz, const char* a, const char* b) {
    if (!a || !*a) return copy_str(dst, sz, b);
    if (!b || !*b) return copy_str(dst, sz, a);
    size_t alen = strlen(a);
    while (alen > 0 && (a[alen - 1] == '/' || a[alen - 1] == '\\')) alen--;
    while (*b == '/' || *b == '\\') b++;
    int n = snprintf(dst, sz, "%.*s/%s", (int)alen, a, b);
    return n >= 0 && (size_t)n < sz;
}

static char* next_seg(char** p) {
    char* s = *p;
    if (!s) return NULL;
    while (*s == '/' || *s == '\\') s++;
    if (*s == '\0') {
        *p = s;
        return NULL;
    }
    char* start = s;
    while (*s != '\0' && *s != '/' && *s != '\\') s++;
    if (*s != '\0') {
        *s = '\0';
        *p = s + 1;
    } else {
        *p = s;
    }
    return start;
}

bool ja2c_canonical_dir(const char* path, char* dst, size_t size) {
    if (!path || !path[0] || !dst || size == 0) return false;

#ifdef _WIN32
    char full[JA2C_MAX_PATH];
    if (!_fullpath(full, path, sizeof(full))) return false;
    return copy_str(dst, size, full);
#else
    char cur[JA2C_MAX_PATH];
    if (!copy_str(cur, sizeof(cur), path)) return false;

    char tail[JA2C_MAX_PATH];
    tail[0] = '\0';

    char resolved[PATH_MAX];
    while (!realpath(cur, resolved)) {
        if (errno != ENOENT) return false;
        size_t len = strlen(cur);
        while (len > 1 && (cur[len - 1] == '/' || cur[len - 1] == '\\')) {
            cur[--len] = '\0';
        }
        char* sep = strrchr(cur, '/');
        char* bsep = strrchr(cur, '\\');
        if (bsep && (!sep || bsep > sep)) sep = bsep;

        const char* base = sep ? (sep + 1) : cur;
        if (!base[0] || strcmp(base, ".") == 0 || strcmp(base, "..") == 0) {
            return false;
        }

        char next_tail[JA2C_MAX_PATH];
        if (!join_checked(next_tail, sizeof(next_tail), base, tail)) return false;
        if (!copy_str(tail, sizeof(tail), next_tail)) return false;

        if (!sep) {
            copy_str(cur, sizeof(cur), ".");
        } else if (sep == cur) {
            copy_str(cur, sizeof(cur), "/");
        } else {
            *sep = '\0';
        }

        if (strcmp(cur, ".") == 0 || strcmp(cur, "/") == 0) {
            if (!realpath(cur, resolved)) return false;
            break;
        }
    }

    if (tail[0]) {
        char combined[JA2C_MAX_PATH];
        if (!join_checked(combined, sizeof(combined), resolved, tail)) return false;
        return copy_str(dst, size, combined);
    }
    return copy_str(dst, size, resolved);
#endif
}

uint64_t ja2c_disk_free_bytes(const char* path) {
    if (!path || !path[0]) return 0;

    char cur[JA2C_MAX_PATH];
    if (!copy_str(cur, sizeof(cur), path)) return 0;

    for (int i = 0; i < 64; i++) {
#ifdef _WIN32
        ULARGE_INTEGER avail;
        if (GetDiskFreeSpaceExA(cur, &avail, NULL, NULL)) {
            return (uint64_t)avail.QuadPart;
        }
#else
        struct statvfs st;
        if (statvfs(cur, &st) == 0) {
            return (uint64_t)st.f_bavail * (uint64_t)st.f_frsize;
        }
#endif
        char parent[JA2C_MAX_PATH];
        ja2c_parent_dir(parent, sizeof(parent), cur);
        if (!parent[0] || strcmp(parent, cur) == 0) break;
        copy_str(cur, sizeof(cur), parent);
    }
    return 0;
}

static bool ci_match_single(const char* dir, const char* seg, char* matched, size_t matched_size) {
    if (strcmp(seg, ".") == 0 || strcmp(seg, "..") == 0) {
#ifdef _WIN32
        DWORD attr = GetFileAttributesA(dir);
        if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY)) return false;
#else
        struct stat st;
        if (stat(dir, &st) != 0 || !S_ISDIR(st.st_mode)) return false;
#endif
        return copy_str(matched, matched_size, seg);
    }

#ifdef _WIN32
    char pattern[JA2C_MAX_PATH];
    ja2c_path_join(pattern, sizeof(pattern), dir, "*");
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return false;

    bool found = false;
    bool exact = false;
    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
        if (strcmp(fd.cFileName, seg) == 0) {
            copy_str(matched, matched_size, fd.cFileName);
            found = true;
            exact = true;
            break;
        }
        if (!found && ja2c_strcasecmp(fd.cFileName, seg) == 0) {
            copy_str(matched, matched_size, fd.cFileName);
            found = true;
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    (void)exact;
    return found;
#else
    DIR* d = opendir(dir);
    if (!d) return false;

    bool found = false;
    struct dirent* ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        if (strcmp(ent->d_name, seg) == 0) {
            copy_str(matched, matched_size, ent->d_name);
            found = true;
            break;
        }
        if (!found && ja2c_strcasecmp(ent->d_name, seg) == 0) {
            copy_str(matched, matched_size, ent->d_name);
            found = true;
        }
    }
    closedir(d);
    return found;
#endif
}

bool ja2c_ci_find(const char* dir, const char* name, char* dst, size_t size) {
    if (!dir || !name || !dst || size == 0) return false;

    char cur[JA2C_MAX_PATH];
    if (!copy_str(cur, sizeof(cur), dir[0] ? dir : ".")) return false;

    char rel[JA2C_MAX_PATH];
    if (!copy_str(rel, sizeof(rel), name)) return false;

    char* p = rel;
    char* seg;
    bool any = false;
    while ((seg = next_seg(&p)) != NULL) {
        any = true;
        char matched[JA2C_MAX_PATH];
        if (!ci_match_single(cur, seg, matched, sizeof(matched))) {
            dst[0] = '\0';
            return false;
        }
        char next_cur[JA2C_MAX_PATH];
        if (!join_checked(next_cur, sizeof(next_cur), cur, matched)) {
            dst[0] = '\0';
            return false;
        }
        if (!copy_str(cur, sizeof(cur), next_cur)) {
            dst[0] = '\0';
            return false;
        }
    }

    if (!any) {
        dst[0] = '\0';
        return false;
    }
    return copy_str(dst, size, cur);
}

void ja2c_ci_dst(const char* base, const char* rel, char* dst, size_t size) {
    if (!dst || size == 0) return;
    dst[0] = '\0';
    if (!base || !rel) return;

    char cur[JA2C_MAX_PATH];
    if (!copy_str(cur, sizeof(cur), base[0] ? base : ".")) return;

    char rel_buf[JA2C_MAX_PATH];
    if (!copy_str(rel_buf, sizeof(rel_buf), rel)) return;

    char* p = rel_buf;
    char* seg;
    bool resolving = true;
    while ((seg = next_seg(&p)) != NULL) {
        char matched[JA2C_MAX_PATH];
        const char* part = seg;
        if (resolving) {
            if (ci_match_single(cur, seg, matched, sizeof(matched))) {
                part = matched;
            } else {
                resolving = false;
            }
        }
        char next_cur[JA2C_MAX_PATH];
        if (!join_checked(next_cur, sizeof(next_cur), cur, part)) {
            dst[0] = '\0';
            return;
        }
        if (!copy_str(cur, sizeof(cur), next_cur)) {
            dst[0] = '\0';
            return;
        }
    }

    if (!copy_str(dst, size, cur)) {
        dst[0] = '\0';
        return;
    }
}

bool ja2c_exe_dir(char* dst, size_t size) {
    if (!dst || size == 0) return false;
    dst[0] = '\0';

    char path[JA2C_MAX_PATH];
#ifdef _WIN32
    DWORD len = GetModuleFileNameA(NULL, path, (DWORD)sizeof(path));
    if (len == 0 || len >= (DWORD)sizeof(path)) return false;
#elif defined(__APPLE__)
    uint32_t bufsize = (uint32_t)sizeof(path);
    if (_NSGetExecutablePath(path, &bufsize) != 0) return false;
    char resolved[PATH_MAX];
    if (realpath(path, resolved)) ja2c_parent_dir(dst, size, resolved);
    else ja2c_parent_dir(dst, size, path);
    return dst[0] != '\0';
#else
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (len <= 0 || (size_t)len >= sizeof(path)) return false;
    path[len] = '\0';
#endif
    ja2c_parent_dir(dst, size, path);
    return dst[0] != '\0';
}

bool ja2c_home_dir(char* dst, size_t size) {
    if (!dst || size == 0) return false;
    dst[0] = '\0';

#ifdef _WIN32
    const char* up = getenv("USERPROFILE");
    if (up && up[0]) return copy_str(dst, size, up);
    const char* hd = getenv("HOMEDRIVE");
    const char* hp = getenv("HOMEPATH");
    if (hd && hp && hd[0] && hp[0]) {
        int n = snprintf(dst, size, "%s%s", hd, hp);
        return n > 0 && (size_t)n < size;
    }
#endif
    const char* home = getenv("HOME");
    if (home && home[0]) return copy_str(dst, size, home);
    return false;
}

char* ja2c_mkdtemp(char* template_path) {
    if (!template_path) return NULL;
#ifdef _WIN32
    size_t len = strlen(template_path);
    if (len < 6 || strcmp(template_path + len - 6, "XXXXXX") != 0) return NULL;

    char* suffix = template_path + len - 6;
    static const char chars[] = "abcdefghijklmnopqrstuvwxyz0123456789";
    unsigned int seed = (unsigned int)GetCurrentProcessId() ^ (unsigned int)GetTickCount();

    for (int attempt = 0; attempt < 256; attempt++) {
        for (int i = 0; i < 6; i++) {
            seed = seed * 1664525u + 1013904223u + (unsigned int)attempt;
            suffix[i] = chars[(seed >> 16) % (sizeof(chars) - 1)];
        }
        if (_mkdir(template_path) == 0) {
            return template_path;
        }
        if (errno != EEXIST) {
            break;
        }
    }
    return NULL;
#else
    return mkdtemp(template_path);
#endif
}

static int cmp_str_ptr(const void* a, const void* b) {
    const char* sa = *(const char* const*)a;
    const char* sb = *(const char* const*)b;
    return strcmp(sa, sb);
}

static bool walk_recursive(const char* root, const char* rel_dir, Ja2WalkCb cb, void* userdata) {
    char full_dir[JA2C_MAX_PATH];
    if (!join_checked(full_dir, sizeof(full_dir), root, rel_dir)) return false;

    char** names = NULL;
    size_t count = 0;
    size_t cap = 0;

#ifdef _WIN32
    char pattern[JA2C_MAX_PATH];
    if (!join_checked(pattern, sizeof(pattern), full_dir, "*")) return false;
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return false;

    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
        if (count == cap) {
            size_t ncap = cap ? cap * 2 : 16;
            char** nnames = (char**)realloc(names, ncap * sizeof(char*));
            if (!nnames) {
                FindClose(h);
                for (size_t i = 0; i < count; i++) free(names[i]);
                free(names);
                return false;
            }
            names = nnames;
            cap = ncap;
        }
        size_t nlen = strlen(fd.cFileName) + 1;
        names[count] = (char*)malloc(nlen);
        if (!names[count]) {
            FindClose(h);
            for (size_t i = 0; i < count; i++) free(names[i]);
            free(names);
            return false;
        }
        memcpy(names[count], fd.cFileName, nlen);
        count++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(full_dir);
    if (!d) return false;

    struct dirent* ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        if (count == cap) {
            size_t ncap = cap ? cap * 2 : 16;
            char** nnames = (char**)realloc(names, ncap * sizeof(char*));
            if (!nnames) {
                closedir(d);
                for (size_t i = 0; i < count; i++) free(names[i]);
                free(names);
                return false;
            }
            names = nnames;
            cap = ncap;
        }
        size_t nlen = strlen(ent->d_name) + 1;
        names[count] = (char*)malloc(nlen);
        if (!names[count]) {
            closedir(d);
            for (size_t i = 0; i < count; i++) free(names[i]);
            free(names);
            return false;
        }
        memcpy(names[count], ent->d_name, nlen);
        count++;
    }
    closedir(d);
#endif

    if (count > 1) {
        qsort(names, count, sizeof(char*), cmp_str_ptr);
    }

    bool ok = true;
    for (size_t i = 0; i < count && ok; i++) {
        char child_full[JA2C_MAX_PATH];
        if (!join_checked(child_full, sizeof(child_full), full_dir, names[i])) { ok = false; break; }

        char child_rel[JA2C_MAX_PATH];
        if (rel_dir[0]) {
            int n = snprintf(child_rel, sizeof(child_rel), "%s/%s", rel_dir, names[i]);
            if (n < 0 || (size_t)n >= sizeof(child_rel)) {
                ok = false;
                break;
            }
        } else {
            if (!copy_str(child_rel, sizeof(child_rel), names[i])) {
                ok = false;
                break;
            }
        }

        bool is_dir = false;
        bool is_symlink = false;
        uint64_t fsize = 0;
#ifdef _WIN32
        DWORD attr = GetFileAttributesA(child_full);
        if (attr != INVALID_FILE_ATTRIBUTES) {
            is_symlink = (attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
            is_dir = !is_symlink && ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
            if (!is_dir && !is_symlink) fsize = ja2c_file_size(child_full);
        } else { ok = false; break; }
#else
        struct stat st;
        if (lstat(child_full, &st) == 0) {
            is_symlink = S_ISLNK(st.st_mode);
            if (!is_symlink) {
                is_dir = S_ISDIR(st.st_mode);
                if (!is_dir && S_ISREG(st.st_mode)) fsize = (uint64_t)st.st_size;
            }
        } else { ok = false; break; }
#endif
        if (!cb(child_rel, child_full, is_dir, is_symlink, fsize, userdata)) {
            ok = false;
            break;
        }
        if (is_dir && !is_symlink) {
            if (!walk_recursive(root, child_rel, cb, userdata)) {
                ok = false;
                break;
            }
        }
    }

    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
    free(names);
    return ok;
}

bool ja2c_walk_dir(const char* path, Ja2WalkCb cb, void* userdata) {
    if (!path || !path[0] || !cb) return false;
    return walk_recursive(path, "", cb, userdata);
}
