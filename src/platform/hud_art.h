#ifndef JA2_HUD_ART_H
#define JA2_HUD_ART_H

#include "hud_terrain.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ja2HudArtPack Ja2HudArtPack;
typedef enum { JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LANDMARK } Ja2HudArtRole;
typedef enum { JA2_HUD_ART_LEFT, JA2_HUD_ART_RIGHT } Ja2HudArtSide;

typedef struct {
    uint16_t *pixels;
    size_t stride;      /* Pixels per row, including any pitch padding. */
    unsigned width, height;
} Ja2HudArtSurface;

typedef struct {
    int x, y, width, height;
} Ja2HudArtRect;

enum {
    JA2_HUD_ART_MAX_DIMENSION = 512,
    JA2_HUD_ART_STI_HEADER = 64,
    JA2_HUD_ART_MAX_STI_BYTES = JA2_HUD_ART_STI_HEADER + 2 * JA2_HUD_ART_MAX_DIMENSION * JA2_HUD_ART_MAX_DIMENSION
};

Ja2HudArtPack *ja2_hud_art_create(void);
void ja2_hud_art_free(Ja2HudArtPack *pack);

/* Copy a native, opaque, uncompressed 16-bit RGB565 STI into the art index.
 * Filename: landscape-TOKEN-left.sti or landmark-TOKEN-right.sti (either side for either role).
 * False leaves the pack unchanged.
 */
bool ja2_hud_art_add_sti(Ja2HudArtPack *pack, const char *filename, const void *data, size_t length);

/* Index the 64-byte header and the full file length without reading pixels.
 * Use a separate pack for indexed assets and in-memory assets.
 */
bool ja2_hud_art_index_sti(Ja2HudArtPack *pack, const char *filename, const void *header, size_t length);
typedef bool (*Ja2HudArtRead)(const char *filename, void *data, size_t length, void *context);

/* Load the indexed images for a resolved theme. Weather and lighting changes
 * reuse the prepared images. The reader fills a buffer of the given length.
 */
void ja2_hud_art_prepare(Ja2HudArtPack *pack, const Ja2HudTerrainTheme *theme,
                        Ja2HudArtRead read, void *context);

/* An optional numbered variant is used only when both sides are available. */
const char *ja2_hud_art_pair(const Ja2HudArtPack *pack, Ja2HudArtRole role, const char *token, unsigned seed);
bool ja2_hud_art_has_pair(const Ja2HudArtPack *pack, Ja2HudArtRole role, const char *token);

/* Draw into the caller's scenery rectangle only. False leaves the surface untouched.
 * Place controls, borders and other artwork outside this rectangle.
 */
bool ja2_hud_art_draw(const Ja2HudArtPack *pack, const Ja2HudTerrainTheme *theme,
                      Ja2HudArtRole role, Ja2HudArtSide side, const Ja2HudArtSurface *surface,
                      Ja2HudArtRect rect);
uint16_t ja2_hud_art_material_color(const Ja2HudArtSurface *surface);
bool ja2_hud_art_tint_material(const Ja2HudArtSurface *source, const Ja2HudArtSurface *target, uint16_t material);
void ja2_hud_art_shaded_backing(const Ja2HudArtSurface *source, const Ja2HudArtSurface *target);

/* Strategic PCX images have 16 sectors and one leading grid cell on each axis.
 * The wide formats omit the final two source pixels. Scale palette indices
 * by grid size so the artwork and the engine's sector boundaries agree. */
void ja2_hud_art_scale_atlas(const uint8_t *source, unsigned source_pitch, unsigned source_width,
                           unsigned source_grid_x, unsigned source_grid_y,
                           uint8_t *target, unsigned target_pitch,
                           unsigned target_grid_x, unsigned target_grid_y,
                           unsigned width, unsigned height);

/* Game-thread VFS bridge. Index at VFS initialization and prepare on scene changes. */
void ja2_hud_art_reload(void);
const Ja2HudArtPack *ja2_hud_art_current(void);
void ja2_hud_art_prepare_current(const Ja2HudTerrainTheme *theme);

#ifdef __cplusplus
}
#endif

#endif
