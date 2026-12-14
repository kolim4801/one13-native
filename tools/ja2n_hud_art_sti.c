/* Convert rectangular source art (PNG) into native single-image RGB565 scenery (STI). */
#include "hud_art.h"

#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned width, height;
    unsigned char *rgb;
    png_bytep *rows;
} PngImage;

static bool read_png(const char *path, PngImage *image)
{
    FILE *input = fopen(path, "rb");
    if (!input)
        return false;
    png_structp reader = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    png_infop info = reader ? png_create_info_struct(reader) : NULL;
    if (!reader || !info) {
        png_destroy_read_struct(&reader, &info, NULL);
        fclose(input);
        return false;
    }
    if (setjmp(png_jmpbuf(reader))) {
        png_destroy_read_struct(&reader, &info, NULL);
        fclose(input);
        return false;
    }

    png_init_io(reader, input);
    png_read_info(reader, info);
    const png_uint_32 width = png_get_image_width(reader, info);
    const png_uint_32 height = png_get_image_height(reader, info);
    if (!width || !height || width > 4096 || height > 4096)
        png_error(reader, "Expected dimensions no greater than 4096 by 4096");
    const int color = png_get_color_type(reader, info);
    const int bits = png_get_bit_depth(reader, info);
    if (color == PNG_COLOR_TYPE_PALETTE)
        png_set_palette_to_rgb(reader);
    if (color == PNG_COLOR_TYPE_GRAY && bits < 8)
        png_set_expand_gray_1_2_4_to_8(reader);
    if (color == PNG_COLOR_TYPE_GRAY || color == PNG_COLOR_TYPE_GRAY_ALPHA)
        png_set_gray_to_rgb(reader);
    if (bits == 16)
        png_set_strip_16(reader);
    png_set_strip_alpha(reader);
    png_set_interlace_handling(reader);
    png_read_update_info(reader, info);
    if (png_get_rowbytes(reader, info) != (size_t)width * 3)
        png_error(reader, "Could not convert source PNG to 8-bit RGB");

    image->width = width;
    image->height = height;
    image->rgb = malloc((size_t)width * height * 3);
    image->rows = malloc((size_t)height * sizeof(*image->rows));
    if (!image->rgb || !image->rows)
        png_error(reader, "PNG image allocation failed");
    for (size_t y = 0; y < height; ++y)
        image->rows[y] = image->rgb + y * width * 3;
    png_read_image(reader, image->rows);
    png_read_end(reader, info);
    png_destroy_read_struct(&reader, &info, NULL);
    return fclose(input) == 0;
}

static void write_u16(unsigned char *dst, unsigned value)
{
    dst[0] = (unsigned char)value;
    dst[1] = (unsigned char)(value >> 8);
}

static void write_u32(unsigned char *dst, uint32_t value)
{
    write_u16(dst, value & 0xffff);
    write_u16(dst + 2, value >> 16);
}

static bool write_crop(const PngImage *png, const char *dir, const char *role, const char *side,
                       const char *token, Ja2HudArtRect rect, int width, int height,
                       Ja2HudArtPack *validation)
{
    if (rect.x < 0 || rect.y < 0 || rect.width <= 0 || rect.height <= 0
        || width <= 0 || height <= 0 || width > JA2_HUD_ART_MAX_DIMENSION || height > JA2_HUD_ART_MAX_DIMENSION
        || (unsigned)rect.x >= png->width || (unsigned)rect.y >= png->height
        || (unsigned)rect.width > png->width - (unsigned)rect.x
        || (unsigned)rect.height > png->height - (unsigned)rect.y)
        return false;

    const size_t size = (size_t)width * height * 2;
    unsigned char *bytes = calloc(1, JA2_HUD_ART_STI_HEADER + size);
    if (!bytes)
        return false;

    memcpy(bytes, "STCI", 4);
    write_u32(bytes + 4, (uint32_t)size);
    write_u32(bytes + 8, (uint32_t)size);
    write_u32(bytes + 16, 4);
    write_u16(bytes + 20, (unsigned)height);
    write_u16(bytes + 22, (unsigned)width);
    write_u32(bytes + 24, 0xf800);
    write_u32(bytes + 28, 0x07e0);
    write_u32(bytes + 32, 0x001f);
    bytes[40] = 5;
    bytes[41] = 6;
    bytes[42] = 5;
    bytes[44] = 16;

    unsigned char *dst = bytes + JA2_HUD_ART_STI_HEADER;
    for (int y = 0; y < height; ++y) {
        const unsigned char *row = png->rows[rect.y + (2 * y + 1) * rect.height / (2 * height)]
            + (size_t)rect.x * 3;
        for (int x = 0; x < width; ++x, dst += 2) {
            const unsigned char *src = row + (2 * x + 1) * rect.width / (2 * width) * 3;
            unsigned r = (src[0] * 31 + 127) / 255;
            unsigned g = (src[1] * 63 + 127) / 255;
            unsigned b = (src[2] * 31 + 127) / 255;
            write_u16(dst, (r << 11) | (g << 5) | b);
        }
    }

    char filename[96];
    const int filename_size = snprintf(filename, sizeof(filename), "%s-%s-%s.sti", role, token, side);
    char path[4096];
    const int path_size = snprintf(path, sizeof(path), "%s/%s", dir, filename);
    bool ok = filename_size > 0 && (size_t)filename_size < sizeof(filename)
        && path_size > 0 && (size_t)path_size < sizeof(path)
        && ja2_hud_art_index_sti(validation, filename, bytes, JA2_HUD_ART_STI_HEADER + size);
    if (ok) {
        FILE *file = fopen(path, "wbx");
        ok = file != NULL;
        if (file) {
            ok = fwrite(bytes, 1, JA2_HUD_ART_STI_HEADER + size, file) == JA2_HUD_ART_STI_HEADER + size;
            if (fclose(file) != 0)
                ok = false;
        }
    }
    free(bytes);
    return ok;
}

static bool write_sheet(const char *dir, const char *path, const char *regions, Ja2HudArtPack *validation)
{
    PngImage image = {0};
    if (!read_png(path, &image)) {
        fprintf(stderr, "Cannot read PNG %s\n", path);
        free(image.rows);
        free(image.rgb);
        return false;
    }

    FILE *spec = fopen(regions, "r");
    bool ok = spec != NULL;
    if (!ok)
        fprintf(stderr, "Cannot open region list %s\n", regions);

    char line[256];
    unsigned number = 0;
    while (ok && fgets(line, sizeof(line), spec)) {
        ++number;
        const char *row = line + strspn(line, " \t\r\n");
        if (*row == '#' || !*row)
            continue;
        char role[10], side[6], token[64], extra;
        Ja2HudArtRect rect;
        /* Bound coordinates before multiplying or indexing. */
        const int fields = sscanf(row, "%9s %5s %63s %5d %5d %5d %5d %c",
                                  role, side, token, &rect.x, &rect.y, &rect.width, &rect.height, &extra);
        ok = fields == 7 && (strchr(line, '\n') || feof(spec))
            && write_crop(&image, dir, role, side, token, rect, rect.width, rect.height, validation);
        if (!ok)
            fprintf(stderr, "%s:%u: invalid crop, duplicate asset or unwritable output\n", regions, number);
    }
    if (spec) {
        if (ferror(spec))
            ok = false;
        fclose(spec);
    }
    free(image.rows);
    free(image.rgb);
    return ok;
}

static bool write_terrain_grid(const char *dir, const char *family, const char *condition,
                               const char *path, Ja2HudArtPack *validation)
{
    const char *suffix;
    if (strcmp(condition, "day") == 0)
        suffix = "";
    else if (strcmp(condition, "night") == 0 || strcmp(condition, "rain") == 0 ||
             strcmp(condition, "rain-night") == 0)
        suffix = condition;
    else {
        fprintf(stderr, "Unknown terrain condition: %s\n", condition);
        return false;
    }

    PngImage image = {0};
    bool ok = read_png(path, &image);
    /* Each column is a matching pair in rows 1–2 and another in rows 3–4. */
    const int width = (int)image.width, height = (int)image.height;
    if (width < 640 || height < 768 || abs(4 * width - 5 * height) > width / 10)
        ok = false;
    if (!ok)
        fprintf(stderr, "Expected a readable 5×4 atlas of square cells: %s\n", path);
    for (int pair = 0; pair < 10 && ok; ++pair) {
        char token[64];
        const int length = snprintf(token, sizeof(token), "%s-v%02d%s%s",
            family, pair + 1, *suffix ? "-" : "", suffix);
        if (length <= 0 || (size_t)length >= sizeof(token)) {
            ok = false;
            break;
        }
        const int column = pair % 5;
        for (int side = 0; side < 2 && ok; ++side) {
            const int row = 2 * (pair / 5) + side;
            const int left = width * column / 5, right = width * (column + 1) / 5;
            const int top = height * row / 4 + 3, bottom = height * (row + 1) / 4 - 3;
            const int crop_width = (bottom - top) * 2 / 3;
            const Ja2HudArtRect rect = {(left + right - crop_width) / 2, top, crop_width, bottom - top};
            ok = write_crop(&image, dir, "landscape", side ? "right" : "left",
                token, rect, 128, 192, validation);
        }
    }
    free(image.rows);
    free(image.rgb);
    if (!ok)
        fprintf(stderr, "Could not convert terrain grid for %s (%s)\n", family, condition);
    return ok;
}

int main(int argc, char **argv)
{
    const bool terrain_grid = argc > 1 && strcmp(argv[1], "--terrain-grid") == 0;
    const int first = terrain_grid ? 4 : 2;
    if (argc < first + 2 || argc % 2 != 0) {
        fputs("Usage: ja2n-hud-art-sti OUTPUT_DIRECTORY SOURCE.png REGIONS.tsv [SOURCE.png REGIONS.tsv ...]\n", stderr);
        fputs("       ja2n-hud-art-sti --terrain-grid OUTPUT_DIRECTORY FAMILY CONDITION SOURCE.png [CONDITION SOURCE.png ...]\n", stderr);
        return 2;
    }

    Ja2HudArtPack *validation = ja2_hud_art_create();
    if (!validation)
        return 1;
    bool ok = true;
    for (int i = first; i < argc && ok; i += 2)
        ok = terrain_grid ? write_terrain_grid(argv[2], argv[3], argv[i], argv[i + 1], validation) :
            write_sheet(argv[1], argv[i], argv[i + 1], validation);
    ja2_hud_art_free(validation);
    return ok ? 0 : 1;
}
