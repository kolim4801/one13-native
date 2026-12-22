#include "hud_art.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void make_sti(unsigned char file[72], uint16_t first)
{
    /* Classic STCIHeader: 2x2 opaque, uncompressed RGB565. */
    const unsigned char header[64] = {
        'S', 'T', 'C', 'I', 8, 0, 0, 0, 8, 0, 0, 0,
        0, 0, 0, 0, 4, 0, 0, 0, 2, 0, 2, 0,
        0, 0xf8, 0, 0, 0xe0, 7, 0, 0, 0x1f, 0, 0, 0,
        0, 0, 0, 0, 5, 6, 5, 0, 16
    };
    const unsigned char pixels[8] = {
        (unsigned char)first, (unsigned char)(first >> 8), 0xe0, 7, 0x1f, 0, 0xff, 0xff
    };
    memcpy(file, header, 64);
    memcpy(file + 64, pixels, 8);
}

static uint16_t render_one(const Ja2HudArtPack *pack, Ja2HudTerrainTheme theme)
{
    uint16_t pixel = 0;
    const Ja2HudArtSurface surface = { &pixel, 1, 1, 1 };
    const Ja2HudArtRect rect = { 0, 0, 1, 1 };
    assert(ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LEFT, &surface, rect));
    return pixel;
}

static void check_paired_variants(Ja2HudArtPack *pack)
{
    unsigned char file[72];
    make_sti(file, 0xf800);
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-left.sti", file, sizeof(file)));
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-right.sti", file, sizeof(file)));
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v02-left.sti", file, sizeof(file)));
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v03-left.sti", file, sizeof(file)));
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v03-right.sti", file, sizeof(file)));
    assert(strcmp(ja2_hud_art_pair(pack, JA2_HUD_ART_LANDSCAPE, "tent", 0), "tent-v01") == 0);
    assert(strcmp(ja2_hud_art_pair(pack, JA2_HUD_ART_LANDSCAPE, "tent", 1), "tent-v03") == 0);
    assert(strcmp(ja2_hud_art_pair(pack, JA2_HUD_ART_LANDSCAPE, "tent", 2), "tent-v01") == 0);
    assert(!ja2_hud_art_has_pair(pack, JA2_HUD_ART_LANDSCAPE, "tent-v02"));
    make_sti(file, 0x07e0);
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-night-left.sti", file, sizeof(file)));
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-night-right.sti", file, sizeof(file)));
    make_sti(file, 0x001f);
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-rain-left.sti", file, sizeof(file)));

    Ja2HudTerrainTheme theme = {
        .landscape = "tent-v01", .exposure = JA2_HUD_EXPOSURE_SURFACE, .light = JA2_HUD_LIGHT_OUTDOOR,
        .weather = JA2_HUD_WEATHER_CLEAR, .night_mix = 255
    };
    assert(render_one(pack, theme) == 0x07e0);
    theme.night_mix = 128;
    assert(render_one(pack, theme) == 0x7c00);
    theme.night_mix = 0;
    theme.weather = JA2_HUD_WEATHER_RAIN;
    assert(render_one(pack, theme) != 0x001f);
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-rain-right.sti", file, sizeof(file)));
    assert(render_one(pack, theme) == 0x001f);
    theme.weather = JA2_HUD_WEATHER_THUNDER;
    assert(render_one(pack, theme) != 0x001f);
    make_sti(file, 0x07e0);
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-rain-night-left.sti", file, sizeof(file)));
    assert(ja2_hud_art_add_sti(pack, "landscape-tent-v01-rain-night-right.sti", file, sizeof(file)));
    theme.weather = JA2_HUD_WEATHER_RAIN;
    theme.night_mix = 255;
    assert(render_one(pack, theme) == 0x07e0);
    theme.night_mix = 128;
    assert(render_one(pack, theme) == 0x040f);
}

static void check_visible_rain(Ja2HudArtPack *pack)
{
    enum { DIMENSION = 24, PIXEL_BYTES = DIMENSION * DIMENSION * 2 };
    unsigned char file[JA2_HUD_ART_STI_HEADER + PIXEL_BYTES];
    make_sti(file, 0x7bef);
    file[4] = file[8] = PIXEL_BYTES & 255;
    file[5] = file[9] = PIXEL_BYTES >> 8;
    file[20] = file[22] = DIMENSION;
    for (size_t i = JA2_HUD_ART_STI_HEADER; i < sizeof(file); i += 2) {
        file[i] = 0xef;
        file[i + 1] = 0x7b;
    }
    assert(ja2_hud_art_add_sti(pack, "landscape-weather-left.sti", file, sizeof(file)));
    uint16_t pixels[DIMENSION * DIMENSION];
    const Ja2HudArtSurface surface = { pixels, DIMENSION, DIMENSION, DIMENSION };
    const Ja2HudArtRect rect = { 0, 0, DIMENSION, DIMENSION };
    Ja2HudTerrainTheme theme = {
        .landscape = "weather", .exposure = JA2_HUD_EXPOSURE_SURFACE, .light = JA2_HUD_LIGHT_OUTDOOR,
        .weather = JA2_HUD_WEATHER_RAIN
    };
    assert(ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LEFT, &surface, rect));
    unsigned different = 0;
    for (size_t i = 1; i < DIMENSION * DIMENSION; ++i)
        if (pixels[i] != pixels[0])
            ++different;
    assert(different >= 2 && different < DIMENSION * DIMENSION / 10);
    theme.exposure = JA2_HUD_EXPOSURE_CAVE;
    assert(ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LEFT, &surface, rect));
    for (size_t i = 0; i < DIMENSION * DIMENSION; ++i)
        assert(pixels[i] == 0x7bef);
}

typedef struct {
    unsigned reads;
    unsigned char header[JA2_HUD_ART_STI_HEADER];
} IndexedArt;

static bool read_indexed_art(const char *filename, void *data, size_t length, void *context)
{
    IndexedArt *art = context;
    unsigned char *file = data;
    assert(length == JA2_HUD_ART_MAX_STI_BYTES);
    ++art->reads;
    memcpy(file, art->header, sizeof(art->header));
    if (strstr(filename, "rain-right"))
        file[44] = 8; /* The file changed after it was indexed. */
    const uint16_t color = strstr(filename, "night") ? 0x07e0 : 0xf800;
    for (size_t i = sizeof(art->header); i < length; i += 2) {
        file[i] = (unsigned char)color;
        file[i + 1] = (unsigned char)(color >> 8);
    }
    return true;
}

static void check_indexed_art(void)
{
    unsigned char sample[72];
    make_sti(sample, 0xfd42);
    sample[4] = sample[8] = 0;
    sample[6] = sample[10] = 8; /* 512 × 512 × 2 = 524288 bytes. */
    sample[20] = sample[22] = 0;
    sample[21] = sample[23] = 2;
    IndexedArt art = {0};
    memcpy(art.header, sample, sizeof(art.header));
    Ja2HudArtPack *pack = ja2_hud_art_create();
    assert(pack);
    for (unsigned i = 0; i < 130; ++i) {
        char name[64];
        snprintf(name, sizeof(name), "landscape-unused-%u-left.sti", i);
        assert(ja2_hud_art_index_sti(pack, name, art.header, JA2_HUD_ART_MAX_STI_BYTES));
    }
    const char *names[] = {
        "landscape-snow-v01-left.sti", "LANDSCAPE-SNOW-V01-RIGHT.STI",
        "landscape-snow-v01-night-left.sti", "landscape-snow-v01-night-right.sti",
        "landscape-snow-v01-rain-left.sti", "landscape-snow-v01-rain-right.sti",
        "landscape-tent-left.sti", "landscape-tent-right.sti"
    };
    for (size_t i = 0; i < sizeof(names) / sizeof(*names); ++i)
        assert(ja2_hud_art_index_sti(pack, names[i], art.header, JA2_HUD_ART_MAX_STI_BYTES));
    assert(ja2_hud_art_has_pair(pack, JA2_HUD_ART_LANDSCAPE, "snow-v01"));
    Ja2HudTerrainTheme theme = {
        .landscape = ja2_hud_art_pair(pack, JA2_HUD_ART_LANDSCAPE, "snow", 0),
        .exposure = JA2_HUD_EXPOSURE_SURFACE, .light = JA2_HUD_LIGHT_OUTDOOR,
        .weather = JA2_HUD_WEATHER_CLEAR
    };
    assert(strcmp(theme.landscape, "snow-v01") == 0 && art.reads == 0);
    ja2_hud_art_prepare(pack, &theme, read_indexed_art, &art);
    assert(art.reads == 6 && render_one(pack, theme) == 0xf800);
    theme.night_mix = 255;
    ja2_hud_art_prepare(pack, &theme, read_indexed_art, &art);
    assert(art.reads == 6 && render_one(pack, theme) == 0x07e0);
    theme.weather = JA2_HUD_WEATHER_RAIN;
    theme.night_mix = 0;
    ja2_hud_art_prepare(pack, &theme, read_indexed_art, &art);
    assert(art.reads == 6 && render_one(pack, theme) != 0xf800);

    Ja2HudTerrainTheme next = theme;
    next.landscape = "tent";
    ja2_hud_art_prepare(pack, &next, read_indexed_art, &art);
    assert(art.reads == 8);
    uint16_t pixel = 0;
    const Ja2HudArtSurface surface = {&pixel, 1, 1, 1};
    const Ja2HudArtRect rect = {0, 0, 1, 1};
    assert(!ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LEFT, &surface, rect));
    ja2_hud_art_free(pack);
}

static void check_atlas_grid(void)
{
    enum {
        sectors = 17,
        source_x = 42, source_y = 36, source_pitch = sectors * source_x + 2,
        target_x = 86, target_y = 70, target_pitch = sectors * target_x,
        target_width = target_pitch - 2
    };
    static uint8_t source[sectors * source_y][source_pitch];
    static uint8_t target[sectors * target_y][target_pitch];
    for (unsigned y = 0; y < sectors * source_y; ++y)
        for (unsigned x = 0; x < sectors * source_x; ++x)
            source[y][x] = (uint8_t)(y / source_y + 3 * (x / source_x));

    memset(target, 255, sizeof(target));
    ja2_hud_art_scale_atlas(&source[0][0], source_pitch, sectors * source_x,
                           source_x, source_y, &target[0][0], target_pitch,
                           target_x, target_y, target_width, sectors * target_y);
    for (unsigned y = 0; y < sectors * target_y; ++y) {
        for (unsigned x = 0; x < target_width; ++x)
            assert(target[y][x] == y / target_y + 3 * (x / target_x));
        assert(target[y][target_width] == 255);
    }
}

int main(void)
{
    for (unsigned p = 0; p <= 0xffff; ++p) {
        unsigned r = p >> 11, g = (p >> 5) & 63, b = p & 31;
        assert(p - ((p >> 3) & 0x18e3) ==
               ((r - r / 8) << 11 | (g - g / 8) << 5 | (b - b / 8)));
    }
    for (unsigned num = 0; num <= 16192; ++num)
        assert(((num + 1 + (num >> 8)) >> 8) == num / 255);
    check_atlas_grid();
    check_indexed_art();
    uint16_t material_pixels[] = {0, 0x07e0, 0xf800, 0xffff, 0x07e0, 0x0000, 0xf800, 0xffff};
    const Ja2HudArtSurface material = {material_pixels, 4, 3, 2};
    assert(ja2_hud_art_material_color(&material) == ((15 << 11) | (31 << 5)));
    assert(ja2_hud_art_material_color(NULL) == 0);
    uint16_t texture_pixels[] = {0, 0x4208, 0x8410, 0xffff};
    uint16_t toned_pixels[] = {0xffff, 0xffff, 0xffff, 0x1234};
    const Ja2HudArtSurface texture = {texture_pixels, 4, 3, 1};
    const Ja2HudArtSurface toned = {toned_pixels, 4, 3, 1};
    assert(ja2_hud_art_tint_material(&texture, &toned, 0x5c4a));
    assert(toned_pixels[0] == 0 && toned_pixels[1] < toned_pixels[2] && toned_pixels[3] == 0x1234);
    assert(((toned_pixels[1] >> 5) & 63) > 2 * (toned_pixels[1] >> 11));
    assert(!ja2_hud_art_tint_material(&texture, &toned, 0));
    unsigned char file[72];
    make_sti(file, 0xf800);
    Ja2HudArtPack *pack = ja2_hud_art_create();
    assert(pack);
    check_paired_variants(pack);
    assert(!ja2_hud_art_add_sti(pack, "../landscape-forest-left.sti", file, sizeof(file)));
    assert(!ja2_hud_art_add_sti(pack, "landscape-forest-left.sti", file, sizeof(file) - 1));
    file[28] = 0; /* Invalid green mask. */
    assert(!ja2_hud_art_add_sti(pack, "landscape-forest-left.sti", file, sizeof(file)));
    make_sti(file, 0xf800);
    assert(ja2_hud_art_add_sti(pack, "LANDSCAPE-FOREST-LEFT.STI", file, sizeof(file)));
    assert(!ja2_hud_art_add_sti(pack, "landscape-forest-left.sti", file, sizeof(file)));
    make_sti(file, 0x07e0);
    assert(ja2_hud_art_add_sti(pack, "landmark-sam-right.sti", file, sizeof(file)));

    uint16_t pixels[6 * 8];
    const uint16_t native_panel = 0x4a69;
    for (unsigned y = 0; y < 6; ++y)
        for (unsigned x = 0; x < 8; ++x)
            pixels[y * 8 + x] = native_panel;
    const Ja2HudArtSurface surface = { pixels, 8, 6, 6 };
    const Ja2HudArtRect rect = { 1, 1, 4, 4 };
    Ja2HudTerrainTheme theme = {
        .landscape = "forest", .landmark = "sam", .source = JA2_HUD_THEME_MAP,
        .exposure = JA2_HUD_EXPOSURE_SURFACE, .light = JA2_HUD_LIGHT_OUTDOOR,
        .weather = JA2_HUD_WEATHER_CLEAR
    };
    assert(ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LEFT, &surface, rect));
    assert(!ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_RIGHT, &surface, rect));
    assert(!ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDSCAPE, JA2_HUD_ART_LEFT, &surface,
                             (Ja2HudArtRect){ -1, 0, 2, 2 }));
    for (unsigned y = 0; y < 6; ++y)
        for (unsigned x = 0; x < 8; ++x)
            if (y < 1 || y > 4 || x < 1 || x > 4)
                assert(pixels[y * 8 + x] == native_panel);
    assert(pixels[1 * 8 + 1] == 0xf800 && pixels[2 * 8 + 2] == 0xf800);
    assert(pixels[1 * 8 + 4] == 0x07e0 && pixels[4 * 8 + 1] == 0x001f && pixels[4 * 8 + 4] == 0xffff);
    assert(ja2_hud_art_draw(pack, &theme, JA2_HUD_ART_LANDMARK, JA2_HUD_ART_RIGHT, &surface, rect));
    assert(pixels[1 * 8 + 1] == 0x07e0);

    const uint16_t day = render_one(pack, theme);
    theme.night_mix = 255;
    const uint16_t night = render_one(pack, theme);
    assert(day != night);
    theme.weather = JA2_HUD_WEATHER_RAIN;
    const uint16_t rainy_night = render_one(pack, theme);
    assert(rainy_night != day && rainy_night != night);
    theme.night_mix = 0;
    assert(render_one(pack, theme) != day);
    theme.weather = JA2_HUD_WEATHER_THUNDER;
    assert(render_one(pack, theme) != day);
    theme.exposure = JA2_HUD_EXPOSURE_SHELTERED;
    theme.light = JA2_HUD_LIGHT_MAP;
    assert(render_one(pack, theme) == day);
    theme.night_mix = 255;
    assert(render_one(pack, theme) == night);

    check_visible_rain(pack);
    ja2_hud_art_free(pack);
    return 0;
}
