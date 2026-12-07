#pragma once
#ifdef _WIN32
#include_next <direct.h>
#else
#include "ja2_compat.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#endif
