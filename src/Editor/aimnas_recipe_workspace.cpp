// Modified 2026-12-14 by the JA2 Native Port contributors: isolate AIMNAS writes and reject staging directory redirection.
#include "aimnas_recipe_workspace.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

#ifndef _WIN32
#include <dirent.h>
#include <fcntl.h>
#include <ftw.h>
#include <limits.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

namespace {
std::string outputName;
std::string workspacePath;
std::string outputPath;
int outputDirectory = -1;
int batchMapsDir = -1;
int batchStagingDir = -1;

int RemoveWorkspaceEntry(const char *path, const struct stat *, int, struct FTW *)
{
    return std::remove(path);
}

void CleanupWorkspace()
{
    if (!workspacePath.empty())
        nftw(workspacePath.c_str(), RemoveWorkspaceEntry, 8, FTW_PHYS | FTW_DEPTH);
    if (outputDirectory >= 0) {
        close(outputDirectory);
        outputDirectory = -1;
    }
    if (batchMapsDir >= 0) {
        close(batchMapsDir);
        batchMapsDir = -1;
    }
    if (batchStagingDir >= 0) {
        close(batchStagingDir);
        batchStagingDir = -1;
    }
}

bool ValidateRelSegment(const char *name)
{
    if (!name || !name[0])
        return false;
    if (std::strcmp(name, ".") == 0 || std::strcmp(name, "..") == 0)
        return false;
    for (const char *p = name; *p; ++p) {
        if (*p == '/' || *p == '\\')
            return false;
    }
    return true;
}

bool SplitRelativePath(const char *relativePath, std::vector<std::string> &segments)
{
    segments.clear();
    if (!relativePath || !relativePath[0] || relativePath[0] == '/' || relativePath[0] == '\\')
        return false;
    const char *start = relativePath;
    for (const char *p = relativePath;; ++p) {
        if (*p == '\\')
            return false;
        if (*p == '/' || *p == '\0') {
            const std::string seg(start, static_cast<std::size_t>(p - start));
            if (!ValidateRelSegment(seg.c_str()))
                return false;
            segments.push_back(seg);
            if (*p == '\0')
                break;
            start = p + 1;
        }
    }
    return !segments.empty();
}

int EnsureSubdirAt(int parentFd, const char *name)
{
    if (!ValidateRelSegment(name)) {
        errno = EINVAL;
        return -1;
    }
    if (mkdirat(parentFd, name, 0755) != 0 && errno != EEXIST)
        return -1;
    return openat(parentFd, name, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
}

bool OutputIsAvailable(int directory)
{
    struct DirectoryCloser { void operator()(DIR *value) const { closedir(value); } };
    const int fd = openat(directory, ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (fd < 0)
        return false;
    std::unique_ptr<DIR, DirectoryCloser> scan(fdopendir(fd));
    if (!scan) {
        close(fd);
        return false;
    }
    errno = 0;
    while (const auto *entry = readdir(scan.get())) {
        if (strcasecmp(entry->d_name, outputName.c_str()) == 0) {
            errno = EEXIST;
            return false;
        }
    }
    return errno == 0;
}

bool IsWithinDirectory(std::string path, const char *root)
{
    struct stat boundary{};
    if (stat(root, &boundary) != 0)
        return false;
    for (;;) {
        struct stat ancestor{};
        if (stat(path.c_str(), &ancestor) == 0 &&
            ancestor.st_dev == boundary.st_dev && ancestor.st_ino == boundary.st_ino)
            return true;
        if (path == "/")
            return false;
        const auto separator = path.find_last_of('/');
        path.resize(separator == 0 ? 1 : separator);
    }
}

} // namespace

bool ja2n_prepare_aimnas_workspace(const char *output, const char *mapName)
{
    outputName = mapName;
    const std::string requested(output);
    const auto slash = requested.find_last_of('/');
    if (slash == std::string::npos || requested.substr(slash + 1) != outputName) {
        std::fprintf(stderr, "AIMNAS output must be a path ending in /%s\n", mapName);
        return false;
    }

    char parent[PATH_MAX], game[PATH_MAX];
    const std::string parentArg = slash == 0 ? "/" : requested.substr(0, slash);
    if (!realpath(parentArg.c_str(), parent) || !realpath(".", game)) {
        std::fprintf(stderr, "AIMNAS could not resolve the output directory or installed game directory\n");
        return false;
    }
    if (IsWithinDirectory(parent, game)) {
        std::fprintf(stderr, "AIMNAS output must be outside the installed game directory\n");
        return false;
    }

    outputPath = parent;
    outputDirectory = open(outputPath.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
    if (outputDirectory < 0 || !OutputIsAvailable(outputDirectory)) {
        std::fprintf(stderr, "AIMNAS output %s is unavailable: %s\n", output, std::strerror(errno));
        if (outputDirectory >= 0) close(outputDirectory);
        outputDirectory = -1;
        return false;
    }

    workspacePath = std::string(parent) + "/.ja2-aimnas-XXXXXX";
    if (!mkdtemp(&workspacePath[0])) {
        std::fprintf(stderr, "AIMNAS could not create a private workspace: %s\n", std::strerror(errno));
        workspacePath.clear();
        close(outputDirectory);
        outputDirectory = -1;
        return false;
    }
    if (std::atexit(CleanupWorkspace) != 0) {
        CleanupWorkspace();
        workspacePath.clear();
        outputDirectory = -1;
        return false;
    }
    return mkdir((workspacePath + "/MAPS").c_str(), 0700) == 0;
}

const char *ja2n_aimnas_recipe_workspace_root()
{
    return workspacePath.empty() ? nullptr : workspacePath.c_str();
}

bool ja2n_aimnas_recipe_output_in(const char *directory)
{
    return IsWithinDirectory(outputPath, directory);
}

bool ja2n_aimnas_recipe_publish(const char *file)
{
    const std::string source = workspacePath + "/" + file;
    const int fd = open(source.c_str(), O_RDONLY | O_CLOEXEC | O_NOFOLLOW);
    if (fd < 0)
        return false;
    const int synced = fsync(fd);
    close(fd);
    if (synced != 0)
        return false;

    if (!OutputIsAvailable(outputDirectory) ||
        linkat(AT_FDCWD, source.c_str(), outputDirectory, outputName.c_str(), 0) != 0) {
        std::fprintf(stderr, "AIMNAS output is unavailable: %s\n", std::strerror(errno));
        return false;
    }
    return true;
}

bool ja2n_prepare_aimnas_batch_workspace(const char *stagingDirectory)
{
    if (!stagingDirectory || !stagingDirectory[0]) {
        std::fprintf(stderr, "AIMNAS staging directory must not be empty\n");
        return false;
    }
    char parent[PATH_MAX], game[PATH_MAX];
    if (!realpath(stagingDirectory, parent) || !realpath(".", game)) {
        std::fprintf(stderr, "AIMNAS could not resolve the staging directory or installed game directory\n");
        return false;
    }
    if (IsWithinDirectory(parent, game)) {
        std::fprintf(stderr, "AIMNAS staging directory must be outside the installed game directory\n");
        return false;
    }

    outputPath = parent;
    batchStagingDir = open(outputPath.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
    if (batchStagingDir < 0) {
        std::fprintf(stderr, "AIMNAS staging directory %s is unavailable: %s\n", stagingDirectory, std::strerror(errno));
        return false;
    }

    workspacePath = std::string(parent) + "/.ja2-aimnas-XXXXXX";
    if (!mkdtemp(&workspacePath[0])) {
        std::fprintf(stderr, "AIMNAS could not create a private workspace: %s\n", std::strerror(errno));
        workspacePath.clear();
        close(batchStagingDir);
        batchStagingDir = -1;
        return false;
    }
    if (std::atexit(CleanupWorkspace) != 0) {
        CleanupWorkspace();
        workspacePath.clear();
        return false;
    }
    if (mkdir((workspacePath + "/MAPS").c_str(), 0700) != 0) {
        std::fprintf(stderr, "AIMNAS could not create the workspace map directory: %s\n", std::strerror(errno));
        return false;
    }

    batchMapsDir = EnsureSubdirAt(batchStagingDir, "Maps");
    if (batchMapsDir < 0) {
        std::fprintf(stderr, "AIMNAS could not prepare staging Maps directory: %s\n", std::strerror(errno));
        return false;
    }
    const int tableDataDir = EnsureSubdirAt(batchStagingDir, "TableData");
    if (tableDataDir < 0) {
        std::fprintf(stderr, "AIMNAS could not prepare staging TableData directory: %s\n", std::strerror(errno));
        return false;
    }
    const int tableDataMapDir = EnsureSubdirAt(tableDataDir, "Map");
    close(tableDataDir);
    if (tableDataMapDir < 0) {
        std::fprintf(stderr, "AIMNAS could not prepare staging TableData/Map directory: %s\n", std::strerror(errno));
        return false;
    }
    close(tableDataMapDir);
    return true;
}

bool ja2n_aimnas_batch_publish_map(const char *workspaceFile, const char *mapName)
{
    if (batchMapsDir < 0 || workspacePath.empty() || !workspaceFile || !workspaceFile[0] || !ValidateRelSegment(mapName))
        return false;
    std::vector<std::string> segments;
    if (!SplitRelativePath(workspaceFile, segments))
        return false;
    int dirFd = open(workspacePath.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (dirFd < 0)
        return false;
    for (std::size_t i = 0; i + 1 < segments.size(); ++i) {
        const int nextFd = openat(dirFd, segments[i].c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        close(dirFd);
        if (nextFd < 0)
            return false;
        dirFd = nextFd;
    }
    const int fd = openat(dirFd, segments.back().c_str(), O_RDONLY | O_CLOEXEC | O_NOFOLLOW);
    if (fd < 0)
    {
        close(dirFd);
        return false;
    }
    struct stat srcSt{};
    if (fstat(fd, &srcSt) != 0 || !S_ISREG(srcSt.st_mode) || fsync(fd) != 0) {
        close(fd);
        close(dirFd);
        return false;
    }

    struct stat st{};
    errno = 0;
    if (fstatat(batchMapsDir, mapName, &st, AT_SYMLINK_NOFOLLOW) == 0) {
        errno = EEXIST;
        std::fprintf(stderr, "AIMNAS batch output %s already exists\n", mapName);
        close(fd);
        close(dirFd);
        return false;
    }
    if (errno != ENOENT) {
        std::fprintf(stderr, "AIMNAS batch output %s is unavailable: %s\n", mapName, std::strerror(errno));
        close(fd);
        close(dirFd);
        return false;
    }
    if (linkat(dirFd, segments.back().c_str(), batchMapsDir, mapName, 0) != 0) {
        std::fprintf(stderr, "AIMNAS batch publish %s failed: %s\n", mapName, std::strerror(errno));
        close(fd);
        close(dirFd);
        return false;
    }
    struct stat dstSt{};
    if (fstatat(batchMapsDir, mapName, &dstSt, AT_SYMLINK_NOFOLLOW) != 0 || !S_ISREG(dstSt.st_mode) ||
        dstSt.st_dev != srcSt.st_dev || dstSt.st_ino != srcSt.st_ino) {
        unlinkat(batchMapsDir, mapName, 0);
        close(fd);
        close(dirFd);
        return false;
    }
    close(fd);
    if (unlinkat(dirFd, segments.back().c_str(), 0) != 0) {
        std::fprintf(stderr, "AIMNAS batch cleanup %s failed: %s\n", workspaceFile, std::strerror(errno));
        close(dirFd);
        return false;
    }
    close(dirFd);
    return true;
}

bool ja2n_aimnas_batch_write_file(const char *relativePath, const void *data, std::size_t size)
{
    if (batchStagingDir < 0 || (size > 0 && !data))
        return false;
    std::vector<std::string> segments;
    if (!SplitRelativePath(relativePath, segments))
        return false;

    int dirFd = dup(batchStagingDir);
    if (dirFd < 0)
        return false;
    for (std::size_t i = 0; i + 1 < segments.size(); ++i) {
        const int nextFd = EnsureSubdirAt(dirFd, segments[i].c_str());
        close(dirFd);
        if (nextFd < 0)
            return false;
        dirFd = nextFd;
    }

    const int fd = openat(dirFd, segments.back().c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC | O_NOFOLLOW, 0644);
    close(dirFd);
    if (fd < 0)
        return false;

    const auto *bytes = static_cast<const unsigned char *>(data);
    std::size_t remaining = size;
    while (remaining > 0) {
        const ssize_t written = write(fd, bytes, remaining);
        if (written < 0) {
            if (errno == EINTR)
                continue;
            close(fd);
            return false;
        }
        if (written == 0) {
            close(fd);
            return false;
        }
        bytes += written;
        remaining -= static_cast<std::size_t>(written);
    }

    const bool ok = fsync(fd) == 0;
    if (close(fd) != 0)
        return false;
    return ok;
}
#else
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <objbase.h>
#include <sddl.h>
#include <shellapi.h>
#include <algorithm>
#include <cwchar>

namespace {
std::wstring outputName;
std::wstring workspacePath;
std::wstring outputPath;
std::wstring batchStagingPath;
std::string workspaceUtf8;

std::wstring Wide(const char *text)
{
    const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, nullptr, 0);
    if (!count)
        return {};
    std::wstring result(count, L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, &result[0], count))
        return {};
    result.pop_back();
    std::replace(result.begin(), result.end(), L'/', L'\\');
    return result;
}

std::string Utf8(const std::wstring &text)
{
    const int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (!count)
        return {};
    std::string result(count, '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.c_str(), -1, &result[0], count, nullptr, nullptr))
        return {};
    result.pop_back();
    return result;
}

std::wstring Join(const std::wstring &parent, const std::wstring &child)
{
    return parent.back() == L'\\' ? parent + child : parent + L'\\' + child;
}

std::wstring RealDirectory(const wchar_t *path, bool rejectReparse = false)
{
    const HANDLE directory = CreateFileW(path, FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS |
            (rejectReparse ? FILE_FLAG_OPEN_REPARSE_POINT : 0), nullptr);
    if (directory == INVALID_HANDLE_VALUE)
        return {};

    BY_HANDLE_FILE_INFORMATION info{};
    DWORD count = 0;
    std::wstring result(32768, L'\0');
    if (GetFileInformationByHandle(directory, &info) && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
        (!rejectReparse || !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)))
        count = GetFinalPathNameByHandleW(directory, &result[0], static_cast<DWORD>(result.size()), FILE_NAME_NORMALIZED);
    CloseHandle(directory);
    if (!count || count >= result.size())
        return {};
    result.resize(count);
    return result;
}

bool Within(const std::wstring &path, const std::wstring &root)
{
    return !root.empty() && path.size() >= root.size() &&
        CompareStringOrdinal(path.data(), static_cast<int>(root.size()), root.data(),
            static_cast<int>(root.size()), TRUE) == CSTR_EQUAL &&
        (path.size() == root.size() || root.back() == L'\\' || path[root.size()] == L'\\');
}

bool OutputIsAvailable()
{
    WIN32_FIND_DATAW entry{};
    const HANDLE scan = FindFirstFileW(Join(outputPath, L"*").c_str(), &entry);
    if (scan == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND;

    do {
        if (CompareStringOrdinal(entry.cFileName, -1, outputName.c_str(), -1, TRUE) == CSTR_EQUAL) {
            FindClose(scan);
            SetLastError(ERROR_ALREADY_EXISTS);
            return false;
        }
    } while (FindNextFileW(scan, &entry));

    const DWORD error = GetLastError();
    FindClose(scan);
    SetLastError(error);
    return error == ERROR_NO_MORE_FILES;
}

void RemoveWorkspace(const std::wstring &path)
{
    WIN32_FIND_DATAW entry{};
    const HANDLE scan = FindFirstFileW(Join(path, L"*").c_str(), &entry);
    if (scan != INVALID_HANDLE_VALUE) {
        do {
            if (std::wcscmp(entry.cFileName, L".") == 0 || std::wcscmp(entry.cFileName, L"..") == 0)
                continue;
            const auto child = Join(path, entry.cFileName);
            if (!(entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                DeleteFileW(child.c_str());
            else if (entry.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                RemoveDirectoryW(child.c_str());
            else
                RemoveWorkspace(child);
        } while (FindNextFileW(scan, &entry));
        FindClose(scan);
    }
    RemoveDirectoryW(path.c_str());
}

void CleanupWorkspace()
{
    if (!workspacePath.empty())
        RemoveWorkspace(workspacePath);
}

std::wstring CommandOutput()
{
    int argc = 0;
    auto **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv)
        return {};
    const std::wstring output = argc == 3 ? argv[2] : L"";
    LocalFree(argv);
    return output;
}

bool CreateWorkspace()
{
    GUID guid{};
    wchar_t suffix[40]{};
    if (FAILED(CoCreateGuid(&guid)) || !StringFromGUID2(guid, suffix, 40))
        return false;

    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            L"D:P(A;OICI;FA;;;OW)(A;OICI;FA;;;SY)", SDDL_REVISION_1, &descriptor, nullptr))
        return false;
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), descriptor, FALSE};
    const auto candidate = Join(outputPath, std::wstring(L".ja2-aimnas-") + suffix);
    const bool created = CreateDirectoryW(candidate.c_str(), &security) != 0;
    const DWORD error = GetLastError();
    LocalFree(descriptor);
    if (!created) {
        SetLastError(error);
        return false;
    }
    workspacePath = candidate;
    return true;
}

bool ValidateWinSegment(const std::wstring &seg)
{
    return !seg.empty() && seg != L"." && seg != L".." &&
        seg.find(L':') == std::wstring::npos &&
        seg.find(L'/') == std::wstring::npos && seg.find(L'\\') == std::wstring::npos;
}

bool SplitRelWinSegments(const char *relPath, std::vector<std::wstring> &segments)
{
    if (!relPath || !relPath[0] || relPath[0] == '/' || relPath[0] == '\\')
        return false;

    const char *start = relPath;
    for (const char *p = relPath;; ++p) {
        if (*p == '\\')
            return false;
        if (*p == '/' || *p == '\0') {
            const std::string utf8Seg(start, static_cast<std::size_t>(p - start));
            const auto wideSeg = Wide(utf8Seg.c_str());
            if (!ValidateWinSegment(wideSeg))
                return false;
            segments.push_back(wideSeg);
            if (*p == '\0')
                break;
            start = p + 1;
        }
    }
    return !segments.empty();
}

std::wstring JoinRelWinPath(const std::wstring &base, const char *relPath)
{
    std::vector<std::wstring> segments;
    if (base.empty() || !SplitRelWinSegments(relPath, segments))
        return {};
    std::wstring path = base;
    for (const auto &seg : segments)
        path = Join(path, seg);
    return path;
}

bool IsWinStagingDirectory(const std::wstring &path, bool allowRoot = false)
{
    const auto resolved = RealDirectory(path.c_str(), true);
    if (!resolved.empty() && Within(resolved, batchStagingPath) &&
        (allowRoot || resolved.size() > batchStagingPath.size()))
        return true;
    SetLastError(ERROR_ACCESS_DENIED);
    return false;
}

struct HandleGuard {
    HANDLE value = INVALID_HANDLE_VALUE;
    ~HandleGuard() { if (value != INVALID_HANDLE_VALUE) CloseHandle(value); }
    HandleGuard() = default;
    explicit HandleGuard(HANDLE handle) : value(handle) {}
    HandleGuard(const HandleGuard &) = delete;
    HandleGuard &operator=(const HandleGuard &) = delete;
    HandleGuard(HandleGuard &&other) noexcept : value(other.value) { other.value = INVALID_HANDLE_VALUE; }
    HandleGuard &operator=(HandleGuard &&other) noexcept {
        if (this != &other) {
            if (value != INVALID_HANDLE_VALUE) CloseHandle(value);
            value = other.value;
            other.value = INVALID_HANDLE_VALUE;
        }
        return *this;
    }
};

HANDLE PinWinDirectoryWithin(const std::wstring &path, const std::wstring &root, bool allowRoot)
{
    const HANDLE directory = CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (directory == INVALID_HANDLE_VALUE)
        return INVALID_HANDLE_VALUE;
    BY_HANDLE_FILE_INFORMATION info{};
    std::wstring resolved(32768, L'\0');
    const DWORD count = GetFileInformationByHandle(directory, &info) &&
        (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
        !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ?
        GetFinalPathNameByHandleW(directory, &resolved[0], static_cast<DWORD>(resolved.size()), FILE_NAME_NORMALIZED) : 0;
    if (!count || count >= resolved.size()) {
        CloseHandle(directory);
        return INVALID_HANDLE_VALUE;
    }
    resolved.resize(count);
    if (!Within(resolved, root) || (!allowRoot && resolved.size() == root.size())) {
        CloseHandle(directory);
        SetLastError(ERROR_ACCESS_DENIED);
        return INVALID_HANDLE_VALUE;
    }
    return directory;
}

HANDLE PinWinStagingDirectory(const std::wstring &path, bool allowRoot = false)
{
    return PinWinDirectoryWithin(path, batchStagingPath, allowRoot);
}

bool EnsureWinSubdir(const std::wstring &path)
{
    const auto slash = path.find_last_of(L'\\');
    if (slash == std::wstring::npos || !IsWinStagingDirectory(path.substr(0, slash), true))
        return false;
    HandleGuard parentPin(PinWinStagingDirectory(path.substr(0, slash), true));
    if (parentPin.value == INVALID_HANDLE_VALUE)
        return false;
    if (!CreateDirectoryW(path.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        return false;
    return IsWinStagingDirectory(path);
}
} // namespace

bool ja2n_prepare_aimnas_workspace(const char *, const char *mapName)
{
    outputName = Wide(mapName);
    const auto requested = CommandOutput();
    const auto slash = requested.find_last_of(L"/\\");
    if (slash == std::wstring::npos || requested.substr(slash + 1) != outputName) {
        std::fprintf(stderr, "AIMNAS output must be a path ending in /%s\n", mapName);
        return false;
    }

    outputPath = RealDirectory(requested.substr(0, slash + 1).c_str());
    const auto game = RealDirectory(L".");
    if (outputPath.empty() || game.empty()) {
        std::fprintf(stderr, "AIMNAS could not resolve the output directory or installed game directory\n");
        return false;
    }
    if (Within(outputPath, game)) {
        std::fprintf(stderr, "AIMNAS output must be outside the installed game directory\n");
        return false;
    }
    if (!OutputIsAvailable()) {
        std::fprintf(stderr, "AIMNAS output is unavailable (Windows error %lu)\n", GetLastError());
        return false;
    }
    if (!CreateWorkspace()) {
        std::fprintf(stderr, "AIMNAS could not create a private workspace (Windows error %lu)\n", GetLastError());
        return false;
    }

    if (std::atexit(CleanupWorkspace) != 0) {
        CleanupWorkspace();
        workspacePath.clear();
        return false;
    }
    if (!CreateDirectoryW(Join(workspacePath, L"MAPS").c_str(), nullptr)) {
        std::fprintf(stderr, "AIMNAS could not create the workspace map directory (Windows error %lu)\n", GetLastError());
        return false;
    }

    // Use ordinary UNC/DOS spelling for VFS while retaining the extended path for host I/O.
    if (workspacePath.compare(0, 8, L"\\\\?\\UNC\\") == 0)
        workspaceUtf8 = Utf8(L"\\\\" + workspacePath.substr(8));
    else
        workspaceUtf8 = Utf8(workspacePath.compare(0, 4, L"\\\\?\\") == 0 ?
            workspacePath.substr(4) : workspacePath);
    return !workspaceUtf8.empty();
}

const char *ja2n_aimnas_recipe_workspace_root()
{
    return workspaceUtf8.empty() ? nullptr : workspaceUtf8.c_str();
}

bool ja2n_aimnas_recipe_output_in(const char *directory)
{
    const auto nativePath = Wide(directory);
    return !nativePath.empty() && Within(outputPath, RealDirectory(nativePath.c_str()));
}

bool ja2n_aimnas_recipe_publish(const char *file)
{
    const auto source = JoinRelWinPath(workspacePath, file);
    if (source.empty())
        return false;
    const auto destination = Join(outputPath, outputName);
    // The workspace is under the destination directory. Omit replacement and
    // cross-volume copying so a concurrent destination is never overwritten.
    if (!OutputIsAvailable() || !MoveFileExW(source.c_str(), destination.c_str(), MOVEFILE_WRITE_THROUGH)) {
        std::fprintf(stderr, "AIMNAS output is unavailable (Windows error %lu)\n", GetLastError());
        return false;
    }
    return true;
}

bool ja2n_prepare_aimnas_batch_workspace(const char *stagingDirectory)
{
    if (!stagingDirectory || !stagingDirectory[0]) {
        std::fprintf(stderr, "AIMNAS staging directory must not be empty\n");
        return false;
    }
    const auto requested = CommandOutput();
    if (requested.empty()) {
        std::fprintf(stderr, "AIMNAS could not read the staging directory argument\n");
        return false;
    }
    outputPath = RealDirectory(requested.c_str());
    const auto game = RealDirectory(L".");
    if (outputPath.empty() || game.empty()) {
        std::fprintf(stderr, "AIMNAS could not resolve the staging directory or installed game directory\n");
        return false;
    }
    if (Within(outputPath, game)) {
        std::fprintf(stderr, "AIMNAS staging directory must be outside the installed game directory\n");
        return false;
    }
    batchStagingPath = outputPath;
    if (!CreateWorkspace()) {
        std::fprintf(stderr, "AIMNAS could not create a private workspace (Windows error %lu)\n", GetLastError());
        return false;
    }
    if (std::atexit(CleanupWorkspace) != 0) {
        CleanupWorkspace();
        workspacePath.clear();
        return false;
    }
    if (!CreateDirectoryW(Join(workspacePath, L"MAPS").c_str(), nullptr)) {
        std::fprintf(stderr, "AIMNAS could not create the workspace map directory (Windows error %lu)\n", GetLastError());
        return false;
    }
    if (!EnsureWinSubdir(Join(batchStagingPath, L"Maps")) ||
        !EnsureWinSubdir(Join(batchStagingPath, L"TableData")) ||
        !EnsureWinSubdir(Join(Join(batchStagingPath, L"TableData"), L"Map"))) {
        std::fprintf(stderr, "AIMNAS could not prepare staging subdirectories (Windows error %lu)\n", GetLastError());
        return false;
    }
    if (workspacePath.compare(0, 8, L"\\\\?\\UNC\\") == 0)
        workspaceUtf8 = Utf8(L"\\\\" + workspacePath.substr(8));
    else
        workspaceUtf8 = Utf8(workspacePath.compare(0, 4, L"\\\\?\\") == 0 ?
            workspacePath.substr(4) : workspacePath);
    return !workspaceUtf8.empty();
}

bool ja2n_aimnas_batch_publish_map(const char *workspace_file, const char *map_name)
{
    if (batchStagingPath.empty() || workspacePath.empty() || !workspace_file || !workspace_file[0] || !map_name || !map_name[0])
        return false;
    const auto wideName = Wide(map_name);
    if (!ValidateWinSegment(wideName))
        return false;
    const auto source = JoinRelWinPath(workspacePath, workspace_file);
    if (source.empty())
        return false;
    std::vector<std::wstring> sourceSegments;
    if (!SplitRelWinSegments(workspace_file, sourceSegments))
        return false;
    std::wstring sourceDir = workspacePath;
    HandleGuard workspacePin(PinWinDirectoryWithin(sourceDir, workspacePath, true));
    if (workspacePin.value == INVALID_HANDLE_VALUE)
        return false;
    std::vector<HandleGuard> sourceParentPins;
    sourceParentPins.reserve(sourceSegments.size() - 1);
    for (std::size_t i = 0; i + 1 < sourceSegments.size(); ++i) {
        sourceDir = Join(sourceDir, sourceSegments[i]);
        sourceParentPins.emplace_back(PinWinDirectoryWithin(sourceDir, workspacePath, false));
        if (sourceParentPins.back().value == INVALID_HANDLE_VALUE)
            return false;
    }
    const HANDLE sourceHandle = CreateFileW(source.c_str(), FILE_READ_ATTRIBUTES | DELETE, 0,
        nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    HandleGuard sourcePin(sourceHandle);
    BY_HANDLE_FILE_INFORMATION sourceInfo{};
    std::wstring sourceResolved(32768, L'\0');
    const DWORD sourceCount = sourceHandle != INVALID_HANDLE_VALUE && GetFileInformationByHandle(sourceHandle, &sourceInfo) &&
        !(sourceInfo.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) ?
        GetFinalPathNameByHandleW(sourceHandle, &sourceResolved[0], static_cast<DWORD>(sourceResolved.size()), FILE_NAME_NORMALIZED) : 0;
    if (!sourceCount || sourceCount >= sourceResolved.size())
        return false;
    sourceResolved.resize(sourceCount);
    if (!Within(sourceResolved, workspacePath)) {
        SetLastError(ERROR_ACCESS_DENIED);
        return false;
    }
    const auto parent = Join(batchStagingPath, L"Maps");
    HandleGuard parentPin(PinWinStagingDirectory(parent));
    if (parentPin.value == INVALID_HANDLE_VALUE)
        return false;
    const auto destination = Join(parent, wideName);
    std::vector<BYTE> renameBuf(sizeof(FILE_RENAME_INFO) + destination.size() * sizeof(wchar_t), 0);
    auto *info = reinterpret_cast<FILE_RENAME_INFO *>(renameBuf.data());
    info->ReplaceIfExists = FALSE;
    info->RootDirectory = nullptr;
    info->FileNameLength = static_cast<DWORD>(destination.size() * sizeof(wchar_t));
    std::memcpy(info->FileName, destination.c_str(), info->FileNameLength + sizeof(wchar_t));
    if (!SetFileInformationByHandle(sourceHandle, FileRenameInfo, info, static_cast<DWORD>(renameBuf.size()))) {
        std::fprintf(stderr, "AIMNAS batch output is unavailable (Windows error %lu)\n", GetLastError());
        return false;
    }
    return true;
}

bool ja2n_aimnas_batch_write_file(const char *relative_path, const void *data, std::size_t size)
{
    if (batchStagingPath.empty() || (size > 0 && !data))
        return false;

    std::vector<std::wstring> segments;
    if (!SplitRelWinSegments(relative_path, segments))
        return false;

    std::wstring dir = batchStagingPath;
    for (std::size_t i = 0; i + 1 < segments.size(); ++i) {
        dir = Join(dir, segments[i]);
        if (!EnsureWinSubdir(dir))
            return false;
    }

    HandleGuard directoryPin(PinWinStagingDirectory(dir, true));
    if (directoryPin.value == INVALID_HANDLE_VALUE)
        return false;
    const auto dest = Join(dir, segments.back());
    const HANDLE file = CreateFileW(dest.c_str(), GENERIC_WRITE, 0, nullptr,
        CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;

    const auto *bytes = static_cast<const BYTE *>(data);
    std::size_t remaining = size;
    while (remaining > 0) {
        const DWORD chunk = remaining > 0x7fffffffu ? 0x7fffffffu : static_cast<DWORD>(remaining);
        DWORD written = 0;
        if (!WriteFile(file, bytes, chunk, &written, nullptr) || written == 0) {
            CloseHandle(file);
            return false;
        }
        bytes += written;
        remaining -= written;
    }
    const bool flushed = FlushFileBuffers(file) != 0;
    CloseHandle(file);
    return flushed;
}
#endif
