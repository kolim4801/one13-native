// Unit test for the VirtualAlloc/VirtualFree shim in win_api_posix.cpp (M4/A-D4): MEM_RELEASE
// really unmaps (7z MidAlloc/BigAlloc and MemMan MemAllocLocked all release through it) and
// MEM_DECOMMIT discards page contents. Own code, no game data.
// Build: c++ -std=c++17 -I src/platform tests/unit/vmem_test.cpp src/platform/win_api_posix.cpp
//        src/platform/wstr16.cpp src/platform/path_ci.cpp -o vmem_test && ./vmem_test
#include "win_types.h"
#include "win_api.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

static bool mapped(const void *p) { // is the address backed by a mapping in /proc/self/maps?
  FILE *f = fopen("/proc/self/maps", "r"); if (!f) return false;
  char line[512]; uintptr_t a = (uintptr_t)p; bool found = false;
  while (!found && fgets(line, sizeof line, f)) {
    uintptr_t lo, hi;
    if (sscanf(line, "%lx-%lx", &lo, &hi) == 2 && a >= lo && a < hi) found = true;
  }
  fclose(f); return found;
}

int main() {
  const SIZE_T n = 4u << 20;
  LPVOID p = VirtualAlloc(nullptr, n, MEM_COMMIT, PAGE_READWRITE);
  CHECK(p != nullptr);
  volatile unsigned char *c = (unsigned char *)p;
  c[0] = 1; c[n - 1] = 2; // fault both end pages in
  CHECK(mapped(p));

  CHECK(VirtualFree(p, 4096, MEM_DECOMMIT)); // discard the first page only
  CHECK(c[0] == 0);                          // anon reads come back zeroed, like a fresh commit
  CHECK(c[n - 1] == 2);                      // untouched pages survive
  CHECK(VirtualAlloc(p, n, MEM_COMMIT, PAGE_READWRITE) == p); // re-commit is a no-op
  CHECK(!VirtualFree(p, n, MEM_RELEASE));    // Win32: MEM_RELEASE takes size 0 only
  CHECK(VirtualFree(p, 0, MEM_RELEASE));
  CHECK(!mapped(p));                         // A-D4 core: the unmap really happened
  CHECK(!VirtualFree(p, 0, MEM_RELEASE));    // double release fails
  CHECK(!VirtualFree((LPVOID)0x1234, 0, MEM_RELEASE)); // stray pointer is rejected

  LPVOID q = VirtualAlloc(nullptr, 1u << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  CHECK(q != nullptr && VirtualFree(q, 0, MEM_RELEASE) && !mapped(q)); // full 7z alloc/free cycle

  printf("%s: %d failure(s)\n", fails ? "FAILED" : "ALL OK", fails);
  return fails;
}
