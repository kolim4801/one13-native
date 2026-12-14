// Modified 2026-12-12 by the JA2 Native Port contributors: original PixelLab laptop graphics and campaign badges.
#ifndef JA2N_FIELD_WEB_ART_H
#define JA2N_FIELD_WEB_ART_H

#include "FieldWebPixelLab.inc"
#include "FieldWebTextures.inc"
#include "FieldWebClothTextures.inc"
#include "FieldWebFundArt.inc"

typedef enum {
    WEB_PULSE,
    WEB_HOVER,
    WEB_STILL,
} FieldWebMotion;

typedef struct {
    int x, y, size, scale;
    unsigned frame_ms, background;
    FieldWebMotion motion;
    const unsigned *palette;
    unsigned palette_size;
    const char *pixels;
} FieldWebTile;

#define WEB_RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#define WEB_ART(name) pixellab_##name##_palette, sizeof pixellab_##name##_palette / sizeof(unsigned), pixellab_##name##_pixels
static const FieldWebTile field_web_tiles[] = {
    {301, 149, 36, 3, 155, WEB_RGB(30, 45, 93), WEB_PULSE, WEB_ART(directory)},
    {378, 113, 24, 3, 210, WEB_RGB(214, 194, 149), WEB_HOVER, WEB_ART(courier)},
    {32, 113, 20, 3, 150, WEB_RGB(64, 59, 43), WEB_PULSE, WEB_ART(garage)},
    {457, 15, 24, 1, 220, WEB_RGB(250, 248, 239), WEB_PULSE, WEB_ART(depot)},
    {392, 122, 28, 3, 120, WEB_RGB(21, 21, 29), WEB_PULSE, WEB_ART(radio)},
    {230, 15, 18, 2, 300, WEB_RGB(142, 93, 57), WEB_PULSE, WEB_ART(board)},
    {47, 75, 36, 3, 110, WEB_RGB(42, 105, 154), WEB_HOVER, WEB_ART(flights)},
    {451, 17, 24, 1, 195, WEB_RGB(232, 230, 213), WEB_PULSE, WEB_ART(forum)},
    {39, 78, 28, 3, 260, WEB_RGB(111, 63, 68), WEB_PULSE, WEB_ART(fund)},
};
#undef WEB_RGB

enum { FIELD_WEB_TEXTURE_SIZE = 96, FIELD_WEB_TEXTURE_TONES = 8 };
struct FieldWebTexture {
    const char *pixels;
    int red, green, blue;
    int strength;
};
static constexpr FieldWebTexture field_web_paper = {field_web_paper_texture, 232, 219, 180, 4};
static constexpr FieldWebTexture field_web_steel = {field_web_steel_texture, 68, 61, 47, 5};
static constexpr FieldWebTexture field_web_cork = {field_web_cork_texture, 142, 93, 57, 7};
static constexpr FieldWebTexture field_web_site_textures[] = {
    {field_web_plaster_texture, 30, 45, 93, 5},
    {field_web_paper_texture, 214, 194, 149, 5},
    field_web_steel,
    {field_web_paper_texture, 249, 246, 232, 3},
    {field_web_steel_texture, 24, 23, 31, 4},
    field_web_cork,
    {field_web_paper_texture, 42, 105, 154, 4},
    {field_web_plaster_texture, 232, 230, 213, 3},
    {field_web_canvas_texture, 111, 63, 68, 7},
};
static constexpr FieldWebTexture field_web_fund_paper = {field_web_paper_texture, 248, 238, 215, 3};

struct FieldWebFundBrand {
    const char *campaign;
    FieldWebTile badge;
    FieldWebTexture cloth;
};

#define FUND_BRAND(id, name, r, g, b) {id, {39, 78, 28, 3, 260, 0, WEB_STILL, WEB_ART(name)}, \
    {field_web_canvas_texture, r, g, b, 7}}
static constexpr FieldWebFundBrand field_web_fund_brands[] = {
    FUND_BRAND("arulco-revisited", arulco_revisited, 82, 64, 47),
    FUND_BRAND("ja2-113", ja2_113, 63, 77, 51),
    FUND_BRAND("tracona-expanded", tracona_expanded, 64, 75, 58),
    FUND_BRAND("tracona-ub", tracona_ub, 60, 76, 97),
    FUND_BRAND("ub-b2b", ub_b2b, 77, 69, 58),
    FUND_BRAND("ub-shady-job", ub_shady_job, 76, 58, 76),
    FUND_BRAND("ub-sierra-gorda", ub_sierra_gorda, 60, 71, 84),
    FUND_BRAND("ub-sog69", ub_sog69, 87, 67, 45),
    FUND_BRAND("tc-urban-chaos", tc_urban_chaos, 84, 57, 47),
    FUND_BRAND("tc-vengeance", tc_vengeance, 68, 59, 52),
    FUND_BRAND("tc-wildfire", tc_wildfire, 66, 72, 49),
    FUND_BRAND("tc-deidranna-lives", tc_deidranna_lives, 81, 57, 54),
    FUND_BRAND("tc-arulco-vacations", tc_arulco_vacations, 57, 81, 74),
    FUND_BRAND("tc-night-ops", tc_night_ops, 48, 65, 81),
    FUND_BRAND("tc-aimnas", tc_aimnas, 71, 70, 47),
    FUND_BRAND("tc-afs", tc_afs, 63, 71, 67),
    FUND_BRAND("tc-renegade-republic", tc_renegade_republic, 65, 69, 70),
    FUND_BRAND("tc-biohazard", tc_biohazard, 58, 76, 63),
    FUND_BRAND("tc-bloody-grounds", tc_bloody_grounds, 80, 57, 51),
    FUND_BRAND("tc-fight-for-freedom", tc_fight_for_freedom, 57, 69, 82),
    FUND_BRAND("tc-sweet-revenge", tc_sweet_revenge, 87, 58, 65),
    FUND_BRAND("tc-san-amaro", tc_san_amaro, 64, 78, 91),
    FUND_BRAND("tc-metavira", tc_metavira, 60, 77, 58),
    FUND_BRAND("tc-legion2", tc_legion2, 70, 73, 62),
    FUND_BRAND("ub-critical-edge", ub_critical_edge, 62, 70, 83),
    FUND_BRAND("ub-hard-to-die", ub_hard_to_die, 79, 58, 68),
    FUND_BRAND("ub-rubicon", ub_rubicon, 62, 71, 88),
};
#undef FUND_BRAND
#undef WEB_ART
static_assert(sizeof(field_web_paper_texture) == FIELD_WEB_TEXTURE_SIZE * FIELD_WEB_TEXTURE_SIZE + 1, "paper texture size");
static_assert(sizeof(field_web_steel_texture) == sizeof(field_web_paper_texture), "steel texture size");
static_assert(sizeof(field_web_cork_texture) == sizeof(field_web_paper_texture), "cork texture size");
static_assert(sizeof(field_web_canvas_texture) == sizeof(field_web_paper_texture), "canvas texture size");
static_assert(sizeof(field_web_plaster_texture) == sizeof(field_web_paper_texture), "plaster texture size");

#endif
