// path_ci.h - case-insensitive path resolution for game data on case-sensitive file systems (D-022).
#pragma once
#include <string>

// Returns `path` with '\' turned into '/' and every existing component replaced by the on-disk
// spelling that matches it case-insensitively. Components that do not exist (yet) are kept as given,
// so the result is also usable for creating new files. Exact matches always win.
std::string ja2_ci_path(const std::string &path);
// Drops cached directory listings (call after creating or renaming files or directories).
void ja2_ci_path_invalidate(const std::string &dir);
