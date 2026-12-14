// The same Hyllian xBR Lv2 No Blend program serves the game and launcher.
#pragma once
#include <SDL.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ja2Xbr Ja2Xbr;

// Select compatible context attributes before creating a window.
void ja2n_xbr_context_attributes(bool xbr);
// All calls operate on the current context. The caller supplies a nearest-filtered,
// clamp-to-edge texture bound to texture unit zero and sets the output viewport.
Ja2Xbr *ja2n_xbr_create(void);
/* Optional clip-space matrix. NULL draws the whole texture. */
void ja2n_xbr_draw(const Ja2Xbr *filter, int source_w, int source_h, const float *transform);
void ja2n_xbr_destroy(Ja2Xbr *filter);

// Draw one source image into preallocated RGBA32 SDL surfaces at their exact sizes.
// This short-lived GL context leaves the launcher's SDL renderer in control.
bool ja2n_xbr_preview(const SDL_Surface *source, SDL_Surface *const *outputs, size_t count);

#ifdef __cplusplus
}
#endif
