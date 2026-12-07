// gles_present.cpp - direct GLES2 presenter, see gles_present.h. Own code.
#ifdef JA2_SDL
#include "gles_present.h"
#if defined(__APPLE__) || defined(_WIN32)
// macOS uses SDL2 Metal and Windows uses SDL2 Direct3D; skip Linux EGL/GLES2 direct presenter.
bool gp_init(SDL_Window *, int, int, bool, bool, bool, bool, bool) { return false; }
void gp_set_visual(bool, bool, bool, bool) {}
void gp_shutdown() {}
bool gp_has_frame() { return false; }
bool gp_upload(const uint16_t *, int, int, int, int, int, int) { return false; }
void gp_cursor(const uint32_t *, int, int) {}
bool gp_overlay(const uint32_t *, int, int, int, int, bool) { return false; }
void gp_render(bool, int, int, bool, const SDL_Rect &, uint16_t, const SDL_Rect &, uint16_t,
               int, const SDL_Rect *, uint16_t, int, const SDL_Rect *, const uint16_t *) {}
void gp_read_back(const char *) {}
void gp_logical_size(int *lw, int *lh) { if (lw) *lw = 640; if (lh) *lh = 480; }
void gp_window_to_logical(int wx, int wy, int *lx, int *ly) { if (lx) *lx = wx; if (ly) *ly = wy; }
void gp_logical_to_window(int lx, int ly, int *wx, int *wy) { if (wx) *wx = lx; if (wy) *wy = ly; }
#else
#include <SDL_opengles2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>

namespace {
// GL entry points, loaded at run time (no -lGLESv2)
#define GP_FUNCS(X) \
  X(void, glActiveTexture, (GLenum)) X(void, glAttachShader, (GLuint, GLuint)) X(void, glBindAttribLocation, (GLuint, GLuint, const GLchar *)) \
  X(void, glBindBuffer, (GLenum, GLuint)) X(void, glBindTexture, (GLenum, GLuint)) X(void, glBlendFunc, (GLenum, GLenum)) \
  X(void, glBufferData, (GLenum, GLsizeiptr, const void *, GLenum)) X(void, glClear, (GLbitfield)) X(void, glClearColor, (GLfloat, GLfloat, GLfloat, GLfloat)) \
  X(void, glCompileShader, (GLuint)) X(GLuint, glCreateProgram, (void)) X(GLuint, glCreateShader, (GLenum)) \
  X(void, glDeleteBuffers, (GLsizei, const GLuint *)) X(void, glDeleteProgram, (GLuint)) X(void, glDeleteShader, (GLuint)) \
  X(void, glDeleteTextures, (GLsizei, const GLuint *)) X(void, glDisable, (GLenum)) X(void, glDrawArrays, (GLenum, GLint, GLsizei)) \
  X(void, glEnable, (GLenum)) X(void, glEnableVertexAttribArray, (GLuint)) X(void, glGenBuffers, (GLsizei, GLuint *)) \
  X(void, glGenTextures, (GLsizei, GLuint *)) X(GLenum, glGetError, (void)) X(void, glGetProgramiv, (GLuint, GLenum, GLint *)) \
  X(void, glGetShaderiv, (GLuint, GLenum, GLint *)) X(void, glGetShaderInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *)) \
  X(const GLubyte *, glGetString, (GLenum)) X(GLint, glGetUniformLocation, (GLuint, const GLchar *)) X(void, glLinkProgram, (GLuint)) \
  X(void, glPixelStorei, (GLenum, GLint)) X(void, glReadPixels, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *)) X(void, glScissor, (GLint, GLint, GLsizei, GLsizei)) \
  X(void, glShaderSource, (GLuint, GLsizei, const GLchar *const *, const GLint *)) \
  X(void, glTexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *)) \
  X(void, glTexParameteri, (GLenum, GLenum, GLint)) X(void, glTexSubImage2D, (GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *)) \
  X(void, glUniform1i, (GLint, GLint)) X(void, glUniform4f, (GLint, GLfloat, GLfloat, GLfloat, GLfloat)) X(void, glUseProgram, (GLuint)) \
  X(void, glVertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void *)) X(void, glViewport, (GLint, GLint, GLsizei, GLsizei))
struct Gl {
#define X(ret, name, args) ret (APIENTRY *name) args;
  GP_FUNCS(X)
#undef X
} gl;

SDL_Window *g_win = nullptr;
SDL_GLContext g_ctx = nullptr;
GLuint g_prog_frame = 0, g_prog_cur = 0, g_vbo = 0, g_tex = 0, g_cur = 0;
GLuint g_ovl = 0;
int g_ovl_tw = 0, g_ovl_th = 0, g_ovl_w = 0, g_ovl_h = 0, g_ovl_x = 0, g_ovl_y = 0;
bool g_ovl_ok = false, g_ovl_vis = false;
GLint g_u_dst[2], g_u_src[2], g_u_tex[2];
GLint g_u_cur_bounds, g_u_crt;
int g_lw = 640, g_lh = 480, g_tw = 0, g_th = 0, g_cw = 0, g_ch = 0, g_cur_tw = 0, g_cur_th = 0;
bool g_linear = true, g_cur_ok = false, g_stretch = false, g_integer_scale = false, g_crt = false;
std::string g_readback; // test hook: the next gp_render saves the drawable here (gp_read_back)
// letterboxed viewport in drawable pixels (GL origin bottom-left), refreshed every render
int g_dw = 0, g_dh = 0, g_vx = 0, g_vy = 0, g_vw = 0, g_vh = 0;

const char *kVs =
  "attribute vec2 a_p;\n"
  "uniform vec4 u_dst; uniform vec4 u_src;\n" // dst: NDC x, y, w, h; src: uv x, y, w, h
  "varying vec2 v_uv;\n"
  "void main() { v_uv = u_src.xy + a_p * u_src.zw; gl_Position = vec4(u_dst.xy + a_p * u_dst.zw, 0.0, 1.0); }\n";
const char *kFsFrame = // RGB565 texture: opaque
  "precision mediump float; varying vec2 v_uv; uniform sampler2D u_tex; uniform vec4 u_crt;\n"
  "void main() { vec3 rgb = texture2D(u_tex, v_uv).rgb;\n"
  "  if (u_crt.x > 0.0) { float s = 1.0 - u_crt.x * (0.5 - 0.5 * cos(v_uv.y * u_crt.y * 6.2831853)); rgb *= s; }\n"
  "  gl_FragColor = vec4(rgb, 1.0); }\n";
const char *kFsCursor = // ARGB8888 little-endian = bytes B,G,R,A uploaded as RGBA: swizzle back
  "precision mediump float; varying vec2 v_uv; uniform sampler2D u_tex; uniform vec4 u_bounds;\n"
  "void main() { gl_FragColor = texture2D(u_tex, clamp(v_uv, u_bounds.xy, u_bounds.zw)).bgra; }\n";

GLuint shader(GLenum type, const char *src) {
  GLuint s = gl.glCreateShader(type); gl.glShaderSource(s, 1, &src, nullptr); gl.glCompileShader(s);
  GLint ok = 0; gl.glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) { char log[512] = {0}; gl.glGetShaderInfoLog(s, sizeof log - 1, nullptr, log); fprintf(stderr, "[ja2n] gles2: shader: %s\n", log); gl.glDeleteShader(s); return 0; }
  return s;
}
GLuint program(const char *fs, int i) {
  GLuint v = shader(GL_VERTEX_SHADER, kVs), f = shader(GL_FRAGMENT_SHADER, fs);
  if (!v || !f) { if (v) gl.glDeleteShader(v); if (f) gl.glDeleteShader(f); return 0; }
  GLuint p = gl.glCreateProgram(); gl.glAttachShader(p, v); gl.glAttachShader(p, f);
  gl.glBindAttribLocation(p, 0, "a_p"); gl.glLinkProgram(p); gl.glDeleteShader(v); gl.glDeleteShader(f);
  GLint ok = 0; gl.glGetProgramiv(p, GL_LINK_STATUS, &ok);
  if (!ok) { fprintf(stderr, "[ja2n] gles2: program link failed\n"); gl.glDeleteProgram(p); return 0; }
  g_u_dst[i] = gl.glGetUniformLocation(p, "u_dst"); g_u_src[i] = gl.glGetUniformLocation(p, "u_src"); g_u_tex[i] = gl.glGetUniformLocation(p, "u_tex");
  if (i == 0) g_u_crt = gl.glGetUniformLocation(p, "u_crt");
  if (i == 1) g_u_cur_bounds = gl.glGetUniformLocation(p, "u_bounds");
  return p;
}
void tex_params(bool linear) {
  GLint f = linear ? GL_LINEAR : GL_NEAREST;
  gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f); gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
  gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
void viewport() {
  SDL_GL_GetDrawableSize(g_win, &g_dw, &g_dh); if (g_dw <= 0 || g_dh <= 0) { g_dw = g_lw; g_dh = g_lh; }
  if (g_stretch) {
    g_vw = g_dw; g_vh = g_dh; g_vx = 0; g_vy = 0;
  } else {
    int k = g_integer_scale ? std::min(g_dw / g_lw, g_dh / g_lh) : 0;
    if (k >= 1) { g_vw = g_lw * k; g_vh = g_lh * k; }
    else {
      float s = std::min((float)g_dw / g_lw, (float)g_dh / g_lh); // same fit as SDL_RenderSetLogicalSize
      g_vw = std::max(1, (int)(g_lw * s + 0.5f)); g_vh = std::max(1, (int)(g_lh * s + 0.5f));
    }
    g_vx = (g_dw - g_vw) / 2; g_vy = (g_dh - g_vh) / 2;
  }
}
// logical rect -> NDC inside the viewport (logical y grows downwards)
void dst(int i, float x, float y, float w, float h) {
  gl.glUniform4f(g_u_dst[i], -1.f + 2.f * x / g_lw, 1.f - 2.f * (y + h) / g_lh, 2.f * w / g_lw, 2.f * h / g_lh);
}
void quad(int i, float u, float v, float du, float dv) { gl.glUniform4f(g_u_src[i], u, v + dv, du, -dv); gl.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); }
void square(const SDL_Rect &r, uint16_t c) { // badge: scissored clear in drawable pixels
  int x0 = g_vx + (int)((long)r.x * g_vw / g_lw), x1 = g_vx + (int)((long)(r.x + r.w) * g_vw / g_lw);
  int y0 = g_vy + g_vh - (int)((long)(r.y + r.h) * g_vh / g_lh), y1 = g_vy + g_vh - (int)((long)r.y * g_vh / g_lh);
  gl.glScissor(x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0));
  gl.glClearColor((c >> 11) / 31.f, ((c >> 5) & 63) / 63.f, (c & 31) / 31.f, 1.f); gl.glClear(GL_COLOR_BUFFER_BIT);
}
} // namespace

bool gp_init(SDL_Window *win, int lw, int lh, bool linear, bool vsync, bool stretch, bool integer_scale, bool crt) {
  g_win = win; g_lw = lw > 0 ? lw : 640; g_lh = lh > 0 ? lh : 480; g_linear = linear; g_stretch = stretch;
  g_integer_scale = integer_scale; g_crt = crt;
  g_ctx = SDL_GL_CreateContext(win);
  if (!g_ctx) { fprintf(stderr, "[ja2n] gles2-direct: no GLES2 context (%s)\n", SDL_GetError()); return false; }
  bool ok = !getenv("JA2N_TEST_GLES_FAIL"); // test knob: exercise the fallback after a real context exists
  if (!ok) fprintf(stderr, "[ja2n] gles2-direct: JA2N_TEST_GLES_FAIL set\n");
#define X(ret, name, args) if (!(gl.name = (ret (APIENTRY *) args)SDL_GL_GetProcAddress(#name))) { fprintf(stderr, "[ja2n] gles2-direct: missing %s\n", #name); ok = false; }
  GP_FUNCS(X)
#undef X
  if (ok) {
    g_prog_frame = program(kFsFrame, 0); g_prog_cur = program(kFsCursor, 1);
    ok = g_prog_frame && g_prog_cur;
  }
  if (ok) {
    static const GLfloat q[] = {0, 0, 1, 0, 0, 1, 1, 1};
    gl.glGenBuffers(1, &g_vbo); gl.glBindBuffer(GL_ARRAY_BUFFER, g_vbo); gl.glBufferData(GL_ARRAY_BUFFER, sizeof q, q, GL_STATIC_DRAW);
    gl.glEnableVertexAttribArray(0); gl.glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    gl.glPixelStorei(GL_UNPACK_ALIGNMENT, 2); // RGB565 rows: 2-byte aligned (640 * 2 is 4-aligned anyway)
    gl.glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); gl.glClearColor(0, 0, 0, 1);
    ok = gl.glGetError() == GL_NO_ERROR;
  }
  if (!ok) { fprintf(stderr, "[ja2n] gles2-direct: init failed, falling back\n"); gp_shutdown(); return false; }
  int sw = 0; if (vsync) sw = SDL_GL_SetSwapInterval(1) == 0 ? 1 : 0;
  if (!sw) SDL_GL_SetSwapInterval(0);
  const char *rn = (const char *)gl.glGetString(GL_RENDERER), *vn = (const char *)gl.glGetString(GL_VERSION);
  fprintf(stderr, "[ja2n] renderer gles2-direct (%s; %s), texture RGB565 (direct), scale %s, vsync %s, integer_scale %s, crt %s\n",
          rn ? rn : "?", vn ? vn : "?", linear ? "linear" : "nearest", sw ? "on" : "off",
          integer_scale ? "on" : "off", crt ? "on" : "off");
  return true;
}
void gp_set_visual(bool linear, bool stretch, bool integer_scale, bool crt) {
  g_linear = linear; g_stretch = stretch; g_integer_scale = integer_scale; g_crt = crt;
  if (!g_ctx) return;
  gl.glActiveTexture(GL_TEXTURE0);
  if (g_tex) { gl.glBindTexture(GL_TEXTURE_2D, g_tex); tex_params(g_linear); }
  if (g_cur) { gl.glBindTexture(GL_TEXTURE_2D, g_cur); tex_params(g_linear); }
  viewport();
}
void gp_shutdown() {
  if (g_ctx) {
    if (gl.glDeleteTextures) { if (g_tex) gl.glDeleteTextures(1, &g_tex); if (g_cur) gl.glDeleteTextures(1, &g_cur); }
    if (gl.glDeleteTextures && g_ovl) gl.glDeleteTextures(1, &g_ovl);
    if (gl.glDeleteBuffers && g_vbo) gl.glDeleteBuffers(1, &g_vbo);
    if (gl.glDeleteProgram) { if (g_prog_frame) gl.glDeleteProgram(g_prog_frame); if (g_prog_cur) gl.glDeleteProgram(g_prog_cur); }
    SDL_GL_DeleteContext(g_ctx);
  }
  g_ctx = nullptr; g_tex = g_cur = g_vbo = g_prog_frame = g_prog_cur = 0; g_tw = g_th = g_cur_tw = g_cur_th = 0; g_cur_ok = false; g_stretch = false;
  g_ovl = 0; g_ovl_tw = g_ovl_th = g_ovl_w = g_ovl_h = g_ovl_x = g_ovl_y = 0;
  g_ovl_ok = g_ovl_vis = false;
}
bool gp_has_frame() { return g_ctx && g_tex && g_tw > 0; }
void gp_logical_size(int *lw, int *lh) { *lw = g_lw; *lh = g_lh; }

bool gp_upload(const uint16_t *px, int w, int h, int, int dy, int dw, int dh) {
  if (!g_ctx) return false;
  if (!g_tex || w != g_tw || h != g_th) {
    if (!g_tex) gl.glGenTextures(1, &g_tex);
    gl.glBindTexture(GL_TEXTURE_2D, g_tex); tex_params(g_linear);
    gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, px); // NPOT ok: clamp + no mipmaps
    if (gl.glGetError() != GL_NO_ERROR) { fprintf(stderr, "[ja2n] gles2-direct: texture %dx%d failed\n", w, h); g_tw = g_th = 0; return false; }
    g_tw = w; g_th = h; g_lw = w; g_lh = h;
    fprintf(stderr, "[ja2n] texture RGB565 (direct, gles2) %dx%d\n", w, h);
    return true;
  }
  if (dw <= 0 || dh <= 0) return true;
  // GLES2 has no GL_UNPACK_ROW_LENGTH: upload the full-width band of the dirty rows (contiguous in px)
  gl.glBindTexture(GL_TEXTURE_2D, g_tex);
  gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, dy, w, dh, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, px + (size_t)dy * w);
  if (gl.glGetError() != GL_NO_ERROR) {
    static bool warned = false; if (!warned) { fprintf(stderr, "[ja2n] gles2-direct: glTexSubImage2D failed\n"); warned = true; }
    g_tw = g_th = 0; return false; // next try re-creates the texture with a full upload
  }
  return true;
}
void gp_cursor(const uint32_t *argb, int w, int h) {
  if (!g_ctx || w <= 0 || h <= 0) return;
  if (!g_cur) gl.glGenTextures(1, &g_cur);
  gl.glBindTexture(GL_TEXTURE_2D, g_cur);
  if (w > g_cur_tw || h > g_cur_th) {
    g_cur_tw = std::max(w, 64); g_cur_th = std::max(h, 64); tex_params(g_linear);
    gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, g_cur_tw, g_cur_th, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
  }
  gl.glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, argb);
  gl.glPixelStorei(GL_UNPACK_ALIGNMENT, 2);
  g_cur_ok = gl.glGetError() == GL_NO_ERROR; g_cw = w; g_ch = h;
}
bool gp_overlay(const uint32_t *argb, int w, int h, int x, int y, bool visible) {
  if (!visible) {
    g_ovl_vis = false;
    return true;
  }
  if (!g_ctx || !argb || w <= 0 || h <= 0) return false;
  while (gl.glGetError() != GL_NO_ERROR) {}
  if (!g_ovl) gl.glGenTextures(1, &g_ovl);
  gl.glBindTexture(GL_TEXTURE_2D, g_ovl);
  if (w != g_ovl_tw || h != g_ovl_th) {
    tex_params(false);
    gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    g_ovl_tw = w; g_ovl_th = h;
  }
  gl.glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, argb);
  gl.glPixelStorei(GL_UNPACK_ALIGNMENT, 2);
  g_ovl_ok = (gl.glGetError() == GL_NO_ERROR);
  if (!g_ovl_ok) {
    g_ovl_tw = g_ovl_th = 0; // Retry allocation on the next upload.
    return false;
  }
  g_ovl_vis = true;
  g_ovl_x = x; g_ovl_y = y;
  g_ovl_w = w; g_ovl_h = h;
  return true;
}
void gp_render(bool cur_visible, int cx, int cy, bool badge, const SDL_Rect &ring, uint16_t ring_c, const SDL_Rect &fill, uint16_t fill_c,
               int tr_n, const SDL_Rect *tr, uint16_t tr_c, int mk_n, const SDL_Rect *mk, const uint16_t *mk_c) {
  if (!g_ctx) return;
  viewport();
  if (g_vw != g_dw || g_vh != g_dh) { gl.glViewport(0, 0, g_dw, g_dh); gl.glClearColor(0, 0, 0, 1); gl.glClear(GL_COLOR_BUFFER_BIT); } // letterbox bars
  gl.glViewport(g_vx, g_vy, g_vw, g_vh);
  gl.glActiveTexture(GL_TEXTURE0);
  if (gp_has_frame()) {
    gl.glUseProgram(g_prog_frame); gl.glUniform1i(g_u_tex[0], 0); gl.glBindTexture(GL_TEXTURE_2D, g_tex);
    gl.glUniform4f(g_u_crt, g_crt ? 0.16f : 0.0f, (float)g_lh, 0.f, 0.f);
    dst(0, 0, 0, (float)g_lw, (float)g_lh); quad(0, 0, 0, 1, 1);
  }
  if (badge) {
    SDL_Rect frame{ring.x - 1, ring.y - 1, ring.w + 2, ring.h + 2};
    gl.glEnable(GL_SCISSOR_TEST); square(frame, 0x1082); square(ring, ring_c); square(fill, fill_c); gl.glDisable(GL_SCISSOR_TEST);
  }
  if (tr_n > 0 && tr) { gl.glEnable(GL_SCISSOR_TEST); for (int i = 0; i < tr_n; ++i) square(tr[i], tr_c); gl.glDisable(GL_SCISSOR_TEST); } // I-4 touch ring
  if (mk_n > 0 && mk && mk_c) { // CO-10-Rest co-op marks: one scissored fill per rect, colour per rect
    gl.glEnable(GL_SCISSOR_TEST);
    for (int i = 0; i < mk_n; ++i) square(mk[i], mk_c[i]);
    gl.glDisable(GL_SCISSOR_TEST);
  }
  if (g_ovl_vis && g_ovl_ok && g_ovl && g_ovl_w > 0 && g_ovl_h > 0) {
    gl.glUseProgram(g_prog_cur); gl.glUniform1i(g_u_tex[1], 0); gl.glBindTexture(GL_TEXTURE_2D, g_ovl); gl.glEnable(GL_BLEND);
    gl.glUniform4f(g_u_cur_bounds, 0, 0, 1, 1);
    dst(1, (float)g_ovl_x, (float)g_ovl_y, (float)g_ovl_w, (float)g_ovl_h); quad(1, 0, 0, 1, 1);
    gl.glDisable(GL_BLEND);
  }
  if (cur_visible && g_cur_ok && g_cur_tw > 0) {
    gl.glUseProgram(g_prog_cur); gl.glUniform1i(g_u_tex[1], 0); gl.glBindTexture(GL_TEXTURE_2D, g_cur); gl.glEnable(GL_BLEND);
    gl.glUniform4f(g_u_cur_bounds, 0.5f / g_cur_tw, 0.5f / g_cur_th,
                   (g_cw - 0.5f) / g_cur_tw, (g_ch - 0.5f) / g_cur_th);
    dst(1, (float)cx, (float)cy, (float)g_cw, (float)g_ch); quad(1, 0, 0, (float)g_cw / g_cur_tw, (float)g_ch / g_cur_th);
    gl.glDisable(GL_BLEND);
  }
  if (!g_readback.empty()) { // test evidence: what the GPU actually drew (letterbox, colours, cursor), before the swap
    int dw = 0, dh = 0; SDL_GL_GetDrawableSize(g_win, &dw, &dh);
    std::vector<uint8_t> px((size_t)dw * dh * 4), flip(px.size());
    gl.glPixelStorei(GL_PACK_ALIGNMENT, 1); gl.glReadPixels(0, 0, dw, dh, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    for (int y = 0; y < dh; ++y) memcpy(&flip[(size_t)y * dw * 4], &px[(size_t)(dh - 1 - y) * dw * 4], (size_t)dw * 4);
    SDL_Surface *s = SDL_CreateRGBSurfaceWithFormatFrom(flip.data(), dw, dh, 32, dw * 4, SDL_PIXELFORMAT_ABGR8888);
    if (s && SDL_SaveBMP(s, g_readback.c_str()) == 0) fprintf(stderr, "[ja2n] gl readback %s (%dx%d)\n", g_readback.c_str(), dw, dh);
    else fprintf(stderr, "[ja2n] gl readback %s failed: %s\n", g_readback.c_str(), SDL_GetError());
    if (s) SDL_FreeSurface(s);
    g_readback.clear();
  }
  SDL_GL_SwapWindow(g_win);
}
void gp_read_back(const char *path) { g_readback = path ? path : ""; }
void gp_window_to_logical(int wx, int wy, int *lx, int *ly) {
  int ww = 0, wh = 0; SDL_GetWindowSize(g_win, &ww, &wh); if (ww <= 0 || wh <= 0) { *lx = wx; *ly = wy; return; }
  if (!g_vw) viewport();
  double px = (double)wx * g_dw / ww, py = (double)wy * g_dh / wh; // window units -> drawable pixels (HiDPI)
  int x = (int)((px - g_vx) * g_lw / g_vw), y = (int)((py - (g_dh - g_vy - g_vh)) * g_lh / g_vh);
  *lx = std::max(0, std::min(g_lw - 1, x)); *ly = std::max(0, std::min(g_lh - 1, y));
}
void gp_logical_to_window(int lx, int ly, int *wx, int *wy) {
  int ww = 0, wh = 0; SDL_GetWindowSize(g_win, &ww, &wh); if (!g_vw) viewport();
  if (g_dw <= 0 || g_dh <= 0) { *wx = lx; *wy = ly; return; }
  double px = g_vx + ((double)lx + 0.5) * g_vw / g_lw, py = (g_dh - g_vy - g_vh) + ((double)ly + 0.5) * g_vh / g_lh;
  *wx = (int)(px * ww / g_dw); *wy = (int)(py * wh / g_dh);
}
#endif
#endif
