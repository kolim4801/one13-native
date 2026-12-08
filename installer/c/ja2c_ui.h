#ifndef JA2C_UI_H
#define JA2C_UI_H

#include "ja2c_core.h"
#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>

typedef SDL_Color Ja2Color;

#define JA2UI_BG    ((SDL_Color){22, 26, 24, 255})
#define JA2UI_CARD  ((SDL_Color){31, 38, 34, 255})
#define JA2UI_GOLD  ((SDL_Color){212, 168, 79, 255})
#define JA2UI_GREEN ((SDL_Color){79, 168, 104, 255})
#define JA2UI_RED   ((SDL_Color){188, 68, 62, 255})
#define JA2UI_DIM   ((SDL_Color){102, 112, 106, 255})
#define JA2UI_INK   ((SDL_Color){224, 231, 222, 255})
#define JA2UI_MUTED ((SDL_Color){168, 178, 170, 255})

void ja2ui_fill_rect(SDL_Renderer* r, int x, int y, int w, int h, SDL_Color c);
void ja2ui_draw_rect(SDL_Renderer* r, int x, int y, int w, int h, SDL_Color c);
void ja2ui_draw_text(SDL_Renderer* r, int x, int y, const char* s, int scale, SDL_Color c);
void ja2ui_draw_text_clip(SDL_Renderer* r, int x, int y, const char* s, int scale, SDL_Color c, int max_chars);
bool ja2ui_hit_box(int mx, int my, int x, int y, int w, int h);
bool ja2ui_hit_rect(int mx, int my, SDL_Rect rc);
void ja2ui_draw_button(SDL_Renderer* r, SDL_Rect rc, const char* label, bool primary, bool enabled, bool hovered);
void ja2ui_draw_checkbox(SDL_Renderer* r, int x, int y, const char* label, bool checked);
void ja2ui_draw_progress_bar(SDL_Renderer* r, int x, int y, int w, int h, int pct);
bool ja2ui_save_screenshot_bmp(SDL_Renderer* r, int w, int h, const char* path);

typedef struct {
    bool active;
    char title[96];
    char** lines;
    size_t count;
    size_t scroll;
} Ja2CreditsModal;

void ja2ui_credits_open(Ja2CreditsModal* m, const char* title, const char* text);
void ja2ui_credits_close(Ja2CreditsModal* m);
bool ja2ui_credits_event(Ja2CreditsModal* m, const SDL_Event* ev, int win_w, int win_h);
void ja2ui_credits_render(SDL_Renderer* r, const Ja2CreditsModal* m, int win_w, int win_h);

typedef struct {
    char name[256];
    bool is_dir;
} Ja2FileEntry;

typedef struct {
    bool active;
    bool pick_dir;
    int target_field;
    char cur_dir[JA2C_MAX_PATH];
    Ja2FileEntry* entries;
    size_t count;
    size_t cap;
    size_t scroll;
    size_t selected;
    char chosen[JA2C_MAX_PATH];
    bool confirmed;
} Ja2FileBrowser;

void ja2ui_browser_open(Ja2FileBrowser* b, const char* start_dir, bool pick_dir, int target_field);
void ja2ui_browser_close(Ja2FileBrowser* b);
/* Returns true while modal stays open; returns false when user closes or confirms (check b->confirmed). */
bool ja2ui_browser_event(Ja2FileBrowser* b, const SDL_Event* ev, int win_w, int win_h);
void ja2ui_browser_render(SDL_Renderer* r, const Ja2FileBrowser* b, int win_w, int win_h);

#endif /* JA2C_UI_H */
