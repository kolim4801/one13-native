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
#include "ja2c_core.h"

JA2C_PRINTF_ATTR(3, 4)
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
typedef BOOL (WINAPI *pWinHttpSetTimeouts_t)(HINTERNET, int, int, int, int);

static bool download_winhttp(const char* url, const char* part_path, uint64_t expected_size, Ja2HttpProgressCb cb, void* userdata, char* err, size_t errsz) {
    HMODULE hMod = LoadLibraryA("winhttp.dll");
    if (!hMod) { set_err(err, errsz, "LoadLibrary winhttp.dll failed"); return false; }
    pWinHttpOpen_t pWinHttpOpen; pWinHttpConnect_t pWinHttpConnect; pWinHttpOpenRequest_t pWinHttpOpenRequest; pWinHttpSetOption_t pWinHttpSetOption;
    pWinHttpSendRequest_t pWinHttpSendRequest; pWinHttpReceiveResponse_t pWinHttpReceiveResponse; pWinHttpQueryHeaders_t pWinHttpQueryHeaders;
    pWinHttpReadData_t pWinHttpReadData; pWinHttpCloseHandle_t pWinHttpCloseHandle; pWinHttpCrackUrl_t pWinHttpCrackUrl; pWinHttpSetTimeouts_t pWinHttpSetTimeouts;
    GET_PROC(pWinHttpOpen, "WinHttpOpen"); GET_PROC(pWinHttpConnect, "WinHttpConnect"); GET_PROC(pWinHttpOpenRequest, "WinHttpOpenRequest");
    GET_PROC(pWinHttpSetOption, "WinHttpSetOption"); GET_PROC(pWinHttpSendRequest, "WinHttpSendRequest"); GET_PROC(pWinHttpReceiveResponse, "WinHttpReceiveResponse");
    GET_PROC(pWinHttpQueryHeaders, "WinHttpQueryHeaders");
    GET_PROC(pWinHttpReadData, "WinHttpReadData"); GET_PROC(pWinHttpCloseHandle, "WinHttpCloseHandle"); GET_PROC(pWinHttpCrackUrl, "WinHttpCrackUrl");
    GET_PROC(pWinHttpSetTimeouts, "WinHttpSetTimeouts");

    char cur_url[2048]; strncpy(cur_url, url, 2047); cur_url[2047] = '\0';
    int redirects = 0;
    while (redirects++ < 8) {
        WCHAR wurl[2048] = {0}, host[256] = {0}, path[1536] = {0}, extra[512] = {0};
        if (MultiByteToWideChar(CP_UTF8, 0, cur_url, -1, wurl, 2048) <= 0) {
            set_err(err, errsz, "URL invalid or too long");
            FreeLibrary(hMod);
            return false;
        }
        URL_COMPONENTSW uc; memset(&uc, 0, sizeof(uc)); uc.dwStructSize = sizeof(uc);
        uc.lpszHostName = host; uc.dwHostNameLength = 256; uc.lpszUrlPath = path; uc.dwUrlPathLength = 1536;
        uc.lpszExtraInfo = extra; uc.dwExtraInfoLength = 512;
        if (!pWinHttpCrackUrl(wurl, 0, 0, &uc)) { set_err(err, errsz, "CrackUrl fail"); FreeLibrary(hMod); return false; }
        
        // Save base info for relative redirects
        WCHAR base_host[256]; memcpy(base_host, host, sizeof(host));
        INTERNET_PORT base_port = uc.nPort;
        INTERNET_SCHEME base_scheme = uc.nScheme;
        WCHAR req_path[2048];
        _snwprintf(req_path, 2047, L"%s%s", path[0] ? path : L"/", extra);
        req_path[2047] = L'\0';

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
            pWinHttpSetTimeouts(hSes, 15000, 15000, 30000, 30000);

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
            const WCHAR* sch = (base_scheme == INTERNET_SCHEME_HTTPS) ? L"https" : L"http";
            int wn = -1;
            if (loc[0] == L'/' && loc[1] == L'/') wn = _snwprintf(wurl, 2047, L"%s:%s", sch, loc);
            else if (loc[0] == L'/') wn = _snwprintf(wurl, 2047, L"%s://%s:%d%s", sch, base_host, base_port, loc);
            else if (!wcsstr(loc, L"://")) {
                WCHAR* last_sl = wcsrchr(path, L'/');
                if (last_sl) last_sl[1] = L'\0'; else { path[0] = L'/'; path[1] = L'\0'; }
                wn = _snwprintf(wurl, 2047, L"%s://%s:%d%s%s", sch, base_host, base_port, path, loc);
            } else wn = _snwprintf(wurl, 2047, L"%s", loc);
            wurl[2047] = L'\0';
            if (wn < 0 || wn >= 2047 ||
                WideCharToMultiByte(CP_UTF8, 0, wurl, -1, cur_url, sizeof(cur_url), NULL, NULL) <= 0) {
                cur_url[sizeof(cur_url) - 1] = '\0';
                set_err(err, errsz, "Redirect URL too long");
                pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod);
                return false;
            }
            if (_strnicmp(cur_url, "http://", 7) != 0 && _strnicmp(cur_url, "https://", 8) != 0) {
                set_err(err, errsz, "Unsupported redirect scheme");
                pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod);
                return false;
            }
            pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); continue;
        }
        if (code != 200) { set_err(err, errsz, "HTTP %lu", code); pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false; }

        if (expected_size == 0) {
            WCHAR clbuf[32] = {0}; DWORD csz2 = sizeof(clbuf) - sizeof(WCHAR);
            if (pWinHttpQueryHeaders(hReq, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, clbuf, &csz2, WINHTTP_NO_HEADER_INDEX)) {
                expected_size = (uint64_t)_wcstoui64(clbuf, NULL, 10);
            }
        }

        FILE* f = fopen(part_path, "wb");
        if (!f) { set_err(err, errsz, "Cannot write .part"); pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod); return false; }

        uint8_t buf[65536]; DWORD read = 0; uint64_t total = 0;
        bool dl_ok = true; BOOL rok = FALSE;
        while ((rok = pWinHttpReadData(hReq, buf, sizeof(buf), &read)) != FALSE && read > 0) {
            if (fwrite(buf, 1, read, f) != read) { dl_ok = false; break; }
            total += read;
            if (cb) cb(total, expected_size, userdata);
        }
        int fc = fclose(f);
        if (!rok || fc != 0) dl_ok = false;
        pWinHttpCloseHandle(hReq); pWinHttpCloseHandle(hCon); pWinHttpCloseHandle(hSes); FreeLibrary(hMod);
        if (!dl_ok) { set_err(err, errsz, "%s", rok ? "Write error" : "HTTP stream read interrupted"); return false; }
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
        if (nullfd >= 0) {
            if (nullfd != 1) dup2(nullfd, 1);
            if (nullfd != 2) dup2(nullfd, 2);
            if (nullfd > 2) close(nullfd);
        }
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
    if (err && errsz > 0) err[0] = '\0';
    if (!url || !dst_path || !url[0] || !dst_path[0]) {
        set_err(err, errsz, "Invalid download arguments");
        return false;
    }
    char part_path[JA2C_MAX_PATH + 16], parent[JA2C_MAX_PATH];
    ja2c_parent_dir(parent, sizeof(parent), dst_path);
    if (parent[0] && !ja2c_mkdir_p(parent)) { set_err(err, errsz, "mkdir fail"); return false; }
    
    char eff_url[2048]; const char* base = getenv("JA2N_MODS_BASE_URL");
    int neff = -1;
    if (base) {
        size_t blen = strlen(base);
        if (blen > 0 && base[blen-1] == '/') neff = snprintf(eff_url, sizeof(eff_url), "%s%s", base, ja2c_basename(url));
        else if (blen > 0) neff = snprintf(eff_url, sizeof(eff_url), "%s/%s", base, ja2c_basename(url));
        else neff = snprintf(eff_url, sizeof(eff_url), "%s", url);
    } else neff = snprintf(eff_url, sizeof(eff_url), "%s", url);

    if (neff < 0 || (size_t)neff >= sizeof(eff_url)) {
        set_err(err, errsz, "URL truncation error");
        return false;
    }

    if (ja2c_strncasecmp(eff_url, "http://", 7) != 0 && ja2c_strncasecmp(eff_url, "https://", 8) != 0) {
        set_err(err, errsz, "Invalid URL scheme");
        return false;
    }

#if defined(_WIN32)
    if (!GetTempFileNameA(parent[0] ? parent : ".", "ja2", 0, part_path)) {
        set_err(err, errsz, "Cannot create download staging file");
        return false;
    }
#else
    char stage_dir[JA2C_MAX_PATH + 32];
    int nstage = snprintf(stage_dir, sizeof(stage_dir), "%s/.ja2n-dl.XXXXXX", parent[0] ? parent : ".");
    if (nstage < 0 || (size_t)nstage >= sizeof(stage_dir)) {
        set_err(err, errsz, "Path truncation error");
        return false;
    }
    if (!ja2c_mkdtemp(stage_dir)) {
        set_err(err, errsz, "Cannot create download staging directory");
        return false;
    }
    int npart = snprintf(part_path, sizeof(part_path), "%s/payload.part", stage_dir);
    if (npart < 0 || (size_t)npart >= sizeof(part_path)) {
        rmdir(stage_dir);
        set_err(err, errsz, "Path truncation error");
        return false;
    }
#endif

    bool ok = false;
#if defined(_WIN32)
    if (download_winhttp(eff_url, part_path, expected_size, cb, userdata, err, errsz)) ok = true;
    else {
        const char* argv[] = {"curl.exe", "-fSL", "--connect-timeout", "20", "--retry", "2", "--proto", "=http,https", "--proto-redir", "=http,https", "-o", part_path, "--", eff_url, NULL};
        int ec = 0;
        if (ja2c_run_process(argv, NULL, NULL, NULL, 0, &ec) == 0 && ec == 0) {
            ok = true;
            if (err && errsz > 0) err[0] = '\0';
        }
    }
#else
    const char* argv1[] = {"curl", "-fSL", "--connect-timeout", "20", "--retry", "2", "--proto", "=http,https", "--proto-redir", "=http,https", "-o", part_path, "--", eff_url, NULL};
    if (run_dl_with_progress(argv1, part_path, expected_size, cb, userdata) == 0) ok = true;
    else {
        const char* argv2[] = {"wget", "-q", "--timeout=20", "--tries=3", "-O", part_path, "--", eff_url, NULL};
        if (run_dl_with_progress(argv2, part_path, expected_size, cb, userdata) == 0) ok = true;
    }
#endif
    if (!ok) { if (err && errsz && !err[0]) set_err(err, errsz, "Download failed (network/TLS error or missing curl/wget)"); goto cleanup; }
    if (expected_size > 0 && ja2c_file_size(part_path) != expected_size) { 
        set_err(err, errsz, "Size mismatch"); 
        ok = false; goto cleanup;
    }
    if (expected_sha256 && expected_sha256[0]) {
        char got[65];
        if (!ja2c_sha256_file(part_path, got) || ja2c_strcasecmp(got, expected_sha256) != 0) { 
            set_err(err, errsz, "SHA256 mismatch"); 
            ok = false; goto cleanup;
        }
    }
    if (cb) cb(expected_size, expected_size, userdata);
#if defined(_WIN32)
    if (!MoveFileExA(part_path, dst_path, MOVEFILE_REPLACE_EXISTING)) {
        set_err(err, errsz, "Rename failed");
        ok = false;
    }
#else
    if (rename(part_path, dst_path) != 0) {
        set_err(err, errsz, "Rename failed");
        ok = false;
    }
#endif
cleanup:
    remove(part_path);
#if !defined(_WIN32)
    rmdir(stage_dir);
#endif
    return ok;
}
