#include "ja2c_campaign.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Engine IDs come from src/local.h. 1440x1080 uses the existing custom mode. */
enum { CUSTOM_RESOLUTION = 25 };
static const char settings_section[] = "Ja2 Settings";
static const char resolution_key[] = "SCREEN_RESOLUTION";
static const char custom_x_key[] = "CUSTOM_SCREEN_RESOLUTION_X";
static const char custom_y_key[] = "CUSTOM_SCREEN_RESOLUTION_Y";
static const char native_section[] = "Native";
static const char side_panels_key[] = "side_fields";

/* Smallest to largest within each group. Slot limits follow the engine HUDs. */
static const Ja2LauncherResolution resolutions[] = {
    {0, 640, 480, 6, false},
    {2, 800, 600, 8, false},
    {5, 1024, 768, 10, false},
    {12, 1280, 960, 10, false},
    {CUSTOM_RESOLUTION, 1440, 1080, 10, false},
    {4, 1280, 720, 8, true},
    {11, 1600, 900, 10, true},
    {20, 1920, 1080, 10, true},
};

const Ja2LauncherResolution* ja2c_launcher_resolutions(size_t* count) {
    *count = sizeof(resolutions) / sizeof(resolutions[0]);
    return resolutions;
}

const Ja2LauncherResolution* ja2c_recommend_resolution(bool wide, int slots) {
    size_t count;
    const Ja2LauncherResolution* choices = ja2c_launcher_resolutions(&count);
    for (size_t i = 0; i < count; ++i) {
        if (choices[i].wide == wide && choices[i].slots >= slots) return &choices[i];
    }
    return NULL;
}

static int read_resolution_value(const char* path, const char* key, int fallback) {
    char value[64];
    if (!ja2c_ini_get(path, settings_section, key, value, sizeof(value))) return fallback;
    char* end;
    long parsed = strtol(value, &end, 10);
    if (end == value || parsed < 0 || parsed > INT_MAX) return fallback;
    end = ja2c_trim_inplace(end);
    return *end == '\0' || *end == ';' || *end == '#' ? (int)parsed : fallback;
}

Ja2LauncherResolution ja2c_load_launcher_resolution(const char* game_dir) {
    char path[JA2C_MAX_PATH];
    if (!ja2c_ci_find(game_dir, "Ja2.ini", path, sizeof(path))) return resolutions[0];
    int id = read_resolution_value(path, resolution_key, 0);
    if (id == CUSTOM_RESOLUTION) {
        int width = read_resolution_value(path, custom_x_key, 640);
        int height = read_resolution_value(path, custom_y_key, 480);
        if (width < 640) width = 640;
        if (height < 480) height = 480;
        int slots = width < 800 || height < 600 ? 6 : (width < 1024 || height < 768 ? 8 : 10);
        return (Ja2LauncherResolution){id, width, height, slots, (int64_t)width * 9 == (int64_t)height * 16};
    }

    size_t count;
    const Ja2LauncherResolution* choices = ja2c_launcher_resolutions(&count);
    for (size_t i = 0; i < count; ++i) {
        if (choices[i].id == id) return choices[i];
    }
    /* Legacy fixed IDs stay usable. The engine classifies their HUD by ID. */
    int slots = id < 2 ? 6 : (id < 5 || id >= CUSTOM_RESOLUTION ? 8 : 10);
    return (Ja2LauncherResolution){id, 0, 0, slots, false};
}

bool ja2c_is_43_resolution(const Ja2LauncherResolution* resolution) {
    return resolution->width > 0 && (int64_t)resolution->width * 3 == (int64_t)resolution->height * 4;
}

bool ja2c_load_launcher_side_panels(const char* game_dir) {
    char path[JA2C_MAX_PATH], value[32];
    if (!ja2c_ci_find(game_dir, "Ja2.ini", path, sizeof(path)) ||
        !ja2c_ini_get(path, native_section, side_panels_key, value, sizeof(value))) return false;
    value[strcspn(value, ";#")] = '\0';
    const char* setting = ja2c_trim_inplace(value);
    return ja2c_strcasecmp(setting, "1") == 0 || ja2c_strcasecmp(setting, "on") == 0 ||
           ja2c_strcasecmp(setting, "true") == 0 || ja2c_strcasecmp(setting, "yes") == 0;
}

bool ja2c_set_launcher_side_panels(const char* game_dir, bool enabled) {
    char path[JA2C_MAX_PATH];
    ja2c_ci_dst(game_dir, "Ja2.ini", path, sizeof(path));
    return ja2c_ini_set(path, native_section, side_panels_key, enabled ? "1" : "0");
}

bool ja2c_set_launcher_resolution(const char* game_dir, const Ja2LauncherResolution* resolution) {
    char path[JA2C_MAX_PATH], id[16];
    ja2c_ci_dst(game_dir, "Ja2.ini", path, sizeof(path));
    snprintf(id, sizeof(id), "%d", resolution->id);
    const char* sections[4] = {settings_section, settings_section, settings_section, native_section};
    const char* keys[4] = {resolution_key};
    const char* values[4] = {id};
    size_t count = 1;
    char width[16], height[16], existing[32];
    if (resolution->id == CUSTOM_RESOLUTION) {
        snprintf(width, sizeof(width), "%d", resolution->width);
        snprintf(height, sizeof(height), "%d", resolution->height);
        keys[count] = custom_x_key;
        values[count++] = width;
        keys[count] = custom_y_key;
        values[count++] = height;
    }
    if (ja2c_is_43_resolution(resolution) &&
        !ja2c_ini_get(path, native_section, side_panels_key, existing, sizeof(existing))) {
        sections[count] = native_section;
        keys[count] = side_panels_key;
        values[count++] = "1";
    }
    return ja2c_ini_set_entries_in_sections(path, sections, keys, values, count);
}

int ja2c_save_resolution_slots(const char* path, uint64_t size) {
    /* See src/platform/save_layout_checks.cpp and SaveLoadGame.cpp. Since v120,
       the engine reads the real GAME_OPTIONS directly after the disk header. */
    enum { HEADER_SIZE = 1324, OPTIONS_SIZE = 515, SQUAD_SIZE_OFFSET = 10 };
    if (size < HEADER_SIZE + OPTIONS_SIZE) return 6;
    FILE* file = fopen(path, "rb");
    if (!file) return 6;
    unsigned char version[4];
    int slots = 6;
    if (fread(version, 1, sizeof(version), file) == sizeof(version) &&
        version[0] >= 120 && version[0] <= 160 && !version[1] && !version[2] && !version[3] &&
        fseek(file, HEADER_SIZE + SQUAD_SIZE_OFFSET, SEEK_SET) == 0) {
        int value = fgetc(file);
        if (value == 8 || value == 10) slots = value;
    }
    fclose(file);
    return slots;
}
