// gles_present.cpp - direct GLES2 presenter, see gles_present.h. Own code.
#ifdef JA2_SDL
#include "gles_present.h"
#include "xbr_gl.h"
#if defined(__APPLE__) || defined(_WIN32)
#include <SDL_opengl.h>
#else
#include <SDL_opengles2.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>
#include <array>

namespace {
struct SideTextures {
  std::array<GLuint, 2> texture{};
  std::array<Ja2SideRect, 2> rect{};
  uint64_t generation[2]{};
  bool visible = false, uploaded = false;
} g_side;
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
#define GP_FBO_FUNCS(X) \
  X(void, glGenFramebuffers, (GLsizei, GLuint *)) X(void, glDeleteFramebuffers, (GLsizei, const GLuint *)) \
  X(void, glBindFramebuffer, (GLenum, GLuint)) X(GLenum, glCheckFramebufferStatus, (GLenum)) \
  X(void, glFramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint))
struct Gl {
#define X(ret, name, args) ret (APIENTRY *name) args;
  GP_FUNCS(X)
  GP_FBO_FUNCS(X)
#undef X
} gl;

SDL_Window *g_win = nullptr;
SDL_GLContext g_ctx = nullptr;
GLuint g_prog_frame = 0, g_prog_plain = 0, g_prog_cur = 0, g_vbo = 0, g_tex = 0, g_cur = 0;
GLuint g_ovl = 0;
struct OutputEffects {
  GLuint target = 0, texture = 0;
  int width = 0, height = 0;
  bool requested_curve = false, active_curve = false, ready = false;
  bool reported_unavailable = false;
} g_effects;
Ja2Xbr *g_xbr = nullptr;
bool g_xbr_tried = false, g_xbr_active = false;
int g_ovl_tw = 0, g_ovl_th = 0, g_ovl_w = 0, g_ovl_h = 0, g_ovl_x = 0, g_ovl_y = 0;
bool g_ovl_ok = false, g_ovl_vis = false;
GLint g_u_dst[3], g_u_src[3], g_u_tex[3];
GLint g_u_cur_bounds, g_u_crt, g_u_scan_rect;
int g_lw = 640, g_lh = 480, g_tw = 0, g_th = 0, g_cw = 0, g_ch = 0, g_cur_tw = 0, g_cur_th = 0;
bool g_linear = true, g_cur_ok = false, g_stretch = false, g_integer_scale = false, g_crt = false;
std::string g_readback; // test hook: the next gp_render saves the drawable here (gp_read_back)
// letterboxed viewport in drawable pixels (GL origin bottom-left), refreshed every render
int g_dw = 0, g_dh = 0, g_vx = 0, g_vy = 0, g_vw = 0, g_vh = 0;

#define V_UV_DECL \
  "#ifdef GL_ES\n#ifdef GL_FRAGMENT_PRECISION_HIGH\nvarying highp vec2 v_uv;\n" \
  "#else\nvarying mediump vec2 v_uv;\n#endif\n#else\nvarying vec2 v_uv;\n#endif\n"

const char *kVs =
  "attribute vec2 a_p;\n"
  "uniform vec4 u_dst; uniform vec4 u_src;\n" // dst: NDC x, y, w, h; src: uv x, y, w, h
  V_UV_DECL
  "void main() { v_uv = u_src.xy + a_p * u_src.zw; gl_Position = vec4(u_dst.xy + a_p * u_dst.zw, 0.0, 1.0); }\n";
const char *kFsPlain =
  "#ifdef GL_ES\nprecision mediump float;\n#endif\n" V_UV_DECL
  "uniform sampler2D u_tex;\n"
  "void main() { gl_FragColor = texture2D(u_tex, v_uv); }\n";
const char *kFsFrame = // RGB565 texture: opaque
  "#ifdef GL_ES\n#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\n"
  "#else\nprecision mediump float;\n#endif\n#endif\n"
  V_UV_DECL "uniform sampler2D u_tex; uniform vec4 u_crt; uniform vec4 u_scan_rect;\n"
  "void main() { vec2 sample_uv = v_uv; float screen = 1.0;\n"
  "  if (u_crt.z > 0.0) {\n"
  "    vec2 p = v_uv * 2.0 - 1.0;\n"
  "    vec2 q = p * (1.0 + u_crt.z * p.yx * p.yx);\n"
  "    sample_uv = q * 0.5 + 0.5;\n"
  "    vec2 edge = 1.0 - abs(q);\n"
  "    screen = smoothstep(0.0, u_crt.w, min(edge.x, edge.y));\n"
  "  }\n"
  "  vec3 rgb = texture2D(u_tex, sample_uv).rgb;\n"
  "  if (u_crt.x > 0.0 && all(greaterThanEqual(sample_uv, u_scan_rect.xy)) &&\n"
  "      all(lessThanEqual(sample_uv, u_scan_rect.xy + u_scan_rect.zw))) {\n"
  "    float y = (sample_uv.y - u_scan_rect.y) / u_scan_rect.w;\n"
  "    rgb *= 1.0 - u_crt.x * (0.5 - 0.5 * cos((y * u_crt.y - 0.25) * 6.2831853));\n"
  "  }\n"
  "  gl_FragColor = vec4(rgb * screen, 1.0); }\n";
const char *kFsCursor = // ARGB8888 little-endian = bytes B,G,R,A uploaded as RGBA: swizzle back
  "#ifdef GL_ES\nprecision mediump float;\n#endif\n" V_UV_DECL
  "uniform sampler2D u_tex; uniform vec4 u_bounds;\n"
  "void main() { gl_FragColor = texture2D(u_tex, clamp(v_uv, u_bounds.xy, u_bounds.zw)).bgra; }\n";
#undef V_UV_DECL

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
  if (i == 0) {
    g_u_crt = gl.glGetUniformLocation(p, "u_crt");
    g_u_scan_rect = gl.glGetUniformLocation(p, "u_scan_rect");
  }
  if (i == 1) g_u_cur_bounds = gl.glGetUniformLocation(p, "u_bounds");
  return p;
}
void tex_params(bool linear) {
  GLint f = linear ? GL_LINEAR : GL_NEAREST;
  gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f); gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
  gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
void set_viewport(const Ja2SideLayout &layout) {
  g_dw = layout.drawable_w; g_dh = layout.drawable_h;
  g_vx = layout.game.x; g_vy = g_dh - layout.game.y - layout.game.h;
  g_vw = layout.game.w; g_vh = layout.game.h;
}
void viewport() {
  int width = 0, height = 0;
  SDL_GL_GetDrawableSize(g_win, &width, &height);
  if (width <= 0 || height <= 0) { width = g_lw; height = g_lh; }
  set_viewport(ja2_side_layout(width, height, width, height, g_lw, g_lh, !g_stretch, g_integer_scale, false));
}
// logical rect -> NDC inside the viewport (logical y grows downwards)
void dst(int i, Ja2SideRect source, float x, float y, float w, float h) {
  gl.glUniform4f(g_u_dst[i], -1.f + 2.f * (x - source.x) / source.w, 1.f - 2.f * (y - source.y + h) / source.h,
                 2.f * w / source.w, 2.f * h / source.h);
}
void quad(int i, float u, float v, float du, float dv) { gl.glUniform4f(g_u_src[i], u, v + dv, du, -dv); gl.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); }
void square(Ja2SideRect source, const SDL_Rect &r, uint16_t c) { // badge: scissored clear in drawable pixels
  const int left = std::max(source.x, r.x), right = std::min(source.x + source.w, r.x + r.w);
  const int top = std::max(source.y, r.y), bottom = std::min(source.y + source.h, r.y + r.h);
  if (right <= left || bottom <= top) return;
  const int x0 = g_vx + (int)((long)(left - source.x) * g_vw / source.w);
  const int x1 = g_vx + (int)((long)(right - source.x) * g_vw / source.w);
  const int y0 = g_vy + g_vh - (int)((long)(bottom - source.y) * g_vh / source.h);
  const int y1 = g_vy + g_vh - (int)((long)(top - source.y) * g_vh / source.h);
  gl.glScissor(x0, y0, std::min(g_vx + g_vw - x0, std::max(1, x1 - x0)),
               std::min(g_vy + g_vh - y0, std::max(1, y1 - y0)));
  gl.glClearColor((c >> 11) / 31.f, ((c >> 5) & 63) / 63.f, (c & 31) / 31.f, 1.f); gl.glClear(GL_COLOR_BUFFER_BIT);
}

bool bind_output_effects()
{
  if (!gl.glGenFramebuffers || !gl.glDeleteFramebuffers || !gl.glBindFramebuffer ||
      !gl.glCheckFramebufferStatus || !gl.glFramebufferTexture2D || g_dw <= 0 || g_dh <= 0)
    return false;
  if (g_effects.width != g_dw || g_effects.height != g_dh) {
    g_effects.width = 0;
    g_effects.height = 0;
    g_effects.ready = false;
    while (gl.glGetError() != GL_NO_ERROR) {}
    if (!g_effects.target) gl.glGenFramebuffers(1, &g_effects.target);
    if (!g_effects.texture) gl.glGenTextures(1, &g_effects.texture);
    if (!g_effects.target || !g_effects.texture) {
      gl.glBindFramebuffer(GL_FRAMEBUFFER, 0);
      return false;
    }
    gl.glBindFramebuffer(GL_FRAMEBUFFER, g_effects.target);
    gl.glBindTexture(GL_TEXTURE_2D, g_effects.texture);
    tex_params(true);
    gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, g_dw, g_dh, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    gl.glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_effects.texture, 0);
    const GLenum error = gl.glGetError();
    const GLenum status = gl.glCheckFramebufferStatus(GL_FRAMEBUFFER);
    gl.glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (error != GL_NO_ERROR || status != GL_FRAMEBUFFER_COMPLETE)
      return false;
    g_effects.width = g_dw;
    g_effects.height = g_dh;
    g_effects.ready = true;
  }
  if (!g_effects.ready)
    return false;
  gl.glBindFramebuffer(GL_FRAMEBUFFER, g_effects.target);
  return true;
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
#define X(ret, name, args) \
  gl.name = (ret (APIENTRY *) args)SDL_GL_GetProcAddress(#name); \
  if (!gl.name) gl.name = (ret (APIENTRY *) args)SDL_GL_GetProcAddress(#name "EXT");
  GP_FBO_FUNCS(X)
#undef X
  if (ok) {
    g_prog_frame = program(kFsFrame, 0); g_prog_cur = program(kFsCursor, 1); g_prog_plain = program(kFsPlain, 2);
    ok = g_prog_frame && g_prog_cur && g_prog_plain;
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
  fprintf(stderr, "[ja2n] renderer %s (%s; %s), texture RGB565 (direct), scale %s, vsync %s, integer_scale %s, crt %s\n",
          vn && !strncmp(vn, "OpenGL ES", 9) ? "gles2-direct" : "opengl-direct", rn ? rn : "?", vn ? vn : "?", linear ? "linear" : "nearest", sw ? "on" : "off",
          integer_scale ? "on" : "off", crt ? "on" : "off");
  return true;
}
bool gp_prepare_xbr() {
  if (g_ctx && !g_xbr_tried) {
    g_xbr_tried = true;
    g_xbr = ja2n_xbr_create();
  }
  return g_xbr != nullptr;
}
void gp_set_visual(bool linear, bool stretch, bool integer_scale, bool crt, bool xbr) {
  g_xbr_active = xbr && g_xbr;
  g_linear = linear; g_stretch = stretch; g_integer_scale = integer_scale; g_crt = crt;
  if (!g_ctx) return;
  gl.glActiveTexture(GL_TEXTURE0);
  if (g_tex) { gl.glBindTexture(GL_TEXTURE_2D, g_tex); tex_params(g_linear); }
  if (g_cur) { gl.glBindTexture(GL_TEXTURE_2D, g_cur); tex_params(g_linear); }
  viewport();
}
void gp_set_monitor_curve(bool enabled) { g_effects.requested_curve = enabled; }
bool gp_monitor_curve_active() { return g_effects.active_curve; }

void gp_shutdown() {
  if (g_ctx) {
    ja2n_xbr_destroy(g_xbr);
    if (g_effects.target && gl.glDeleteFramebuffers) gl.glDeleteFramebuffers(1, &g_effects.target);
    if (g_effects.texture && gl.glDeleteTextures) gl.glDeleteTextures(1, &g_effects.texture);
    if (gl.glDeleteTextures) { if (g_tex) gl.glDeleteTextures(1, &g_tex); if (g_cur) gl.glDeleteTextures(1, &g_cur); }
    if (gl.glDeleteTextures && g_ovl) gl.glDeleteTextures(1, &g_ovl);
    if (gl.glDeleteTextures) gl.glDeleteTextures(2, g_side.texture.data());
    if (gl.glDeleteBuffers && g_vbo) gl.glDeleteBuffers(1, &g_vbo);
    if (gl.glDeleteProgram) { if (g_prog_frame) gl.glDeleteProgram(g_prog_frame); if (g_prog_cur) gl.glDeleteProgram(g_prog_cur); if (g_prog_plain) gl.glDeleteProgram(g_prog_plain); }
    SDL_GL_DeleteContext(g_ctx);
  }
  g_xbr = nullptr; g_xbr_tried = g_xbr_active = false;
  g_ctx = nullptr; g_tex = g_cur = g_vbo = g_prog_frame = g_prog_plain = g_prog_cur = 0; g_tw = g_th = g_cur_tw = g_cur_th = 0; g_cur_ok = false; g_stretch = false;
  g_ovl = 0; g_ovl_tw = g_ovl_th = g_ovl_w = g_ovl_h = g_ovl_x = g_ovl_y = 0;
  g_ovl_ok = g_ovl_vis = false;
  g_side = {};
  g_effects = {};
}
bool gp_has_frame() { return g_ctx && g_tex && g_tw > 0; }
void gp_logical_size(int *lw, int *lh) { *lw = g_lw; *lh = g_lh; }

bool gp_upload(const uint16_t *px, int w, int h, int, int dy, int dw, int dh) {
  if (!g_ctx) return false;
  if (!g_tex || w != g_tw || h != g_th) {
    while (gl.glGetError() != GL_NO_ERROR) {}
    if (!g_tex) gl.glGenTextures(1, &g_tex);
    gl.glBindTexture(GL_TEXTURE_2D, g_tex); tex_params(g_linear);
    gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, px); // NPOT ok: clamp + no mipmaps
    if (gl.glGetError() != GL_NO_ERROR) { fprintf(stderr, "[ja2n] gles2-direct: texture %dx%d failed\n", w, h); g_tw = g_th = 0; return false; }
    g_tw = w; g_th = h; g_lw = w; g_lh = h;
    fprintf(stderr, "[ja2n] texture RGB565 (direct, gles2) %dx%d\n", w, h);
    return true;
  }
  if (dw <= 0 || dh <= 0) return true;
  if (dy < 0 || dy > g_th || dh > g_th - dy) { g_tw = g_th = 0; return false; }
  // GLES2 has no GL_UNPACK_ROW_LENGTH: upload the full-width band of the dirty rows (contiguous in px)
  while (gl.glGetError() != GL_NO_ERROR) {}
  gl.glBindTexture(GL_TEXTURE_2D, g_tex);
  gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, dy, w, dh, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, px + (size_t)dy * w);
  if (gl.glGetError() != GL_NO_ERROR) {
    static bool logged = false;
    if (!logged) { fprintf(stderr, "[ja2n] gles2-direct: texture update failed\n"); logged = true; }
    g_tw = g_th = 0;
    return false;
  }
  return true;
}
void gp_cursor(const uint32_t *argb, int w, int h) {
  if (!g_ctx || w <= 0 || h <= 0) return;
  while (gl.glGetError() != GL_NO_ERROR) {}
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
  if (!g_cur_ok) g_cur_tw = g_cur_th = 0;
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
bool gp_side_fields(const Ja2SideLayout &layout, const Ja2SideFrame *frame) {
  g_side.visible = false;
  if (!frame || !g_ctx) return false;
  const std::array<Ja2SideRect, 2> rect{layout.left, layout.right};
  for (unsigned i = 0; i < rect.size(); ++i) {
    const bool full = !g_side.uploaded || rect[i].w != g_side.rect[i].w || rect[i].h != g_side.rect[i].h;
    if (!full && g_side.generation[i] == frame->side_generation[i]) continue;
    while (gl.glGetError() != GL_NO_ERROR) {}
    gl.glActiveTexture(GL_TEXTURE0);
    if (!g_side.texture[0]) gl.glGenTextures(2, g_side.texture.data());
    gl.glBindTexture(GL_TEXTURE_2D, g_side.texture[i]);
    if (full) {
      tex_params(false);
      gl.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, rect[i].w, rect[i].h, 0, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, frame->pixels[i]);
    } else {
      bool whole = frame->side_generation[i] - g_side.generation[i] != 1;
      int y = whole ? 0 : frame->dirty_y[i], h = whole ? rect[i].h : frame->dirty_h[i];
      if (y < 0 || h <= 0 || y > rect[i].h || h > rect[i].h - y) { y = 0; h = rect[i].h; }
      gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, rect[i].w, h, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, frame->pixels[i] + (size_t)y * rect[i].w);
    }
    if (gl.glGetError() != GL_NO_ERROR) {
      g_side.uploaded = false;
      g_side.rect = {};
      return false;
    }
  }
  for (unsigned i = 0; i < rect.size(); ++i) g_side.generation[i] = frame->side_generation[i];
  g_side.uploaded = true;
  g_side.rect = rect;
  g_side.visible = true;
  return true;
}

void gp_render(const Ja2SideLayout &layout, bool cur_visible, int cx, int cy, bool badge, const SDL_Rect &ring, uint16_t ring_c, const SDL_Rect &fill, uint16_t fill_c,
               int tr_n, const SDL_Rect *tr, uint16_t tr_c, int mk_n, const SDL_Rect *mk, const uint16_t *mk_c) {
  if (!g_ctx) return;
  const bool explicit_view = layout.game.w && layout.game.h;
  if (explicit_view) set_viewport(layout);
  else viewport();
  const Ja2SideRect source = explicit_view ? layout.source : Ja2SideRect{0, 0, g_lw, g_lh};
  const bool xbr_scanlines = g_xbr_active && g_crt;
  const bool output_effects = (g_effects.requested_curve || xbr_scanlines) && bind_output_effects();
  const bool active_curve = output_effects && g_effects.requested_curve;
  if (active_curve != g_effects.active_curve)
    fprintf(stderr, "[ja2n] arcade curve %s\n", active_curve ? "on" : "off");
  if ((g_effects.requested_curve || xbr_scanlines) && !output_effects && !g_effects.reported_unavailable) {
    fprintf(stderr, "[ja2n] direct output effects unavailable\n");
    g_effects.reported_unavailable = true;
  }
  g_effects.active_curve = active_curve;
  gl.glClearColor(0, 0, 0, 1); gl.glClear(GL_COLOR_BUFFER_BIT);
  gl.glActiveTexture(GL_TEXTURE0);
  if (g_side.visible) {
    gl.glUseProgram(g_prog_plain);
    gl.glUniform1i(g_u_tex[2], 0);
    for (unsigned i = 0; i < g_side.rect.size(); ++i) {
      const auto &r = g_side.rect[i];
      gl.glViewport(r.x, g_dh - r.y - r.h, r.w, r.h);
      gl.glBindTexture(GL_TEXTURE_2D, g_side.texture[i]);
      gl.glUniform4f(g_u_dst[2], -1.f, -1.f, 2.f, 2.f);
      quad(2, 0, 0, 1, 1);
    }
  }
  gl.glViewport(g_vx, g_vy, g_vw, g_vh);
  const bool have_frame = gp_has_frame();
  if (have_frame) gl.glBindTexture(GL_TEXTURE_2D, g_tex);
  if (have_frame && g_xbr_active) {
    // Keep xBR's texel offsets in the original texture by transforming the quad instead of the UVs.
    const float transform[16] = {
        (float)g_lw / source.w, 0, 0, 0,
        0, (float)g_lh / source.h, 0, 0,
        0, 0, 1, 0,
        (float)(g_lw - 2 * source.x - source.w) / source.w,
        (float)(2 * source.y + source.h - g_lh) / source.h, 0, 1,
    };
    ja2n_xbr_draw(g_xbr, g_tw, g_th, transform);
    gl.glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
    gl.glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
  } else if (have_frame) {
    const int shader_index = g_crt ? 0 : 2;
    gl.glUseProgram(g_crt ? g_prog_frame : g_prog_plain); gl.glUniform1i(g_u_tex[shader_index], 0);
    if (g_crt) {
      gl.glUniform4f(g_u_crt, 0.16f, (float)g_lh, 0.f, 0.f);
      gl.glUniform4f(g_u_scan_rect, 0.f, 0.f, 1.f, 1.f);
    }
    dst(shader_index, source, 0, 0, (float)g_lw, (float)g_lh); quad(shader_index, 0, 0, 1, 1);
  }
  if (badge) {
    SDL_Rect frame{ring.x - 1, ring.y - 1, ring.w + 2, ring.h + 2};
    gl.glEnable(GL_SCISSOR_TEST); square(source, frame, 0x1082); square(source, ring, ring_c); square(source, fill, fill_c); gl.glDisable(GL_SCISSOR_TEST);
  }
  if (tr_n > 0 && tr) { gl.glEnable(GL_SCISSOR_TEST); for (int i = 0; i < tr_n; ++i) square(source, tr[i], tr_c); gl.glDisable(GL_SCISSOR_TEST); } // I-4 touch ring
  if (mk_n > 0 && mk && mk_c) { // CO-10-Rest co-op marks: one scissored fill per rect, colour per rect
    gl.glEnable(GL_SCISSOR_TEST);
    for (int i = 0; i < mk_n; ++i) square(source, mk[i], mk_c[i]);
    gl.glDisable(GL_SCISSOR_TEST);
  }
  if (g_ovl_vis && g_ovl_ok && g_ovl && g_ovl_w > 0 && g_ovl_h > 0) {
    gl.glUseProgram(g_prog_cur); gl.glUniform1i(g_u_tex[1], 0); gl.glBindTexture(GL_TEXTURE_2D, g_ovl); gl.glEnable(GL_BLEND);
    gl.glUniform4f(g_u_cur_bounds, 0, 0, 1, 1);
    dst(1, source, (float)g_ovl_x, (float)g_ovl_y, (float)g_ovl_w, (float)g_ovl_h); quad(1, 0, 0, 1, 1);
    gl.glDisable(GL_BLEND);
  }
  if (cur_visible && g_cur_ok && g_cur_tw > 0) {
    gl.glUseProgram(g_prog_cur); gl.glUniform1i(g_u_tex[1], 0); gl.glBindTexture(GL_TEXTURE_2D, g_cur); gl.glEnable(GL_BLEND);
    gl.glUniform4f(g_u_cur_bounds, 0.5f / g_cur_tw, 0.5f / g_cur_th,
                   (g_cw - 0.5f) / g_cur_tw, (g_ch - 0.5f) / g_cur_th);
    dst(1, source, (float)cx, (float)cy, (float)g_cw, (float)g_ch); quad(1, 0, 0, (float)g_cw / g_cur_tw, (float)g_ch / g_cur_th);
    gl.glDisable(GL_BLEND);
  }
  if (output_effects) {
    gl.glBindFramebuffer(GL_FRAMEBUFFER, 0);
    gl.glViewport(0, 0, g_dw, g_dh);
    gl.glUseProgram(g_prog_frame);
    gl.glUniform1i(g_u_tex[0], 0);
    gl.glUniform4f(g_u_crt, xbr_scanlines ? 0.16f : 0.f, (float)source.h,
                   g_effects.active_curve ? JA2_MONITOR_CURVE : 0.f, 0.0040f);
    gl.glUniform4f(g_u_scan_rect, (float)g_vx / g_dw, (float)g_vy / g_dh,
                   (float)g_vw / g_dw, (float)g_vh / g_dh);
    gl.glBindTexture(GL_TEXTURE_2D, g_effects.texture);
    gl.glUniform4f(g_u_dst[0], -1.f, -1.f, 2.f, 2.f);
    quad(0, 0, 1, 1, -1);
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
