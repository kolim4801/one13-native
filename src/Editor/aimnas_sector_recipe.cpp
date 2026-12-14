// Modified 2026-12-13 by the JA2 Native Port contributors: dispatch verified AIMNAS recipes from the native editor.
#include "aimnas_sector_recipe.h"
#include "aimnas_map_tools.h"
#include "aimnas_recipe_workspace.h"
#include "ja2n_sha256.h"
#include <algorithm>
#include <cstdio>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_file_raii.h>
#include <vfs/Core/vfs_profile.h>
#include <vfs/Core/Location/vfs_directory_tree.h>

namespace {

struct OutputMap {
    size_t size;
    const char *digest;
};

struct MapEdition {
    const char *stockH13;
    const char *stockH14;
    OutputMap alma;
    OutputMap warehouse;
};

constexpr char SharedSourceH13[] = "dc8865e6e2ec12a190199e6c12277b9b1a780c9a7f9a9cd799632cdcb9aac8c1";
constexpr OutputMap SharedAlma{1446324, "e9c2233a49bae1055c4bf9a83fb1d5be5dce18220c7c206ca845f3ef9e00ff97"};

constexpr MapEdition SupportedEditions[] = {
    // The verified English and French inputs match.
    {SharedSourceH13, "f51b1d8658d27d62f6c63b38790c55bf00f8bdabb7bf798a485c1c9a924810a7",
     SharedAlma, {1478140, "b2e8d11225786fc5c19f0488b03c8c9359f0c30d658b6c5f8bc6086b8c69a34d"}},
    {SharedSourceH13, "d31b3c2dd70410d92596a540f96806279bdfcfba0c492606f98250b14db173cd",
     SharedAlma, {1477909, "4bd745a1941b137bf4697e230a8b9ea82bd213e961357642ca6f0a575ea17404"}},
    {"7dfa4b2c1faa6eb82d21b56f86513fc9a288b242e24143fc73e7f25628ad7320",
     "618d138e6126ec897d2e988f39b6139f56334ecae5bf9343a432a3fce7a9cdc1",
     {1445246, "7b2bf5301179140268d24d111fb8dce466c2ed28832192bd7a58f03bdf0b0945"},
     {1477370, "0179234ed2ef1d2f608a9947c98770fc103974e669805d2bd6f1d2e227dc3652"}},
};

std::string MapFingerprint(const char *path, std::initializer_list<size_t> allowedSizes)
{
    vfs::COpenReadFile source{vfs::Path(path)};
    size_t size = source->getSize();
    if (std::find(allowedSizes.begin(), allowedSizes.end(), size) == allowedSizes.end())
        throw std::runtime_error(std::string("unsupported installed map ") + path);

    ja2n::Sha256 hash;
    vfs::Byte buffer[8192];
    while (size) {
        const auto count = std::min(sizeof buffer, size);
        if (source->read(buffer, count) != count)
            throw std::runtime_error(std::string("could not read installed map ") + path);
        hash.update(buffer, count);
        size -= count;
    }
    return hash.hex();
}

size_t NormalizeGeneratedMapHeader(const char *path, size_t size, int rows, int cols)
{
    // The v7.31 map header records the editor's SOLDIERTYPE ABI size, which
    // LoadWorld reads and discards. Actual map placements have their own format.
    // Keep the established Unix value in generated maps on every platform.
    const vfs::Byte mapPrefix[] = {0, 0, static_cast<vfs::Byte>(0xe0), 0x40, 31, static_cast<vfs::Byte>(rows & 0xff), static_cast<vfs::Byte>((rows >> 8) & 0xff), 0, 0, static_cast<vfs::Byte>(cols & 0xff), static_cast<vfs::Byte>((cols >> 8) & 0xff), 0, 0};
    constexpr vfs::Byte soldierLayout[] = {0x44, 0x07, 0, 0}; // 1860, little endian
    constexpr size_t soldierLayoutOffset = 21;
    vfs::Byte header[soldierLayoutOffset + sizeof soldierLayout]{};
    const vfs::Path filePath(path);
    size_t actualSize = 0;
    {
        vfs::COpenReadFile file(filePath);
        actualSize = file->getSize();
        if ((size == 0 ? actualSize <= sizeof header : actualSize != size) ||
            file->read(header, sizeof header) != sizeof header ||
            !std::equal(std::begin(mapPrefix), std::end(mapPrefix), header))
            throw std::runtime_error("generated map has an unexpected size or header");
    }

    if (std::equal(std::begin(soldierLayout), std::end(soldierLayout), header + soldierLayoutOffset))
        return actualSize;
    vfs::COpenWriteFile file(filePath, true, false);
    file->setWritePosition(soldierLayoutOffset, vfs::IBaseFile::SD_BEGIN);
    if (file->write(soldierLayout, sizeof soldierLayout) != sizeof soldierLayout)
        throw std::runtime_error("could not normalize the generated map header");
    return actualSize;
}

const OutputMap &VerifiedAlmaOutput(bool needsAlma)
{
    const auto h13 = needsAlma ? MapFingerprint("MAPS/H13.dat", {280893}) : std::string{};
    const auto h14 = MapFingerprint("MAPS/H14.dat", {293295});
    const auto end = std::end(SupportedEditions);
    const auto edition = std::find_if(std::begin(SupportedEditions), end, [&](const MapEdition &item) {
        return h14 == item.stockH14 && (!needsAlma || h13 == item.stockH13);
    });
    if (edition == end)
        throw std::runtime_error(needsAlma ?
            "unsupported original pair of H13 and H14 maps" : "unsupported original H14 map");
    return needsAlma ? edition->alma : edition->warehouse;
}

const OutputMap &VerifiedWetlandOutput()
{
    constexpr char sharedStock[] = "86ea7b68e9c784b33ad551bee662fbfbb90c74ae3f105fe5d7658fc91bbb6b9c";
    constexpr char russianStock[] = "875e582077cab3f795c2109e5b4ddae4a0e6d8e5cb3f7b5e178de0584a42dacd";
    static constexpr OutputMap shared{1550120, "118de2a1d5d9db410900335722974c3c451602fbb1599ce717a1d8aeffd0a568"};
    static constexpr OutputMap russian{1549867, "8fbafbc659ce4bd97518a45b9200b4fa2b6f6f777627d2dc0421779ee48bdc74"};
    const auto stock = MapFingerprint("MAPS/H15.dat", {281331, 281417});
    if (stock == sharedStock)
        return shared;
    if (stock == russianStock)
        return russian;
    throw std::runtime_error("unsupported original H15 map");
}

const OutputMap &VerifiedPrisonOutput()
{
    constexpr char sharedStock[] = "d469542aa909aca24a8accb071e91fdb9e70cfa762b83950c7e2f20e01c03f52";
    constexpr char russianStock[] = "1a4e49852a1dffa8c636cfc3eb58f2ef042fe4b84e14f34149a07ea7e0b475e2";
    static const OutputMap sharedOut{1589422, "edd8783e32ce0545891fde2104505e967a5808872ccc558bff5807a39b8b0e26"};
    static const OutputMap russianOut{1588036, "a968a9332e9dbd53c0f67f4eebfd53f6ae7d354efd4495a7355e5c632d9daa4d"};
    const auto stock = MapFingerprint("MAPS/I14.dat", {299741});
    if (stock == sharedStock)
        return sharedOut;
    if (stock == russianStock)
        return russianOut;
    throw std::runtime_error("unsupported original I14 map");
}

const OutputMap &VerifiedPrisonMineOutput()
{
    constexpr char sharedStock[] = "34167a9710a11263040afd2982db520a5ae24380a3ab0ed57a3297cc27684f38";
    constexpr char germanStock[] = "d3b2690e735e52c9fa88c8ccaff759f415639da88f17fdebb574b2d3d5a76ab6";
    constexpr char russianStock[] = "9d94b23085dbdb6a1fa3b5b25a10251f87638f8f683d3e1bec967e43f8abafdd";
    static const OutputMap sharedOut{313126, "d76cd1193194be1de89b16cfb274f86d74ec5966f7d547b2a95cd3905e94bb4e"};
    static const OutputMap germanOut{312895, "243544a1a491d4d6968c3f43015c3b0d5dd476f1740b208cb318c254c2df3414"};
    static const OutputMap russianOut{311971, "676f9c1cadbee07518c80fed718ce9657877bbc76fd901e7f9ab467982ecdafa"};
    const auto stock = MapFingerprint("MAPS/I14_b1.dat", {298348});
    if (stock == sharedStock)
        return sharedOut;
    if (stock == germanStock)
        return germanOut;
    if (stock == russianStock)
        return russianOut;
    throw std::runtime_error("unsupported original I14_b1 map");
}

struct Recipe {
    const char *outputName;
    const char *stagedMap;
    int rows;
    int cols;
    const OutputMap &(*verifiedOutput)();
    void (*build)();
};

const Recipe Alma{"H13.dat", "MAPS/ALMAALLQA.dat", 360, 360,
    []() -> const OutputMap & { return VerifiedAlmaOutput(true); }, aimnas_map::RebuildH13};
const Recipe Warehouse{"H14.dat", "MAPS/ALMAH14QA.dat", 360, 360,
    []() -> const OutputMap & { return VerifiedAlmaOutput(false); }, aimnas_map::RebuildH14};
const Recipe Wetland{"H15.dat", "MAPS/ALMAH15QA.dat", 360, 360, VerifiedWetlandOutput, aimnas_map::RebuildH15};
const Recipe Prison{"I14.dat", "MAPS/ALMAI14QA.dat", 360, 360, VerifiedPrisonOutput, aimnas_map::RebuildI14};
const Recipe PrisonMine{"I14_b1.dat", "MAPS/ALMAI14B1QA.dat", 160, 160, VerifiedPrisonMineOutput, aimnas_map::RebuildI14B1};

const Recipe *selectedRecipe = nullptr;
bool batchRequested = false;
int recipeStatus = 1;

bool OutputInMountedData(vfs::CProfileStack &stack)
{
    for (auto profile = stack.begin(); !profile.end(); profile.next()) {
        for (auto location = profile.value()->begin(); !location.end(); location.next()) {
            if (auto *writable = dynamic_cast<vfs::CDirectoryTree *>(location.value())) {
                if (ja2n_aimnas_recipe_output_in(writable->getRealPath().to_string().c_str()))
                    return true;
            } else if (auto *readable = dynamic_cast<vfs::CReadOnlyDirectoryTree *>(location.value())) {
                if (ja2n_aimnas_recipe_output_in(readable->getRealPath().to_string().c_str()))
                    return true;
            }
        }
    }
    return false;
}

} // namespace

bool ja2n_aimnas_recipe_requested()
{
    return selectedRecipe != nullptr || batchRequested;
}

bool ja2n_prepare_aimnas_recipe(AimnasRecipeSector sector, const char *output)
{
    const auto &recipe = sector == AimnasRecipeSector::H13 ? Alma :
        sector == AimnasRecipeSector::H14 ? Warehouse :
        sector == AimnasRecipeSector::H15 ? Wetland :
        sector == AimnasRecipeSector::I14 ? Prison : PrisonMine;
    if (!ja2n_prepare_aimnas_workspace(output, recipe.outputName))
        return false;
    selectedRecipe = &recipe;
    return true;
}

bool ja2n_prepare_aimnas_batch(const char *stagingDirectory)
{
    if (!ja2n_prepare_aimnas_batch_workspace(stagingDirectory))
        return false;
    batchRequested = true;
    return true;
}

bool ja2n_mount_aimnas_recipe_workspace()
{
    auto *vfs = getVFS();
    auto *stack = vfs->getProfileStack();
    if (OutputInMountedData(*stack)) {
        std::fprintf(stderr, "AIMNAS output must be outside mounted campaign data\n");
        return false;
    }
    const auto root = vfs::Path(ja2n_aimnas_recipe_workspace_root());
    auto profile = std::make_unique<vfs::CVirtualProfile>(vfs::String("aimnas-recipe-workspace"), root, true);
    auto location = std::make_unique<vfs::CDirectoryTree>(vfs::Path(), root);
    if (!location->init())
        return false;
    stack->pushProfile(profile.get());
    auto *mounted = profile.release();
    auto *directory = location.release();
    mounted->addLocation(directory);
    return vfs->addLocation(directory, mounted);
}

size_t aimnas_map::NormalizeGeneratedMapHeader(const char *path, size_t expectedSize, int rows, int cols)
{
    return ::NormalizeGeneratedMapHeader(path, expectedSize, rows, cols);
}

void ja2n_run_aimnas_recipe()
{
    if (batchRequested) {
        try {
            aimnas_map::RunAimnasBatch();
            recipeStatus = 0;
        } catch (const std::exception &error) {
            std::fprintf(stderr, "AIMNAS batch generation failed: %s\n", error.what());
        }
        return;
    }
    const auto &recipe = *selectedRecipe;
    try {
        const auto &expected = recipe.verifiedOutput();
        recipe.build();
        const size_t actualSize = NormalizeGeneratedMapHeader(recipe.stagedMap, expected.size, recipe.rows, recipe.cols);
        const std::string actualDigest = MapFingerprint(recipe.stagedMap, {actualSize});
        if (actualDigest != expected.digest)
            throw std::runtime_error("generated map did not match verified result (size=" + std::to_string(actualSize) + ", sha256=" + actualDigest + ")");
        if (!ja2n_aimnas_recipe_publish(recipe.stagedMap))
            throw std::runtime_error("could not publish verified map");
        recipeStatus = 0;
        std::printf("AIMNAS %.3s generated %s (%dx%d, SHA-256 %s)\n",
            recipe.outputName, recipe.outputName, recipe.rows, recipe.cols, expected.digest);
    } catch (const std::exception &error) {
        std::fprintf(stderr, "AIMNAS %s generation failed: %s\n", recipe.outputName, error.what());
    }
}

int ja2n_aimnas_recipe_exit_status()
{
    return recipeStatus;
}
