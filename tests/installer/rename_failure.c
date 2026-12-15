#define _POSIX_C_SOURCE 200809L
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Fail one atomic publication at an exact target, then permit rollback. */
static int should_fail_target(const char* target) {
    static int failed;
    const char* fail_target = getenv("JA2N_TEST_FAIL_RENAME");
    if (!failed && fail_target && target && strcmp(target, fail_target) == 0) {
        failed = 1;
        errno = EIO;
        return 1;
    }
    return 0;
}

int rename(const char* source, const char* target) {
    static int (*real_rename)(const char*, const char*);
    if (should_fail_target(target)) return -1;
    if (!real_rename) real_rename = dlsym(RTLD_NEXT, "rename");
    if (!real_rename) { errno = ENOSYS; return -1; }
    return real_rename(source, target);
}

int renameat(int olddirfd, const char* oldpath, int newdirfd, const char* newpath) {
    static int (*real_renameat)(int, const char*, int, const char*);
    if (!real_renameat) real_renameat = dlsym(RTLD_NEXT, "renameat");
    if (!real_renameat) { errno = ENOSYS; return -1; }

    if (newpath && newpath[0]) {
        if (newpath[0] == '/' || newdirfd == AT_FDCWD) {
            if (should_fail_target(newpath)) return -1;
        } else {
            char fd_path[64];
            char dir_buf[PATH_MAX];
            char full[PATH_MAX];
            snprintf(fd_path, sizeof(fd_path), "/proc/self/fd/%d", newdirfd);
            ssize_t len = readlink(fd_path, dir_buf, sizeof(dir_buf) - 1);
            if (len >= 0 && (size_t)len < sizeof(dir_buf) - 1) {
                dir_buf[len] = '\0';
                int written;
                if (strcmp(dir_buf, "/") == 0)
                    written = snprintf(full, sizeof(full), "/%s", newpath);
                else
                    written = snprintf(full, sizeof(full), "%s/%s", dir_buf, newpath);
                if (written >= 0 && (size_t)written < sizeof(full) &&
                    should_fail_target(full)) return -1;
            }
        }
    }
    return real_renameat(olddirfd, oldpath, newdirfd, newpath);
}
