// Modified 2026-12-13 by the JA2 Native Port contributors: native output workspace interface for the explicit editor command.
#pragma once

#include <cstddef>

// Paths supplied to the engine VFS are UTF-8. The Windows host obtains the
// destination from the native wide command line before preparing the workspace.
bool ja2n_prepare_aimnas_workspace(const char *output, const char *mapName);
bool ja2n_prepare_aimnas_batch_workspace(const char *stagingDirectory);
const char *ja2n_aimnas_recipe_workspace_root();
bool ja2n_aimnas_recipe_output_in(const char *mounted_directory);
bool ja2n_aimnas_recipe_publish(const char *workspace_file);
bool ja2n_aimnas_batch_publish_map(const char *workspace_file, const char *map_name);
bool ja2n_aimnas_batch_write_file(const char *relative_path, const void *data, std::size_t size);
