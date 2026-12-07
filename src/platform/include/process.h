#pragma once
#ifndef _WIN32
#include <unistd.h>
#include <pthread.h>
#else
#include_next <process.h>
#endif
