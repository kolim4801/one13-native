#ifndef JA2_HUD_TERRAIN_VFS_H
#define JA2_HUD_TERRAIN_VFS_H

#include "hud_terrain.h"

/* The caller owns the returned rules. A missing manifest is a normal result. */
Ja2HudTerrainRules *ja2_hud_terrain_rules_from_vfs();

#endif
