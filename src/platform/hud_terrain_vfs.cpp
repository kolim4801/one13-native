#include "hud_terrain_vfs.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_file_raii.h>

#include <cstdio>
#include <exception>
#include <string>

Ja2HudTerrainRules *ja2_hud_terrain_rules_from_vfs()
{
    const vfs::Path path("Interface/HudTerrain/Themes.txt");
    try {
        auto *file = getVFS()->getReadFile(path);
        if (!file)
            return nullptr;

        vfs::COpenReadFile open(file);
        const auto size = open->getSize();
        if (size > JA2_HUD_RULES_MAX_BYTES) {
            std::fprintf(stderr, "JA2 HUD terrain manifest exceeds %d bytes\n", JA2_HUD_RULES_MAX_BYTES);
            return nullptr;
        }
        std::string text(size, '\0');
        if (size && open->read(reinterpret_cast<vfs::Byte *>(&text[0]), size) != size) {
            std::fprintf(stderr, "JA2 HUD terrain manifest could not be read completely\n");
            return nullptr;
        }

        size_t bad_line;
        auto *rules = ja2_hud_terrain_parse_rules(text.c_str(), text.size(), &bad_line);
        if (!rules)
            std::fprintf(stderr, "JA2 HUD terrain manifest rejected (line %zu)\n", bad_line);
        return rules;
    } catch (const std::exception &error) {
        std::fprintf(stderr, "JA2 HUD terrain manifest could not be opened: %s\n", error.what());
        return nullptr;
    }
}
