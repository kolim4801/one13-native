// JA2 native port: stand-in for the Windows-only in-game Lua console window (written for this project).
#pragma once
#include "windows.h"
class Console {
public:
	Console(const char*, const char*, const char*, const char*) {}
	BOOL Create(HWND) { return FALSE; }
};
