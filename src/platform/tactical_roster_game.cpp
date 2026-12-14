#include "tactical_roster.h"
#include "ja2_etrle.h"

#include "himage.h"
#include "vobject.h"
#include "vsurface.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_profile.h>
#include <vfs/Core/Interface/vfs_file_interface.h>
#include <vfs/Core/Interface/vfs_library_interface.h>

#include <cctype>
#include <cstring>
#include <exception>
#include <string>
#include <vector>

namespace {
const char compact_path[] = "INTERFACE\\bottom_bar.sti";

std::string normalized_owner(std::string path)
{
    for (auto &character : path)
        character = character == '\\' ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    if (path.compare(0, 2, "./") == 0)
        path.erase(0, 2);
    return path;
}

std::string physical_owner(const char *virtual_path)
{
    vfs::Path owner;
    auto *file = getVFS()->getReadFile(vfs::Path(virtual_path));
    return file && file->_getRealPath(owner) ? normalized_owner(owner.to_string()) : std::string{};
}

bool frame_matches(const ETRLEObject &frame, int width, int height)
{
    return frame.usWidth == width && frame.usHeight == height && frame.sOffsetX == 0 && frame.sOffsetY == 0;
}

struct RosterDonor {
    const char *path;
    int width;
    int slots;
};

bool load_donor(const RosterDonor &donor, std::vector<uint16_t> &raster, ETRLEObject &frame)
{
    const auto owner = physical_owner(donor.path);
    if (owner.empty() || owner == "data/" + normalized_owner(donor.path))
        return false;
    raster.assign(donor.width * JA2_WIDE_ROSTER_HEIGHT, 0);

    VOBJECT_DESC file{};
    file.fCreateFlags = VOBJECT_CREATE_FROMFILE;
    std::strcpy(file.ImageFile, donor.path);
    UINT32 source = 0;
    if (!AddVideoObject(&file, &source))
        return false;

    HVOBJECT image = nullptr;
    const bool usable = GetVideoObject(&image, source) && image->pPixData && image->p16BPPPalette &&
        GetVideoObjectETRLEProperties(image, &frame, 0) &&
        frame.uiDataOffset < image->uiSizePixData &&
        (frame_matches(frame, donor.width, JA2_WIDE_ROSTER_HEIGHT) ||
         (donor.width == JA2_COMPACT_ROSTER_WIDTH && frame_matches(frame, donor.width, JA2_SHORT_ROSTER_HEIGHT)));
    if (usable) {
        const auto *pixels = reinterpret_cast<const uint8_t *>(image->pPixData) + frame.uiDataOffset;
        ja2_etrle_walk(pixels, 0, 0, frame.usWidth, frame.usHeight, [&](int row, int col, int index) {
            raster[row * frame.usWidth + col] = image->p16BPPPalette[index];
        });
        ja2_tactical_clear_roster_button_key(raster.data(), frame.usWidth, Get16BPPColor(FROMRGB(0, 255, 0)));
    }
    DeleteVideoObjectFromIndex(source);
    return usable;
}
}

bool ja2_base_interface_art(const char *path, bool include_one13)
{
    const auto real_path = physical_owner(path);
    if (!real_path.empty()) {
        const auto asset = normalized_owner(path);
        return real_path == "data/" + asset || (include_one13 && real_path == "data-1.13/" + asset);
    }

    const vfs::Path requested(path);
    auto *filesystem = getVFS();
    const auto *selected = filesystem->getReadFile(requested);
    if (!selected)
        return false;
    vfs::Path directory, filename;
    requested.splitLast(directory, filename);
    for (auto profile = filesystem->getProfileStack()->begin(); !profile.end(); profile.next()) {
        if (profile.value()->getFile(requested) != selected)
            continue;
        auto *library = dynamic_cast<vfs::ILibrary *>(profile.value()->getLocation(directory));
        const auto owner = library ? normalized_owner(library->getName().to_string()) : std::string{};
        return owner == "data/interface.slf" || (include_one13 && owner == "data-1.13/interface.slf");
    }
    return false;
}

uint32_t ja2_tactical_roster_surface(const char *wide_path, uint32_t wide_object, int width, int slots)
{
    if (width != 800 && width != 1024)
        return 0;

    ETRLEObject wide{};
    if (!GetVideoObjectETRLEPropertiesFromIndex(wide_object, &wide, 0) ||
        !frame_matches(wide, width, JA2_WIDE_ROSTER_HEIGHT))
        return 0;

    // Preserve the effective wide sprite whenever it comes from a mod or a profile.
    const RosterDonor donors[] = {
        {slots == 10 ? "INTERFACE\\bottom_bar_8_1024x768.sti" : nullptr, width, 8},
        {slots <= 6 ? nullptr : (width == 800 ? "INTERFACE\\bottom_bar_800x600.sti" :
            "INTERFACE\\bottom_bar_1024x768.sti"), width, 6},
        {compact_path, JA2_COMPACT_ROSTER_WIDTH, 6}
    };
    std::vector<uint16_t> raster;
    ETRLEObject frame{};
    int source_slots = 0;
    try {
        if (physical_owner(wide_path) != "data/" + normalized_owner(wide_path))
            return 0;
        for (const auto &donor : donors) {
            if (donor.path && load_donor(donor, raster, frame)) {
                source_slots = donor.slots;
                break;
            }
        }
    } catch (const std::exception &) {
        return 0;
    }
    if (!source_slots)
        return 0;

    VSURFACE_DESC surface{};
    surface.fCreateFlags = VSURFACE_CREATE_DEFAULT | VSURFACE_SYSTEM_MEM_USAGE;
    surface.usWidth = width;
    surface.usHeight = JA2_WIDE_ROSTER_HEIGHT;
    surface.ubBitDepth = 16;
    UINT32 backing = 0;
    if (!AddVideoSurface(&surface, &backing))
        return 0;
    UINT32 pitch = 0;
    auto *pixels = reinterpret_cast<uint16_t *>(LockVideoSurface(backing, &pitch));
    const bool composed = pixels && ja2_tactical_compose_roster(raster.data(), frame.usWidth, frame.usHeight,
        source_slots, pixels, pitch / sizeof(*pixels), width, slots);
    if (pixels)
        UnLockVideoSurface(backing);
    if (composed)
        return backing;
    DeleteVideoSurfaceFromIndex(backing);
    return 0;
}
