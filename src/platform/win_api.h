// win_api.h - the subset of Win32 API functions the game calls, implemented in win_api.cpp
// (POSIX) or as Phase-A stubs. Grows as compile errors show what is needed.
#ifndef JA2_WIN_API_H
#define JA2_WIN_API_H
#include "win_types.h"
#include <cstdarg>

DWORD GetTickCount(void);
DWORD timeGetTime(void);
void Sleep(DWORD ms);
BOOL QueryPerformanceCounter(LARGE_INTEGER *c);
BOOL QueryPerformanceFrequency(LARGE_INTEGER *f);
DWORD GetLastError(void);
void OutputDebugStringA(LPCSTR s);
#define OutputDebugString OutputDebugStringA

struct CRITICAL_SECTION { void *impl; };
typedef CRITICAL_SECTION *LPCRITICAL_SECTION;
void InitializeCriticalSection(CRITICAL_SECTION *cs);
void DeleteCriticalSection(CRITICAL_SECTION *cs);
void EnterCriticalSection(CRITICAL_SECTION *cs);
void LeaveCriticalSection(CRITICAL_SECTION *cs);
BOOL TryEnterCriticalSection(CRITICAL_SECTION *cs);

#define MB_OK 0x0u
#define MB_OKCANCEL 0x1u
#define MB_YESNO 0x4u
#define MB_ICONERROR 0x10u
#define MB_ICONSTOP 0x10u
#define MB_ICONWARNING 0x30u
#define MB_ICONEXCLAMATION 0x30u
#define MB_ICONINFORMATION 0x40u
#define MB_TOPMOST 0x40000u
#define MB_SETFOREGROUND 0x10000u
#define MB_SYSTEMMODAL 0x1000u
#define MB_TASKMODAL 0x2000u
#define MB_APPLMODAL 0x0u
#define IDOK 1
#define IDCANCEL 2
#define IDYES 6
#define IDNO 7
int MessageBoxA(HWND h, LPCSTR text, LPCSTR caption, UINT type);
int MessageBoxW(HWND h, LPCWSTR text, LPCWSTR caption, UINT type);
#define MessageBox MessageBoxA

// ---- files (POSIX-backed, win_api.cpp) ----
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 0x1u
#define FILE_SHARE_WRITE 0x2u
#define CREATE_NEW 1
#define CREATE_ALWAYS 2
#define OPEN_EXISTING 3
#define OPEN_ALWAYS 4
#define TRUNCATE_EXISTING 5
#define FILE_ATTRIBUTE_READONLY 0x1u
#define FILE_ATTRIBUTE_HIDDEN 0x2u
#define FILE_ATTRIBUTE_SYSTEM 0x4u
#define FILE_ATTRIBUTE_DIRECTORY 0x10u
#define FILE_ATTRIBUTE_ARCHIVE 0x20u
#define FILE_ATTRIBUTE_NORMAL 0x80u
#define FILE_ATTRIBUTE_TEMPORARY 0x100u
#define FILE_ATTRIBUTE_COMPRESSED 0x800u
#define FILE_ATTRIBUTE_OFFLINE 0x1000u
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#define FILE_FLAG_RANDOM_ACCESS 0x10000000u
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000u
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2
#define INVALID_SET_FILE_POINTER ((DWORD)-1)
#define INVALID_FILE_SIZE ((DWORD)-1)
#define ERROR_SUCCESS 0L
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_PATH_NOT_FOUND 3L
#define ERROR_NO_MORE_FILES 18L
#define ERROR_NOT_READY 21L
#define ERROR_INSUFFICIENT_BUFFER 122L
#define ERROR_ALREADY_EXISTS 183L
#define DRIVE_UNKNOWN 0
#define DRIVE_FIXED 3
#define DRIVE_CDROM 5
struct SECURITY_ATTRIBUTES { DWORD nLength; LPVOID lpSecurityDescriptor; BOOL bInheritHandle; };
typedef SECURITY_ATTRIBUTES *LPSECURITY_ATTRIBUTES;
struct OVERLAPPED { ULONG_PTR Internal, InternalHigh; DWORD Offset, OffsetHigh; HANDLE hEvent; };
typedef OVERLAPPED *LPOVERLAPPED;
typedef struct _WIN32_FIND_DATAA {
  DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  DWORD nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1; CHAR cFileName[MAX_PATH]; CHAR cAlternateFileName[14];
} WIN32_FIND_DATAA, WIN32_FIND_DATA, *LPWIN32_FIND_DATA, *PWIN32_FIND_DATA, *LPWIN32_FIND_DATAA;
typedef struct _WIN32_FIND_DATAW {
  DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  DWORD nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1; wchar_t cFileName[MAX_PATH]; wchar_t cAlternateFileName[14];
} WIN32_FIND_DATAW, *LPWIN32_FIND_DATAW, *PWIN32_FIND_DATAW;
HANDLE CreateFileA(LPCSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa, DWORD disp, DWORD flags, HANDLE tmpl);
#define CreateFile CreateFileA
BOOL ReadFile(HANDLE h, LPVOID buf, DWORD n, LPDWORD read, LPOVERLAPPED ov);
BOOL WriteFile(HANDLE h, LPCVOID buf, DWORD n, LPDWORD written, LPOVERLAPPED ov);
DWORD SetFilePointer(HANDLE h, LONG dist, PLONG distHigh, DWORD method);
BOOL SetEndOfFile(HANDLE h);
DWORD GetFileSize(HANDLE h, LPDWORD high);
BOOL GetFileTime(HANDLE h, FILETIME *c, FILETIME *a, FILETIME *w);
BOOL CloseHandle(HANDLE h);
BOOL FlushFileBuffers(HANDLE h);
HANDLE FindFirstFileA(LPCSTR pattern, WIN32_FIND_DATAA *fd);
BOOL FindNextFileA(HANDLE h, WIN32_FIND_DATAA *fd);
BOOL FindClose(HANDLE h);
#define FindFirstFile FindFirstFileA
#define FindNextFile FindNextFileA
DWORD GetFileAttributesA(LPCSTR name);
BOOL SetFileAttributesA(LPCSTR name, DWORD attr);
#define GetFileAttributes GetFileAttributesA
#define SetFileAttributes SetFileAttributesA
BOOL DeleteFileA(LPCSTR name);
BOOL CopyFileA(LPCSTR from, LPCSTR to, BOOL failIfExists);
BOOL MoveFileA(LPCSTR from, LPCSTR to);
BOOL CreateDirectoryA(LPCSTR name, LPSECURITY_ATTRIBUTES sa);
BOOL RemoveDirectoryA(LPCSTR name);
BOOL SetCurrentDirectoryA(LPCSTR name);
DWORD GetCurrentDirectoryA(DWORD n, LPSTR buf);
DWORD GetModuleFileNameA(HMODULE m, LPSTR buf, DWORD n);
UINT GetSystemDirectoryA(LPSTR buf, UINT n);
UINT GetDriveTypeA(LPCSTR root);
DWORD GetLogicalDriveStringsA(DWORD n, LPSTR buf);
BOOL GetDiskFreeSpaceA(LPCSTR root, LPDWORD spc, LPDWORD bps, LPDWORD freeClusters, LPDWORD totalClusters);
BOOL GetVolumeInformationA(LPCSTR root, LPSTR vol, DWORD volN, LPDWORD serial, LPDWORD maxComp, LPDWORD fsFlags, LPSTR fs, DWORD fsN);
#define DeleteFile DeleteFileA
#define CopyFile CopyFileA
#define MoveFile MoveFileA
#define CreateDirectory CreateDirectoryA
#define RemoveDirectory RemoveDirectoryA
#define SetCurrentDirectory SetCurrentDirectoryA
#define GetCurrentDirectory GetCurrentDirectoryA
#define GetModuleFileName GetModuleFileNameA
#define GetSystemDirectory GetSystemDirectoryA
#define GetDriveType GetDriveTypeA
#define GetLogicalDriveStrings GetLogicalDriveStringsA
#define GetDiskFreeSpace GetDiskFreeSpaceA
#define GetVolumeInformation GetVolumeInformationA
LONG CompareFileTime(const FILETIME *a, const FILETIME *b);
BOOL FileTimeToSystemTime(const FILETIME *ft, SYSTEMTIME *st);
BOOL FileTimeToLocalFileTime(const FILETIME *ft, FILETIME *lft);
BOOL SystemTimeToTzSpecificLocalTime(void *tz, const SYSTEMTIME *u, SYSTEMTIME *l);
void GetLocalTime(SYSTEMTIME *st);
void GetSystemTime(SYSTEMTIME *st);
#ifndef _WIN32
void _splitpath(const char *path, char *drive, char *dir, char *fname, char *ext);
void _makepath(char *path, const char *drive, const char *dir, const char *fname, const char *ext);
#endif
DWORD GetPrivateProfileStringA(LPCSTR sec, LPCSTR key, LPCSTR def, LPSTR out, DWORD n, LPCSTR file);
UINT GetPrivateProfileIntA(LPCSTR sec, LPCSTR key, INT def, LPCSTR file);
BOOL WritePrivateProfileStringA(LPCSTR sec, LPCSTR key, LPCSTR val, LPCSTR file);
#define GetPrivateProfileString GetPrivateProfileStringA
#define GetPrivateProfileInt GetPrivateProfileIntA
#define WritePrivateProfileString WritePrivateProfileStringA
DWORD GetEnvironmentVariableA(LPCSTR name, LPSTR buf, DWORD n);
BOOL SetEnvironmentVariableA(LPCSTR name, LPCSTR val);
#define GetEnvironmentVariable GetEnvironmentVariableA
#define SetEnvironmentVariable SetEnvironmentVariableA

// ---- strings / code pages ----
#define CP_ACP 0
#define CP_UTF8 65001
int MultiByteToWideChar(UINT cp, DWORD flags, LPCSTR src, int srcLen, char16_t *dst, int dstLen);
int MultiByteToWideChar(UINT cp, DWORD flags, LPCSTR src, int srcLen, wchar_t *dst, int dstLen);
int WideCharToMultiByte(UINT cp, DWORD flags, const char16_t *src, int srcLen, LPSTR dst, int dstLen, LPCSTR defChar, BOOL *usedDef);
int WideCharToMultiByte(UINT cp, DWORD flags, const wchar_t *src, int srcLen, LPSTR dst, int dstLen, LPCSTR defChar, BOOL *usedDef);
int lstrlenA(LPCSTR s);
#define lstrlen lstrlenA
LPSTR CharLowerA(LPSTR s);
#define CharLower CharLowerA
#define FORMAT_MESSAGE_ALLOCATE_BUFFER 0x100
#define FORMAT_MESSAGE_IGNORE_INSERTS 0x200
#define FORMAT_MESSAGE_FROM_SYSTEM 0x1000
DWORD FormatMessageA(DWORD flags, LPCVOID src, DWORD id, DWORD lang, LPSTR buf, DWORD n, va_list *args);
#define FormatMessage FormatMessageA
#define MAKELANGID(p, s) ((((WORD)(s)) << 10) | (WORD)(p))
#define LANG_NEUTRAL 0
#define SUBLANG_DEFAULT 1

// ---- memory ----
#define HEAP_ZERO_MEMORY 0x8u
#define MEM_COMMIT 0x1000u
#define MEM_RESERVE 0x2000u
#define MEM_DECOMMIT 0x4000u
#define MEM_RELEASE 0x8000u
#define PAGE_READWRITE 0x4u
#define GMEM_MOVEABLE 0x2u
#define GMEM_DDESHARE 0x2000u
HANDLE GetProcessHeap(void);
LPVOID HeapAlloc(HANDLE heap, DWORD flags, SIZE_T n);
BOOL HeapFree(HANDLE heap, DWORD flags, LPVOID p);
LPVOID VirtualAlloc(LPVOID addr, SIZE_T n, DWORD type, DWORD prot);
BOOL VirtualFree(LPVOID addr, SIZE_T n, DWORD type);
BOOL VirtualLock(LPVOID addr, SIZE_T n);
BOOL VirtualUnlock(LPVOID addr, SIZE_T n);
HGLOBAL GlobalAlloc(UINT flags, SIZE_T n);
LPVOID GlobalLock(HGLOBAL h);
BOOL GlobalUnlock(HGLOBAL h);
HGLOBAL GlobalFree(HGLOBAL h);
struct MEMORYSTATUS { DWORD dwLength, dwMemoryLoad; SIZE_T dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual; };
typedef MEMORYSTATUS *LPMEMORYSTATUS;
void GlobalMemoryStatus(MEMORYSTATUS *ms);
struct OSVERSIONINFOA { DWORD dwOSVersionInfoSize, dwMajorVersion, dwMinorVersion, dwBuildNumber, dwPlatformId; CHAR szCSDVersion[128]; };
typedef OSVERSIONINFOA OSVERSIONINFO, *LPOSVERSIONINFO;
#define VER_PLATFORM_WIN32_WINDOWS 1
#define VER_PLATFORM_WIN32_NT 2
BOOL GetVersionExA(OSVERSIONINFOA *vi);
#define GetVersionEx GetVersionExA

// ---- threads / events / timers ----
#define INFINITE 0xFFFFFFFFu
#define WAIT_OBJECT_0 0x0u
#define WAIT_ABANDONED 0x80u
#define WAIT_ABANDONED_0 0x80u
#define WAIT_TIMEOUT 0x102u
#define WAIT_FAILED 0xFFFFFFFFu
typedef DWORD (WINAPI *LPTHREAD_START_ROUTINE)(LPVOID);
HANDLE CreateThread(LPSECURITY_ATTRIBUTES sa, SIZE_T stack, LPTHREAD_START_ROUTINE fn, LPVOID arg, DWORD flags, LPDWORD id);
DWORD GetCurrentThreadId(void);
DWORD GetCurrentProcessId(void);
HANDLE CreateEventA(LPSECURITY_ATTRIBUTES sa, BOOL manualReset, BOOL initial, LPCSTR name);
#define CreateEvent CreateEventA
BOOL SetEvent(HANDLE h);
BOOL ResetEvent(HANDLE h);
DWORD WaitForSingleObject(HANDLE h, DWORD ms);
DWORD WaitForMultipleObjects(DWORD n, const HANDLE *hs, BOOL all, DWORD ms);
DWORD WaitForMultipleObjectsEx(DWORD n, const HANDLE *hs, BOOL all, DWORD ms, BOOL alertable);
#define YieldProcessor() ((void)0)
typedef UINT MMRESULT;
typedef void (CALLBACK *LPTIMECALLBACK)(UINT id, UINT msg, DWORD_PTR user, DWORD_PTR dw1, DWORD_PTR dw2);
#define TIME_ONESHOT 0x0u
#define TIME_PERIODIC 0x1u
#define TIMERR_NOERROR 0
#define TIMERR_NOCANDO 97
struct TIMECAPS { UINT wPeriodMin, wPeriodMax; };
typedef TIMECAPS *LPTIMECAPS;
MMRESULT timeSetEvent(UINT delay, UINT res, LPTIMECALLBACK fn, DWORD_PTR user, UINT flags);
MMRESULT timeKillEvent(UINT id);
MMRESULT timeGetDevCaps(TIMECAPS *tc, UINT size);
MMRESULT timeBeginPeriod(UINT p);
MMRESULT timeEndPeriod(UINT p);
typedef void (CALLBACK *TIMERPROC)(HWND, UINT, UINT_PTR, DWORD);
UINT_PTR SetTimer(HWND w, UINT_PTR id, UINT ms, TIMERPROC fn);
BOOL KillTimer(HWND w, UINT_PTR id);

// ---- registry (always "not found" in the native port) ----
#define HKEY_CLASSES_ROOT ((HKEY)(ULONG_PTR)0x80000000)
#define HKEY_CURRENT_USER ((HKEY)(ULONG_PTR)0x80000001)
#define HKEY_LOCAL_MACHINE ((HKEY)(ULONG_PTR)0x80000002)
#define KEY_READ 0x20019u
#define KEY_WRITE 0x20006u
#define KEY_ALL_ACCESS 0xF003Fu
#define REG_NONE 0
#define REG_SZ 1
#define REG_BINARY 3
#define REG_DWORD 4
#define REG_OPTION_NON_VOLATILE 0
typedef DWORD REGSAM;
LONG RegOpenKeyExA(HKEY k, LPCSTR sub, DWORD opt, REGSAM sam, HKEY *out);
LONG RegCreateKeyExA(HKEY k, LPCSTR sub, DWORD res, LPSTR cls, DWORD opt, REGSAM sam, LPSECURITY_ATTRIBUTES sa, HKEY *out, LPDWORD disp);
LONG RegQueryValueExA(HKEY k, LPCSTR name, LPDWORD res, LPDWORD type, LPBYTE data, LPDWORD n);
LONG RegSetValueExA(HKEY k, LPCSTR name, DWORD res, DWORD type, const BYTE *data, DWORD n);
LONG RegDeleteValueA(HKEY k, LPCSTR name);
LONG RegDeleteKeyA(HKEY k, LPCSTR sub);
LONG RegCloseKey(HKEY k);
#define RegOpenKeyEx RegOpenKeyExA
#define RegCreateKeyEx RegCreateKeyExA
#define RegQueryValueEx RegQueryValueExA
#define RegSetValueEx RegSetValueExA
#define RegDeleteValue RegDeleteValueA
#define RegDeleteKey RegDeleteKeyA

// ---- windowing / input (Phase A: inert; Phase B: SDL2) ----
typedef LRESULT (CALLBACK *WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef LRESULT (CALLBACK *HOOKPROC)(int, WPARAM, LPARAM);
struct WNDCLASSA { UINT style; WNDPROC lpfnWndProc; int cbClsExtra, cbWndExtra; HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground; LPCSTR lpszMenuName, lpszClassName; };
typedef WNDCLASSA WNDCLASS;
struct MOUSEHOOKSTRUCT { POINT pt; HWND hwnd; UINT wHitTestCode; ULONG_PTR dwExtraInfo; };
struct MOUSEHOOKSTRUCTEX : MOUSEHOOKSTRUCT { DWORD mouseData; };
#define CS_VREDRAW 0x1u
#define CS_HREDRAW 0x2u
#define WS_OVERLAPPED 0x0u
#define WS_POPUP 0x80000000u
#define WS_VISIBLE 0x10000000u
#define WS_SYSMENU 0x80000u
#define WS_MAXIMIZEBOX 0x10000u
#define WS_MINIMIZEBOX 0x20000u
#define WS_CAPTION 0xC00000u
#define WS_THICKFRAME 0x40000u
#define WS_OVERLAPPEDWINDOW (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)
#define WS_EX_TOPMOST 0x8u
#define WS_EX_APPWINDOW 0x40000u
#define SW_HIDE 0
#define SW_SHOWNORMAL 1
#define SW_SHOW 5
#define SW_MINIMIZE 6
#define SW_RESTORE 9
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define PM_NOREMOVE 0x0u
#define PM_REMOVE 0x1u
#define WH_MOUSE 7
#define WH_KEYBOARD 2
#define WHEEL_DELTA 120
#define XBUTTON1 0x1
#define XBUTTON2 0x2
#define CF_TEXT 1
#define CF_UNICODETEXT 13
#define CLR_INVALID 0xFFFFFFFFu
#define RDH_RECTANGLES 1
#define MAKEINTRESOURCE(i) ((LPSTR)(ULONG_PTR)(WORD)(i))
#define GET_WHEEL_DELTA_WPARAM(w) ((short)HIWORD(w))
#define GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
enum : UINT {
  WM_NULL = 0x0, WM_CREATE = 0x1, WM_DESTROY = 0x2, WM_MOVE = 0x3, WM_SIZE = 0x5, WM_ACTIVATE = 0x6, WM_SETFOCUS = 0x7,
  WM_KILLFOCUS = 0x8, WM_PAINT = 0xF, WM_CLOSE = 0x10, WM_QUIT = 0x12, WM_ACTIVATEAPP = 0x1C, WM_SETCURSOR = 0x20,
  WM_KEYFIRST = 0x100, WM_KEYDOWN = 0x100, WM_KEYUP = 0x101, WM_CHAR = 0x102, WM_SYSKEYDOWN = 0x104, WM_SYSKEYUP = 0x105,
  WM_KEYLAST = 0x109, WM_TIMER = 0x113, WM_MOUSEFIRST = 0x200, WM_MOUSEMOVE = 0x200, WM_LBUTTONDOWN = 0x201,
  WM_LBUTTONUP = 0x202, WM_LBUTTONDBLCLK = 0x203, WM_RBUTTONDOWN = 0x204, WM_RBUTTONUP = 0x205, WM_RBUTTONDBLCLK = 0x206,
  WM_MBUTTONDOWN = 0x207, WM_MBUTTONUP = 0x208, WM_MOUSEWHEEL = 0x20A, WM_XBUTTONDOWN = 0x20B, WM_XBUTTONUP = 0x20C,
  WM_MOUSELAST = 0x20D, WM_USER = 0x400, WM_APP = 0x8000,
};
enum : int {
  VK_LBUTTON = 0x01, VK_RBUTTON = 0x02, VK_CANCEL = 0x03, VK_MBUTTON = 0x04, VK_XBUTTON1 = 0x05, VK_XBUTTON2 = 0x06,
  VK_BACK = 0x08, VK_TAB = 0x09, VK_CLEAR = 0x0C, VK_RETURN = 0x0D, VK_SHIFT = 0x10, VK_CONTROL = 0x11, VK_MENU = 0x12,
  VK_PAUSE = 0x13, VK_CAPITAL = 0x14, VK_KANA = 0x15, VK_HANGEUL = 0x15, VK_HANGUL = 0x15, VK_JUNJA = 0x17, VK_FINAL = 0x18,
  VK_HANJA = 0x19, VK_KANJI = 0x19, VK_ESCAPE = 0x1B, VK_CONVERT = 0x1C, VK_NONCONVERT = 0x1D, VK_ACCEPT = 0x1E,
  VK_MODECHANGE = 0x1F, VK_SPACE = 0x20, VK_PRIOR = 0x21, VK_NEXT = 0x22, VK_END = 0x23, VK_HOME = 0x24, VK_LEFT = 0x25,
  VK_UP = 0x26, VK_RIGHT = 0x27, VK_DOWN = 0x28, VK_SELECT = 0x29, VK_PRINT = 0x2A, VK_EXECUTE = 0x2B, VK_SNAPSHOT = 0x2C,
  VK_INSERT = 0x2D, VK_DELETE = 0x2E, VK_HELP = 0x2F, VK_LWIN = 0x5B, VK_RWIN = 0x5C, VK_APPS = 0x5D, VK_SLEEP = 0x5F,
  VK_NUMPAD0 = 0x60, VK_NUMPAD1, VK_NUMPAD2, VK_NUMPAD3, VK_NUMPAD4, VK_NUMPAD5, VK_NUMPAD6, VK_NUMPAD7, VK_NUMPAD8, VK_NUMPAD9,
  VK_MULTIPLY = 0x6A, VK_ADD = 0x6B, VK_SEPARATOR = 0x6C, VK_SUBTRACT = 0x6D, VK_DECIMAL = 0x6E, VK_DIVIDE = 0x6F,
  VK_F1 = 0x70, VK_F2, VK_F3, VK_F4, VK_F5, VK_F6, VK_F7, VK_F8, VK_F9, VK_F10, VK_F11, VK_F12, VK_F13, VK_F14, VK_F15, VK_F16,
  VK_F17, VK_F18, VK_F19, VK_F20, VK_F21, VK_F22, VK_F23, VK_F24,
  VK_NUMLOCK = 0x90, VK_SCROLL = 0x91, VK_OEM_NEC_EQUAL = 0x92, VK_OEM_FJ_JISHO = 0x92, VK_OEM_FJ_MASSHOU = 0x93,
  VK_OEM_FJ_TOUROKU = 0x94, VK_OEM_FJ_LOYA = 0x95, VK_OEM_FJ_ROYA = 0x96,
  VK_LSHIFT = 0xA0, VK_RSHIFT = 0xA1, VK_LCONTROL = 0xA2, VK_RCONTROL = 0xA3, VK_LMENU = 0xA4, VK_RMENU = 0xA5,
  VK_BROWSER_BACK = 0xA6, VK_BROWSER_FORWARD = 0xA7, VK_BROWSER_REFRESH = 0xA8, VK_BROWSER_STOP = 0xA9,
  VK_BROWSER_SEARCH = 0xAA, VK_BROWSER_FAVORITES = 0xAB, VK_BROWSER_HOME = 0xAC,
  VK_VOLUME_MUTE = 0xAD, VK_VOLUME_DOWN = 0xAE, VK_VOLUME_UP = 0xAF,
  VK_MEDIA_NEXT_TRACK = 0xB0, VK_MEDIA_PREV_TRACK = 0xB1, VK_MEDIA_STOP = 0xB2, VK_MEDIA_PLAY_PAUSE = 0xB3,
  VK_LAUNCH_MAIL = 0xB4, VK_LAUNCH_MEDIA_SELECT = 0xB5, VK_LAUNCH_APP1 = 0xB6, VK_LAUNCH_APP2 = 0xB7,
  VK_OEM_1 = 0xBA, VK_OEM_PLUS = 0xBB, VK_OEM_COMMA = 0xBC, VK_OEM_MINUS = 0xBD, VK_OEM_PERIOD = 0xBE, VK_OEM_2 = 0xBF,
  VK_OEM_3 = 0xC0, VK_OEM_4 = 0xDB, VK_OEM_5 = 0xDC, VK_OEM_6 = 0xDD, VK_OEM_7 = 0xDE, VK_OEM_8 = 0xDF, VK_OEM_AX = 0xE1,
  VK_OEM_102 = 0xE2, VK_ICO_HELP = 0xE3, VK_ICO_00 = 0xE4, VK_PROCESSKEY = 0xE5, VK_ICO_CLEAR = 0xE6, VK_PACKET = 0xE7,
  VK_OEM_RESET = 0xE9, VK_OEM_JUMP = 0xEA,
  VK_OEM_PA1 = 0xEB, VK_OEM_PA2 = 0xEC, VK_OEM_PA3 = 0xED, VK_OEM_WSCTRL = 0xEE, VK_OEM_CUSEL = 0xEF, VK_OEM_ATTN = 0xF0,
  VK_OEM_FINISH = 0xF1, VK_OEM_COPY = 0xF2, VK_OEM_AUTO = 0xF3, VK_OEM_ENLW = 0xF4, VK_OEM_BACKTAB = 0xF5, VK_ATTN = 0xF6,
  VK_CRSEL = 0xF7, VK_EXSEL = 0xF8, VK_EREOF = 0xF9, VK_PLAY = 0xFA, VK_ZOOM = 0xFB, VK_NONAME = 0xFC, VK_PA1 = 0xFD,
  VK_OEM_CLEAR = 0xFE,
};
ATOM RegisterClassA(const WNDCLASSA *wc);
#define RegisterClass RegisterClassA
HWND CreateWindowExA(DWORD ex, LPCSTR cls, LPCSTR title, DWORD style, int x, int y, int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param);
#define CreateWindowEx CreateWindowExA
BOOL ShowWindow(HWND w, int cmd);
BOOL UpdateWindow(HWND w);
HWND SetFocus(HWND w);
HWND GetFocus(void);
HWND GetActiveWindow(void);
HWND SetActiveWindow(HWND w);
BOOL SetForegroundWindow(HWND w);
BOOL DestroyWindow(HWND w);
BOOL AdjustWindowRectEx(LPRECT r, DWORD style, BOOL menu, DWORD ex);
BOOL GetClientRect(HWND w, LPRECT r);
BOOL GetWindowRect(HWND w, LPRECT r);
BOOL MoveWindow(HWND w, int x, int y, int cx, int cy, BOOL repaint);
BOOL ScreenToClient(HWND w, LPPOINT p);
BOOL ClientToScreen(HWND w, LPPOINT p);
BOOL OffsetRect(LPRECT r, int dx, int dy);
BOOL SetRect(LPRECT r, int l, int t, int rr, int b);
BOOL IsWindowVisible(HWND w);
BOOL SetWindowPos(HWND w, HWND after, int x, int y, int cx, int cy, UINT flags);
enum { SWP_NOSIZE = 0x1, SWP_NOMOVE = 0x2, SWP_NOZORDER = 0x4, SWP_SHOWWINDOW = 0x40 };
enum { WM_GETMINMAXINFO = 0x24, WM_DEVICECHANGE = 0x219 };
typedef struct tagMINMAXINFO { POINT ptReserved, ptMaxSize, ptMaxPosition, ptMinTrackSize, ptMaxTrackSize; } MINMAXINFO;
#define KF_ALTDOWN 0x2000
HWND FindWindowExA(HWND parent, HWND after, LPCSTR cls, LPCSTR title);
#define FindWindowEx FindWindowExA
UINT RegisterWindowMessageA(LPCSTR name);
#define RegisterWindowMessage RegisterWindowMessageA
#define MSH_MOUSEWHEEL "MSWHEEL_ROLLMSG"
BOOL FreeConsole(void);
// Natively the command line comes from /proc/self/cmdline or ja2n_set_cmdline as wchar_t, the VFS string type (D-003).
void ja2n_set_cmdline(int argc, char **argv);
const wchar_t *GetCommandLineW(void);
typedef struct _EXCEPTION_POINTERS { void *ExceptionRecord; void *ContextRecord; } EXCEPTION_POINTERS, *PEXCEPTION_POINTERS;
BOOL IntersectRect(LPRECT d, const RECT *a, const RECT *b);
int GetSystemMetrics(int i);
BOOL GetCursorPos(LPPOINT p);
BOOL SetCursorPos(int x, int y);
HCURSOR SetCursor(HCURSOR c);
int ShowCursor(BOOL show);
BOOL ClipCursor(const RECT *r);
BOOL GetClipCursor(LPRECT r);
HWND SetCapture(HWND w);
BOOL ReleaseCapture(void);
SHORT GetAsyncKeyState(int vk);
SHORT GetKeyState(int vk);
HICON LoadIconA(HINSTANCE i, LPCSTR name);
HCURSOR LoadCursorA(HINSTANCE i, LPCSTR name);
#define LoadIcon LoadIconA
#define LoadCursor LoadCursorA
#define IDC_ARROW MAKEINTRESOURCE(32512)
#define IDI_APPLICATION MAKEINTRESOURCE(32512)
BOOL PeekMessageA(LPMSG m, HWND w, UINT a, UINT b, UINT remove);
BOOL GetMessageA(LPMSG m, HWND w, UINT a, UINT b);
BOOL TranslateMessage(const MSG *m);
LRESULT DispatchMessageA(const MSG *m);
BOOL PostMessageA(HWND w, UINT msg, WPARAM wp, LPARAM lp);
LRESULT SendMessageA(HWND w, UINT msg, WPARAM wp, LPARAM lp);
LRESULT DefWindowProcA(HWND w, UINT msg, WPARAM wp, LPARAM lp);
void PostQuitMessage(int code);
#define PeekMessage PeekMessageA
#define GetMessage GetMessageA
#define DispatchMessage DispatchMessageA
#define PostMessage PostMessageA
#define SendMessage SendMessageA
#define DefWindowProc DefWindowProcA
HHOOK SetWindowsHookExA(int id, HOOKPROC fn, HINSTANCE mod, DWORD thread);
#define SetWindowsHookEx SetWindowsHookExA
BOOL UnhookWindowsHookEx(HHOOK h);
LRESULT CallNextHookEx(HHOOK h, int code, WPARAM wp, LPARAM lp);
BOOL OpenClipboard(HWND w);
BOOL CloseClipboard(void);
BOOL EmptyClipboard(void);
BOOL IsClipboardFormatAvailable(UINT f);
HANDLE GetClipboardData(UINT f);
HANDLE SetClipboardData(UINT f, HANDLE h);
HMODULE GetModuleHandleA(LPCSTR name);
#define GetModuleHandle GetModuleHandleA

// ---- structured exception handling: compiled as plain C++ (no SEH on Linux) ----
#define EXCEPTION_EXECUTE_HANDLER 1
#define EXCEPTION_CONTINUE_SEARCH 0
#define EXCEPTION_CONTINUE_EXECUTION (-1)
#define EXCEPTION_ACCESS_VIOLATION 0xC0000005u
#define __try try
#define __except(x) catch (...)
// __try{A} __finally{B} -> try{A}catch(...){throw;}{B}: B runs on normal exit (SEH crash handling dropped)
#define __finally catch (...) { throw; }
#define __leave
#define GetExceptionCode() 0u
#define GetExceptionInformation() nullptr

// ---- GDI text (WinFont.cpp). Phase A: inert, no fonts; Phase B: SDL_ttf or game bitmap fonts ----
#define LF_FACESIZE 32
struct LOGFONTA { LONG lfHeight, lfWidth, lfEscapement, lfOrientation, lfWeight; BYTE lfItalic, lfUnderline, lfStrikeOut, lfCharSet, lfOutPrecision, lfClipPrecision, lfQuality, lfPitchAndFamily; CHAR lfFaceName[LF_FACESIZE]; };
typedef LOGFONTA LOGFONT, *LPLOGFONT, *PLOGFONT;
struct TEXTMETRICA { LONG tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading, tmAveCharWidth, tmMaxCharWidth, tmWeight, tmOverhang, tmDigitizedAspectX, tmDigitizedAspectY; BYTE tmFirstChar, tmLastChar, tmDefaultChar, tmBreakChar, tmItalic, tmUnderlined, tmStruckOut, tmPitchAndFamily, tmCharSet; };
typedef TEXTMETRICA TEXTMETRIC, *LPTEXTMETRIC;
#define FW_NORMAL 400
#define FW_BOLD 700
#define DEFAULT_CHARSET 1
#define OUT_DEFAULT_PRECIS 0
#define CLIP_DEFAULT_PRECIS 0
#define ANTIALIASED_QUALITY 4
#define VARIABLE_PITCH 2
#define FF_DONTCARE 0
#define TRANSPARENT 1
#define OPAQUE 2
#define TA_LEFT 0
#define TA_TOP 0
HDC GetDC(HWND w);
int ReleaseDC(HWND w, HDC dc);
HGDIOBJ SelectObject(HDC dc, HGDIOBJ o);
BOOL DeleteObject(HGDIOBJ o);
HFONT CreateFontIndirectA(const LOGFONTA *lf);
#define CreateFontIndirect CreateFontIndirectA
COLORREF SetTextColor(HDC dc, COLORREF c);
COLORREF SetBkColor(HDC dc, COLORREF c);
int SetBkMode(HDC dc, int m);
UINT SetTextAlign(HDC dc, UINT a);
BOOL TextOutW(HDC dc, int x, int y, LPCWSTR s, int n);
BOOL GetTextExtentPoint32W(HDC dc, LPCWSTR s, int n, LPSIZE sz);
BOOL GetTextMetricsA(HDC dc, TEXTMETRICA *tm);
#define GetTextMetrics GetTextMetricsA
int lstrlenW(LPCWSTR s);
#endif
