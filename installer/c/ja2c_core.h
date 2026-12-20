#ifndef JA2C_CORE_H
#define JA2C_CORE_H

#include <stdarg.h>
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define JA2C_MAX_PATH 1024

/* --- String Buffer --- */

/** Dynamic string buffer structure. */
typedef struct {
    char* data;
    size_t len;
    size_t cap;
} Ja2StrBuf;

/** Initialize an empty string buffer. */
void ja2c_sb_init(Ja2StrBuf* sb);
/** Free the resources held by the string buffer. */
void ja2c_sb_free(Ja2StrBuf* sb);
/** Append n characters from a string to the buffer. */
void ja2c_sb_append_n(Ja2StrBuf* sb, const char* str, size_t n);
/** Append a null-terminated string to the buffer. */
void ja2c_sb_append(Ja2StrBuf* sb, const char* str);
/** Append formatted output to the buffer. */
#if defined(__GNUC__) || defined(__clang__)
#ifdef __MINGW_PRINTF_FORMAT
#define JA2C_PRINTF_ATTR(f, a) __attribute__((format(__MINGW_PRINTF_FORMAT, f, a)))
#elif defined(_WIN32) && defined(__GNUC__) && !defined(__clang__)
#define JA2C_PRINTF_ATTR(f, a) __attribute__((format(gnu_printf, f, a)))
#else
#define JA2C_PRINTF_ATTR(f, a) __attribute__((format(printf, f, a)))
#endif
#else
#define JA2C_PRINTF_ATTR(f, a)
#endif
JA2C_PRINTF_ATTR(2, 3)
void ja2c_sb_appendf(Ja2StrBuf* sb, const char* fmt, ...);

/* --- ASCII & Globbing --- */

/** Case-insensitive ASCII string comparison. */
int ja2c_strcasecmp(const char* s1, const char* s2);
/** Case-insensitive ASCII string comparison up to n characters. */
int ja2c_strncasecmp(const char* s1, const char* s2, size_t n);
/** Case-insensitive ASCII substring search. */
char* ja2c_strcasestr(const char* haystack, const char* needle);
/** Trim whitespace from both ends of a string in-place. */
char* ja2c_trim_inplace(char* s);
/** Match a string against a glob pattern (supports * and ?). */
bool ja2c_glob_match(const char* pattern, const char* str);

/* --- Paths & Filesystem --- */

/** Convert backslashes to forward slashes in-place. */
void ja2c_normalize_slashes(char* path);
/** Join two path components into a destination buffer. */
void ja2c_path_join(char* dst, size_t size, const char* a, const char* b);
/** Extract the parent directory into dst. */
void ja2c_parent_dir(char* dst, size_t size, const char* path);
/** Return a pointer to the last component of the path. */
const char* ja2c_basename(const char* path);
/** Recursively create directories. */
bool ja2c_mkdir_p(const char* path);
/** Check if a file or directory exists. */
bool ja2c_file_exists(const char* path);
/** Check if the path is a directory. */
bool ja2c_is_dir(const char* path);
/** Check if the path is a symbolic link. */
bool ja2c_is_symlink(const char* path);
/** Get the size of a file in bytes. */
uint64_t ja2c_file_size(const char* path);
/** Read an entire file into a buffer. Caller must free result. */
char* ja2c_read_file(const char* path, size_t* out_len);
/** Write data to a file atomically via a temporary file. */
bool ja2c_write_file_atomic(const char* path, const void* data, size_t len);
/** Copy a file atomically. */
bool ja2c_copy_file_atomic(const char* src, const char* dst);
/** Create a symbolic link atomically. */
bool ja2c_symlink_atomic(const char* target, const char* linkpath);
/** Recursively remove a directory or file. */
bool ja2c_remove_tree(const char* path);
/** Resolve a path to an absolute, normalized directory path. */
bool ja2c_canonical_dir(const char* path, char* dst, size_t size);
/** Resolve a file path to an absolute path by canonicalizing its parent directory. */
bool ja2c_canonical_file(const char* path, char* dst, size_t size);
/** Get available disk space in bytes for the given path. */
uint64_t ja2c_disk_free_bytes(const char* path);
/** Find a file case-insensitively in a directory. Returns true if found. */
bool ja2c_ci_find(const char* dir, const char* name, char* dst, size_t size);
/** Construct a destination path for case-insensitive operations. */
void ja2c_ci_dst(const char* base, const char* rel, char* dst, size_t size);
/** Get the directory containing the current executable. */
bool ja2c_exe_dir(char* dst, size_t size);
/** Get the user's home directory. */
bool ja2c_home_dir(char* dst, size_t size);
/** Create a unique temporary directory. */
char* ja2c_mkdtemp(char* template_path);

/** Callback for ja2c_walk_dir. Return false to stop walking. */
typedef bool (*Ja2WalkCb)(const char* rel_path, const char* full_path, bool is_dir, bool is_symlink, uint64_t size, void* userdata);
/** Recursively walk a directory, calling cb for each entry. */
bool ja2c_walk_dir(const char* path, Ja2WalkCb cb, void* userdata);

/* --- Process Runner --- */

/** Run an external process and optionally capture stdout. */
int ja2c_run_process(const char* const argv[], const char* cwd, const char* const env_kv[], char* out_buf, size_t out_cap, int* exit_code);

/* --- Hashing --- */

/** Calculate SHA-256 hash of a memory buffer. hex65 must be at least 65 bytes. */
void ja2c_sha256_bytes(const void* data, size_t len, char hex65[65]);
/** Calculate SHA-256 hash of a file. hex65 must be at least 65 bytes. */
bool ja2c_sha256_file(const char* path, char hex65[65]);
/** Calculate CRC32 checksum of a memory buffer. */
uint32_t ja2c_crc32_bytes(const void* data, size_t len);

#endif /* JA2C_CORE_H */
