#if defined(_WIN32)
#define _WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#else
#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <time.h>
#include <errno.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "ja2c_mod.h"

static void set_err(char* err, size_t errsz, const char* fmt, ...) {
    if (!err || errsz == 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(err, errsz, fmt, ap);
    va_end(ap);
}

#if defined(_WIN32)
#define GET_PROC(fn, name) do { \
    FARPROC fp = GetProcAddress(hMod, name); \
    if (!fp) { FreeLibrary(hMod); set_err(err, errsz, "GetProcAddress %s failed", name); return false; } \
    void* vp = (void*)fp; \
    memcpy(&fn, &vp, sizeof(fn)); \
} while (0)

typedef HINTERNET (WINAPI *pWinHttpOpen_t)(LPCWSTR, DWORD, LPCWSTR, LPCWSTR, DWORD);
typedef HINTERNET (WINAPI *pWinHttpConnect_t)(HINTERNET, LPCWSTR, INTERNET_PORT, DWORD);
typedef HINTERNET (WINAPI *pWinHttpOpenRequest_t)(HINTERNET, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR*, DWORD);
typedef BOOL (WINAPI *pWinHttpSetOption_t)(HINTERNET, DWORD, LPVOID, DWORD);
typedef BOOL (WINAPI *pWinHttpSendRequest_t)(HINTERNET, LPCWSTR, DWORD, LPVOID, DWORD, DWORD, DWORD_PTR);
typedef BOOL (WINAPI *pWinHttpReceiveResponse_t)(HINTERNET, LPVOID);
typedef BOOL (WINAPI *pWinHttpQueryHeaders_t)(HINTERNET, DWORD, LPCWSTR, LPVOID, LPDWORD, LPDWORD);
typedef BOOL (WINAPI *pWinHttpReadData_t)(HINTERNET, LPVOID, DWORD, LPDWORD);
typedef BOOL (WINAPI *pWinHttpCloseHandle_t)(HINTERNET);
typedef BOOL (WINAPI *pWinHttpCrackUrl_t)(LPCWSTR, DWORD, DWORD, LPURL_COMPONENTSW);

static bool download_winhttp(const char* url, const char* part_path, uint64_t expected_size, Ja2HttpProgressCb cb, void* userdata, char* err, size_t errsz) {
    HMODULE hMod = LoadLibraryA("winhttp.dll");
    if (!hMod) { set_err(err, errsz, "LoadLibrary winhttp.dll failed"); return false; }
    pWinHttpOpen_t pWinHttpOpen; pWinHttpConnect_t pWinHttpConnect; pWinHttpOpenRequest_t pWinHttpOpenRequest; pWinHttpSetOption_t pWinHttpSetOption;
    pWinHttpSendRequest_t pWinHttpSendRequest; pWinHttpReceiveResponse_t pWinHttpReceiveResponse; pWinHttpQueryHeaders_t pWinHttpQueryHeaders;
    pWinHttpReadData_t pWinHttpReadData; pWinHttpCloseHandle_t pWinHttpCloseHandle; pWinHttpCrackUrl_t pWinHttpCrackUrl;
    GET_PROC(pWinHttpOpen, "WinHttpOpen"); GET_PROC(pWinHttpConnect, "WinHttpConnect"); GET_PROC(pWinHttpOpenRequest, "WinHttpOpenRequest");
    GET_PROC(pWinHttpSetOption, "WinHttpSetOption"); GET_PROC(pWinHttpSendRequest, "WinHttpSendRequest"); GET_PROC(pWinHttpReceiveResponse, "WinHttpReceiveResponse");
    GET_PROC(pWinHttpQueryHeaders, "WinHttpQueryHeaders");
    GET_PROC(pWinHttpReadData, "WinHttpReadData"); GET_PROC(pWinHttpCloseHandle, "WinHttpCloseHandle"); GET_PROC(pWinHttpCrackUrl, "WinHttpCrackUrl");

    char cur_url[2048]; strncpy(cur_url, url, 2047); cur_url[2047] = '\0';
    int redirects = 0;
    while (redirects++ < 8) {
        WCHAR wurl[2048] = {0}, host[256] = {0}, path[1536] = {0}, extra[512] = {0};
        MultiByteToWideChar(CP_UTF8, 0, cur_url, -1, wurl, 2048);
        URL_COMPONENTSW uc; memset(&uc, 0, sizeof(uc)); uc.dwStructSize = sizeof(uc);
        uc.lpszHostName = host; uc.dwHostNameLength = 256; uc.lpszUrlPath = path; uc.dwUrlPathLength = 1536;
        uc.lpszExtraInfo = extra; uc.dwExtraInfoLength = 512;
        if (!pWinHttpCrackUrl(wurl, 0, 0, &uc)) { set_err(err, errsz, "CrackUrl fail"); FreeLibrary(hMod); return false; }
        
        // Save base info for relative redirects
        WCHAR base_host[256]; memcpy(base_host, host, sizeof(host));
        INTERNET_PORT base_port = uc.nPort;
        INTERNET_SCHEME base_scheme = uc.nScheme;
        WCHAR req_path[2048];
        _snwprintf(req_path, 2048, L"%s%s", path[0] ? path : L"/", extra);

        bool is_loopback = (_wcsicmp(host, L"127.0.0.1") == 0 || _wcsicmp(host, L"localhost") == 0 || _wcsicmp(host, L"::1") == 0);
        bool use_no_proxy = is_loopback;
        bool retry = true;
        HINTERNET hSes = NULL, hCon = NULL, hReq = NULL;
        DWORD code = 0;

        while (retry) {
            retry = false;
            hSes = pWinHttpOpen(L"JA2NativeInstaller/1.5", use_no_proxy ? WINHTTP_ACCESS_TYPE_NO_PROXY : WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
            if (!hSes) {
                if (!use_no_proxy && !is_loopback) { use_no_proxy = true; retry = true; continue; }
                set_err(err, errsz, "Open fail"); FreeLibrary(hMod); return false;
            }

            hCon = pWinHttpConnect(hSes, host, uc.nPort, 0);
            if (!hCon) {
                if (!use_no_proxy && !is_loopback) { use_no_proxy = true; retry = true; pWinHttpCloseHandle(hSes); continue; }
                set_err(err, errsz, "Connect fail"); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false;
            }

            LPCWSTR accept_types[] = { L"*/*", NULL };
            hReq = pWinHttpOpenRequest(hCon, L"GET", req_path, NULL, WINHTTP_NO_REFERER, accept_types, (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0);
            if (!hReq) { set_err(err, errsz, "OpenRequest fail"); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false; }

            DWORD pol = WINHTTP_OPTION_REDIRECT_POLICY_NEVER; pWinHttpSetOption(hReq, WINHTTP_OPTION_REDIRECT_POLICY, &pol, sizeof(pol));
            if (!pWinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
                if (!use_no_proxy && !is_loopback) { use_no_proxy = true; retry = true; pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); continue; }
                set_err(err, errsz, "SendRequest fail"); pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false;
            }
            if (!pWinHttpReceiveResponse(hReq, NULL)) {
                if (!use_no_proxy && !is_loopback) { use_no_proxy = true; retry = true; pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); continue; }
                set_err(err, errsz, "ReceiveResponse fail"); pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false;
            }
            
            DWORD csz = sizeof(code);
            pWinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &csz, WINHTTP_NO_HEADER_INDEX);
            
            if ((code == 400 || code == 407 || code == 502) && !use_no_proxy && !is_loopback) {
                 use_no_proxy = true; retry = true; pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); continue;
            }
        }
        if (code >= 300 && code <= 308) {
            WCHAR loc[1536] = {0}; DWORD lsz = sizeof(loc) - sizeof(WCHAR);
            if (!pWinHttpQueryHeaders(hReq, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX, loc, &lsz, WINHTTP_NO_HEADER_INDEX) || !loc[0]) {
                set_err(err, errsz, "Missing redirect Location header");
                pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod);
                return false;
            }
            if (loc[0] == '/') {
                // Build full url from base
                // Assuming http/https, simple enough.
                _snwprintf(wurl, 2048, L"%s://%s:%d%s", (base_scheme == INTERNET_SCHEME_HTTPS) ? L"https" : L"http", base_host, base_port, loc);
                WideCharToMultiByte(CP_UTF8, 0, wurl, -1, cur_url, 2048, NULL, NULL);
            } else {
                WideCharToMultiByte(CP_UTF8, 0, loc, -1, cur_url, 2048, NULL, NULL);
            }
            pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); continue;
        }
        if (code != 200) { set_err(err, errsz, "HTTP %lu", code); pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false; }
        
        // Handle Size check
        if (expected_size == 0) {
            DWORD clen = 0, csz2 = sizeof(clen);
            if (pWinHttpQueryHeaders(hReq, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &clen, &csz2, WINHTTP_NO_HEADER_INDEX)) {
                expected_size = clen;
            }
        }

        FILE* f = fopen(part_path, "wb");
        if (!f) { set_err(err, errsz, "Cannot write .part"); pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false; }
        
        uint8_t buf[65536]; DWORD read = 0; uint64_t total = 0;
        bool dl_ok = true;
        while (pWinHttpReadData(hReq, buf, sizeof(buf), &read) && read > 0) {
            if (fwrite(buf, 1, read, f) != read) { dl_ok = false; break; }
            total += read;
            if (cb) cb(total, expected_size, userdata);
        }
        fclose(f); 
        pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod);
        if (!dl_ok) { remove(part_path); set_err(err, errsz, "Write error"); return false; }
        return true;
    }
    set_err(err, errsz, "Too many HTTP redirects");
    FreeLibrary(hMod); return false;
}
#else
static int run_dl_with_progress(const char* const argv[], const char* part_path, uint64_t expected_size, Ja2HttpProgressCb cb, void* userdata) {
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        int nullfd = open("/dev/null", O_WRONLY);
        if (nullfd >= 0) { dup2(nullfd, 1); dup2(nullfd, 2); close(nullfd); }
        for (int i = 3; i < 20; i++) close(i);
        execvp(argv[0], (char* const*)argv); _exit(127);
    }
    int st;
    pid_t w;
    while ((w = waitpid(pid, &st, WNOHANG)) == 0 || (w < 0 && errno == EINTR)) {
        if (w == 0) {
            if (cb) cb(ja2c_file_size(part_path), expected_size, userdata);
            struct timespec ts = {0, 100000000}; nanosleep(&ts, NULL);
        }
    }
    if (w < 0) return -1;
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}
#endif

bool ja2c_download_verified(const char* url, const char* dst_path, uint64_t expected_size, const char* expected_sha256, Ja2HttpProgressCb cb, void* userdata, char* err, size_t errsz) {
    if (!url || !dst_path || !url[0] || !dst_path[0]) {
        set_err(err, errsz, "Invalid download arguments");
        return false;
    }
    char part_path[JA2C_MAX_PATH + 16], parent[JA2C_MAX_PATH];
    snprintf(part_path, sizeof(part_path), "%s.part", dst_path);
    remove(part_path);
    
    ja2c_parent_dir(parent, sizeof(parent), dst_path);
    if (parent[0] && !ja2c_mkdir_p(parent)) { set_err(err, errsz, "mkdir fail"); return false; }
    
    char eff_url[2048]; const char* base = getenv("JA2N_MODS_BASE_URL");
    if (base) {
        size_t blen = strlen(base);
        if (blen > 0 && base[blen-1] == '/') snprintf(eff_url, 2048, "%s%s", base, ja2c_basename(url));
        else if (blen > 0) snprintf(eff_url, 2048, "%s/%s", base, ja2c_basename(url));
        else snprintf(eff_url, 2048, "%s", url);
    } else snprintf(eff_url, 2048, "%s", url);

    bool ok = false;
#if defined(_WIN32)
    if (download_winhttp(eff_url, part_path, expected_size, cb, userdata, err, errsz)) ok = true;
    else {
        const char* argv[] = {"curl.exe", "-fSL", "--connect-timeout", "20", "--retry", "2", "-o", part_path, eff_url, NULL};
        int ec = 0;
        if (ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec) == 0 && ec == 0) ok = true;
    }
#else
    const char* argv1[] = {"curl", "-fSL", "--connect-timeout", "20", "--retry", "2", "-o", part_path, eff_url, NULL};
    if (run_dl_with_progress(argv1, part_path, expected_size, cb, userdata) == 0) ok = true;
    else {
        const char* argv2[] = {"wget", "-q", "-O", part_path, eff_url, NULL};
        if (run_dl_with_progress(argv2, part_path, expected_size, cb, userdata) == 0) ok = true;
    }
#endif
    if (!ok) { remove(part_path); if (err && !err[0]) set_err(err, errsz, "Download failed (network/TLS error or missing curl/wget)"); return false; }
    if (expected_size > 0 && ja2c_file_size(part_path) != expected_size) { 
        remove(part_path); 
        set_err(err, errsz, "Size mismatch"); 
        return false; 
    }
    if (expected_sha256 && expected_sha256[0]) {
        char got[65];
        if (!ja2c_sha256_file(part_path, got) || ja2c_strcasecmp(got, expected_sha256) != 0) { 
            remove(part_path); 
            set_err(err, errsz, "SHA256 mismatch"); 
            return false; 
        }
    }
    if (cb) cb(expected_size, expected_size, userdata);
#if defined(_WIN32)
    if (!MoveFileExA(part_path, dst_path, MOVEFILE_REPLACE_EXISTING)) {
        remove(part_path);
        set_err(err, errsz, "Rename failed");
        return false;
    }
    return true;
#else
    if (rename(part_path, dst_path) != 0) {
        remove(part_path);
        set_err(err, errsz, "Rename failed");
        return false;
    }
    return true;
#endif
}
