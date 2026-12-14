#include "hud_art.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_file_raii.h>

#include <cstdio>
#include <exception>
#include <memory>
#include <string>
#include <utility>

namespace {
std::unique_ptr<Ja2HudArtPack, decltype(&ja2_hud_art_free)> art(nullptr, ja2_hud_art_free);

bool read_scenery(const char *filename, void *data, size_t length, void *)
{
    try {
        const auto path = vfs::Path("Interface/HudTerrain") + vfs::Path(filename);
        vfs::COpenReadFile open(path);
        if (open->getSize() == length && open->read(static_cast<vfs::Byte *>(data), length) == length)
            return true;
    } catch (const std::exception &) {
        // A failed read leaves the ordinary panel or another lighting variant available.
    }
    std::fprintf(stderr, "JA2 HUD scenery asset could not be loaded: %s\n", filename);
    return false;
}
}

void ja2_hud_art_reload(void)
{
    auto next = decltype(art)(ja2_hud_art_create(), ja2_hud_art_free);
    if (!next) {
        art.reset();
        return;
    }
    try {
        auto *fs = getVFS();
        const vfs::Path pattern("Interface/HudTerrain/*.sti");
        for (auto it = fs->begin(pattern); !it.end(); it.next()) {
            const auto path = it.value()->getPath();
            const auto name = it.value()->getName().to_string();
            bool accepted = false;
            try {
                vfs::COpenReadFile open(path);
                const auto size = open->getSize();
                if (size >= JA2_HUD_ART_STI_HEADER && size <= JA2_HUD_ART_MAX_STI_BYTES) {
                    vfs::Byte header[JA2_HUD_ART_STI_HEADER];
                    accepted = open->read(header, sizeof(header)) == sizeof(header)
                        && ja2_hud_art_index_sti(next.get(), name.c_str(), header, size);
                }
            } catch (const std::exception &) {
                // A failed asset read leaves that scene on the ordinary panel fallback.
            }
            if (!accepted)
                std::fprintf(stderr, "JA2 HUD scenery asset skipped: %s\n", name.c_str());
        }
    } catch (const std::exception &error) {
        std::fprintf(stderr, "JA2 HUD scenery could not be indexed: %s\n", error.what());
        art.reset();
        return;
    }
    art = std::move(next);
}

const Ja2HudArtPack *ja2_hud_art_current(void)
{
    return art.get();
}

void ja2_hud_art_prepare_current(const Ja2HudTerrainTheme *theme)
{
    ja2_hud_art_prepare(art.get(), theme, read_scenery, nullptr);
}
