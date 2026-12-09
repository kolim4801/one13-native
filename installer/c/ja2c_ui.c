#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#include "ja2c_ui.h"
#include "ja2c_font8x8.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

void ja2ui_fill_rect(SDL_Renderer* r, int x, int y, int w, int h, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderFillRect(r, &rc);
}

void ja2ui_draw_rect(SDL_Renderer* r, int x, int y, int w, int h, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderDrawRect(r, &rc);
}

static void draw_char(SDL_Renderer* r, int x, int y, char c, int scale, SDL_Color col) {
    if (c < 32 || c > 126) c = '?';
    uint64_t glyph = JA2C_FONT8X8[(unsigned char)c - 32];
    SDL_SetRenderDrawColor(r, col.r, col.g, col.b, col.a);
    for (int row = 0; row < 8; ++row) {
        uint8_t bits = (uint8_t)((glyph >> (row * 8)) & 0xFFU);
        for (int colb = 0; colb < 8; ++colb) {
            if (bits & (1U << colb)) {
                SDL_Rect px = {x + colb * scale, y + row * scale, scale, scale};
                SDL_RenderFillRect(r, &px);
            }
        }
    }
}

void ja2ui_draw_text_clip(SDL_Renderer* r, int x, int y, const char* s, int scale, SDL_Color c, int max_chars) {
    if (!s || scale <= 0) return;
    int cx = x;
    int count = 0;
    for (size_t i = 0; s[i] && count < max_chars; ++i) {
        unsigned char uc = (unsigned char)s[i];
        char ch = (uc >= 32 && uc <= 126) ? (char)uc : '?';
        draw_char(r, cx, y, ch, scale, c);
        cx += 8 * scale + 1;
        count++;
    }
}

void ja2ui_draw_text(SDL_Renderer* r, int x, int y, const char* s, int scale, SDL_Color c) {
    ja2ui_draw_text_clip(r, x, y, s, scale, c, 2048);
}

bool ja2ui_hit_box(int mx, int my, int x, int y, int w, int h) {
    return mx >= x && mx < x + w && my >= y && my < y + h;
}

bool ja2ui_hit_rect(int mx, int my, SDL_Rect rc) {
    return ja2ui_hit_box(mx, my, rc.x, rc.y, rc.w, rc.h);
}

void ja2ui_draw_button(SDL_Renderer* r, SDL_Rect rc, const char* label, bool primary, bool enabled, bool hovered) {
    SDL_Color bg = enabled ? (primary ? (hovered ? (SDL_Color){95, 185, 118, 255} : JA2UI_GREEN)
                                      : (hovered ? (SDL_Color){48, 58, 52, 255} : JA2UI_CARD))
                           : (SDL_Color){28, 32, 30, 255};
    SDL_Color border = enabled ? (primary ? JA2UI_INK : JA2UI_GOLD) : JA2UI_DIM;
    SDL_Color fg = enabled ? (primary ? JA2UI_BG : JA2UI_INK) : JA2UI_DIM;
    ja2ui_fill_rect(r, rc.x, rc.y, rc.w, rc.h, bg);
    ja2ui_draw_rect(r, rc.x, rc.y, rc.w, rc.h, border);
    int len = label ? (int)strlen(label) : 0;
    int tw = len * 9;
    int tx = rc.x + (rc.w - tw) / 2;
    if (tx < rc.x + 6) tx = rc.x + 6;
    ja2ui_draw_text_clip(r, tx, rc.y + (rc.h - 8) / 2, label ? label : "", 1, fg, (rc.w - 10) / 9);
}

void ja2ui_draw_checkbox(SDL_Renderer* r, int x, int y, const char* label, bool checked) {
    ja2ui_fill_rect(r, x, y, 16, 16, JA2UI_CARD);
    ja2ui_draw_rect(r, x, y, 16, 16, checked ? JA2UI_GOLD : JA2UI_DIM);
    if (checked) ja2ui_fill_rect(r, x + 3, y + 3, 10, 10, JA2UI_GREEN);
    ja2ui_draw_text(r, x + 24, y + 4, label, 1, JA2UI_INK);
}

void ja2ui_draw_progress_bar(SDL_Renderer* r, int x, int y, int w, int h, int pct) {
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    ja2ui_fill_rect(r, x, y, w, h, JA2UI_CARD);
    int fill_w = (w - 4) * pct / 100;
    if (fill_w > 0) ja2ui_fill_rect(r, x + 2, y + 2, fill_w, h - 4, JA2UI_GREEN);
    ja2ui_draw_rect(r, x, y, w, h, JA2UI_GOLD);
}

bool ja2ui_save_screenshot_bmp(SDL_Renderer* r, int w, int h, const char* path) {
    if (!r || !path || !path[0]) return false;
    int out_w = w, out_h = h;
    if (SDL_GetRendererOutputSize(r, &out_w, &out_h) == 0 && out_w > 0 && out_h > 0) {
        w = out_w;
        h = out_h;
    }
    if (w <= 0 || h <= 0) return false;
    if ((size_t)w > (size_t)-1 / 4U || (size_t)h > (size_t)-1 / ((size_t)w * 4U)) return false;
    void* px = malloc((size_t)w * (size_t)h * 4U);
    if (!px) return false;
    bool ok = false;
    if (SDL_RenderReadPixels(r, NULL, SDL_PIXELFORMAT_ARGB8888, px, w * 4) == 0) {
        SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormatFrom(px, w, h, 32, w * 4, SDL_PIXELFORMAT_ARGB8888);
        if (surf) {
            ok = (SDL_SaveBMP(surf, path) == 0);
            SDL_FreeSurface(surf);
        }
    }
    free(px);
    return ok;
}

static char* dup_range(const char* s, size_t n) {
    char* p = (char*)malloc(n + 1);
    if (p) { memcpy(p, s, n); p[n] = '\0'; }
    return p;
}

static void push_line(char*** arr, size_t* cnt, size_t* cap, const char* s, size_t n) {
    if (*cnt >= *cap) {
        size_t ncap = *cap ? (*cap * 2) : 64;
        char** na = (char**)realloc(*arr, ncap * sizeof(char*));
        if (!na) return;
        *arr = na;
        *cap = ncap;
    }
    char* line = dup_range(s, n);
    if (line) (*arr)[(*cnt)++] = line;
}

void ja2ui_credits_open(Ja2CreditsModal* m, const char* title, const char* text) {
    if (!m) return;
    ja2ui_credits_close(m);
    m->active = true;
    snprintf(m->title, sizeof(m->title), "%s", (title && title[0]) ? title : "Credits & License");
    size_t cap = 0;
    const char* p = text ? text : "";
    const size_t wrap = 82;
    while (*p) {
        const char* nl = strchr(p, '\n');
        size_t seg_len = nl ? (size_t)(nl - p) : strlen(p);
        if (seg_len == 0) {
            push_line(&m->lines, &m->count, &cap, "", 0);
        } else {
            size_t off = 0;
            while (off < seg_len) {
                size_t rem = seg_len - off;
                size_t take = rem <= wrap ? rem : wrap;
                if (take < rem) {
                    size_t brk = take;
                    while (brk > 20 && p[off + brk] != ' ') brk--;
                    if (p[off + brk] == ' ') take = brk;
                }
                push_line(&m->lines, &m->count, &cap, p + off, take);
                off += take;
                while (off < seg_len && p[off] == ' ') off++;
            }
        }
        if (!nl) break;
        p = nl + 1;
    }
}

void ja2ui_credits_close(Ja2CreditsModal* m) {
    if (!m) return;
    for (size_t i = 0; i < m->count; ++i) free(m->lines[i]);
    free(m->lines);
    memset(m, 0, sizeof(*m));
}

static size_t credits_vis_rows(int win_h) {
    int h = win_h - 140;
    return h > 40 ? (size_t)(h / 16) : 5;
}

bool ja2ui_credits_event(Ja2CreditsModal* m, const SDL_Event* ev, int win_w, int win_h) {
    if (!m || !m->active || !ev) return false;
    size_t vis = credits_vis_rows(win_h);
    size_t max_scroll = (m->count > vis) ? (m->count - vis) : 0;
    if (m->scroll > max_scroll) m->scroll = max_scroll;
    if (ev->type == SDL_MOUSEWHEEL) {
        if (ev->wheel.y < 0 && m->scroll < max_scroll) m->scroll = (m->scroll + 3 <= max_scroll) ? (m->scroll + 3) : max_scroll;
        else if (ev->wheel.y > 0) m->scroll = (m->scroll >= 3) ? (m->scroll - 3) : 0;
    } else if (ev->type == SDL_KEYDOWN) {
        SDL_Keycode k = ev->key.keysym.sym;
        if (k == SDLK_ESCAPE || k == SDLK_RETURN || k == SDLK_KP_ENTER) { m->active = false; return false; }
        if (k == SDLK_DOWN && m->scroll < max_scroll) m->scroll++;
        else if (k == SDLK_UP && m->scroll > 0) m->scroll--;
        else if (k == SDLK_PAGEDOWN) m->scroll = (m->scroll + vis <= max_scroll) ? (m->scroll + vis) : max_scroll;
        else if (k == SDLK_PAGEUP) m->scroll = (m->scroll >= vis) ? (m->scroll - vis) : 0;
        else if (k == SDLK_HOME) m->scroll = 0;
        else if (k == SDLK_END) m->scroll = max_scroll;
    } else if (ev->type == SDL_CONTROLLERBUTTONDOWN) {
        Uint8 btn = ev->cbutton.button;
        if (btn == SDL_CONTROLLER_BUTTON_DPAD_UP && m->scroll > 0) m->scroll--;
        else if (btn == SDL_CONTROLLER_BUTTON_DPAD_DOWN && m->scroll < max_scroll) m->scroll++;
        else if (btn == SDL_CONTROLLER_BUTTON_B || btn == SDL_CONTROLLER_BUTTON_A) { m->active = false; return false; }
    } else if (ev->type == SDL_MOUSEBUTTONDOWN && ev->button.button == SDL_BUTTON_LEFT) {
        SDL_Rect close_btn = {win_w - 146, win_h - 68, 100, 30};
        if (ja2ui_hit_rect(ev->button.x, ev->button.y, close_btn)) {
            m->active = false;
            return false;
        }
    }
    return true;
}

void ja2ui_credits_render(SDL_Renderer* r, const Ja2CreditsModal* m, int win_w, int win_h) {
    if (!m || !m->active) return;
    ja2ui_fill_rect(r, 24, 24, win_w - 48, win_h - 48, JA2UI_BG);
    ja2ui_draw_rect(r, 24, 24, win_w - 48, win_h - 48, JA2UI_GOLD);
    ja2ui_draw_text(r, 40, 38, m->title, 2, JA2UI_GOLD);
    size_t vis = credits_vis_rows(win_h);
    int max_chars = (win_w - 96) / 9;
    for (size_t i = 0; i < vis && (m->scroll + i) < m->count; ++i) {
        ja2ui_draw_text_clip(r, 40, 74 + (int)i * 16, m->lines[m->scroll + i], 1, JA2UI_INK, max_chars);
    }
    SDL_Rect close_btn = {win_w - 146, win_h - 68, 100, 30};
    ja2ui_draw_button(r, close_btn, "Close", true, true, false);
    ja2ui_draw_text(r, 40, win_h - 58, "Scroll: Mouse Wheel / Up / Down / Esc", 1, JA2UI_MUTED);
}

static bool ui_is_dir_follow(const char* path) {
#if defined(_WIN32)
    return ja2c_is_dir(path);
#else
    struct stat st;
    return (path && path[0] && stat(path, &st) == 0 && S_ISDIR(st.st_mode));
#endif
}

static bool browser_can_select(const Ja2FileBrowser* b) {
#if defined(_WIN32)
    if (b->pick_dir && strcmp(b->cur_dir, "DRIVES:") == 0) return false;
#endif
    return b->pick_dir || (b->selected < b->count && !b->entries[b->selected].is_dir);
}

static void browser_push(Ja2FileBrowser* b, const char* name, bool is_dir) {
    if (b->count >= b->cap) {
        size_t ncap = b->cap ? (b->cap * 2) : 64;
        Ja2FileEntry* na = (Ja2FileEntry*)realloc(b->entries, ncap * sizeof(Ja2FileEntry));
        if (!na) return;
        b->entries = na;
        b->cap = ncap;
    }
    snprintf(b->entries[b->count].name, sizeof(b->entries[b->count].name), "%s", name);
    b->entries[b->count].is_dir = is_dir;
    b->count++;
}

static int entry_cmp(const void* pa, const void* pb) {
    const Ja2FileEntry* a = (const Ja2FileEntry*)pa;
    const Ja2FileEntry* b = (const Ja2FileEntry*)pb;
    if (a->is_dir != b->is_dir) return a->is_dir ? -1 : 1;
    return ja2c_strcasecmp(a->name, b->name);
}

static void browser_refresh(Ja2FileBrowser* b) {
    b->count = 0;
    b->scroll = 0;
    b->selected = 0;
#if defined(_WIN32)
    if (strcmp(b->cur_dir, "DRIVES:") == 0) {
        char buf[512] = "";
        DWORD n = GetLogicalDriveStringsA(sizeof(buf) - 1, buf);
        for (DWORD i = 0; i < n && buf[i]; i += (DWORD)strlen(buf + i) + 1) {
            browser_push(b, buf + i, true);
        }
        return;
    }
#endif
    browser_push(b, ".. (Parent Folder)", true);
    size_t sort_start = b->count;
#if defined(_WIN32)
    char pat[JA2C_MAX_PATH];
    ja2c_path_join(pat, sizeof(pat), b->cur_dir, "*");
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pat, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
            bool is_d = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            if (!b->pick_dir || is_d) browser_push(b, fd.cFileName, is_d);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
#else
    DIR* d = opendir(b->cur_dir);
    if (d) {
        struct dirent* ent;
        while ((ent = readdir(d)) != NULL) {
            if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
            char full[JA2C_MAX_PATH];
            ja2c_path_join(full, sizeof(full), b->cur_dir, ent->d_name);
            bool is_d = ui_is_dir_follow(full);
            if (!b->pick_dir || is_d) browser_push(b, ent->d_name, is_d);
        }
        closedir(d);
    }
#endif
    if (b->count > sort_start + 1) {
        qsort(b->entries + sort_start, b->count - sort_start, sizeof(Ja2FileEntry), entry_cmp);
    }
}

void ja2ui_browser_open(Ja2FileBrowser* b, const char* start_dir, bool pick_dir, int target_field) {
    if (!b) return;
    ja2ui_browser_close(b);
    memset(b, 0, sizeof(*b));
    b->active = true;
    b->pick_dir = pick_dir;
    b->target_field = target_field;
    char seed[JA2C_MAX_PATH] = "";
    if (start_dir && start_dir[0] && ui_is_dir_follow(start_dir)) snprintf(seed, sizeof(seed), "%s", start_dir);
    else if (!ja2c_home_dir(seed, sizeof(seed))) snprintf(seed, sizeof(seed), ".");
    if (!ja2c_canonical_dir(seed, b->cur_dir, sizeof(b->cur_dir))) snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", seed);
    browser_refresh(b);
}

void ja2ui_browser_close(Ja2FileBrowser* b) {
    if (!b) return;
    free(b->entries);
    b->entries = NULL;
    b->count = b->cap = 0;
    b->active = false;
}

static size_t browser_vis_rows(int win_h) {
    int h = win_h - 190;
    return h > 40 ? (size_t)(h / 20) : 5;
}

static void browser_ascend(Ja2FileBrowser* b) {
#if defined(_WIN32)
    if (strcmp(b->cur_dir, "DRIVES:") == 0) return;
#endif
    char par[JA2C_MAX_PATH];
#if defined(_WIN32)
    if (strlen(b->cur_dir) <= 3 && b->cur_dir[1] == ':') {
        snprintf(b->cur_dir, sizeof(b->cur_dir), "DRIVES:");
        browser_refresh(b);
        return;
    }
#endif
    ja2c_parent_dir(par, sizeof(par), b->cur_dir);
    if (par[0]) {
        char canon[JA2C_MAX_PATH];
        if (ja2c_canonical_dir(par, canon, sizeof(canon))) snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", canon);
        else snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", par);
    }
    browser_refresh(b);
}

static void browser_open_entry(Ja2FileBrowser* b, size_t idx) {
    if (!b || idx >= b->count) return;
    if (idx == 0 && strcmp(b->entries[0].name, ".. (Parent Folder)") == 0) {
        browser_ascend(b);
    } else if (b->entries[idx].is_dir) {
        char nxt[JA2C_MAX_PATH];
#if defined(_WIN32)
        if (strcmp(b->cur_dir, "DRIVES:") == 0) snprintf(nxt, sizeof(nxt), "%s", b->entries[idx].name);
        else ja2c_path_join(nxt, sizeof(nxt), b->cur_dir, b->entries[idx].name);
#else
        ja2c_path_join(nxt, sizeof(nxt), b->cur_dir, b->entries[idx].name);
#endif
        char canon[JA2C_MAX_PATH];
        if (ja2c_canonical_dir(nxt, canon, sizeof(canon))) snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", canon);
        else snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", nxt);
        browser_refresh(b);
    } else if (!b->pick_dir) {
        ja2c_path_join(b->chosen, sizeof(b->chosen), b->cur_dir, b->entries[idx].name);
        b->confirmed = true;
        b->active = false;
    }
}

bool ja2ui_browser_event(Ja2FileBrowser* b, const SDL_Event* ev, int win_w, int win_h) {
    if (!b || !b->active || !ev) return false;
    size_t vis = browser_vis_rows(win_h);
    size_t max_scroll = (b->count > vis) ? (b->count - vis) : 0;
    if (b->scroll > max_scroll) b->scroll = max_scroll;
    if (b->selected >= b->count && b->count > 0) b->selected = b->count - 1;

    if (ev->type == SDL_MOUSEWHEEL) {
        if (ev->wheel.y < 0 && b->scroll + vis < b->count) b->scroll++;
        else if (ev->wheel.y > 0 && b->scroll > 0) b->scroll--;
    } else if (ev->type == SDL_KEYDOWN) {
        SDL_Keycode k = ev->key.keysym.sym;
        if (k == SDLK_ESCAPE) { b->active = false; b->confirmed = false; return false; }
        if (k == SDLK_RETURN || k == SDLK_KP_ENTER) {
            browser_open_entry(b, b->selected);
            if (!b->active) return false;
        } else if (k == SDLK_SPACE && b->pick_dir && browser_can_select(b)) {
            snprintf(b->chosen, sizeof(b->chosen), "%s", b->cur_dir);
            b->confirmed = true;
            b->active = false;
            return false;
        } else if (k == SDLK_BACKSPACE) {
            browser_ascend(b);
        } else if (k == SDLK_DOWN && b->count > 0) {
            if (b->selected + 1 < b->count) b->selected++;
            if (b->selected >= b->scroll + vis) b->scroll = b->selected - vis + 1;
        } else if (k == SDLK_UP && b->selected > 0) {
            b->selected--;
            if (b->selected < b->scroll) b->scroll = b->selected;
        } else if (k == SDLK_PAGEUP) {
            if (b->selected >= vis) b->selected -= vis;
            else b->selected = 0;
            if (b->selected < b->scroll) b->scroll = b->selected;
        } else if (k == SDLK_PAGEDOWN && b->count > 0) {
            size_t lim = b->count - 1;
            b->selected = (b->selected + vis <= lim) ? (b->selected + vis) : lim;
            if (b->selected >= b->scroll + vis) {
                b->scroll = b->selected - vis + 1;
                size_t ms = (b->count > vis) ? (b->count - vis) : 0;
                if (b->scroll > ms) b->scroll = ms;
            }
        } else if (k == SDLK_HOME) {
            b->selected = 0;
            b->scroll = 0;
        }
    } else if (ev->type == SDL_CONTROLLERBUTTONDOWN) {
        Uint8 btn = ev->cbutton.button;
        if (btn == SDL_CONTROLLER_BUTTON_DPAD_UP && b->selected > 0) {
            b->selected--;
            if (b->selected < b->scroll) b->scroll = b->selected;
        } else if (btn == SDL_CONTROLLER_BUTTON_DPAD_DOWN && b->selected + 1 < b->count) {
            b->selected++;
            if (b->selected >= b->scroll + vis) b->scroll = b->selected - vis + 1;
        } else if (btn == SDL_CONTROLLER_BUTTON_B) {
            b->active = false; b->confirmed = false; return false;
        } else if (btn == SDL_CONTROLLER_BUTTON_A) {
            if (b->selected < b->count) {
                browser_open_entry(b, b->selected);
                if (!b->active) return false;
            }
        } else if (btn == SDL_CONTROLLER_BUTTON_X || btn == SDL_CONTROLLER_BUTTON_START) {
            if (browser_can_select(b)) {
                if (b->pick_dir) {
                    snprintf(b->chosen, sizeof(b->chosen), "%s", b->cur_dir);
                } else {
                    ja2c_path_join(b->chosen, sizeof(b->chosen), b->cur_dir, b->entries[b->selected].name);
                }
                b->confirmed = true; b->active = false; return false;
            }
        }
    } else if (ev->type == SDL_MOUSEBUTTONDOWN && ev->button.button == SDL_BUTTON_LEFT) {
        int mx = ev->button.x, my = ev->button.y;
        SDL_Rect up_btn = {44, win_h - 74, 68, 30};
        SDL_Rect home_btn = {120, win_h - 74, 80, 30};
        SDL_Rect sel_btn = {win_w - 260, win_h - 74, 110, 30};
        SDL_Rect can_btn = {win_w - 140, win_h - 74, 96, 30};
        if (ja2ui_hit_rect(mx, my, up_btn)) {
            browser_ascend(b);
        } else if (ja2ui_hit_rect(mx, my, home_btn)) {
            char home[JA2C_MAX_PATH];
            if (!ja2c_home_dir(home, sizeof(home))) snprintf(home, sizeof(home), ".");
            char canon[JA2C_MAX_PATH];
            if (ja2c_canonical_dir(home, canon, sizeof(canon))) snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", canon);
            else snprintf(b->cur_dir, sizeof(b->cur_dir), "%s", home);
            browser_refresh(b);
        } else if (ja2ui_hit_rect(mx, my, can_btn)) {
            b->active = false; b->confirmed = false; return false;
        } else if (ja2ui_hit_rect(mx, my, sel_btn)) {
            if (browser_can_select(b)) {
                if (b->pick_dir) {
                    snprintf(b->chosen, sizeof(b->chosen), "%s", b->cur_dir);
                } else if (b->selected < b->count && !b->entries[b->selected].is_dir) {
                    ja2c_path_join(b->chosen, sizeof(b->chosen), b->cur_dir, b->entries[b->selected].name);
                }
                b->confirmed = true; b->active = false; return false;
            }
        }
        int list_top = 98;
        if (mx >= 44 && mx < win_w - 44 && my >= list_top && my < list_top + (int)vis * 20) {
            size_t row = (size_t)((my - list_top) / 20);
            size_t idx = b->scroll + row;
            if (idx < b->count) {
                b->selected = idx;
                if (ev->button.clicks >= 2 || b->entries[idx].is_dir) {
                    browser_open_entry(b, idx);
                    if (!b->active) return false;
                }
            }
        }
    }
    return true;
}

void ja2ui_browser_render(SDL_Renderer* r, const Ja2FileBrowser* b, int win_w, int win_h) {
    if (!b || !b->active) return;
    ja2ui_fill_rect(r, 28, 28, win_w - 56, win_h - 56, JA2UI_BG);
    ja2ui_draw_rect(r, 28, 28, win_w - 56, win_h - 56, JA2UI_GOLD);
    ja2ui_draw_text(r, 44, 42, b->pick_dir ? "Select Folder" : "Select File", 2, JA2UI_GOLD);
    ja2ui_draw_text_clip(r, 44, 68, b->cur_dir, 1, JA2UI_MUTED, (win_w - 96) / 9);
    size_t vis = browser_vis_rows(win_h);
    int maxc = (win_w - 110) / 9;
    for (size_t i = 0; i < vis && (b->scroll + i) < b->count; ++i) {
        size_t idx = b->scroll + i;
        int y = 98 + (int)i * 20;
        if (idx == b->selected) ja2ui_fill_rect(r, 42, y - 2, win_w - 84, 18, (SDL_Color){46, 56, 50, 255});
        char line[300];
        snprintf(line, sizeof(line), "%s%s", b->entries[idx].is_dir ? "[D] " : "    ", b->entries[idx].name);
        ja2ui_draw_text_clip(r, 48, y + 3, line, 1, b->entries[idx].is_dir ? JA2UI_GOLD : JA2UI_INK, maxc);
    }
    SDL_Rect up_btn = {44, win_h - 74, 68, 30};
    SDL_Rect home_btn = {120, win_h - 74, 80, 30};
    SDL_Rect sel_btn = {win_w - 260, win_h - 74, 110, 30};
    SDL_Rect can_btn = {win_w - 140, win_h - 74, 96, 30};
    bool can_sel = browser_can_select(b);
    ja2ui_draw_button(r, up_btn, "Up", false, true, false);
    ja2ui_draw_button(r, home_btn, "Home", false, true, false);
    ja2ui_draw_text(r, 212, win_h - 63, b->pick_dir ? "Enter: Open | Space: Use | Bs: Up" : "Enter: Open | Backspace: Up", 1, JA2UI_MUTED);
    ja2ui_draw_button(r, sel_btn, b->pick_dir ? "Use Folder" : "Select", true, can_sel, false);
    ja2ui_draw_button(r, can_btn, "Cancel", false, true, false);
}
