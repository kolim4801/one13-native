#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#endif
#define _POSIX_C_SOURCE 200809L
#include "input_settings.h"

#include <SDL.h>
#include <errno.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#ifndef _WIN32
#include <sys/file.h>
#include <unistd.h>
#else
#include <io.h>
#include <process.h>
#include <windows.h>
#ifndef STDIN_FILENO
#define STDIN_FILENO 0
#endif
#define isatty _isatty
#endif

static const char *const devices[] = {"pad", "touch", "mouse", "keyboard"};
enum { DEVICE_COUNT = sizeof(devices) / sizeof(devices[0]), ALL_DEVICES = (1 << DEVICE_COUNT) - 1 };

struct profile_ini {
    char *text;
    const char *value;
    const char *value_end;
    const char *native_end;
    struct stat original;
};

#ifdef _WIN32
static wchar_t *wide_path(const char *path)
{
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, NULL, 0);
    if (!count) return NULL;
    wchar_t *wide = malloc((size_t)count * sizeof(*wide));
    if (wide && !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, wide, count)) {
        free(wide);
        return NULL;
    }
    return wide;
}
#endif

static bool read_profile(const char *path, struct profile_ini *ini)
{
#ifdef _WIN32
    wchar_t *wide = wide_path(path);
    if (!wide) return false;
    FILE *file = _wfopen(wide, L"rb");
    free(wide);
#else
    FILE *file = fopen(path, "rb");
#endif
    if (!file) return false;
    if (fstat(fileno(file), &ini->original) != 0 || !S_ISREG(ini->original.st_mode)) {
        fclose(file);
        return false;
    }
    // Read the original bytes and reject embedded NULs before attempting to edit.
    size_t sz = (size_t)ini->original.st_size;
    ini->text = malloc(sz + 1);
    if (!ini->text) {
        fclose(file);
        return false;
    }
    size_t got = sz ? fread(ini->text, 1, sz, file) : 0;
    bool ok = got == sz && !ferror(file);
    fclose(file);
    if (!ok || memchr(ini->text, '\0', got)) {
        free(ini->text);
        ini->text = NULL;
        return false;
    }
    ini->text[got] = '\0';

    // The game uses the last input key in any [Native] section.
    bool native = false;
    for (const char *line = ini->text; *line;) {
        const char *newline = strchr(line, '\n');
        const char *end = newline ? newline : line + strlen(line);
        if (end > line && end[-1] == '\r') --end;
        if (*line == '[') {
            native = end - line >= 8 && !strncasecmp(line, "[Native]", 8) &&
                     (end - line == 8 || strchr(" \t;#", line[8]));
        }
        if (native) {
            ini->native_end = newline ? newline + 1 : line + strlen(line);
            const char *equal = end > line ? memchr(line, '=', (size_t)(end - line)) : NULL;
            if (equal && equal - line >= 5 && !strncasecmp(line, "input", 5) &&
                line + 5 + strspn(line + 5, " \t") == equal) {
                const char *value = equal + 1 + strspn(equal + 1, " \t");
                const char *suffix = value + strcspn(value, ";#\r\n");
                while (suffix > value && (suffix[-1] == ' ' || suffix[-1] == '\t')) --suffix;
                ini->value = value;
                ini->value_end = suffix;
            }
        }
        if (!newline) break;
        line = newline + 1;
    }
    return true;
}

static unsigned parse_devices(const char *value, const char *end, bool strict)
{
    unsigned selected = 0;
    while (value < end) {
        size_t length = strcspn(value, ", \t\r\n;#");
        if (length > (size_t)(end - value)) length = end - value;
        if (length) {
            unsigned i = 0;
            while (i < DEVICE_COUNT && (strlen(devices[i]) != length || strncasecmp(value, devices[i], length))) ++i;
            if (i < DEVICE_COUNT) selected |= 1u << i;
            else if (strict) return 0;
            value += length;
        }
        if (value < end) {
            if (strict && strchr(";#", *value)) return 0;
            ++value;
        }
    }
    return selected;
}

static void format_devices(unsigned selected, char value[32])
{
    value[0] = '\0';
    for (unsigned i = 0; i < DEVICE_COUNT; ++i) {
        if (!(selected & (1u << i))) continue;
        if (*value) strcat(value, ",");
        strcat(value, devices[i]);
    }
}

static bool replace_profile(const char *path, const struct profile_ini *ini, const char *value)
{
    // Preserve the INI bytes outside the selected value. Publish with a same-directory rename.
    static atomic_ullong sequence;
    size_t size = strlen(path) + 48;
    char *temp = malloc(size);
    if (!temp) return false;
#ifdef _WIN32
    wchar_t *wide = wide_path(path);
    wchar_t *wide_temp = NULL;
    HANDLE handle = INVALID_HANDLE_VALUE;
    while (wide) {
        snprintf(temp, size, "%s.ja2n-%d-%llu", path, _getpid(),
                 atomic_fetch_add_explicit(&sequence, 1, memory_order_relaxed));
        wide_temp = wide_path(temp);
        if (!wide_temp) break;
        handle = CreateFileW(wide_temp, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
        if (handle != INVALID_HANDLE_VALUE) break;
        DWORD error = GetLastError();
        if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS) break;
        free(wide_temp);
        wide_temp = NULL;
    }
    int fd = handle == INVALID_HANDLE_VALUE ? -1 : _open_osfhandle((intptr_t)handle, _O_BINARY | _O_WRONLY);
    FILE *file = fd < 0 ? NULL : _fdopen(fd, "wb");
    if (!file && handle != INVALID_HANDLE_VALUE) {
        if (fd < 0) CloseHandle(handle);
        else _close(fd);
        _wremove(wide_temp);
    }
#else
    int fd;
    do {
        snprintf(temp, size, "%s.ja2n-%ld-%llu", path, (long)getpid(),
                 atomic_fetch_add_explicit(&sequence, 1, memory_order_relaxed));
        fd = open(temp, O_WRONLY | O_CREAT | O_EXCL, 0600);
    } while (fd < 0 && errno == EEXIST);
    FILE *file = fd < 0 ? NULL : fdopen(fd, "wb");
    if (!file && fd >= 0) {
        close(fd);
        unlink(temp);
    }
#endif
    if (!file) {
#ifdef _WIN32
        free(wide_temp);
        free(wide);
#endif
        free(temp);
        return false;
    }
    bool ok = false;
    {
        const char *eol = strstr(ini->text, "\r\n") ? "\r\n" : "\n";
        const char *start = ini->value ? ini->value : ini->native_end;
        if (!start) start = ini->text + strlen(ini->text);
        size_t prefix = start - ini->text;
        ok = fwrite(ini->text, 1, prefix, file) == prefix;
        if (ok && ini->value) {
            const char *suffix = ini->value_end;
            const char *space = *suffix && strchr(";#", *suffix) ? " " : "";
            ok = fprintf(file, "%s%s%s", value, space, suffix) >= 0;
        } else if (ok) {
            if (prefix && start[-1] != '\n') ok = fputs(eol, file) != EOF;
            if (ok && !ini->native_end) ok = fprintf(file, "[Native]%s", eol) >= 0;
            if (ok) ok = fprintf(file, "input = %s%s%s", value, eol, start) >= 0;
        }
#ifndef _WIN32
        if (fchmod(fd, ini->original.st_mode & 0777) != 0) ok = false;
#endif
        if (fclose(file) != 0) ok = false;
    }
    struct stat current;
    if (ok) {
#ifdef _WIN32
        FILE *live = _wfopen(wide, L"rb");
        ok = live && fstat(fileno(live), &current) == 0;
        if (live) fclose(live);
#else
        ok = stat(path, &current) == 0;
#endif
        ok = ok && current.st_dev == ini->original.st_dev &&
             current.st_ino == ini->original.st_ino && current.st_size == ini->original.st_size &&
#if defined(__linux__)
             current.st_mtim.tv_sec == ini->original.st_mtim.tv_sec &&
             current.st_mtim.tv_nsec == ini->original.st_mtim.tv_nsec;
#else
             current.st_mtime == ini->original.st_mtime;
#endif
    }
#ifdef _WIN32
    if (ok) ok = MoveFileExW(wide_temp, wide, MOVEFILE_REPLACE_EXISTING) != 0;
#else
    if (ok) ok = rename(temp, path) == 0;
#endif
#ifdef _WIN32
    if (!ok) _wremove(wide_temp);
    free(wide_temp);
    free(wide);
#else
    if (!ok) remove(temp);
#endif
    free(temp);
    return ok;
}

static bool save_profile(const char *path, const char *value)
{
    size_t size = strlen(path) + sizeof(".lock");
    char *lock_path = malloc(size);
    if (!lock_path) return false;
    snprintf(lock_path, size, "%s.lock", path);

    // Keep the lock file in place so every saver locks the same file.
#ifdef _WIN32
    wchar_t *wide = wide_path(lock_path);
    HANDLE lock = wide ? CreateFileW(wide, GENERIC_READ | GENERIC_WRITE,
                                     FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                     OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL)
                       : INVALID_HANDLE_VALUE;
    free(wide);
    OVERLAPPED region = {0};
    bool locked = lock != INVALID_HANDLE_VALUE &&
                  LockFileEx(lock, LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &region);
#else
    int lock = open(lock_path, O_RDWR | O_CREAT | O_CLOEXEC, 0600);
    int result = -1;
    if (lock >= 0) {
        do {
            result = flock(lock, LOCK_EX);
        } while (result < 0 && errno == EINTR);
    }
    bool locked = result == 0;
#endif
    free(lock_path);
    struct profile_ini ini = {0};
    bool ok = locked && read_profile(path, &ini) && replace_profile(path, &ini, value);
    free(ini.text);
#ifdef _WIN32
    if (locked) UnlockFileEx(lock, 0, 1, 0, &region);
    if (lock != INVALID_HANDLE_VALUE) CloseHandle(lock);
#else
    if (lock >= 0) close(lock);
#endif
    return ok;
}

static int select_devices(unsigned *selected)
{
    const char *message = "Toggle the input devices to use the next time you start the game.";
    for (;;) {
        char labels[DEVICE_COUNT][24];
        SDL_MessageBoxButtonData buttons[DEVICE_COUNT + 2];
        for (unsigned i = 0; i < DEVICE_COUNT; ++i) {
            snprintf(labels[i], sizeof(labels[i]), "%s [%s]", devices[i], *selected & (1u << i) ? "on" : "off");
            buttons[i] = (SDL_MessageBoxButtonData){0, i, labels[i]};
        }
        buttons[DEVICE_COUNT] = (SDL_MessageBoxButtonData){SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, DEVICE_COUNT, "Save"};
        buttons[DEVICE_COUNT + 1] = (SDL_MessageBoxButtonData){SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, -1, "Cancel"};
        SDL_MessageBoxData box = {0, NULL, "JA2 Input Devices", message, DEVICE_COUNT + 2, buttons, NULL};
        int button = -1;
        if (SDL_ShowMessageBox(&box, &button) != 0) {
            fprintf(stderr, "JA2 input devices: %s\n", SDL_GetError());
            return -1;
        }
        if (button < 0) return 0;
        if (button < DEVICE_COUNT) *selected ^= 1u << button;
        else if (*selected) return 1;
        else message = "Select at least one input device before saving.";
    }
}

int ja2n_input_settings(const char *path, int argc, char **argv)
{
    bool graphical = argc == 0 && !isatty(STDIN_FILENO);
    struct profile_ini ini = {0};
    if (!read_profile(path, &ini)) goto io_error;

    unsigned selected = ini.value ? parse_devices(ini.value, ini.value_end, false) : ALL_DEVICES;
    char value[32];
    format_devices(selected, value);
    if (argc == 1 && !strcmp(argv[0], "--show")) {
        puts(value);
        free(ini.text);
        return 0;
    }
    if (argc == 0) {
        free(ini.text);
        ini = (struct profile_ini){0};
        if (graphical) {
            int result = select_devices(&selected);
            if (result <= 0) return result < 0;
        } else {
            char line[256] = {0};
            printf("Input devices [%s] (pad,touch,mouse,keyboard; Enter keeps the selection): ", value);
            fflush(stdout);
            bool eof = !fgets(line, sizeof(line), stdin);
            size_t length = strlen(line);
            if (!eof && length > 0) selected = parse_devices(line, line + length, true);
            bool cancel = eof || strspn(line, " \t\r\n") == length;
            if (cancel) return 0;
        }
    } else {
        selected = argc == 1 ? parse_devices(argv[0], argv[0] + strlen(argv[0]), true) : 0;
    }
    if (!selected) {
        fprintf(stderr, "usage: --input-settings [--show | <pad,touch,mouse,keyboard subset>]\n");
        free(ini.text);
        return 2;
    }
    format_devices(selected, value);
    if (!save_profile(path, value)) goto io_error;
    free(ini.text);
    return 0;

io_error:
    free(ini.text);
    fprintf(stderr, "JA2 input devices: could not read or update %s\n", path);
    if (graphical) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "JA2 Input Devices", "Could not read or update Ja2.ini.", NULL);
    return 1;
}
