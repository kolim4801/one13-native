#ifndef JA2N_LAUNCHER_CORE_HPP
#define JA2N_LAUNCHER_CORE_HPP

#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <locale>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <spawn.h>
#include <signal.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
extern char** environ;
#endif

namespace ja2n_launcher {
namespace fs = std::filesystem;

namespace detail {
inline bool space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

inline std::string trim(std::string_view text) {
    while (!text.empty() && space(text.front())) text.remove_prefix(1);
    while (!text.empty() && space(text.back())) text.remove_suffix(1);
    return std::string(text);
}

inline std::string lower(std::string text) {
    for (char& c : text)
        if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
    return text;
}

inline std::string read_file(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot open " + path.u8string());
    std::string result((std::istreambuf_iterator<char>(input)), {});
    return result;
}

inline fs::path normalized_dir(const fs::path& path) {
    auto normalized = fs::absolute(path).lexically_normal();
    while (normalized.has_parent_path() && normalized != normalized.parent_path() &&
           normalized.filename().empty())
        normalized = normalized.parent_path();
    return normalized;
}

inline bool safe_relative(const fs::path& path) {
    if (path.empty() || path.has_root_path()) return false;
    for (const auto& part : path)
        if (part == ".." || part == "." || part.empty()) return false;
    const auto text = path.generic_u8string();
    return text.find_first_of("\\:\r\n") == std::string::npos &&
           text.find('\0') == std::string::npos;
}
} // namespace detail

struct JsonValue {
    using Array = std::vector<JsonValue>;
    using Object = std::map<std::string, JsonValue>;
    struct Number { std::string text; };
    std::variant<std::nullptr_t, bool, Number, std::string, Array, Object> value{nullptr};

    const JsonValue& operator[](const std::string& key) const {
        static const JsonValue missing;
        if (const auto* object = std::get_if<Object>(&value)) {
            const auto it = object->find(key);
            if (it != object->end()) return it->second;
        }
        return missing;
    }

    const Array& array() const {
        static const Array empty;
        const auto* result = std::get_if<Array>(&value);
        return result ? *result : empty;
    }

    const Object& object() const {
        static const Object empty;
        const auto* result = std::get_if<Object>(&value);
        return result ? *result : empty;
    }

    std::string string() const {
        const auto* result = std::get_if<std::string>(&value);
        return result ? *result : std::string{};
    }

    static JsonValue parse(std::string_view text);
};

namespace detail {
class JsonParser {
    std::string_view text_;
    std::size_t pos_ = 0;

    [[noreturn]] void fail() const {
        throw std::runtime_error("Invalid JSON at byte " + std::to_string(pos_));
    }

    char peek() const { return pos_ < text_.size() ? text_[pos_] : '\0'; }

    bool take(char c) {
        if (pos_ == text_.size() || text_[pos_] != c) return false;
        ++pos_;
        return true;
    }

    void expect(char c) { if (!take(c)) fail(); }

    void whitespace() {
        while (peek() == ' ' || peek() == '\t' || peek() == '\r' || peek() == '\n') ++pos_;
    }

    void literal(std::string_view token) {
        if (text_.substr(pos_, token.size()) != token) fail();
        pos_ += token.size();
    }

    unsigned hex_quad() {
        unsigned code = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = peek();
            if (c >= '0' && c <= '9') code = (code << 4) + (c - '0');
            else if (c >= 'a' && c <= 'f') code = (code << 4) + (c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') code = (code << 4) + (c - 'A' + 10);
            else fail();
            ++pos_;
        }
        return code;
    }

    static void append_utf8(std::string& out, unsigned code) {
        if (code < 0x80) {
            out += char(code);
            return;
        }
        const int extra = code < 0x800 ? 1 : code < 0x10000 ? 2 : 3;
        const unsigned lead = extra == 1 ? 0xc0 : extra == 2 ? 0xe0 : 0xf0;
        out += char(lead | (code >> (6 * extra)));
        for (int shift = 6 * (extra - 1); shift >= 0; shift -= 6)
            out += char(0x80 | ((code >> shift) & 0x3f));
    }

    void utf8_sequence(std::string& out, unsigned lead) {
        if (lead < 0xc2 || lead > 0xf4) fail();
        const int extra = lead < 0xe0 ? 1 : lead < 0xf0 ? 2 : 3;
        unsigned code = lead & (0x7f >> (extra + 1));
        for (int i = 0; i < extra; ++i) {
            const auto byte = static_cast<unsigned char>(peek());
            if ((byte & 0xc0) != 0x80) fail();
            ++pos_;
            code = (code << 6) | (byte & 0x3f);
        }
        if (code < (extra == 1 ? 0x80u : extra == 2 ? 0x800u : 0x10000u) ||
            code > 0x10ffff || (code >= 0xd800 && code <= 0xdfff)) fail();
        append_utf8(out, code);
    }

    std::string string() {
        expect('"');
        std::string result;
        while (!take('"')) {
            const auto c = static_cast<unsigned char>(peek());
            if (c < 0x20) fail();
            ++pos_;
            if (c >= 0x80) {
                utf8_sequence(result, c);
                continue;
            }
            if (c != '\\') {
                result += char(c);
                continue;
            }
            const char escape = peek();
            if (pos_ == text_.size()) fail();
            ++pos_;
            switch (escape) {
                case '"': case '\\': case '/': result += escape; break;
                case 'b': result += '\b'; break;
                case 'f': result += '\f'; break;
                case 'n': result += '\n'; break;
                case 'r': result += '\r'; break;
                case 't': result += '\t'; break;
                case 'u': {
                    unsigned code = hex_quad();
                    if (code >= 0xd800 && code <= 0xdbff) {
                        literal("\\u");
                        const unsigned low = hex_quad();
                        if (low < 0xdc00 || low > 0xdfff) fail();
                        code = 0x10000 + ((code - 0xd800) << 10) + low - 0xdc00;
                    } else if (code >= 0xdc00 && code <= 0xdfff) {
                        fail();
                    }
                    append_utf8(result, code);
                    break;
                }
                default: fail();
            }
        }
        return result;
    }

    void digits() {
        const auto first = pos_;
        while (peek() >= '0' && peek() <= '9') ++pos_;
        if (first == pos_) fail();
    }

    JsonValue number() {
        const auto first = pos_;
        take('-');
        if (!take('0')) digits();
        if (take('.')) digits();
        if (take('e') || take('E')) {
            if (!take('+')) take('-');
            digits();
        }
        return {JsonValue::Number{std::string(text_.substr(first, pos_ - first))}};
    }

    JsonValue value(unsigned depth) {
        if (depth > 256) fail();
        whitespace();
        switch (peek()) {
            case 'n': literal("null"); return {};
            case 't': literal("true"); return {true};
            case 'f': literal("false"); return {false};
            case '"': return {string()};
            case '[': {
                ++pos_;
                JsonValue::Array array;
                whitespace();
                if (take(']')) return {std::move(array)};
                do {
                    array.push_back(value(depth + 1));
                    whitespace();
                } while (take(','));
                expect(']');
                return {std::move(array)};
            }
            case '{': {
                ++pos_;
                JsonValue::Object object;
                whitespace();
                if (take('}')) return {std::move(object)};
                do {
                    whitespace();
                    auto key = string();
                    whitespace();
                    expect(':');
                    if (!object.emplace(std::move(key), value(depth + 1)).second) fail();
                    whitespace();
                } while (take(','));
                expect('}');
                return {std::move(object)};
            }
            default: return number();
        }
    }

public:
    explicit JsonParser(std::string_view text) : text_(text) {}

    JsonValue parse() {
        auto result = value(0);
        whitespace();
        if (pos_ != text_.size()) fail();
        return result;
    }
};
} // namespace detail

inline JsonValue JsonValue::parse(std::string_view text) {
    return detail::JsonParser(text).parse();
}

inline fs::path resolve_ci(const fs::path& root, const std::string& rel) {
    fs::path result = root;
    for (const auto& part : fs::u8path(rel)) {
        const fs::path exact = result / part;
        std::error_code ec;
        if (fs::exists(fs::symlink_status(exact, ec))) {
            result = exact;
            continue;
        }
            const auto wanted = detail::lower(part.u8string());
        fs::path match;
        for (fs::directory_iterator it(result.empty() ? fs::path(".") : result, ec), end;
             !ec && it != end; it.increment(ec)) {
            const auto name = it->path().filename();
            if (detail::lower(name.u8string()) == wanted && (match.empty() || name < match))
                match = name;
        }
        result = match.empty() ? exact : result / match;
    }
    return result;
}

inline fs::path resolve_manifest(const fs::path& game_dir, const fs::path& exe_dir,
                              const fs::path& manifest_path = {}) {
    const std::vector<fs::path> candidates = manifest_path.empty()
        ? std::vector<fs::path>{exe_dir / "../installer/manifests/campaigns.json",
                                game_dir / "installer/manifests/campaigns.json",
                                exe_dir / "campaigns.json", game_dir / "campaigns.json",
                                exe_dir / "manifests/campaigns.json",
                                exe_dir / "../manifests/campaigns.json",
                                game_dir / "manifests/campaigns.json"}
        : std::vector<fs::path>{manifest_path};
    for (const auto& path : candidates) {
        if (fs::is_regular_file(path)) return path;
    }
    throw std::runtime_error("Cannot locate campaigns.json");
}

inline JsonValue load_catalog(const fs::path& game_dir, const fs::path& exe_dir,
                              const fs::path& manifest_path = {}) {
    const auto path = resolve_manifest(game_dir, exe_dir, manifest_path);
    auto catalog = JsonValue::parse(detail::read_file(path));
    if (!std::holds_alternative<JsonValue::Array>(catalog["campaigns"].value))
        throw std::runtime_error("Missing campaigns array in " + path.u8string());
    return catalog;
}

namespace detail {
inline void replace_file(const fs::path& source, const fs::path& target) {
#ifdef _WIN32
    if (!MoveFileExW(source.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        throw fs::filesystem_error("Cannot replace file", source, target,
                                   {static_cast<int>(GetLastError()), std::system_category()});
#else
    fs::rename(source, target);
#endif
}

inline void sync_skills_path(const fs::path& path) {
#ifndef _WIN32
    const int fd = ::open(path.c_str(), O_RDONLY);
    if (fd < 0)
        throw fs::filesystem_error("Cannot open skills transaction path", path,
                                   {errno, std::generic_category()});
    const int result = ::fsync(fd);
    const int error = errno;
    ::close(fd);
    if (result < 0)
        throw fs::filesystem_error("Cannot sync skills transaction path", path,
                                   {error, std::generic_category()});
#else
    (void)path;
#endif
}

class StagedFile {
    fs::path staging_;

public:
    explicit StagedFile(const fs::path& target) {
        const auto parent = target.has_parent_path() ? target.parent_path() : fs::path(".");
        fs::create_directories(parent);
        for (unsigned index = 0; index < 1024; ++index) {
            auto name = target.filename();
            name += ".ja2n-new-" + std::to_string(index);
            auto candidate = parent / name;
            std::error_code ec;
            if (fs::create_directory(candidate, ec)) {
                staging_ = std::move(candidate);
                return;
            }
            if (ec && ec != std::errc::file_exists)
                throw fs::filesystem_error("Cannot stage file", candidate, ec);
        }
        throw std::runtime_error("No staging directory available for " + target.u8string());
    }

    StagedFile(const StagedFile&) = delete;
    StagedFile& operator=(const StagedFile&) = delete;
    ~StagedFile() {
        std::error_code ec;
        fs::remove_all(staging_, ec);
    }

    fs::path file() const { return staging_ / "file"; }
};

inline void write_atomic(const fs::path& target, const std::string& bytes) {
    StagedFile stage(target);
    std::ofstream output(stage.file(), std::ios::binary);
    output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    output.close();
    if (!output) throw std::runtime_error("Cannot write " + target.u8string());
    if (fs::is_regular_file(target) && !fs::is_symlink(target))
        fs::permissions(stage.file(), fs::status(target).permissions());
    replace_file(stage.file(), target);
}

inline void copy_atomic(const fs::path& source, const fs::path& target, bool link = false) {
    StagedFile stage(target);
    std::error_code ec;
    if (link) fs::create_hard_link(fs::canonical(source), stage.file(), ec);
    if (!link || ec) fs::copy_file(source, stage.file());
    replace_file(stage.file(), target);
}
} // namespace detail

class IniFile {
    struct Line { std::string text, end; };
    std::vector<Line> lines_;
    std::string newline_ = "\r\n";
    std::string bom_;
    bool trailing_ = true;

    static std::string section_name(std::string_view text) {
        const auto line = detail::trim(text);
        if (line.empty() || line.front() != '[') return {};
        const auto close = line.find(']');
        return detail::trim(std::string_view(line).substr(1, close == std::string::npos
                                                               ? close : close - 1));
    }

    static std::string key_name(std::string_view line) {
        const auto trimmed = detail::trim(line);
        const auto equal = trimmed.find('=');
        if (equal == std::string::npos || trimmed.front() == ';' || trimmed.front() == '#') return {};
        return detail::trim(std::string_view(trimmed).substr(0, equal));
    }

    static std::size_t comment_at(std::string_view value) {
        const auto start = value.find_first_not_of(" \t");
        if (start != std::string_view::npos && value[start] == '"') {
            const auto close = value.find('"', start + 1);
            return close == std::string_view::npos ? close : value.find(';', close + 1);
        }
        return value.find(';');
    }

    void insert(std::size_t index, std::string text) {
        if (index && lines_[index - 1].end.empty()) lines_[index - 1].end = newline_;
        lines_.insert(lines_.begin() + index,
                      {std::move(text), index == lines_.size() && !trailing_ ? "" : newline_});
    }

public:
    fs::path path;

    explicit IniFile(fs::path source = {}) : path(std::move(source)) {
        if (path.empty() || !fs::exists(path)) return;
        const auto data = detail::read_file(path);
        std::size_t start = 0;
        if (data.compare(0, 3, "\xef\xbb\xbf") == 0) {
            bom_ = data.substr(0, 3);
            start = 3;
        }
        while (start < data.size()) {
            const auto end = data.find_first_of("\r\n", start);
            if (end == std::string::npos) {
                lines_.push_back({data.substr(start), {}});
                trailing_ = false;
                break;
            }
            const auto length = data.compare(end, 2, "\r\n") == 0 ? 2u : 1u;
            auto ending = data.substr(end, length);
            if (lines_.empty()) newline_ = ending;
            lines_.push_back({data.substr(start, end - start), std::move(ending)});
            start = end + length;
        }
    }

    std::optional<std::string> get(const std::string& section, const std::string& key) const {
        const auto wanted_section = detail::lower(section);
        const auto wanted_key = detail::lower(key);
        std::string current;
        std::optional<std::string> result;
        for (const auto& line : lines_) {
            const auto name = section_name(line.text);
            if (!name.empty()) current = detail::lower(name);
            if (current != wanted_section || wanted_key.empty() ||
                detail::lower(key_name(line.text)) != wanted_key) continue;
            const auto value = std::string_view(line.text).substr(line.text.find('=') + 1);
            result = detail::trim(value.substr(0, comment_at(value)));
        }
        return result;
    }

    void set(const std::string& section, const std::string& key, const std::string& value) {
        if (section.empty() || key.empty() || section.find_first_of("[]\r\n") != std::string::npos ||
            key.find_first_of("=\r\n") != std::string::npos ||
            value.find_first_of("\r\n") != std::string::npos)
            throw std::invalid_argument("Invalid INI setting");

        const auto wanted_section = detail::lower(section);
        const auto wanted_key = detail::lower(key);
        auto section_start = lines_.size(), section_end = lines_.size(), match = lines_.size();
        bool in_section = false;
        for (std::size_t i = 0; i < lines_.size(); ++i) {
            const auto name = section_name(lines_[i].text);
            if (!name.empty()) {
                if (in_section) section_end = i;
                in_section = detail::lower(name) == wanted_section;
                if (in_section) {
                    section_start = i + 1;
                    section_end = lines_.size();
                }
            } else if (in_section && detail::lower(key_name(lines_[i].text)) == wanted_key) {
                match = i;
            }
        }
        if (match != lines_.size()) {
            auto& text = lines_[match].text;
            const auto offset = text.find('=') + 1;
            const auto old = std::string_view(text).substr(offset);
            const auto first = old.find_first_not_of(" \t");
            auto end = comment_at(old);
            if (end == std::string_view::npos) end = old.size();
            const auto start = first == std::string_view::npos ? old.size() : first;
            while (end > start && detail::space(old[end - 1])) --end;
            if (start == end && end < old.size())
                text.insert(offset + start, value + " ");
            else
                text.replace(offset + start, end - start, value);
            return;
        }
        if (section_start == lines_.size() &&
            (lines_.empty() || detail::lower(section_name(lines_.back().text)) != wanted_section)) {
            if (!lines_.empty() && !detail::trim(lines_.back().text).empty()) insert(lines_.size(), "");
            insert(lines_.size(), "[" + section + "]");
            section_start = section_end = lines_.size();
        }
        while (section_end > section_start && detail::trim(lines_[section_end - 1].text).empty())
            --section_end;
        insert(section_end, key + " = " + value);
    }

    std::vector<std::string> sections() const {
        std::vector<std::string> result;
        for (const auto& line : lines_) {
            auto name = section_name(line.text);
            if (!name.empty()) result.push_back(std::move(name));
        }
        return result;
    }

    template<class Function>
    void for_each_setting(Function function) const {
        std::string section;
        for (const auto& line : lines_) {
            const auto name = section_name(line.text);
            if (!name.empty()) section = name;
            const auto key = key_name(line.text);
            if (name.empty() && !section.empty() && !key.empty()) function(section, key);
        }
    }

    void erase(const std::string& section, const std::string& key) {
        const auto wanted_section = detail::lower(section);
        const auto wanted_key = detail::lower(key);
        std::string current;
        auto kept = lines_.begin();
        for (auto line = lines_.begin(); line != lines_.end(); ++line) {
            const auto header = section_name(line->text);
            if (!header.empty()) current = detail::lower(header);
            if (header.empty() && current == wanted_section &&
                detail::lower(key_name(line->text)) == wanted_key) continue;
            if (kept != line) *kept = std::move(*line);
            ++kept;
        }
        lines_.erase(kept, lines_.end());
    }

    void merge(const IniFile& source, const IniFile* previous = nullptr,
               const IniFile* campaign = nullptr) {
        std::string section;
        for (const auto& line : source.lines_) {
            const auto name = section_name(line.text);
            if (!name.empty()) section = name;
            const auto key = key_name(line.text);
            if (!name.empty() || section.empty() || key.empty()) continue;
            const auto value = std::string_view(line.text).substr(line.text.find('=') + 1);
            if (previous) {
                const auto current = get(section, key);
                auto baseline = previous->get(section, key);
                if (!baseline && campaign) baseline = campaign->get(section, key);
                if (current && current != baseline) continue;
                set(section, key, *source.get(section, key));
            } else {
                set(section, key, detail::trim(value.substr(0, comment_at(value))));
            }
        }
    }

    void restore_retired(const IniFile& source, const IniFile& previous, const IniFile& campaign) {
        std::string section;
        for (const auto& line : previous.lines_) {
            const auto name = section_name(line.text);
            if (!name.empty()) section = name;
            const auto key = key_name(line.text);
            if (!name.empty() || section.empty() || key.empty() || source.get(section, key)) continue;
            if (get(section, key) != previous.get(section, key)) continue;
            if (const auto value = campaign.get(section, key)) {
                set(section, key, *value);
                continue;
            }
            erase(section, key);
        }
    }

    std::string text() const {
        std::string result = bom_;
        for (const auto& line : lines_) result += line.text + line.end;
        return result;
    }

    void save() const { detail::write_atomic(path, text()); }
    void save(const fs::path& target) const { detail::write_atomic(target, text()); }
};

struct Campaign {
    std::string id, engine, kind, name, sectors_note;
    bool installed = false, recommended = false, completed = false;
    int save_count = 0;
    bool last_played = false;
};

struct LauncherPrefs {
    std::string last_campaign;
    std::string last_engine = "auto";
    std::string plus_ai_artillery = "balanced";
    bool mute_unfocused = false;
    bool sector_autosave = true;
    std::string display_mode = "linear";
    bool rumble = true;
};

struct ModScanResult {
    bool ok = false;
    int installed = 0;
    std::string message;
};

#ifdef _WIN32
namespace detail {
inline std::wstring windows_command_line(const std::vector<std::string>& command) {
    std::wstring command_line;
    for (const auto& utf8 : command) {
        const auto argument = fs::u8path(utf8).native();
        if (!command_line.empty()) command_line += L' ';
        command_line += L'"';
        std::size_t slashes = 0;
        for (const auto c : argument) {
            if (c == L'\\') {
                ++slashes;
                continue;
            }
            command_line.append(c == L'"' ? 2 * slashes + 1 : slashes, L'\\');
            command_line += c;
            slashes = 0;
        }
        command_line.append(2 * slashes, L'\\');
        command_line += L'"';
    }
    return command_line;
}
} // namespace detail
#endif

inline ModScanResult install_dropin_mods(const fs::path& game_dir, const fs::path& bin_dir,
                                         const fs::path& campaign_tool = {}) {
    const auto root = detail::normalized_dir(game_dir);
    std::error_code ec;
    std::vector<fs::path> mod_dirs;
    const auto add_mod_dir = [&](const fs::path& path) {
        if (!fs::is_directory(path, ec)) return;
        for (const auto& seen : mod_dirs)
            if (fs::equivalent(path, seen, ec)) return;
        mod_dirs.push_back(path);
    };
    add_mod_dir(resolve_ci(root, "Mods"));
    add_mod_dir(root / "Mods");
    add_mod_dir(root / "mods");
    if (mod_dirs.empty()) add_mod_dir(resolve_ci(root.parent_path(), "Mods"));
    if (mod_dirs.empty()) {
        fs::create_directories(root / "Mods", ec);
        if (ec) return {false, 0, "Cannot create Mods/ folder: " + ec.message()};
        return {true, 0, "Created Mods/ folder. Drop mod zips/7z there and click Scan."};
    }

    fs::path tool;
    const fs::path bin_tool = bin_dir.empty()
        ? fs::path{}
        : detail::normalized_dir(bin_dir).parent_path() / "installer/ja2n-campaign";
    for (const auto& candidate : {campaign_tool, resolve_ci(root, "installer/ja2n-campaign"),
                                 bin_tool,
                                 root.parent_path() / "installer/ja2n-campaign"}) {
        if (!candidate.empty() && fs::is_regular_file(candidate, ec)) {
            tool = fs::absolute(candidate);
            break;
        }
    }
    if (tool.empty()) return {false, 0, "Campaign tool (installer/ja2n-campaign) not found."};

    int installed = 0;
    std::string first_stderr_warning;
    for (const auto& mods : mod_dirs) {
        bool has_archives = false;
        for (const auto& entry : fs::directory_iterator(mods)) {
            const auto extension = detail::lower(entry.path().extension().u8string());
            if ((extension == ".zip" || extension == ".7z") && entry.is_regular_file()) {
                has_archives = true;
                break;
            }
        }
        if (!has_archives) continue;
        std::vector<std::string> command{
#ifdef _WIN32
            "python",
#else
            "python3",
#endif
            tool.u8string(), "--game-dir", root.u8string(), "--install-all-mods", mods.u8string()
        };
        std::string output, errors;
        std::exception_ptr out_exception, err_exception;
        bool out_ok = true, err_ok = true;
        // Allocation failures must not stop either pipe from draining and block the child.
        const auto drain = [](auto reader, std::string& text, bool& ok, std::exception_ptr& failure) {
            char buffer[4096];
            for (;;) {
#ifdef _WIN32
                DWORD size = 0;
                if (!ReadFile(reader, buffer, sizeof(buffer), &size, nullptr)) {
                    ok = GetLastError() == ERROR_BROKEN_PIPE;
                    break;
                }
#else
                const auto size = ::read(reader, buffer, sizeof(buffer));
                if (size < 0) {
                    if (errno == EINTR) continue;
                    ok = false;
                    break;
                }
#endif
                if (size == 0) break;
                if (!failure) {
                    try { text.append(buffer, static_cast<std::size_t>(size)); }
                    catch (...) { failure = std::current_exception(); }
                }
            }
        };
        struct ThreadGuard {
            std::thread thread;
            ~ThreadGuard() { if (thread.joinable()) thread.join(); }
        };
        unsigned long exit_code = 0;
#ifdef _WIN32
        struct WinHandle {
            HANDLE value = INVALID_HANDLE_VALUE;
            WinHandle() = default;
            explicit WinHandle(HANDLE handle) : value(handle) {}
            WinHandle(const WinHandle&) = delete;
            WinHandle& operator=(const WinHandle&) = delete;
            void reset() {
                if (value != INVALID_HANDLE_VALUE && value != nullptr) CloseHandle(value);
                value = INVALID_HANDLE_VALUE;
            }
            ~WinHandle() { reset(); }
        };
        SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
        WinHandle out_r, out_w, err_r, err_w;
        if (!CreatePipe(&out_r.value, &out_w.value, &security, 0) ||
            !CreatePipe(&err_r.value, &err_w.value, &security, 0))
            return {false, 0, "Cannot create mod scan output pipe."};
        if (!SetHandleInformation(out_r.value, HANDLE_FLAG_INHERIT, 0) ||
            !SetHandleInformation(err_r.value, HANDLE_FLAG_INHERIT, 0))
            return {false, 0, "Cannot configure mod scan output pipe."};
        WinHandle input(CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   &security, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
        STARTUPINFOW startup{};
        startup.cb = sizeof(startup);
        startup.dwFlags = STARTF_USESTDHANDLES;
        startup.hStdInput = input.value;
        startup.hStdOutput = out_w.value;
        startup.hStdError = err_w.value;
        PROCESS_INFORMATION process{};
        const auto start = [&]() {
            auto command_line = detail::windows_command_line(command);
            return CreateProcessW(nullptr, command_line.data(), nullptr, nullptr, TRUE,
                                  CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process);
        };
        BOOL started = start();
        auto start_error = started ? ERROR_SUCCESS : GetLastError();
        if (!started && (start_error == ERROR_FILE_NOT_FOUND || start_error == ERROR_PATH_NOT_FOUND)) {
            command[0] = "py";
            command.insert(command.begin() + 1, "-3");
            started = start();
            start_error = started ? ERROR_SUCCESS : GetLastError();
        }
        out_w.reset();
        err_w.reset();
        if (!started) {
            if (start_error == ERROR_FILE_NOT_FOUND || start_error == ERROR_PATH_NOT_FOUND)
                return {false, 0, "Python was not found. Install Python 3 and add python.exe to PATH."};
            return {false, 0, "Cannot start Python (Windows error " + std::to_string(start_error) + ")."};
        }
        WinHandle process_handle(process.hProcess), process_thread(process.hThread);
        struct ChildGuard {
            HANDLE handle;
            bool active = true;
            ~ChildGuard() {
                if (active) {
                    TerminateProcess(handle, 1);
                    WaitForSingleObject(handle, INFINITE);
                }
            }
        } child{process_handle.value};
        ThreadGuard stderr_thread{std::thread([&]() { drain(err_r.value, errors, err_ok, err_exception); })};
        drain(out_r.value, output, out_ok, out_exception);
        stderr_thread.thread.join();
        DWORD status = 0;
        const bool waited = WaitForSingleObject(process_handle.value, INFINITE) == WAIT_OBJECT_0 &&
                            GetExitCodeProcess(process_handle.value, &status);
        if (waited) child.active = false;
        if (!waited) return {false, 0, "Cannot get mod scan exit status."};
        exit_code = status;
#else
        struct PipeFd {
            int value = -1;
            PipeFd() = default;
            PipeFd(const PipeFd&) = delete;
            PipeFd& operator=(const PipeFd&) = delete;
            void reset() { if (value >= 0) ::close(value); value = -1; }
            ~PipeFd() { reset(); }
        } out_pipe[2], err_pipe[2];
        const auto make_pipe = [](PipeFd (&ends)[2]) {
            int raw[2];
            if (::pipe(raw) != 0) return false;
            ends[0].value = raw[0];
            ends[1].value = raw[1];
            for (auto& end : ends) {
                // Keep spawn's close/dup actions safe even if the caller closed fd 0, 1 or 2.
                if (end.value <= STDERR_FILENO) {
                    const int duplicate = ::fcntl(end.value, F_DUPFD, STDERR_FILENO + 1);
                    if (duplicate < 0) return false;
                    end.reset();
                    end.value = duplicate;
                }
                if (::fcntl(end.value, F_SETFD, FD_CLOEXEC) < 0) return false;
            }
            return true;
        };
        if (!make_pipe(out_pipe) || !make_pipe(err_pipe))
            return {false, 0, "Cannot create mod scan output pipe."};
        struct SpawnActions {
            posix_spawn_file_actions_t value;
            int error = ::posix_spawn_file_actions_init(&value);
            ~SpawnActions() { if (!error) ::posix_spawn_file_actions_destroy(&value); }
        } actions;
        int error = actions.error;
        pid_t pid = -1;
        if (!error) {
            error = ::posix_spawn_file_actions_adddup2(&actions.value, out_pipe[1].value, STDOUT_FILENO);
            if (!error) error = ::posix_spawn_file_actions_adddup2(&actions.value, err_pipe[1].value, STDERR_FILENO);
            // All original pipe descriptors are close-on-exec; only stdout/stderr survive.
            char* argv[] = {command[0].data(), command[1].data(), command[2].data(),
                            command[3].data(), command[4].data(), command[5].data(), nullptr};
            if (!error) error = ::posix_spawnp(&pid, argv[0], &actions.value, nullptr, argv, environ);
        }
        out_pipe[1].reset();
        err_pipe[1].reset();
        if (error) {
            return {false, 0, "Cannot start python3: " + std::error_code(error, std::generic_category()).message()};
        }
        struct ChildGuard {
            pid_t pid;
            ~ChildGuard() {
                if (pid <= 0) return;
                ::kill(pid, SIGKILL);
                while (::waitpid(pid, nullptr, 0) < 0 && errno == EINTR) {}
            }
        } child{pid};
        ThreadGuard stderr_thread{std::thread([&]() { drain(err_pipe[0].value, errors, err_ok, err_exception); })};
        drain(out_pipe[0].value, output, out_ok, out_exception);
        stderr_thread.thread.join();
        int status = 0;
        pid_t waited;
        do { waited = ::waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
        if (waited == pid || (waited < 0 && errno == ECHILD)) child.pid = -1;
        if (waited < 0) return {false, 0, "Cannot get mod scan exit status."};
        exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
#endif
        if (out_exception) std::rethrow_exception(out_exception);
        if (err_exception) std::rethrow_exception(err_exception);
        if (!out_ok || !err_ok) return {false, 0, "Cannot read mod scan output."};
        std::string last_stdout, last_stderr;
        std::istringstream lines(output);
        for (std::string line; std::getline(lines, line);) {
            line = detail::trim(line);
            if (line.empty()) continue;
            last_stdout = line;
            ++installed;
        }
        std::istringstream warnings(errors);
        for (std::string line; std::getline(warnings, line);) {
            line = detail::trim(line);
            if (line.empty()) continue;
            last_stderr = line;
            if (first_stderr_warning.empty() && line.compare(0, 8, "Warning:") == 0)
                first_stderr_warning = line;
        }
        if (exit_code)
            return {false, 0, last_stderr.empty() ? (last_stdout.empty()
                ? "Campaign tool exited with code " + std::to_string(exit_code) + "."
                : last_stdout) : last_stderr};
    }
    if (installed)
        return {true, installed, "Installed " + std::to_string(installed) + " mod(s) from Mods/!" +
            (first_stderr_warning.empty() ? "" : " " + first_stderr_warning)};
    if (!first_stderr_warning.empty()) return {true, 0, first_stderr_warning};
    return {true, 0, "No new mod archives found in Mods/."};
}

inline std::optional<bool> read_ini_bool(const IniFile& ini, const char* section, const char* key) {
    const auto text = detail::lower(ini.get(section, key).value_or(""));
    if (text == "1" || text == "true" || text == "yes" || text == "on") return true;
    if (text == "0" || text == "false" || text == "no" || text == "off") return false;
    return std::nullopt;
}

inline LauncherPrefs load_launcher_prefs(const fs::path& game_dir) {
    LauncherPrefs prefs;
    // Native values are fallbacks; explicit launcher choices take precedence.
    try {
        const IniFile native(resolve_ci(game_dir, "Ja2.ini"));
        prefs.mute_unfocused = read_ini_bool(native, "Native", "mute_unfocused").value_or(prefs.mute_unfocused);
        prefs.sector_autosave = read_ini_bool(native, "Native", "sector_autosave").value_or(prefs.sector_autosave);
        prefs.rumble = read_ini_bool(native, "Native", "rumble").value_or(prefs.rumble);
        if (read_ini_bool(native, "Native", "crt").value_or(false)) prefs.display_mode = "crt";
        else if (read_ini_bool(native, "Native", "integer_scale").value_or(false)) prefs.display_mode = "integer";
        else if (detail::lower(native.get("Native", "filter").value_or("")) == "nearest") prefs.display_mode = "sharp";
    } catch (const std::runtime_error&) {
        // Keep defaults if the engine INI is unreadable.
    }
    try {
        const IniFile ini(game_dir / ".ja2n-launcher.ini");
        prefs.last_campaign = ini.get("Launcher", "last_campaign").value_or("");
        const auto engine = detail::lower(ini.get("Launcher", "last_engine").value_or(""));
        if (engine == "plus-ai" || engine == "classic") prefs.last_engine = engine;
        if (detail::lower(ini.get("Launcher", "plus_ai_artillery").value_or("")) == "full")
            prefs.plus_ai_artillery = "full";
        prefs.mute_unfocused = read_ini_bool(ini, "Launcher", "mute_unfocused").value_or(prefs.mute_unfocused);
        prefs.sector_autosave = read_ini_bool(ini, "Launcher", "sector_autosave").value_or(prefs.sector_autosave);
        prefs.rumble = read_ini_bool(ini, "Launcher", "rumble").value_or(prefs.rumble);
        const auto mode = detail::lower(ini.get("Launcher", "display_mode").value_or(""));
        if (mode == "linear" || mode == "sharp" || mode == "integer" || mode == "crt") prefs.display_mode = mode;
    } catch (const std::runtime_error&) {
        // Keep the defaults if the launcher INI is unreadable.
    }
    return prefs;
}

inline void save_launcher_prefs(const fs::path& game_dir, const LauncherPrefs& prefs) {
    IniFile ini(game_dir / ".ja2n-launcher.ini");
    ini.set("Launcher", "last_campaign", prefs.last_campaign);
    ini.set("Launcher", "last_engine", prefs.last_engine);
    ini.set("Launcher", "plus_ai_artillery", prefs.plus_ai_artillery);
    ini.set("Launcher", "mute_unfocused", prefs.mute_unfocused ? "1" : "0");
    ini.set("Launcher", "sector_autosave", prefs.sector_autosave ? "1" : "0");
    ini.set("Launcher", "rumble", prefs.rumble ? "1" : "0");
    ini.set("Launcher", "display_mode", prefs.display_mode);
    ini.save();
}

inline void set_native_ini_prefs(IniFile& ini, const LauncherPrefs& prefs) {
    const auto seed = [&](const char* key, const char* value) {
        ini.set("Native", key, value);
    };
    seed("mute_unfocused", prefs.mute_unfocused ? "1" : "0");
    seed("sector_autosave", prefs.sector_autosave ? "1" : "0");
    seed("rumble", prefs.rumble ? "1" : "0");
    seed("filter", prefs.display_mode == "sharp" || prefs.display_mode == "integer" ? "nearest" : "linear");
    seed("integer_scale", prefs.display_mode == "integer" ? "1" : "0");
    seed("crt", prefs.display_mode == "crt" ? "1" : "0");
}

inline void sync_native_ini_prefs(const fs::path& game_dir, const LauncherPrefs& prefs) {
    const auto path = resolve_ci(game_dir, "Ja2.ini");
    if (fs::is_symlink(path) || !fs::is_regular_file(path)) return;
    IniFile ini(path);
    const auto previous = ini.text();
    set_native_ini_prefs(ini, prefs);
    if (ini.text() != previous) ini.save();
}

inline void sync_native_ini_bool(const fs::path& game_dir, const char* key, bool value) {
    const auto path = resolve_ci(game_dir, "Ja2.ini");
    if (fs::is_symlink(path) || !fs::is_regular_file(path)) return;
    IniFile ini(path);
    if (read_ini_bool(ini, "Native", key) == value) return;
    ini.set("Native", key, value ? "1" : "0");
    ini.save();
}

inline void sync_native_ini_mute(const fs::path& game_dir, bool mute_unfocused) {
    sync_native_ini_bool(game_dir, "mute_unfocused", mute_unfocused);
}

inline void sync_native_ini_display_mode(const fs::path& game_dir, const std::string& mode) {
    const auto path = resolve_ci(game_dir, "Ja2.ini");
    if (fs::is_symlink(path) || !fs::is_regular_file(path)) return;
    IniFile ini(path);
    const auto previous = ini.text();
    ini.set("Native", "filter", mode == "sharp" || mode == "integer" ? "nearest" : "linear");
    ini.set("Native", "integer_scale", mode == "integer" ? "1" : "0");
    ini.set("Native", "crt", mode == "crt" ? "1" : "0");
    if (ini.text() != previous) ini.save();
}

inline int count_campaign_saves(const fs::path& root, const std::string& profile_dir, bool plus_ai,
                                const std::string& lang = "en") {
    if (profile_dir.empty()) return 0;
    const auto profile = resolve_ci(root, profile_dir + (plus_ai ? "_AI" : ""));
    int count = 0;
    std::error_code ec;
    const fs::directory_iterator end;
    const auto language = detail::lower(lang);
    const std::string save_folder = language.empty() || language == "en"
        ? "SavedGames" : "SavedGames-" + language;
    for (fs::directory_iterator files(resolve_ci(profile, save_folder), ec); !ec && files != end;
         files.increment(ec)) {
        std::error_code file_error;
        if (detail::lower(files->path().extension().u8string()) == ".sav" &&
            files->is_regular_file(file_error)) ++count;
    }
    return count;
}

struct CarryOverSource {
    std::string kind, label, path;
};

struct LauncherStatus {
    std::string recommendation, recommendation_label, ngplus_file, completed_csv;
    std::vector<Campaign> campaigns;
    std::vector<CarryOverSource> carryovers;
    bool loaded = false;
};

namespace detail {
inline constexpr char handoff_file[] = "Profiles/Shared/ngplus_handoff.json";
inline constexpr char legacy_handoff_file[] = "Profiles/Shared/campaign_handoff.ini";

inline fs::path active_handoff(const fs::path& root) {
    const auto json = resolve_ci(root, handoff_file);
    return fs::is_regular_file(json) ? json : resolve_ci(root, legacy_handoff_file);
}

inline fs::path checked_path(const fs::path& root, const std::string& relative) {
    if (!safe_relative(relative)) throw std::invalid_argument("Invalid path: " + relative);
    return resolve_ci(root, relative);
}

inline fs::path destination(const fs::path& root, const std::string& relative) {
    const auto path = checked_path(root, relative);
    auto current = root;
    for (const auto& part : path.lexically_relative(root)) {
        current /= part;
        if (fs::is_symlink(current))
            throw std::runtime_error("Unsafe campaign destination: " + current.u8string());
    }
    return path;
}

inline const JsonValue& find_campaign(const JsonValue& catalog, const std::string& id) {
    for (const auto& campaign : catalog["campaigns"].array())
        if (campaign["id"].string() == id) return campaign;
    throw std::invalid_argument("Unknown campaign: " + id);
}

inline std::vector<fs::path> entries(const fs::path& directory) {
    std::vector<fs::path> result;
    if (fs::is_directory(directory))
        for (const auto& entry : fs::directory_iterator(directory)) result.push_back(entry.path());
    std::sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return std::make_pair(lower(a.filename().u8string()), a) <
               std::make_pair(lower(b.filename().u8string()), b);
    });
    return result;
}

inline bool has_payload(const fs::path& directory) {
    static const std::set<std::string> dirs{
        "maps", "tabledata", "binarydata", "interface", "scripts", "tilesets",
        "faces", "npcdata", "addons", "campaigns"};
    static const std::set<std::string> types{".dat", ".xml", ".slf", ".ini", ".sti", ".lua"};
    for (const auto& path : entries(directory)) {
        if (types.count(lower(path.extension().u8string())) && fs::is_regular_file(path)) return true;
        if (!dirs.count(lower(path.filename().u8string())) || !fs::is_directory(path)) continue;
        for (const auto& entry : fs::recursive_directory_iterator(path))
            if (entry.is_regular_file()) return true;
    }
    return false;
}

inline std::string required_layer(const fs::path& root, const JsonValue& campaign,
                                  const std::string& layer) {
    if (has_payload(checked_path(root, layer))) return layer;
    for (const auto& alt : campaign["alt_required_layers"][layer].array())
        if (has_payload(checked_path(root, alt.string()))) return alt.string();
    return {};
}

#ifdef _WIN32
inline constexpr char engine_suffix[] = ".exe";
#else
inline constexpr char engine_suffix[] = "";
#endif

inline fs::path engine_binary(const fs::path& dir, const std::string& engine, const std::string& lang) {
    if (engine.empty()) return {};
    const auto language = lower(lang);
    for (const auto& stem : {engine + "-" + language, engine}) {
        if (stem == engine && language != "en") break;
        const auto candidate = checked_path(dir, stem + engine_suffix);
        if (!fs::is_regular_file(candidate)) continue;
#ifndef _WIN32
        if (::access(candidate.c_str(), X_OK) != 0) continue;
#endif
        return candidate;
    }
    return {};
}

struct EngineSelection {
    std::string name;
    fs::path binary;
};

inline EngineSelection selected_engine(const fs::path& dir, const std::string& engine,
                                       const std::string& lang, const std::string& variant,
                                       bool ai_payload) {
    if (variant != "classic" && variant != "auto" && variant != "plus-ai")
        throw std::invalid_argument("Invalid engine variant: " + variant);
    if ((variant == "plus-ai" || (variant == "auto" && ai_payload)) &&
        (engine == "ja2" || engine == "ja2-ub")) {
        const auto ai = engine + "-ai";
        auto binary = engine_binary(dir, ai, lang);
        if ((engine == "ja2" && variant == "plus-ai") || !binary.empty())
            return {ai, std::move(binary)};
    }
    return {engine, engine_binary(dir, engine, lang)};
}

inline fs::path ub_maps(const fs::path& root) {
    const auto has_core = [](const fs::path& base) {
        return fs::is_regular_file(resolve_ci(base, "FACES.SLF")) &&
               fs::is_regular_file(resolve_ci(base, "TILESETS.SLF"));
    };
    const bool gog_core = has_core(resolve_ci(root, "Data-UB-GOG"));
    for (const auto* name : {"Data-UB-GOG", "Data-UB", "Data"}) {
        const auto base = resolve_ci(root, name);
        const auto maps = resolve_ci(base, "Campaigns/Unfinished Business/MAPS.SLF");
        if (fs::is_regular_file(maps) && (gog_core || has_core(base))) return maps;
    }
    return {};
}

inline std::string save_stamp(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return {};
    // The engine and the existing export tool use this historical offset basis.
    std::uint64_t hash = 1469598103934665603ULL;
    char buffer[8192];
    while (input.read(buffer, sizeof buffer) || input.gcount())
        for (std::streamsize i = 0; i < input.gcount(); ++i)
            hash = (hash ^ static_cast<unsigned char>(buffer[i])) * 1099511628211ULL;
    if (input.bad()) return {};
    std::ostringstream result;
    result.imbue(std::locale::classic());
    result << std::hex << std::setfill('0') << std::setw(16) << hash;
    return result.str();
}

inline bool read_carryover(const fs::path& path, std::map<std::string, std::string>& header) {
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) return false;
    static const std::regex body(
        R"(format=1|run=\d+|items=[\da-fA-F]{16}|money=-?\d+|campaign=\S.*|completed=.*|itemname id=\d+ (?:cls|class)=\d+ name=.+|merc id=\d+ status=(?:alive|dead) imp=[01] rpc=[01] level=(?:[1-9]|10) stats=-?\d+(?:,-?\d+){10}(?:\s.*)?|item merc=\d+ slot=-?\d+ item=\d+ n=\d+ status=-?\d+ shots=-?\d+ ammo=\d+(?: attach=\S*)?|blob merc=\d+ ver=\d+ hex=(?:[\da-fA-F]{2})+)");
    std::ifstream input(path, std::ios::binary);
    bool format = false, items = false, merc = false;
    for (std::string line; std::getline(input, line);) {
        if (input.eof()) return false;
        if (line.compare(0, 3, "\xef\xbb\xbf") == 0) line.erase(0, 3);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (trim(line).empty()) continue;
        if (line.front() == '#') {
            const auto eq = line.find('=');
            if (!format && eq != std::string::npos)
                header[trim(std::string_view(line).substr(1, eq - 1))] = trim(line.substr(eq + 1));
            continue;
        }
        if ((!format && line != "format=1") || !std::regex_match(line, body)) return false;
        format = true;
        items |= line.compare(0, 6, "items=") == 0;
        merc |= line.compare(0, 5, "merc ") == 0;
    }
    if (input.bad() || !items || !merc) return false;
    const auto stamp = header.find("save");
    const auto parent = lower(path.parent_path().filename().u8string());
    const bool sidecar = lower(path.extension().u8string()) == ".ngp" &&
                         (parent == "savedgames" || parent.rfind("savedgames-", 0) == 0);
    if (stamp == header.end()) return !sidecar;
    auto name = path.stem();
    if (lower(name.extension().u8string()) != ".sav") name += ".sav";
    bool found = false;
    for (const auto& save : entries(path.parent_path())) {
        if (lower(save.filename().u8string()) != lower(name.u8string()) || !fs::is_regular_file(save))
            continue;
        const auto actual = save_stamp(save);
        if (actual.empty() || actual != lower(stamp->second)) return false;
        found = true;
    }
    return found;
}

inline std::string setting(const JsonValue& value) {
    if (const auto* b = std::get_if<bool>(&value.value)) return *b ? "true" : "false";
    if (const auto* n = std::get_if<JsonValue::Number>(&value.value)) return n->text;
    return value.string();
}
} // namespace detail

inline LauncherStatus load_status(const fs::path& game_dir, const fs::path& bin_dir,
                                  const std::string& lang, const fs::path& manifest_path,
                                  JsonValue* out_catalog = nullptr,
                                  const std::string& engine_variant = "auto") {
    using namespace detail;
    const auto root = normalized_dir(game_dir);
    const auto prefs = load_launcher_prefs(root);
    auto catalog = load_catalog(root, bin_dir, manifest_path);
    const auto handoff = active_handoff(root);
    IniFile ini(handoff);
    JsonValue json;
    if (fs::is_regular_file(handoff)) {
        auto bytes = read_file(handoff);
        if (bytes.compare(0, 3, "\xef\xbb\xbf") == 0) bytes.erase(0, 3);
        const auto content = trim(bytes);
        if (!content.empty() && content.front() == '{') json = JsonValue::parse(content);
    }
    const auto field = [&](const std::string& key) {
        return ini.get("Handoff", key).value_or(setting(json[key]));
    };
    const auto from = field("from");
    auto completed_text = field("completed");
    for (const auto& id : json["completed"].array()) completed_text += "," + id.string();
    for (auto& c : completed_text) if (c == ',' || c == ';') c = ' ';
    std::set<std::string> completed;
    std::istringstream completion(completed_text);
    for (std::string id; completion >> id;) {
        const auto flag = lower(id);
        if (flag == "1" || flag == "true" || flag == "yes") id = from;
        else if (flag == "0" || flag == "false" || flag == "no") continue;
        if (!id.empty()) completed.insert(id);
    }

    LauncherStatus result;
    for (const auto& id : completed) {
        if (!result.completed_csv.empty()) result.completed_csv += ',';
        result.completed_csv += id;
    }
    const auto data = resolve_ci(root, "Data");
    const bool classic = fs::is_regular_file(resolve_ci(data, "Data.slf")) &&
                         fs::is_regular_file(resolve_ci(data, "Maps.slf")) &&
                         (fs::is_regular_file(resolve_ci(data, "Ambient.slf")) ||
                          fs::is_regular_file(resolve_ci(data, "Anims.slf")));
    const bool ub = !ub_maps(root).empty();
    const bool ai_payload = has_payload(resolve_ci(root, "Data-PlusAI"));
    std::map<std::string, std::string> names;
    std::map<fs::path, std::string> profiles;
    for (const auto& entry : catalog["campaigns"].array()) {
        Campaign campaign{entry["id"].string(), entry["engine"].string(), entry["kind"].string(),
                          entry["name"].string(), entry["sectors_note"].string()};
        const auto engine = selected_engine(bin_dir, campaign.engine, lang, engine_variant, ai_payload);
        const bool plus_ai = engine.name != campaign.engine;
        campaign.save_count = count_campaign_saves(root, entry["profile_dir"].string(), plus_ai, lang);
        campaign.last_played = campaign.id == prefs.last_campaign && !prefs.last_campaign.empty();
        campaign.installed = !engine.binary.empty() && (engine.name == campaign.engine || ai_payload);
        for (const auto& base : entry["requires_base"].array())
            campaign.installed &= base.string() == "ja2-classic" ? classic :
                                  base.string() == "ja2-ub" && ub;
        for (const auto& layer : entry["mod_layers"].array())
            campaign.installed &= !required_layer(root, entry, layer.string()).empty();
        campaign.completed = completed.count(campaign.id) != 0;
        names[campaign.id] = campaign.name;
        const auto profile = entry["profile_dir"].string();
        if (!profile.empty()) {
            profiles[checked_path(root, profile)] = campaign.id;
            profiles[checked_path(root, profile + "_AI")] = campaign.id;
        }
        result.campaigns.push_back(std::move(campaign));
    }
    const auto next = field("recommended_next");
    const bool tracona = next == "tracona";
    const auto installed = [&](const std::string& id) {
        return std::any_of(result.campaigns.begin(), result.campaigns.end(), [&](const auto& entry) {
            return entry.id == id && entry.installed;
        });
    };
    for (const auto& id : {tracona ? std::string("tracona-expanded") : next,
                           tracona ? std::string("tracona-ub") : std::string{},
                           std::string("arulco-revisited")})
        if (installed(id)) { result.recommendation = id; break; }
    if (result.recommendation.empty())
        for (const auto& entry : result.campaigns)
            if (entry.installed) { result.recommendation = entry.id; break; }
    if (result.recommendation.empty()) result.recommendation = "arulco-revisited";
    result.recommendation_label = tracona || (!next.empty() && next == result.recommendation)
        ? "RECOMMENDED NEXT" : "RECOMMENDED";
    for (auto& entry : result.campaigns) entry.recommended = entry.id == result.recommendation;

    const auto has_field = [&](const std::string& key) {
        return ini.get("Handoff", key).has_value() || json.object().count(key) != 0;
    };
    const std::string export_key = has_field("export_path") ? "export_path" : "ngplus_file";
    const auto export_path = field(export_key);
    const bool empty_export = export_path.empty() && has_field(export_key);
    std::set<fs::path> seen;
    const auto add = [&](const fs::path& path, const std::string& kind, std::string label,
                         const std::string& campaign_id = {}) {
        std::error_code ec;
        const auto canonical = fs::canonical(path, ec);
        if (ec || seen.count(canonical)) return;
        std::map<std::string, std::string> header;
        if (!read_carryover(path, header)) return;
        if (kind == "save") {
            const auto id = header["campaign"].empty() ? campaign_id : header["campaign"];
            const auto name = names.count(id) ? names.at(id) : id;
            label = "Save: " + name + " - " +
                    (header["save_name"].empty() ? path.stem().u8string() : header["save_name"]);
            if (!header["day"].empty()) label += " (Day " + header["day"] + ")";
        } else if (!empty_export && result.ngplus_file.empty()) {
            result.ngplus_file = canonical.u8string();
        }
        for (auto& c : label) if (static_cast<unsigned char>(c) < 32 || c == 127) c = ' ';
        seen.insert(canonical);
        result.carryovers.push_back({kind, std::move(label), canonical.u8string()});
    };
    if (!export_path.empty()) {
        const bool chopper = field("source") == "chopper_extract";
        const auto name = names.count(from) ? names.at(from) : from.empty() ? "Unknown campaign" : from;
        add(root / fs::u8path(export_path), chopper ? "chopper" : "victory",
            (chopper ? "Chopper Extract (" : "Victory (") + name + ")");
    }
    profiles.emplace(resolve_ci(root, "Profiles/UserProfile_JA2113"), "ja2-113");
    for (const auto& profile : entries(resolve_ci(root, "Profiles")))
        if (fs::is_directory(profile)) profiles.emplace(profile, profile.filename().u8string());
    std::vector<std::tuple<fs::file_time_type, fs::path, std::string>> saves;
    std::set<fs::path> seen_folders;
    for (const auto& entry : profiles) {
        for (const auto& candidate : entries(entry.first)) {
            std::error_code dir_error;
            if (!fs::is_directory(candidate, dir_error)) continue;
            const auto name = lower(candidate.filename().u8string());
            if (name != "savedgames" && name.rfind("savedgames-", 0) != 0) continue;
            const auto directory = fs::canonical(candidate, dir_error);
            if (dir_error || !seen_folders.insert(directory).second) continue;
            for (const auto& save : entries(directory)) {
                std::error_code ec;
                if (lower(save.extension().u8string()) != ".ngp" || !fs::is_regular_file(save, ec)) continue;
                const auto time = fs::last_write_time(save, ec);
                if (!ec) saves.emplace_back(time, save, entry.second);
            }
        }
    }
    std::sort(saves.rbegin(), saves.rend());
    for (const auto& save : saves) add(std::get<1>(save), "save", {}, std::get<2>(save));
    add(resolve_ci(root, "Profiles/Shared/ngplus_extract.txt"), "chopper", "Chopper Extract");
    add(resolve_ci(root, "Profiles/Shared/ngplus_victory.txt"), "victory", "Campaign Victory");
    add(resolve_ci(root, "ngplus.txt"), "default", "Carried Squad (ngplus.txt)");
    const auto preferred = std::find_if(result.carryovers.begin(), result.carryovers.end(),
        [&](const auto& entry) { return entry.path == result.ngplus_file; });
    if (preferred != result.carryovers.end())
        std::rotate(result.carryovers.begin(), preferred, preferred + 1);
    result.loaded = true;
    if (out_catalog) *out_catalog = std::move(catalog);
    return result;
}

inline fs::path prepare_campaign(const fs::path& game_dir, const std::string& campaign_id,
                                 const JsonValue& catalog, bool plus_ai,
                                 const std::string& plus_ai_artillery = "balanced",
                                 const LauncherPrefs* prefs = nullptr) {
    using namespace detail;
    const auto& campaigns = catalog["campaigns"].array();
    const auto match = std::find_if(campaigns.begin(), campaigns.end(), [&](const JsonValue& entry) {
        return entry["id"].string() == campaign_id;
    });
    if (match == campaigns.end()) throw std::runtime_error("Unknown campaign: " + campaign_id);
    const auto& campaign = *match;
    const bool is_ub = campaign["engine"].string() == "ja2-ub";
    const auto root = normalized_dir(game_dir);
    const auto effective_prefs = prefs ? *prefs : load_launcher_prefs(root);
    const auto ai_layer = checked_path(root, "Data-PlusAI");
    const auto profile = destination(root, campaign["profile_dir"].string() + (plus_ai ? "_AI" : ""));
    const auto shared = destination(root, "Profiles/Shared");
    const auto pool = destination(shared, "UnifiedPool");
    const auto overrides = destination(shared, "FilteredLayers/" + campaign_id + "/base_overrides");
    const auto config = destination(root, "vfs_config.ja2n-" + campaign_id + ".ini");
    const auto ja2_ini = destination(root, "Ja2.ini");
    fs::create_directories(destination(profile, "SavedGames"));
    fs::create_directories(pool);

    const auto base_source = [&](const std::string& relative) -> fs::path {
        for (const auto* layer : {"Data-1.13", "Data"}) {
            const auto source = checked_path(root, std::string(layer) + "/" + relative);
            if (fs::is_regular_file(source)) return source;
        }
        return {};
    };
    const bool has_items = fs::is_regular_file(resolve_ci(pool, "TableData/Items/Items.xml"));
    for (const auto& entry : catalog["unified_pool_policy"]["pinned_paths"].array()) {
        const auto relative = entry.string();
        if (has_items && lower(relative).rfind("tabledata/items/", 0) == 0) continue;
        const auto target = destination(pool, relative);
        const auto source = base_source(relative);
        if (source.empty()) {
            fs::remove(target);
        } else if (!fs::exists(target) || !fs::equivalent(source, target)) {
            copy_atomic(source, target, true);
        }
    }

    std::vector<std::pair<std::string, fs::path>> replacements;
    for (const auto& entry : campaign["exclude_files"].array()) {
        const auto relative = entry.string();
        const auto source = base_source(relative);
        if (source.empty())
            throw std::runtime_error("Missing base replacement for excluded campaign file: " + relative);
        replacements.emplace_back(relative, source);
    }
    fs::remove_all(overrides);
    for (const auto& replacement : replacements)
        copy_atomic(replacement.second, destination(overrides, replacement.first));

    std::vector<std::string> overlays;
    for (const auto& entry : campaign["mod_layers"].array()) {
        const auto name = entry.string();
        const auto alternate = required_layer(root, campaign, name);
        overlays.push_back(alternate.empty() ? name : alternate);
    }
    for (const auto& entry : campaign["optional_layers"].array()) overlays.push_back(entry.string());

    std::vector<std::tuple<fs::path, std::string, std::string>> mounts;
    const auto add_archives = [&](const fs::path& directory, bool skip_maps = false) {
        for (const auto& path : entries(directory)) {
            if (lower(path.extension().u8string()) != ".slf" || !fs::is_regular_file(path)) continue;
            if (skip_maps && lower(path.filename().u8string()) == "maps.slf") continue;
            mounts.emplace_back(path, "LIBRARY", "");
        }
    };
    const auto data = resolve_ci(root, "Data");
    const auto ub = resolve_ci(root, "Data-UB");
    const auto ub_gog = resolve_ci(root, "Data-UB-GOG");
    const bool use_ub_gog = is_ub &&
        fs::is_regular_file(resolve_ci(ub_gog, "FACES.SLF")) &&
        fs::is_regular_file(resolve_ci(ub_gog, "TILESETS.SLF"));
    const auto archive_dir = use_ub_gog ? ub_gog : data;
    add_archives(archive_dir, is_ub && !use_ub_gog);

    const std::string ub_addon = "Data-UB/AddOns/Data-UB-1.13";
    std::vector<std::string> layers{"Data", "Data-1.13"};
    if (is_ub) {
        const auto maps = ub_maps(root);
        if (!maps.empty()) mounts.emplace_back(maps, "LIBRARY", "");
        add_archives(ub);
        if (use_ub_gog) layers.push_back("Data-UB-GOG");
        layers.insert(layers.end(), {"Data-UB", ub_addon});
    }
    layers.insert(layers.end(), overlays.begin(), overlays.end());

    std::set<fs::path> mounted;
    for (const auto& layer : layers) {
        const auto path = checked_path(root, layer);
        if (!fs::is_directory(path) || !mounted.insert(path).second) continue;
        fs::path fallback;
        std::vector<fs::path> scenarios;
        if (is_ub && std::find(overlays.begin(), overlays.end(), layer) != overlays.end()) {
            std::string selected;
            for (const auto& location : {path, path.parent_path()}) {
                const auto ini = resolve_ci(location, "Campaign.ini");
                if (!fs::is_regular_file(ini)) continue;
                selected = lower(IniFile(ini).get("Campaigns", "Current Campaign").value_or(""));
                if (selected.size() >= 2 && selected.front() == '"' && selected.back() == '"')
                    selected = selected.substr(1, selected.size() - 2);
                break;
            }
            std::vector<fs::path> vanilla;
            for (const auto& directory : entries(resolve_ci(path, "Campaigns"))) {
                if (!fs::is_directory(directory)) continue;
                const auto files = entries(directory);
                if (std::none_of(files.begin(), files.end(), [](const fs::path& file) {
                        return lower(file.extension().u8string()) == ".dat" && fs::is_regular_file(file);
                    })) continue;
                const auto name = lower(directory.filename().u8string());
                if (name == "unfinished business") vanilla.push_back(directory);
                else if (selected.empty() || selected == name) scenarios.push_back(directory);
            }
            if (vanilla.size() == 1) {
                if (selected == "unfinished business") scenarios = vanilla;
                else fallback = vanilla.front();
            }
        }
        if (!fallback.empty()) mounts.emplace_back(fallback, "DIRECTORY", "Maps");
        if (path != data && path != archive_dir && (!is_ub || path != ub)) add_archives(path);
        mounts.emplace_back(path, "DIRECTORY", "");
        if (scenarios.size() == 1) mounts.emplace_back(scenarios.front(), "DIRECTORY", "Maps");
    }
    const auto campaign_pool = checked_path(root, "Data-Unified-Pool-" + campaign_id);
    const bool has_campaign_pool = fs::is_directory(campaign_pool) &&
        fs::is_regular_file(resolve_ci(campaign_pool, "TableData/Items/Items.xml"));
    mounts.emplace_back(has_campaign_pool ? campaign_pool : pool, "DIRECTORY", "");
    if (!replacements.empty()) mounts.emplace_back(overrides, "DIRECTORY", "");
    if (plus_ai) {
        add_archives(ai_layer);
        mounts.emplace_back(ai_layer, "DIRECTORY", "");
    }

    const auto relative = [&](const fs::path& path) {
        return path.lexically_relative(root).generic_u8string();
    };
    std::ostringstream vfs;
    vfs << "[vfs_config]\r\nPROFILES = ";
    for (std::size_t index = 0; index < mounts.size(); ++index) vfs << "layer" << index << ", ";
    vfs << "user\r\n";
    for (std::size_t index = 0; index < mounts.size(); ++index) {
        const auto name = "layer" + std::to_string(index);
        const auto& [path, kind, mount_point] = mounts[index];
        vfs << "\r\n[PROFILE_" << name << "]\r\nNAME = " << name << "\r\nLOCATIONS = " << name
            << "\r\n\r\n[LOC_" << name << "]\r\nTYPE = " << kind << "\r\nPATH = " << relative(path)
            << "\r\nMOUNT_POINT = " << mount_point << "\r\n";
    }
    vfs << "\r\n[PROFILE_user]\r\nNAME = user\r\nLOCATIONS = uprof_root\r\nPROFILE_ROOT = "
        << relative(profile) << "\r\nWRITE = true\r\n\r\n[LOC_uprof_root]\r\nTYPE = DIRECTORY\r\n"
        << "PATH = \r\nMOUNT_POINT = \r\n";
    write_atomic(config, vfs.str());

    const auto seed_options = [&](const fs::path& target, const std::vector<std::string>& sources,
                                  const std::string& filename) {
        for (auto layer = sources.rbegin(); layer != sources.rend(); ++layer) {
            const auto source = checked_path(root, *layer + "/" + filename);
            if (fs::is_regular_file(source)) return source;
        }
        return target;
    };
    const auto& preset = catalog["unified_gameplay_preset"];
    for (const std::string filename : {"Ja2.ini", "Ja2_sp.ini", "Ja2_Options.INI", "Ja2_Settings.INI"}) {
        const auto target = filename == "Ja2.ini" ? ja2_ini : destination(profile, filename);
        if (filename == "Ja2_Settings.INI" && fs::exists(target)) continue;
        const auto seed = filename == "Ja2_Options.INI" && !fs::exists(target)
            ? seed_options(target, layers, filename) : target;
        IniFile ini(seed);
        if (filename == "Ja2.ini") {
            set_native_ini_prefs(ini, effective_prefs);
        }
        if (filename == "Ja2_Options.INI" && plus_ai) {
            const auto plus_ai_ini = checked_path(root, "Data-PlusAI/Ja2_Options.INI");
            if (fs::is_regular_file(plus_ai_ini)) ini.merge(IniFile(plus_ai_ini));
        }
        for (const auto& section : preset[filename].object()) {
            for (const auto& key : section.second.object()) {
                if (filename == "Ja2.ini" && lower(section.first) == "native" &&
                    ini.get(section.first, key.first)) continue;
                ini.set(section.first, key.first, setting(key.second));
            }
        }
        if (filename == "Ja2.ini") ini.set("Ja2 Settings", "VFS_CONFIG_INI", relative(config));
        ini.save(target);
    }

    if (plus_ai) {
        const std::string filename = "Skills_Settings.INI";
        const auto plus_ai_ini = resolve_ci(ai_layer, filename);
        const auto target = destination(profile, filename);
        const auto snapshot = destination(profile, ".ja2n-plusai-skills.ini");
        const auto pending_profile = destination(profile, ".ja2n-plusai-profile.pending");
        const auto journal = destination(profile, ".ja2n-plusai-skills.pending");
        // Publishing the directory marks the staged pair ready. Replay consumes profile, then snapshot.
        const auto commit = [&]() {
            if (fs::is_regular_file(journal)) {
                if (!fs::is_regular_file(pending_profile))
                    throw std::runtime_error("Missing legacy skills profile: " + pending_profile.u8string());
                write_atomic(target, read_file(pending_profile));
                write_atomic(snapshot, read_file(journal));
                sync_skills_path(target);
                sync_skills_path(snapshot);
                sync_skills_path(profile);
                fs::remove(journal);
                sync_skills_path(profile);
                fs::remove(pending_profile);
                return;
            }
            if (!fs::is_directory(journal))
                throw std::runtime_error("Invalid skills transaction: " + journal.u8string());
            for (const auto& dest : {target, snapshot}) {
                const auto staged = destination(journal, dest.filename().u8string());
                if (!fs::exists(staged)) continue;
                if (!fs::is_regular_file(staged))
                    throw std::runtime_error("Invalid staged skills file: " + staged.u8string());
                replace_file(staged, dest);
                sync_skills_path(profile);
                sync_skills_path(journal);
            }
            if (!fs::is_empty(journal))
                throw std::runtime_error("Unexpected files in skills transaction: " + journal.u8string());
            fs::remove(journal);
            sync_skills_path(profile);
        };
        if (fs::exists(journal)) commit();
        const auto seed = seed_options(target, layers, filename);
        const IniFile campaign_ini(seed == target ? fs::path{} : seed);
        const bool existing = fs::is_regular_file(target);
        IniFile ini(existing ? target : seed);
        const IniFile previous(snapshot);
        IniFile source(fs::is_regular_file(plus_ai_ini) ? plus_ai_ini : fs::path{});
        const bool full = lower(plus_ai_artillery) == "full";
        source.set("Radio Operator", "RADIO_OPERATOR_ARTILLERY", "TRUE");
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY", full ? "TRUE" : "FALSE");
        source.set("Radio Operator", "RADIO_OPERATOR_ARTILLERY_DISTRIBUTED_OVER_TURNS", "TRUE");
        source.set("Radio Operator", "RADIO_OPERATOR_ARTILLERY_SECTOR_FREQUENCY", full ? "60" : "240");
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MORTARS", full ? "4" : "2");
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_WAVES", full ? "3" : "1");
        source.set("Radio Operator", "RADIO_OPERATOR_SAM_ARTILLERY_MIN_PROGRESS", full ? "20" : "50");
        IniFile defaults;
        defaults.merge(source);
        if (existing) {
            source.for_each_setting([&](const std::string& section, const std::string& key) {
                const auto current = ini.get(section, key);
                auto old_base = previous.get(section, key);
                if (!old_base) old_base = campaign_ini.get(section, key);
                if (current && current != old_base) {
                    if (old_base) defaults.set(section, key, *old_base);
                    else defaults.erase(section, key);
                }
            });
        }
        const IniFile empty;
        ini.merge(source, existing ? &previous : &empty, &campaign_ini);
        ini.restore_retired(source, previous, campaign_ini);
        StagedFile stage(journal);
        const auto directory = stage.file();
        fs::create_directory(directory);
        ini.save(directory / target.filename());
        defaults.save(directory / snapshot.filename());
        sync_skills_path(directory / target.filename());
        sync_skills_path(directory / snapshot.filename());
        sync_skills_path(directory);
        replace_file(directory, journal);
        sync_skills_path(profile);
        commit();
    }

    if (is_ub) {
        const std::string filename = "UB_Options.ini";
        const auto target = destination(profile, filename);
        const auto seed = seed_options(target, {"Data-UB", ub_addon}, filename);
        IniFile ini(seed);
        if (seed != target && fs::is_regular_file(target)) ini.merge(IniFile(target));
        std::set<fs::path> merged;
        for (const auto& layer : overlays) {
            if (lower(layer) == "data-ub" || lower(layer) == lower(ub_addon)) continue;
            const auto source = checked_path(root, layer + "/" + filename);
            if (fs::is_regular_file(source) && merged.insert(source).second) ini.merge(IniFile(source));
        }
        if (plus_ai) {
            const auto source = resolve_ci(ai_layer, filename);
            if (fs::is_regular_file(source)) ini.merge(IniFile(source));
        }
        for (const auto& section : preset[filename].object())
            for (const auto& key : section.second.object())
                ini.set(section.first, key.first, setting(key.second));
        for (const auto& key : campaign["ub_options_overrides"].object()) {
            const auto section = catalog["ub_option_sections"][key.first].string();
            ini.set(section, key.first, setting(key.second));
        }
        ini.save(target);
    }
    return config;
}

inline int run_campaign_once(const fs::path& game_dir, const fs::path& bin_dir,
                             const std::string& campaign_id, const std::string& ngplus_path,
                             const std::string& lang, const JsonValue& catalog, bool dry_run,
                             bool& handoff_changed, const std::string& engine_variant = "auto",
                             const std::string& plus_ai_artillery = "balanced",
                             std::optional<LauncherPrefs> prefs = std::nullopt,
                             bool pad_mapper = false) {
    using namespace detail;
    handoff_changed = false;
    const auto& campaign = find_campaign(catalog, campaign_id);
    const auto base_engine = campaign["engine"].string();
    const auto root = normalized_dir(game_dir);
    const auto binaries = bin_dir.empty() ? fs::path{} : normalized_dir(bin_dir);
    const bool ai_payload = has_payload(resolve_ci(root, "Data-PlusAI"));
    auto engine = selected_engine(binaries, base_engine, lang, engine_variant, ai_payload);
    const bool plus_ai = engine.name != base_engine;
    auto binary = std::move(engine.binary);
    if (binary.empty()) {
        if (!dry_run) throw std::runtime_error("Engine binary not found for " + campaign_id);
        binary = checked_path(binaries, engine.name + "-" + lower(lang) + engine_suffix);
    }
    std::vector<std::string> command{binary.u8string(), "--campaign-id", campaign_id};
    if (pad_mapper) command = {binary.u8string(), "--pad-mapper"};
    if (!pad_mapper && !ngplus_path.empty()) {
        const auto import_path = fs::absolute(fs::u8path(ngplus_path));
        std::map<std::string, std::string> header;
        if (!dry_run && !read_carryover(import_path, header))
            throw std::runtime_error("Selected carry-over is stale or invalid: " + import_path.u8string());
        command.insert(command.end(), {"--ngplus-import", import_path.u8string()});
    }
    if (dry_run) {
        for (std::size_t i = 0; i < command.size(); ++i)
            std::cout << (i == 0 ? "" : " ") << command[i];
        std::cout << '\n';
        return 0;
    }

    if (plus_ai && !ai_payload) throw std::runtime_error("Missing required data: Data-PlusAI");
    if (!prefs) prefs = load_launcher_prefs(root);
    const auto lock_path = destination(root, ".ja2n-launch.lock");
#ifdef _WIN32
    struct LaunchLock {
        HANDLE handle;
        ~LaunchLock() { if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle); }
    } lock{CreateFileW(lock_path.c_str(), GENERIC_READ | GENERIC_WRITE,
                       FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                       FILE_ATTRIBUTE_NORMAL, nullptr)};
    OVERLAPPED region{};
    if (lock.handle == INVALID_HANDLE_VALUE ||
        !LockFileEx(lock.handle, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY,
                    0, 1, 0, &region))
        throw std::runtime_error("Cannot acquire campaign launch lock");
#else
    struct LaunchLock {
        int fd;
        ~LaunchLock() { if (fd >= 0) ::close(fd); }
    } lock{::open(lock_path.c_str(), O_CREAT | O_RDWR | O_CLOEXEC | O_NOFOLLOW, 0666)};
    if (lock.fd < 0 || ::flock(lock.fd, LOCK_EX | LOCK_NB) != 0)
        throw std::runtime_error("Cannot acquire campaign launch lock");
#endif

    struct IniBackup {
        fs::path ini, backup;
        bool active = false;
        void restore() {
            if (fs::is_directory(backup)) {
                fs::remove(ini);
                fs::remove(backup);
            } else {
                replace_file(backup, ini);
            }
            active = false;
        }
        ~IniBackup() {
            if (active) {
                try { restore(); } catch (...) { /* Retry recovery on the next launch. */ }
            }
        }
    } backup{destination(root, "Ja2.ini"), destination(root, ".ja2n-ja2ini.bak")};
    if (fs::exists(backup.backup)) backup.restore();
    if (fs::exists(backup.ini)) copy_atomic(backup.ini, backup.backup);
    else fs::create_directory(backup.backup);
    backup.active = true;

    prepare_campaign(root, campaign_id, catalog, plus_ai, plus_ai_artillery,
                     prefs ? &*prefs : nullptr);
    const auto handoff = resolve_ci(root, handoff_file);
    const auto snapshot = [&]() {
        const auto read = [&](const char* name) -> std::optional<std::string> {
            const auto path = resolve_ci(root, name);
            if (fs::is_regular_file(path)) return read_file(path);
            return std::nullopt;
        };
        return std::make_pair(read(handoff_file), read(legacy_handoff_file));
    };
    const auto before = snapshot();
    int rc;
#ifdef _WIN32
    auto command_line = windows_command_line(command);

    struct Environment {
        LPWCH block = GetEnvironmentStringsW();
        ~Environment() { if (block) FreeEnvironmentStringsW(block); }
    } inherited;
    if (!inherited.block) throw std::runtime_error("Cannot read process environment");
    struct EnvironmentLess {
        bool operator()(const std::wstring& a, const std::wstring& b) const {
            return _wcsicmp(a.c_str(), b.c_str()) < 0;
        }
    };
    std::map<std::wstring, std::wstring, EnvironmentLess> environment;
    for (const wchar_t* entry = inherited.block; *entry;) {
        const std::wstring value(entry);
        const auto equal = value.find('=', 1);
        environment[value.substr(0, equal)] = value;
        entry += value.size() + 1;
    }
    environment[L"JA2N_CAMPAIGN_ID"] = L"JA2N_CAMPAIGN_ID=" + fs::u8path(campaign_id).native();
    environment[L"JA2N_HANDOFF_PATH"] = L"JA2N_HANDOFF_PATH=" + handoff.native();
    environment[L"JA2N_CAMPAIGN_HANDOFF"] = L"JA2N_CAMPAIGN_HANDOFF=" + handoff.native();
    std::wstring environment_block;
    for (const auto& entry : environment) {
        environment_block += entry.second;
        environment_block += '\0';
    }
    environment_block += '\0';

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(binary.c_str(), command_line.data(), nullptr, nullptr, FALSE,
                        CREATE_UNICODE_ENVIRONMENT, environment_block.data(), root.c_str(),
                        &startup, &process))
        throw std::runtime_error("Cannot start engine: " + command.front());
    CloseHandle(process.hThread);
    DWORD code = 0;
    const bool exited = WaitForSingleObject(process.hProcess, INFINITE) == WAIT_OBJECT_0 &&
                        GetExitCodeProcess(process.hProcess, &code);
    CloseHandle(process.hProcess);
    if (!exited) throw std::runtime_error("Cannot wait for engine: " + command.front());
    rc = static_cast<int>(code);
#else
    const auto handoff_string = handoff.string();
    std::vector<char*> argv;
    for (auto& argument : command) argv.push_back(argument.data());
    argv.push_back(nullptr);
    const auto pid = ::fork();
    if (pid < 0) throw std::runtime_error("Cannot fork engine process");
    if (pid == 0) {
        if (::chdir(root.c_str()) != 0 ||
            ::setenv("JA2N_CAMPAIGN_ID", campaign_id.c_str(), 1) != 0 ||
            ::setenv("JA2N_HANDOFF_PATH", handoff_string.c_str(), 1) != 0 ||
            ::setenv("JA2N_CAMPAIGN_HANDOFF", handoff_string.c_str(), 1) != 0)
            ::_exit(126);
        ::execv(binary.c_str(), argv.data());
        ::_exit(errno == ENOENT ? 127 : 126);
    }
    int status;
    pid_t waited;
    do { waited = ::waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
    if (waited < 0) throw std::runtime_error("Cannot wait for engine: " + command.front());
    rc = WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
#endif
    const auto after = snapshot();
    backup.restore();
    const auto& before_active = before.first ? before.first : before.second;
    const auto& after_active = after.first ? after.first : after.second;
    handoff_changed = rc == 0 && after_active && !after_active->empty() &&
        (after.first.has_value() != before.first.has_value() || after_active != before_active);
    return rc;
}

}  // namespace ja2n_launcher

#endif
