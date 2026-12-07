// E-2a: Windows v151 mercenary route records through the production save/load code.
#include "Types.h"
#include "FileMan.h"
#include "Overhead.h"
#include "Strategic Pathing.h"
#include "save_disk_mirrors.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

BOOLEAN SaveMercPathFromSoldierStruct(HWFILE file, UINT8 soldier);
BOOLEAN LoadMercPathToSoldierStruct(HWFILE file, UINT8 soldier);

namespace {
constexpr UINT8 soldier = 1;
constexpr HWFILE file = 1;
constexpr size_t count_size = 4;
constexpr size_t node_size = 20;
static_assert(JA2N_DISK_SIZE_PathSt == node_size, "Windows i686 PathSt size");

// Layout oracle: sector at 0, ETA at 4, speed at 8, padding at 9,
// and 32-bit next/previous pointers at 12/16. Old pointer bytes are opaque.
constexpr unsigned char windows_route[] = {
    3, 0, 0, 0,
    0x15, 1, 0, 0,  0x04, 0x03, 0x02, 0x01,  1, 0xaa, 0xbb, 0xcc,  0x10, 0x20, 0x30, 0,  0, 0, 0, 0,
    0x16, 1, 0, 0,  0x24, 0x23, 0x02, 0x01,  0, 0xdd, 0xee, 0xff,  0x40, 0x50, 0x60, 0,  0x70, 0x80, 0x90, 0,
    0x28, 1, 0, 0,  0x44, 0x43, 0x02, 0x01,  1, 0x11, 0x22, 0x33,  0, 0, 0, 0,  0xa0, 0xb0, 0xc0, 0,
};
constexpr size_t route_size = count_size + 3 * node_size;
static_assert(sizeof(windows_route) == route_size, "v151 route fixture size");

std::vector<unsigned char> bytes;
size_t position;

#define CHECK(condition) do { \
    if (!(condition)) { \
        std::fprintf(stderr, "line %d, stream %zu/%zu: %s\n", __LINE__, position, bytes.size(), #condition); \
        std::abort(); \
    } \
} while (0)
}

// Only the route slot and byte stream are needed from the game. Keep inventory empty.
SOLDIERTYPE Menptr[TOTAL_SOLDIERS];
SOLDIERTYPE::SOLDIERTYPE() = default;
SOLDIERTYPE::~SOLDIERTYPE() = default;
Inventory::Inventory(int) {}
Inventory::~Inventory() = default;
OBJECTTYPE::~OBJECTTYPE() = default;
StackedObjectData::~StackedObjectData() = default;
ObjectData::~ObjectData() = default;

BOOLEAN FileRead(HWFILE handle, PTR destination, UINT32 requested, UINT32 *read)
{
    CHECK(handle == file);
    *read = std::min<size_t>(requested, bytes.size() - position);
    if (*read)
        std::memcpy(destination, bytes.data() + position, *read);
    position += *read;
    return *read == requested;
}

BOOLEAN FileWrite(HWFILE handle, PTR source, UINT32 requested, UINT32 *written)
{
    CHECK(handle == file && position == bytes.size());
    const auto *first = static_cast<const unsigned char *>(source);
    bytes.insert(bytes.end(), first, first + requested);
    position += requested;
    *written = requested;
    return TRUE;
}

INT32 FileGetPos(HWFILE handle)
{
    CHECK(handle == file);
    return position;
}

void RemoveGroupWaypoints(UINT8)
{
    CHECK(false);
}

int main()
{
    PathSt *&route = Menptr[soldier].pMercPath;
    // Test the mirror directly, as the list loader sets both links itself.
    PathSt node{};
    node.pNext = node.pPrev = &node;
    ja2n_unpack_PathSt(&node, windows_route + count_size + node_size);
    CHECK(node.uiSectorId == 0x116 && node.uiEta == 0x01022324 && node.fSpeed == FALSE);
    CHECK(node.pNext == nullptr && node.pPrev == nullptr);

    bytes.assign(windows_route, windows_route + route_size);
    bytes.push_back(0x5a); // The next save field must remain unread.
    CHECK(LoadMercPathToSoldierStruct(file, soldier));
    CHECK(position == route_size);
    auto *first = route;
    CHECK(first && first->pPrev == nullptr);
    CHECK(first->uiSectorId == 0x115 && first->uiEta == 0x01020304 && first->fSpeed == TRUE);
    auto *second = first->pNext;
    CHECK(second && second->pPrev == first);
    CHECK(second->uiSectorId == 0x116 && second->uiEta == 0x01022324 && second->fSpeed == FALSE);
    auto *third = second->pNext;
    CHECK(third && third->pPrev == second && third->pNext == nullptr);
    CHECK(third->uiSectorId == 0x128 && third->uiEta == 0x01024344 && third->fSpeed == TRUE);

    bytes.clear();
    position = 0;
    CHECK(SaveMercPathFromSoldierStruct(file, soldier));
    CHECK(bytes.size() == route_size);
    std::vector<unsigned char> expected(windows_route, windows_route + route_size);
    for (size_t start = count_size; start < route_size; start += node_size)
        std::fill(expected.begin() + start + 9, expected.begin() + start + node_size, 0);
    CHECK(bytes == expected);
    route = ClearStrategicPathList(route, -1);

    // Every short prefix must be rejected, including EOF after two valid nodes.
    // Keep a pre-existing path to check that a failed load never publishes a partial list.
    route = &node;
    for (size_t length = 0; length < route_size; ++length) {
        bytes.assign(windows_route, windows_route + length);
        position = 0;
        CHECK(!LoadMercPathToSoldierStruct(file, soldier));
        CHECK(position == length && route == &node);
    }
    route = nullptr;
}
