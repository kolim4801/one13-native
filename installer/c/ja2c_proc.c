#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif
#include "ja2c_core.h"

#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#else
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#ifdef _WIN32
static void ja2c_proc_append_quoted(Ja2StrBuf *sb, const char *arg) {
    int contains_space = 0;
    const char *p;
    for (p = arg; *p; ++p) {
        if (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\v' || *p == '\"') {
            contains_space = 1;
            break;
        }
    }
    if (!contains_space && *arg != '\0') {
        ja2c_sb_append(sb, arg);
        return;
    }

    ja2c_sb_append(sb, "\"");
    size_t backslashes = 0;
    for (p = arg; *p; ++p) {
        if (*p == '\\') {
            backslashes++;
        } else if (*p == '\"') {
            for (size_t i = 0; i < backslashes * 2 + 1; ++i) {
                ja2c_sb_append(sb, "\\");
            }
            backslashes = 0;
            ja2c_sb_append(sb, "\"");
        } else {
            for (size_t i = 0; i < backslashes; ++i) {
                ja2c_sb_append(sb, "\\");
            }
            backslashes = 0;
            char ch[2] = {*p, '\0'};
            ja2c_sb_append(sb, ch);
        }
    }
    for (size_t i = 0; i < backslashes * 2; ++i) {
        ja2c_sb_append(sb, "\\");
    }
    ja2c_sb_append(sb, "\"");
}
#endif

int ja2c_run_process(const char* const argv[], const char* cwd, const char* const env_kv[], char* out_buf, size_t out_cap, int* exit_code) {
    if (!argv || !argv[0]) {
        if (exit_code) *exit_code = -1;
        return -1;
    }

#ifndef _WIN32
    int pfd[2] = {-1, -1};
    int use_pipe = (out_buf && out_cap > 0);
    if (use_pipe) {
        out_buf[0] = '\0';
        if (pipe(pfd) != 0) {
            if (exit_code) *exit_code = -1;
            return -1;
        }
    }

    pid_t pid = fork();
    if (pid < 0) {
        if (use_pipe) {
            close(pfd[0]);
            close(pfd[1]);
        }
        if (exit_code) *exit_code = -1;
        return -1;
    }

    if (pid == 0) {
        if (cwd && *cwd && chdir(cwd) != 0) {
            _exit(127);
        }
        if (env_kv) {
            for (size_t i = 0; env_kv[i] != NULL; ++i) {
                const char *kv = env_kv[i];
                const char *eq = strchr(kv, '=');
                if (eq) {
                    size_t klen = (size_t)(eq - kv);
                    char *k = (char*)malloc(klen + 1);
                    if (k) {
                        memcpy(k, kv, klen);
                        k[klen] = '\0';
                        setenv(k, eq + 1, 1);
                        free(k);
                    }
                }
            }
        }
        if (use_pipe) {
            close(pfd[0]);
            dup2(pfd[1], STDOUT_FILENO);
            dup2(pfd[1], STDERR_FILENO);
            close(pfd[1]);
        }
        execvp(argv[0], (char* const*)(uintptr_t)argv);
        _exit(127);
    }

    if (use_pipe) {
        close(pfd[1]);
        size_t total_read = 0;
        char drain_buf[512];
        while (1) {
            if (total_read < out_cap - 1) {
                ssize_t n = read(pfd[0], out_buf + total_read, out_cap - 1 - total_read);
                if (n < 0) {
                    if (errno == EINTR) continue;
                    break;
                }
                if (n == 0) break;
                total_read += (size_t)n;
            } else {
                ssize_t n = read(pfd[0], drain_buf, sizeof(drain_buf));
                if (n < 0) {
                    if (errno == EINTR) continue;
                    break;
                }
                if (n == 0) break;
            }
        }
        out_buf[total_read] = '\0';
        close(pfd[0]);
    }

    int st = 0;
    int r;
    while ((r = waitpid(pid, &st, 0)) < 0) {
        if (errno != EINTR) break;
    }
    if (r < 0) {
        if (exit_code) *exit_code = -1;
        return -1;
    }

    if (exit_code) {
        *exit_code = WIFEXITED(st) ? WEXITSTATUS(st) : (128 + WTERMSIG(st));
    }
    return 0;

#else
    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    for (size_t i = 0; argv[i] != NULL; ++i) {
        if (i > 0) ja2c_sb_append(&sb, " ");
        ja2c_proc_append_quoted(&sb, argv[i]);
    }

    char *env_block = NULL;
    if (env_kv != NULL) {
        char *sys_env = GetEnvironmentStringsA();
        size_t capacity = 4096;
        size_t len = 0;
        env_block = (char*)malloc(capacity);
        if (env_block && sys_env) {
            const char *curr = sys_env;
            while (*curr != '\0' && env_block != NULL) {
                size_t elen = strlen(curr);
                const char *eq = strchr(curr, '=');
                int replace = 0;
                if (eq && eq != curr) {
                    size_t klen = (size_t)(eq - curr);
                    for (size_t i = 0; env_kv[i] != NULL; ++i) {
                        const char *nek = env_kv[i];
                        const char *neq = strchr(nek, '=');
                        if (neq) {
                            size_t nklen = (size_t)(neq - nek);
                            if (klen == nklen && ja2c_strncasecmp(curr, nek, klen) == 0) {
                                replace = 1;
                                break;
                            }
                        }
                    }
                }
                if (!replace) {
                    while (len + elen + 1 >= capacity) {
                        capacity *= 2;
                        char *tmp = (char*)realloc(env_block, capacity);
                        if (!tmp) {
                            free(env_block);
                            env_block = NULL;
                            break;
                        }
                        env_block = tmp;
                    }
                    if (!env_block) break;
                    memcpy(env_block + len, curr, elen + 1);
                    len += elen + 1;
                }
                curr += elen + 1;
            }
            FreeEnvironmentStringsA(sys_env);

            if (env_block) {
                for (size_t i = 0; env_kv[i] != NULL; ++i) {
                    size_t elen = strlen(env_kv[i]);
                    while (len + elen + 1 >= capacity) {
                        capacity *= 2;
                        char *tmp = (char*)realloc(env_block, capacity);
                        if (!tmp) {
                            free(env_block);
                            env_block = NULL;
                            break;
                        }
                        env_block = tmp;
                    }
                    if (!env_block) break;
                    memcpy(env_block + len, env_kv[i], elen + 1);
                    len += elen + 1;
                }
            }
            if (env_block) {
                if (len + 1 > capacity) {
                    char *tmp = (char*)realloc(env_block, len + 1);
                    if (tmp) env_block = tmp;
                }
                if (env_block) env_block[len] = '\0';
            }
        }
    }

    HANDLE hRead = NULL, hWrite = NULL;
    int use_pipe = (out_buf && out_cap > 0);
    if (use_pipe) {
        out_buf[0] = '\0';
        SECURITY_ATTRIBUTES sa;
        sa.nLength = sizeof(sa);
        sa.bInheritHandle = TRUE;
        sa.lpSecurityDescriptor = NULL;
        if (!CreatePipe(&hRead, &hWrite, &sa, 0)) {
            if (exit_code) *exit_code = -1;
            ja2c_sb_free(&sb);
            free(env_block);
            return -1;
        }
        SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    memset(&pi, 0, sizeof(pi));

    if (use_pipe) {
        si.dwFlags |= STARTF_USESTDHANDLES;
        si.hStdOutput = hWrite;
        si.hStdError = hWrite;
        si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    }

    const char *work_dir = (cwd && *cwd) ? cwd : NULL;
    BOOL ret = CreateProcessA(NULL, sb.data, NULL, NULL, TRUE, CREATE_NO_WINDOW, env_block, work_dir, &si, &pi);

    ja2c_sb_free(&sb);
    free(env_block);

    if (use_pipe) {
        CloseHandle(hWrite);
    }

    if (!ret) {
        if (use_pipe) {
            CloseHandle(hRead);
        }
        if (exit_code) *exit_code = -1;
        return -1;
    }

    if (use_pipe) {
        size_t total_read = 0;
        char drain_buf[512];
        DWORD bytes_read = 0;
        while (1) {
            if (total_read < out_cap - 1) {
                if (!ReadFile(hRead, out_buf + total_read, (DWORD)(out_cap - 1 - total_read), &bytes_read, NULL) || bytes_read == 0) {
                    break;
                }
                total_read += bytes_read;
            } else {
                if (!ReadFile(hRead, drain_buf, sizeof(drain_buf), &bytes_read, NULL) || bytes_read == 0) {
                    break;
                }
            }
        }
        out_buf[total_read] = '\0';
        CloseHandle(hRead);
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD dwExit = 0;
    GetExitCodeProcess(pi.hProcess, &dwExit);
    if (exit_code) *exit_code = (int)dwExit;

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
#endif
}
