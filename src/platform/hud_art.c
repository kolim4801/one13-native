#include "hud_art.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __aarch64__
#include <arm_neon.h>
#endif

void ja2_hud_art_scale_atlas(const uint8_t *source, unsigned source_pitch, unsigned source_width,
                           unsigned source_grid_x, unsigned source_grid_y,
                           uint8_t *target, unsigned target_pitch,
                           unsigned target_grid_x, unsigned target_grid_y,
                           unsigned width, unsigned height)
{
    for (unsigned y = 0; y < height; ++y) {
        const uint8_t *row = source + (y * source_grid_y / target_grid_y) * source_pitch;
        for (unsigned x = 0; x < width; ++x) {
            const unsigned col = x * source_grid_x / target_grid_x;
            target[x] = row[col < source_width ? col : source_width - 1];
        }
        target += target_pitch;
    }
}

enum {
    ART_TOKEN_SIZE = 64,
    ART_FILENAME_SIZE = ART_TOKEN_SIZE + sizeof("landscape--right.sti"),
    ART_MAX_IMAGES = 4096,
    ART_SCENE_IMAGES = 2 * 2 * 4, /* Roles × sides × weather/light versions. */
    ART_MAX_PIXEL_BYTES = 64 * 1024 * 1024,
    ART_MAX_CANVAS = 16384
};

typedef struct {
    char token[ART_TOKEN_SIZE];
    char filename[ART_FILENAME_SIZE];
    Ja2HudArtRole role;
    Ja2HudArtSide side;
    unsigned width, height;
    uint16_t *pixels;
} ArtImage;

struct Ja2HudArtPack {
    ArtImage images[ART_MAX_IMAGES];
    ArtImage *prepared[ART_SCENE_IMAGES];
    char prepared_tokens[2][ART_TOKEN_SIZE];
    size_t prepared_count;
    bool indexed;
    size_t count, pixel_bytes;
};

Ja2HudArtPack *ja2_hud_art_create(void)
{
    return calloc(1, sizeof(Ja2HudArtPack));
}

void ja2_hud_art_free(Ja2HudArtPack *pack)
{
    if (!pack)
        return;
    for (size_t i = 0; i < pack->count; ++i)
        free(pack->images[i].pixels);
    free(pack);
}

static ArtImage *find_image(Ja2HudArtPack *pack, Ja2HudArtRole role, Ja2HudArtSide side, const char *token)
{
    if (!token)
        return NULL;
    for (size_t i = 0; i < pack->count; ++i) {
        ArtImage *image = &pack->images[i];
        if (image->role == role && image->side == side && strcmp(image->token, token) == 0)
            return image;
    }
    return NULL;
}

static const ArtImage *find_resident(const Ja2HudArtPack *pack, Ja2HudArtRole role, Ja2HudArtSide side,
    const char *token)
{
    const size_t count = pack->indexed ? pack->prepared_count : pack->count;
    for (size_t i = 0; i < count; ++i) {
        const ArtImage *image = pack->indexed ? pack->prepared[i] : &pack->images[i];
        if (image->role == role && image->side == side && strcmp(image->token, token) == 0)
            return image;
    }
    return NULL;
}

bool ja2_hud_art_has_pair(const Ja2HudArtPack *pack, Ja2HudArtRole role, const char *token)
{
    if (!pack || !token)
        return false;
    unsigned sides = 0;
    for (size_t i = 0; i < pack->count; ++i) {
        const ArtImage *image = &pack->images[i];
        if (image->role == role && strcmp(image->token, token) == 0)
            sides |= 1u << image->side;
        if (sides == 3)
            return true;
    }
    return false;
}

const char *ja2_hud_art_pair(const Ja2HudArtPack *pack, Ja2HudArtRole role, const char *token, unsigned seed)
{
    if (!pack || !token)
        return token;
    const size_t length = strlen(token);
    if (length + 4 >= ART_TOKEN_SIZE)
        return token;
    unsigned sides[100] = {0};
    const char *names[100] = {0};
    for (size_t i = 0; i < pack->count; ++i) {
        const ArtImage *image = &pack->images[i];
        if (image->role != role || strncmp(image->token, token, length) != 0)
            continue;
        const char *suffix = image->token + length;
        unsigned variant = 0;
        if (*suffix) {
            if (suffix[0] != '-' || suffix[1] != 'v' || suffix[2] < '0' || suffix[2] > '9' ||
                suffix[3] < '0' || suffix[3] > '9' || suffix[4])
                continue;
            variant = 10 * (suffix[2] - '0') + suffix[3] - '0';
            if (!variant)
                continue;
        }
        sides[variant] |= 1u << image->side;
        names[variant] = image->token;
    }

    unsigned count = 0;
    for (unsigned i = 0; i < sizeof(sides) / sizeof(*sides); ++i)
        if (sides[i] == 3)
            names[count++] = names[i];
    return count ? names[seed % count] : token;
}

static const ArtImage *find_weather_pair(const Ja2HudArtPack *pack, Ja2HudArtRole role, Ja2HudArtSide side,
    const char *token, const char *suffix)
{
    char name[ART_TOKEN_SIZE];
    const int size = snprintf(name, sizeof(name), "%s-%s", token, suffix);
    if (size <= 0 || (size_t)size >= sizeof(name))
        return NULL;
    const ArtImage *left = find_resident(pack, role, JA2_HUD_ART_LEFT, name);
    const ArtImage *right = find_resident(pack, role, JA2_HUD_ART_RIGHT, name);
    return left && right ? (side == JA2_HUD_ART_LEFT ? left : right) : NULL;
}

static bool parse_name(const char *filename, ArtImage *image)
{
    char lower[ART_FILENAME_SIZE];
    size_t length = filename ? strlen(filename) : 0;
    if (length < sizeof("landmark-x-left.sti") - 1 || length >= sizeof(lower))
        return false;
    for (size_t i = 0; i <= length; ++i) {
        char c = filename[i];
        lower[i] = c >= 'A' && c <= 'Z' ? (char)(c + ('a' - 'A')) : c;
    }

    const char *start;
    if (strncmp(lower, "landscape-", 10) == 0) {
        image->role = JA2_HUD_ART_LANDSCAPE;
        start = lower + 10;
    } else if (strncmp(lower, "landmark-", 9) == 0) {
        image->role = JA2_HUD_ART_LANDMARK;
        start = lower + 9;
    } else {
        return false;
    }

    const char *end = lower + length - 9;
    if (strcmp(end, "-left.sti") == 0) {
        image->side = JA2_HUD_ART_LEFT;
    } else if (strcmp(--end, "-right.sti") == 0) {
        image->side = JA2_HUD_ART_RIGHT;
    } else {
        return false;
    }

    if (end <= start || end - start >= ART_TOKEN_SIZE || *start == '-')
        return false;
    for (const char *c = start; c < end; ++c) {
        if (!(*c >= 'a' && *c <= 'z') && !(*c >= '0' && *c <= '9') && *c != '-')
            return false;
    }
    memcpy(image->token, start, (size_t)(end - start));
    return true;
}

static uint16_t u16le(const unsigned char *p)
{
    return (uint16_t)(p[0] | p[1] << 8);
}

static uint32_t u32le(const unsigned char *p)
{
    return (uint32_t)u16le(p) | (uint32_t)u16le(p + 2) << 16;
}

static bool read_sti_header(const unsigned char *bytes, size_t length, ArtImage *image)
{
    if (!bytes || length < JA2_HUD_ART_STI_HEADER)
        return false;

    /* imgfmt.h STCIHeader plus the flat RGB bitmap. Backgrounds are opaque. */
    if (memcmp(bytes, "STCI", 4) != 0 || u32le(bytes + 16) != 4 || bytes[44] != 16
        || u32le(bytes + 24) != 0xf800 || u32le(bytes + 28) != 0x07e0 || u32le(bytes + 32) != 0x001f
        || u32le(bytes + 36) != 0 || u32le(bytes + 48) != 0)
        return false;

    image->width = u16le(bytes + 22);
    image->height = u16le(bytes + 20);
    if (!image->width || !image->height || image->width > JA2_HUD_ART_MAX_DIMENSION
        || image->height > JA2_HUD_ART_MAX_DIMENSION)
        return false;

    const size_t pixel_bytes = (size_t)image->width * image->height * sizeof(uint16_t);
    return length == JA2_HUD_ART_STI_HEADER + pixel_bytes
        && u32le(bytes + 4) == pixel_bytes && u32le(bytes + 8) == pixel_bytes;
}

static bool copy_pixels(ArtImage *image, const unsigned char *bytes)
{
    const size_t count = (size_t)image->width * image->height;
    image->pixels = malloc(count * sizeof(uint16_t));
    if (!image->pixels)
        return false;
    for (size_t i = 0; i < count; ++i)
        image->pixels[i] = u16le(bytes + JA2_HUD_ART_STI_HEADER + 2 * i);
    return true;
}

static bool can_register(Ja2HudArtPack *pack, const char *filename, const void *data, size_t length,
                         ArtImage *image)
{
    return pack && pack->count < ART_MAX_IMAGES && read_sti_header(data, length, image)
        && parse_name(filename, image) && !find_image(pack, image->role, image->side, image->token);
}

bool ja2_hud_art_add_sti(Ja2HudArtPack *pack, const char *filename, const void *data, size_t length)
{
    ArtImage image = {0};
    if (!can_register(pack, filename, data, length, &image) || pack->indexed)
        return false;
    const size_t pixel_bytes = length - JA2_HUD_ART_STI_HEADER;
    if (pixel_bytes > ART_MAX_PIXEL_BYTES - pack->pixel_bytes || !copy_pixels(&image, data))
        return false;
    pack->images[pack->count++] = image;
    pack->pixel_bytes += pixel_bytes;
    return true;
}

bool ja2_hud_art_index_sti(Ja2HudArtPack *pack, const char *filename, const void *header, size_t length)
{
    ArtImage image = {0};
    if (!can_register(pack, filename, header, length, &image) || (pack->count && !pack->indexed))
        return false;
    strcpy(image.filename, filename);
    pack->images[pack->count++] = image;
    pack->indexed = true;
    return true;
}

static void prepare_image(Ja2HudArtPack *pack, ArtImage *image, Ja2HudArtRead read, void *context)
{
    const size_t length = JA2_HUD_ART_STI_HEADER + (size_t)image->width * image->height * sizeof(uint16_t);
    unsigned char *bytes = malloc(length);
    if (!bytes)
        return;
    ArtImage checked = {0};
    if (read(image->filename, bytes, length, context) && read_sti_header(bytes, length, &checked)
        && checked.width == image->width && checked.height == image->height && copy_pixels(image, bytes))
        pack->prepared[pack->prepared_count++] = image;
    free(bytes);
}

void ja2_hud_art_prepare(Ja2HudArtPack *pack, const Ja2HudTerrainTheme *theme,
                        Ja2HudArtRead read, void *context)
{
    if (!pack || !pack->indexed || !theme || !read)
        return;
    const char *tokens[] = {theme->landscape, theme->landmark};
    const char *variants[] = {"", "-night", "-rain", "-rain-night"};
    for (size_t role = 0; role < 2; ++role)
        if (!tokens[role] || strlen(tokens[role]) >= ART_TOKEN_SIZE)
            tokens[role] = "";
    if (!strcmp(tokens[0], pack->prepared_tokens[0]) && !strcmp(tokens[1], pack->prepared_tokens[1]))
        return;
    for (size_t i = 0; i < pack->prepared_count; ++i) {
        free(pack->prepared[i]->pixels);
        pack->prepared[i]->pixels = NULL;
    }
    pack->prepared_count = 0;
    for (size_t role = 0; role < 2; ++role) {
        strcpy(pack->prepared_tokens[role], tokens[role]);
        if (!*tokens[role])
            continue;
        for (size_t variant = 0; variant < sizeof(variants) / sizeof(*variants); ++variant) {
            char token[ART_TOKEN_SIZE];
            const int size = snprintf(token, sizeof(token), "%s%s", tokens[role], variants[variant]);
            if (size <= 0 || (size_t)size >= sizeof(token))
                continue;
            ArtImage *left = find_image(pack, (Ja2HudArtRole)role, JA2_HUD_ART_LEFT, token);
            ArtImage *right = find_image(pack, (Ja2HudArtRole)role, JA2_HUD_ART_RIGHT, token);
            if (variant && (!left || !right))
                continue;
            if (left)
                prepare_image(pack, left, read, context);
            if (right)
                prepare_image(pack, right, read, context);
        }
    }
}

typedef struct {
    uint16_t red[32], green[64], blue[32];
} Shade;

static Shade shade_for(const Ja2HudTerrainTheme *theme, bool rain_in_art)
{
    unsigned blend = theme->light == JA2_HUD_LIGHT_UNKNOWN ? 0 : theme->night_mix;
    if (blend > 255)
        blend = 255;

    /* RGB multipliers in 1/256 units. Warm daylight falls toward a cooler night palette. */
    unsigned r = 256 - 146 * blend / 255;
    unsigned g = 256 - 116 * blend / 255;
    unsigned b = 256 - 63 * blend / 255;
    if (theme->exposure == JA2_HUD_EXPOSURE_SURFACE) {
        if (theme->weather == JA2_HUD_WEATHER_RAIN && !rain_in_art) {
            r = r * 200 / 256;
            g = g * 220 / 256;
            b = b * 245 / 256;
        } else if (theme->weather == JA2_HUD_WEATHER_THUNDER) {
            r = r * (rain_in_art ? 219 : 165) / 256;
            g = g * (rain_in_art ? 226 : 194) / 256;
            b = b * (rain_in_art ? 244 : 234) / 256;
        }
    }

    Shade shade;
    for (unsigned i = 0; i < 32; ++i) {
        shade.red[i] = (uint16_t)(((i * r + 128) >> 8) << 11);
        shade.blue[i] = (uint16_t)((i * b + 128) >> 8);
    }
    for (unsigned i = 0; i < 64; ++i)
        shade.green[i] = (uint16_t)(((i * g + 128) >> 8) << 5);
    return shade;
}

static bool valid_target(const Ja2HudArtSurface *surface, Ja2HudArtRect rect)
{
    return surface && surface->pixels && surface->width <= ART_MAX_CANVAS && surface->height <= ART_MAX_CANVAS
        && surface->height && surface->stride >= surface->width
        && surface->stride <= SIZE_MAX / sizeof(uint16_t) / surface->height
        && rect.x >= 0 && rect.y >= 0 && rect.width > 0 && rect.height > 0
        && (unsigned)rect.x < surface->width && (unsigned)rect.y < surface->height
        && (unsigned)rect.width <= surface->width - (unsigned)rect.x
        && (unsigned)rect.height <= surface->height - (unsigned)rect.y;
}

static uint16_t rain_highlight(uint16_t pixel)
{
    const unsigned r = ((pixel >> 11) * 3 + 14) / 4;
    const unsigned g = (((pixel >> 5) & 63) * 3 + 33) / 4;
    const unsigned b = ((pixel & 31) * 3 + 20) / 4;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

uint16_t ja2_hud_art_material_color(const Ja2HudArtSurface *surface)
{
    if (!surface || !valid_target(surface, (Ja2HudArtRect){0, 0, (int)surface->width, (int)surface->height}))
        return 0;
    uint64_t red = 0, green = 0, blue = 0, count = 0;
    for (unsigned y = 0; y < surface->height; ++y) {
        const uint16_t *row = surface->pixels + y * surface->stride;
        for (unsigned x = 0; x < surface->width; ++x) {
            const uint16_t pixel = row[x];
            if (!pixel)
                continue;
            red += pixel >> 11;
            green += (pixel >> 5) & 63;
            blue += pixel & 31;
            ++count;
        }
    }
    return count ? (uint16_t)((red / count << 11) | (green / count << 5) | (blue / count)) : 0;
}

static unsigned luminance(uint16_t pixel)
{
    const unsigned r = (pixel >> 11) * 255 / 31;
    const unsigned g = ((pixel >> 5) & 63) * 255 / 63;
    const unsigned b = (pixel & 31) * 255 / 31;
    return (54 * r + 183 * g + 19 * b + 128) >> 8;
}

bool ja2_hud_art_tint_material(const Ja2HudArtSurface *source, const Ja2HudArtSurface *target, uint16_t material)
{
    if (!source)
        return false;
    const Ja2HudArtRect extent = {0, 0, (int)source->width, (int)source->height};
    const unsigned reference = luminance(material);
    if (!reference || !valid_target(source, extent) || !valid_target(target, extent))
        return false;
    uint16_t colors[256];
    for (unsigned i = 0; i < 256; ++i) {
        const unsigned r = ((material >> 11) * i + reference / 2) / reference;
        const unsigned g = (((material >> 5) & 63) * i + reference / 2) / reference;
        const unsigned b = ((material & 31) * i + reference / 2) / reference;
        colors[i] = (uint16_t)(((r < 31 ? r : 31) << 11) | ((g < 63 ? g : 63) << 5) | (b < 31 ? b : 31));
    }
    for (unsigned y = 0; y < source->height; ++y) {
        const uint16_t *old = source->pixels + y * source->stride;
        uint16_t *next = target->pixels + y * target->stride;
        for (unsigned x = 0; x < source->width; ++x)
            next[x] = colors[luminance(old[x])];
    }
    return true;
}

void ja2_hud_art_shaded_backing(const Ja2HudArtSurface *source, const Ja2HudArtSurface *target)
{
    if (!source || !target ||
        !valid_target(source, (Ja2HudArtRect){0, 0, (int)source->width, (int)source->height}) ||
        !valid_target(target, (Ja2HudArtRect){0, 0, (int)target->width, (int)target->height}))
        return;
    unsigned sy = 0, prev_sy = 0;
    int dy = 1;
    for (unsigned y = 0; y < target->height; ++y) {
        const uint16_t *old = source->pixels + (size_t)sy * source->stride;
        uint16_t *next = target->pixels + y * target->stride;
        if (y && sy == prev_sy) {
            memcpy(next, next - target->stride, (size_t)target->width * sizeof(*next));
        } else {
            unsigned sx = 0, x = 0;
            int dx = 1;
            while (x < target->width) {
                uint16_t samples[8];
                const unsigned count = target->width - x < 8 ? target->width - x : 8;
                for (unsigned i = 0; i < count; ++i) {
                    samples[i] = old[sx];
                    if ((dx > 0 && sx + 1 == source->width) || (dx < 0 && sx == 0))
                        dx = -dx;
                    else
                        sx = (unsigned)((int)sx + dx);
                }
                unsigned i = 0;
#ifdef __aarch64__
                if (count == 8) {
                    uint16x8_t v = vld1q_u16(samples);
                    v = vsubq_u16(v, vandq_u16(vshrq_n_u16(v, 3), vdupq_n_u16(0x18E3)));
                    vst1q_u16(next + x, v);
                    i = 8;
                }
#endif
                for (; i + 4 <= count; i += 4) {
                    uint64_t v;
                    memcpy(&v, samples + i, sizeof(v));
                    v -= (v >> 3) & UINT64_C(0x18E318E318E318E3);
                    memcpy(next + x + i, &v, sizeof(v));
                }
                for (; i < count; ++i) {
                    const uint16_t v = samples[i];
                    next[x + i] = (uint16_t)(v - ((v >> 3) & 0x18E3));
                }
                x += count;
            }
        }
        prev_sy = sy;
        if ((dy > 0 && sy + 1 == source->height) || (dy < 0 && sy == 0))
            dy = -dy;
        else
            sy = (unsigned)((int)sy + dy);
    }
}

typedef struct {
    const ArtImage *image;
    unsigned crop_x, crop_y, crop_height, step_x;
    Shade shade;
    bool wet;
} ArtSample;

static ArtSample make_sample(const ArtImage *image, unsigned dst_width, unsigned dst_height,
    const Ja2HudTerrainTheme *light, bool rain_in_art)
{
    unsigned crop_width = image->width, crop_height = image->height;
    if (crop_width * dst_height > crop_height * dst_width) {
        crop_width = crop_height * dst_width / dst_height;
        if (!crop_width)
            crop_width = 1;
    } else {
        crop_height = crop_width * dst_height / dst_width;
        if (!crop_height)
            crop_height = 1;
    }

    return (ArtSample){
        .image = image,
        .crop_x = (image->width - crop_width) / 2,
        .crop_y = (image->height - crop_height) / 2,
        .crop_height = crop_height,
        .step_x = (crop_width << 16) / dst_width,
        .shade = shade_for(light, rain_in_art),
        .wet = !rain_in_art && light->exposure == JA2_HUD_EXPOSURE_SURFACE &&
            (light->weather == JA2_HUD_WEATHER_RAIN || light->weather == JA2_HUD_WEATHER_THUNDER)
    };
}

static unsigned sample_y(const ArtSample *sample, unsigned y, unsigned height)
{
    return sample->crop_y + y * sample->crop_height / height;
}

static uint16_t sample_pixel(const ArtSample *sample, const uint16_t *row, unsigned x, unsigned y)
{
    const uint16_t value = row[x];
    const uint16_t shaded = sample->shade.red[value >> 11] |
        sample->shade.green[(value >> 5) & 63] | sample->shade.blue[value & 31];
    if (sample->wet) {
        /* Anchor sparse diagonal streaks to the artwork's pixel grid. */
        const unsigned stripe = sample->crop_x + x + y / 3;
        if (stripe % 17 == 5 && (y + 7 * (stripe / 17)) % 23 < 7)
            return rain_highlight(shaded);
    }
    return shaded;
}

static uint16_t blend_color(uint16_t day, uint16_t night, unsigned mix)
{
    const unsigned daylight = 255 - mix;
    unsigned r = (day >> 11) * daylight + (night >> 11) * mix + 127;
    unsigned g = ((day >> 5) & 63) * daylight + ((night >> 5) & 63) * mix + 127;
    unsigned b = (day & 31) * daylight + (night & 31) * mix + 127;
    r = (r + 1 + (r >> 8)) >> 8;
    g = (g + 1 + (g >> 8)) >> 8;
    b = (b + 1 + (b >> 8)) >> 8;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

bool ja2_hud_art_draw(const Ja2HudArtPack *pack, const Ja2HudTerrainTheme *theme,
                      Ja2HudArtRole role, Ja2HudArtSide side, const Ja2HudArtSurface *surface,
                      Ja2HudArtRect rect)
{
    if (!pack || !theme || !valid_target(surface, rect))
        return false;
    const char *token = role == JA2_HUD_ART_LANDSCAPE ? theme->landscape : theme->landmark;
    if (!token)
        return false;
    const bool rain = theme->weather == JA2_HUD_WEATHER_RAIN || theme->weather == JA2_HUD_WEATHER_THUNDER;
    const ArtImage *wet_day = rain ? find_weather_pair(pack, role, side, token, "rain") : NULL;
    const ArtImage *day = wet_day ? wet_day : find_resident(pack, role, side, token);
    const unsigned mix = theme->light == JA2_HUD_LIGHT_UNKNOWN ? 0 :
        (theme->night_mix > 255 ? 255 : theme->night_mix);
    const ArtImage *wet_night = mix && rain ? find_weather_pair(pack, role, side, token, "rain-night") : NULL;
    const ArtImage *night = wet_night;
    if (mix && !night && !wet_day)
        night = find_weather_pair(pack, role, side, token, "night");
    if (!day && !night)
        return false;

    const unsigned dst_width = (unsigned)rect.width, dst_height = (unsigned)rect.height;
    Ja2HudTerrainTheme light = *theme;
    if (night)
        light.night_mix = 0;
    const bool only_night = night && (!day || mix == 255);
    const ArtSample first = only_night ?
        make_sample(night, dst_width, dst_height, &light, wet_night != NULL) :
        make_sample(day, dst_width, dst_height, &light, wet_day != NULL);
    const bool blend = night && !only_night;
    const ArtSample second = blend ?
        make_sample(night, dst_width, dst_height, &light, wet_night != NULL) : first;
    unsigned previous_y1 = 0, previous_y2 = 0;
    for (unsigned y = 0; y < dst_height; ++y) {
        uint16_t *target = surface->pixels + ((size_t)rect.y + y) * surface->stride + rect.x;
        const unsigned y1 = sample_y(&first, y, dst_height);
        const unsigned y2 = blend ? sample_y(&second, y, dst_height) : y1;
        if (y && !first.wet && (!blend || !second.wet) && y1 == previous_y1 && y2 == previous_y2) {
            memcpy(target, target - surface->stride, (size_t)dst_width * sizeof(*target));
            continue;
        }
        previous_y1 = y1;
        previous_y2 = y2;
        const uint16_t *row1 = first.image->pixels + (size_t)y1 * first.image->width + first.crop_x;
        if (blend) {
            const uint16_t *row2 = second.image->pixels + (size_t)y2 * second.image->width + second.crop_x;
            for (unsigned x = 0, x1 = 0, x2 = 0; x < dst_width; ++x, x1 += first.step_x, x2 += second.step_x)
                target[x] = blend_color(sample_pixel(&first, row1, x1 >> 16, y1),
                    sample_pixel(&second, row2, x2 >> 16, y2), mix);
        } else {
            for (unsigned x = 0, sx = 0; x < dst_width; ++x, sx += first.step_x)
                target[x] = sample_pixel(&first, row1, sx >> 16, y1);
        }
    }
    return true;
}
