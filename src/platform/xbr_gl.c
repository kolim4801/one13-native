// Hyllian's shader source and its permissive license are in Shaders/xbr.
#include "xbr_gl.h"

#if defined(__APPLE__) || defined(_WIN32)
#include <SDL_opengl.h>
#else
#include <SDL_opengles2.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char upstream[] =
#include "xbr-lv2-noblend.inc"
;

#define SHADER_PROCS(X) \
    X(void, glAttachShader, (GLuint, GLuint)) \
    X(void, glBindAttribLocation, (GLuint, GLuint, const GLchar *)) \
    X(void, glBindBuffer, (GLenum, GLuint)) \
    X(void, glBufferData, (GLenum, GLsizeiptr, const void *, GLenum)) \
    X(void, glCompileShader, (GLuint)) \
    X(GLuint, glCreateProgram, (void)) \
    X(GLuint, glCreateShader, (GLenum)) \
    X(void, glDeleteBuffers, (GLsizei, const GLuint *)) \
    X(void, glDeleteProgram, (GLuint)) \
    X(void, glDeleteShader, (GLuint)) \
    X(void, glDisableVertexAttribArray, (GLuint)) \
    X(void, glDrawArrays, (GLenum, GLint, GLsizei)) \
    X(void, glEnableVertexAttribArray, (GLuint)) \
    X(void, glGenBuffers, (GLsizei, GLuint *)) \
    X(GLenum, glGetError, (void)) \
    X(void, glGetProgramInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *)) \
    X(void, glGetProgramiv, (GLuint, GLenum, GLint *)) \
    X(void, glGetShaderInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *)) \
    X(void, glGetShaderiv, (GLuint, GLenum, GLint *)) \
    X(const GLubyte *, glGetString, (GLenum)) \
    X(GLint, glGetUniformLocation, (GLuint, const GLchar *)) \
    X(void, glLinkProgram, (GLuint)) \
    X(void, glShaderSource, (GLuint, GLsizei, const GLchar *const *, const GLint *)) \
    X(void, glUniform1i, (GLint, GLint)) \
    X(void, glUniform2f, (GLint, GLfloat, GLfloat)) \
    X(void, glUniformMatrix4fv, (GLint, GLsizei, GLboolean, const GLfloat *)) \
    X(void, glUseProgram, (GLuint)) \
    X(void, glVertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void *))

struct Ja2Xbr {
#define DECLARE(result, name, args) result (APIENTRY *name) args;
    SHADER_PROCS(DECLARE)
#undef DECLARE
    GLuint program, vbo;
    GLint sampler, size, mvp;
};

void ja2n_xbr_context_attributes(bool xbr)
{
#if defined(__APPLE__) || defined(_WIN32)
    (void)xbr;
    // The macOS legacy profile exposes GLSL 1.20. The shader supplies a
    // vertex/fragment compatibility branch for GLSL versions below 1.30.
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, xbr ? 3 : 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#endif
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
}

static GLuint compile(Ja2Xbr *gl, GLenum type, const char *version)
{
    const bool vertex = type == GL_VERTEX_SHADER;
    const char *preamble = vertex ? "#define VERTEX\n" : "#define FRAGMENT\n#define main xbr_main\n";
    // Preserve the original RGB output. The port displays an opaque frame and
    // also needs defined alpha when the launcher reads its preview back.
    const char *epilogue = vertex ? "" :
        "\n#undef main\nvoid main(void) { xbr_main(); FragColor.a = 1.0; }\n";
    const char *sources[] = {version, preamble, strchr(upstream, '\n') + 1, epilogue};
    GLuint shader = gl->glCreateShader(type);
    if (!shader) return 0;
    gl->glShaderSource(shader, 4, sources, NULL);
    gl->glCompileShader(shader);

    GLint ok = 0;
    gl->glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok) return shader;
    char log[1024] = {0};
    gl->glGetShaderInfoLog(shader, sizeof(log), NULL, log);
    fprintf(stderr, "[ja2n] xBR Lv2 No Blend %s shader: %s\n", vertex ? "vertex" : "fragment", log);
    gl->glDeleteShader(shader);
    return 0;
}

Ja2Xbr *ja2n_xbr_create(void)
{
    if (SDL_getenv("JA2N_TEST_XBR_FAIL")) return NULL;
    Ja2Xbr *gl = calloc(1, sizeof(*gl));
    if (!gl) return NULL;
#define LOAD(result, name, args) \
    gl->name = (result (APIENTRY *)args)SDL_GL_GetProcAddress(#name); \
    if (!gl->name) goto fail;
    SHADER_PROCS(LOAD)
#undef LOAD

    const char *version_string = (const char *)gl->glGetString(GL_VERSION);
    if (!version_string) goto fail;
    const char *version = "#version 120\n";
    if (strncmp(version_string, "OpenGL ES ", 10) == 0) {
        if (atoi(version_string + 10) < 3) goto fail; // non-square matrices require GLSL ES 3.00
        // The upstream ES 3 branch declares the fragment output before its
        // default precision statement. Establish the same precision up front.
        version = "#version 300 es\nprecision highp float;\n";
    }

    GLuint vertex = compile(gl, GL_VERTEX_SHADER, version);
    GLuint fragment = vertex ? compile(gl, GL_FRAGMENT_SHADER, version) : 0;
    if (fragment) {
        gl->program = gl->glCreateProgram();
        if (gl->program) {
            gl->glAttachShader(gl->program, vertex);
            gl->glAttachShader(gl->program, fragment);
            gl->glBindAttribLocation(gl->program, 0, "VertexCoord");
            gl->glBindAttribLocation(gl->program, 1, "TexCoord");
            gl->glLinkProgram(gl->program);
        }
        gl->glDeleteShader(fragment);
    }
    if (vertex) gl->glDeleteShader(vertex);
    if (!gl->program) goto fail;

    GLint linked = 0;
    gl->glGetProgramiv(gl->program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024] = {0};
        gl->glGetProgramInfoLog(gl->program, sizeof(log), NULL, log);
        fprintf(stderr, "[ja2n] xBR Lv2 No Blend link: %s\n", log);
        goto fail;
    }

    gl->sampler = gl->glGetUniformLocation(gl->program, "decal");
    gl->size = gl->glGetUniformLocation(gl->program, "TextureSize");
    gl->mvp = gl->glGetUniformLocation(gl->program, "MVPMatrix");

    // Interleaved clip-space vertex and source UV. In GL the bottom of the
    // viewport is at -1, while the first row of the game texture is the top.
    static const GLfloat corners[] = {
        -1, -1, 0, 1,   1, -1, 1, 1,
        -1,  1, 0, 0,   1,  1, 1, 0,
    };
    gl->glGenBuffers(1, &gl->vbo);
    if (!gl->vbo) goto fail;
    gl->glBindBuffer(GL_ARRAY_BUFFER, gl->vbo);
    gl->glBufferData(GL_ARRAY_BUFFER, sizeof(corners), corners, GL_STATIC_DRAW);
    if (gl->glGetError() != GL_NO_ERROR) goto fail;
    return gl;

fail:
    ja2n_xbr_destroy(gl);
    return NULL;
}

void ja2n_xbr_draw(const Ja2Xbr *gl, int source_w, int source_h, const float *transform)
{
    static const GLfloat identity[] = {
        1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 0,  0, 0, 0, 1,
    };
    gl->glUseProgram(gl->program);
    gl->glUniform1i(gl->sampler, 0);
    gl->glUniform2f(gl->size, (float)source_w, (float)source_h);
    gl->glUniformMatrix4fv(gl->mvp, 1, GL_FALSE, transform ? transform : identity);
    gl->glBindBuffer(GL_ARRAY_BUFFER, gl->vbo);
    gl->glEnableVertexAttribArray(0);
    gl->glEnableVertexAttribArray(1);
    gl->glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), NULL);
    gl->glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (const void *)(2 * sizeof(GLfloat)));
    gl->glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    gl->glDisableVertexAttribArray(1);
}

void ja2n_xbr_destroy(Ja2Xbr *gl)
{
    if (!gl) return;
    if (gl->vbo) gl->glDeleteBuffers(1, &gl->vbo);
    if (gl->program) gl->glDeleteProgram(gl->program);
    free(gl);
}

#define PREVIEW_PROCS(X) \
    X(void, glBindTexture, (GLenum, GLuint)) \
    X(void, glDeleteTextures, (GLsizei, const GLuint *)) \
    X(void, glGenTextures, (GLsizei, GLuint *)) \
    X(void, glReadPixels, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *)) \
    X(void, glTexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *)) \
    X(void, glTexParameteri, (GLenum, GLenum, GLint)) \
    X(void, glViewport, (GLint, GLint, GLsizei, GLsizei))

bool ja2n_xbr_preview(const SDL_Surface *source, SDL_Surface *const *outputs, size_t count)
{
    if (!source || source->format->format != SDL_PIXELFORMAT_RGBA32 || !count ||
        source->pitch != source->w * 4 || SDL_getenv("JA2N_TEST_XBR_FAIL")) return false;

    int w = 0, h = 0;
    for (size_t i = 0; i < count; ++i) {
        const SDL_Surface *out = outputs[i];
        if (!out || out->format->format != SDL_PIXELFORMAT_RGBA32 || out->pitch != out->w * 4)
            return false;
        if (out->w > w) w = out->w;
        if (out->h > h) h = out->h;
    }
    uint8_t *row = malloc((size_t)w * 4);
    if (!row) return false;

    SDL_Window *current_window = SDL_GL_GetCurrentWindow();
    SDL_GLContext current_context = SDL_GL_GetCurrentContext();
    ja2n_xbr_context_attributes(true);
    SDL_Window *window = SDL_CreateWindow("JA2 xBR Preview", 0, 0, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    SDL_GLContext context = window ? SDL_GL_CreateContext(window) : NULL;
    Ja2Xbr *filter = NULL;
    bool ok = false;

    if (!context) goto done;
    filter = ja2n_xbr_create();
    if (!filter) goto done;
#define LOAD(result, name, args) \
    result (APIENTRY *name) args = (result (APIENTRY *)args)SDL_GL_GetProcAddress(#name); \
    if (!name) goto done;
    PREVIEW_PROCS(LOAD)
#undef LOAD

    GLuint texture = 0;
    glGenTextures(1, &texture);
    if (!texture) goto done;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, source->w, source->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, source->pixels);

    int dw = 0, dh = 0;
    SDL_GL_GetDrawableSize(window, &dw, &dh);
    if (dw >= w && dh >= h && filter->glGetError() == GL_NO_ERROR) {
        for (size_t i = 0; i < count; ++i) {
            SDL_Surface *out = outputs[i];
            glViewport(0, 0, out->w, out->h);
            ja2n_xbr_draw(filter, source->w, source->h, NULL);
            glReadPixels(0, 0, out->w, out->h, GL_RGBA, GL_UNSIGNED_BYTE, out->pixels);
            for (int y = 0; y < out->h / 2; ++y) {
                uint8_t *top = (uint8_t *)out->pixels + (size_t)y * out->pitch;
                uint8_t *bottom = (uint8_t *)out->pixels + (size_t)(out->h - 1 - y) * out->pitch;
                memcpy(row, top, out->pitch);
                memcpy(top, bottom, out->pitch);
                memcpy(bottom, row, out->pitch);
            }
        }
        ok = filter->glGetError() == GL_NO_ERROR;
    }
    glDeleteTextures(1, &texture);

done:
    ja2n_xbr_destroy(filter);
    if (context) SDL_GL_DeleteContext(context);
    if (window) SDL_DestroyWindow(window);
    SDL_GL_ResetAttributes();
    if (current_context && SDL_GL_MakeCurrent(current_window, current_context) != 0) ok = false;
    free(row);
    return ok;
}
