// path_ci.cpp - case-insensitive path resolution (D-022). The Windows game data mixes spellings
// ("Data/BigItems.slf" in configs, "Data/Bigitems.slf" on disk), so every OS-level open goes through here.
#include "path_ci.h"

#include <cerrno>
#include <dirent.h>
#include <cctype>
#include <cstdlib>
#include <sys/stat.h>

#include <mutex>
#include <unordered_map>

namespace {
std::mutex g_m;
struct DirectoryCache {
  struct stat stamp;
  std::unordered_map<std::string, std::string> lower_to_exact;
};
struct DirKey {
  decltype(((struct stat *)nullptr)->st_dev) dev;
  decltype(((struct stat *)nullptr)->st_ino) ino;
#ifdef _WIN32
  std::string path;
#endif
  bool operator==(const DirKey &other) const {
#ifdef _WIN32
    if (!ino || !other.ino) return !ino && !other.ino && path == other.path;
#endif
    return dev == other.dev && ino == other.ino;
  }
};
struct DirKeyHash {
  size_t operator()(const DirKey &key) const {
#ifdef _WIN32
    if (!key.ino) return std::hash<std::string>{}(key.path);
#endif
    return std::hash<decltype(key.dev)>{}(key.dev) ^ (std::hash<decltype(key.ino)>{}(key.ino) << 1);
  }
};
std::unordered_map<DirKey, DirectoryCache, DirKeyHash> g_dirs;

#ifdef _WIN32
std::string lower_key(const std::string &name);
bool has_win_drive(const std::string &d) {
  return d.size() >= 2 && std::isalpha(static_cast<unsigned char>(d[0])) && d[1] == ':';
}
bool is_win_drive_root(const std::string &d) {
  return d.size() == 3 && has_win_drive(d) && d[2] == '/';
}
#endif
DirKey dir_key(const struct stat &st, const char *path) {
#ifdef _WIN32
  DirKey key{st.st_dev, st.st_ino, {}};
  if (!st.st_ino) {
    char *full = _fullpath(nullptr, path, 0);
    std::string normalized = full ? full : path;
    free(full);
    for (char &c : normalized) if (c == '\\') c = '/';
    while (normalized.size() > 1 && normalized.back() == '/' &&
           !is_win_drive_root(normalized)) normalized.pop_back();
    key.path = lower_key(normalized);
  }
  return key;
#else
  (void)path;
  return DirKey{st.st_dev, st.st_ino};
#endif
}

#ifdef _WIN32
bool exists(const std::string &p) { struct stat st; return stat(p.c_str(), &st) == 0; }
#else
bool exists(const std::string &p) { struct stat st; return lstat(p.c_str(), &st) == 0; }
#endif

std::string lower_key(const std::string &name) {
  std::string key = name;
  for (char &c : key) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
  return key;
}

bool same_stamp(const struct stat &a, const struct stat &b) {
#if defined(_WIN32)
  return a.st_dev == b.st_dev && ((!a.st_ino && !b.st_ino) || a.st_ino == b.st_ino) &&
         a.st_mtime == b.st_mtime && a.st_ctime == b.st_ctime;
#elif defined(__APPLE__)
  return a.st_dev == b.st_dev && a.st_ino == b.st_ino &&
         a.st_mtimespec.tv_sec == b.st_mtimespec.tv_sec && a.st_mtimespec.tv_nsec == b.st_mtimespec.tv_nsec &&
         a.st_ctimespec.tv_sec == b.st_ctimespec.tv_sec && a.st_ctimespec.tv_nsec == b.st_ctimespec.tv_nsec;
#else
  return a.st_dev == b.st_dev && a.st_ino == b.st_ino &&
         a.st_mtim.tv_sec == b.st_mtim.tv_sec && a.st_mtim.tv_nsec == b.st_mtim.tv_nsec &&
         a.st_ctim.tv_sec == b.st_ctim.tv_sec && a.st_ctim.tv_nsec == b.st_ctim.tv_nsec;
#endif
}

bool resolve_entry(const std::string &dir, const std::string &base,
                   const std::string &comp, std::string &cand) {
  const char *path = dir.empty() ? "." : dir.c_str();
  const std::string key = lower_key(comp);
  struct stat before;
  if (stat(path, &before) != 0) { g_dirs.clear(); return false; }
  const DirKey directory = dir_key(before, path);
  auto cached = g_dirs.find(directory);
  if (cached != g_dirs.end() && same_stamp(cached->second.stamp, before)) {
    auto entry = cached->second.lower_to_exact.find(key);
    if (entry == cached->second.lower_to_exact.end()) return false;
    std::string match = base + entry->second;
    if (exists(match)) { cand = std::move(match); return true; }
  }
  g_dirs.erase(directory);
  DIR *d = opendir(path);
  if (!d) return false;
  DirectoryCache fresh;
  fresh.stamp = before;
  for (;;) {
    errno = 0;
    dirent *entry = readdir(d);
    if (!entry) break;
    fresh.lower_to_exact.emplace(lower_key(entry->d_name), entry->d_name);
  }
  const bool complete = errno == 0;
  const bool closed = closedir(d) == 0;
  auto entry = fresh.lower_to_exact.find(key);
  bool found = false;
  if (entry != fresh.lower_to_exact.end()) {
    std::string match = base + entry->second;
    if (exists(match)) { cand = std::move(match); found = true; }
  }
  struct stat after;
  if (complete && closed && stat(path, &after) == 0 && same_stamp(before, after))
    g_dirs.emplace(directory, std::move(fresh));
  return found;
}
} // namespace

std::string ja2_ci_path(const std::string &in) {
  std::string normalized;
  if (in.find('\\') != std::string::npos) {
    normalized = in;
    for (char &c : normalized) if (c == '\\') c = '/';
  }
  const std::string &path = normalized.empty() ? in : normalized;
  if (path.empty() || exists(path)) return path;

  std::lock_guard<std::mutex> l(g_m);
  std::string out;            // resolved prefix ("" = current directory)
  size_t pos = 0;
  if (path[0] == '/') { out = "/"; pos = 1; }
  bool resolving = true;
  while (pos <= path.size()) {
    size_t sl = path.find('/', pos);
    if (sl == std::string::npos) sl = path.size();
    std::string comp = path.substr(pos, sl - pos);
    pos = sl + 1;
    if (comp.empty()) continue;
    std::string base = out.empty() ? "" : (out.back() == '/' ? out : out + "/");
    std::string cand = base + comp;
    if (resolving && comp != "." && comp != ".." && !exists(cand)) {
      if (!resolve_entry(out, base, comp, cand))
        resolving = false; // the rest does not exist yet; keep the caller's spelling
    }
    out = cand;
  }
  if (!path.empty() && path.back() == '/' && (out.empty() || out.back() != '/')) out += '/';
  return out;
}

void ja2_ci_path_invalidate(const std::string &dir) {
  std::lock_guard<std::mutex> l(g_m);
  if (dir.empty()) { g_dirs.clear(); return; }
  std::string d = dir;
  for (char &c : d) if (c == '\\') c = '/';
#ifdef _WIN32
  while (d.size() > 1 && d.back() == '/' && !is_win_drive_root(d)) d.pop_back();
#else
  while (d.size() > 1 && d.back() == '/') d.pop_back();
#endif
  struct stat st;
  if (stat(d.c_str(), &st) != 0) { g_dirs.clear(); return; }
  g_dirs.erase(dir_key(st, d.c_str()));
}

void ja2_ci_path_invalidate_parent(const std::string &path) {
  std::string d = path;
  for (char &c : d) if (c == '\\') c = '/';
  size_t end = d.find_last_not_of('/');
  if (end == std::string::npos) { ja2_ci_path_invalidate("/"); return; }
#ifdef _WIN32
  if (end == 1 && has_win_drive(d) && d.size() > 2) {
    ja2_ci_path_invalidate(d.substr(0, 2) + "/"); return;
  }
  if (has_win_drive(d) && (d.size() == 2 || d[2] != '/')) {
    ja2_ci_path_invalidate(""); return;
  }
#endif
  size_t slash = d.find_last_of('/', end);
#ifdef _WIN32
  ja2_ci_path_invalidate(slash == std::string::npos ? "." :
                         slash == 0 ? "/" : (slash == 2 && has_win_drive(d) ? d.substr(0, 3) : d.substr(0, slash)));
#else
  ja2_ci_path_invalidate(slash == std::string::npos ? "." : slash == 0 ? "/" : d.substr(0, slash));
#endif
}
