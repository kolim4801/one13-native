#ifndef JA2N_PAD_MAPPER_LAYOUT_H
#define JA2N_PAD_MAPPER_LAYOUT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { JA2N_PAD_MAPPER_ROWS = 14, JA2N_PAD_MAPPER_PLAYERS = 6 };

typedef enum {
    JA2N_MAPPER_CLOSE,
    JA2N_MAPPER_LAYER,
    JA2N_MAPPER_CONTROLLER,
    JA2N_MAPPER_SAVE,
    JA2N_MAPPER_RELOAD,
    JA2N_MAPPER_DEFAULTS,
    JA2N_MAPPER_PREV_PAGE,
    JA2N_MAPPER_NEXT_PAGE,
    JA2N_MAPPER_PREV_VALUE,
    JA2N_MAPPER_NEXT_VALUE,
    JA2N_MAPPER_KEY,
    JA2N_MAPPER_BUTTONS,
    JA2N_MAPPER_TEAM,
    JA2N_MAPPER_ASSIGN,
    JA2N_MAPPER_UNASSIGN,
    JA2N_MAPPER_BINDING,
    JA2N_MAPPER_PLAYER,
    JA2N_MAPPER_NONE
} Ja2nPadMapperAction;

typedef struct { int x, y, w, h; } Ja2nPadMapperRect;
typedef struct { Ja2nPadMapperAction action; int row; } Ja2nPadMapperHit;

Ja2nPadMapperRect ja2n_pad_mapper_button_rect(Ja2nPadMapperAction action);
Ja2nPadMapperRect ja2n_pad_mapper_binding_rect(int row);
Ja2nPadMapperRect ja2n_pad_mapper_player_rect(int row);
Ja2nPadMapperHit ja2n_pad_mapper_hit(int x, int y, int visible_rows, bool coop, bool team_available, bool team_open);
int ja2n_pad_mapper_next_player(int current, int direction, unsigned connected);
/* Framebuffer origin of the native 640 by 480 mapper, before text and buttons.
 * Dim the text areas and soften the trim on high-luminance illustrations. */
void ja2n_pad_mapper_shade_text_background(uint16_t *pixels, size_t stride);

#ifdef __cplusplus
}
#endif

#endif
