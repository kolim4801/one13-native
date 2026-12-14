// Modified 2026-12-13 by the JA2 Native Port contributors: declare the native AIMNAS editor recipes.
#pragma once

enum class AimnasRecipeSector { H13, H14, H15, I14, I14B1 };

bool ja2n_aimnas_recipe_requested();
bool ja2n_prepare_aimnas_recipe(AimnasRecipeSector sector, const char *output);
bool ja2n_prepare_aimnas_batch(const char *stagingDirectory);
bool ja2n_mount_aimnas_recipe_workspace();
void ja2n_run_aimnas_recipe();
int ja2n_aimnas_recipe_exit_status();
