// path_ci.cpp - case-insensitive path resolution (D-022). The Windows game data mixes spellings
// ("Data/BigItems.slf" in configs, "Data/Bigitems.slf" on disk), so every OS-level open goes through here.
#include "path_ci.h"

#include <cerrno>
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>

#include <mutex>
#include <unordered_map>
#include <vector>

namespace {
std::mutex g_m;
std::unordered_map<std::string, std::vector<std::string>> g_dirs; // dir -> entries

#ifdef _WIN32
bool exists(const std::string &p) { struct stat st; return stat(p.c_str(), &st) == 0; }
#else
bool exists(const std::string &p) { struct stat st; return lstat(p.c_str(), &st) == 0; }
#endif

bool find_entry(const std::vector<std::string> &names, const std::string &base,
                const std::string &comp, std::string &cand) {
  for (const auto &name : names) {
    if (strcasecmp(name.c_str(), comp.c_str()) != 0) continue;
    std::string match = base + name;
    if (!exists(match)) return false;
    cand = std::move(match);
    return true;
  }
  return false;
}

bool resolve_entry(const std::string &dir, const std::string &base,
                   const std::string &comp, std::string &cand) {
  auto cached = g_dirs.find(dir);
  if (cached != g_dirs.end()) {
    if (find_entry(cached->second, base, comp, cand)) return true;
    g_dirs.erase(cached);
  }
  DIR *d = opendir(dir.empty() ? "." : dir.c_str());
  if (!d) return false;
  std::vector<std::string> names;
  for (;;) {
    errno = 0;
    dirent *entry = readdir(d);
    if (!entry) break;
    names.emplace_back(entry->d_name);
  }
  const bool complete = errno == 0;
  const bool closed = closedir(d) == 0;
  const bool found = find_entry(names, base, comp, cand);
  if (complete && closed) g_dirs.emplace(dir, std::move(names));
  return found;
}
} // namespace

std::string ja2_ci_path(const std::string &in) {
  std::string path = in;
  for (char &c : path) if (c == '\\') c = '/';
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
  while (d.size() > 1 && d.back() == '/') d.pop_back();
  g_dirs.erase(d);
}
