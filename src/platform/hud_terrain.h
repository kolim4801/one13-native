#ifndef JA2_HUD_TERRAIN_H
#define JA2_HUD_TERRAIN_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    JA2_HUD_TILESETS_JA2,
    JA2_HUD_TILESETS_UB
} Ja2HudTilesetSpace;

typedef enum {
    JA2_HUD_EXPOSURE_UNKNOWN,
    JA2_HUD_EXPOSURE_SURFACE,
    JA2_HUD_EXPOSURE_SHELTERED,
    JA2_HUD_EXPOSURE_CAVE
} Ja2HudExposure;

typedef enum {
    JA2_HUD_WEATHER_UNKNOWN,
    JA2_HUD_WEATHER_CLEAR,
    JA2_HUD_WEATHER_RAIN,
    JA2_HUD_WEATHER_THUNDER
} Ja2HudWeather;

typedef enum {
    JA2_HUD_LIGHT_UNKNOWN,
    JA2_HUD_LIGHT_OUTDOOR,
    JA2_HUD_LIGHT_MAP
} Ja2HudLight;

typedef enum {
    JA2_HUD_THEME_NEUTRAL,
    JA2_HUD_THEME_TERRAIN,
    JA2_HUD_THEME_BUILTIN_TILESET,
    JA2_HUD_THEME_CAMPAIGN_TILESET,
    JA2_HUD_THEME_MAP,
    JA2_HUD_THEME_COMMAND_POST
} Ja2HudThemeSource;

typedef enum {
    JA2_HUD_POST_HQ,
    JA2_HUD_POST_TENT,
    JA2_HUD_POST_TOWN,
    JA2_HUD_POST_CAVE,
    JA2_HUD_POST_BUNKER,
    JA2_HUD_POST_HELICOPTER,
    JA2_HUD_POST_PARACHUTE,
    JA2_HUD_POST_PLANE,
    JA2_HUD_POST_HELICOPTER_CRASH,
    JA2_HUD_POST_GROUND,
    JA2_HUD_POST_COUNT
} Ja2HudCommandPost;

typedef struct {
    Ja2HudCommandPost post;
    int x, y, depth;
    bool insertion;
} Ja2HudPostLocation;

typedef struct {
    const char *campaign;
    const char *map_file;   /* Effective basename, including the variant. NULL if unknown. */
    Ja2HudTilesetSpace tileset_space;
    int x, y, depth;
    int tileset;           /* -1 if unknown */
    int terrain;           /* Campaign Types.h traversability value, or -1. */
    bool accessible;
    Ja2HudExposure exposure;
    int outdoor_light;     /* Engine daylight level before rain, or -1. */
    int map_light;         /* Ambient level of the sheltered map, or -1. */
    Ja2HudWeather weather;
    bool stock_ub_snow;    /* The loaded UB tileset retains its stock snow name. */
} Ja2HudTerrainContext;

typedef struct {
    const char *style;     /* NULL means use the loaded HUD's material. */
    const char *landscape;
    const char *landmark;  /* NULL when there is no secondary motif. */
    Ja2HudThemeSource source;
    Ja2HudExposure exposure;
    Ja2HudLight light;
    unsigned night_mix;   /* 0 is day; 255 is night. Meaningful when light is known. */
    Ja2HudWeather weather;
} Ja2HudTerrainTheme;

typedef struct Ja2HudTerrainRules Ja2HudTerrainRules;
enum { JA2_HUD_MAP_NAME_MAX = 48, JA2_HUD_RULES_MAX_BYTES = 1024 * 1024 };

/* Parse a complete manifest, returning NULL and the failing line (0 for other errors). */
Ja2HudTerrainRules *ja2_hud_terrain_parse_rules(const char *text, size_t size, size_t *bad_line);
void ja2_hud_terrain_free_rules(Ja2HudTerrainRules *rules);
/* Returned tokens belong to rules (if used), or have static lifetime. No file I/O. */
Ja2HudTerrainTheme ja2_hud_terrain_resolve(const Ja2HudTerrainRules *rules, const Ja2HudTerrainContext *context);
Ja2HudTerrainTheme ja2_hud_terrain_command_post(const Ja2HudTerrainRules *rules, const char *campaign,
    const Ja2HudPostLocation *location, int ambient_light, Ja2HudWeather weather);

/* Shared by the VFS inventory and engine adapter. */
bool ja2_hud_terrain_map_name(const char *name, char key[JA2_HUD_MAP_NAME_MAX],
                              int *x, int *y, int *depth);
typedef struct {
    int tileset, rows, columns;
    bool saved_ambient;
} Ja2HudMapHeader;
bool ja2_hud_terrain_map_header(const unsigned char *data, size_t size, size_t file_size,
                                Ja2HudMapHeader *header);

/* Call after VFS startup or whenever a different campaign VFS is mounted. */
void ja2_hud_terrain_load_rules(void);
/* In strategy, pass the selected sector. In tactics, the coordinates are taken from the loaded world. */
Ja2HudTerrainTheme ja2_hud_terrain_current(bool strategic, int x, int y, int depth);
Ja2HudTerrainTheme ja2_hud_terrain_current_post(const Ja2HudPostLocation *location);

#ifdef __cplusplus
}
#endif

#endif
