// Modified 2026-12-15 by the JA2 Native Port contributors: create shared profile directories before persisting Field Web data.
/* JA2 Native Port daily Field Web publication journal. */
#include "FieldWebDailyStore.h"

#include <algorithm>
#include <cerrno>
#include <fstream>
#include <sstream>
#include <tuple>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <dirent.h>
#endif

// Keep the journal independent of the SDL declarations in pad.h.
namespace ja2n_pad {
bool write_file_atomic(const std::string& path, const std::string& data);
}

namespace ja2n_field_web {

bool write_shared_profile(const std::string& path, const std::string& data)
{
    const auto file = path.find_last_of("/\\");
    if (file != std::string::npos) {
        const auto shared = path.substr(0, file);
        const auto profiles = shared.substr(0, shared.find_last_of("/\\"));
        const auto is_component = [](const std::string& path, const char* name) {
            auto component = path.substr(path.find_last_of("/\\") + 1);
            for (auto& ch : component)
                if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
            return component == name;
        };
        if (is_component(shared, "shared") && is_component(profiles, "profiles")) {
            for (const auto* dir : {&profiles, &shared}) {
#ifdef _WIN32
                if (_mkdir(dir->c_str()) != 0 && errno != EEXIST) return false;
#else
                if (mkdir(dir->c_str(), 0755) != 0 && errno != EEXIST) return false;
#endif
            }
        }
    }
    return ja2n_pad::write_file_atomic(path, data);
}

namespace {

// Header: magic/version, start minute (u32), count (u32).
// Entry: minute (u32), thread (u32), content (u16), speaker (u16), step (u8).
constexpr char journal_magic[] = "JA2FDLY1";
constexpr char reaction_journal_magic[] = "JA2FDLY2";
constexpr char contextual_journal_magic[] = "JA2FDLY3";
constexpr std::size_t magic_size = sizeof(journal_magic) - 1;
constexpr std::size_t header_size = magic_size + 8;
constexpr std::size_t post_size = 13;
constexpr std::size_t max_posts = 32768;
constexpr char read_magic[] = "JA2FRED1";
constexpr std::size_t read_header_size = sizeof(read_magic) - 1 + 4;
constexpr std::size_t max_read_posts = 2 * max_posts;
constexpr std::uint8_t historical_step = 255;

std::string feed_prefix(std::uint64_t campaign)
{
    std::ostringstream name;
    name << "field-web-feed-" << std::hex << campaign << '-';
    return name.str();
}

bool valid_feed_key(const std::string& key)
{
    return !key.empty() && key.size() <= 16 && key.front() != '0' &&
        key.find_first_not_of("0123456789abcdef") == std::string::npos;
}

enum class FileState { present, missing, invalid };

FileState journal_file_state(const std::string& path)
{
    struct stat status;
#ifdef _WIN32
    const int result = stat(path.c_str(), &status);
#else
    const int result = lstat(path.c_str(), &status);
#endif
    if (result != 0)
        return errno == ENOENT ? FileState::missing : FileState::invalid;
    return (status.st_mode & S_IFMT) == S_IFREG ? FileState::present : FileState::invalid;
}

void append_little_endian(std::string& data, std::uint32_t value, unsigned width)
{
    for (unsigned index = 0; index < width; ++index)
        data.push_back(static_cast<char>((value >> (index * 8)) & 0xff));
}

std::uint32_t read_little_endian(const char* bytes, unsigned width)
{
    std::uint32_t value = 0;
    for (unsigned index = 0; index < width; ++index)
        value |= static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[index])) << (index * 8);
    return value;
}

void append_post(std::string& data, const DailyPost& post)
{
    append_little_endian(data, post.minute, 4);
    append_little_endian(data, post.thread, 4);
    append_little_endian(data, post.content, 2);
    append_little_endian(data, post.speaker, 2);
    append_little_endian(data, post.step, 1);
}

DailyPost read_post(const char* data)
{
    return {
        read_little_endian(data, 4), read_little_endian(data + 4, 4),
        static_cast<std::uint16_t>(read_little_endian(data + 8, 2)),
        static_cast<std::uint16_t>(read_little_endian(data + 10, 2)),
        static_cast<std::uint8_t>(data[12])
    };
}

std::string read_bytes(const std::string& path, std::size_t minimum, std::size_t maximum)
{
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    const auto length = input.tellg();
    if (length < static_cast<std::streamoff>(minimum) || length > static_cast<std::streamoff>(maximum))
        return {};
    std::string data(static_cast<std::size_t>(length), '\0');
    input.seekg(0);
    if (!input.read(&data[0], static_cast<std::streamsize>(data.size())) ||
        input.peek() != std::char_traits<char>::eof() || input.bad())
        return {};
    return data;
}

auto find_minute(const std::vector<DailyPost>& posts, std::uint32_t minute)
{
    return std::lower_bound(posts.begin(), posts.end(), minute,
        [](const DailyPost& post, std::uint32_t target) { return post.minute < target; });
}

bool matches_root(const DailyPost& root, const DailyPost& reply)
{
    return root.step == 0 && root.minute == reply.thread && root.content == reply.content;
}

bool same_message(const DailyPost& left, const DailyPost& right)
{
    return left.minute == right.minute && left.thread == right.thread &&
        left.content == right.content && left.step == right.step;
}

bool same_post(const DailyPost& left, const DailyPost& right)
{
    return same_message(left, right) && left.speaker == right.speaker;
}

bool read_post_less(const DailyPost& left, const DailyPost& right)
{
    return std::tie(left.thread, left.content, left.step, left.minute, left.speaker) <
        std::tie(right.thread, right.content, right.step, right.minute, right.speaker);
}

bool follows_thread(const std::vector<DailyPost>& posts, const DailyPost& post)
{
    if (!post.step) return true;
    const auto root = find_minute(posts, post.thread);
    if (root == posts.end() || !matches_root(*root, post)) return false;
    const auto target = reaction_target_mask(post.step);
    const auto last = std::find_if(posts.rbegin(), posts.rend(), [&](const DailyPost& row) {
        return row.thread == post.thread && reaction_target_mask(row.step) == target;
    });
    if (target) return last == posts.rend();
    return last != posts.rend() && last->step + 1 == post.step;
}

bool write_journal(const std::string& path, std::uint32_t start,
                   const std::vector<DailyPost>& posts)
{
    std::string data;
    data.reserve(header_size + post_size * posts.size());
    const char* magic = journal_magic;
    for (const auto& post : posts) {
        if (is_contextual_reaction(post.step)) {
            magic = contextual_journal_magic;
            break;
        }
        if (is_reaction_step(post.step)) magic = reaction_journal_magic;
    }
    data.append(magic, magic_size);
    append_little_endian(data, start, 4);
    append_little_endian(data, static_cast<std::uint32_t>(posts.size()), 4);
    for (const auto& post : posts)
        append_post(data, post);
    return write_shared_profile(path, data);
}

bool read_journal(const std::string& path, std::uint32_t& start, std::vector<DailyPost>& posts)
{
    const auto data = read_bytes(path, header_size, header_size + max_posts * post_size);
    if (data.size() < header_size) return false;
    const bool contextual = data.compare(0, magic_size, contextual_journal_magic) == 0;
    const bool reactions = contextual || data.compare(0, magic_size, reaction_journal_magic) == 0;
    if (!reactions && data.compare(0, magic_size, journal_magic) != 0)
        return false;

    start = read_little_endian(data.data() + magic_size, 4);
    const auto count = read_little_endian(data.data() + magic_size + 4, 4);
    if (count > max_posts || data.size() != header_size + post_size * count)
        return false;

    posts.reserve(count);
    std::vector<std::uint8_t> next_step(count, 1);
    std::vector<std::uint16_t> reacted(reactions ? count : 0, 0);
    for (std::size_t index = 0; index < count; ++index) {
        const auto post = read_post(data.data() + header_size + post_size * index);
        if (!daily_post_valid(post) || post.minute < start ||
            (!posts.empty() && posts.back().minute >= post.minute))
            return false;
        if (post.step) {
            const auto root = find_minute(posts, post.thread);
            if (root == posts.end() || !matches_root(*root, post))
                return false;
            const auto root_index = root - posts.cbegin();
            if (is_reaction_step(post.step)) {
                const auto target = reaction_target_mask(post.step);
                if (!reactions || (!contextual && is_contextual_reaction(post.step)) ||
                    (reacted[root_index] & target)) return false;
                reacted[root_index] |= target;
            } else {
                auto& step = next_step[root_index];
                if (step != post.step) return false;
                ++step;
            }
        }
        posts.push_back(post);
    }
    return true;
}
} // namespace

bool daily_post_valid(const DailyPost& post)
{
    if (post.step == 0)
        return post.thread == post.minute;
    return (post.step <= 3 || is_reaction_step(post.step)) && post.thread < post.minute;
}

std::string daily_feed_name(std::uint64_t campaign, std::uint64_t run, std::uint64_t branch)
{
    std::ostringstream name;
    name << feed_prefix(campaign) << std::hex << run;
    if (branch) name << '-' << branch;
    name << ".bin";
    return name.str();
}

std::string daily_read_name(std::uint64_t campaign, std::uint64_t run)
{
    std::ostringstream name;
    name << "field-web-read-" << std::hex << campaign << '-' << run << ".bin";
    return name.str();
}

std::map<std::uint16_t, std::uint8_t> other_daily_steps(
    const std::string& directory, std::uint64_t campaign, std::uint64_t run)
{
    std::map<std::uint16_t, std::uint8_t> seen;
    if (directory.empty()) return seen;
    const auto prefix = feed_prefix(campaign);
    std::ostringstream current;
    current << std::hex << run;
    const auto current_run = current.str();
    const auto read_feed = [&](const std::string& name) {
        constexpr std::size_t suffix_size = 4;
        if (name.size() <= prefix.size() + suffix_size || name.compare(0, prefix.size(), prefix) != 0 ||
            name.compare(name.size() - suffix_size, suffix_size, ".bin") != 0)
            return;
        const auto keys = name.substr(prefix.size(), name.size() - prefix.size() - suffix_size);
        const auto separator = keys.find('-');
        const auto other_run = keys.substr(0, separator);
        if (other_run == current_run || !valid_feed_key(other_run) ||
            (separator != std::string::npos && !valid_feed_key(keys.substr(separator + 1))))
            return;
        const auto path = directory + '/' + name;
        std::uint32_t start = 0;
        std::vector<DailyPost> posts;
        if (journal_file_state(path) != FileState::present || !read_journal(path, start, posts)) return;
        for (const auto& post : posts)
            if (post.step <= 3) seen[post.content] |= 1u << post.step;
    };

#ifdef _WIN32
    struct _finddata_t entry;
    const auto feed_pattern = directory + '/' + prefix + "*.bin";
    const auto handle = _findfirst(feed_pattern.c_str(), &entry);
    if (handle != -1) {
        do { read_feed(entry.name); } while (_findnext(handle, &entry) == 0);
        _findclose(handle);
    }
#else
    if (auto* handle = opendir(directory.c_str())) {
        while (const auto* entry = readdir(handle)) read_feed(entry->d_name);
        closedir(handle);
    }
#endif
    return seen;
}

bool DailyJournal::load(const std::string& path, std::uint32_t fallback_start)
{
    path_.clear();
    start_ = 0;
    posts_.clear();
    if (path.empty())
        return false;

    auto stored_start = fallback_start;
    std::vector<DailyPost> stored_posts;
    switch (journal_file_state(path)) {
    case FileState::present:
        if (!read_journal(path, stored_start, stored_posts))
            return false;
        break;
    case FileState::missing:
        if (!write_journal(path, stored_start, stored_posts))
            return false;
        break;
    case FileState::invalid:
        return false;
    }
    path_ = path;
    start_ = stored_start;
    posts_.swap(stored_posts);
    return true;
}

bool DailyJournal::publish(DailyPost post)
{
    if (path_.empty() || !daily_post_valid(post) || post.minute < start_)
        return false;

    const auto same_minute = find_minute(posts_, post.minute);
    if (same_minute != posts_.end())
        return same_post(*same_minute, post);
    if (posts_.size() == max_posts || !follows_thread(posts_, post))
        return false;

    posts_.push_back(post);
    if (write_journal(path_, start_, posts_))
        return true;
    posts_.pop_back();
    return false;
}

bool DailyJournal::fork_at(const std::string& path, DailyPost replacement)
{
    if (path_.empty() || path.empty() || path_ == path)
        return false;
    const auto existing = find_minute(posts_, replacement.minute);
    if (existing == posts_.end() || existing->minute != replacement.minute ||
        !daily_post_valid(replacement) || same_post(*existing, replacement))
        return false;

    std::vector<DailyPost> alternate(posts_.cbegin(), existing);
    if (!follows_thread(alternate, replacement)) return false;
    alternate.push_back(replacement);
    switch (journal_file_state(path)) {
    case FileState::present: {
        std::uint32_t start = 0;
        std::vector<DailyPost> saved;
        if (!read_journal(path, start, saved) || start != start_ || alternate.size() > saved.size() ||
            !std::equal(alternate.begin(), alternate.end(), saved.begin(), same_post))
            return false;
        alternate.swap(saved);
        break;
    }
    case FileState::missing:
        if (!write_journal(path, start_, alternate))
            return false;
        break;
    case FileState::invalid:
        return false;
    }
    path_ = path;
    posts_.swap(alternate);
    return true;
}

bool DailyReadHistory::load(const std::string& path)
{
    path_.clear();
    posts_.clear();
    if (path.empty()) return false;
    const auto state = journal_file_state(path);
    if (state == FileState::invalid) return false;
    if (state == FileState::present) {
        const auto data = read_bytes(path, read_header_size, read_header_size + max_read_posts * post_size);
        constexpr auto magic = sizeof(read_magic) - 1;
        if (data.size() < read_header_size || data.compare(0, magic, read_magic) != 0) return false;
        const auto count = read_little_endian(data.data() + magic, 4);
        if (count > max_read_posts || data.size() != read_header_size + count * post_size) return false;
        std::vector<DailyPost> entries;
        entries.reserve(count);
        for (std::size_t index = 0; index < count; ++index) {
            const auto post = read_post(data.data() + read_header_size + index * post_size);
            const bool valid = post.step == historical_step ? post.minute == post.thread : daily_post_valid(post);
            if (!valid || (!entries.empty() && !read_post_less(entries.back(), post))) return false;
            entries.push_back(post);
        }
        posts_.swap(entries);
    }
    path_ = path;
    return true;
}

bool DailyReadHistory::contains(DailyPost post, bool historical) const
{
    if (historical && post.step) return false;
    if (historical) post.step = historical_step;
    const auto row = std::lower_bound(posts_.begin(), posts_.end(), post, read_post_less);
    return row != posts_.end() && same_post(*row, post);
}

bool DailyReadHistory::contains_version(DailyPost post, bool historical) const
{
    if (historical && post.step) return false;
    if (historical) post.step = historical_step;
    post.minute = 0;
    post.speaker = 0;
    const auto row = std::lower_bound(posts_.begin(), posts_.end(), post, read_post_less);
    return row != posts_.end() && row->thread == post.thread && row->content == post.content && row->step == post.step;
}

bool DailyReadHistory::mark(DailyPost post, bool historical)
{
    if (path_.empty() || !daily_post_valid(post) || (historical && post.step)) return false;
    if (historical) post.step = historical_step;
    const auto row = std::lower_bound(posts_.cbegin(), posts_.cend(), post, read_post_less);
    if (row != posts_.cend() && same_post(*row, post)) return true;
    if (posts_.size() == max_read_posts) return false;
    const auto added = posts_.insert(row, post);
    std::string data;
    data.reserve(read_header_size + posts_.size() * post_size);
    data.append(read_magic, sizeof(read_magic) - 1);
    append_little_endian(data, static_cast<std::uint32_t>(posts_.size()), 4);
    for (const auto& entry : posts_) append_post(data, entry);
    if (write_shared_profile(path_, data)) return true;
    posts_.erase(added);
    return false;
}

} // namespace ja2n_field_web
