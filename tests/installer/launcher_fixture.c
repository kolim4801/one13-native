#define _POSIX_C_SOURCE 200809L
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        puts("ja2 launcher stub");
        return 0;
    }

    char cwd[PATH_MAX];
    const char *log_path = getenv("JA2N_TEST_LAUNCH_LOG");
    if (!log_path || !getcwd(cwd, sizeof cwd))
        return 1;
    FILE *log = fopen(log_path, "a");
    if (!log)
        return 1;

    fprintf(log, "%s\n%s\n", argv[0], cwd);
    for (int i = 1; i < argc; ++i)
        fprintf(log, "%s\n", argv[i]);
    return fclose(log) != 0;
}
