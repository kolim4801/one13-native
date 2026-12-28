// JA2 Native Port: New Game Plus game side (BACKLOG NG-1, NG-2, NG-2a/b/c). Own code; format in ngplus.h.
// Modified 2026-12-27 by the JA2 Native Port contributors: Preserve guest profiles and assets across campaigns.
// Export: JA2N_NGPLUS_EXPORT=<file> writes the carry-over file after every successful LoadSavedGame
//   (`--ngplus-export <slot> <file>` in ja2_main_posix.cpp = JA2N_AUTOLOAD + this + exit).
//   Exported: every profile on the team, that has served (usTotalDaysServed), was recruited (RPC) or is dead,
//   plus every still-pending NG+ record of the current run (never hired again, or dead: the dead list is cumulative).
// Import: JA2N_NGPLUS_IMPORT=<file>, [Native] ngplus_import=<file> or the default ngplus.txt (game dir) applies at
//   New Game (InitNewGame) when chosen: the new-game options screen shows "New Game Plus (run N)" On/Off whenever the
//   file parses (On preselected for an explicit env/ini file, Off for the default file); without that screen
//   (scripted starts) only an explicit file imports. Dead RPCs/EPCs/NPCs start alive (quest facts test bMercStatus,
//   see docs/ngplus-quest-audit.md); only hireable (A.I.M./M.E.R.C./I.M.P.) mercs stay dead.
//   An A.I.M. gear purchase whose kit the carried gear replaces is not charged (M.E.R.C.: gear never billed).
// Import rules:
//   living team members carried from the previous campaign join the first arrival on their remaining contracts.
//   I.M.P.s also get their profile identity back. A carried co-op owner is restored when co-op is on.
//   Dead mercs are marked MERC_IS_DEAD (rule 3). Other records stay pending and are applied when the merc joins
//   (HireMerc / RecruitRPC / RecruitEPC -> ja2n_ngplus_on_join, rule 2). The NG+ state (pending + dead + run)
//   is saved next to each save as <save>.ngplus and restored on load; while active, new I.M.P.s are blocked (NG-2b).
#include "Types.h"
#include "campaign_profiles.h"
#include "Soldier Profile.h"
#include "Soldier Control.h"
#include "Soldier macros.h"
#include "Dialogue Control.h"
#include "faces.h"
#include "Interface.h"
#include "Item Types.h"
#include "Overhead.h"
#include "Items.h"
#include "Merc Hiring.h"
#include "merc entering.h"
#include "GameSettings.h"
#include "Squads.h"
#include "strategic.h"
#include "strategicmap.h"
#include "LaptopSave.h"
#ifndef JA2UB
#include "mercs.h"
#include "random.h"
#endif
#include "finances.h"
#include "Game Clock.h"
#include "FileMan.h"
#include "GameVersion.h"
#include "SaveLoadGame.h"
#include "ngplus.h"
#include "coop.h"
#include "ja2n_lang.h"
#include "path_ci.h"
#ifdef JA2UB
#include "Ja25 Strategic Ai.h"
#include "Quests.h"
#endif
#ifdef USE_VFS
#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_profile.h>
#endif
#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <map>
#include <sstream>
#include <sys/stat.h>
#include <type_traits>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <process.h>
#else
#include <unistd.h>
#endif
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unordered_map>
#include <set>

using namespace ja2n::ngplus;
ja2n::coop::Arbiter *ja2n_coop_arbiter();  // pad.cpp: the co-op arbiter, nullptr while co-op is off (CO-13)
void ja2n_ngplus_on_join(SOLDIERTYPE *soldier);
void ja2n_build_target_roster_preview(std::vector<RosterProfile> *profiles, std::vector<uint8_t> *types, bool *skitz_aliases);
BOOLEAN IsChopperExtractUnavailable( void );  // Merc Entering.cpp, alongside CancelChopperExtractRequest
#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall MoveFileExA(const char *, const char *, unsigned long);
#endif

bool ja2n_is_extractable_soldier(const SOLDIERTYPE *p) {
  return p && p->bActive && p->bTeam == gbPlayerNum && p->stats.bLife > 0 &&
      p->ubProfile != NO_PROFILE && p->ubProfile < NUM_PROFILES &&
      !(p->flags.uiStatusFlags & SOLDIER_VEHICLE) && !AM_A_ROBOT(p) &&
      p->ubWhatKindOfMercAmI != MERC_TYPE__EPC;
}

namespace {
#ifdef JA2UB
constexpr bool kIsUB = true;
#else
constexpr bool kIsUB = false;
#endif

bool ensure_parent_dirs(const std::string &path) {
  for (size_t pos = path.find_first_of("/\\"); pos != std::string::npos;
       pos = path.find_first_of("/\\", pos + 1)) {
    if (pos == 0 || path[pos - 1] == '/' || path[pos - 1] == '\\') continue;
#ifdef _WIN32
    if (pos == 2 && path[1] == ':') continue;
    const int result = _mkdir(path.substr(0, pos).c_str());
#else
    const int result = mkdir(path.substr(0, pos).c_str(), 0755);
#endif
    if (result != 0 && errno != EEXIST) return false;
  }
  return true;
}

std::string normalized_output_path(const std::string &path) {
#ifdef _WIN32
  char *resolved = _fullpath(nullptr, path.c_str(), 0);
  if (!resolved) return {};
  std::string normalized(resolved);
  std::free(resolved);
  std::replace(normalized.begin(), normalized.end(), '/', '\\');
  if (!normalized.empty()) _strlwr(&normalized[0]);
  return normalized;
#else
  const size_t slash = path.find_last_of('/');
  const std::string parent = slash == std::string::npos ? "." : path.substr(0, slash + 1);
  char *resolved = realpath(parent.c_str(), nullptr);
  if (!resolved) return {};
  std::string normalized(resolved);
  std::free(resolved);
  if (normalized.back() != '/') normalized += '/';
  return normalized + path.substr(slash + 1);
#endif
}

bool distinct_output_paths(const std::string &export_path, const std::string &handoff_path) {
  const std::string normalized_export = normalized_output_path(export_path);
  const std::string normalized_handoff = normalized_output_path(handoff_path);
  return !normalized_export.empty() && !normalized_handoff.empty() && normalized_export != normalized_handoff;
}

bool replace_file(const char *tmp, const char *dst) {
#ifdef _WIN32
  return MoveFileExA(tmp, dst, 0x1ul) != 0;  // MOVEFILE_REPLACE_EXISTING
#else
  return std::rename(tmp, dst) == 0;
#endif
}

bool stage_file(const char *path, const std::string &data, std::string &staged, bool versioned = false) {
  static std::atomic<unsigned> counter{0};
#ifdef _WIN32
  const auto pid = _getpid();
#else
  const auto pid = getpid();
#endif
  const std::string prefix = std::string(path) + (versioned ? ".ja2n-victory-" : ".ja2n-tmp-")
    + std::to_string(pid) + "-";
  std::string tmp;
  int fd = -1;
  for (int attempt = 0; attempt < 32; ++attempt) {
    tmp = prefix + std::to_string(counter.fetch_add(1, std::memory_order_relaxed))
      + (versioned ? ".ngp" : "");
#ifdef _WIN32
    fd = _open(tmp.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_BINARY, 0600);
#else
    fd = open(tmp.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
#endif
    if (fd >= 0) break;
    if (errno != EEXIST && errno != EINTR) return false;
  }
  if (fd < 0) return false;

  size_t offset = 0;
  while (offset < data.size()) {
    const size_t count = std::min<size_t>(data.size() - offset, 64 * 1024);
#ifdef _WIN32
    const auto written = _write(fd, data.data() + offset, static_cast<unsigned>(count));
#else
    const auto written = ::write(fd, data.data() + offset, count);
#endif
    if (written < 0 && errno == EINTR) continue;
    if (written <= 0) break;
    offset += static_cast<size_t>(written);
  }
#ifdef _WIN32
  const int closed = _close(fd);
#else
  const int closed = close(fd);
#endif
  const bool ok = closed == 0 && offset == data.size();
  if (ok) staged.swap(tmp);
  else std::remove(tmp.c_str());
  return ok;
}

bool write_atomic(const char *path, const std::string &data) {
  std::string staged;
  if (!stage_file(path, data, staged)) return false;
  const bool ok = replace_file(staged.c_str(), path);
  if (!ok) std::remove(staged.c_str());
  return ok;
}

std::string utf8(const CHAR16 *s, size_t max) {
  std::string o;
  for (size_t i = 0; i < max && s[i]; ++i) {
    unsigned c = static_cast<uint16_t>(s[i]);
    if (c >= 0xD800 && c <= 0xDFFF) {
      const unsigned next = i + 1 < max ? static_cast<uint16_t>(s[i + 1]) : 0;
      if (c <= 0xDBFF && next >= 0xDC00 && next <= 0xDFFF) {
        c = 0x10000 + ((c - 0xD800) << 10) + (next - 0xDC00);
        ++i;
      } else {
        c = 0xFFFD;
      }
    }
    if (c < 0x80) o += (char)c;
    else if (c < 0x800) { o += (char)(0xC0 | c >> 6); o += (char)(0x80 | (c & 0x3F)); }
    else if (c < 0x10000) { o += (char)(0xE0 | c >> 12); o += (char)(0x80 | ((c >> 6) & 0x3F)); o += (char)(0x80 | (c & 0x3F)); }
    else {
      o += (char)(0xF0 | c >> 18);
      o += (char)(0x80 | ((c >> 12) & 0x3F));
      o += (char)(0x80 | ((c >> 6) & 0x3F));
      o += (char)(0x80 | (c & 0x3F));
    }
  }
  for (char &ch : o) if (ch == '\n' || ch == '\r') ch = ' ';
  return o;
}
std::string item_table_hash() {
  Fnv h;
  for (UINT32 i = 0; i < gMAXITEMS_READ && i < MAXITEMS; ++i) {
    UINT32 cls = Item[i].usItemClass; h.add(&cls, sizeof cls);
    for (int k = 0; k < 80 && Item[i].szItemName[k]; ++k) { UINT16 u = (UINT16)Item[i].szItemName[k]; h.add(&u, 2); }
  }
  return h.hex();
}
void add_objects(OBJECTTYPE &obj, int slot, std::vector<Obj> *out, int depth = 0) {
  if (!obj.exists() || !obj.usItem || obj.usItem >= MAXITEMS) return;  // corrupt saves: no Item[] overrun
  if (obj.usItem == LETTER || (Item[obj.usItem].usItemClass & IC_KEY)) return;
  for (int s = 0; s < obj.ubNumberOfObjects; ++s) {
    StackedObjectData *d = obj[s]; if (!d) continue;
    Obj o; o.slot = slot; o.item = obj.usItem; o.status = d->data.objectStatus;
    if (Item[obj.usItem].usItemClass & IC_GUN) {
      o.shots = d->data.gun.ubGunShotsLeft ? d->data.gun.ubGunShotsLeft : -1;
      o.ammo = d->data.gun.usGunAmmoItem;
    } else if (Item[obj.usItem].usItemClass == IC_AMMO) {
      o.shots = d->data.ubShotsLeft ? d->data.ubShotsLeft : -1;
    }
    for (OBJECTTYPE &a : d->attachments) {
      if (a.exists() && a.usItem && a.usItem < MAXITEMS &&
          a.usItem != LETTER && !(Item[a.usItem].usItemClass & IC_KEY))
        o.attach.push_back({a.usItem, a[0] ? a[0]->data.objectStatus : 0});
    }
    if (depth < kMaxPocketDepth && obj.IsActiveLBE(s)) {
      // GetLBEPointer creates a fallback node if the saved ID is missing.
      const auto node = std::find_if(LBEArray.begin(), LBEArray.end(), [d](const LBENODE &entry) {
        return entry.uniqueID == d->data.lbe.uniqueID;
      });
      if (node != LBEArray.end()) {
        const size_t count = std::min<size_t>(node->inv.size(), MAX_ITEMS_IN_LBE);
        for (size_t i = 0; i < count; ++i) add_objects(node->inv[i], static_cast<int>(i), &o.pockets, depth + 1);
      }
    }
    out->push_back(std::move(o));
  }
}
}  // namespace

namespace {
bool g_active = false;   // an NG+ run is in progress (saved with the game as <save>.ngplus)
int g_choice = -1;       // new-game options screen: -1 not shown, 0 Off, 1 On
int g_kit_replaced = -1; // profile whose bought/default kit the carried gear just replaced (gear refund)
const char kDefaultImport[] = "ngplus.txt";
CarryOver g_state;       // run counter + pending records (not yet joined) + dead records
std::unordered_map<int, int> g_item_remap;
std::unordered_map<int, std::pair<std::string, bool>> g_guest_cache_info;
bool g_have_item_names = false;

std::string ascii_lower(const std::string &s) {
  std::string lower = s;
  for (char &ch : lower) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
  return lower;
}
bool is_arulco_campaign(const std::string &campaign) {
  const std::string id = ascii_lower(campaign);
  return id == "arulco" || id == "arulco-revisited" || id == "ja2-113" ||
      id == "tc-wildfire" || id == "tc-aimnas" || id == "tc-afs" ||
      id == "tc-arulco-vacations" || id == "tc-deidranna-lives";
}

constexpr struct {
  int id;
#ifdef JA2UB
  const char *name;
  const char *russian_name;
  int fact;
#endif
} kUbVeterans[] = {
#ifdef JA2UB
  {40, "biff", "бифф", -1},
  {57, "miguel", "мигель", FACT_PLAYER_IMPORTED_SAVE_MIGUEL_DEAD},
  {58, "carlos", "карлос", FACT_PLAYER_IMPORTED_SAVE_CARLOS_DEAD},
  {59, "ira", "ира", FACT_PLAYER_IMPORTED_SAVE_IRA_DEAD},
  {60, "dimitri", "димитрий", FACT_PLAYER_IMPORTED_SAVE_DIMITRI_DEAD},
  {101, "fatima", "фатима", FACT_PLAYER_IMPORTED_SAVE_FATIMA_OR_PACOS_DEAD},
  {114, "pacos", "пакос", FACT_PLAYER_IMPORTED_SAVE_FATIMA_OR_PACOS_DEAD},
  {119, "mary", "мэри", FACT_IMPORTED_SAVE_AND_MARY_WAS_DEAD},
#else
  {40}, {57}, {58}, {59}, {60}, {101}, {114}, {119},
#endif
};

#ifdef JA2UB
void apply_ub_import_facts(const CarryOver &raw, bool revive_dead) {
  gJa25SaveStruct.fImportCharactersFromOldJa2Save = TRUE;
  gubFact[FACT_PLAYER_IMPORTED_SAVE] = TRUE;
  std::set<int> living;
  const auto scan = [&](const CampaignRoster &roster, bool current) {
    const bool arulco = is_arulco_campaign(roster.campaign);
    for (const Merc &m : roster.mercs) {
      const std::string name = ascii_lower(m.name);
      for (const auto &veteran : kUbVeterans) {
        if (name != veteran.name && name != veteran.russian_name && !(arulco && m.id == veteran.id)) continue;
        if (!m.dead) {
          if (current) living.insert(veteran.id);
        } else if (current || !living.count(veteran.id)) {
          if (veteran.fact >= 0) gubFact[veteran.fact] = TRUE;
          else if (!revive_dead) gJa25SaveStruct.fBiffWasKilledWhenImportingSave = TRUE;
        }
      }
    }
  };
  scan(raw, true);
  for (const CampaignRoster &roster : raw.waiting) scan(roster, false);
  fprintf(stderr, "[ja2n] ngplus: UB veteran import facts applied (biff_dead=%d, miguel_dead=%d, fatima_or_pacos_dead=%d, carlos_dead=%d, ira_dead=%d, dimitri_dead=%d, mary_dead=%d)\n",
          (int)gJa25SaveStruct.fBiffWasKilledWhenImportingSave, (int)gubFact[FACT_PLAYER_IMPORTED_SAVE_MIGUEL_DEAD],
          (int)gubFact[FACT_PLAYER_IMPORTED_SAVE_FATIMA_OR_PACOS_DEAD], (int)gubFact[FACT_PLAYER_IMPORTED_SAVE_CARLOS_DEAD],
          (int)gubFact[FACT_PLAYER_IMPORTED_SAVE_IRA_DEAD], (int)gubFact[FACT_PLAYER_IMPORTED_SAVE_DIMITRI_DEAD],
          (int)gubFact[FACT_IMPORTED_SAVE_AND_MARY_WAS_DEAD]);
}
#endif
int remap_item(int id) {
  if (!g_have_item_names) return id;
  auto it = g_item_remap.find(id);
  return it == g_item_remap.end() ? 0 : it->second;
}
std::string default_campaign_id() {
  const char *id = getenv("JA2N_CAMPAIGN_ID");
  if (id && *id) return id;
#ifdef JA2UB
  return "tracona";
#else
  return "arulco";
#endif
}
void add_unique(std::vector<std::string> *v, const std::string &id) {
  if (!id.empty() && std::find(v->begin(), v->end(), id) == v->end()) v->push_back(id);
}

const Merc *pending(int id) { for (const Merc &m : g_state.mercs) if (m.id == id) return &m; return nullptr; }
void drop_pending(int id) {
  for (size_t i = 0; i < g_state.mercs.size(); ++i) if (g_state.mercs[i].id == id && !g_state.mercs[i].dead) { g_state.mercs.erase(g_state.mercs.begin() + i); return; }
}
static_assert(std::is_trivially_copyable<STRUCT_Records>::value, "records are exported as raw bytes");

// Profile record as the game writes it (MERCPROFILESTRUCT::Save, the I.M.P. .dat body), via a temp file in the VFS.
const char kTmp[] = "ngplus_profile.tmp";
// FileOpen opens an existing file OPEN_ALWAYS even with FILE_CREATE_ALWAYS (no truncation): remove it first, or a shorter
// text keeps the old tail (seen as an unreadable QuickSave companion in the 20-run chain test).
HWFILE open_new(const char *path) {
  if (FileExistsNoDB((STR)path) && (!FileDelete((STR)path) || FileExistsNoDB((STR)path))) {
    fprintf(stderr, "[ja2n] ngplus: cannot replace %s\n", path); return 0;  // writing over it would keep the old tail
  }
  return FileOpen((STR)path, FILE_ACCESS_WRITE | FILE_CREATE_ALWAYS, FALSE);
}
std::string profile_blob(MERCPROFILESTRUCT &p) {
  std::string out; HWFILE f = open_new(kTmp);
  if (!f) return out;
  bool ok = p.Save(f) != FALSE; FileClose(f);
  if (ok && (f = FileOpen((STR)kTmp, FILE_ACCESS_READ, FALSE))) {
    UINT32 n = FileGetSize(f), got = 0; std::string b(n, 0);
    if (n && FileRead(f, &b[0], n, &got) && got == n) out = to_hex(b.data(), n);
    FileClose(f);
  }
  FileDelete((STR)kTmp);
  return out;
}
bool load_blob(const Merc &m, MERCPROFILESTRUCT *dst) {
  std::string b; if (m.blob.empty() || !from_hex(m.blob, &b)) return false;
  HWFILE f = open_new(kTmp); if (!f) return false;
  UINT32 w = 0; bool ok = FileWrite(f, &b[0], (UINT32)b.size(), &w) && w == b.size(); FileClose(f);
  if (ok && (f = FileOpen((STR)kTmp, FILE_ACCESS_READ, FALSE))) {
    UINT32 saved = guiCurrentSaveGameVersion; guiCurrentSaveGameVersion = (UINT32)m.blob_ver;  // as LoadImpCharacter
    ok = dst->Load(f, false, false, false) != FALSE;
    guiCurrentSaveGameVersion = saved; FileClose(f);
  } else ok = false;
  FileDelete((STR)kTmp);
  return ok;
}

std::string handoff_path();

std::string guest_cache_root() {
  std::string path = handoff_path();
  std::replace(path.begin(), path.end(), '\\', '/');
  return path.substr(0, path.find_last_of('/') + 1) + "UnifiedPool/NGPGuests/";
}

std::string guest_cache_dir(const std::string &campaign, int orig_id, const Merc &m) {
  const std::string key = ascii_lower(campaign) + "\n" + std::to_string(orig_id) + "\n" +
      ascii_lower(m.full_name) + "\n" + ascii_lower(m.name);
  Fnv hash;
  hash.add(key.data(), key.size());
  return guest_cache_root() + hash.hex() + "/";
}

bool resolve_guest_cache_dir(const std::string &raw_dir, std::string *canonical) {
  std::string d = raw_dir;
  std::replace(d.begin(), d.end(), '\\', '/');
  const std::string root = guest_cache_root();
  if (d.size() <= root.size() || d.compare(0, root.size(), root) != 0) return false;
  std::string key = d.substr(root.size());
  if (!key.empty() && key.back() == '/') key.pop_back();
  if (key.empty()) return false;
  for (char ch : key)
    if (!((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f'))) return false;
  *canonical = root + key + "/";
  return true;
}

bool disk_file_exists(const std::string &path) {
#ifdef _WIN32
  struct _stat st;
  return _stat(path.c_str(), &st) == 0;
#else
  struct stat st;
  return stat(path.c_str(), &st) == 0;
#endif
}

bool disk_dir_exists(const std::string &path) {
  std::string trimmed = path;
  while (trimmed.size() > 1 && (trimmed.back() == '/' || trimmed.back() == '\\')) trimmed.pop_back();
#ifdef _WIN32
  struct _stat st;
  return _stat(trimmed.c_str(), &st) == 0 && (st.st_mode & _S_IFDIR) != 0;
#else
  struct stat st;
  return stat(trimmed.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

bool copy_vfs_to_file(const char *vfs_src, const std::string &disk_dst) {
  std::string path = disk_dst;
#ifdef USE_VFS
  if (disk_dst.find("UnifiedPool/NGPGuests/") == std::string::npos) {
    const auto *profile = getVFS()->getProfileStack()->getWriteProfile();
    const std::string root = profile ? profile->cRoot.to_string() : std::string();
    if (root.empty()) return false;
    path = root + "/" + path;
  }
#endif
  if (!FileExists((STR)vfs_src)) return false;
  HWFILE f = FileOpen((STR)vfs_src, FILE_ACCESS_READ, FALSE);
  if (!f) return false;
  const UINT32 size = FileGetSize(f);
  std::string data(size, '\0');
  UINT32 read = 0;
  const bool ok = size && FileRead(f, &data[0], size, &read) && read == size;
  FileClose(f);
  return ok && ensure_parent_dirs(path) && write_atomic(path.c_str(), data);
}

bool copy_file_to_vfs(const std::string &disk_src, const char *vfs_dst) {
  std::ifstream in(disk_src, std::ios::binary | std::ios::ate);
  if (!in) return false;
  const std::streamoff size = in.tellg();
  if (size <= 0 || size > UINT32_MAX) return false;
  std::string data(static_cast<size_t>(size), '\0');
  if (!in.seekg(0) || !in.read(&data[0], size)) return false;
#ifdef USE_VFS
  try {
    const vfs::Path dst(vfs_dst);
    auto *fs = getVFS();
    const auto *profile = fs->getProfileStack()->getWriteProfile();
    if (!profile) return false;
    auto *existing = profile->getFile(dst);
    vfs::Path real_path;
    {
      vfs::String override_pname(profile->cName);
      vfs::Path dir, name;
      dst.splitLast(dir, name);
      auto *loc = fs->getVirtualLocation(dir, true);
      if (existing) {
        if (!existing->_getRealPath(real_path)) return false;
        const std::string disk_dst = ja2_ci_path(real_path.to_string());
        if (!ensure_parent_dirs(disk_dst)) return false;
        bool added_to_loc = false;
        if (!loc->getVirtualFile(name)) {
          loc->addFile(existing, profile->cName);
          added_to_loc = true;
        }
        auto *vf = loc->getVirtualFile(name);
        if (!vf) return false;
        // The next open must resolve the replacement inode.
        existing->close();
        bool written = false;
        try {
          written = write_atomic(disk_dst.c_str(), data);
        } catch (...) {
        }
        if (written) {
          vf->replaceTop(existing, override_pname);
          return true;
        }
        if (added_to_loc) loc->removeFile(existing);
      } else {
        if (fs->createNewFile(dst)) {
          auto *created = profile->getFile(dst);
          auto *vf = loc->getVirtualFile(name);
          if (!created || !vf || !created->_getRealPath(real_path)) {
            fs->removeFileFromFS(dst, /*bDeleteDiskFile=*/false);
            return false;
          }
          bool written = false;
          try {
            const std::string created_disk_dst = ja2_ci_path(real_path.to_string());
            written = ensure_parent_dirs(created_disk_dst) &&
                      write_atomic(created_disk_dst.c_str(), data);
          } catch (...) {
          }
          if (written) {
            vf->replaceTop(created, override_pname);
            return true;
          }
          fs->removeFileFromFS(dst, /*bDeleteDiskFile=*/false);
        }
      }
    }
  } catch (...) {
  }
  fprintf(stderr, "[ja2n] ngplus: cannot restore %s\n", vfs_dst);
  return false;
#else
  const std::string disk_dst = ja2_ci_path(gCustomDataCat.FindFile(vfs_dst)
      ? gCustomDataCat.GetRootDir() + "/" + vfs_dst : vfs_dst);
  return ensure_parent_dirs(disk_dst) && write_atomic(disk_dst.c_str(), data);
#endif
}

constexpr struct {
  const char *cache_name;
  const char *vfs_prefix;
} kGuestPortraits[] = {
  {"face.sti", "FACES\\"}, {"bface.sti", "FACES\\b"}, {"bigface.sti", "FACES\\BIGFACES\\"},
  {"65face.sti", "FACES\\65Face\\"}, {"33face.sti", "FACES\\33Face\\"},
};

void cache_guest_assets(int id, const Merc &m, const std::string &campaign) {
  const MERCPROFILESTRUCT &p = gMercProfiles[id];
  const std::string dir = guest_cache_dir(campaign, id, m);
  const auto cache = [&](const char *name, const char *prefix, unsigned index, const char *ext) {
    const std::string disk_path = dir + name;
    if (ja2n_is_valid_guest_slot(id) && disk_file_exists(disk_path)) return;
    for (int width : {2, 3}) {
      char path[64];
      std::snprintf(path, sizeof path, "%s%0*u.%s", prefix, width, index, ext);
      if (copy_vfs_to_file(path, disk_path)) break;
    }
  };
  for (const auto &portrait : kGuestPortraits)
    cache(portrait.cache_name, portrait.vfs_prefix, p.ubFaceIndex, "sti");
  cache("mercedt.edt", "MERCEDT\\", id, "EDT");

  UINT16 eyes_x = p.usEyesX, eyes_y = p.usEyesY, mouth_x = p.usMouthX, mouth_y = p.usMouthY;
  for (const auto &face : gRPCSmallFaceValues) {
    if (face.FaceIndex == id && face.uiIndex != 65535) {
      eyes_x = face.bEyesX;
      eyes_y = face.bEyesY;
      mouth_x = face.bMouthX;
      mouth_y = face.bMouthY;
    }
  }
  std::ostringstream coords;
  coords << eyes_x << ' ' << eyes_y << ' ' << mouth_x << ' ' << mouth_y << '\n';
  const std::string path = dir + "smallface.txt";
  if ((!ja2n_is_valid_guest_slot(id) || !disk_file_exists(path)) && ensure_parent_dirs(path)) write_atomic(path.c_str(), coords.str());
}

void sync_guest_assets_to_vfs(int slot, const std::string &dir, bool same_source_slot) {
  if (!disk_dir_exists(dir)) return;
  const auto restore_asset = [&](const char *name, const char *path) {
    const std::string disk_src = dir + name;
    if (disk_file_exists(disk_src)) {
      copy_file_to_vfs(disk_src, path);
    } else if ((errno == ENOENT || errno == ENOTDIR) && !same_source_slot && FileExistsNoDB((STR)path)) {
      FileDelete((STR)path);
    }
  };
  char path[64];
  for (const auto &portrait : kGuestPortraits) {
    std::snprintf(path, sizeof path, "%s%02d.sti", portrait.vfs_prefix, slot);
    restore_asset(portrait.cache_name, path);
  }
  std::snprintf(path, sizeof path, "MERCEDT\\%03d.EDT", slot);
  restore_asset("mercedt.edt", path);

  std::ifstream coords(dir + "smallface.txt");
  UINT16 eyes_x, eyes_y, mouth_x, mouth_y;
  if (coords >> eyes_x >> eyes_y >> mouth_x >> mouth_y)
    ja2n_register_guest_small_face(static_cast<UINT8>(slot), eyes_x, eyes_y, mouth_x, mouth_y);
}

void sync_cached_portraits_to_vfs(int slot, const std::string &dir) {
  if (!disk_dir_exists(dir)) return;
  char path[64];
  for (const auto &portrait : kGuestPortraits) {
    const std::string disk_src = dir + portrait.cache_name;
    if (disk_file_exists(disk_src)) {
      std::snprintf(path, sizeof path, "%s%02d.sti", portrait.vfs_prefix, slot);
      copy_file_to_vfs(disk_src, path);
    }
  }
}

bool active_guest_slot(int slot) {
  return ja2n_is_valid_guest_slot(slot) && gProfilesRPC[slot].ProfilId == slot && gMercProfiles[slot].bLifeMax > 0;
}

bool restore_guest_profile(int slot, const Merc &m) {
  if (!ja2n_is_valid_guest_slot(slot)) return false;
  MERCPROFILESTRUCT loaded;
  if (!load_blob(m, &loaded)) return false;

  MERCPROFILESTRUCT &p = gMercProfiles[slot];
  p = loaded;
  if (p.usBackground >= NUM_BACKGROUND ||
      (zBackground[p.usBackground].szShortName[0] == 0 && zBackground[p.usBackground].szName[0] == 0))
    p.usBackground = 0;
  gProfilesAIM[slot].ProfilId = gProfilesMERC[slot].ProfilId = gProfilesIMP[slot].ProfilId =
      gProfilesNPC[slot].ProfilId = gProfilesVehicle[slot].ProfilId = static_cast<UINT8>(-1);
  gProfilesRPC[slot].ProfilId = static_cast<UINT8>(slot);
  p.ubFaceIndex = static_cast<UINT8>(slot);
  p.bMercStatus = MERC_OK;
  p.uiDayBecomesAvailable = 0;
  p.iBalance = 0;
  p.bMedicalDeposit = 0;
  p.sMedicalDepositAmount = 0;
  p.ubMiscFlags = PROFILE_MISC_FLAG_RECRUITED;
  p.ubMiscFlags2 = 0;
  p.ubMiscFlags3 &= PROFILE_MISC_FLAG3_GOODGUY;
  p.ubCivilianGroup = NON_CIV_GROUP;
  p.sSectorX = p.sSectorY = 0;
  p.bSectorZ = 0;
  p.bTown = p.bTownAttachment = 0;
  memset(p.bMercTownReputation, 0, sizeof p.bMercTownReputation);
  p.bNPCData = p.bNPCData2 = 0;
  p.fUseProfileInsertionInfo = FALSE;
  p.sGridNo = p._old_sGridNo = p.sPreCombatGridNo = p._old_sPreCombatGridNo = 0;
  p.ubStrategicInsertionCode = 0;
  p.usStrategicInsertionData = 0;
  p.ubQuoteRecord = p.ubQuoteActionID = p.ubLastQuoteSaid = p.bLastQuoteSaidWasSpecial = 0;
  p.uiPrecedentQuoteSaid = 0;
  p.bApproached = 0;
  p.ubLastDateSpokenTo = 0;
  memset(p.ubApproachVal, 0, sizeof p.ubApproachVal);
  memset(p.ubApproachMod, 0, sizeof p.ubApproachMod);
  memset(p.usRoomRangeStart, 0, sizeof p.usRoomRangeStart);
  memset(p.usRoomRangeEnd, 0, sizeof p.usRoomRangeEnd);
  p.ubDaysOfMoraleHangover = p.ubSuspiciousDeath = 0;
  p.iMercMercContractLength = 0;
  p.uiTotalCostToDate = 0;
  p.ubSnitchExposedCooldown = p.ubNumTimesDrugUseInLifetime = 0;
  p.sSalary = p.sTrueSalary = 0;
  p.uiWeeklySalary = p.uiBiWeeklySalary = 0;
  std::fill(p.inv.begin(), p.inv.end(), 0);
  std::fill(p.bInvStatus.begin(), p.bInvStatus.end(), 0);
  std::fill(p.bInvNumber.begin(), p.bInvNumber.end(), 0);
  p.ubInvUndroppable = 0;
  memset(p.bBuddy, 255, sizeof p.bBuddy);
  memset(p.bHated, 255, sizeof p.bHated);
  p.bLearnToLike = p.bLearnToHate = 255;
  memset(p.bMercOpinion, 0, sizeof p.bMercOpinion);
  memset(p.bHatedTime, 0, sizeof p.bHatedTime);
  memset(p.bHatedCount, 0, sizeof p.bHatedCount);
  p.bLearnToLikeTime = p.bLearnToHateTime = 0;
  p.bLearnToLikeCount = p.bLearnToHateCount = 0;
  memset(p.usDynamicOpinionFlagmask, 0, sizeof p.usDynamicOpinionFlagmask);
  memset(p.sDynamicOpinionLongTerm, 0, sizeof p.sDynamicOpinionLongTerm);
  gSoundProfileValue[slot].EnabledSound = TRUE;

  return true;
}

bool hireable(int id) {
  return id >= 0 && id < NUM_PROFILES &&
      (gProfilesAIM[id].ProfilId == id || gProfilesMERC[id].ProfilId == id || gProfilesIMP[id].ProfilId == id);
}

Merc export_profile(int id, SOLDIERTYPE *s, const std::string &campaign) {
  MERCPROFILESTRUCT &p = gMercProfiles[id];
  Merc m; m.id = id; m.dead = p.bMercStatus == MERC_IS_DEAD || (s && s->stats.bLife <= 0); m.imp = gProfilesIMP[id].ProfilId == id;
  m.rpc = !hireable(id);
  if (ja2n::coop::Arbiter *a = ja2n_coop_arbiter()) m.owner = a->owner(id);  // CO-13: co-op player 1..6, 0 = none
  m.level = p.bExpLevel < 1 ? 1 : p.bExpLevel > 10 ? 10 : p.bExpLevel;
  const INT8 st[kStats] = {p.bLife, p.bLifeMax, p.bAgility, p.bDexterity, p.bStrength, p.bLeadership, p.bWisdom,
                           p.bMarksmanship, p.bMechanical, p.bExplosive, p.bMedical};
  for (int i = 0; i < kStats; ++i) m.stats[i] = st[i] < 0 ? 0 : st[i] > 100 ? 100 : st[i];
  const INT16 gn[kStats] = {p.sExpLevelGain, p.sLifeGain, p.sAgilityGain, p.sDexterityGain, p.sStrengthGain, p.sLeadershipGain,
                            p.sWisdomGain, p.sMarksmanshipGain, p.sMechanicGain, p.sExplosivesGain, p.sMedicalGain};
  m.gain.assign(gn, gn + kStats);
  m.days = p.usTotalDaysServed; m.rec = to_hex(&p.records, sizeof p.records);
  int last = 29; while (last >= 0 && !p.bSkillTraits[last]) --last;
  for (int i = 0; i <= last; ++i) m.traits.push_back(p.bSkillTraits[i]);
  m.character = p.bCharacterTrait; m.name = utf8(p.zNickname, NICKNAME_LENGTH);
  if (!m.imp) m.full_name = utf8(p.zName, NAME_LENGTH);
  if (m.imp || !m.dead) { m.blob = profile_blob(p); m.blob_ver = SAVE_GAME_VERSION; }
  if (!m.imp && !m.dead) cache_guest_assets(id, m, campaign);
  if (!m.dead && ja2n_is_extractable_soldier(s)) {
    if (hireable(id)) {
      const int64_t minutesLeft = static_cast<int64_t>(s->iEndofContractTime) - GetWorldTotalMin();
      const int64_t daysLeft = (minutesLeft + 1439) / 1440;
      m.arrival_days = static_cast<int>(std::min<int64_t>(std::max<int64_t>(daysLeft, 1), kMaxArrivalContractDays));
    } else {
      m.arrival_days = 1;
    }
  }
  if (s) { for (unsigned i = 0; i < s->inv.size(); ++i) add_objects(s->inv[i], (int)i, &m.inv); }
  else for (size_t i = 0; i < p.inv.size(); ++i) if (p.inv[i] > 0 && (size_t)p.inv[i] < MAXITEMS) {
    if (p.inv[i] == LETTER || (Item[p.inv[i]].usItemClass & IC_KEY)) continue;
    Obj o; o.slot = (int)i; o.item = p.inv[i]; o.n = i < p.bInvNumber.size() && p.bInvNumber[i] > 0 ? p.bInvNumber[i] : 1;
    o.status = i < p.bInvStatus.size() ? p.bInvStatus[i] : 100; m.inv.push_back(o);
  }
  return m;
}

bool valid_item(int id) {
  if (id <= 0 || (UINT32)id >= gMAXITEMS_READ || id >= MAXITEMS) return false;
  const UINT32 item_class = Item[id].usItemClass;
  return item_class != 0 && item_class != IC_NONE;  // Items.xml leaves unpopulated slots zeroed
}

void remap_objects(std::vector<Obj> &objects, int depth = 0) {
  if (!g_have_item_names) return;
  std::vector<Obj> remapped;
  remapped.reserve(objects.size());
  for (Obj &o : objects) {
    o.item = remap_item(o.item);
    if (!valid_item(o.item)) continue;
    if (o.ammo > 0) {
      o.ammo = remap_item(o.ammo);
      if (!valid_item(o.ammo)) { o.ammo = 0; o.shots = -1; }
    }
    for (Attach &a : o.attach) a.item = remap_item(a.item);
    o.attach.erase(std::remove_if(o.attach.begin(), o.attach.end(), [](const Attach &a) {
      return !valid_item(a.item);
    }), o.attach.end());
    if (depth < kMaxPocketDepth) remap_objects(o.pockets, depth + 1);
    else o.pockets.clear();
    remapped.push_back(std::move(o));
  }
  objects.swap(remapped);
}

void remap_inventory(Merc &merc) {
  remap_objects(merc.inv);
}

void collect_item_ids(const std::vector<Obj> &objects, std::set<int> &ids) {
  for (const Obj &o : objects) {
    ids.insert(o.item);
    if (o.ammo > 0) ids.insert(o.ammo);
    for (const Attach &a : o.attach) ids.insert(a.item);
    collect_item_ids(o.pockets, ids);
  }
}

std::set<int> carried_item_ids(const CampaignRoster &roster) {
  std::set<int> item_ids;
  for (const Merc &m : roster.mercs) collect_item_ids(m.inv, item_ids);
  return item_ids;
}

void record_item_names(CampaignRoster &roster) {
  roster.item_names.clear();
  for (int id : carried_item_ids(roster)) {
    if (!valid_item(id)) continue;
    std::string name = utf8(Item[id].szItemName, 80);
    if (!name.empty()) roster.item_names.push_back({id, (uint32_t)Item[id].usItemClass, std::move(name)});
  }
}

std::string fold_roster_name(const std::string &name) {
  std::string folded = ascii_lower(name);
  const size_t start = folded.find_first_not_of(" \t");
  if (start == std::string::npos) return {};
  folded = folded.substr(start, folded.find_last_not_of(" \t") - start + 1);
  for (size_t i = 1; i < folded.size(); ++i) {
    if (static_cast<unsigned char>(folded[i - 1]) != 0xd0) continue;
    const unsigned char tail = folded[i];
    if (tail >= 0x90 && tail <= 0x9f) folded[i] = static_cast<char>(tail + 0x20);
    if (tail >= 0xa0 && tail <= 0xaf) {
      folded[i - 1] = static_cast<char>(0xd1);
      folded[i] = static_cast<char>(tail - 0x20);
    }
  }
  return folded;
}

bool is_larry_name(const std::string &full, const std::string &nick) {
  const std::string f = fold_roster_name(full), n = fold_roster_name(nick);
  return f == "larry roachburn" || f.find("ларри") != std::string::npos ||
      (f.empty() && (n == "larry" || n == "ларри"));
}

CarryOver build_export_carryover(const char *campaign_id_override = nullptr, bool mark_completed = false,
                                 const UINT8 *boarded_profiles = nullptr, size_t boarded_count = 0) {
  CarryOver c; c.items = item_table_hash(); c.run = g_active ? g_state.run : 1;
  c.campaign = (campaign_id_override && *campaign_id_override) ? campaign_id_override : default_campaign_id();
  if (g_active) {
    c.completed = g_state.completed;
    c.waiting = g_state.waiting;
  }
  if (mark_completed) add_unique(&c.completed, c.campaign);
  const bool arulco = is_arulco_campaign(c.campaign);
  c.money = LaptopSaveInfo.iCurrentBalance > 0 ? std::min<int>(LaptopSaveInfo.iCurrentBalance, kMaxMoney) : 0;  // parse limit
  std::vector<bool> force(NUM_PROFILES, false);  // test only: JA2N_NGPLUS_EXPORT_IDS=51,52 adds those profiles as they are
  if (const char *ids = getenv("JA2N_NGPLUS_EXPORT_IDS")) { std::stringstream in(ids); std::string t;
    while (std::getline(in, t, ',')) { int v = atoi(t.c_str()); if (v >= 0 && v < NUM_PROFILES) force[v] = true; } }
  const bool larry_pair = NUM_PROFILES > 47 &&
      is_larry_name(utf8(gMercProfiles[46].zName, NAME_LENGTH), utf8(gMercProfiles[46].zNickname, NICKNAME_LENGTH)) &&
      is_larry_name(utf8(gMercProfiles[47].zName, NAME_LENGTH), utf8(gMercProfiles[47].zNickname, NICKNAME_LENGTH));
  for (int id = 0; id < NUM_PROFILES; ++id) {
    const bool boarded = boarded_profiles &&
        std::find(boarded_profiles, boarded_profiles + boarded_count, id) != boarded_profiles + boarded_count;
    const Merc *pend = g_active ? pending(id) : nullptr;
    MERCPROFILESTRUCT &p = gMercProfiles[id];
    SOLDIERTYPE *s = FindSoldierByProfileID((UINT8)id, TRUE);
    const bool dead = p.bMercStatus == MERC_IS_DEAD || (s && s->stats.bLife <= 0);
    if (larry_pair && id == 47 && !c.mercs.empty() && c.mercs.back().id == 46) {
      if (boarded || (s && !dead) || (dead && !c.mercs.back().dead)) c.mercs.pop_back();
      else continue;
    }
    if (!boarded && s && !dead && !force[id] && !pend && !ja2n_is_extractable_soldier(s)) continue;
    if (!boarded && !force[id] && !hireable(id) && !dead && !(pend && !pend->dead) && !(p.ubMiscFlags & PROFILE_MISC_FLAG_RECRUITED)) continue;
    if (!boarded && dead && !hireable(id) && !force[id] && !(p.ubMiscFlags & PROFILE_MISC_FLAG_RECRUITED) &&
        !(boarded_profiles && pend && pend->dead) &&
        !(arulco && std::any_of(std::begin(kUbVeterans), std::end(kUbVeterans),
                                [id](const auto &veteran) { return veteran.id == id; }))) continue;
    Merc m;
    bool from_pending = false;
    if (boarded) {
      if (dead || !ja2n_is_extractable_soldier(s)) continue;
      m = export_profile(id, s, c.campaign);
    } else if (pend && (pend->dead || !s || (boarded_profiles && !ja2n_is_extractable_soldier(s)))) {
      from_pending = true;
      m = *pend;
      remap_inventory(m);
    } else if (force[id] || s || (p.ubMiscFlags & PROFILE_MISC_FLAG_RECRUITED) || p.usTotalDaysServed || dead)
      m = export_profile(id, s, c.campaign);
    else continue;  // unused I.M.P. template slots and never-hired mercs stay out
    if (larry_pair && id == 47) m.id = 46;
    if (boarded_profiles && !boarded && !(from_pending && !pend->dead && pend->arrival_days > 0)) m.arrival_days = 0;
    c.mercs.push_back(m);
  }
  record_item_names(c);
  return c;
}

bool do_export(const char *path, bool allow_exit = true, const char *campaign_id_override = nullptr,
               std::string *staged = nullptr, bool mark_completed = false, bool require_mercs = false,
               const std::vector<std::string> *extra_completed = nullptr,
               const std::string &handoff = {}, const UINT8 *boarded_profiles = nullptr,
               size_t boarded_count = 0) {
  CarryOver c = build_export_carryover(campaign_id_override, mark_completed, boarded_profiles, boarded_count);
  if (extra_completed)
    for (const std::string &id : *extra_completed) add_unique(&c.completed, id);
  if (mark_completed) {
    if (c.mercs.empty() && c.waiting.empty()) return true;  // Victory can record completion without a new export.
    if (!ensure_parent_dirs(path)) return false;
  }
  if (require_mercs && std::none_of(c.mercs.begin(), c.mercs.end(), [](const Merc &m) {
    const SOLDIERTYPE *s = FindSoldierByProfileID(static_cast<UINT8>(m.id), TRUE);
    return !m.dead && s && s->bActive && s->stats.bLife > 0;
  })) return false;
  if (!handoff.empty() && !distinct_output_paths(path, handoff)) return false;
  size_t items = 0;
  for (const Merc &m : c.mercs) items += m.inv.size();
  const bool ok = staged ? stage_file(path, write(c), *staged, true) : write_atomic(path, write(c));
  fprintf(stderr, "[ja2n] ngplus: %s %zu mercs, %zu item lines (run %d, items %s) to %s%s\n",
          staged ? "staged" : "exported", c.mercs.size(), items, c.run,
          c.items.c_str(), path, ok ? "" : " - WRITE FAILED");
  if (allow_exit && getenv("JA2N_NGPLUS_EXIT")) { fflush(stderr); _exit(ok ? 0 : 1); }  // --ngplus-export: headless, done
  return ok;
}

bool make(const Obj &o, OBJECTTYPE *obj, UINT8 soldier_id, int depth = 0) {
  const int item_id = remap_item(o.item);
  if (!valid_item(item_id)) return false;
  INT16 st = (INT16)(o.status < 1 ? 1 : o.status > 100 ? 100 : o.status);
  if (!(o.n > 1 ? CreateItems((UINT16)item_id, st, (UINT8)o.n, obj) : CreateItem((UINT16)item_id, st, obj))) return false;
  for (unsigned i = 0; i < obj->ubNumberOfObjects; ++i) {
    for (const Attach &a : o.attach) {
      const int att_id = remap_item(a.item);
      if (!valid_item(att_id)) continue;
      const INT16 as = (INT16)std::max(1, std::min(a.status, 100));
      bool have = false;
      for (OBJECTTYPE &x : (*obj)[i]->attachments) {
        if (!x.exists() || x.usItem != att_id || !x[0]) continue;
        x[0]->data.objectStatus = as;
        have = true;
        break;
      }
      if (have) continue;
      OBJECTTYPE at;
      if (CreateItem((UINT16)att_id, as, &at)) obj->AttachObject(NULL, &at, FALSE, i);
    }
    if (Item[item_id].usItemClass == IC_AMMO && o.shots != 0) {
      auto &rounds = (*obj)[i]->data.ubShotsLeft;
      rounds = (UINT16)std::max(0, std::min<int>(o.shots, rounds));
    }
    if (Item[item_id].usItemClass == IC_GUN && (o.ammo != 0 || o.shots != 0)) {
      auto &gun = (*obj)[i]->data.gun;
      const unsigned weapon_index = Item[item_id].ubClassIndex;
      const int ammo_id = o.ammo > 0 ? remap_item(o.ammo) : NOTHING;
      const unsigned ammo_index = valid_item(ammo_id) && Item[ammo_id].usItemClass == IC_AMMO
        ? Item[ammo_id].ubClassIndex : MAXITEMS;
      if (o.shots > 0 && o.ammo == 0) {
        // The rounds loaded by CreateItem give the default magazine capacity.
        const int default_capacity = gun.ubGunShotsLeft;
        const int gun_capacity = GetMagSize(obj, i);
        const int max_shots = gun_capacity > 0 ? std::min(gun_capacity, default_capacity) : default_capacity;
        gun.ubGunShotsLeft = (UINT16)std::min(o.shots, max_shots);
      } else if (o.shots >= 0 && weapon_index < MAXITEMS && ammo_index < MAXITEMS &&
          Magazine[ammo_index].ubCalibre != NOAMMO && Magazine[ammo_index].ubMagSize > 0 && Magazine[ammo_index].ubAmmoType < MAXITEMS &&
          Magazine[ammo_index].ubCalibre == Weapon[weapon_index].ubCalibre) {
        const auto &magazine = Magazine[ammo_index];
        const int gun_capacity = GetMagSize(obj, i);
        const int max_shots = std::min<int>(gun_capacity, magazine.ubMagSize);
        gun.ubGunShotsLeft = (UINT16)std::max(0, std::min(o.shots, max_shots));
        gun.usGunAmmoItem = (UINT16)ammo_id;
        gun.ubGunAmmoType = magazine.ubAmmoType;
      } else {
        gun.ubGunShotsLeft = 0;
        gun.usGunAmmoItem = NOTHING;
        gun.ubGunAmmoType = 0;
        gun.ubGunState &= ~GS_CARTRIDGE_IN_CHAMBER;
      }
      if (!gun.ubGunShotsLeft) gun.ubGunState &= ~GS_CARTRIDGE_IN_CHAMBER;
    }
  }
  if (depth < kMaxPocketDepth && !o.pockets.empty() && obj->ubNumberOfObjects == 1 &&
      Item[obj->usItem].usItemClass == IC_LBEGEAR &&
      Item[obj->usItem].ubClassIndex < LoadBearingEquipment.size()) {
    LBENODE *node = nullptr;
    for (const Obj &pocket : o.pockets) {
      if (pocket.slot < 0 || pocket.slot >= MAX_ITEMS_IN_LBE) continue;
      if (node) {
        OBJECTTYPE &dest = node->inv[pocket.slot];
        if (dest.exists() && (dest.usItem != remap_item(pocket.item) ||
            dest.ubNumberOfObjects + pocket.n > MAX_OBJECTS_PER_SLOT)) continue;
      }
      OBJECTTYPE child;
      if (!make(pocket, &child, soldier_id, depth + 1)) continue;
      if (!node) {
        CreateLBE(obj, soldier_id, MAX_ITEMS_IN_LBE);
        node = obj->GetLBEPointer(0);
        node->ZipperFlag = FALSE;
        node->uiNodeChecksum = 0;
      }
      OBJECTTYPE &dest = node->inv[pocket.slot];
      if (!dest.exists() || dest.usItem == child.usItem) dest.ForceAddObjectsToStack(child);
    }
  }
  return true;
}

// Rule 2: the carried record overwrites the profile (and the new soldier) the moment the merc joins.
void apply(const Merc &m, SOLDIERTYPE *s) {
  MERCPROFILESTRUCT &p = gMercProfiles[m.id];
  INT8 *ps[kStats] = {&p.bLife, &p.bLifeMax, &p.bAgility, &p.bDexterity, &p.bStrength, &p.bLeadership, &p.bWisdom,
                      &p.bMarksmanship, &p.bMechanical, &p.bExplosive, &p.bMedical};
  for (int i = 0; i < kStats; ++i) *ps[i] = (INT8)m.stats[i];
  p.bLife = p.bLifeMax = std::max<INT8>(p.bLifeMax, 1);  // a new campaign starts healed
  p.bExpLevel = (INT8)m.level;
  if (m.gain.size() == (size_t)kStats) {
    INT16 *pg[kStats] = {&p.sExpLevelGain, &p.sLifeGain, &p.sAgilityGain, &p.sDexterityGain, &p.sStrengthGain, &p.sLeadershipGain,
                         &p.sWisdomGain, &p.sMarksmanshipGain, &p.sMechanicGain, &p.sExplosivesGain, &p.sMedicalGain};
    for (int i = 0; i < kStats; ++i) *pg[i] = (INT16)m.gain[i];
  }
  for (int i = 0; i < 30; ++i) p.bSkillTraits[i] = i < (int)m.traits.size() ? (INT8)m.traits[i] : 0;
  p.bCharacterTrait = (INT8)m.character;
  if (m.days) p.usTotalDaysServed = (UINT16)m.days;
  // records carry no version tag: same size is taken as same layout (STRUCT_Records is POD, fixed since 1.13)
  std::string rec; if (from_hex(m.rec, &rec) && rec.size() == sizeof p.records) memcpy(&p.records, rec.data(), rec.size());
  else if (!m.rec.empty()) fprintf(stderr, "[ja2n] ngplus: records of %d skipped (%zu bytes, expected %zu)\n", m.id, rec.size(), sizeof p.records);
  if (!s) return;
  s->stats.bLife = p.bLife; s->stats.bLifeMax = p.bLifeMax; s->stats.bAgility = p.bAgility; s->stats.bDexterity = p.bDexterity;
  s->stats.bStrength = p.bStrength; s->stats.bLeadership = p.bLeadership; s->stats.bWisdom = p.bWisdom;
  s->stats.bMarksmanship = p.bMarksmanship; s->stats.bMechanical = p.bMechanical; s->stats.bExplosive = p.bExplosive;
  s->stats.bMedical = p.bMedical; s->stats.bExpLevel = p.bExpLevel;
  for (int i = 0; i < 30; ++i) s->stats.ubSkillTraits[i] = (UINT8)p.bSkillTraits[i];
  if (m.inv.empty()) {  // nothing carried: keep the default kit
    if (s->bTeam == gbPlayerNum) DirtyMercPanelInterface(s, DIRTYLEVEL2);
    return;
  }
  bool replaced = false;
  std::vector<std::pair<size_t, OBJECTTYPE>> saved_letters;
  int placed = 0, dropped = 0, prev = -1;
  for (const Obj &o : m.inv) {
    OBJECTTYPE obj; if (!make(o, &obj, s->ubID)) { ++dropped; continue; }
    if (!replaced) {
      for (size_t k = 0; k < s->inv.size(); ++k) {
        const OBJECTTYPE &item = s->inv[k];
        if (item.usItem == LETTER) saved_letters.emplace_back(k, item);
      }
      for (size_t k = 0; k < s->inv.size(); ++k) DeleteObj(&s->inv[k]);
      for (auto &saved : saved_letters) {
        OBJECTTYPE &letter = saved.second;
        if (!s->inv[saved.first].exists()) s->inv[saved.first] = letter;
        else if (!AutoPlaceObject(s, &letter, FALSE) && s->sGridNo >= 0 && s->sGridNo < WORLD_MAX)
          AddItemToPool(s->sGridNo, &letter, INVISIBLE, 0, 0, 0);
      }
      g_kit_replaced = m.id;
      replaced = true;
    }
    if (o.slot >= 0 && (unsigned)o.slot < s->inv.size() && o.slot <= INT8_MAX) {
      const INT8 slot = (INT8)o.slot;
      const UINT8 max_stack = ItemSlotLimit(&obj, slot, s);
      const bool head_ok =
          (slot != HEAD1POS || CompatibleFaceItem(obj.usItem, s->inv[HEAD2POS].usItem)) &&
          (slot != HEAD2POS || CompatibleFaceItem(obj.usItem, s->inv[HEAD1POS].usItem));
      if (o.slot == prev && s->inv[slot].exists() && s->inv[slot].usItem == obj.usItem &&
          s->inv[slot].ubNumberOfObjects + obj.ubNumberOfObjects <= max_stack) {
        s->inv[slot].ForceAddObjectsToStack(obj);
      } else if (!s->inv[slot].exists() && head_ok && CanItemFitInPosition(s, &obj, slot, FALSE) &&
                 obj.ubNumberOfObjects <= max_stack) {
        s->inv[slot] = obj;
      } else if (!AutoPlaceObject(s, &obj, FALSE)) { ++dropped; continue; }
    } else if (!AutoPlaceObject(s, &obj, FALSE)) { ++dropped; continue; }
    prev = o.slot; ++placed;
  }
  fprintf(stderr, "[ja2n] ngplus: %d gets %d carried items (%d dropped)\n", m.id, placed, dropped);
  if (s->bTeam == gbPlayerNum) DirtyMercPanelInterface(s, DIRTYLEVEL2);
}

// I.M.P. identity (face, palettes, sex, body, background, attitudes) from the carried profile record.
bool restore_imp_identity(const Merc &m) {
  MERCPROFILESTRUCT *t = new MERCPROFILESTRUCT(); bool ok = load_blob(m, t);
  if (ok) {
    MERCPROFILESTRUCT &p = gMercProfiles[m.id];
    memcpy(p.zName, t->zName, sizeof p.zName); memcpy(p.zNickname, t->zNickname, sizeof p.zNickname);
    p.ubFaceIndex = t->ubFaceIndex; p.usEyesX = t->usEyesX; p.usEyesY = t->usEyesY; p.usMouthX = t->usMouthX; p.usMouthY = t->usMouthY;
    memcpy(p.PANTS, t->PANTS, sizeof p.PANTS); memcpy(p.VEST, t->VEST, sizeof p.VEST);
    memcpy(p.SKIN, t->SKIN, sizeof p.SKIN); memcpy(p.HAIR, t->HAIR, sizeof p.HAIR);
    p.bSex = t->bSex; p.ubBodyType = t->ubBodyType; p.uiBodyTypeSubFlags = t->uiBodyTypeSubFlags;
    if (t->usBackground < NUM_BACKGROUND &&
        (zBackground[t->usBackground].szShortName[0] != 0 || zBackground[t->usBackground].szName[0] != 0))
      p.usBackground = t->usBackground;
    else
      p.usBackground = 0;
    p.bSexist = t->bSexist; p.bRacist = t->bRacist; p.bRace = t->bRace; p.bNationality = t->bNationality;
    p.bHatedNationality = t->bHatedNationality; p.bHatedNationalityCareLevel = t->bHatedNationalityCareLevel;
    p.bAttitude = t->bAttitude; p.bAppearance = t->bAppearance; p.bAppearanceCareLevel = t->bAppearanceCareLevel;
    p.bRefinement = t->bRefinement; p.bRefinementCareLevel = t->bRefinementCareLevel; p.bDisability = t->bDisability;
  }
  delete t; return ok;
}

std::string companion(const char *save) { return std::string(save) + ".ngplus"; }
}  // namespace

bool ja2n_ngplus_active() { return g_active; }

namespace {
// Explicit (env / ini) file, else the default ngplus.txt.
bool import_disabled() {
  const char *value = getenv("JA2N_NGPLUS_DISABLE");
  return value && std::strcmp(value, "1") == 0;
}

std::string import_path(bool *explicit_file) {
  const char *e = getenv("JA2N_NGPLUS_IMPORT");
  std::string p = e ? e : ja2n_native_ini("ngplus_import");
  *explicit_file = !p.empty();
  return p.empty() ? kDefaultImport : p;
}
bool read_carry(const std::string &path, CarryOver *c, std::string *err) {
  std::ifstream f(path, std::ios::binary); if (!f) { *err = "cannot read"; return false; }
  std::stringstream ss; ss << f.rdbuf(); return parse(ss.str(), c, err);
}
bool is_chopper_export(const std::string &path);

void apply_legacy_chopper_arrivals(CarryOver &carry, const std::string &path) {
  // Old extraction files omit arrival flags but list only boarded mercs and casualty records.
  if (std::none_of(carry.mercs.begin(), carry.mercs.end(), [](const Merc &m) { return m.arrival_days > 0; })) {
    const bool legacy_chopper = is_chopper_export(path);
    for (Merc &m : carry.mercs)
      if (!m.dead && (legacy_chopper || m.imp)) m.arrival_days = 1;
  }
}
}  // namespace

// New-game options screen: run number the file would start (0 = no usable file); *preselect = explicit file.
int ja2n_ngplus_offer(bool *preselect) {
  g_choice = 0; // the screen decides: Cancel or a later game without Done never imports (review P2/P3)
  *preselect = false;
  if (import_disabled()) return 0;
  bool ex = false; std::string path = import_path(&ex), err; CarryOver c;
  *preselect = ex;
  if (!read_carry(path, &c, &err)) { if (ex) fprintf(stderr, "[ja2n] ngplus: %s not offered: %s\n", path.c_str(), err.c_str()); return 0; }
  fprintf(stderr, "[ja2n] ngplus: offered %s (run %d, %s)\n", path.c_str(), std::min(c.run + 1, 1000000), ex ? "on" : "off");
  return std::min(c.run + 1, 1000000);
}
void ja2n_ngplus_choose(bool on) { g_choice = on ? 1 : 0; fprintf(stderr, "[ja2n] ngplus: chosen %s\n", on ? "on" : "off"); }

// Merc hire (A.I.M. / M.E.R.C.), right after HireMerc: the gear cost to waive when the carried gear replaced the
// bought kit of this merc (0 otherwise). One-shot.
// A.I.M. funds check, before HireMerc: the kit cost that will be waived because this merc brings carried gear.
int ja2n_ngplus_gear_waiver(int id, int cost) {
  if (!g_active || cost <= 0 || id < 0 || id >= NUM_PROFILES) return 0;
  const Merc *m = pending(id); return m && !m->dead && !m->inv.empty() ? cost : 0;
}
int ja2n_ngplus_gear_refund(int id, int cost) {
  bool r = g_active && g_kit_replaced == id && cost > 0; g_kit_replaced = -1;
  if (r) fprintf(stderr, "[ja2n] ngplus: %d: carried gear replaced the bought kit, %d not charged\n", id, cost);
  return r ? cost : 0;
}

namespace {
void rebuild_item_remap(const CampaignRoster &c, const std::string &target_hash) {
  g_item_remap.clear(); g_have_item_names = false;
  if (c.items != target_hash) {
    g_have_item_names = true;
    if (c.item_names.empty()) {
      fprintf(stderr, "[ja2n] ngplus: item table differs without itemname map: dropping carried items\n");
      return;
    }
    struct Match {
      unsigned count = 0;
      int target_id = 0;
    };
    std::map<std::pair<uint32_t, std::string>, Match> targets;
    for (UINT32 id = 1; id < gMAXITEMS_READ && id < MAXITEMS; ++id) {
      if (!valid_item(static_cast<int>(id))) continue;
      auto &match = targets[{Item[id].usItemClass, ascii_lower(utf8(Item[id].szItemName, 80))}];
      ++match.count;
      match.target_id = static_cast<int>(id);
    }
    for (const ItemName &in : c.item_names) {
      const std::string want = ascii_lower(in.name);
      if (valid_item(in.id) && (uint32_t)Item[in.id].usItemClass == in.cls &&
          ascii_lower(utf8(Item[in.id].szItemName, 80)) == want) {
        g_item_remap[in.id] = in.id;
        continue;
      }
      const auto match = targets.find({in.cls, want});
      if (match == targets.end()) continue;
      if (match->second.count == 1) {
        g_item_remap[in.id] = match->second.target_id;
      } else {
        fprintf(stderr, "[ja2n] ngplus: WARNING ambiguous item %d (%s, class %u): skipping remap\n",
                in.id, in.name.c_str(), static_cast<unsigned>(in.cls));
      }
    }
    fprintf(stderr, "[ja2n] ngplus: cross-campaign item remap: %zu/%zu matched by name\n",
            g_item_remap.size(), c.item_names.size());
  }
}

uint8_t live_profile_type(int id) {
  if (gProfilesIMP[id].ProfilId == id) return 6;
  if (gProfilesAIM[id].ProfilId == id) return 1;
  if (gProfilesMERC[id].ProfilId == id) return 2;
  if (gProfilesRPC[id].ProfilId == id) return 3;
  if (gProfilesNPC[id].ProfilId == id) return 4;
  if (gProfilesVehicle[id].ProfilId == id) return 5;
  return 0;
}

std::string canonical_identity(const Merc &m) {
  const std::string name = fold_roster_name(m.full_name.empty() ? m.name : m.full_name);
  if (is_larry_name(m.full_name, m.name) || ((m.id == 46 || m.id == 47) && m.full_name.empty() && m.name.empty())) return "larry roachburn";
  if (name == "manuel rivas" || name == "мануэль") return "manuel";
  if (name == "dimitri guzzo" || name == "димитрий") return "dimitri";
  return name;
}

bool has_npc_script(int slot) {
  char path[32];
  std::snprintf(path, sizeof path, "NPCData\\%03d.NPC", slot);
  return FileExists((STR)path);
}

bool is_hireable_type(uint8_t type) {
  return type == 1 || type == 2 || type == 6;
}

Choices import_choices(std::string &error) {
  Choices choices;
  const char *em = getenv("JA2N_NGPLUS_MONEY"), *ed = getenv("JA2N_NGPLUS_DEAD");
  const std::string money = em ? em : ja2n_native_ini("ngplus_money");
  const std::string dead = ed ? ed : ja2n_native_ini("ngplus_dead");
  parse_choices(money.c_str(), dead.c_str(), &choices, &error);
  return choices;
}

struct RosterPlacement {
  int id = -1;
  const char *reserve_reason = nullptr;
  int arrival_days = 0;
  bool rpc = false;
  std::string cache_dir;
  std::string portrait_cache_dir;
  bool same_source_slot = false;
};

std::vector<std::vector<RosterPlacement>> plan_roster(
    const CarryOver &raw, const std::vector<RosterProfile> &target_profiles,
    const std::vector<uint8_t> &target_types, const std::string &target_campaign,
    bool skitz_aliases) {
  std::vector<RosterProfile> cross_campaign_profiles = target_profiles;
  std::set<std::string> recruitable_names;
  for (int id = 0; id < NUM_PROFILES; ++id) {
    const uint8_t type = target_types[id];
    if (type >= 1 && type <= 3 && !target_profiles[id].full_name.empty())
      recruitable_names.insert(fold_roster_name(target_profiles[id].full_name));
  }
  for (int id = 0; id < NUM_PROFILES; ++id) {
    if (target_types[id] == 0 || (id == 47 && is_larry_name(target_profiles[47].full_name, target_profiles[47].nickname)) ||
        (target_types[id] == 4 && recruitable_names.count(fold_roster_name(target_profiles[id].full_name))))
      cross_campaign_profiles[id] = {};
  }
#ifdef JA2UB
  for (const auto &pair : {std::pair<int, int>{165, 58}, {166, 59}, {167, 64},
                           {168, 61}, {195, 62}, {229, 60}}) {
    const auto &twin = target_profiles[pair.second];
    if (target_types[pair.second] != 0 && (!twin.full_name.empty() || !twin.nickname.empty()))
      cross_campaign_profiles[pair.first] = {};
  }
#endif
  // A cross-campaign contract for Skitz keeps the shared agency identity.
  if (skitz_aliases) cross_campaign_profiles[urbanChaosSkitzProfile] = {};
  const auto contains_manuel = [](const std::string &name) {
    const std::string folded = fold_roster_name(name);
    return folded.find("manuel") != std::string::npos || folded.find("мануэль") != std::string::npos;
  };
  const bool allow_manuel_alias = !kIsUB && 229 < NUM_PROFILES &&
      target_types[229] != 0 &&
      (contains_manuel(target_profiles[229].full_name) || contains_manuel(target_profiles[229].nickname));
  std::vector<const CampaignRoster *> sources{&raw};
  for (const CampaignRoster &source : raw.waiting) sources.push_back(&source);
  std::vector<std::vector<int>> source_matches(sources.size());
  std::vector<std::vector<size_t>> source_records(sources.size());
  std::set<std::string> seen_identities;
  std::vector<bool> matched_slots(NUM_PROFILES, false);
  std::vector<bool> global_reserved(NUM_PROFILES, false);
  std::vector<const Merc *> guest_reservations(NUM_PROFILES, nullptr);
  for (size_t j = 0; j < sources.size(); ++j) {
    const CampaignRoster &source = *sources[j];
    const bool same_campaign = source.campaign == target_campaign;
    const auto &target = same_campaign ? target_profiles : cross_campaign_profiles;
    std::vector<Merc> unique_mercs;
    for (size_t i = 0; i < source.mercs.size(); ++i) {
      const Merc &merc = source.mercs[i];
      const std::string ident = canonical_identity(merc);
      if (!merc.imp && !merc.full_name.empty() && !ident.empty() && !seen_identities.insert(ident).second) continue;
      source_records[j].push_back(i);
      unique_mercs.push_back(merc);
    }
    auto &matches = source_matches[j];
    std::vector<RosterProfile> source_target = target;
    for (int slot = 0; slot < NUM_PROFILES; ++slot)
      if (global_reserved[slot] && source_target[slot].imp) source_target[slot] = {};
    matches = match_profiles(unique_mercs, source_target, same_campaign);
    for (size_t i = 0; i < matches.size(); ++i) {
      const Merc &merc = source.mercs[source_records[j][i]];
      int &id = matches[i];
      if (!merc.imp && target_types[46] != 0 && is_larry_name(target_profiles[46].full_name, target_profiles[46].nickname) && canonical_identity(merc) == "larry roachburn")
        id = 46;
      if (id >= 0) {
        matched_slots[id] = global_reserved[id] = true;
      } else if (same_campaign && merc.id < NUM_PROFILES && ja2n_is_valid_guest_slot(merc.id) &&
                 !merc.dead && !merc.imp && merc.arrival_days > 0 && !merc.blob.empty() &&
                 !guest_reservations[merc.id]) {
        guest_reservations[merc.id] = &merc;
        global_reserved[merc.id] = true;
      }
    }
  }

  std::vector<bool> used(NUM_PROFILES, false);
  std::vector<bool> reserved = global_reserved;
  const auto safe_guest_slot = [&](int slot) {
    return target_types[slot] == 0 && !target_profiles[slot].imp &&
        target_profiles[slot].nickname.empty() && target_profiles[slot].full_name.empty() &&
        !reserved[slot] && !used[slot] && !has_npc_script(slot);
  };
  std::vector<std::vector<RosterPlacement>> plan(sources.size());

  for (size_t j = 0; j < sources.size(); ++j) {
    const CampaignRoster &source = *sources[j];
    const bool same_campaign = source.campaign == target_campaign;
    const auto &matches = source_matches[j];
    auto &placements = plan[j];
    placements.resize(source.mercs.size());

    for (size_t i = 0; i < matches.size(); ++i) {
      const size_t record = source_records[j][i];
      const Merc &merc = source.mercs[record];
      auto &placement = placements[record];
      placement.arrival_days = merc.arrival_days;
      placement.rpc = merc.rpc;
      int id = matches[i];
      if (id < 0 && !merc.imp && canonical_identity(merc) == "manuel") {
        if (kIsUB) {
          if (60 < NUM_PROFILES && !reserved[60] && target_types[60] != 0 &&
              (is_hireable_type(target_types[60]) || !(target_types[60] == 4 || target_types[60] == 5 ||
                ja2n_is_story_protected_slot(60, target_campaign.c_str(), kIsUB)))) id = 60;
        }
        else if (allow_manuel_alias && !reserved[229]) id = 229;
      }

      if (id >= 0) {
        if (used[id]) continue;
        const bool target_hireable = is_hireable_type(target_types[id]);
        const bool protected_slot = (target_types[id] == 4 || target_types[id] == 5 ||
            ja2n_is_story_protected_slot(id, target_campaign.c_str(), kIsUB));
        if (!same_campaign && !target_hireable && protected_slot) {
          placement.reserve_reason = "story role";
          continue;
        }
        if (!target_hireable && protected_slot) placement.arrival_days = 0;
        if (!target_hireable && !same_campaign && !merc.dead) {
          placement.rpc = true;
          if (kIsUB && id >= 57 && id <= 72)
            placement.portrait_cache_dir = guest_cache_dir(source.campaign, merc.id, merc);
        }
      } else {
        if (!merc.imp && merc.arrival_days == 0) {
          placement.reserve_reason = "pending";
          continue;
        }
        const bool from_guest_slot = ja2n_is_valid_guest_slot(merc.id);
        if (!merc.dead && !merc.imp && (!same_campaign || from_guest_slot)) {
          if (!merc.blob.empty()) {
            const bool returning_guest = same_campaign && from_guest_slot && merc.id < NUM_PROFILES;
            if (returning_guest && guest_reservations[merc.id] == &merc && !matched_slots[merc.id])
              reserved[merc.id] = false;
            if (returning_guest && safe_guest_slot(merc.id)) {
              id = merc.id;
            } else {
              for (int slot = 202; slot < NUM_PROFILES && slot <= 254; ++slot) {
                if (ja2n_is_valid_guest_slot(slot) && safe_guest_slot(slot)) {
                  id = slot;
                  break;
                }
              }
            }
          }
          if (id < 0) {
            placement.reserve_reason = merc.blob.empty() ? "no profile data" : "no guest slot";
            continue;
          }
          placement.rpc = true;
          placement.cache_dir = guest_cache_dir(source.campaign, merc.id, merc);
          placement.same_source_slot = same_campaign && merc.id == id;
        } else {
          placement.reserve_reason = merc.dead ? "dead" : "unmatched";
          continue;
        }
      }
      used[id] = reserved[id] = true;
      placement.id = id;
    }
  }
  return plan;
}

void append_prompt_name(std::string &list, const std::string &name, const char *reason = nullptr) {
  if (!list.empty()) list += ", ";
  list += name;
  if (reason) {
    list += " (";
    list += reason;
    list += ')';
  }
}

std::string cap_list(const std::string &s, size_t max_len) {
  if (s.size() <= max_len) return s;
  if (max_len < 4) return s.substr(0, max_len);
  const size_t end = s.rfind(", ", max_len - 4);
  return s.substr(0, end == std::string::npos ? max_len - 4 : end) + "...";
}

void resolve_roster(CarryOver &carry, std::map<int, CampaignRoster> &guest_sources,
                    std::map<int, std::string> &portrait_cache_dirs) {
  std::vector<RosterProfile> profiles;
  std::vector<uint8_t> types;
  profiles.reserve(NUM_PROFILES);
  types.reserve(NUM_PROFILES);
  for (int id = 0; id < NUM_PROFILES; ++id) {
    const MERCPROFILESTRUCT &p = gMercProfiles[id];
    types.push_back(live_profile_type(id));
    profiles.push_back({types.back() == 6, utf8(p.zNickname, NICKNAME_LENGTH), utf8(p.zName, NAME_LENGTH)});
  }
  const std::string target_campaign = default_campaign_id();
  const auto plan = plan_roster(carry, profiles, types, target_campaign, UrbanChaosHasSkitzAliases());
  auto waiting = std::move(carry.waiting);
  auto primary = std::move(static_cast<CampaignRoster &>(carry));
  static_cast<CampaignRoster &>(carry) = CampaignRoster();
  carry.waiting.clear();
  carry.campaign = target_campaign;
  carry.items = item_table_hash();

  auto merge_roster = [&](CampaignRoster &source, const std::vector<RosterPlacement> &placements,
                          bool was_waiting) {
    if (source.mercs.empty()) return;
    rebuild_item_remap(source, carry.items);
    std::vector<Merc> deferred;
    for (size_t i = 0; i < source.mercs.size(); ++i) {
      Merc &merc = source.mercs[i];
      const auto &placement = placements[i];
      if (placement.reserve_reason) {
        fprintf(stderr, "[ja2n] ngplus: keeping %s (profile %d from %s) in reserve: %s\n",
                merc.name.c_str(), merc.id, source.campaign.c_str(), placement.reserve_reason);
        deferred.push_back(std::move(merc));
        continue;
      }
      const int id = placement.id;
      if (id < 0) continue;
      if (was_waiting || id != merc.id)
        fprintf(stderr, "[ja2n] ngplus: matched %s from profile %d to %d%s\n",
                merc.name.c_str(), merc.id, id, was_waiting ? " (returning from reserve)" : "");
      if (!placement.cache_dir.empty()) {
        g_guest_cache_info[id] = {placement.cache_dir, placement.same_source_slot};
        // A failed hire returns the guest to reserve with its source profile and inventory IDs.
        auto &guest_source = guest_sources[id];
        guest_source.campaign = source.campaign;
        guest_source.items = source.items;
        guest_source.mercs.push_back(merc);
        const auto item_ids = carried_item_ids(guest_source);
        for (const ItemName &item : source.item_names)
          if (item_ids.count(item.id)) guest_source.item_names.push_back(item);
      }
      if (!placement.portrait_cache_dir.empty())
        portrait_cache_dirs[id] = placement.portrait_cache_dir;
      merc.id = id;
      merc.arrival_days = placement.arrival_days;
      merc.rpc = placement.rpc;
      remap_inventory(merc);
      carry.mercs.push_back(std::move(merc));
    }
    if (deferred.empty()) return;
    source.mercs.swap(deferred);
    const auto item_ids = carried_item_ids(source);
    source.item_names.erase(std::remove_if(source.item_names.begin(), source.item_names.end(), [&](const ItemName &item) {
      return item_ids.count(item.id) == 0;
    }), source.item_names.end());
    carry.waiting.push_back(std::move(source));
  };
  merge_roster(primary, plan.front(), false);
  for (size_t i = 0; i < waiting.size(); ++i) merge_roster(waiting[i], plan[i + 1], true);
  rebuild_item_remap(carry, carry.items);
  record_item_names(carry);
}
}  // namespace

bool ja2n_ngplus_format_extract_prompt(bool tactical, char *buf, size_t cap, bool *can_extract) {
  *can_extract = false;
  if (buf && cap) buf[0] = '\0';

  std::string coming, staying;
  INT32 max_extract = 0;
  INT32 requested_squad = -1;
  if (tactical) {
    if (IsChopperExtractUnavailable()) {
      if (buf && cap)
        std::snprintf(buf, cap, "%s", "Cannot extract while underground, in combat, or during an active chopper flight.");
      return true;
    }
    // Match the seat limits in BeginChopperExtractNow.
    constexpr INT32 kMinHeliSeats = 6;
    constexpr INT32 kMaxHeliSeats = CODE_MAXIMUM_NUMBER_OF_PLAYER_MERCS;
    max_extract = gGameOptions.ubSquadSize;
    if (max_extract < kMinHeliSeats) max_extract = kMinHeliSeats;
    if (max_extract > kMaxHeliSeats) max_extract = kMaxHeliSeats;
    if (iCurrentTacticalSquad >= 0 && iCurrentTacticalSquad < NUMBER_OF_SQUADS)
      requested_squad = iCurrentTacticalSquad;
  }
  std::vector<std::string> requested, others;
  const auto &team = gTacticalStatus.Team[gbPlayerNum];
  for (int i = team.bFirstID; i <= team.bLastID; ++i) {
    if (i < 0 || i >= TOTAL_SOLDIERS) continue;
    const SOLDIERTYPE *p = MercPtrs[i];
    if (!p || !p->bActive || p->bTeam != gbPlayerNum || p->stats.bLife <= 0 ||
        p->ubProfile == NO_PROFILE || p->ubProfile >= NUM_PROFILES) continue;
    std::string name = utf8(p->name, sizeof p->name / sizeof p->name[0]);
    if (name.empty()) name = utf8(gMercProfiles[p->ubProfile].zNickname, NICKNAME_LENGTH);
    if (name.empty()) name = "Profile " + std::to_string(p->ubProfile);
    const bool in_vehicle = p->flags.uiStatusFlags & (SOLDIER_DRIVER | SOLDIER_PASSENGER);
    if (ja2n_is_extractable_soldier(p) &&
        (!tactical || (p->bInSector && p->stats.bLife >= OKLIFE && !in_vehicle))) {
      if (!tactical) append_prompt_name(coming, name);
      else if (requested_squad >= 0 && p->bAssignment == requested_squad) requested.push_back(std::move(name));
      else others.push_back(std::move(name));
    } else {
      const char *reason = "not in sector";
      if (p->flags.uiStatusFlags & SOLDIER_VEHICLE) reason = "vehicle";
      else if (AM_A_ROBOT(p)) reason = "robot";
      else if (p->ubWhatKindOfMercAmI == MERC_TYPE__EPC) reason = "escort";
      else if (in_vehicle) reason = "in vehicle";
      else if (p->stats.bLife < OKLIFE) reason = "incapacitated";
      append_prompt_name(staying, name, reason);
    }
  }

  for (const std::string &name : requested.empty() ? others : requested) {
    if (max_extract > 0) {
      append_prompt_name(coming, name);
      --max_extract;
    } else {
      append_prompt_name(staying, name, "chopper full");
    }
  }
  if (!requested.empty())
    for (const std::string &name : others) append_prompt_name(staying, name, "other squad");

  *can_extract = !coming.empty();
  if (buf && cap) {
    std::string summary = *can_extract
        ? "Call Chopper Extraction? Current saves stay untouched."
        : "No eligible mercs can board the extraction chopper right now.";
    if (!staying.empty()) summary += "\nStaying behind: " + cap_list(staying, 130);
    if (*can_extract) summary += "\nComing along: " + cap_list(coming, 130);
    if (summary.size() >= cap && cap >= 4) summary = summary.substr(0, cap - 4) + "...";
    std::snprintf(buf, cap, "%s", summary.c_str());
  }
  return true;
}

bool ja2n_ngplus_preview_import(char *buf, size_t cap, bool *should_prompt) {
  *should_prompt = false;
  if (buf && cap) buf[0] = '\0';
  if (import_disabled()) return false;
  bool ex = false;
  const std::string path = import_path(&ex);
  CarryOver raw;
  std::string err;
  if (!read_carry(path, &raw, &err)) return false;
  apply_legacy_chopper_arrivals(raw, path);
  const Choices choices = import_choices(err);

  std::vector<RosterProfile> profiles;
  std::vector<uint8_t> types;
  bool skitz_aliases = false;
  ja2n_build_target_roster_preview(&profiles, &types, &skitz_aliases);
  const std::string target_campaign = default_campaign_id();
  const auto plan = plan_roster(raw, profiles, types, target_campaign, skitz_aliases);

  const int team_cap = OUR_TEAM_SIZE_NO_VEHICLE > 0 ? OUR_TEAM_SIZE_NO_VEHICLE : 18;
  int arrivals = 0;
  std::string joining, pending_hires, staying;
  auto add_to_summary = [&](const CampaignRoster &source, const std::vector<RosterPlacement> &placements) {
    for (size_t i = 0; i < source.mercs.size(); ++i) {
      const Merc &merc = source.mercs[i];
      const auto &placement = placements[i];
      const bool target_hireable = placement.id >= 0 && is_hireable_type(types[placement.id]);
      if (merc.dead && !(choices.revive_dead && target_hireable)) continue;
      const std::string name = !merc.name.empty() ? merc.name :
          (!merc.full_name.empty() ? merc.full_name : "Profile " + std::to_string(merc.id));
      if (placement.reserve_reason) {
        append_prompt_name(staying, name, placement.reserve_reason);
      } else if (placement.id >= 0) {
        const bool guest = !placement.cache_dir.empty();
        const bool arrives = (merc.imp ? (!merc.blob.empty() && placement.arrival_days > 0) : (guest || placement.arrival_days > 0)) &&
            (target_hireable ||
             !ja2n_is_story_protected_slot(placement.id, target_campaign.c_str(), kIsUB));
        if (!arrives) append_prompt_name(pending_hires, name);
        else if (arrivals >= team_cap) append_prompt_name(staying, name, "team full");
        else {
          append_prompt_name(joining, name, guest ? "guest" : nullptr);
          ++arrivals;
        }
      }
    }
  };
  add_to_summary(raw, plan.front());
  for (size_t i = 0; i < raw.waiting.size(); ++i) add_to_summary(raw.waiting[i], plan[i + 1]);

  const bool same_campaign = raw.campaign == target_campaign;
  *should_prompt = !staying.empty() || (!same_campaign && !joining.empty());
  std::string summary;
  if (!staying.empty()) summary = "Staying behind (in reserve): " + cap_list(staying, 115) + "\n";
  summary += "Joining this campaign: " + (joining.empty() ? std::string("None") : cap_list(joining, 115));
  if (!pending_hires.empty()) summary += "\nPending (hire or recruit later): " + cap_list(pending_hires, 90);
  if (staying.empty()) summary += "\nStaying behind (in reserve): None";
  summary += "\nStart campaign with these settings?";
  if (buf && cap) {
    if (summary.size() >= cap && cap >= 4) summary = summary.substr(0, cap - 4) + "...";
    std::snprintf(buf, cap, "%s", summary.c_str());
  }
  return true;
}

// InitNewGame (first screen): start an NG+ run if an import file is set; otherwise make sure no old state leaks in.
void ja2n_ngplus_new_game() {
  CancelChopperExtractRequest(TRUE);
  g_guest_cache_info.clear();
  g_item_remap.clear(); g_have_item_names = false;
  g_active = false; g_state = CarryOver(); g_kit_replaced = -1;
  int choice = g_choice; g_choice = -1;
  if (import_disabled()) return;
  bool ex = false; std::string path = import_path(&ex);
  if (choice == 0 || (choice < 0 && !ex)) return;  // declined on the options screen / nothing explicit
  CarryOver c; std::string err;
  if (!read_carry(path, &c, &err)) { fprintf(stderr, "[ja2n] ngplus: import %s failed: %s\n", path.c_str(), err.c_str()); return; }
  apply_legacy_chopper_arrivals(c, path);
  const Choices ch = import_choices(err);
  if (!err.empty()) fprintf(stderr, "[ja2n] ngplus: %s (default used)\n", err.c_str());
#ifdef JA2UB
  apply_ub_import_facts(c, ch.revive_dead);
#endif
  std::map<int, CampaignRoster> guest_sources;
  std::map<int, std::string> portrait_cache_dirs;
  resolve_roster(c, guest_sources, portrait_cache_dirs);
  const int cash_carried = carried_money(c, ch);
  g_active = true; g_state = std::move(c); g_state.run = std::min(g_state.run + 1, 1000000);
  int dead = 0, imps = 0, arriving = 0, pend = 0, revived = 0, risen = 0;
  std::vector<int> back;
  for (Merc &m : g_state.mercs) {  // revived hireable mercs: record turns alive here, applied when hired
    if (m.dead && ch.revive_dead && m.id >= 0 && m.id < NUM_PROFILES && hireable(m.id)) { m.dead = false; ++risen; }
  }
  const std::vector<Merc> list = g_state.mercs;  // HireMerc -> ja2n_ngplus_on_join -> drop_pending erases from g_state.mercs
  const bool larry_pair = NUM_PROFILES > 47 &&
      is_larry_name(utf8(gMercProfiles[46].zName, NAME_LENGTH), utf8(gMercProfiles[46].zNickname, NICKNAME_LENGTH)) &&
      is_larry_name(utf8(gMercProfiles[47].zName, NAME_LENGTH), utf8(gMercProfiles[47].zNickname, NICKNAME_LENGTH));
  for (const Merc &m : list) {
    if (m.id < 0 || m.id >= NUM_PROFILES) continue;  // parser allows 0..254; guard against a smaller NUM_PROFILES
    if (m.dead) {
      if (larry_pair && (m.id == 46 || m.id == 47)) {
        gMercProfiles[46].bMercStatus = MERC_IS_DEAD;
        gMercProfiles[47].bMercStatus = MERC_IS_DEAD;
      } else if (hireable(m.id)) {
        gMercProfiles[m.id].bMercStatus = MERC_IS_DEAD;
      } else {  // story characters return (quest facts)
        back.push_back(m.id);
        ++revived;
        continue;
      }
      ++dead;
      continue;
    }
    const auto guest_source = guest_sources.find(m.id);
    const bool is_guest = guest_source != guest_sources.end();
    const bool allow_rpc_arrival = !hireable(m.id) && (is_guest || m.arrival_days > 0) &&
        !ja2n_is_story_protected_slot(m.id, g_state.campaign.c_str(), kIsUB);
    if (!hireable(m.id) && !allow_rpc_arrival) {
      if (!m.rpc) { back.push_back(m.id); continue; }
      ++pend;
      continue;
    }
    if (!m.arrival_days && !is_guest) { ++pend; continue; }
    if (SOLDIERTYPE *existing = FindSoldierByProfileID(static_cast<UINT8>(m.id), TRUE)) {
      ja2n_ngplus_on_join(existing);
      if (m.imp) ++imps;
      ++arriving;
      continue;
    }
    if (m.imp && !restore_imp_identity(m)) {
      fprintf(stderr, "[ja2n] ngplus: I.M.P. %d not restored (no I.M.P. slot or bad profile record)\n", m.id); ++pend; continue;
    }
    MERCPROFILESTRUCT &p = gMercProfiles[m.id];
    MERCPROFILESTRUCT prev_prof = p;
    UINT8 prev_rpc = gProfilesRPC[m.id].ProfilId;
    if (is_guest && !restore_guest_profile(m.id, m)) {
      fprintf(stderr, "[ja2n] ngplus: WARNING guest %s not restored in profile %d\n", m.name.c_str(), m.id);
      ++pend;
      continue;
    }
    if (m.id == 70 && gMercProfiles[70].sSalary > 3300) gMercProfiles[70].sSalary = 3300;
#ifndef JA2UB
    if (m.id == 195) LaptopSaveInfo.ubJohnPossibleMissedFlights = 0;
    if (gProfilesMERC[m.id].ProfilId == m.id && LaptopSaveInfo.gubPlayersMercAccountStatus == MERC_NO_ACCOUNT) {
      LaptopSaveInfo.gubPlayersMercAccountStatus = MERC_ACCOUNT_VALID;
      if (LaptopSaveInfo.guiPlayersMercAccountNumber == 0)
        LaptopSaveInfo.guiPlayersMercAccountNumber = 10000 + Random(89999);
    }
#endif
    if (!hireable(m.id) && !is_guest) {
      p.sSectorX = 0;
      p.sSectorY = 0;
      p.bSectorZ = 0;
      p.ubCivilianGroup = NON_CIV_GROUP;
#ifdef JA2UB
      if (m.id == 68 || m.id == 70) p.sSalary = 0;
#endif
    }
    const INT8 previous_status = p.bMercStatus;
    p.bMercStatus = MERC_OK;
    p.uiDayBecomesAvailable = 0;
    MERC_HIRE_STRUCT h; memset(&h, 0, sizeof h);
    h.ubProfileID = (UINT8)m.id; h.sSectorX = gsMercArriveSectorX; h.sSectorY = gsMercArriveSectorY;
    h.fUseLandingZoneForArrival = TRUE; h.fCopyProfileItemsOver = FALSE;
    h.iTotalContractLength = m.imp ? -1 : (!hireable(m.id) ? 0 : std::max(1, m.arrival_days));
    h.ubInsertionCode = INSERTION_CODE_ARRIVING_GAME; h.uiTimeTillMercArrives = GetMercArrivalTimeOfDay();
    INT8 r = HireMerc(&h);  // -> ja2n_ngplus_on_join applies stats/level/gear
    if (r == MERC_HIRE_OK) {
      if (is_guest) {
        const auto cached = g_guest_cache_info.find(m.id);
        const std::string dir = cached != g_guest_cache_info.end()
            ? cached->second.first : guest_cache_dir(g_state.campaign, m.id, m);
        const bool same_source_slot = cached != g_guest_cache_info.end() && cached->second.second;
        sync_guest_assets_to_vfs(m.id, dir, same_source_slot);
      } else if (kIsUB && !hireable(m.id) && m.id >= 57 && m.id <= 72) {
        const auto pit = portrait_cache_dirs.find(m.id);
        if (pit != portrait_cache_dirs.end()) {
          sync_cached_portraits_to_vfs(p.ubFaceIndex, pit->second);
          if (p.ubFaceIndex != m.id) sync_cached_portraits_to_vfs(m.id, pit->second);
        }
      }
      if (!hireable(m.id)) p.ubMiscFlags |= PROFILE_MISC_FLAG_RECRUITED;
      if (m.imp) {
        LaptopSaveInfo.iIMPIndex = m.id;
        LaptopSaveInfo.fIMPCompletedFlag = TRUE;
        ++imps;
      }
      ++arriving;
      if (ja2n::coop::Arbiter *a = ja2n_coop_arbiter()) {
        a->set_owner(m.id, m.owner);
        if (m.owner) fprintf(stderr, "[ja2n] ngplus: I.M.P. %d owner P%d restored\n", m.id, m.owner);
      }
    } else {
      if (!hireable(m.id)) {
        gMercProfiles[m.id] = prev_prof;
        gProfilesRPC[m.id].ProfilId = prev_rpc;
      }
      if (is_guest) {
        g_guest_cache_info.erase(m.id);
        drop_pending(m.id);
        g_state.waiting.push_back(std::move(guest_source->second));
        fprintf(stderr, "[ja2n] ngplus: guest %d moved to reserve after initial hire failed (%d)\n", m.id, r);
        continue;
      }
      if (m.imp) p.bMercStatus = previous_status;
      ++pend;
      if (m.imp) fprintf(stderr, "[ja2n] ngplus: hiring I.M.P. %d failed (%d)\n", m.id, r);
      else fprintf(stderr, "[ja2n] ngplus: merc %d kept pending after initial hire failed (%d)\n", m.id, r);
    }
  }
  g_kit_replaced = -1;  // the initial hires above bring their already owned equipment
  for (int id : back)  // a returned story character starts fresh and is exported anew once recruited
    for (size_t i = 0; i < g_state.mercs.size(); ++i) if (g_state.mercs[i].id == id) { g_state.mercs.erase(g_state.mercs.begin() + i); break; }
  int cash = cash_carried;
  int room = kMaxMoney - std::max<int>(LaptopSaveInfo.iCurrentBalance, 0);  // starting cash is booked already
  cash = std::min(cash, std::max(room, 0));
  if (cash > 0) AddTransactionToPlayersBook(ANONYMOUS_DEPOSIT, 0, GetWorldTotalMin(), cash);
  fprintf(stderr, "[ja2n] ngplus: import %s: run %d, %d I.M.P. on the team, %d initial arrivals total, %d dead, %d revived, %d pending, %d story characters back, $%d carried (%d%%)\n",
          path.c_str(), g_state.run, imps, arriving, dead, risen, pend, revived, cash, ch.money_pct);
}

// HireMerc / RecruitRPC / RecruitEPC, after the soldier exists on the player team.
void ja2n_ngplus_on_join(SOLDIERTYPE *s) {
  if (!g_active || !s || s->ubProfile >= NUM_PROFILES || s->ubWhatKindOfMercAmI == MERC_TYPE__EPC) return;
  const Merc *m = pending(s->ubProfile);
  if (!m && UrbanChaosHasSkitzAliases() && s->ubProfile == urbanChaosSkitzProfile) {
    m = pending(agencySkitzProfile);
    if (!m || m->dead) return;
    { Merc copy = *m; apply(copy, s); drop_pending(agencySkitzProfile); }
    return;
  }
  if (!m || m->dead) return;
  Merc copy = *m; apply(copy, s); drop_pending(copy.id);
  fprintf(stderr, "[ja2n] ngplus: carried record applied to %d (level %d)\n", copy.id, copy.level);
}

bool ja2n_ngplus_pending_arrival(UINT8 profile) {
  if (!hireable(profile)) return false;
  const Merc *m = g_active ? pending(profile) : nullptr;
  return m && !m->dead && m->arrival_days > 0;
}

// SaveGame success: the NG+ state travels with the save; a non-NG+ save removes a stale companion.
bool write_text(const std::string &path, const std::string &t) {
  HWFILE f = open_new(path.c_str()); UINT32 w = 0;
  bool ok = f && FileWrite(f, (PTR)t.data(), (UINT32)t.size(), &w) && w == t.size(); if (f) FileClose(f);
  return ok;
}
bool write_text(const char *save, const char *suffix, const std::string &text) {
  if (!save || !suffix) return false;
  std::string path = std::string(save) + suffix;
  std::replace(path.begin(), path.end(), '\\', '/');
#ifdef USE_VFS
  const auto *profile = getVFS()->getProfileStack()->getWriteProfile();
  const std::string root = profile ? profile->cRoot.to_string() : std::string();
  if (root.empty()) return false;
  path = root + "/" + path;
#endif
  return ensure_parent_dirs(path) && write_atomic(path.c_str(), text);
}
// Each companion starts with "# save=<FNV-1a 64 of the save file>" (a comment line for the parser), so only a
// companion written for exactly this save is loaded: a stale stage or an old companion left by a failed write or
// delete never applies to another save.
std::string save_stamp(const char *save) {
  HWFILE f = FileOpen((STR)save, FILE_ACCESS_READ, FALSE); if (!f) return std::string();
  Fnv h; std::vector<char> b(1 << 16); UINT32 n = FileGetSize(f), left = n, got = 0; bool ok = n > 0;
  while (ok && left) { UINT32 k = left < b.size() ? left : (UINT32)b.size(); ok = FileRead(f, b.data(), k, &got) && got == k; h.add(b.data(), k); left -= k; }
  FileClose(f);
  return ok ? "# save=" + h.hex() + "\n" : std::string();
}
// Staged: <companion>.tmp first, then the companion, then the stage is removed (FileMove bypasses the VFS profile
// mapping, so no rename). A failure at any point keeps a readable stamped copy (the stage, which after_load falls
// back to) and makes SaveGame report the failure.
bool ja2n_ngplus_after_save(const char *save) {
  std::string c = companion(save), tmp = c + ".tmp";
  const std::string st = save_stamp(save);
  bool ok = true;
  if (!g_active) {  // a leftover that cannot be removed is harmless: its stamp does not match this save
    for (const std::string &x : {c, tmp})
      if (FileExistsNoDB((STR)x.c_str()) && !FileDelete((STR)x.c_str())) fprintf(stderr, "[ja2n] ngplus: cannot remove stale %s\n", x.c_str());
  } else {
    std::string t = st + write(g_state);
    for (const auto &entry : g_guest_cache_info) {
      const int slot = entry.first;
      if (ja2n_is_valid_guest_slot(slot) && gProfilesRPC[slot].ProfilId == slot && gMercProfiles[slot].bLifeMax > 0)
        t += "# guest_cache " + std::to_string(slot) + " " + (entry.second.second ? "1 " : "0 ") + entry.second.first + "\n";
    }
    ok = !st.empty() && write_text(tmp, t) && write_text(c, t);
    if (ok) { FileDelete((STR)tmp.c_str()); fprintf(stderr, "[ja2n] ngplus: run %d saved with %s\n", g_state.run, save); }
    else fprintf(stderr, "[ja2n] ngplus: writing %s FAILED\n", c.c_str());
  }

  if (!ok) return false;
  const CarryOver snap = build_export_carryover();
  std::string ngp_path = std::string(save) + ".ngp";
  std::replace(ngp_path.begin(), ngp_path.end(), '\\', '/');
  std::string disk_path = ngp_path;
#ifdef USE_VFS
  const auto *profile = getVFS()->getProfileStack()->getWriteProfile();
  const std::string root = profile ? profile->cRoot.to_string() : std::string();
  disk_path = root.empty() ? std::string() : root + "/" + ngp_path;
#endif
  if (st.empty() || disk_path.empty()) {
    fprintf(stderr, "[ja2n] ngplus: warning: writing %s FAILED\n", ngp_path.c_str());
  } else if (snap.mercs.empty() && snap.waiting.empty()) {
    for (const std::string &x : {disk_path, disk_path + ".tmp"})
      if (std::remove(x.c_str()) != 0 && errno != ENOENT) fprintf(stderr, "[ja2n] ngplus: cannot remove stale %s\n", x.c_str());
  } else {
    std::string name(save);
    name.erase(0, name.find_last_of("/\\") + 1);
    const size_t ext = name.find_last_of('.');
    if (ext != std::string::npos && ext != 0) name.erase(ext);
    for (char &ch : name)
      if (static_cast<unsigned char>(ch) < 0x20 || ch == 0x7f) ch = ' ';
    const std::string payload = st + "# campaign=" + snap.campaign + "\n# save_name=" + name
      + "\n# day=" + std::to_string(GetWorldDay()) + "\n" + write(snap);
    if (!ensure_parent_dirs(disk_path) || !write_atomic(disk_path.c_str(), payload)) {
      fprintf(stderr, "[ja2n] ngplus: warning: writing %s FAILED\n", ngp_path.c_str());
    }
  }
  return ok;
}

// LoadSavedGame success: restore (or clear) the NG+ state, then the optional export.
void ja2n_ngplus_after_load(const char *save) {
  CancelChopperExtractRequest(TRUE);
  g_guest_cache_info.clear();
  g_kit_replaced = -1;
  g_item_remap.clear(); g_have_item_names = false;
  g_active = false; g_state = CarryOver();
  std::string c = save ? companion(save) : std::string(), st = save ? save_stamp(save) : std::string();
  for (const std::string &p : {c, c + ".tmp"}) {  // the stage only exists if the last save failed half-way
    HWFILE f = c.empty() || !FileExistsNoDB((STR)p.c_str()) ? 0 : FileOpen((STR)p.c_str(), FILE_ACCESS_READ, FALSE);
    if (!f) continue;
    UINT32 n = FileGetSize(f), got = 0; std::string t(n, 0), err;
    bool ok = n && FileRead(f, &t[0], n, &got) && got == n; FileClose(f);
    if (ok && (st.empty() || t.compare(0, st.size(), st))) { fprintf(stderr, "[ja2n] ngplus: %s belongs to another save, ignored\n", p.c_str()); continue; }
    if (ok && parse(t, &g_state, &err)) {
      g_active = true;
      std::istringstream lines(t);
      std::string line;
      while (std::getline(lines, line)) {
        const std::string prefix = "# guest_cache ";
        if (line.compare(0, prefix.size(), prefix) != 0) continue;
        std::istringstream fields(line.substr(prefix.size()));
        int slot;
        std::string rest;
        if (!(fields >> slot) || fields.get() != ' ' || !std::getline(fields, rest)) continue;
        if (!rest.empty() && rest.back() == '\r') rest.pop_back();
        bool same_source = false;
        std::string dir = rest;
        if (rest.size() > 2 && (rest[0] == '0' || rest[0] == '1') && rest[1] == ' ') {
          same_source = rest[0] == '1';
          dir = rest.substr(2);
        }
        std::string canonical_dir;
        if (!resolve_guest_cache_dir(dir, &canonical_dir)) continue;
        if (ja2n_is_valid_guest_slot(slot) && gProfilesRPC[slot].ProfilId == slot && gMercProfiles[slot].bLifeMax > 0) {
          g_guest_cache_info[slot] = {canonical_dir, same_source};
          sync_guest_assets_to_vfs(slot, canonical_dir, same_source);
        }
      }
      rebuild_item_remap(g_state, item_table_hash());
      fprintf(stderr, "[ja2n] ngplus: NG+ run %d restored from %s (%zu records)\n", g_state.run, p.c_str(), g_state.mercs.size());
      break;
    }
    g_state = CarryOver(); fprintf(stderr, "[ja2n] ngplus: %s unreadable (%s), NG+ state dropped\n", p.c_str(), err.c_str());
  }
  const char *path = getenv("JA2N_NGPLUS_EXPORT"); if (path && *path) do_export(path);
}

namespace {
std::string handoff_campaign_id(const char *campaign_id) {
  const char *env_id = getenv("JA2N_CAMPAIGN_ID");
  return (env_id && *env_id) ? std::string(env_id)
    : (campaign_id && *campaign_id) ? std::string(campaign_id) : default_campaign_id();
}

std::string handoff_path() {
  const char *env_hpath = getenv("JA2N_HANDOFF_PATH");
  if (!env_hpath || !*env_hpath) env_hpath = getenv("JA2N_CAMPAIGN_HANDOFF");
  std::string hpath = (env_hpath && *env_hpath) ? env_hpath : ja2n_native_ini("campaign_handoff");
  return hpath.empty() ? "Profiles/Shared/ngplus_handoff.json" : hpath;
}

std::vector<std::string> handoff_completed(const std::string &hpath,
                                           std::string *export_path = nullptr,
                                           std::string *ngplus_file = nullptr,
                                           std::string *source = nullptr,
                                           std::string *from = nullptr,
                                           std::string *chopper_export = nullptr) {
  std::vector<std::string> completed = g_active ? g_state.completed : std::vector<std::string>{};
  std::ifstream handoff(hpath);
  std::string line;
  while (std::getline(handoff, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.compare(0, 10, "completed=") == 0) {
      std::istringstream ids(line.substr(10));
      std::string id;
      while (std::getline(ids, id, ',')) add_unique(&completed, id);
    } else if (export_path && line.compare(0, 12, "export_path=") == 0) {
      *export_path = line.substr(12);
    } else if (ngplus_file && line.compare(0, 12, "ngplus_file=") == 0) {
      *ngplus_file = line.substr(12);
    } else if (source && line.compare(0, 7, "source=") == 0) {
      *source = line.substr(7);
    } else if (from && line.compare(0, 5, "from=") == 0) {
      *from = line.substr(5);
    } else if (chopper_export && line.compare(0, 20, "chopper_export_path=") == 0) {
      *chopper_export = line.substr(20);
    }
  }
  return completed;
}

bool is_chopper_export(const std::string &path) {
  std::string export_path, ngplus_file, source, extract;
  handoff_completed(handoff_path(), &export_path, &ngplus_file, &source, nullptr, &extract);
  if (extract.empty() && source == "chopper_extract")
    extract = export_path.empty() ? ngplus_file : export_path;
  if (extract.empty()) return false;
  if (extract == path) return true;
  const std::string normalized = normalized_output_path(path);
  return !normalized.empty() && normalized == normalized_output_path(extract);
}

std::string join_completed(const std::vector<std::string> &completed) {
  std::string joined;
  for (const std::string &id : completed) {
    if (!joined.empty()) joined += ',';
    joined += id;
  }
  return joined;
}
}  // namespace

extern "C" void ja2n_ngplus_on_victory(const char *campaign_id) {
  const std::string cid = handoff_campaign_id(campaign_id);
  const std::string hpath = handoff_path();

  const char *env_vpath = getenv("JA2N_EXPORT_PATH");
  if (!env_vpath || !*env_vpath) env_vpath = getenv("JA2N_NGPLUS_VICTORY_FILE");
  std::string vpath = (env_vpath && *env_vpath) ? env_vpath : ja2n_native_ini("ngplus_victory_file");
  if (vpath.empty()) vpath = hpath.substr(0, hpath.find_last_of("/\\") + 1) + "ngplus_victory.txt";

  std::string previous_export, previous_ngplus, previous_source, previous_from, chopper_export;
  std::vector<std::string> completed =
    handoff_completed(hpath, &previous_export, &previous_ngplus, &previous_source, &previous_from, &chopper_export);
  if (chopper_export.empty() && previous_source == "chopper_extract")
    chopper_export = previous_export.empty() ? previous_ngplus : previous_export;
  add_unique(&completed, cid);
  const std::string joined = join_completed(completed);
  const bool is_arulco = (cid == "arulco" || cid == "arulco-revisited" || cid == "ja2-113");
  const bool has_tracona = std::any_of(completed.begin(), completed.end(), [](const std::string &id) {
    return id == "tracona" || id == "tracona-expanded" || id == "tracona-ub";
  });
  std::string next = (is_arulco && !has_tracona) ? "tracona" : "choose";

  std::string export_path;
  bool ok = false;
  // When there are mercs to carry over, publish the handoff after the export is complete.
  if (ensure_parent_dirs(hpath)
      && do_export(vpath.c_str(), false, cid.c_str(), &export_path, true, false, &completed, hpath)
      && (export_path.empty() || distinct_output_paths(export_path, hpath))) {
    if (export_path.empty()) {
      CarryOver carry;
      std::string error;
      for (std::string *path : {&previous_export, &previous_ngplus})
        if (!path->empty() && (!read_carry(*path, &carry, &error) || carry.mercs.empty())) path->clear();
    }
    const bool preserves_export = export_path.empty() && (!previous_export.empty() || !previous_ngplus.empty());
    std::ostringstream f;
    f << "[Handoff]\n";
    if (preserves_export && !previous_source.empty()) f << "source=" << previous_source << '\n';
    f << "from=" << (preserves_export ? previous_from : cid)
      << "\ncompleted=" << joined << "\nrecommended_next=" << next
      << "\nexport_path=" << (export_path.empty() ? previous_export : export_path)
      << "\nngplus_file=" << (export_path.empty() ? previous_ngplus : export_path)
      << "\nchopper_export_path=" << chopper_export
      << "\nrun=" << (g_active ? g_state.run : 1) << '\n';
    ok = !f.fail() && write_atomic(hpath.c_str(), f.str());
  }
  // An open campaign selector may still reference an earlier export.
  if (!ok && !export_path.empty()) std::remove(export_path.c_str());
  fprintf(stderr, "[ja2n] ngplus: victory handoff %s -> %s to %s%s\n",
          cid.c_str(), next.c_str(), hpath.c_str(), ok ? "" : " - WRITE FAILED");
}

bool ja2n_ngplus_on_chopper_extract(const char *campaign_id, const UINT8 *boarded_profiles, size_t boarded_count) {
  const std::string cid = handoff_campaign_id(campaign_id);
  const std::string hpath = handoff_path();
  const char *env_epath = getenv("JA2N_EXPORT_PATH");
  const std::string epath = (env_epath && *env_epath) ? env_epath
    : hpath.substr(0, hpath.find_last_of("/\\") + 1) + "ngplus_extract.txt";
  const std::vector<std::string> completed = handoff_completed(hpath);
  const std::string joined = join_completed(completed);

  std::string export_path;
  bool ok = false;
  if (ensure_parent_dirs(epath) && ensure_parent_dirs(hpath)
      && do_export(epath.c_str(), false, cid.c_str(), &export_path, false, true, &completed, hpath, boarded_profiles, boarded_count)
      && distinct_output_paths(export_path, hpath)) {
    std::ostringstream f;
    f << "[Handoff]\nsource=chopper_extract\nfrom=" << cid << "\ncompleted=" << joined
      << "\nrecommended_next=choose\nexport_path=" << export_path << "\nngplus_file=" << export_path
      << "\nchopper_export_path=" << export_path
      << "\nrun=" << (g_active ? g_state.run : 1) << '\n';
    ok = !f.fail() && write_atomic(hpath.c_str(), f.str());
  }
  if (!ok && !export_path.empty()) std::remove(export_path.c_str());
  fprintf(stderr, "[ja2n] ngplus: chopper extract %s -> %s (%s)\n",
          cid.c_str(), hpath.c_str(), ok ? "ok" : "failed");
  return ok;
}

extern "C" bool ja2n_ngplus_on_chopper_extract(const char *campaign_id) {
  return ja2n_ngplus_on_chopper_extract(campaign_id, nullptr, 0);
}
