#pragma once
#ifdef __APPLE__
#include <stdlib.h>
#include <alloca.h>
#else
#include_next <malloc.h>
#endif
