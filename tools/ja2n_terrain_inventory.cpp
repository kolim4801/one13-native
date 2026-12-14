#include "hud_terrain_vfs.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_file_raii.h>
#include <vfs/Core/vfs_init.h>
#include <vfs/Core/vfs_profile.h>

#include <cstdio>
#include <cstring>
#include <exception>
#include <map>
#include <memory>
#include <string>

namespace {
const char *field(const char *text)
{
    return text ? text : "";
}

std::string tsv(std::string text)
{
    for (char &c : text)
        if (c == '\t' || c == '\r' || c == '\n')
            c = ' ';
    return text;
}

std::string profile_for(const vfs::Path &path, vfs::tReadableFile *file)
{
    auto *stack = getVFS()->getProfileStack();
    for (auto it = stack->begin(); !it.end(); it.next()) {
        auto *profile = it.value();
        if (getVFS()->getReadFile(path, profile->cName) == file)
            return tsv(profile->cName.utf8());
    }
    return {};
}

bool dat_file(const std::string &name)
{
    if (name.size() < 4)
        return false;
    const auto suffix = name.size() - 4;
    return name[suffix] == '.' && (name[suffix+1] == 'd' || name[suffix+1] == 'D')
        && (name[suffix+2] == 'a' || name[suffix+2] == 'A')
        && (name[suffix+3] == 't' || name[suffix+3] == 'T');
}

const char *theme_source(Ja2HudThemeSource source)
{
    switch (source) {
    case JA2_HUD_THEME_TERRAIN: return "terrain";
    case JA2_HUD_THEME_BUILTIN_TILESET: return "builtin-tileset";
    case JA2_HUD_THEME_CAMPAIGN_TILESET: return "campaign-tileset";
    case JA2_HUD_THEME_MAP: return "map";
    default: return "neutral";
    }
}

int inventory(const char *campaign, Ja2HudTilesetSpace tilesets)
{
    const std::string campaign_label = tsv(campaign);
    auto *fs = getVFS();
    std::unique_ptr<Ja2HudTerrainRules, decltype(&ja2_hud_terrain_free_rules)> rules(
        ja2_hud_terrain_rules_from_vfs(), ja2_hud_terrain_free_rules);
    /* Iterate the virtual directory, then open the winning file through normal VFS lookup. */
    std::map<std::string, vfs::Path> files;
    for (auto it = fs->begin(vfs::Path("MAPS/*")); !it.end(); it.next()) {
        const auto name = it.value()->getName().to_string();
        if (dat_file(name))
            files.emplace(name, it.value()->getPath());
    }
    if (files.empty()) {
        std::fprintf(stderr, "No effective MAPS/*.DAT resources in the mounted VFS\n");
        return 2;
    }

    std::puts("campaign\tnamespace\tfile\tprofile\tx\ty\tdepth\ttileset\trows\tcolumns\t"
              "saved_ambient\tstyle\tlandscape\tlandmark\ttheme_source\tstatus");
    unsigned entries = 0, unrecognized_names = 0, header_errors = 0;
    for (const auto &entry : files) {
        auto *file = fs->getReadFile(entry.second);
        std::printf("%s\t%s\t%s\t%s\t", campaign_label.c_str(), tilesets == JA2_HUD_TILESETS_UB ? "ub" : "ja2",
                    tsv(entry.first).c_str(), file ? profile_for(entry.second, file).c_str() : "");
        int x = 0, y = 0, depth = 0;
        const bool sector = ja2_hud_terrain_map_name(entry.first.c_str(), nullptr, &x, &y, &depth);
        if (sector)
            std::printf("%d\t%d\t%d\t", x, y, depth);
        else
            std::fputs("\t\t\t", stdout);

        Ja2HudMapHeader header{};
        bool ok = false;
        if (file) {
            try {
                vfs::COpenReadFile open(file);
                unsigned char buffer[25];
                const auto bytes = open->read(reinterpret_cast<vfs::Byte *>(buffer), sizeof(buffer));
                ok = ja2_hud_terrain_map_header(buffer, bytes, open->getSize(), &header);
            } catch (const std::exception &) {
                // A failed read is retained as a header error in the TSV.
            }
        }
        if (!ok) {
            std::puts("\t\t\t\t\t\t\t\tinvalid-header");
            ++header_errors;
            continue;
        }
        if (!sector)
            ++unrecognized_names;
        Ja2HudTerrainContext context{};
        context.campaign = campaign;
        context.map_file = entry.first.c_str();
        context.tileset_space = tilesets;
        context.x = x;
        context.y = y;
        context.depth = depth;
        context.tileset = header.tileset;
        context.terrain = -1;
        context.accessible = sector;
        context.exposure = header.saved_ambient ? JA2_HUD_EXPOSURE_UNKNOWN : JA2_HUD_EXPOSURE_SURFACE;
        context.outdoor_light = -1;
        context.map_light = -1;
        const auto theme = ja2_hud_terrain_resolve(rules.get(), &context);
        std::printf("%d\t%d\t%d\t%d\t%s\t%s\t%s\t%s\t%s\n", header.tileset, header.rows, header.columns,
                    header.saved_ambient, field(theme.style), theme.landscape, field(theme.landmark),
                    theme_source(theme.source), sector ? "header-read" : "unrecognized-name");
        ++entries;
    }
    std::fprintf(stderr, "%s: %u readable headers, %u unrecognized names, %u invalid headers\n",
                 campaign_label.c_str(), entries, unrecognized_names, header_errors);
    return header_errors ? 2 : 0;
}
}

int main(int argc, char **argv)
{
    if (argc != 4 || (std::strcmp(argv[2], "ja2") != 0 && std::strcmp(argv[2], "ub") != 0)) {
        std::fputs("Usage from the game directory: ja2n-terrain-inventory CAMPAIGN ja2|ub VFS-CONFIG.ini\n", stderr);
        return 1;
    }
    int status = 2;
    try {
        if (vfs_init::initVirtualFileSystem(vfs::Path(argv[3]))) {
            const auto space = std::strcmp(argv[2], "ub") == 0 ? JA2_HUD_TILESETS_UB : JA2_HUD_TILESETS_JA2;
            status = inventory(argv[1], space);
        } else {
            std::fputs("Could not initialize the selected VFS\n", stderr);
        }
    } catch (const std::exception &error) {
        std::fprintf(stderr, "Terrain inventory failed: %s\n", error.what());
    }
    vfs::CVirtualFileSystem::shutdownVFS();
    return status;
}
