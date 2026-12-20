#include "FieldWebDailyStore.h"

#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <string>
#include <vector>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

using ja2n_field_web::DailyJournal;
using ja2n_field_web::DailyPost;

namespace {
bool fail_write = false;
std::size_t writes = 0;

struct TempDir {
    std::string path;
    std::vector<std::string> files;

    TempDir()
    {
        const char* parent = std::getenv("TMPDIR");
        if (!parent || !*parent)
            parent = std::getenv("TEMP");
        path = std::string(parent && *parent ? parent : ".") + "/ja2-field-web-daily-" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
#ifdef _WIN32
        assert(_mkdir(path.c_str()) == 0);
#else
        assert(mkdir(path.c_str(), 0700) == 0);
#endif
    }

    ~TempDir()
    {
        for (const auto& file : files)
            std::remove(file.c_str());
#ifdef _WIN32
        _rmdir(path.c_str());
#else
        rmdir(path.c_str());
#endif
    }

    std::string file(const char* name)
    {
        files.push_back(path + "/" + name);
        return files.back();
    }
};

std::string contents(const std::string& path)
{
    std::ifstream input(path, std::ios::binary);
    assert(input);
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

void write_fixture(const std::string& path, const std::string& data)
{
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    assert(output.write(data.data(), data.size()));
    output.close();
    assert(output);
}

void compare_post(const DailyPost& post, const DailyPost& expected)
{
    assert(post.minute == expected.minute && post.thread == expected.thread);
    assert(post.content == expected.content && post.speaker == expected.speaker);
    assert(post.step == expected.step);
}

void test_start_and_replay(const std::string& path)
{
    DailyJournal journal;
    assert(!journal.publish({201, 201, 3, 0, 0}));
    assert(journal.load(path, 200));
    assert(journal.start() == 200);
    assert(journal.posts().empty());

    DailyJournal loaded_empty;
    assert(loaded_empty.load(path, 301));
    assert(loaded_empty.start() == 200);
    assert(loaded_empty.posts().empty());

    const DailyPost root{201, 201, 3, 0, 0};
    const DailyPost unrelated{210, 210, 9, 17, 0};
    const DailyPost reply{222, 201, 3, 10, 1};
    assert(journal.publish(root));
    assert(journal.publish(unrelated));
    assert(journal.publish(reply));

    DailyJournal loaded;
    assert(loaded.load(path, 304));
    assert(loaded.start() == 200);
    assert(loaded.posts().size() == 3);
    compare_post(loaded.posts()[0], root);
    compare_post(loaded.posts()[1], unrelated);
    compare_post(loaded.posts()[2], reply);

    const auto writes_before_retry = writes;
    assert(loaded.publish(root));
    assert(loaded.publish(reply));
    assert(!loaded.publish({201, 201, 3, 2, 0}));
    assert(!loaded.publish({221, 221, 18, 19, 0}));
    assert(loaded.posts().size() == 3);
    assert(writes == writes_before_retry);
}

void test_invalid_threads_and_failed_write(const std::string& path)
{
    DailyJournal journal;
    assert(journal.load(path, 7));
    assert(!journal.publish({6, 6, 3, 11, 0}));
    assert(!journal.publish({9, 8, 3, 11, 0}));
    assert(!journal.publish({9, 8, 3, 11, 1}));
    assert(!journal.publish({9, 9, 3, 11, 4}));
    assert(journal.publish({9, 9, 3, 11, 0}));
    assert(!journal.publish({10, 9, 5, 0, 1}));
    assert(!journal.publish({10, 9, 3, 0, 2}));
    assert(journal.publish({10, 9, 3, 0, 1}));
    assert(!journal.publish({11, 9, 3, 1, 1}));
    assert(journal.publish({11, 9, 3, 1, 2}));
    const auto unchanged = contents(path);
    fail_write = true;
    assert(!journal.publish({12, 9, 3, 22, 3}));
    assert(journal.posts().size() == 3);
    assert(contents(path) == unchanged);
    fail_write = false;
    assert(journal.publish({12, 9, 3, 22, 3}));
    assert(journal.posts().size() == 4);
}

void test_replay_with_a_different_author(const std::string& original, const std::string& alternate)
{
    const DailyPost earlier{201, 201, 3, 35, 0};
    const DailyPost reply{222, 201, 3, 17, 1};
    const DailyPost later{230, 230, 4, 17, 0};
    const DailyPost replacement{222, 201, 3, 31, 1};
    DailyJournal journal;
    assert(journal.load(original, 200));
    assert(journal.publish(earlier));
    assert(journal.publish(reply));
    assert(journal.publish(later));
    const auto original_data = contents(original);
    assert(!journal.fork_at(original, replacement));
    assert(!journal.fork_at(alternate, {222, 201, 9, 31, 1}));

    fail_write = true;
    assert(!journal.fork_at(alternate, replacement));
    fail_write = false;
    assert(contents(original) == original_data);
    compare_post(journal.posts()[1], reply);
    assert(!std::ifstream(alternate));

    assert(journal.fork_at(alternate, replacement));
    assert(journal.start() == 200 && journal.posts().size() == 2);
    compare_post(journal.posts()[0], earlier);
    compare_post(journal.posts()[1], replacement);
    const DailyPost alternate_later{230, 230, 4, 2, 0};
    assert(journal.publish(alternate_later));
    assert(contents(original) == original_data);

    DailyJournal later_save;
    assert(later_save.load(alternate, 232));
    compare_post(later_save.posts()[2], alternate_later);
    assert(later_save.load(original, 232));
    compare_post(later_save.posts()[2], later);
    assert(!later_save.fork_at(alternate, {222, 201, 3, 41, 1}));
    assert(later_save.fork_at(alternate, replacement));
    compare_post(later_save.posts()[2], alternate_later);
}

void test_load_failure(const std::string& valid, const std::string& damaged, const std::string& missing)
{
    DailyJournal journal;
    assert(journal.load(valid, 8));
    assert(journal.publish({9, 9, 3, 17, 0}));
    assert(journal.publish({21, 9, 3, 35, 1}));
    const std::string correct = contents(valid);

    for (const std::string& invalid : {
        std::string(), correct.substr(0, correct.size() - 1), correct + "!",
        'x' + correct.substr(1),
        correct.substr(0, 16 + 13) + correct.substr(16, 13)
    }) {
        write_fixture(damaged, invalid);
        assert(!journal.load(damaged, 2));
        assert(journal.posts().empty());
        assert(!journal.publish({22, 22, 2, 17, 0}));
        assert(contents(damaged) == invalid);
        assert(contents(valid) == correct);
    }

    auto damaged_thread = correct;
    damaged_thread[16 + 13 + 4] = 8; // Reply now references missing root at minute 8.
    write_fixture(damaged, damaged_thread);
    assert(!journal.load(damaged, 2));
    assert(contents(damaged) == damaged_thread);

    auto oversized_count = correct;
    oversized_count.replace(12, 4, 4, static_cast<char>(0xff));
    write_fixture(damaged, oversized_count);
    assert(!journal.load(damaged, 2));
    assert(contents(damaged) == oversized_count);

    fail_write = true;
    assert(!journal.load(missing, 3));
    assert(!std::ifstream(missing));
    fail_write = false;
    assert(journal.load(missing, 4));
    assert(journal.start() == 4);
}

void test_replay_with_a_new_encounter(const std::string& original, const std::string& alternate)
{
    DailyJournal journal;
    assert(journal.load(original, 200));
    const DailyPost earlier{201, 201, 3, 35, 0};
    const DailyPost pending{222, 201, 3, 17, 1};
    assert(journal.publish(earlier));
    assert(journal.publish(pending));
    const auto original_data = contents(original);
    const DailyPost contact{222, 222, 3200, 16485, 0};
    const DailyPost answer{230, 222, 3200, 2, 1};
    assert(journal.fork_at(alternate, contact));
    compare_post(journal.posts()[0], earlier);
    compare_post(journal.posts()[1], contact);
    assert(journal.publish(answer));
    assert(contents(original) == original_data);
}

void test_large_journal(const std::string& path)
{
    constexpr auto max_id = std::numeric_limits<std::uint16_t>::max();
    constexpr auto first = std::numeric_limits<std::uint32_t>::max() - 5000;
    DailyJournal journal;
    assert(journal.load(path, first));
    for (std::uint32_t offset = 0; offset <= 5000; ++offset) {
        const auto minute = first + offset;
        assert(journal.publish({minute, minute, max_id, max_id, 0}));
    }
    DailyJournal loaded;
    assert(loaded.load(path, 1));
    assert(loaded.start() == first && loaded.posts().size() == 5001);
    const auto last = std::numeric_limits<std::uint32_t>::max();
    compare_post(loaded.posts().back(), {last, last, max_id, max_id, 0});
    assert(contents(path).size() == 16 + 13 * 5001);
}

void test_other_campaign_runs(TempDir& scratch)
{
    auto publish_root = [&](const char* name, std::uint16_t content) {
        DailyJournal journal;
        const auto path = scratch.file(name);
        assert(journal.load(path, 200));
        assert(journal.publish({201, 201, content, 0, 0}));
        return path;
    };
    const auto first = publish_root("field-web-feed-ab-11.bin", 3300);
    publish_root("field-web-feed-ab-11-200.bin", 3301);
    const auto second = publish_root("field-web-feed-ab-12.bin", 3300);
    const auto current = publish_root("field-web-feed-ab-13.bin", 3302);
    publish_root("field-web-feed-ab-13-2.bin", 3303);
    publish_root("field-web-feed-abc-11.bin", 3304);
    publish_root("field-web-feed-ab-0.bin", 3305);
    publish_root("field-web-feed-ab-00013.bin", 3306);
    publish_root("field-web-feed-ab-12-2-3.bin", 3307);
    publish_root("field-web-feed-ab-12-0.bin", 3308);
    publish_root("field-web-feed-ab-12-2.bin.bak", 3309);
    const auto damaged = publish_root("field-web-feed-ab-1f.bin", 3310);
    write_fixture(damaged, contents(damaged) + "x");

    DailyJournal earlier;
    assert(earlier.load(first, 200));
    assert(earlier.publish({310, 201, 3300, 1, 1}));
    assert(earlier.publish({320, 201, 3300, 0, 16}));
    assert(earlier.load(second, 200));
    assert(earlier.publish({315, 201, 3300, 1, 1}));
    assert(earlier.publish({400, 201, 3300, 0, 2}));
    assert(earlier.publish({510, 201, 3300, 1, 3}));
    assert(earlier.load(current, 200));
    assert(earlier.publish({320, 201, 3302, 1, 1}));

    const auto writes_before = writes;
    const auto history = ja2n_field_web::other_daily_steps(scratch.path, 0xab, 0x13);
    assert(history.size() == 2 && history.at(3300) == 0x0f && history.at(3301) == 1);
    const auto other = ja2n_field_web::other_daily_steps(scratch.path, 0xab, 0x11);
    assert(other.size() == 3 && other.at(3300) == 0x0f && other.at(3302) == 3 && other.at(3303) == 1);
    const auto one_run = ja2n_field_web::other_daily_steps(scratch.path, 0xab, 0x12);
    assert(one_run.at(3300) == 3);
    assert(ja2n_field_web::other_daily_steps(scratch.path + "/missing", 0xab, 0x13).empty());
    assert(writes == writes_before);
}

void test_reaction_does_not_replace_the_scheduled_conversation(const std::string& path)
{
    DailyJournal journal;
    const DailyPost opening{200, 200, 3300, 0, 0};
    const DailyPost reaction{300, 200, 3300, 1, 17};
    const DailyPost scheduled_reply{460, 200, 3300, 3, 1};
    assert(journal.load(path, 200));
    assert(!journal.publish(reaction));
    assert(journal.publish(opening));
    assert(journal.publish(reaction));
    assert(!journal.publish({310, 200, 3300, 2, 19}));
    assert(!journal.publish({399, 200, 3300, 1, 20}));
    assert(journal.publish(scheduled_reply));
    DailyJournal reopened;
    assert(reopened.load(path, 500));
    assert(reopened.posts().size() == 3);
    compare_post(reopened.posts()[1], reaction);
    compare_post(reopened.posts()[2], scheduled_reply);
}

void test_multiple_authored_reactions_keep_their_own_slots(const std::string& path)
{
    const DailyPost opening{200, 200, 3353, 0, 0};
    const DailyPost old_reaction{260, 200, 3353, 0, 16};
    const DailyPost middle{320, 200, 3353, 3, 1};
    const DailyPost to_middle{380, 200, 3353, 3, 45};
    const DailyPost closing{440, 200, 3353, 0, 2};
    const DailyPost to_closing{500, 200, 3353, 0, 50};
    DailyJournal old;
    assert(old.load(path, 200) && old.publish(opening) && old.publish(old_reaction));
    assert(contents(path).compare(0, 8, "JA2FDLY2") == 0);

    DailyJournal upgraded;
    assert(upgraded.load(path, 300) && upgraded.publish(middle));
    assert(upgraded.publish(to_middle));
    assert(!upgraded.publish({400, 200, 3353, 3, 47}));
    assert(upgraded.publish(closing) && upgraded.publish(to_closing));
    assert(!upgraded.publish({520, 200, 3353, 0, 48}));
    assert(contents(path).compare(0, 8, "JA2FDLY3") == 0);
    DailyJournal reopened;
    assert(reopened.load(path, 540) && reopened.posts().size() == 6);
    compare_post(reopened.posts()[1], old_reaction);
    compare_post(reopened.posts()[3], to_middle);
    compare_post(reopened.posts()[5], to_closing);
    assert(reopened.publish(to_closing));

    auto invalid = contents(path);
    invalid[7] = '2';
    write_fixture(path, invalid);
    DailyJournal wrong_version;
    assert(!wrong_version.load(path, 540));
}

void test_missing_shared_profile_directories(const TempDir& scratch)
{
    const auto profiles = scratch.path + "/Profiles";
    const auto shared = profiles + "/Shared";
    const auto feed = shared + "/feed.bin";
    const auto read = shared + "/read.bin";
    const DailyPost post{200, 200, 3000, 3, 0};

    DailyJournal journal;
    assert(journal.load(feed, 100));
    assert(std::ifstream(feed).good());
    assert(std::remove(feed.c_str()) == 0);
#ifdef _WIN32
    assert(_rmdir(shared.c_str()) == 0);
    assert(_rmdir(profiles.c_str()) == 0);
#else
    assert(rmdir(shared.c_str()) == 0);
    assert(rmdir(profiles.c_str()) == 0);
#endif

    ja2n_field_web::DailyReadHistory history;
    assert(history.load(read));
    assert(history.mark(post));
    ja2n_field_web::DailyReadHistory reopened;
    assert(reopened.load(read) && reopened.contains(post));
    assert(std::remove(read.c_str()) == 0);
#ifdef _WIN32
    assert(_rmdir(shared.c_str()) == 0);
    assert(_rmdir(profiles.c_str()) == 0);
#else
    assert(rmdir(shared.c_str()) == 0);
    assert(rmdir(profiles.c_str()) == 0);
#endif
}

void test_read_history_survives_reload_and_distinguishes_timelines(TempDir& scratch)
{
    using ja2n_field_web::DailyReadHistory;
    const auto path = scratch.file("read-history.bin");
    const DailyPost opening{200, 200, 3000, 3, 0};
    const DailyPost first{300, 200, 3000, 4, 1};
    const DailyPost second{500, 200, 3000, 3, 2};
    const DailyPost changed_author{300, 200, 3000, 2, 1};
    const DailyPost other_content{300, 200, 3002, 4, 1};
    const DailyPost moved{360, 200, 3000, 4, 1};
    DailyReadHistory history;
    assert(history.load(path));
    assert(!std::ifstream(path));
    assert(!history.contains(first));
    assert(history.mark(second));
    assert(history.mark(opening, true));
    assert(history.contains(opening, true) && !history.contains(opening));
    const auto previous_writes = writes;
    assert(history.mark(second) && writes == previous_writes);
    assert(history.mark(first));

    DailyReadHistory reopened;
    assert(reopened.load(path));
    assert(reopened.contains(second) && reopened.contains(first) && reopened.contains(opening, true));
    assert(!reopened.contains(opening) && !reopened.contains(changed_author));
    assert(!reopened.contains(other_content) && !reopened.contains(moved));
    assert(reopened.contains_version(changed_author) && reopened.contains_version(moved));
    assert(!reopened.contains_version(opening) && !reopened.contains_version(other_content));
    assert(!reopened.mark(first, true));
    const auto valid_data = contents(path);
    fail_write = true;
    assert(!reopened.mark(opening));
    fail_write = false;
    assert(!reopened.contains(opening) && contents(path) == valid_data);
    assert(reopened.mark(opening));

    write_fixture(path, valid_data + "x");
    assert(!reopened.load(path));
    assert(!reopened.contains(first) && !reopened.mark(first));
    assert(contents(path) == valid_data + "x");
}
} // namespace

namespace ja2n_pad {
bool write_file_atomic(const std::string& path, const std::string& data)
{
    ++writes;
    if (fail_write) return false;
    write_fixture(path, data);
    return true;
}
}

int main()
{
    using ja2n_field_web::daily_post_valid;
    assert(daily_post_valid({0, 0, 0, 0, 0}));
    assert(daily_post_valid({100, 91, 0, 5, 3}));
    assert(!daily_post_valid({100, 91, 0, 5, 4}));
    assert(!daily_post_valid({100, 100, 0, 5, 1}));
    assert(!daily_post_valid({100, 99, 0, 5, 0}));

    TempDir scratch;
    test_start_and_replay(scratch.file("replay.bin"));
    test_invalid_threads_and_failed_write(scratch.file("retry.bin"));
    test_replay_with_a_different_author(scratch.file("original.bin"), scratch.file("alternate.bin"));
    test_load_failure(scratch.file("valid.bin"), scratch.file("corrupt.bin"), scratch.file("missing.bin"));
    test_replay_with_a_new_encounter(scratch.file("old-encounter.bin"), scratch.file("new-encounter.bin"));
    test_large_journal(scratch.file("big.bin"));
    test_other_campaign_runs(scratch);
    test_reaction_does_not_replace_the_scheduled_conversation(scratch.file("reactions.bin"));
    test_multiple_authored_reactions_keep_their_own_slots(scratch.file("authored-reactions.bin"));
    test_missing_shared_profile_directories(scratch);
    test_read_history_survives_reload_and_distinguishes_timelines(scratch);
    std::cout << "Field Web daily journal tests passed\n";
}
