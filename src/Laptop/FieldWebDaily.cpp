// Modified 2026-12-15 by the JA2 Native Port contributors: resolve journal and read history within the shared profile directory.
/* Modified 2026-12-13 by the JA2 Native Port contributors: prioritize fresh replies and rotate available authors. */
#include "sgp.h"
#include "campaign_profiles.h"
#include "Assignments.h"
#include "aim.h"
#include "FieldWeb.h"
#include "FieldWebDaily.h"
#include "FieldWebClock.h"
#include "FieldWebConduct.h"
#include "FieldWebLocale.h"
#include "FieldWebContacts.h"
#include "LaptopSave.h"
#include "Merc Hiring.h"
#include "Soldier Profile.h"
#include "Soldier Add.h"
#include "mercs.h"
#include "path_ci.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <iterator>
#include <map>
#include <tuple>
#include <unordered_set>
#include <unordered_map>
#include <utility>

namespace {
constexpr char shared_profile_dir[] = "Profiles/Shared";
using ja2n_field_web::DailyPost;
constexpr uint16_t roster_speaker = 16;
constexpr uint16_t contact_speaker = 0x4000;
static_assert(roster_speaker + NUM_PROFILES <= contact_speaker, "distinct forum author ranges");
const CHAR16 *const speakers[] = {u"SpareChange", u"HalfInch", u"NineVolt", u"ColdCoffee",
    FW_TEXT("Forum Admin", "Forum-Admin", "Admin du forum", "Admin forum", "Админ форума")};
#include "FieldWebDailyOrdinary.inc"
struct StoryDiscussion {
    const char *campaign;
    FieldWebConversation conversation;
    const CHAR16 *choices[4];
    int profile = -1; // Older entries use the campaign's primary contact.
};
constexpr StoryDiscussion story_discussions[] = {
#include "FieldWebDailyStoriesA.inc"
#include "FieldWebDailyStoriesB.inc"
#include "FieldWebDailyStoriesContacts.inc"
};
struct ArchiveOrigin { uint16_t id; uint16_t dated_id; const CHAR16 *text; };
constexpr ArchiveOrigin archive_origins[] = {
#include "FieldWebDailyArchiveOrigins.inc"
};

constexpr bool ordinary_ids_available()
{
    for (const auto &row : long_campaign_discussions) {
        for (const auto &story : story_discussions)
            if (row.conversation.id == story.conversation.id) return false;
        for (const auto &origin : archive_origins)
            if (row.conversation.id == origin.dated_id) return false;
    }
    return true;
}
static_assert(ordinary_ids_available(), "A scheduled discussion ID is already in use");

struct RevivalContinuation { uint16_t id; bool moderator; const CHAR16 *middle; const CHAR16 *closing; };
const RevivalContinuation revival_continuations[] = {
#include "FieldWebDailyRevivalText.inc"
};
struct DailyPlayerReplies {
    uint16_t content;
    unsigned phase;
    const CHAR16 *choices[4];
};
constexpr DailyPlayerReplies player_responses[] = {
#include "FieldWebAmbientReplies.inc"
#include "FieldWebCampaignIntroReplies.inc"
#include "FieldWebDailyPlayerRepliesA.inc"
#include "FieldWebDailyPlayerRepliesB.inc"
#include "FieldWebDailyMessageRepliesCommonA.inc"
#include "FieldWebDailyMessageRepliesArchive.inc"
#include "FieldWebDailyMessageRepliesStory.inc"
#include "FieldWebDailyMessageRepliesStoryB.inc"
#include "FieldWebDailyMessageRepliesStoryC.inc"
#include "FieldWebDailyMessageRepliesContacts.inc"
#include "FieldWebDailyMessageRepliesWorkshop.inc"
#include "FieldWebDailyMessageRepliesCamp.inc"
#include "FieldWebDailyMessageRepliesReports.inc"
#include "FieldWebDailyMessageRepliesCommonB.inc"
#include "FieldWebDailyMessageRepliesLocal.inc"
#include "FieldWebDailyRevivalReplies.inc"
};
constexpr bool ordinary_opening_replies_available()
{
    for (const auto &row : long_campaign_discussions) {
        for (const auto &resp : player_responses)
            if (resp.phase == FIELD_WEB_DAILY_OPENING_TEXT && resp.content == row.conversation.id)
                return false;
    }
    return true;
}
static_assert(ordinary_opening_replies_available(), "A long campaign discussion ID collides with opening player replies");
struct ReactionText {
    uint16_t content;
    unsigned target_phase;
    unsigned wording_phase;
    const CHAR16 *reaction[4];
    const CHAR16 *ending[4];
    bool contextual = false;
};
const ReactionText reaction_texts[] = {
#include "FieldWebDailyReactionsNPC.inc"
#include "FieldWebDailyReactionsStory.inc"
#include "FieldWebDailyReactionsContacts.inc"
#include "FieldWebDailyReactionsWorkshop.inc"
#include "FieldWebDailyReactionsLocal.inc"
#include "FieldWebDailyReactionsRevival.inc"
#include "FieldWebDailyReactionsCore.inc"
#include "FieldWebDailyReactionsWorkshopLocalExtra.inc"
};
struct ReactionReplyOptions {
    uint16_t content;
    unsigned phase;
    std::array<std::array<const CHAR16 *, 4>, 4> by_reaction;
};
const ReactionReplyOptions reaction_reply_options[] = {
#include "FieldWebDailyFollowups.inc"
#include "FieldWebDailyFollowupsStory.inc"
#include "FieldWebDailyFollowupsContacts.inc"
#include "FieldWebDailyFollowupsCore.inc"
#include "FieldWebDailyFollowupsWorkshopLocal.inc"
};
const std::array<const CHAR16 *, 4> general_followups = {
    FW_TEXT("Understood. I'll keep that in mind.", "Verstanden. Das merk ich mir.",
            "Compris. Je garde ça en tête.", "Rozumiem. Zapamiętam.", "Понял. Буду иметь в виду."),
    FW_TEXT("Sounds easier on paper. Most things do.", "Auf dem Papier klingt das einfacher. Wie fast alles.",
            "Sur le papier, ça paraît plus simple. Comme à peu près tout.", "Na papierze brzmi prościej. Jak prawie wszystko.",
            "На бумаге проще. На ней почти всё проще."),
    FW_TEXT("I should have thought of that before posting.", "Darauf hätte ich vor dem Posten kommen können.",
            "J'aurais pu y penser avant de poster.", "Trzeba mi było o tym pomyśleć przed wysłaniem.",
            "Надо было об этом подумать, прежде чем писать."),
    FW_TEXT("Thanks for taking the time to answer.", "Danke, dass du dir Zeit für die Antwort genommen hast.",
            "Merci d'avoir pris le temps de répondre.", "Dzięki za poświęcony czas.", "Спасибо, что нашлось время ответить.")
};
struct PendingReaction {
    uint32_t thread;
    uint32_t sent;
    uint16_t delay;
    uint8_t tone;
    const ReactionText *text;
};
std::vector<PendingReaction> pending_reactions;
constexpr size_t original_count = sizeof conversations / sizeof *conversations;
constexpr size_t conversation_count = original_count +
    sizeof long_campaign_discussions / sizeof *long_campaign_discussions;

ja2n_field_web::DailyJournal journal;
ja2n_field_web::DailyReadHistory read_history;
std::array<bool, conversation_count> roots_in_other_runs{};
struct OrdinaryHistory {
    unsigned roots;
    unsigned steps;
    uint32_t last_post;
};
std::array<OrdinaryHistory, conversation_count> ordinary_history{};
std::array<size_t, conversation_count> available_topics{};
size_t available_topic_count = 0;
uint64_t campaign_key = 0;
uint64_t run_key = 0;
uint64_t branch_key = 0;
size_t published_posts = 0;
struct StoryProgress {
    const StoryDiscussion *story;
    const FieldWebContact *contact;
    DailyPost last{};
    bool opened_before = false;
};
std::vector<StoryProgress> campaign_stories;
uint32_t due = UINT32_MAX;
uint32_t retry_minute = 0;

bool can_post(uint8_t id)
{
    const auto &profile = gMercProfiles[id];
    if (IsMercDead(id) || !profile.zNickname[0] || profile.bLife <= 0) return false;
    const auto *soldier = FindSoldierByProfileID(id, FALSE);
    return !soldier || (soldier->stats.bLife > 0 && soldier->bAssignment != ASSIGNMENT_DEAD);
}

const StoryDiscussion *story_by_content(uint16_t content)
{
    if (content < story_discussions[0].conversation.id) return nullptr;
    const auto *end = std::end(story_discussions);
    const auto *row = std::lower_bound(std::begin(story_discussions), end, content,
        [](const StoryDiscussion &story, uint16_t id) { return story.conversation.id < id; });
    return row != end && row->conversation.id == content ? row : nullptr;
}

StoryProgress *campaign_story(uint16_t content)
{
    const auto *story = story_by_content(content);
    if (!story) return nullptr;
    const auto row = std::find_if(campaign_stories.begin(), campaign_stories.end(),
        [story](const StoryProgress &state) { return state.story == story; });
    return row == campaign_stories.end() ? nullptr : &*row;
}

const LongCampaignDiscussion *long_campaign_by_content(uint16_t content)
{
    const auto *end = std::end(long_campaign_discussions);
    const auto *row = std::lower_bound(std::begin(long_campaign_discussions), end, content,
        [](const LongCampaignDiscussion &story, uint16_t id) { return story.conversation.id < id; });
    return row != end && row->conversation.id == content ? row : nullptr;
}

const ArchiveOrigin *dated_archive(uint16_t content)
{
    if (content < archive_origins[0].dated_id) return nullptr;
    static const auto index = [] {
        std::unordered_map<uint16_t, const ArchiveOrigin *> rows;
        for (const auto &origin : archive_origins) rows.emplace(origin.dated_id, &origin);
        return rows;
    }();
    const auto row = index.find(content);
    return row == index.end() ? nullptr : row->second;
}

uint16_t dated_content(uint16_t id)
{
    static const auto index = [] {
        std::unordered_map<uint16_t, uint16_t> rows;
        for (const auto &origin : archive_origins) rows.emplace(origin.id, origin.dated_id);
        return rows;
    }();
    const auto row = index.find(id);
    return row == index.end() ? id : row->second;
}

const RevivalContinuation *revival_continuation(uint16_t id)
{
    static const auto index = [] {
        std::unordered_map<uint16_t, const RevivalContinuation *> rows;
        for (const auto &entry : revival_continuations) rows.emplace(entry.id, &entry);
        return rows;
    }();
    const auto row = index.find(id);
    return row == index.end() ? nullptr : row->second;
}

const ReactionText *reaction_to_phase(uint16_t content, unsigned phase)
{
    static const auto index = [] {
        std::unordered_map<uint64_t, const ReactionText *> rows;
        for (const auto &row : reaction_texts) rows.emplace((uint64_t(row.content) << 32) | row.target_phase, &row);
        return rows;
    }();
    const auto row = index.find((uint64_t(content) << 32) | phase);
    return row == index.end() ? nullptr : row->second;
}

const ReactionText *legacy_reaction(uint16_t content)
{
    for (const auto &row : reaction_texts)
        if (row.content == content && !row.contextual) return &row;
    return nullptr;
}

size_t ordinary_index(uint16_t content)
{
    if (const auto *archive = dated_archive(content)) content = archive->id;
    if (content >= long_campaign_discussions[0].conversation.id) {
        const auto *row = long_campaign_by_content(content);
        return row ? original_count + (row - long_campaign_discussions) : conversation_count;
    }
    const auto *end = std::end(conversations);
    const auto *row = std::lower_bound(std::begin(conversations), end, content,
        [](const FieldWebConversation &topic, uint16_t id) { return topic.id < id; });
    return row != end && row->id == content ? row - conversations : conversation_count;
}

const FieldWebConversation &ordinary_at(size_t index)
{
    return index < original_count ? conversations[index] :
        long_campaign_discussions[index - original_count].conversation;
}

const char *ordinary_campaign(size_t index)
{
    return index < original_count ? nullptr : long_campaign_discussions[index - original_count].campaign;
}

unsigned ordinary_step_shift(uint16_t content)
{
    // Older, undated archive threads use different wording at the same step.
    return dated_archive(content) ? 4u : 0u;
}

void remember_post(const DailyPost &post)
{
    if (post.step > 3) return;
    if (auto *story = campaign_story(post.content)) {
        story->last = post;
        return;
    }
    const auto index = ordinary_index(post.content);
    if (index == conversation_count) return;
    auto &history = ordinary_history[index];
    if (!post.step) ++history.roots;
    history.last_post = post.minute;
    history.steps |= 1u << (ordinary_step_shift(post.content) + post.step);
}

std::array<bool, NUM_PROFILES> roster_posters()
{
    std::array<bool, NUM_PROFILES> eligible{};
    for (const auto &row : gAimAvailability)
        if (row.ProfilId < NUM_PROFILES && gProfilesAIM[row.ProfilId].ProfilId == row.ProfilId)
            eligible[row.ProfilId] = true;
    for (const auto &row : gConditionsForMercAvailability) {
        const auto id = row.ProfilId;
        if (id >= NUM_PROFILES || !row.StartMercsAvailable || row.Drunk ||
            gProfilesMERC[id].ProfilId != id) continue;
        if (row.uiAlternateIndex < NUM_PROFILES &&
            gConditionsForMercAvailability[row.uiAlternateIndex].Drunk) {
            const auto alias = gConditionsForMercAvailability[row.uiAlternateIndex].ProfilId;
            if (alias < NUM_PROFILES && IsMercDead(alias)) continue;
        }
        if (id == agencySkitzProfile && UrbanChaosHasSkitzAliases() &&
            !IsMercOnTeam(id)) continue;
        eligible[id] = true;
    }
    return eligible;
}

bool ordinary_author_available(uint16_t speaker, const std::array<bool, NUM_PROFILES> &eligible)
{
    if (speaker < roster_speaker) return true;
    const auto profile = static_cast<unsigned>(speaker - roster_speaker);
    return profile < NUM_PROFILES && eligible[profile] && can_post(static_cast<uint8_t>(profile));
}

bool ordinary_author_available(uint16_t speaker)
{
    return ordinary_author_available(speaker, roster_posters());
}

uint16_t thread_author(uint32_t thread, uint8_t step)
{
    const auto &posts = journal.posts();
    const auto newest = std::make_reverse_iterator(posts.begin() + published_posts);
    for (auto row = newest; row != posts.rend() && row->minute >= thread; ++row)
        if (row->thread == thread && row->step == step) return row->speaker;
    return UINT16_MAX;
}

int returning_author_step(uint16_t content, uint8_t step)
{
    if (step == 3 && dated_archive(content)) return 1;
    if (step == 2 && long_campaign_by_content(content)) return 0;
    return -1;
}

uint16_t rotate_speaker(uint64_t seed, const uint16_t *choices, unsigned count)
{
    const auto &posts = journal.posts();
    const size_t first = published_posts - std::min<size_t>(published_posts, 2);
    const auto recentness = [&](uint16_t speaker) {
        size_t rank = 0;
        for (size_t i = first; i < published_posts; ++i)
            if (posts[i].speaker == speaker) rank = i - first + 1;
        return rank;
    };

    const unsigned start = (seed >> 8) % count;
    auto chosen = choices[start];
    auto rank = recentness(chosen);
    for (unsigned offset = 1; rank && offset < count; ++offset) {
        const auto candidate = choices[(start + offset) % count];
        const auto candidate_rank = recentness(candidate);
        if (candidate_rank < rank) {
            chosen = candidate;
            rank = candidate_rank;
        }
    }
    return chosen;
}

uint16_t resolve_speaker(uint64_t seed, uint16_t previous, bool moderator)
{
    if (moderator) return 4;
    if (seed % 3 == 0) {
        const auto eligible = roster_posters();
        uint16_t choices[NUM_PROFILES];
        unsigned count = 0;
        for (unsigned id = 0; id < NUM_PROFILES; ++id) {
            const auto speaker = static_cast<uint16_t>(roster_speaker + id);
            if (eligible[id] && speaker != previous && can_post(static_cast<uint8_t>(id)))
                choices[count++] = speaker;
        }
        if (count) return rotate_speaker(seed, choices, count);
    }
    uint16_t regular[4];
    unsigned count = 0;
    for (uint16_t id = 0; id < 4; ++id)
        if (id != previous) regular[count++] = id;
    return rotate_speaker(seed, regular, count);
}

uint64_t forum_seed(uint32_t minute)
{
    return field_web_forum_rank(campaign_key ^ field_web_forum_rank(run_key) ^ minute);
}

enum class FollowupPool { Any, Fresh, FreshLocal, FreshClosingSoon, LastChance, Unfinished };

bool has_unpublished_steps(size_t index, unsigned skip_steps, bool dated)
{
    const unsigned all = dated ? 0xfu : 7u;
    const unsigned prior = (1u << skip_steps) - 1u;
    const unsigned published = ordinary_history[index].steps >> (dated ? 4u : 0u);
    return ((published | prior) & all) != all;
}

DailyPost next_followup(uint32_t minute, uint64_t seed, bool revive_dated_topic, FollowupPool pool)
{
    const auto &posts = journal.posts();
    const auto newest = std::make_reverse_iterator(posts.begin() + published_posts);
    // Test only the latest publication in a thread. Once the thread has progressed,
    // older posts can no longer introduce another copy of the same follow-up.
    const auto oldest = minute > FIELD_WEB_ARCHIVE_REPLY_MINUTES ? minute - FIELD_WEB_ARCHIVE_REPLY_MINUTES : 0;
    const auto oldest_active = minute > FIELD_WEB_ACTIVE_REPLY_MINUTES ? minute - FIELD_WEB_ACTIVE_REPLY_MINUTES : 0;
    const auto next_slot = pool == FollowupPool::LastChance
        ? field_web_next_minute(campaign_key, run_key, journal.start(), minute) : 0;
    const DailyPost *candidate = nullptr;
    uint64_t deadline = UINT64_MAX;
    uint16_t author = UINT16_MAX;
    bool moderator_candidate = false;
    unsigned ready_followups = 0;
    std::unordered_set<uint32_t> seen_threads;
    const auto eligible = roster_posters();
    for (auto it = newest; it != posts.rend() && it->minute >= oldest; ++it) {
        const bool seen = seen_threads.count(it->thread) != 0;
        if (!ja2n_field_web::is_reaction_step(it->step)) seen_threads.insert(it->thread);
        // After the active window only dormant opening posts can be revived.
        if (it->minute < oldest_active && it->step != 0) continue;
        const auto index = ordinary_index(it->content);
        if (index == conversation_count || (pool == FollowupPool::FreshLocal && !ordinary_campaign(index))) continue;
        const bool dated = dated_archive(it->content) != nullptr;
        if (it->step >= (dated ? 3 : 2)) continue;
        if ((dated && it->step == 0) != revive_dated_topic) continue;
        const auto step = static_cast<uint8_t>(it->step + 1);
        if (pool == FollowupPool::Unfinished && !has_unpublished_steps(index, step, dated)) continue;
        if (pool != FollowupPool::Any && pool != FollowupPool::Unfinished &&
            (ordinary_history[index].steps & (1u << (ordinary_step_shift(it->content) + step)))) continue;
        const auto flags = ordinary_at(index).flags;
        const bool dormant = (flags & revival) && it->step == 0;
        if (!field_web_forum_reply_due(minute, it->minute, dormant)) continue;
        // Publish the most time-sensitive new replies first. Recycling keeps its normal order.
        const uint64_t expires = it->minute + uint64_t(dormant ? FIELD_WEB_ARCHIVE_REPLY_MINUTES
                                                              : FIELD_WEB_ACTIVE_REPLY_MINUTES);
        if (pool == FollowupPool::LastChance && (dormant || expires >= next_slot)) continue;
        const bool check_urgency = pool == FollowupPool::FreshClosingSoon;
        if (check_urgency ? dormant : expires >= deadline) continue;
        if (seen) continue;
        const int return_step = returning_author_step(it->content, step);
        uint16_t next_author = UINT16_MAX;
        if (return_step >= 0) {
            next_author = thread_author(it->thread, static_cast<uint8_t>(return_step));
            if (next_author == UINT16_MAX || !ordinary_author_available(next_author, eligible)) continue;
        }
        if (check_urgency) {
            ++ready_followups;
            if (expires >= deadline) continue;
        }
        candidate = &*it;
        deadline = expires;
        author = next_author;
        moderator_candidate = dormant && !dated && !(flags & member_revival);
        if (pool == FollowupPool::Any) break;
    }
    if (!candidate) return {};
    if (pool == FollowupPool::FreshClosingSoon) {
        // Help overlapping conversations finish while leaving a lone reply time to breathe.
        const auto min_age = ready_followups >= 2 ? 6 * 60 : FIELD_WEB_MINUTES_PER_DAY;
        if (deadline - minute > FIELD_WEB_ACTIVE_REPLY_MINUTES - min_age) return {};
    }
    const auto step = static_cast<uint8_t>(candidate->step + 1);
    if (author == UINT16_MAX) {
        const auto *continuation = step == 2 ? revival_continuation(candidate->content) : nullptr;
        const bool moderator = (continuation && continuation->moderator) || moderator_candidate;
        author = resolve_speaker(seed, candidate->speaker, moderator);
    }
    return {minute, candidate->thread, candidate->content, author, step};
}

DailyPost next_post(uint32_t minute)
{
    const auto seed = forum_seed(minute);
    const bool try_revival = seed % 11 == 0;
    const bool try_followup = seed % 5 < 3;
    // Give an already open local exchange a chance to finish before its
    // reply window closes. It still uses a scheduled daily publication.
    const auto local_followup = next_followup(minute, seed, false, FollowupPool::FreshLocal);
    if (local_followup.minute) return local_followup;
    if (try_revival) {
        // Use this slot for a fresh reply that expires before the next publication.
        const auto last_chance = next_followup(minute, seed, false, FollowupPool::LastChance);
        if (last_chance.minute) return last_chance;
        const auto followup = next_followup(minute, seed, true, FollowupPool::Fresh);
        if (followup.minute) return followup;
    }
    if (try_followup) {
        const auto followup = next_followup(minute, seed, false, FollowupPool::Fresh);
        if (followup.minute) return followup;
    } else {
        const auto followup = next_followup(minute, seed, false, FollowupPool::FreshClosingSoon);
        if (followup.minute) return followup;
    }
    // Prefer unpublished topics across this campaign, including earlier independent starts.
    const size_t start = seed % available_topic_count;
    size_t choice = available_topics[start];
    // Give fresh local anecdotes a chance while still using the shared bank
    // and preferring topics that have never appeared in this campaign.
    const bool prefer_local = (seed >> 17) % 3 == 0;
    const auto rank = [&](size_t index) {
        const auto &history = ordinary_history[index];
        const bool seen = roots_in_other_runs[index] || history.roots != 0;
        const auto &topic = ordinary_at(index);
        const bool dormant = (topic.flags & revival) != 0;
        const bool dated = dated_content(topic.id) != topic.id;
        const auto window = dormant ? FIELD_WEB_ARCHIVE_REPLY_MINUTES : FIELD_WEB_ACTIVE_REPLY_MINUTES;
        const bool still_open = history.last_post && minute - history.last_post <= window;
        const bool reopen = seen && !still_open && has_unpublished_steps(index, 1, dated);
        return std::make_tuple(seen, seen && !reopen, history.roots,
                               prefer_local && !ordinary_campaign(index));
    };
    auto best_rank = rank(choice);
    for (size_t offset = 1; offset < available_topic_count &&
         best_rank != std::make_tuple(false, false, 0u, false); ++offset) {
        const size_t candidate = available_topics[(start + offset) % available_topic_count];
        const auto candidate_rank = rank(candidate);
        if (candidate_rank < best_rank) {
            choice = candidate;
            best_rank = candidate_rank;
        }
    }
    if (roots_in_other_runs[choice] || ordinary_history[choice].roots) {
        // Finish a fresh, timely exchange before recycling a topic.
        if (!try_followup) {
            const auto followup = next_followup(minute, seed, false, FollowupPool::Fresh);
            if (followup.minute) return followup;
        }
        if (!try_revival) {
            const auto followup = next_followup(minute, seed, true, FollowupPool::Fresh);
            if (followup.minute) return followup;
        }
        // A reopened conversation may need a familiar reply to reach a new ending.
        const auto unfinished = next_followup(minute, seed, false, FollowupPool::Unfinished);
        if (unfinished.minute) return unfinished;
        if (try_revival) {
            const auto followup = next_followup(minute, seed, true, FollowupPool::Unfinished);
            if (followup.minute) return followup;
        }
        if (try_revival) {
            const auto followup = next_followup(minute, seed, true, FollowupPool::Any);
            if (followup.minute) return followup;
        }
        if (try_followup) {
            const auto followup = next_followup(minute, seed, false, FollowupPool::Any);
            if (followup.minute) return followup;
        }
    }
    return {minute, minute, dated_content(ordinary_at(choice).id), resolve_speaker(seed, UINT16_MAX, false), 0};
}

DailyPost next_story_post(uint32_t minute)
{
    if (campaign_stories.empty()) return {};
    const auto seed = forum_seed(minute);
    const auto start = seed % campaign_stories.size();
    const StoryProgress *opening = nullptr;
    for (size_t offset = 0; offset < campaign_stories.size(); ++offset) {
        const auto &state = campaign_stories[(start + offset) % campaign_stories.size()];
        const auto &last = state.last;
        if (last.minute && (last.step >= 2 || minute - last.minute < 60)) continue;
        if (!FieldWebContactMet(*state.contact)) continue;
        if (last.minute) {
            const auto speaker = last.step == 0 ? static_cast<uint16_t>((seed >> 8) % 4) :
                static_cast<uint16_t>(contact_speaker + state.contact->profile);
            return {minute, last.thread, last.content, speaker, static_cast<uint8_t>(last.step + 1)};
        }
        if (!opening || (opening->opened_before && !state.opened_before)) opening = &state;
    }
    return opening ? DailyPost{minute, minute, opening->story->conversation.id,
                               static_cast<uint16_t>(contact_speaker + opening->contact->profile), 0}
                   : DailyPost{};
}

DailyPost next_reaction(uint32_t minute)
{
    const auto &posts = journal.posts();
    const auto newest = std::make_reverse_iterator(posts.begin() + published_posts);
    constexpr uint32_t reply_window = 3 * FIELD_WEB_MINUTES_PER_DAY;
    const uint32_t oldest = minute > reply_window ? minute - reply_window : 0;
    const auto first = std::lower_bound(pending_reactions.begin(), pending_reactions.end(), oldest,
        [](const PendingReaction &row, uint32_t cutoff) { return row.sent < cutoff; });
    const auto eligible = roster_posters();
    for (auto next = first; next != pending_reactions.end() && next->sent <= minute; ++next) {
        const auto &pending = *next;
        if (minute - pending.sent < pending.delay) continue;
        const auto id = pending.text->content;
        const auto step = pending.text->contextual ?
            ja2n_field_web::contextual_reaction_step(pending.text->target_phase, pending.tone) :
            static_cast<uint8_t>(ja2n_field_web::reaction_step_base + pending.tone);
        const auto target_mask = ja2n_field_web::reaction_target_mask(step);
        const DailyPost *target = nullptr;
        bool already_reacted = false;
        for (auto row = newest; row != posts.rend() && row->minute >= pending.thread; ++row) {
            if (row->thread != pending.thread || row->content != id) continue;
            if (ja2n_field_web::is_reaction_step(row->step)) {
                if (ja2n_field_web::reaction_target_mask(row->step) == target_mask) {
                    already_reacted = true;
                    break;
                }
                continue;
            }
            if (row->minute <= pending.sent &&
                FieldWebDailyMessagePhase(id, row->step, row->speaker == 4) == pending.text->target_phase)
                target = &*row;
        }
        if (already_reacted || !target) continue;

        uint16_t speaker = target->speaker;
        const auto *local = long_campaign_by_content(id);
        if (story_by_content(id)) {
            const auto *state = campaign_story(id);
            if (!state || !FieldWebContactMet(*state->contact)) continue;
            speaker = static_cast<uint16_t>(contact_speaker + state->contact->profile);
        } else if (dated_archive(id) || (local && local->campaign)) {
            // The local anecdotes are written as replies from their original author.
            if (!ordinary_author_available(speaker, eligible)) continue;
        } else {
            speaker = resolve_speaker(forum_seed(minute), speaker, false);
        }
        return {minute, pending.thread, id, speaker, step};
    }
    return {};
}

std::string journal_path(uint64_t branch)
{
    return ja2_ci_path(std::string(shared_profile_dir) + "/" + ja2n_field_web::daily_feed_name(campaign_key, run_key, branch));
}

bool replace_pending(const DailyPost &old, DailyPost replacement)
{
    uint64_t change = (static_cast<uint64_t>(replacement.minute) << 16) | replacement.speaker;
    if (old.thread != replacement.thread || old.content != replacement.content || old.step != replacement.step) {
        const unsigned step_bits = ja2n_field_web::is_contextual_reaction(replacement.step) ? 6 :
            ja2n_field_web::is_reaction_step(replacement.step) ? 5 : 2;
        const uint64_t identity = (static_cast<uint64_t>(replacement.thread) << (16 + step_bits)) |
                                  (static_cast<uint64_t>(replacement.content) << step_bits) | replacement.step;
        change ^= field_web_forum_rank(identity);
    }
    uint64_t alternate = field_web_forum_rank(branch_key ^ field_web_forum_rank(change));
    if (!alternate || alternate == branch_key) alternate = branch_key == 1 ? 2 : 1;
    if (!journal.fork_at(journal_path(alternate), replacement)) return false;
    branch_key = alternate;
    return true;
}

bool replay_post(DailyPost post, const DailyPost &preferred)
{
    if (preferred.minute) {
        return (post.thread == preferred.thread && post.content == preferred.content &&
                post.speaker == preferred.speaker && post.step == preferred.step) || replace_pending(post, preferred);
    }
    if (ja2n_field_web::is_reaction_step(post.step)) return replace_pending(post, next_post(post.minute));
    if (story_by_content(post.content)) {
        const auto *state = campaign_story(post.content);
        return (state && FieldWebContactMet(*state->contact)) || replace_pending(post, next_post(post.minute));
    }
    // Keep an authored closing line with its speaker and preserve their earlier posts.
    const int return_step = returning_author_step(post.content, post.step);
    if (return_step >= 0) {
        const auto author = thread_author(post.thread, static_cast<uint8_t>(return_step));
        if (author == UINT16_MAX || !ordinary_author_available(author))
            return replace_pending(post, next_post(post.minute));
        if (post.speaker == author) return true;
        auto replacement = post;
        replacement.speaker = author;
        return replace_pending(post, replacement);
    }
    if (ordinary_author_available(post.speaker)) return true;

    uint16_t previous = UINT16_MAX;
    if (post.step) {
        const auto &posts = journal.posts();
        const auto first = std::make_reverse_iterator(posts.begin() + published_posts);
        const auto parent = std::find_if(first, posts.rend(),
            [&](const DailyPost &candidate) {
                return candidate.thread == post.thread && !ja2n_field_web::is_reaction_step(candidate.step);
            });
        if (parent == posts.rend()) return false;
        previous = parent->speaker;
    }

    auto replacement = post;
    replacement.speaker = resolve_speaker(forum_seed(post.minute), previous, false);
    return replace_pending(post, replacement);
}
}

bool FieldWebContactMet(const FieldWebContact &contact)
{
    const auto &npc = gMercProfiles[contact.profile];
    const auto &dead = LaptopSaveInfo.ubDeadCharactersList;
    return HasFieldWebEncounter(contact.profile) && can_post(contact.profile) &&
        std::find(std::begin(dead), std::end(dead), contact.profile) == std::end(dead) &&
        (_wcsicmp(npc.zNickname, contact.nickname) == 0 ||
         _wcsicmp(npc.zNickname, contact.localized_nickname) == 0);
}

void FieldWebDailyBegin(const char *campaign, uint64_t run, uint64_t branch, uint32_t first_minute,
                        uint32_t saved_pending)
{
    campaign_key = field_web_hash(campaign);
    run_key = run;
    branch_key = branch;
    published_posts = 0;
    campaign_stories.clear();
    for (const auto &row : story_discussions) {
        if (std::strcmp(row.campaign, campaign) != 0) continue;
        for (const auto &contact : forum_contacts) {
            if (std::strcmp(contact.campaign, campaign) != 0 ||
                (row.profile >= 0 && row.profile != contact.profile)) continue;
            campaign_stories.push_back({&row, &contact});
            break;
        }
    }
    due = UINT32_MAX;
    retry_minute = 0;
    journal = {};
    read_history = {};
    pending_reactions.clear();
    roots_in_other_runs.fill(false);
    ordinary_history.fill({});
    available_topic_count = 0;
    for (size_t index = 0; index < conversation_count; ++index) {
        const auto *restriction = ordinary_campaign(index);
        if (!restriction || std::strcmp(restriction, campaign) == 0)
            available_topics[available_topic_count++] = index;
    }
    if (!run || first_minute == 0 || !journal.load(journal_path(branch), first_minute)) return;
    read_history.load(ja2_ci_path(std::string(shared_profile_dir) + "/" + ja2n_field_web::daily_read_name(campaign_key, run)));

    const auto played = ja2n_field_web::other_daily_steps(ja2_ci_path(shared_profile_dir), campaign_key, run);
    for (const auto &entry : played) {
        if (auto *story = campaign_story(entry.first)) {
            story->opened_before = (entry.second & 1u) != 0;
            continue;
        }
        const auto index = ordinary_index(entry.first);
        if (index == conversation_count) continue;
        roots_in_other_runs[index] |= (entry.second & 1u) != 0;
        ordinary_history[index].steps |= static_cast<unsigned>(entry.second) << ordinary_step_shift(entry.first);
    }

    const auto &posts = journal.posts();
    // A save can happen before a pending publication succeeds, including during a clock event.
    const uint32_t boundary = std::min(first_minute, saved_pending);
    const auto pending = std::lower_bound(posts.begin(), posts.end(), boundary,
        [](const DailyPost &post, uint32_t minute) { return post.minute < minute; });
    published_posts = static_cast<size_t>(pending - posts.begin());
    std::for_each(posts.begin(), pending, remember_post);
    due = field_web_next_minute(campaign_key, run, journal.start(),
                               pending == posts.begin() ? journal.start() - 1 : std::prev(pending)->minute);
}

void FieldWebDailyAdvance(uint32_t seconds)
{
    const uint32_t minute = seconds / 60;
    if (minute < retry_minute) return;
    while (due <= minute) {
        // A later save may already have this entry. Verify its author at the same clock boundary
        // as a new publication, before the laptop can show it in the loaded game.
        const auto &posts = journal.posts();
        auto preferred = next_reaction(due);
        if (!preferred.minute) preferred = next_story_post(due);
        const bool ok = published_posts < posts.size()
            ? posts[published_posts].minute == due && replay_post(posts[published_posts], preferred)
            : journal.publish(preferred.minute ? preferred : next_post(due));
        if (!ok) {
            retry_minute = minute + 1;
            return;
        }
        remember_post(journal.posts()[published_posts]);
        ++published_posts;
        due = field_web_next_minute(campaign_key, run_key, journal.start(), due);
    }
}

void FieldWebDailyRegisterReply(const FieldWebRecord &reply, const FieldWebRecord &when)
{
    if (reply.kind != FIELD_WEB_REPLY || when.kind != FIELD_WEB_FORUM_REPLY_TIME ||
        reply.campaign != campaign_key || reply.run != run_key || !run_key ||
        when.campaign != reply.campaign || when.run != reply.run || when.key != reply.key ||
        when.detail <= 0 || !field_web_daily_text_valid(when.value)) return;
    const auto content = field_web_daily_text_content(when.value);
    const int tone = field_web_conduct_tone(reply.detail);
    const auto tag = reply.key >> 56;
    unsigned shift;
    if (tag == 0x18) shift = 1;
    else if (tag == 0x19) shift = 17;
    else if (tag == 0x1a) shift = 19;
    else return;
    const unsigned phase = reply.key & (tag == 0x1a ? 7u : 1u);
    const auto *text = reaction_to_phase(content, phase);
    if (!text || field_web_daily_text_phase(when.value) != text->wording_phase || tone < 0) return;

    const auto thread = static_cast<uint32_t>(reply.key >> shift);
    const auto expected = tag == 0x18 ? field_web_daily_legacy_reply_key(thread, phase) :
        field_web_daily_reply_key(thread, content, phase);
    const auto sent = static_cast<uint32_t>(when.detail);
    if (reply.key != expected || !thread || thread > sent) return;
    if (std::any_of(pending_reactions.begin(), pending_reactions.end(), [&](const auto &row) {
            return row.thread == thread && row.text == text;
        })) return;
    const auto delay = static_cast<uint16_t>(60 + field_web_forum_rank(reply.key ^ sent) % 661);
    const auto position = std::upper_bound(pending_reactions.begin(), pending_reactions.end(), sent,
        [](uint32_t minute, const PendingReaction &row) { return minute < row.sent; });
    pending_reactions.insert(position, {thread, sent, delay, static_cast<uint8_t>(tone), text});
}

void FieldWebDailyRestoreReplies(const FieldWebRecord *records, size_t count)
{
    std::map<uint64_t, const FieldWebRecord *> sent;
    for (size_t i = 0; i < count; ++i) {
        const auto &row = records[i];
        if (row.campaign == campaign_key && row.run == run_key && row.kind == FIELD_WEB_REPLY)
            sent.emplace(row.key, &row);
    }
    for (size_t i = 0; i < count; ++i) {
        const auto &when = records[i];
        if (when.campaign != campaign_key || when.run != run_key || when.kind != FIELD_WEB_FORUM_REPLY_TIME) continue;
        const auto found = sent.find(when.key);
        if (found != sent.end()) FieldWebDailyRegisterReply(*found->second, when);
    }
}

bool FieldWebDailyHasStoryContact(uint8_t profile)
{
    return std::any_of(campaign_stories.begin(), campaign_stories.end(),
        [profile](const StoryProgress &state) { return state.contact->profile == profile; });
}
bool FieldWebDailyIsStory(uint16_t content) { return story_by_content(content) != nullptr; }
uint64_t FieldWebDailyBranch() { return branch_key; }
uint32_t FieldWebDailyPendingMinute() { return due; }

const std::vector<DailyPost> &FieldWebDailyPosts()
{
    return journal.posts();
}

size_t FieldWebDailyPublishedCount() { return published_posts; }

bool FieldWebDailyWasRead(const DailyPost &post, bool historical)
{
    return read_history.contains(post, historical);
}

bool FieldWebDailyReadVersion(const DailyPost &post, bool historical)
{
    return read_history.contains_version(post, historical);
}

void FieldWebDailyMarkRead(const DailyPost &post, bool historical)
{
    read_history.mark(post, historical);
}

const FieldWebConversation *FieldWebDailyConversation(uint16_t content)
{
    if (const auto *story = story_by_content(content)) return &story->conversation;
    const auto index = ordinary_index(content);
    return index == conversation_count ? nullptr : &ordinary_at(index);
}

const CHAR16 *FieldWebDailyOrigin(uint16_t content)
{
    for (const auto &origin : archive_origins)
        if (origin.id == content) return origin.text;
    return nullptr;
}

const CHAR16 *FieldWebDailyMessageText(uint16_t content, unsigned step)
{
    if (ja2n_field_web::is_reaction_step(step)) {
        const auto *text = ja2n_field_web::is_contextual_reaction(step) ?
            reaction_to_phase(content, ja2n_field_web::reaction_target_phase(step)) : legacy_reaction(content);
        return text ? text->reaction[step % 4] : nullptr;
    }
    const auto *conversation = FieldWebDailyConversation(content);
    if (!conversation) return nullptr;
    if (const auto *archive = dated_archive(content)) {
        if (!step) return archive->text;
        if (const auto *continuation = revival_continuation(content)) {
            if (step == 2) return continuation->middle;
            if (step == 3 && continuation->closing) return continuation->closing;
        }
        --step;
    }
    return step < 3 ? conversation->posts[step] : nullptr;
}

unsigned FieldWebDailyMessagePhase(uint16_t content, unsigned step, bool admin)
{
    if (ja2n_field_web::is_contextual_reaction(step))
        return FIELD_WEB_DAILY_REACTION_BASE + ja2n_field_web::reaction_target_phase(step);
    if (ja2n_field_web::is_reaction_step(step)) return FIELD_WEB_DAILY_EXTRA;
    if (dated_archive(content)) {
        constexpr unsigned phases[] = {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_REVIVED,
                                       FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING};
        if (step == 2 && admin) return FIELD_WEB_DAILY_ADMIN;
        if (step < sizeof phases / sizeof *phases) return phases[step];
    }
    return field_web_daily_message_phase(FieldWebDailyOrigin(content) != nullptr, step, admin);
}

unsigned FieldWebDailyOpeningTextPhase(uint16_t content)
{
    return dated_archive(content) || FieldWebDailyOrigin(content) ?
        FIELD_WEB_DAILY_HISTORY_TEXT : FIELD_WEB_DAILY_OPENING_TEXT;
}

const CHAR16 *FieldWebDailySpeaker(uint16_t speaker)
{
    if (speaker < sizeof speakers / sizeof *speakers) return speakers[speaker];
    if (speaker >= contact_speaker && speaker - contact_speaker < NUM_PROFILES)
        return gMercProfiles[speaker - contact_speaker].zNickname;
    if (speaker >= roster_speaker && speaker - roster_speaker < NUM_PROFILES)
        return gMercProfiles[speaker - roster_speaker].zNickname;
    return speakers[2];
}

const CHAR16 *const *FieldWebDailyPlayerReplies(uint16_t content, unsigned phase)
{
    if (phase == FIELD_WEB_DAILY_EXTRA) {
        if (const auto *text = legacy_reaction(content)) return text->ending;
    }
    if (phase >= FIELD_WEB_DAILY_REACTION_BASE) {
        const auto *text = reaction_to_phase(content, phase - FIELD_WEB_DAILY_REACTION_BASE);
        return text && text->contextual && text->ending[0] ? text->ending : nullptr;
    }
    if (const auto *archive = dated_archive(content)) {
        for (const auto &row : player_responses)
            if (row.content == content && row.phase == phase) return row.choices;
        content = archive->id;
    }
    if (phase == 0) {
        if (const auto *story = story_by_content(content)) return story->choices;
        if (const auto *story = long_campaign_by_content(content)) return story->choices;
    }
    if (phase == FIELD_WEB_DAILY_MIDDLE || phase == FIELD_WEB_DAILY_CLOSING) {
        if (const auto *story = long_campaign_by_content(content)) {
            const auto &choices = story->later_choices[phase == FIELD_WEB_DAILY_CLOSING];
            if (choices[0]) return choices;
        }
    }
    for (const auto &row : player_responses)
        if (row.content == content && row.phase == phase) return row.choices;
    return nullptr;
}

std::array<const CHAR16 *, 4> FieldWebDailyReplyOptions(int version)
{
    const auto content = field_web_daily_text_content(version);
    const auto phase = field_web_daily_text_phase(version);
    const int variant = field_web_daily_text_variant(version);
    if (variant >= 0)
        for (const auto &row : reaction_reply_options)
            if (row.content == content && row.phase == phase) return row.by_reaction[variant];

    const auto *options = FieldWebDailyPlayerReplies(content, phase);
    if (!options) return {};
    if (variant < 0) return {options[0], options[1], options[2], options[3]};

    auto followups = general_followups;
    followups[variant] = options[variant];
    return followups;
}
