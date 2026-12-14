#ifndef JA2N_TACTICAL_ROSTER_H
#define JA2N_TACTICAL_ROSTER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { JA2_COMPACT_ROSTER_WIDTH = 640, JA2_SHORT_ROSTER_HEIGHT = 117, JA2_WIDE_ROSTER_HEIGHT = 120 };
enum { JA2_ROSTER_LEFT_EDGE = 3, JA2_ROSTER_SLOT_PITCH = 83, JA2_ROSTER_CONTROL_WIDTH = 138 };

/* Copy a compatible campaign raster into the native wide roster layout. */
bool ja2_tactical_compose_roster(const uint16_t *source, int source_width, int source_height,
                                 int source_slots, uint16_t *wide, size_t stride, int width, int slots);
void ja2_tactical_clear_roster_button_key(uint16_t *raster, int width, uint16_t color);

#ifdef __cplusplus
}

/* Returns a native 16-bit VSurface handle; the team panel owns it. */
uint32_t ja2_tactical_roster_surface(const char *wide_path, uint32_t wide_object, int width, int slots);
bool ja2_base_interface_art(const char *path, bool include_one13 = false);
#endif

#endif
