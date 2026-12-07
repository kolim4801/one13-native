// ============================================================================
// Jagged Alliance 2 — Native 64-Bit Port (version: JA2N_VERSION, set by scripts/build-setup-gui.sh)
// Pure Graphical Windows-Style Setup Wizard (SDL2 GUI, Zero Terminal Needed)
// Supports Linux x86_64/ARM64, macOS Apple Silicon (arm64), and native Windows x86_64.
// ============================================================================
#ifdef _WIN32
#define SDL_MAIN_HANDLED
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>
#include <wincrypt.h>
#include <direct.h>
#endif

#include <SDL.h>
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <set>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

#ifndef _WIN32
#include <dirent.h>
#ifndef __APPLE__
#include <pwd.h>
#include <spawn.h>
#endif
#include <sys/statvfs.h>
#include <unistd.h>
#endif
#ifdef __APPLE__
#include <limits.h>
#include <mach-o/dyld.h>
#endif

namespace fs = std::filesystem;

#ifndef JA2N_VERSION
#define JA2N_VERSION "1.4.0"
#endif

static const uint64_t FONT8X8[95] = {
    0x0000000000000000ULL, 0x18180018183c3c18ULL, 0x0000000000246666ULL, 0x36367f36367f3636ULL,
    0x18187c063c603e18ULL, 0x006333180c666300ULL, 0x6e333b6e1c36361cULL, 0x00000000000c1818ULL,
    0x30180c0c0c0c1830ULL, 0x0c1830303030180cULL, 0x00663cff3c660000ULL, 0x0018187e18180000ULL,
    0x000c181800000000ULL, 0x0000007e00000000ULL, 0x0018180000000000ULL, 0x03060c183060c080ULL,
    0x3c66666e76663c00ULL, 0x7e181818181c1800ULL, 0x7e060c3060663c00ULL, 0x3c66603860663c00ULL,
    0x30307f33363c3000ULL, 0x3c6660603e067e00ULL, 0x3c66663e06663c00ULL, 0x1818183030667e00ULL,
    0x3c66663c66663c00ULL, 0x3c66607c66663c00ULL, 0x0018180000181800ULL, 0x0c18180000181800ULL,
    0x30180c060c183000ULL, 0x00007e00007e0000ULL, 0x060c1830180c0600ULL, 0x1818001830663c00ULL,
    0x3c067b7b7b663c00ULL, 0x66667e66663c1800ULL, 0x3e66663e66663e00ULL, 0x3c66060606663c00ULL,
    0x3e66666666663e00ULL, 0x7e06063e06067e00ULL, 0x0606063e06067e00ULL, 0x7c66760606663c00ULL,
    0x6666667e66666600ULL, 0x3c18181818183c00ULL, 0x1e33333030307800ULL, 0x66361e1e36666600ULL,
    0x7e06060606060600ULL, 0x6363636b7f776300ULL, 0x6363737b6f676300ULL, 0x3c66666666663c00ULL,
    0x06063e6666663e00ULL, 0x603c766666663c00ULL, 0x66361e3e66663e00ULL, 0x3c66603c06663c00ULL,
    0x1818181818187e00ULL, 0x3c66666666666600ULL, 0x183c666666666600ULL, 0x63777f6b63636300ULL,
    0x63663c183c666600ULL, 0x1818183c66666600ULL, 0x7e060c1830607e00ULL, 0x3c0c0c0c0c0c3c00ULL,
    0xc06030180c060300ULL, 0x3c30303030303c00ULL, 0x0000000063361c08ULL, 0xff00000000000000ULL,
    0x0000000000180c0cULL, 0x7c667c603c000000ULL, 0x3e66663e06060600ULL, 0x3c6606663c000000ULL,
    0x7c66667c60606000ULL, 0x3c067e663c000000ULL, 0x0c0c3e0c0c6c3800ULL, 0x3c607c663c000000ULL,
    0x6666663e06060600ULL, 0x3c18181800180000ULL, 0x1c36363030003000ULL, 0x66361e3666060600ULL,
    0x3c18181818181c00ULL, 0x636b7f6b36000000ULL, 0x666666663e000000ULL, 0x3c6666663c000000ULL,
    0x063e66663e000000ULL, 0x607c66663c000000ULL, 0x060666663e000000ULL, 0x3e603c067c000000ULL,
    0x380c0c3e0c0c0000ULL, 0x7c66666666000000ULL, 0x183c666666000000ULL, 0x367f6b6363000000ULL,
    0x663c183c66000000ULL, 0x3c607c6666000000ULL, 0x7e0c18307e000000ULL, 0x380c0c070c0c3800ULL,
    0x1818180018181800ULL, 0x070c0c380c0c0700ULL, 0x0000003b6e000000ULL
};

static const int WIN_W = 860;
static const int WIN_H = 520;

static void fill_rect(SDL_Renderer* r, int x, int y, int w, int h, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255) {
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderFillRect(r, &rc);
}

static void draw_rect(SDL_Renderer* r, int x, int y, int w, int h, uint8_t cr, uint8_t cg, uint8_t cb) {
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderDrawRect(r, &rc);
}

static void draw_char(SDL_Renderer* r, int x, int y, char c, int scale, uint8_t cr, uint8_t cg, uint8_t cb) {
    if (c < 32 || c > 126) c = '?';
    uint64_t glyph = FONT8X8[c - 32];
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int row = 0; row < 8; ++row) {
        uint8_t bits = (glyph >> (row * 8)) & 0xFF;
        for (int col = 0; col < 8; ++col) {
            if (bits & (1 << col)) {
                SDL_Rect px = {x + col * scale, y + row * scale, scale, scale};
                SDL_RenderFillRect(r, &px);
            }
        }
    }
}

static void draw_text(SDL_Renderer* r, int x, int y, const std::string& s, int scale, uint8_t cr, uint8_t cg, uint8_t cb, int max_chars = 999) {
    int cx = x;
    int count = 0;
    for (size_t i = 0; i < s.size() && count < max_chars; ++i) {
        unsigned char uc = (unsigned char)s[i];
        char ch = (uc >= 32 && uc <= 126) ? (char)uc : '?';
        draw_char(r, cx, y, ch, scale, cr, cg, cb);
        cx += 8 * scale + 1;
        count++;
    }
}

struct Button {
    int x, y, w, h;
    std::string label;
    bool primary;
    bool enabled;
};

static bool hit_box(int mx, int my, int x, int y, int w, int h) {
    return mx >= x && mx < x + w && my >= y && my < y + h;
}

static void draw_button(SDL_Renderer* r, const Button& b, int mx, int my) {
    bool hov = b.enabled && hit_box(mx, my, b.x, b.y, b.w, b.h);
    if (!b.enabled) {
        fill_rect(r, b.x, b.y, b.w, b.h, 42, 42, 54);
        draw_rect(r, b.x, b.y, b.w, b.h, 70, 70, 86);
        int tw = (int)b.label.size() * 9;
        draw_text(r, b.x + (b.w - tw) / 2, b.y + (b.h - 8) / 2, b.label, 1, 115, 115, 130);
        return;
    }
    if (b.primary) {
        fill_rect(r, b.x, b.y, b.w, b.h, hov ? 162 : 138, hov ? 96 : 78, hov ? 46 : 36);
        draw_rect(r, b.x, b.y, b.w, b.h, 210, 145, 85);
    } else {
        fill_rect(r, b.x, b.y, b.w, b.h, hov ? 64 : 48, hov ? 64 : 48, hov ? 82 : 64);
        draw_rect(r, b.x, b.y, b.w, b.h, 110, 110, 136);
    }
    int tw = (int)b.label.size() * 9;
    draw_text(r, b.x + (b.w - tw) / 2, b.y + (b.h - 8) / 2, b.label, 1, 248, 248, 252);
}

static void draw_checkbox(SDL_Renderer* r, int x, int y, bool checked, const std::string& label, int mx, int my) {
    bool hov = hit_box(mx, my, x, y - 2, 460, 20);
    fill_rect(r, x, y, 16, 16, hov ? 45 : 32, hov ? 45 : 32, hov ? 60 : 44);
    draw_rect(r, x, y, 16, 16, checked ? 185 : 110, checked ? 115 : 110, checked ? 55 : 135);
    if (checked) {
        fill_rect(r, x + 3, y + 3, 10, 10, 165, 98, 44);
    }
    draw_text(r, x + 24, y + 4, label, 1, 235, 235, 242);
}

static std::string to_lower_str(std::string s) {
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

static bool ends_with_ci(const std::string& s, const std::string& suf) {
    if (s.size() < suf.size()) return false;
    return to_lower_str(s.substr(s.size() - suf.size())) == to_lower_str(suf);
}

static bool file_exists(const fs::path& p) {
    std::error_code ec;
    return !p.empty() && fs::is_regular_file(fs::path(p), ec);
}

static bool dir_exists(const fs::path& p) {
    std::error_code ec;
    return !p.empty() && fs::is_directory(fs::path(p), ec);
}

static fs::path get_home_dir() {
#ifdef _WIN32
    const wchar_t* up = _wgetenv(L"USERPROFILE");
    if (up && *up) return up;
    return "C:\\Users";
#else
    const char* h = getenv("HOME");
    return (h && *h) ? std::string(h) : std::string("/");
#endif
}

#ifdef _WIN32
#define SETUP_ENV(name) _wgetenv(L##name)
#else
#define SETUP_ENV(name) getenv(name)
#endif

static fs::path::string_type lower_path_text(fs::path::string_type value) {
    for (auto& ch : value) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    return value;
}

static bool is_exe_path(const fs::path& path) {
    return lower_path_text(path.extension().native()) == fs::path(".exe").native();
}

#ifndef _WIN32
static std::string run_cmd_capture(const std::string& cmd) {
    FILE* fp = popen(cmd.c_str(), "r");
    if (!fp) return "";
    char buf[1024];
    std::string out;
    while (fgets(buf, sizeof(buf), fp)) out += buf;
    pclose(fp);
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    return out;
}
#endif

// Built-in SDL2 Graphical File/Folder Browser Modal
struct FileBrowserModal {
    bool active = false;
    bool pick_dir = false;
    int target_field = 0; // 0 = gog_path, 1 = mod_path
    fs::path cur_dir;
    std::vector<std::pair<fs::path, bool>> entries; // (name, is_dir)
    int scroll = 0;

    void open(const fs::path& start_dir, bool dir_mode, int field) {
        active = true;
        pick_dir = dir_mode;
        target_field = field;
        cur_dir = dir_exists(start_dir) ? start_dir : get_home_dir();
        refresh();
    }

    void refresh() {
        entries.clear();
        scroll = 0;
        entries.push_back({".. (Parent Folder)", true});
#ifdef _WIN32
        if (cur_dir == "DRIVES:") {
            entries.clear();
            wchar_t buf[512] = {};
            DWORD n = GetLogicalDriveStringsW(512, buf);
            for (DWORD i = 0; n < 512 && i < n;) {
                std::wstring drv(buf + i);
                i += (DWORD)drv.size() + 1;
                if (!drv.empty()) entries.push_back({drv, true});
            }
            return;
        }
#endif
        std::vector<fs::path> dirs, files;
        std::error_code ec;
        for (const auto& it : fs::directory_iterator(fs::path(cur_dir), fs::directory_options::skip_permission_denied, ec)) {
            fs::path n = it.path().filename();
            if (n.empty() || n == "." || n == ".." || n.native()[0] == '.') continue;
            if (it.is_directory(ec)) dirs.push_back(n);
            else if (!pick_dir && it.is_regular_file(ec)) files.push_back(n);
        }
        std::sort(dirs.begin(), dirs.end());
        std::sort(files.begin(), files.end());
        for (const auto& d : dirs) entries.push_back({d, true});
        for (const auto& f : files) entries.push_back({f, false});
    }
};

enum class InstallResult { Idle, Running, Succeeded, Failed };

struct WizardState {
    int step = 0; // 0=Welcome, 1=Files, 2=Options, 3=Installing, 4=Done
    fs::path gog_path;
    bool gog_is_exe = false;
    fs::path mod_path;
#ifdef _WIN32
    fs::path installed_prefix;
    std::wstring installed_language;
#elif !defined(__APPLE__)
    fs::path installed_game_dir, installed_bin_dir;
    std::string installed_language;
#endif
    bool opt_coop = true;
    bool opt_shortcuts = true;
    bool opt_adult = false;
    bool opt_launch_now = true;
    int lang_idx = 0; // 0=auto, 1=en, 2=de, 3=fr, 4=pl, 5=ru

    std::atomic<int> progress_pct{0};
    bool install_running = false;
    std::atomic<InstallResult> install_result{InstallResult::Idle};
    std::thread install_thread;
    std::mutex log_mtx;
    std::vector<std::string> logs;
    std::string status_line = "Ready to install.";
    FileBrowserModal browser;

    ~WizardState() {
        if (install_thread.joinable()) install_thread.join();
    }

    void add_log(const std::string& line) {
        std::lock_guard<std::mutex> lk(log_mtx);
        logs.push_back(line);
        if (logs.size() > 12) logs.erase(logs.begin());
        status_line = line;
        printf("[JA2-Setup] %s\n", line.c_str());
        fflush(stdout);
    }

    void auto_detect_files() {
        fs::path home = get_home_dir();
        if (const auto* gp = SETUP_ENV("JA2_SETUP_GOG_PATH")) {
            if (file_exists(gp)) { gog_path = gp; gog_is_exe = true; }
            else if (dir_exists(gp)) { gog_path = gp; gog_is_exe = false; }
        }
        if (const auto* mp = SETUP_ENV("JA2_SETUP_MOD_PATH")) {
            if (file_exists(mp) || dir_exists(mp)) mod_path = mp;
        }
        std::vector<fs::path> dirs = {home / "Downloads", home / "Desktop", ".", home};
        for (const auto& d : dirs) {
            if (!gog_path.empty() && !mod_path.empty()) break;
            if (!dir_exists(d)) continue;
            std::error_code ec;
            for (const auto& it : fs::directory_iterator(fs::path(d), fs::directory_options::skip_permission_denied, ec)) {
                if (!it.is_regular_file(ec)) continue;
                auto low = lower_path_text(it.path().filename().native());
                const fs::path name(low);
                if (gog_path.empty() && low.rfind(fs::path("setup_jagged_alliance_2").native(), 0) == 0 && name.extension() == ".exe") {
                    if (low.find(fs::path("wildfire").native()) == fs::path::string_type::npos) {
                        gog_path = it.path();
                        gog_is_exe = true;
                    }
                }
                if (mod_path.empty() && name == "sci-7609-ar.7z") {
                    mod_path = it.path();
                }
            }
        }
        if (gog_path.empty()) {
            std::vector<fs::path> gdirs = {
                home / "GOG Games/Jagged Alliance 2 Wildfire",
                home / "GOG Games/Jagged Alliance 2",
                home / "Games/GOG/Jagged Alliance 2 Wildfire",
                home / "Games/GOG/Jagged Alliance 2",
                home / "Games/Jagged Alliance 2",
                home / ".local/share/Steam/steamapps/common/Jagged Alliance 2",
                home / "gamedata/JA2-Arulco-Revisited",
#ifdef _WIN32
                "C:\\GOG Games\\Jagged Alliance 2 Wildfire",
                "C:\\GOG Games\\Jagged Alliance 2",
                "C:\\Program Files (x86)\\GOG Galaxy\\Games\\Jagged Alliance 2 Wildfire",
                "C:\\Program Files (x86)\\GOG Galaxy\\Games\\Jagged Alliance 2",
                "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Jagged Alliance 2",
#else
                "/mnt/programs/ja2-data"
#endif
            };
            for (const auto& gd : gdirs) {
                if (dir_exists(gd)) {
                    gog_path = gd;
                    gog_is_exe = false;
                    break;
                }
            }
        }
    }
};

#ifdef _WIN32
// ============================================================================
// Native Windows C++17 Installer Backend (zero Python / external script needed)
// ============================================================================
static fs::path win32_exe_dir() {
    std::wstring buf(MAX_PATH, L'\0');
    for (;;) {
        DWORD n = GetModuleFileNameW(nullptr, buf.data(), static_cast<DWORD>(buf.size()));
        if (!n) throw std::system_error(GetLastError(), std::system_category(), "GetModuleFileNameW");
        if (n < buf.size()) return fs::path(buf.substr(0, n)).parent_path();
        buf.resize(buf.size() * 2);
    }
}

static fs::path win32_ci_lookup(const fs::path& root, const std::string& rel) {
    std::error_code ec;
    fs::path direct = root / fs::path(rel);
    if (fs::exists(direct, ec)) return direct;
    fs::path cur = root;
    std::stringstream ss(rel);
    std::string part;
    while (std::getline(ss, part, '/')) {
        if (part.empty()) continue;
        fs::path exact = cur / part;
        if (fs::exists(exact, ec)) { cur = exact; continue; }
        const auto wide = fs::path(part).native();
        bool hit = false;
        if (fs::is_directory(cur, ec)) {
            for (const auto& e : fs::directory_iterator(cur, ec)) {
                if (CompareStringOrdinal(e.path().filename().c_str(), -1, wide.c_str(), -1, TRUE) == CSTR_EQUAL) {
                    cur = e.path();
                    hit = true;
                    break;
                }
            }
        }
        if (!hit) return fs::path();
    }
    return cur;
}

static fs::path win32_ci_dst(const fs::path& root, const fs::path& rel) {
    return root / rel;
}

static std::string win32_trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static bool win32_ini_contents(const fs::path& path, const std::string& sec, const std::string& key,
                               const std::string& val, bool only_missing, std::string& contents) {
    contents.clear();
    std::vector<std::string> lines;
    {
        std::ifstream f(path, std::ios::binary);
        std::error_code ec;
        if (!f && (fs::exists(path, ec) || ec)) return false;
        std::string line;
        while (std::getline(f, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            lines.push_back(line);
        }
        if (f.bad() || (f.is_open() && !f.eof())) return false;
    }
    std::string low_sec = to_lower_str(sec), low_key = to_lower_str(key);
    int sec_start = -1, sec_end = (int)lines.size();
    for (int i = 0; i < (int)lines.size(); ++i) {
        std::string s = win32_trim(lines[i]);
        if (!s.empty() && s.front() == '[' && s.find(']') != std::string::npos) {
            std::string name = win32_trim(s.substr(1, s.find(']') - 1));
            if (sec_start >= 0) { sec_end = i; break; }
            if (to_lower_str(name) == low_sec) sec_start = i + 1;
        }
    }
    bool replaced = false;
    if (sec_start < 0) {
        if (!lines.empty() && !lines.back().empty()) lines.push_back("");
        lines.push_back("[" + sec + "]");
        lines.push_back(key + " = " + val);
    } else {
        for (int i = sec_start; i < sec_end; ++i) {
            std::string s = win32_trim(lines[i]);
            if (s.empty() || s[0] == ';' || s[0] == '#') continue;
            size_t eq = s.find('=');
            if (eq == std::string::npos) continue;
            if (to_lower_str(win32_trim(s.substr(0, eq))) == low_key) {
                if (only_missing) return true;
                size_t orig_eq = lines[i].find('=');
                std::string head = lines[i].substr(0, orig_eq);
                if (head.empty() || (head.back() != ' ' && head.back() != '\t')) head += ' ';
                lines[i] = head + "= " + val;
                replaced = true;
                break;
            }
        }
        if (!replaced) {
            int ins = sec_end;
            while (ins > sec_start && win32_trim(lines[ins - 1]).empty()) --ins;
            lines.insert(lines.begin() + ins, key + " = " + val);
        }
    }
    for (const auto& l : lines) contents += l + "\r\n";
    return true;
}

template<class InstallPortrait>
static bool win32_extract_classic_imp_faces(const fs::path& faces_slf, const fs::path& scratch,
                                            InstallPortrait install_portrait) {
    std::ifstream f(faces_slf, std::ios::binary);
    if (!f) return false;
    uint8_t hdr[532] = {};
    f.read((char*)hdr, 532);
    if (!f) return false;
    int32_t num_entries = 0;
    uint16_t ver = 0;
    memcpy(&num_entries, hdr + 512, 4);
    memcpy(&ver, hdr + 522, 2);
    int stride = (ver >= 0x200) ? 280 : 276;
    f.seekg(0, std::ios::end);
    int64_t fsz = (int64_t)f.tellg();
    if (num_entries <= 0 || fsz < 532 + (int64_t)num_entries * stride) return false;
    const int64_t payload_end = fsz - (int64_t)num_entries * stride;
    f.seekg(payload_end);
    struct Rec { fs::path rel; uint32_t off, len; };
    std::vector<Rec> recs;
    std::vector<uint8_t> ent(stride);
    for (int i = 0; i < num_entries; ++i) {
        f.read((char*)ent.data(), stride);
        if (!f) return false;
        std::string name((const char*)ent.data(), strnlen((const char*)ent.data(), 256));
        for (char& c : name) if (c == '\\') c = '/';
        uint32_t off = 0, len = 0;
        uint8_t state = ent[264];
        memcpy(&off, ent.data() + 256, 4);
        memcpy(&len, ent.data() + 260, 4);
        if (state == 0 && ends_with_ci(name, ".sti")) {
            const auto leaf = name.find_last_of('/');
            std::string fn = name.substr(leaf == std::string::npos ? 0 : leaf + 1);
            int id = atoi(fn.c_str());
            if (id >= 200 && id <= 219 && (to_lower_str(fn) == std::to_string(id) + ".sti")) {
                if (name.front() == '/' || name.find(':') != std::string::npos ||
                    name.find_first_of("*?\"<>|") != std::string::npos) return false;
                // Reject Windows-normalized traversal and reserved path components.
                for (size_t start = 0; start < name.size();) {
                    size_t end = name.find('/', start);
                    if (end == std::string::npos) end = name.size();
                    const auto component = name.substr(start, end - start);
                    if (component.empty() || component.back() == '.' || component.back() == ' ' ||
                        std::any_of(component.begin(), component.end(),
                                    [](unsigned char ch) { return ch < 32; })) return false;
                    auto stem = to_lower_str(component.substr(0, component.find('.')));
                    if (stem == "con" || stem == "prn" || stem == "aux" || stem == "nul" ||
                        (stem.size() == 4 && (stem.compare(0, 3, "com") == 0 || stem.compare(0, 3, "lpt") == 0)))
                        return false;
                    start = end + 1;
                }
                constexpr uint32_t max_portrait_size = 16 * 1024 * 1024;
                if (off < sizeof(hdr) || len == 0 || len > max_portrait_size ||
                    static_cast<int64_t>(off) + len > payload_end) return false;
                fs::path rel(name);
                if (rel.has_root_path()) return false;
                recs.push_back({std::move(rel), off, len});
            }
        }
    }
    char buf[64 * 1024];
    for (const auto& r : recs) {
        f.seekg(r.off);
        if (!f) return false;
        std::ofstream wf(scratch, std::ios::binary | std::ios::trunc);
        if (!wf) return false;
        for (uint32_t remaining = r.len; remaining > 0;) {
            const auto count = std::min(remaining, static_cast<uint32_t>(sizeof(buf)));
            if (!f.read(buf, count) || !wf.write(buf, count)) return false;
            remaining -= count;
        }
        wf.close();
        if (!wf || !install_portrait(scratch, r.rel)) return false;
    }
    return !recs.empty();
}

static fs::path win32_search_path(const wchar_t* name) {
    std::wstring found(MAX_PATH, L'\0');
    for (;;) {
        DWORD n = SearchPathW(nullptr, name, nullptr, static_cast<DWORD>(found.size()), found.data(), nullptr);
        if (!n) return {};
        if (n < found.size()) return found.substr(0, n);
        found.resize(static_cast<size_t>(n) + 1);
    }
}

static fs::path win32_find_7z() {
    const fs::path cands[] = {
        "C:\\Program Files\\7-Zip\\7z.exe",
        "C:\\Program Files (x86)\\7-Zip\\7z.exe",
        win32_exe_dir() / "7z.exe"
    };
    for (const auto& c : cands) if (file_exists(c)) return c;
    fs::path found = win32_search_path(L"7z.exe");
    return found.empty() ? win32_search_path(L"7zz.exe") : found;
}

static bool win32_process_ok(const PROCESS_INFORMATION& pi, DWORD timeout_ms = INFINITE) {
    DWORD wait = WaitForSingleObject(pi.hProcess, timeout_ms);
    if (wait == WAIT_TIMEOUT) {
        TerminateProcess(pi.hProcess, 1);
        WaitForSingleObject(pi.hProcess, 5000);
    }
    DWORD code = 1;
    bool ok = wait == WAIT_OBJECT_0 && GetExitCodeProcess(pi.hProcess, &code) && code == 0;
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return ok;
}

static std::wstring win32_quote_arg(const std::wstring& arg) {
    std::wstring quoted = L"\"";
    size_t slashes = 0;
    for (wchar_t ch : arg) {
        if (ch == L'\\') {
            ++slashes;
        } else {
            quoted.append(ch == L'"' ? 2 * slashes + 1 : slashes, L'\\');
            quoted += ch;
            slashes = 0;
        }
    }
    quoted.append(2 * slashes, L'\\');
    return quoted + L'"';
}

static bool win32_start_process(const fs::path& exe, const std::vector<std::wstring>& args,
                                const fs::path& cwd, DWORD flags, PROCESS_INFORMATION& pi) {
    if (exe.empty()) {
        SetLastError(ERROR_FILE_NOT_FOUND);
        return false;
    }
    std::wstring cmd = win32_quote_arg(exe.native());
    for (const auto& arg : args) cmd += L" " + win32_quote_arg(arg);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    return CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, flags,
                          nullptr, cwd.empty() ? nullptr : cwd.c_str(), &si, &pi);
}

static bool win32_run_process(const fs::path& exe, const std::vector<std::wstring>& args,
                              const fs::path& cwd = {}, DWORD timeout_ms = INFINITE) {
    PROCESS_INFORMATION pi{};
    return win32_start_process(exe, args, cwd, CREATE_NO_WINDOW, pi) &&
           win32_process_ok(pi, timeout_ms);
}

static bool win32_install_worker(WizardState* st) {

    std::error_code ec;
    fs::path exe_dir(win32_exe_dir());
    const auto* pkg_env = SETUP_ENV("JA2_PKG_DIR");
    fs::path pkg_dir = pkg_env && *pkg_env ? fs::absolute(fs::path(pkg_env)) : exe_dir.parent_path();
    if (!fs::is_directory(pkg_dir / "installer", ec)) {
        if (fs::is_directory(exe_dir / "installer", ec)) pkg_dir = exe_dir;
    }

    fs::path prefix;
    if (const auto* p = SETUP_ENV("JA2_SETUP_PREFIX"); p && *p) prefix = p;
    else if (const auto* la = SETUP_ENV("LOCALAPPDATA"); la && *la) prefix = fs::path(la) / "JA2-Native-Port";
    else prefix = fs::path(get_home_dir()) / "JA2-Native-Port";
    prefix = fs::absolute(prefix).lexically_normal();
    fs::path game = prefix / "game";
    fs::create_directories(prefix, ec);
    if (ec) {
        st->add_log("ERROR: Failed to create " + prefix.u8string() + ": " + ec.message());
        return false;
    }

    ULARGE_INTEGER avail_bytes{};
    if (GetDiskFreeSpaceExW(prefix.c_str(), &avail_bytes, nullptr, nullptr)) {
        uint64_t free_mib = avail_bytes.QuadPart / (1024ULL * 1024ULL);
        if (free_mib < 1200) {
            st->add_log("ERROR: Need >= 1.2 GB free disk space (" + std::to_string(free_mib) + " MiB free).");
            return false;
        }
    }

    fs::path work_dir;
    std::wstring tmp_path(MAX_PATH, L'\0');
    DWORD tmp_len = GetTempPathW(static_cast<DWORD>(tmp_path.size()), tmp_path.data());
    if (tmp_len >= tmp_path.size()) {
        tmp_path.resize(static_cast<size_t>(tmp_len) + 1);
        tmp_len = GetTempPathW(static_cast<DWORD>(tmp_path.size()), tmp_path.data());
    }
    if (!tmp_len || tmp_len >= tmp_path.size()) {
        st->add_log("ERROR: Could not locate the Windows temporary directory.");
        return false;
    }
    static std::atomic<unsigned> work_seq{0};
    do {
        work_dir = fs::path(tmp_path.substr(0, tmp_len)) /
                   (L"ja2-win64-work-" + std::to_wstring(GetCurrentProcessId()) +
                    L"-" + std::to_wstring(work_seq++));
        if (fs::create_directory(work_dir, ec)) break;
        if (ec) {
            st->add_log("ERROR: Failed to create " + work_dir.u8string() + ": " + ec.message());
            return false;
        }
    } while (true);
    struct WorkDirectory {
        const fs::path& path;
        ~WorkDirectory() {
            std::error_code ignored;
            fs::remove_all(path, ignored);
        }
    } cleanup{work_dir};
    auto fail = [&](const std::string& msg) {
        st->add_log("ERROR: " + msg);
        return false;
    };

    st->progress_pct = 20;
    st->add_log("Locating GOG Classic base files...");
    fs::path gog_src = fs::absolute(st->gog_path);
    if (st->gog_is_exe || is_exe_path(st->gog_path)) {
        fs::path ext_dir = work_dir / "gog-ext";
        fs::create_directories(ext_dir, ec);
        if (ec) return fail("Failed to create GOG extraction directory: " + ec.message());
        fs::path tool = exe_dir / "innoextract.exe";
        if (!file_exists(tool)) tool = win32_search_path(L"innoextract.exe");
        bool ext_ok = false;
        if (!tool.empty()) {
            st->add_log("Extracting GOG installer via innoextract...");
            ext_ok = win32_run_process(tool, {L"--gog", L"--silent", L"--output-dir", ext_dir.native(), gog_src.native()});
        }
        if (!ext_ok) {
            st->add_log("Running GOG installer silently (please wait)...");
            ext_ok = win32_run_process(gog_src, {L"/VERYSILENT", L"/SUPPRESSMSGBOXES", L"/NORESTART",
                                                L"/DIR=" + ext_dir.native()});
        }
        if (!ext_ok) {
            st->add_log("ERROR: Failed to extract GOG .exe. Try pointing to an installed GOG folder.");
            return false;
        }
        gog_src = ext_dir;
    }

    // Wildfire bundles Jagged Alliance 2 Classic/Data inside the install directory
    fs::path wf_classic = win32_ci_lookup(gog_src, "Jagged Alliance 2 Classic");
    if (!wf_classic.empty() && !win32_ci_lookup(wf_classic, "Data").empty()) gog_src = wf_classic;

    fs::path orig_data = win32_ci_lookup(gog_src, "Data");
    if (!dir_exists(orig_data)) {
        st->add_log("ERROR: Could not find Data/ folder inside GOG source.");
        return false;
    }

    const fs::path lock_path = prefix / ".ja2n-install.lock";
    struct InstallLock {
        const fs::path& path;
        HANDLE handle;
        ~InstallLock() {
            if (handle == INVALID_HANDLE_VALUE) return;
            CloseHandle(handle);
            DeleteFileW(path.c_str());
        }
    } lock{lock_path, CreateFileW(lock_path.c_str(), GENERIC_WRITE, 0, nullptr,
                                  OPEN_ALWAYS, FILE_ATTRIBUTE_HIDDEN, nullptr)};
    if (lock.handle == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        st->add_log("ERROR: Could not lock the installation prefix: " + std::to_string(err));
        return false;
    }

    // Optional Arulco Revisited 1.4 Mod
    fs::path ar_base;
    bool have_ar = false;
    if (!st->mod_path.empty()) {
        fs::path mod_src = fs::absolute(st->mod_path);
        fs::path mod_root;
        if (fs::is_directory(mod_src, ec)) {
            mod_root = mod_src;
        } else {
            fs::path mext = work_dir / "mod-ext";
            fs::create_directories(mext, ec);
            if (ec) return fail("Failed to create mod extraction directory: " + ec.message());
            fs::path sevenz = win32_find_7z();
            st->add_log("Unpacking Arulco Revisited archive...");
            st->progress_pct = 40;
            bool ok_m = false;
            if (!sevenz.empty()) {
                ok_m = win32_run_process(sevenz, {L"x", L"-y", L"-o" + mext.native(), mod_src.native()});
            } else {
                ok_m = win32_run_process(win32_search_path(L"tar.exe"), {L"-xf", mod_src.native(), L"-C", mext.native()});
            }
            if (!ok_m) {
                st->add_log("ERROR: Installing .7z mod needs 7-Zip (7z.exe), or use Base Game.");
                return false;
            }
            mod_root = mext;
        }
        // Locate the mod root, allowing one enclosing archive directory.
        ar_base = mod_root;
        if (!dir_exists(win32_ci_lookup(ar_base, "Data-AR"))) {
            for (const auto& sub : fs::directory_iterator(mod_root, ec)) {
                if (sub.is_directory(ec) && dir_exists(win32_ci_lookup(sub.path(), "Data-AR"))) {
                    ar_base = sub.path();
                    break;
                }
            }
        }
        if (!dir_exists(win32_ci_lookup(ar_base, "Data-AR")))
            return fail("The selected mod does not contain a valid Data-AR directory.");
        have_ar = true;
    }

    // Share the campaign launcher's first-byte lock for the entire transaction.
    fs::create_directories(game, ec);
    if (ec) return fail("Failed to create " + game.u8string() + ": " + ec.message());
    auto launch_lock_path = win32_ci_lookup(game, ".ja2n-launch.lock");
    if (launch_lock_path.empty()) launch_lock_path = game / ".ja2n-launch.lock";
    struct LaunchLock {
        HANDLE handle;
        ~LaunchLock() { if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle); }
    } launch_lock{CreateFileW(launch_lock_path.c_str(), GENERIC_READ | GENERIC_WRITE,
                             FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                             FILE_FLAG_OPEN_REPARSE_POINT, nullptr)};
    OVERLAPPED region{};
    BY_HANDLE_FILE_INFORMATION lock_info{};
    if (launch_lock.handle == INVALID_HANDLE_VALUE ||
        !GetFileInformationByHandle(launch_lock.handle, &lock_info) ||
        (lock_info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        !LockFileEx(launch_lock.handle, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY,
                    0, 1, 0, &region))
        return fail("Cannot acquire campaign launch lock");

    // Validate package binaries before modifying game assets.
    const char* langs[] = {"auto", "en", "de", "fr", "pl", "ru"};
    std::string lang = langs[st->lang_idx];
    if (lang == "auto") {
        auto has_archive = [&](const std::string& name) {
            const std::string rel = "Data/" + name;
            return !win32_ci_lookup(orig_data, name).empty() ||
                   (have_ar && !win32_ci_lookup(ar_base, rel).empty()) ||
                   !win32_ci_lookup(game, rel).empty();
        };
        if (has_archive("German.slf")) lang = "de";
        else if (has_archive("Polish.slf")) lang = "pl";
        else if (has_archive("Russian.slf")) lang = "ru";
        else lang = "en";
    }
    fs::path dst_bin = prefix / "bin";
    fs::path src_exe = pkg_dir / "bin" / ("ja2-" + lang + ".exe");
    fs::path src_ub = pkg_dir / "bin" / ("ja2-ub-" + lang + ".exe");
    fs::path src_campaign_gui = pkg_dir / "bin" / "ja2-campaign-gui.exe";
    fs::path src_sdl = pkg_dir / "bin" / "SDL2.dll";
    fs::path dst_exe = dst_bin / src_exe.filename();
    fs::path dst_campaign_gui = dst_bin / src_campaign_gui.filename();
    for (const auto& src : {src_exe, src_ub, src_campaign_gui, src_sdl}) {
        if (!fs::is_regular_file(src, ec)) return fail("Missing Windows binary: " + src.filename().string());
    }
    std::vector<fs::path> executables{src_exe, src_ub, src_campaign_gui};
    const fs::path src_ai = pkg_dir / "bin" / ("ja2-ai-" + lang + ".exe");
    const fs::path src_ub_ai = pkg_dir / "bin" / ("ja2-ub-ai-" + lang + ".exe");
    const fs::path plus_ai = pkg_dir / "installer" / "plus_ai";
    bool have_plus_ai = false;
    for (const auto& src : {src_ai, src_ub_ai, plus_ai}) {
        const auto status = fs::symlink_status(src, ec);
        if (ec == std::errc::no_such_file_or_directory) continue;
        if (ec) return fail("Failed to check " + src.u8string() + ": " + ec.message());
        have_plus_ai |= fs::exists(status);
    }
    if (have_plus_ai) {
        if (!fs::is_directory(fs::symlink_status(plus_ai, ec)))
            return fail("Missing or invalid PlusAI directory: " + plus_ai.u8string());
        for (const auto& src : {src_ai, src_ub_ai, plus_ai / "Ja2_Options.INI", plus_ai / "Skills_Settings.INI"}) {
            if (!fs::is_regular_file(fs::symlink_status(src, ec)))
                return fail("Missing or invalid PlusAI file: " + src.u8string());
        }
        executables.push_back(src_ai);
        executables.push_back(src_ub_ai);
    }
    auto run_wide = [](const fs::path& exe, const wchar_t* args, const wchar_t* cwd, DWORD timeout_ms) {
        std::wstring cmd = L"\"" + exe.wstring() + L"\" " + args;
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};
        return CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE,
                              CREATE_NO_WINDOW, nullptr, cwd, &si, &pi) && win32_process_ok(pi, timeout_ms);
    };
    for (const auto& exe : executables) {
        if (!run_wide(exe, L"--version", prefix.c_str(), 15000)) return fail("Self-test failed: " + exe.filename().string());
    }

    struct FileSwap {
        fs::path dst, tmp, bak;
        bool added = false;
    };
    static std::atomic<unsigned> seq{0};
    struct Transaction {
        WizardState* state;
        std::vector<FileSwap> staged;
        std::vector<fs::path> created_dirs;
        bool committed = false;

        void report(const char* message, const fs::path& path) noexcept {
            try {
                state->add_log(message + path.u8string());
            } catch (...) {
                // Continue restoring other files if logging fails.
            }
        }
        static bool missing(DWORD error) noexcept {
            return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND;
        }
        void remove_file(const fs::path& path, const char* message) noexcept {
            if (!DeleteFileW(path.c_str()) && !missing(GetLastError())) report(message, path);
        }
        ~Transaction() {
            if (committed) return;
            for (auto it = staged.rbegin(); it != staged.rend(); ++it) {
                if (!MoveFileExW(it->bak.c_str(), it->dst.c_str(), MOVEFILE_REPLACE_EXISTING)) {
                    if (!missing(GetLastError())) report("ERROR: Failed to restore ", it->bak);
                    else if (it->added) remove_file(it->dst, "ERROR: Failed to remove ");
                }
                remove_file(it->tmp, "ERROR: Failed to remove ");
            }
            for (auto it = created_dirs.rbegin(); it != created_dirs.rend(); ++it)
                if (!RemoveDirectoryW(it->c_str()) && !missing(GetLastError()))
                    report("ERROR: Failed to remove ", *it);
        }
        void commit() noexcept {
            committed = true;
            for (const auto& entry : staged)
                remove_file(entry.bak, "WARNING: Failed to remove ");
        }
    } transaction{st, {}, {}};
    auto& staged = transaction.staged;
    auto& created_dirs = transaction.created_dirs;
    auto stage = [&](const fs::path& src, const fs::path& dst,
                     const std::string* contents = nullptr) -> std::string {
        if (contents) {
            std::ifstream current(dst, std::ios::binary);
            std::string bytes(contents->size() + 1, '\0');
            current.read(bytes.data(), bytes.size());
            bytes.resize(current.gcount());
            if (current.eof() && bytes == *contents) return {};
        } else if (fs::equivalent(src, dst, ec)) {
            return {};
        }
        std::vector<fs::path> missing_dirs;
        for (auto dir = dst.parent_path(); !fs::exists(dir, ec); dir = dir.parent_path()) {
            if (ec) return "Failed to check " + dir.u8string() + ": " + ec.message();
            if (dir.empty() || dir == dir.parent_path()) return "Invalid destination: " + dst.u8string();
            missing_dirs.push_back(dir);
        }
        for (auto it = missing_dirs.rbegin(); it != missing_dirs.rend(); ++it) {
            created_dirs.push_back(*it);
            if (!fs::create_directory(*it, ec)) created_dirs.pop_back();
            if (ec) return "Failed to create " + it->u8string() + ": " + ec.message();
        }
        for (;;) {
            auto stem = dst.wstring() + L".ja2n-" + std::to_wstring(GetCurrentProcessId()) +
                        L"-" + std::to_wstring(seq++);
            const FileSwap entry{dst, stem + L".tmp", stem + L".bak"};
            if (fs::exists(entry.bak, ec)) continue;
            if (ec) return "Failed to check backup path: " + ec.message();
            DWORD err = ERROR_SUCCESS;
            bool created = false;
            staged.push_back(entry);
            if (contents) {
                HANDLE file = CreateFileW(entry.tmp.c_str(), GENERIC_WRITE, 0, nullptr,
                                          CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (file == INVALID_HANDLE_VALUE) {
                    err = GetLastError();
                } else {
                    created = true;
                    DWORD written = 0;
                    if (!WriteFile(file, contents->data(), static_cast<DWORD>(contents->size()), &written, nullptr))
                        err = GetLastError();
                    else if (written != contents->size())
                        err = ERROR_WRITE_FAULT;
                    if (!CloseHandle(file) && err == ERROR_SUCCESS) err = GetLastError();
                }
            } else if (!CopyFileW(src.c_str(), entry.tmp.c_str(), TRUE)) {
                err = GetLastError();
            }
            if (!created && (err == ERROR_FILE_EXISTS || err == ERROR_ALREADY_EXISTS)) {
                staged.pop_back();
                continue;
            }
            if (err == ERROR_SUCCESS) return {};
            return "Failed to stage " + dst.u8string() + ": " + std::to_string(err);
        }
    };
    size_t applied = 0;
    auto apply_staged = [&]() -> std::string {
        for (; applied < staged.size(); ++applied) {
            auto& entry = staged[applied];
            bool exists = fs::exists(entry.dst, ec);
            if (ec) return "Failed to check " + entry.dst.u8string() + ": " + ec.message();
            bool ok = exists ? ReplaceFileW(entry.dst.c_str(), entry.tmp.c_str(), entry.bak.c_str(), 0, nullptr, nullptr)
                             : MoveFileExW(entry.tmp.c_str(), entry.dst.c_str(), 0);
            if (!ok) {
                DWORD err = GetLastError();
                return "Failed to install " + entry.dst.u8string() + ": " + std::to_string(err);
            }
            entry.added = !exists;
        }
        return {};
    };
    auto binaries = executables;
    binaries.push_back(src_sdl);
    for (const auto& src : binaries) {
        auto error = stage(src, dst_bin / src.filename());
        if (!error.empty()) return fail(error);
    }
    auto nested_path = [](const fs::path& src, const fs::path& dst) {
        std::wstring parent = src.generic_wstring(), child = dst.generic_wstring();
        if (parent.back() != L'/') parent += L'/';
        return child.size() > parent.size() &&
               CompareStringOrdinal(parent.c_str(), static_cast<int>(parent.size()),
                                    child.c_str(), static_cast<int>(parent.size()), TRUE) == CSTR_EQUAL;
    };
    std::vector<std::pair<fs::path, fs::path>> trees{
        {pkg_dir / "installer", prefix / "installer"},
        {pkg_dir / "tools", prefix / "tools"},
    };
    if (have_plus_ai) trees.emplace_back(plus_ai, game / "Data-PlusAI");
    for (const auto& [src, dst] : trees) {
        if (fs::is_symlink(fs::symlink_status(src, ec))) continue;
        if (fs::equivalent(src, dst, ec)) continue;
        fs::path abs_src = fs::absolute(src, ec);
        if (ec) return fail("Failed to resolve " + src.u8string() + ": " + ec.message());
        fs::path abs_dst = fs::absolute(dst, ec);
        if (ec) return fail("Failed to resolve " + dst.u8string() + ": " + ec.message());
        fs::path src_root = fs::weakly_canonical(abs_src, ec);
        if (ec) return fail("Failed to resolve " + src.u8string() + ": " + ec.message());
        fs::path dst_root = fs::weakly_canonical(abs_dst, ec);
        if (ec) return fail("Failed to resolve " + dst.u8string() + ": " + ec.message());
        if (nested_path(src_root, dst_root) ||
            nested_path(abs_src.lexically_normal(), abs_dst.lexically_normal()))
            return fail("Staging destination is inside its source: " + dst.u8string());
        for (fs::recursive_directory_iterator it(src, ec), end; !ec && it != end; it.increment(ec)) {
            const auto& file = it->path();
            const auto status = it->symlink_status(ec);
            if (ec) break;
            if (fs::is_symlink(status) || file.filename() == "__pycache__") {
                it.disable_recursion_pending();
            } else if (file.extension() != ".pyc" && fs::is_regular_file(status)) {
                auto error = stage(file, dst / file.lexically_relative(src));
                if (!error.empty()) return fail(error);
            }
        }
        if (ec) return fail("Failed to scan " + src.u8string() + ": " + ec.message());
    }
    std::ostringstream launcher;
    launcher << "@echo off\r\nsetlocal DisableDelayedExpansion\r\ncd /d \"%~dp0game\" || exit /b 1\r\n"
                "if exist \"%~dp0bin\\ja2-campaign-gui.exe\" goto :selector\r\n"
                "start \"\" \"%~dp0bin\\ja2-" << lang << ".exe\" %*\r\nexit /b\r\n"
                ":selector\r\n"
                "start \"\" \"%~dp0bin\\ja2-campaign-gui.exe\" --game-dir \"%~dp0game\" --bin-dir \"%~dp0bin\" --lang "
             << lang << " %*\r\n";
    const std::string contents = launcher.str();
    auto error = stage({}, prefix / "Play.bat", &contents);
    if (!error.empty()) return fail(error);

    if (auto apply_error = apply_staged(); !apply_error.empty()) return fail(apply_error);
    if (!run_wide(dst_exe, L"--version", prefix.c_str(), 15000))
        return fail("Installed binary self-test failed: " + dst_exe.filename().string());

    auto safe_relative = [](const fs::path& file, const fs::path& root) -> fs::path {
        fs::path rel = file.lexically_relative(root);
        if (rel.empty() || rel == "." || rel.has_root_path() ||
            std::find(rel.begin(), rel.end(), fs::path("..")) != rel.end()) return {};
        return rel;
    };
    st->progress_pct = 55;
    st->add_log("Copying GOG Data/*.slf and base assets...");
    fs::path dst_data = game / "Data";
    int base_cnt = 0;
    for (fs::recursive_directory_iterator it(orig_data, ec), end; !ec && it != end; it.increment(ec)) {
        const auto status = it->symlink_status(ec);
        if (ec) break;
        if (!fs::is_regular_file(status)) continue;
        const auto rel = safe_relative(it->path(), orig_data);
        if (rel.empty()) continue;
        const auto low = to_lower_str(rel.generic_u8string());
        if (ends_with_ci(low, ".exe") || ends_with_ci(low, ".dll") || ends_with_ci(low, ".ico") ||
            low.rfind("goggame", 0) == 0 || low == "thumbs.db" || low == "desktop.ini") continue;
        fs::path out = win32_ci_dst(dst_data, rel);
        auto stage_error = stage(it->path(), out);
        if (!stage_error.empty()) return fail(stage_error);
        ++base_cnt;
    }
    if (ec) return fail("Failed to scan " + orig_data.u8string() + ": " + ec.message());
    if (auto apply_error = apply_staged(); !apply_error.empty()) return fail(apply_error);
    st->add_log("Processed " + std::to_string(base_cnt) + " base file(s) from GOG copy.");

    std::set<std::string> existing_inis;
    const fs::path ja2_ini = win32_ci_dst(game, "Ja2.ini");
    if (fs::is_regular_file(ja2_ini, ec)) existing_inis.insert("ja2.ini");
    if (ec && ec != std::errc::no_such_file_or_directory)
        return fail("Failed to check " + ja2_ini.u8string() + ": " + ec.message());
    ec.clear();
    const fs::path options_ini = win32_ci_dst(game, "Data-1.13/Ja2_Options.INI");
    if (fs::is_regular_file(options_ini, ec)) existing_inis.insert("data-1.13/ja2_options.ini");
    if (ec && ec != std::errc::no_such_file_or_directory)
        return fail("Failed to check " + options_ini.u8string() + ": " + ec.message());
    ec.clear();
    const fs::path profiles = win32_ci_dst(game, "Profiles");
    for (fs::directory_iterator profile(profiles, ec), end;
         !ec && profile != end; profile.increment(ec)) {
        if (!profile->is_directory(ec)) continue;
        for (fs::directory_iterator ini(profile->path(), ec); !ec && ini != end; ini.increment(ec)) {
            if (ends_with_ci(ini->path().extension().u8string(), ".ini") && ini->is_regular_file(ec))
                existing_inis.insert(to_lower_str(ini->path().lexically_relative(game).generic_u8string()));
        }
    }
    if (ec && ec != std::errc::no_such_file_or_directory)
        return fail("Failed to scan " + profiles.u8string() + ": " + ec.message());
    ec.clear();

    if (have_ar) {
        st->add_log("Installing JA2 v1.13 + Arulco Revisited 1.4 mod layers...");
        st->progress_pct = 68;
        for (fs::recursive_directory_iterator it(ar_base, ec), end; !ec && it != end; it.increment(ec)) {
            const auto status = it->symlink_status(ec);
            if (ec) break;
            if (!fs::is_regular_file(status)) continue;
            const auto rel = safe_relative(it->path(), ar_base);
            if (rel.empty()) continue;
            // sci-7609-ar layers and exclusions from manifests/components.json.
            const auto low = to_lower_str(rel.generic_u8string());
            const auto top = low.substr(0, low.find('/'));
            if (top != "data" && top != "data-1.13" && top != "data-ar" &&
                top != "data-ub" && top != "profiles" && top != "ja2.ini" &&
                top != "vfs_config.ar.ini" && top != "german.cp") continue;
            if (ends_with_ci(low, ".exe") || ends_with_ci(low, ".dll") ||
                low.rfind("data-ar/music/", 0) == 0 || low.find("/savedgames/") != std::string::npos)
                continue;
            if (top == "profiles") {
                const auto profile_end = low.find('/', sizeof("profiles/") - 1);
                if (profile_end != std::string::npos &&
                    (low.find("/temp/", profile_end) != std::string::npos ||
                     low.find("/error_report", profile_end) != std::string::npos ||
                     ends_with_ci(low, ".log") || ends_with_ci(low, ".txt"))) continue;
            }
            if (std::any_of(rel.begin(), rel.end(), [](const fs::path& part) {
                    const auto& name = part.native();
                    return name.find(L':') != std::wstring::npos ||
                           name.back() == L'.' || name.back() == L' ';
                })) continue;
            fs::path out = win32_ci_dst(game, rel);
            if (low == "ja2.ini" || low == "data-1.13/ja2_options.ini" ||
                (top == "profiles" && low.find('/', sizeof("profiles/") - 1) != std::string::npos &&
                 ends_with_ci(low, ".ini"))) {
                if (fs::is_regular_file(out, ec)) continue;
                if (ec && ec != std::errc::no_such_file_or_directory)
                    return fail("Failed to check " + out.u8string() + ": " + ec.message());
                ec.clear();
            }
            auto stage_error = stage(it->path(), out);
            if (!stage_error.empty()) return fail(stage_error);
        }
        if (ec) return fail("Failed to scan " + ar_base.u8string() + ": " + ec.message());
    }

    if (auto apply_error = apply_staged(); !apply_error.empty()) return fail(apply_error);

    // Install Classic 200..219 faces + 40 Custom Animated Camo I.M.P. Portraits
    st->progress_pct = 80;
    st->add_log("Installing 40 custom animated I.M.P. portraits (v6.1)...");
    fs::path faces_slf = win32_ci_lookup(game, "Data/Faces.slf");
    fs::path data_imp = win32_ci_dst(game, "Data/IMPFaces");
    if (!faces_slf.empty() && win32_ci_lookup(data_imp, "BigFaces/200.sti").empty()) {
        std::string portrait_error;
        if (!win32_extract_classic_imp_faces(faces_slf, work_dir / "portrait.sti",
                [&](const fs::path& scratch, const fs::path& rel) {
                    const fs::path dst = win32_ci_dst(data_imp, rel.u8string());
                    std::error_code ex_ec;
                    const bool exists = fs::exists(dst, ex_ec);
                    if (ex_ec) {
                        portrait_error = "Failed to check " + dst.u8string() + ": " + ex_ec.message();
                        return false;
                    }
                    if (exists || !win32_ci_lookup(data_imp, rel.u8string()).empty()) return true;
                    portrait_error = stage(scratch, dst);
                    return portrait_error.empty();
                })) {
            return fail(portrait_error.empty() ? "Failed to extract " + faces_slf.u8string()
                                                   : portrait_error);
        }
    }
    fs::path cdir = pkg_dir / "installer" / "custom_imp_faces";
    fs::path src_faces = cdir / "IMPFaces";
    const bool have_custom_faces = fs::exists(src_faces, ec);
    if (ec || (have_custom_faces && !fs::is_directory(src_faces, ec)))
        return fail("Failed to access portrait directory " + src_faces.u8string());
    if (have_custom_faces) {
        std::vector<fs::path> portrait_roots = {dst_data};
        for (const auto* rel : {"Data-1.13", "Profiles/UserProfile_JA2AR"}) {
            auto root = game / rel;
            if (fs::is_directory(root, ec)) portrait_roots.push_back(root);
            else if (ec && ec != std::errc::no_such_file_or_directory)
                return fail("Failed to check " + root.u8string() + ": " + ec.message());
        }
        for (const auto& root : portrait_roots) {
            for (fs::recursive_directory_iterator it(src_faces, ec), end; !ec && it != end; it.increment(ec)) {
                const auto status = it->symlink_status(ec);
                if (ec) break;
                if (!fs::is_regular_file(status)) continue;
                auto stage_error = stage(it->path(), root / "IMPFaces" / it->path().lexically_relative(src_faces));
                if (!stage_error.empty()) return fail(stage_error);
            }
            if (ec) return fail("Failed to scan " + src_faces.u8string() + ": " + ec.message());
        }
        if (auto apply_error = apply_staged(); !apply_error.empty()) return fail(apply_error);
        // Merge IMPPortraits_base.xml + IMPPortraits_snippet.xml
        std::string combined;
        for (const auto* name : {"IMPPortraits_base.xml", "IMPPortraits_snippet.xml"}) {
            const auto p = cdir / name;
            std::ifstream f(p, std::ios::binary);
            std::ostringstream ss;
            if (!f || !(ss << f.rdbuf()) || f.bad()) return fail("Failed to read " + p.u8string());
            combined += ss.str() + "\n";
        }
        std::string merged = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<IMPPORTRAITSLIST>\n";
        std::set<int> seen_pids;
        size_t pos = 0;
        while ((pos = combined.find("<IMP>", pos)) != std::string::npos) {
            size_t end = combined.find("</IMP>", pos);
            if (end == std::string::npos) break;
            std::string blk = combined.substr(pos, end + 6 - pos);
            pos = end + 6;
            size_t ps = blk.find("<PortraitId>");
            if (ps == std::string::npos) continue;
            int pid = atoi(blk.c_str() + ps + 12);
            if (pid <= 0 || seen_pids.count(pid)) continue;
            std::string rel_bf = "IMPFaces/BigFaces/" + std::to_string(pid) + ".sti";
            bool has_big = !win32_ci_lookup(game / "Data", rel_bf).empty() ||
                           !win32_ci_lookup(game / "Data-1.13", rel_bf).empty() ||
                           !win32_ci_lookup(game / "Profiles/UserProfile_JA2AR", rel_bf).empty();
            if (has_big) {
                seen_pids.insert(pid);
                merged += "\t" + blk + "\n";
            }
        }
        merged += "</IMPPORTRAITSLIST>\n";
        for (const auto& root : portrait_roots) {
            auto stage_error = stage({}, root / "TableData/IMPPortraits.xml", &merged);
            if (!stage_error.empty()) return fail(stage_error);
        }
    }

    // Apply Classic-First INI preset + [Native] options
    st->progress_pct = 90;
    st->add_log("Applying Classic-First preset & Native SDL2 configuration...");
    auto set_ini = [&](const fs::path& path, const std::string& section,
                       const std::string& key, const std::string& value,
                       bool only_missing) -> std::string {
        std::string updated;
        if (!win32_ini_contents(path, section, key, value, only_missing, updated))
            return "Failed to read " + path.u8string();
        if (updated.empty()) return {};
        auto stage_error = stage({}, path, &updated);
        if (!stage_error.empty()) return stage_error;
        return apply_staged();
    };
    fs::path preset_file = pkg_dir / "installer" / "preset" / "default.ini-patch";
    if (fs::is_regular_file(preset_file, ec)) {
        std::ifstream pf(preset_file);
        if (!pf) return fail("Failed to open " + preset_file.u8string());
        std::string line;
        while (std::getline(pf, line)) {
            std::string s = win32_trim(line);
            if (s.empty() || s[0] == '#') continue;
            size_t b1 = s.find('['), b2 = s.find(']');
            size_t eq = (b2 != std::string::npos) ? s.find('=', b2) : std::string::npos;
            if (b1 == std::string::npos || b2 == std::string::npos || eq == std::string::npos) continue;
            std::string rel = win32_trim(s.substr(0, b1));
            std::string sec = win32_trim(s.substr(b1 + 1, b2 - b1 - 1));
            std::string key = win32_trim(s.substr(b2 + 1, eq - b2 - 1));
            std::string val = win32_trim(s.substr(eq + 1));
            if (!have_ar && (to_lower_str(rel) != "ja2.ini" || to_lower_str(key) == "vfs_config_ini")) continue;
            auto ini_error = set_ini(win32_ci_dst(game, rel), sec, key, val,
                                     existing_inis.count(to_lower_str(fs::path(rel).generic_u8string())) != 0);
            if (!ini_error.empty()) return fail(ini_error);
        }
        if (pf.bad() || !pf.eof()) return fail("Failed to read " + preset_file.u8string());
    } else if (ec && ec != std::errc::no_such_file_or_directory) {
        return fail("Failed to check " + preset_file.u8string() + ": " + ec.message());
    }
    const std::pair<const char*, const char*> native_options[] = {
        {"input", "pad,touch,mouse,keyboard"}, {"adult_content", st->opt_adult ? "1" : "0"},
        {"coop", st->opt_coop ? "1" : "0"}, {"scale", "fit"}, {"filter", "linear"},
    };
    for (const auto& [key, value] : native_options) {
        const bool only_missing = existing_inis.count("ja2.ini") &&
                                  (std::strcmp(key, "scale") == 0 || std::strcmp(key, "filter") == 0);
        auto ini_error = set_ini(ja2_ini, "Native", key, value, only_missing);
        if (!ini_error.empty()) return fail(ini_error);
    }

    if (auto apply_error = apply_staged(); !apply_error.empty()) return fail(apply_error);
    transaction.commit();

    if (st->opt_shortcuts) {
        wchar_t system_dir[MAX_PATH], folder[MAX_PATH];
        UINT len = GetSystemDirectoryW(system_dir, MAX_PATH);
        std::wstring args = L"--game-dir \"" + game.wstring() + L"\" --bin-dir \"" +
                            dst_bin.wstring() + L"\" --lang " + std::wstring(lang.begin(), lang.end());
        auto shortcut = [&](const fs::path& dir) {
            if (!len || len >= MAX_PATH) return false;
            fs::path lnk = dir / L"Jagged Alliance 2 Native Port.lnk";
            struct EnvGuard {
                const wchar_t* name;
                std::wstring value;
                bool present;
                explicit EnvGuard(const wchar_t* key) : name(key) {
                    SetLastError(ERROR_SUCCESS);
                    DWORD size = GetEnvironmentVariableW(name, nullptr, 0);
                    present = size || GetLastError() != ERROR_ENVVAR_NOT_FOUND;
                    if (size) {
                        value.resize(size);
                        value.resize(GetEnvironmentVariableW(name, value.data(), size));
                    }
                }
                ~EnvGuard() { SetEnvironmentVariableW(name, present ? value.c_str() : nullptr); }
            };
            EnvGuard link(L"JA2N_LNK"), target(L"JA2N_TGT"), arguments(L"JA2N_ARGS"), working_dir(L"JA2N_WD");
            return SetEnvironmentVariableW(L"JA2N_LNK", lnk.c_str()) &&
                      SetEnvironmentVariableW(L"JA2N_TGT", dst_campaign_gui.c_str()) &&
                      SetEnvironmentVariableW(L"JA2N_ARGS", args.c_str()) &&
                      SetEnvironmentVariableW(L"JA2N_WD", game.c_str()) &&
                      run_wide(fs::path(system_dir) / L"WindowsPowerShell\\v1.0\\powershell.exe",
                               L"-NoProfile -NonInteractive -Command \"$ErrorActionPreference='Stop';"
                               L"$s=(New-Object -ComObject WScript.Shell).CreateShortcut($env:JA2N_LNK);"
                               L"$s.TargetPath=$env:JA2N_TGT;$s.Arguments=$env:JA2N_ARGS;"
                               L"$s.WorkingDirectory=$env:JA2N_WD;$s.Save()\"", nullptr, 15000);
        };
        fs::path desk = SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_DESKTOPDIRECTORY, nullptr, SHGFP_TYPE_CURRENT, folder))
                        ? fs::path(folder) : fs::path(get_home_dir()) / "Desktop";
        if (!shortcut(desk)) {
            st->add_log("WARNING: Could not create Desktop shortcut.");
            auto play = (prefix / "Play.bat").make_preferred().u8string();
            auto game_dir = fs::path(game).make_preferred().u8string();
            for (auto* path : {&play, &game_dir})
                for (size_t pos = 0; (pos = path->find('%', pos)) != std::string::npos; pos += 2)
                    path->insert(pos, 1, '%');
            std::ofstream df(desk / "Play Jagged Alliance 2.bat", std::ios::binary | std::ios::trunc);
            df << "@echo off\r\nchcp 65001 >nul\r\nsetlocal DisableDelayedExpansion\r\n"
                  "cd /d \"" << game_dir << "\" || exit /b 1\r\n\"" << play << "\" %*\r\n";
            df.close();
            if (!df.good()) st->add_log("WARNING: Could not write Desktop batch launcher.");
        }
        if (FAILED(SHGetFolderPathW(nullptr, CSIDL_PROGRAMS, nullptr, SHGFP_TYPE_CURRENT, folder)) || !shortcut(folder))
            st->add_log("WARNING: Could not create Start Menu shortcut.");
    }

    if (!work_dir.empty()) fs::remove_all(work_dir, ec);
    st->installed_prefix = prefix;
    st->installed_language.assign(lang.begin(), lang.end());
    st->progress_pct = 100;
    st->add_log("Installation completed successfully (" + lang + ")!");
    return true;
}
#endif

static std::string shell_quote(const std::string& s) {
    std::string out = "'";
    for (char c : s) {
        if (c == '\'') out += "'\\''";
        else out += c;
    }
    out += "'";
    return out;
}

static bool install_game(WizardState* st) {
#ifdef _WIN32
    return win32_install_worker(st);
#else

#ifdef __APPLE__
    // Ensure Finder-launched .app finds Homebrew tools (python3, innoextract, 7z)
    const char* cur_path = getenv("PATH");
    std::string new_path = "/opt/homebrew/bin:/usr/local/bin:" + std::string(cur_path ? cur_path : "/usr/bin:/bin");
    setenv("PATH", new_path.c_str(), 1);
    std::string os_tag = "macos-arm64";
#else
    std::string arch = run_cmd_capture("uname -m");
    if (arch == "arm64") arch = "aarch64";
    else if (arch == "amd64") arch = "x86_64";
    if (arch != "aarch64" && arch != "x86_64") arch = "x86_64";
    std::string os_tag = "linux-" + arch;
#endif

    const char* embedded_pkg = getenv("JA2_PKG_DIR");
    std::string pkg_dir;
    std::string temp_template;
    struct TempDirectory {
        const char* path = nullptr;
        ~TempDirectory() {
            if (path) {
                std::error_code ec;
                fs::remove_all(path, ec);
            }
        }
    } temp_dir;

    if (embedded_pkg && dir_exists(embedded_pkg) && file_exists(std::string(embedded_pkg) + "/install")) {
        pkg_dir = embedded_pkg;
    }
#ifdef __APPLE__
    if (pkg_dir.empty()) {
        char exe_buf[PATH_MAX] = {};
        uint32_t sz = sizeof(exe_buf);
        if (_NSGetExecutablePath(exe_buf, &sz) == 0) {
            fs::path exe_p = fs::weakly_canonical(fs::path(exe_buf));
            fs::path cand1 = exe_p.parent_path().parent_path() / "Resources";
            fs::path cand2 = exe_p.parent_path().parent_path();
            if (file_exists((cand1 / "install").string())) pkg_dir = cand1.string();
            else if (file_exists((cand2 / "install").string())) pkg_dir = cand2.string();
        }
    }
#endif

    if (!pkg_dir.empty()) {
        st->add_log("Using embedded native 64-bit package (" + os_tag + ")...");
        st->progress_pct = 55;
    } else {
        std::error_code ec;
        fs::path temp_root = fs::temp_directory_path(ec);
        if (ec) {
            st->add_log("ERROR: Could not find the temporary directory: " + ec.message());
            return false;
        }
        struct statvfs vfs_tmp {};
        if (statvfs(temp_root.c_str(), &vfs_tmp) == 0) {
            uint64_t free_mib = (static_cast<uint64_t>(vfs_tmp.f_bavail) * vfs_tmp.f_frsize) / (1024ULL * 1024ULL);
            if (free_mib < 256) {
                st->add_log("ERROR: Less than 256 MiB free in temporary directory (" + std::to_string(free_mib) + " MiB).");
                return false;
            }
        }
        temp_template = (temp_root / "ja2-online-setup-XXXXXX").string();
        temp_dir.path = mkdtemp(temp_template.data());
        if (!temp_dir.path) {
            st->add_log(std::string("ERROR: Could not create temporary directory: ") + strerror(errno));
            return false;
        }
        const std::string& temp_work_dir = temp_template;
        std::string tar_file = temp_work_dir + "/ja2-port.tar.gz";
        std::string url = "https://goodoldgames.dev/media/ja2-native-port-" JA2N_VERSION "-" + os_tag + ".tar.gz";

        st->add_log("Downloading release package from goodoldgames.dev...");
        st->progress_pct = 25;

        std::string dl_cmd = "curl -fL -sS -o " + shell_quote(tar_file) + " " + shell_quote(url) + " 2>&1 || wget -q -O " + shell_quote(tar_file) + " " + shell_quote(url) + " 2>&1";
        int rc = system(dl_cmd.c_str());
        if (rc != 0 || !file_exists(tar_file)) {
            st->add_log("ERROR: Download failed. Check internet connection.");
            return false;
        }

        st->progress_pct = 55;
        st->add_log("Download complete. Extracting native 64-bit engine...");

        std::string untar_cmd = "tar xzf " + shell_quote(tar_file) + " -C " + shell_quote(temp_work_dir) + " 2>&1";
        if (system(untar_cmd.c_str()) != 0) {
            st->add_log("ERROR: Failed to unpack archive.");
            return false;
        }
        pkg_dir = temp_work_dir + "/ja2-native-port-" JA2N_VERSION "-" + os_tag;
    }

    const char* home_chk = getenv("HOME");
    if (home_chk) {
        struct statvfs vfs_home {};
        if (statvfs(home_chk, &vfs_home) == 0) {
            uint64_t free_mib = (static_cast<uint64_t>(vfs_home.f_bavail) * vfs_home.f_frsize) / (1024ULL * 1024ULL);
            if (free_mib < 1200) {
                st->add_log("ERROR: Need >= 1.2 GB free disk space in HOME (" + std::to_string(free_mib) + " MiB free).");
                return false;
            }
        }
    }

    st->progress_pct = 70;
    st->add_log("Verifying GOG game files & configuring engine...");

    const char* langs[] = {"auto", "en", "de", "fr", "pl", "ru"};
    std::string lang = langs[st->lang_idx];

    std::ostringstream cmd;
    cmd << shell_quote(pkg_dir + "/install") << " --yes --force ";
#ifndef __APPLE__
    const char* configured_prefix = getenv("JA2_SETUP_PREFIX");
    const char* xdg_data = getenv("XDG_DATA_HOME");
    std::string prefix_arg;
    if (configured_prefix && *configured_prefix) prefix_arg = configured_prefix;
    else if (xdg_data && *xdg_data) prefix_arg = (fs::path(xdg_data) / "ja2-native-port").string();
    else prefix_arg = "~/.local/share/ja2-native-port";

    // Match the CLI installer's expanduser and abspath handling.
    if (prefix_arg.front() == '~') {
        const auto slash = prefix_arg.find('/');
        const auto user = prefix_arg.substr(1, slash == std::string::npos ? slash : slash - 1);
        const char* home = user.empty() ? getenv("HOME") : nullptr;
        if (!home) {
            const auto* account = user.empty() ? getpwuid(getuid()) : getpwnam(user.c_str());
            if (account) home = account->pw_dir;
        }
        if (home) {
            auto base = std::string(home);
            base.erase(base.find_last_not_of('/') + 1);
            prefix_arg = base + (slash == std::string::npos ? "/" : prefix_arg.substr(slash));
        }
    }
    const auto prefix = fs::absolute(fs::path(prefix_arg)).lexically_normal();
    cmd << "--prefix " << shell_quote(prefix.string()) << " ";
#else
    if (const char* pfx = getenv("JA2_SETUP_PREFIX")) {
        cmd << "--prefix " << shell_quote(pfx) << " ";
    }
#endif
    if (st->gog_is_exe || is_exe_path(st->gog_path)) {
        cmd << "--gog-installer " << shell_quote(st->gog_path.string()) << " ";
    } else {
        cmd << "--original " << shell_quote(st->gog_path.string()) << " ";
    }
    if (!st->mod_path.empty() && (file_exists(st->mod_path) || dir_exists(st->mod_path))) {
        cmd << "--mod " << shell_quote("sci-7609-ar=" + st->mod_path.string()) << " ";
    } else {
        cmd << "--no-mods ";
    }
    cmd << "--lang " << lang << " ";
    cmd << "--input pad,touch,mouse,keyboard ";
    cmd << "--adult-content " << (st->opt_adult ? "on " : "off ");
    cmd << "--coop " << (st->opt_coop ? "on " : "off ");
    if (!st->opt_shortcuts) cmd << "--no-launcher ";
    cmd << "2>&1";

    FILE* fp = popen(cmd.str().c_str(), "r");
    if (!fp) {
        st->add_log("ERROR: Could not launch installer/ja2n-install.");
        return false;
    }
    char line[512];
    int step_bump = 72;
    while (fgets(line, sizeof(line), fp)) {
        std::string s(line);
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        if (!s.empty()) {
            if (s.size() > 62) s = s.substr(0, 62) + "...";
            st->add_log(s);
            if (step_bump < 95) { step_bump += 3; st->progress_pct = step_bump; }
        }
    }
    int exit_code = pclose(fp);

    if (exit_code == 0) {
#ifndef __APPLE__
        // The install record also captures auto-detection and forced installs.
        std::ifstream record(prefix / ".ja2n-install.json");
        std::string record_line;
        std::string installed_lang;
        while (std::getline(record, record_line) && installed_lang.empty()) {
            for (const char* candidate : {"en", "de", "fr", "pl", "ru"}) {
                if (record_line == std::string("  \"lang\": \"") + candidate + "\",") {
                    installed_lang = candidate;
                    break;
                }
            }
        }
        if (installed_lang.empty()) {
            st->add_log("ERROR: Could not read the installed language from .ja2n-install.json.");
            return false;
        }
        st->installed_game_dir = prefix / "game";
        st->installed_bin_dir = prefix / "bin";
        st->installed_language = std::move(installed_lang);

        if (st->opt_shortcuts) {
            const char* home_c = getenv("HOME");
            if (home_c) {
                std::string app_desktop = std::string(home_c) + "/.local/share/applications/ja2-native-port.desktop";
                std::string user_desktop_dir = std::string(home_c) + "/Desktop";
                if (!dir_exists(user_desktop_dir)) {
                    std::string xdg_desk = run_cmd_capture("xdg-user-dir DESKTOP 2>/dev/null");
                    if (!xdg_desk.empty() && xdg_desk != home_c && dir_exists(xdg_desk)) {
                        user_desktop_dir = xdg_desk;
                    }
                }
                if (file_exists(app_desktop) && dir_exists(user_desktop_dir)) {
                    std::string dst_desktop = user_desktop_dir + "/ja2-native-port.desktop";
                    std::string cp_cmd = "cp -f " + shell_quote(app_desktop) + " " + shell_quote(dst_desktop) +
                                         " && chmod +x " + shell_quote(dst_desktop) +
                                         " && (command -v gio >/dev/null 2>&1 && gio set " + shell_quote(dst_desktop) + " metadata::trusted true 2>/dev/null || true)";
                    if (system(cp_cmd.c_str()) != 0) {}
                }
            }
        }
#endif
        st->progress_pct = 100;
        st->add_log("Installation completed successfully!");
        return true;
    }
    st->add_log("ERROR: Installer exited with code " + std::to_string(exit_code));
    return false;
#endif
}

static void run_install_worker(WizardState* st) {
    InstallResult result = InstallResult::Failed;
    st->progress_pct = 10;
    try {
        if (install_game(st)) result = InstallResult::Succeeded;
    } catch (const std::exception& e) {
        st->add_log(std::string("ERROR: Installation failed: ") + e.what());
    }
    st->install_result = result;
}

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    WizardState state;
    state.auto_detect_files();

    const char* shot_path = getenv("JA2_SETUP_SCREENSHOT");
    const char* shot_step_env = getenv("JA2_SETUP_STEP");
    if (shot_step_env) {
        state.step = atoi(shot_step_env);
        if (state.gog_path.empty()) {
            state.gog_path = "~/Downloads/setup_jagged_alliance_2_classic_6.08dlc_(67213).exe";
            state.gog_is_exe = true;
        }
    }
    if (getenv("JA2_SETUP_AUTORUN")) {
        run_install_worker(&state);
        return state.install_result == InstallResult::Succeeded ? 0 : 1;
    }

#ifdef SDL_MAIN_HANDLED
    SDL_SetMainReady();
#endif
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow(
        "Jagged Alliance 2: Arulco Revisited — Setup Wizard (v" JA2N_VERSION ")",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIN_W, WIN_H, SDL_WINDOW_SHOWN
    );
    if (!win) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* ren = shot_path
        ? SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE)
        : SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);

    bool running = true;
    int mx = 0, my = 0;
    int frame_count = 0;

    while (running) {
        InstallResult result = state.install_result.load();
        if (state.install_running && result != InstallResult::Running) {
            state.install_thread.join();
            state.install_running = false;
            if (result == InstallResult::Succeeded) state.step = 4;
        }

        SDL_Event ev;
        bool clicked = false;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT ||
                (ev.type == SDL_WINDOWEVENT && ev.window.event == SDL_WINDOWEVENT_CLOSE)) {
                if (!state.install_running) running = false;
            }
            else if (ev.type == SDL_MOUSEMOTION) { mx = ev.motion.x; my = ev.motion.y; }
            else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                mx = ev.button.x; my = ev.button.y; clicked = true;
            } else if (ev.type == SDL_MOUSEWHEEL && state.browser.active) {
                if (ev.wheel.y > 0 && state.browser.scroll > 0) state.browser.scroll--;
                else if (ev.wheel.y < 0 && state.browser.scroll + 10 < (int)state.browser.entries.size()) state.browser.scroll++;
            } else if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE && !state.install_running) {
                if (state.browser.active) state.browser.active = false;
                else running = false;
            }
        }
        if (!running) break;

        fill_rect(ren, 0, 0, WIN_W, WIN_H, 22, 21, 31);

        // Left Sidebar Banner (Classic Windows Setup Wizard Style)
        fill_rect(ren, 0, 0, 210, WIN_H - 58, 34, 28, 44);
        fill_rect(ren, 0, 0, 6, WIN_H - 58, 138, 78, 36);
        draw_rect(ren, 0, 0, 210, WIN_H - 58, 62, 54, 76);

        draw_text(ren, 20, 26, "GOOD OLD GAMES DEV", 1, 195, 130, 75);
        draw_text(ren, 20, 48, "JAGGED", 2, 245, 245, 250);
        draw_text(ren, 20, 70, "ALLIANCE 2", 2, 245, 245, 250);
        draw_text(ren, 20, 96, "Native 64-Bit Port", 1, 165, 165, 182);
        draw_text(ren, 20, 112, "Version " JA2N_VERSION, 1, 75, 175, 135);

        const char* step_names[5] = {
            "1. Welcome",
            "2. GOG Game Files",
            "3. Setup Options",
            "4. Installing",
            "5. Complete"
        };
        for (int i = 0; i < 5; ++i) {
            int sy = 165 + i * 34;
            bool cur = (state.step == i);
            bool done = (state.step > i);
            if (cur) fill_rect(ren, 14, sy - 6, 182, 24, 138, 78, 36);
            draw_text(ren, 24, sy + 2, step_names[i], 1,
                cur ? 255 : (done ? 95 : 135),
                cur ? 255 : (done ? 195 : 135),
                cur ? 255 : (done ? 155 : 150));
        }

#ifdef _WIN32
        draw_text(ren, 20, WIN_H - 96, "Windows x86_64", 1, 120, 120, 138);
#elif defined(__APPLE__)
        draw_text(ren, 20, WIN_H - 96, "macOS Apple Silicon", 1, 120, 120, 138);
#else
        draw_text(ren, 20, WIN_H - 96, "Linux x86_64 & ARM64", 1, 120, 120, 138);
#endif
        draw_text(ren, 20, WIN_H - 80, "goodoldgames.dev", 1, 155, 110, 72);

        // Top Header Bar
        fill_rect(ren, 210, 0, WIN_W - 210, 68, 28, 27, 40);
        draw_rect(ren, 210, 0, WIN_W - 210, 68, 56, 54, 72);

        // Bottom Action Bar
        fill_rect(ren, 0, WIN_H - 58, WIN_W, 58, 28, 27, 40);
        draw_rect(ren, 0, WIN_H - 58, WIN_W, 58, 62, 58, 78);

        const bool install_failed = state.step == 3 && result == InstallResult::Failed;
        const char* next_label = state.step == 2 ? "Install" : state.step == 4 ? "Finish" :
                                 install_failed ? "Retry" : "Next >";
        Button btn_back = {WIN_W - 330, WIN_H - 43, 96, 30, "< Back", false,
                           !state.browser.active && ((state.step > 0 && state.step < 3) || install_failed)};
        Button btn_next = {WIN_W - 224, WIN_H - 43, 102, 30, next_label, true, !state.browser.active};
        Button btn_cancel = {WIN_W - 112, WIN_H - 43, 94, 30, "Cancel", false, !state.browser.active && !state.install_running && state.step < 4};

        if (state.step == 1 && state.gog_path.empty()) btn_next.enabled = false;
        if (state.step == 3 && !install_failed) btn_next.enabled = false;

        int cx = 234;
        if (state.browser.active) {
            draw_text(ren, cx, 18, state.browser.pick_dir ? "SELECT GAME FOLDER" : "SELECT FILE", 1, 245, 245, 250);
            std::string cdir = state.browser.cur_dir.u8string();
            if (cdir.size() > 64) cdir = "..." + cdir.substr(cdir.size() - 61);
            draw_text(ren, cx, 38, cdir, 1, 165, 165, 182);

            fill_rect(ren, cx, 82, 596, 310, 16, 15, 24);
            draw_rect(ren, cx, 82, 596, 310, 95, 90, 120);

            int max_vis = 11;
            for (int i = 0; i < max_vis; ++i) {
                int idx = state.browser.scroll + i;
                if (idx >= (int)state.browser.entries.size()) break;
                int ry = 88 + i * 27;
                bool hov = hit_box(mx, my, cx + 4, ry, 588, 25);
                if (hov) fill_rect(ren, cx + 4, ry, 588, 25, 50, 48, 70);
                std::string prefix = state.browser.entries[idx].second ? "[DIR]  " : "[FILE] ";
                std::string label = prefix + state.browser.entries[idx].first.u8string();
                if (label.size() > 62) label = label.substr(0, 62) + "...";
                draw_text(ren, cx + 12, ry + 8, label, 1,
                    state.browser.entries[idx].second ? 225 : 145,
                    state.browser.entries[idx].second ? 175 : 225,
                    state.browser.entries[idx].second ? 110 : 185);

                if (clicked && hov) {
                    const fs::path ename = state.browser.entries[idx].first;
#ifdef _WIN32
                    if (state.browser.cur_dir == "DRIVES:") {
                        state.browser.cur_dir = ename;
                        state.browser.refresh();
                    } else if (idx == 0) {
                        fs::path p(state.browser.cur_dir);
                        if (!p.has_parent_path() || p.parent_path() == p) state.browser.cur_dir = "DRIVES:";
                        else state.browser.cur_dir = p.parent_path();
                        state.browser.refresh();
                    } else if (state.browser.entries[idx].second) {
                        state.browser.cur_dir /= ename;
                        state.browser.refresh();
                    } else {
                        fs::path full = state.browser.cur_dir / ename;
                        if (state.browser.target_field == 0) { state.gog_path = full; state.gog_is_exe = is_exe_path(full); }
                        else state.mod_path = full;
                        state.browser.active = false;
                    }
#else
                    if (idx == 0) {
                        state.browser.cur_dir = state.browser.cur_dir.parent_path();
                        state.browser.refresh();
                    } else if (state.browser.entries[idx].second) {
                        state.browser.cur_dir /= ename;
                        state.browser.refresh();
                    } else {
                        fs::path full = state.browser.cur_dir / ename;
                        if (state.browser.target_field == 0) { state.gog_path = full; state.gog_is_exe = is_exe_path(full); }
                        else state.mod_path = full;
                        state.browser.active = false;
                    }
#endif
                    clicked = false;
                }
            }

            Button b_up = {cx, 402, 120, 28, "Scroll Up", false, state.browser.scroll > 0};
            Button b_dn = {cx + 128, 402, 120, 28, "Scroll Down", false, state.browser.scroll + 11 < (int)state.browser.entries.size()};
            Button b_use_dir = {cx + 256, 402, 166, 28, "Use This Folder", true, state.browser.pick_dir};
            Button b_close = {cx + 430, 402, 110, 28, "Back", false, true};
            draw_button(ren, b_up, mx, my);
            draw_button(ren, b_dn, mx, my);
            if (state.browser.pick_dir) draw_button(ren, b_use_dir, mx, my);
            draw_button(ren, b_close, mx, my);

            if (clicked) {
                if (b_up.enabled && hit_box(mx, my, b_up.x, b_up.y, b_up.w, b_up.h)) state.browser.scroll--;
                else if (b_dn.enabled && hit_box(mx, my, b_dn.x, b_dn.y, b_dn.w, b_dn.h)) state.browser.scroll++;
                else if (b_use_dir.enabled && hit_box(mx, my, b_use_dir.x, b_use_dir.y, b_use_dir.w, b_use_dir.h)) {
                    if (state.browser.target_field == 0) { state.gog_path = state.browser.cur_dir; state.gog_is_exe = false; }
                    else state.mod_path = state.browser.cur_dir;
                    state.browser.active = false;
                } else if (hit_box(mx, my, b_close.x, b_close.y, b_close.w, b_close.h)) {
                    state.browser.active = false;
                }
                clicked = false;
            }
        } else if (state.step == 0) {
            draw_text(ren, cx, 18, "WELCOME TO THE JAGGED ALLIANCE 2 SETUP WIZARD", 1, 245, 245, 250);
#ifdef _WIN32
            draw_text(ren, cx, 38, "Graphical Setup Wizard for Windows 64-Bit (x86_64)", 1, 165, 165, 182);
#elif defined(__APPLE__)
            draw_text(ren, cx, 38, "Graphical Setup Wizard for macOS Apple Silicon (arm64)", 1, 165, 165, 182);
#else
            draw_text(ren, cx, 38, "Graphical Setup Wizard for Linux Desktop, Handhelds & ARM64", 1, 165, 165, 182);
#endif

            draw_text(ren, cx, 94, "This wizard will install the completed native 64-bit port of", 1, 225, 225, 235);
            draw_text(ren, cx, 112, "Jagged Alliance 2: Arulco Revisited (v" JA2N_VERSION ") on your system.", 1, 225, 225, 235);

            fill_rect(ren, cx, 144, 596, 152, 30, 29, 44);
            draw_rect(ren, cx, 144, 596, 152, 115, 72, 42);
            draw_text(ren, cx + 16, 160, "WHAT THIS INSTALLER DOES AUTOMATICALLY:", 1, 220, 150, 90);
#ifdef _WIN32
            draw_text(ren, cx + 16, 184, "* Installs the native 64-bit Windows x86_64 SDL2 engine", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 204, "* Finds your GOG Classic installer (.exe) or game folder", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 224, "* Configures Classic 1999 CTH & 1-6 Player Gamepad Co-op", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 244, "* Creates Desktop & Start Menu launch shortcuts", 1, 215, 215, 228);
#elif defined(__APPLE__)
            draw_text(ren, cx + 16, 184, "* Installs the native Apple Silicon (macOS arm64) engine", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 204, "* Finds your GOG Classic installer (.exe) or game folder", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 224, "* Configures Classic 1999 CTH & 1-6 Player Gamepad Co-op", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 244, "* Creates ~/Applications/Jagged Alliance 2 Native Port.app", 1, 215, 215, 228);
#else
            draw_text(ren, cx + 16, 184, "* Installs the native 64-bit Linux x86_64 or ARM64 engine", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 204, "* Finds your GOG Classic installer (.exe) or game folder", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 224, "* Configures Classic 1999 CTH & 1-6 Player Gamepad Co-op", 1, 215, 215, 228);
            draw_text(ren, cx + 16, 244, "* Creates your Desktop & Application Menu launcher icon", 1, 215, 215, 228);
#endif
            draw_text(ren, cx + 16, 268, "* 100% Graphical Wizard - no terminal commands needed!", 1, 95, 200, 155);

            draw_text(ren, cx, 326, "Requirement: Your own legal copy of Jagged Alliance 2 from GOG", 1, 175, 175, 190);
            draw_text(ren, cx, 344, "(Jagged Alliance 2: Wildfire includes the required Classic DLC).", 1, 175, 175, 190);
            draw_text(ren, cx, 392, "Click 'Next >' to choose your GOG game files.", 1, 240, 240, 248);
        } else if (state.step == 1) {
            draw_text(ren, cx, 18, "SELECT YOUR GOG GAME FILES", 1, 245, 245, 250);
            draw_text(ren, cx, 38, "Choose your downloaded GOG Classic .exe installer or game folder", 1, 165, 165, 182);

            draw_text(ren, cx, 88, "1. GOG Classic Installer (.exe) or Installed Game Folder:", 1, 235, 235, 245);
            fill_rect(ren, cx, 108, 596, 32, 16, 15, 24);
            draw_rect(ren, cx, 108, 596, 32, state.gog_path.empty() ? 180 : 80, state.gog_path.empty() ? 80 : 175, 95);
            std::string disp_gog = state.gog_path.empty() ? "Not found automatically - click Browse below..." : state.gog_path.u8string();
            if (disp_gog.size() > 63) disp_gog = "..." + disp_gog.substr(disp_gog.size() - 60);
            draw_text(ren, cx + 10, 120, disp_gog, 1, state.gog_path.empty() ? 220 : 140, state.gog_path.empty() ? 140 : 230, 165);

            Button b_exe = {cx, 148, 198, 28, "Browse GOG .exe...", true, true};
            Button b_dir = {cx + 208, 148, 214, 28, "Browse Game Folder...", false, true};
            Button b_scan = {cx + 432, 148, 164, 28, "Re-Scan Downloads", false, true};
            draw_button(ren, b_exe, mx, my);
            draw_button(ren, b_dir, mx, my);
            draw_button(ren, b_scan, mx, my);

            fs::path dl_dir = get_home_dir() / "Downloads";

            if (clicked) {
                if (hit_box(mx, my, b_exe.x, b_exe.y, b_exe.w, b_exe.h)) {
                    state.browser.open(dl_dir, false, 0);
                    clicked = false;
                } else if (hit_box(mx, my, b_dir.x, b_dir.y, b_dir.w, b_dir.h)) {
                    state.browser.open(get_home_dir(), true, 0);
                    clicked = false;
                } else if (hit_box(mx, my, b_scan.x, b_scan.y, b_scan.w, b_scan.h)) {
                    state.auto_detect_files();
                    clicked = false;
                }
            }

            draw_text(ren, cx, 210, "2. Arulco Revisited 1.4 Mod Archive SCI-7609-AR.7z (Optional):", 1, 235, 235, 245);
            fill_rect(ren, cx, 230, 596, 32, 16, 15, 24);
            draw_rect(ren, cx, 230, 596, 32, 85, 85, 110);
            std::string disp_mod = state.mod_path.empty() ? "None selected (will install ready-to-play base game)" : state.mod_path.u8string();
            if (disp_mod.size() > 63) disp_mod = "..." + disp_mod.substr(disp_mod.size() - 60);
            draw_text(ren, cx + 10, 242, disp_mod, 1, 195, 195, 212);

            Button b_mod = {cx, 270, 198, 28, "Browse Mod (.7z)...", false, true};
            Button b_clear_mod = {cx + 208, 270, 164, 28, "Use Base Game", false, !state.mod_path.empty()};
            draw_button(ren, b_mod, mx, my);
            draw_button(ren, b_clear_mod, mx, my);

            if (clicked) {
                if (hit_box(mx, my, b_mod.x, b_mod.y, b_mod.w, b_mod.h)) {
                    state.browser.open(dl_dir, false, 1);
                    clicked = false;
                } else if (b_clear_mod.enabled && hit_box(mx, my, b_clear_mod.x, b_clear_mod.y, b_clear_mod.w, b_clear_mod.h)) {
                    state.mod_path.clear();
                    clicked = false;
                }
            }

            fill_rect(ren, cx, 324, 596, 86, 30, 29, 44);
            draw_rect(ren, cx, 324, 596, 86, 70, 68, 92);
            draw_text(ren, cx + 14, 338, "TIP FOR BEGINNERS:", 1, 220, 150, 90);
            draw_text(ren, cx + 14, 358, "Simply save setup_jagged_alliance_2_classic_*.exe from your", 1, 200, 200, 215);
            draw_text(ren, cx + 14, 376, "GOG library into your Downloads folder and click Re-Scan!", 1, 200, 200, 215);
        } else if (state.step == 2) {
            draw_text(ren, cx, 18, "CHOOSE INSTALLATION OPTIONS", 1, 245, 245, 250);
            draw_text(ren, cx, 38, "Customize Co-op, Language, and Shortcuts before installing", 1, 165, 165, 182);

            draw_checkbox(ren, cx, 98, state.opt_coop, "Enable 1-6 Player Local Controller Co-op (--coop)", mx, my);
            draw_checkbox(ren, cx, 132, state.opt_shortcuts, "Create Desktop & Application Menu Shortcuts", mx, my);
            draw_checkbox(ren, cx, 166, state.opt_adult, "Enable Uncensored Adult NPC Content (--adult-content on)", mx, my);

            if (clicked) {
                if (hit_box(mx, my, cx, 96, 560, 22)) state.opt_coop = !state.opt_coop;
                else if (hit_box(mx, my, cx, 130, 560, 22)) state.opt_shortcuts = !state.opt_shortcuts;
                else if (hit_box(mx, my, cx, 164, 560, 22)) state.opt_adult = !state.opt_adult;
            }

            draw_text(ren, cx, 218, "Game Language (auto-verified against your GOG files):", 1, 235, 235, 245);
            const char* lang_labels[6] = {"Auto", "English", "Deutsch", "Francais", "Polski", "Russkiy"};
            for (int i = 0; i < 6; ++i) {
                int lx = cx + (i % 3) * 196;
                int ly = 244 + (i / 3) * 36;
                Button lb = {lx, ly, 184, 28, lang_labels[i], state.lang_idx == i, true};
                draw_button(ren, lb, mx, my);
                if (clicked && hit_box(mx, my, lb.x, lb.y, lb.w, lb.h)) state.lang_idx = i;
            }

            fill_rect(ren, cx, 336, 596, 78, 30, 29, 44);
            draw_rect(ren, cx, 336, 596, 78, 115, 72, 42);
#ifdef _WIN32
            draw_text(ren, cx + 14, 352, "Install Location: %LOCALAPPDATA%\\JA2-Native-Port", 1, 215, 215, 228);
            draw_text(ren, cx + 14, 372, "Launcher Script:  %LOCALAPPDATA%\\JA2-Native-Port\\Play.bat", 1, 215, 215, 228);
#elif defined(__APPLE__)
            draw_text(ren, cx + 14, 352, "Install Location: ~/.local/share/ja2-native-port", 1, 215, 215, 228);
            draw_text(ren, cx + 14, 372, "App Bundle:       ~/Applications/Jagged Alliance 2 Native Port.app", 1, 215, 215, 228);
#else
            draw_text(ren, cx + 14, 352, "Install Location: ~/.local/share/ja2-native-port", 1, 215, 215, 228);
            draw_text(ren, cx + 14, 372, "Launcher Command: ~/.local/bin/ja2-native-port", 1, 215, 215, 228);
#endif
            draw_text(ren, cx + 14, 392, "Click 'Install' to configure and install the game now.", 1, 95, 200, 155);
        } else if (state.step == 3) {
            draw_text(ren, cx, 18, install_failed ? "INSTALLATION FAILED" :
                      "INSTALLING JAGGED ALLIANCE 2 NATIVE PORT", 1, 245, 245, 250);
            draw_text(ren, cx, 38, install_failed ? "Click Back to review options, or Retry to install again." :
                      "Please wait while Setup installs and configures the game...", 1, 165, 165, 182);

            int pct = state.progress_pct.load();
            std::string status_line;
            std::vector<std::string> logs;
            {
                std::lock_guard<std::mutex> lk(state.log_mtx);
                status_line = state.status_line;
                logs = state.logs;
            }
            draw_text(ren, cx, 94, status_line, 1, 235, 235, 245, 64);

            fill_rect(ren, cx, 118, 596, 26, 16, 15, 24);
            draw_rect(ren, cx, 118, 596, 26, 138, 78, 36);
            int fill_w = (592 * pct) / 100;
            if (fill_w > 0) fill_rect(ren, cx + 2, 120, fill_w, 22, 45, 145, 110);
            std::string pct_str = std::to_string(pct) + "%";
            draw_text(ren, cx + 286, 127, pct_str, 1, 255, 255, 255);

            fill_rect(ren, cx, 160, 596, 250, 14, 13, 20);
            draw_rect(ren, cx, 160, 596, 250, 64, 62, 84);
            for (size_t i = 0; i < logs.size(); ++i) {
                draw_text(ren, cx + 10, 172 + (int)i * 18, logs[i], 1, 185, 195, 210, 64);
            }
        } else if (state.step == 4) {
            draw_text(ren, cx, 18, "COMPLETING THE JAGGED ALLIANCE 2 SETUP WIZARD", 1, 245, 245, 250);
            draw_text(ren, cx, 38, "Jagged Alliance 2: Arulco Revisited (v" JA2N_VERSION ") is ready to play!", 1, 95, 205, 155);

            draw_text(ren, cx, 98, "Setup has finished installing Jagged Alliance 2 Native Port", 1, 230, 230, 240);
            draw_text(ren, cx, 118, "on your computer.", 1, 230, 230, 240);

            fill_rect(ren, cx, 150, 596, 110, 30, 29, 44);
            draw_rect(ren, cx, 150, 596, 110, 80, 175, 125);
            draw_text(ren, cx + 16, 168, "HOW TO START THE GAME ANYTIME:", 1, 95, 205, 155);
#ifdef _WIN32
            draw_text(ren, cx + 16, 192, "* Desktop / Start Menu: Click 'Jagged Alliance 2 Native Port'", 1, 220, 220, 232);
            draw_text(ren, cx + 16, 214, "* Batch Script: %LOCALAPPDATA%\\JA2-Native-Port\\Play.bat", 1, 220, 220, 232);
#elif defined(__APPLE__)
            draw_text(ren, cx + 16, 192, "* Applications: Click 'Jagged Alliance 2 Native Port.app'", 1, 220, 220, 232);
            draw_text(ren, cx + 16, 214, "* Terminal Command: ~/.local/bin/ja2-native-port", 1, 220, 220, 232);
#else
            draw_text(ren, cx + 16, 192, "* Desktop App Menu: Click 'Jagged Alliance 2 Native Port'", 1, 220, 220, 232);
            draw_text(ren, cx + 16, 214, "* Terminal Command: ~/.local/bin/ja2-native-port", 1, 220, 220, 232);
#endif
            draw_text(ren, cx + 16, 236, "* Fullscreen Toggle: Press F11 or Alt+Enter in-game", 1, 220, 220, 232);

            draw_checkbox(ren, cx, 290, state.opt_launch_now, "Launch Jagged Alliance 2: Arulco Revisited now", mx, my);
            if (clicked && hit_box(mx, my, cx, 288, 560, 22)) {
                state.opt_launch_now = !state.opt_launch_now;
            }
        }

        draw_button(ren, btn_back, mx, my);
        draw_button(ren, btn_next, mx, my);
        draw_button(ren, btn_cancel, mx, my);

        if (clicked && !state.browser.active) {
            if (btn_back.enabled && hit_box(mx, my, btn_back.x, btn_back.y, btn_back.w, btn_back.h)) {
                state.step--;
            } else if (btn_next.enabled && hit_box(mx, my, btn_next.x, btn_next.y, btn_next.w, btn_next.h)) {
                if (state.step < 2) {
                    state.step++;
                } else if (state.step == 2 || install_failed) {
                    state.step = 3;
                    {
                        std::lock_guard<std::mutex> lk(state.log_mtx);
                        state.status_line = "Starting installation...";
                        state.logs.clear();
                    }
                    state.progress_pct = 0;
                    state.install_running = true;
                    state.install_result = InstallResult::Running;
                    try {
                        state.install_thread = std::thread(run_install_worker, &state);
                    } catch (const std::system_error& e) {
                        state.add_log(std::string("ERROR: Could not start installer: ") + e.what());
                        state.install_result = InstallResult::Failed;
                        state.install_running = false;
                    }
                } else if (state.step == 4) {
                    if (state.opt_launch_now) {
#ifdef _WIN32
                        const auto game = state.installed_prefix / "game";
                        const auto bin = state.installed_prefix / "bin";
                        const auto launcher = bin / "ja2-campaign-gui.exe";
                        PROCESS_INFORMATION pi{};
                        if (!win32_start_process(launcher, {L"--game-dir", game.native(),
                                L"--bin-dir", bin.native(), L"--lang", state.installed_language},
                                game, 0, pi)) {
                            const auto error = GetLastError();
                            const auto message = "Could not launch Jagged Alliance 2. Windows error " +
                                                 std::to_string(error);
                            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Launch failed", message.c_str(), win);
                            continue;
                        }
                        CloseHandle(pi.hProcess);
                        CloseHandle(pi.hThread);
#elif defined(__APPLE__)
                        if (system("open \"$HOME/Applications/Jagged Alliance 2 Native Port.app\" >/dev/null 2>&1 || \"$HOME/.local/bin/ja2-native-port\" >/dev/null 2>&1 &") != 0) {}
#else
                        std::string launcher = (state.installed_bin_dir / "ja2-campaign-gui").string();
                        std::string game_dir = state.installed_game_dir.string();
                        std::string bin_dir = state.installed_bin_dir.string();
                        char game_option[] = "--game-dir", bin_option[] = "--bin-dir", lang_option[] = "--lang";
                        char* launch_argv[] = {launcher.data(), game_option, game_dir.data(),
                                               bin_option, bin_dir.data(), lang_option,
                                               state.installed_language.data(), nullptr};
                        pid_t child;
                        const int error = posix_spawn(&child, launcher.c_str(), nullptr, nullptr, launch_argv, environ);
                        if (error != 0) {
                            std::string message = "Could not launch Jagged Alliance 2.\n" + launcher +
                                                  "\n" + strerror(error);
                            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Launch failed", message.c_str(), win);
                            continue;
                        }
#endif
                    }
                    running = false;
                }
            } else if (btn_cancel.enabled && hit_box(mx, my, btn_cancel.x, btn_cancel.y, btn_cancel.w, btn_cancel.h)) {
                running = false;
            }
        }

        if (shot_path && ++frame_count >= 5) {
            SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(0, WIN_W, WIN_H, 32, SDL_PIXELFORMAT_ARGB8888);
            if (surf) {
                SDL_RenderReadPixels(ren, nullptr, SDL_PIXELFORMAT_ARGB8888, surf->pixels, surf->pitch);
                SDL_SaveBMP(surf, shot_path);
                SDL_FreeSurface(surf);
            }
            SDL_RenderPresent(ren);
            break;
        }
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
