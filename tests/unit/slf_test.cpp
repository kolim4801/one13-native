// slf_test.cpp - H-14-Vis-F1 gate: CSLFLibrary must read SLF dir tables with their ON-DISK entry
// size (v1: 276 packed bytes, v2.0/iVersion>=0x200: 280 bytes with trailing CRC32). The unpacked
// bfVFS structs padded to 280/284 and desynced the table: v1 archives misparsed, and the first v2
// fix (a1cd95e) read 284-byte strides, turning the 10 UNIQUE GOG Ambient.slf names into false
// "duplicates" (CLibDirectory::addFile false -> init threw). Archives are synthesized byte-by-byte
// (no game data — a committed .slf would fail scripts/check-release.sh).
#include <vfs/Ext/slf/vfs_slf_library.h>
#include <vfs/Core/File/vfs_file.h>
#include <vfs/Core/vfs_file_raii.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static int g_fails = 0;
#define CHECK(cond)                                                                                \
  do {                                                                                             \
    if (!(cond)) {                                                                                 \
      printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                                       \
      g_fails++;                                                                                   \
    }                                                                                              \
  } while (0)

// ---- little-endian helpers -------------------------------------------------------------------
static void put_u16(std::vector<unsigned char> &v, unsigned x) {
  v.push_back((unsigned char)x);
  v.push_back((unsigned char)(x >> 8));
}
static void put_u32(std::vector<unsigned char> &v, unsigned long x) {
  for (int i = 0; i < 4; i++) v.push_back((unsigned char)(x >> (8 * i)));
}

struct EntrySpec {
  std::string name; // no directory part (flat library, like GOG Ambient.slf)
  std::string data;
  unsigned char state; // 0 = FILE_OK, 1 = FILE_OLD, 0xff = FILE_DELETED
};

// Build a complete SLF archive. Header is the natural (unaligned-padded) 532-byte LIBHEADER the
// game writes; dir entries use the version's packed on-disk stride (v1 276 / v2 280 + CRC).
static std::vector<unsigned char> build_slf(unsigned version, unsigned short sort,
                                             const std::vector<EntrySpec> &entries) {
  std::vector<unsigned char> v;
  // LIBHEADER (natural layout, 532 bytes): sLibName[256], sPathToLibrary[256], iEntries, iUsed,
  // iSort(u16), iVersion(u16), fContainsSubDirectories(u8), pad[3], iReserved
  v.insert(v.end(), 256, 0); // sLibName (empty)
  v.insert(v.end(), 256, 0); // sPathToLibrary (empty -> flat mount)
  put_u32(v, (unsigned)entries.size());
  put_u32(v, (unsigned)entries.size());
  put_u16(v, sort);
  put_u16(v, version);
  v.push_back(0); // fContainsSubDirectories
  v.push_back(0);
  v.push_back(0);
  v.push_back(0); // alignment padding to iReserved
  put_u32(v, 0);  // iReserved
  CHECK(v.size() == 532);
  // file data, then dir table (the table sits at the END of the archive)
  std::vector<size_t> offs, lens;
  for (const EntrySpec &e : entries) {
    offs.push_back(v.size());
    lens.push_back(e.data.size());
    v.insert(v.end(), e.data.begin(), e.data.end());
  }
  for (size_t i = 0; i < entries.size(); i++) {
    const EntrySpec &e = entries[i];
    char name[256];
    memset(name, 0, sizeof name);
    snprintf(name, sizeof name, "%s", e.name.c_str());
    v.insert(v.end(), name, name + 256);
    put_u32(v, offs[i]);
    put_u32(v, lens[i]);
    v.push_back(e.state);
    v.push_back(0);          // ubReserved
    put_u32(v, 0x12345678ul); // filetime lo
    put_u32(v, 0ul);          // filetime hi
    put_u16(v, 0);            // usReserved2
    if (version >= 0x200) put_u32(v, 0xDEADBEEFul); // v2.0 trailing CRC32
  }
  return v;
}

static bool write_file(const char *path, const std::vector<unsigned char> &v) {
  FILE *f = fopen(path, "wb");
  if (!f) return false;
  bool ok = fwrite(v.data(), 1, v.size(), f) == v.size();
  fclose(f);
  return ok;
}

// Mount an archive through the REAL CSLFLibrary, verify every FILE_OK entry exists (and only
// those), and round-trip its bytes through the CLibFile read path.
static void mount_and_verify(const char *path, const char *mount, const std::vector<EntrySpec> &entries,
                             bool mount_from_header = false) {
  vfs::tReadableFile *lib = vfs::tReadableFile::cast(new vfs::CFile(vfs::Path(path)));
  vfs::CSLFLibrary slf(lib, vfs::Path(mount_from_header ? "" : mount),
                      true /* bOwnFile: the library deletes the CFile */);
  CHECK(slf.init()); // must not throw / return false (the H-14-Vis-F1 regression)
  if (g_fails) return;
  for (const EntrySpec &e : entries) {
    std::string full = std::string(mount) + e.name;
    bool exists = slf.fileExists(vfs::Path(full.c_str()));
    if (e.state == 0x00) {
      CHECK(exists);
      vfs::CSLFLibrary::tFileType *lf = slf.getFileTyped(vfs::Path(full.c_str()));
      CHECK(lf != NULL);
      if (!lf) continue;
      CHECK(lf->openRead());
      std::vector<char> buf(e.data.size() + 1, 0);
      CHECK(lf->read((vfs::Byte *)buf.data(), e.data.size()) == e.data.size());
      CHECK(memcmp(buf.data(), e.data.data(), e.data.size()) == 0);
      lf->close();
    } else if (e.state == 0xff) {
      CHECK(!exists); // FILE_DELETED entries must stay invisible
    } else {
      // FILE_OLD twin of an OK name: table pattern of a replaced file — init must not have
      // treated it as a duplicate, and the name stays visible through its OK twin
      CHECK(exists);
    }
  }
  slf.closeLibrary();
}

int main() {
  const char mount[] = "Data\\Test\\";
  // v1 (276-byte entries): 12 unique FILE_OK files + 1 FILE_OLD duplicate of an OK name + 1 deleted
  std::vector<EntrySpec> v1;
  for (int i = 0; i < 12; i++) {
    EntrySpec e;
    char n[32];
    snprintf(n, sizeof n, "FILE%02d.DAT", i);
    e.name = n;
    e.data = std::string("v1-") + n + "-payload";
    e.state = 0x00;
    v1.push_back(e);
  }
  EntrySpec old = v1[3]; // same name again as FILE_OLD: the classic "replaced file" table pattern
  old.state = 0x01;
  old.data = "superseded";
  v1.push_back(old);
  EntrySpec del;
  del.name = "GONE.DAT";
  del.data = "deleted";
  del.state = 0xff;
  v1.push_back(del);
  CHECK(write_file("slf_test_v1.slf", build_slf(0x100, 65535, v1)));
  mount_and_verify("slf_test_v1.slf", mount, v1);

  // v2.0 (280-byte entries + CRC): 10 unique names, the exact GOG Ambient.slf shape whose
  // unique names a1cd95e mis-read as duplicates via a 284-byte stride
  std::vector<EntrySpec> v2;
  const char *names[10] = {"0.BAD",     "BIRD4.WAV",  "BIRD6.WAV",     "BIRD7.WAV", "BIRD9.WAV",
                           "CRICKET1.WAV", "CRICKET2.WAV", "NIGHT_BIRD1.WAV", "OWL2.WAV", "OWL3.WAV"};
  for (int i = 0; i < 10; i++) {
    EntrySpec e;
    e.name = names[i];
    e.data = std::string("v2-ambient-") + e.name;
    e.state = 0x00;
    v2.push_back(e);
  }
  CHECK(write_file("slf_test_v2.slf", build_slf(0x200, 65535, v2)));
  mount_and_verify("slf_test_v2.slf", mount, v2);

  // French GOG Maps.slf has a blank version and the larger directory.
  std::vector<EntrySpec> french = {
    {"A1.DAT", std::string(48, 'x'), 0}, {"A9.DAT", "omerta", 0}, {"P3.DAT", "meduna", 0}
  };
  std::vector<unsigned char> unversioned = build_slf(0x200, 0, french);
  memcpy(unversioned.data() + 256, "maps\\", 6);
  unversioned[523] = 0;
  const size_t firstOffset = unversioned.size() - french.size() * 280 + 256;
  memset(unversioned.data() + firstOffset, 0, 4); // A1's first bytes overlap the archive header.
  CHECK(write_file("slf_test_french.slf", unversioned));
  french.front().state = 0xff; // The damaged A1 entry must not expose archive-header bytes.
  mount_and_verify("slf_test_french.slf", "maps\\", french, true);

  remove("slf_test_v1.slf");
  remove("slf_test_v2.slf");
  remove("slf_test_french.slf");
  if (g_fails == 0) printf("slf_test: all checks passed\n");
  return g_fails == 0 ? 0 : 1;
}
