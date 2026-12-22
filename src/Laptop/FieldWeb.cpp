// Modified 2026-12-15 by the JA2 Native Port contributors: persist shared profiles and record eligible ground arrivals.
// Modified 2026-12-12 by the JA2 Native Port contributors: render local websites and campaign supply events.
#include "sgp.h"
#include "laptop.h"
#include "FieldWeb.h"
#include "FieldWebModel.h"
#include "FieldWebCampaign.h"
#include "FieldWebProfile.h"
#include "FieldWebConduct.h"
#include "FieldWebMilitia.h"
#include "FieldWebMine.h"
#include "FieldWebMineMail.h"
#include "Strategic Mines.h"
#include "Assignments.h"
#include "Arms Dealer Init.h"
#include "Town Militia.h"
#include "FieldWebContacts.h"
#include "FieldWebDaily.h"
#include "FieldWebEncounter.h"
#include "FieldWebSideEvent.h"
#include "FieldWebForum.h"
#include "FieldWebText.h"
#include "FieldWebForumReplies.h"
#include "FieldWebArt.h"
#include "CampaignStats.h"
#include "Assignments.h"
#include "Handle Items.h"
#include "Queen Command.h"
#include "worlddef.h"
#include "Isometric Utils.h"
#include "Map Information.h"
#include "Cursors.h"
#include "Font Control.h"
#include "Game Clock.h"
#include "Items.h"
#include "LaptopSave.h"
#include "NPC.h"
#include "Map Screen Helicopter.h"
#include "mapscreen.h"
#include "Overhead.h"
#include "PostalService.h"
#include "Quests.h"
#include "screenids.h"
#include "Soldier Profile.h"
#include "strategic.h"
#include "Strategic Movement.h"
#include "strategicmap.h"
#include "Tactical Save.h"
#include "Text.h"
#include "Timer Control.h"
#include "Vehicles.h"
#include "World Items.h"
#include "WordWrap.h"
#include "email.h"
#include "finances.h"
#include "lua_legion2.h"
#include "path_ci.h"
#include "strategy_actions.h"
#include "support_finance.h"

#include <algorithm>
#include <chrono>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

BOOLEAN IsMapScreenWorldItemVisibleInMapInventory(WORLDITEM *item);
void GetQuestStartedString(UINT8 quest, STR16 text);
BOOLEAN HandleExit();
extern BOOLEAN fExitingLaptopFlag;
extern UINT32 guiCurrentWWWMode;
extern CPostalService gPostalService;
#include "FieldWebDailyStore.h"

namespace {
enum Command { OPEN, BACK, THREAD, ARCHIVE, ARCHIVE_NEXT, ARCHIVE_PREV, FILTER,
               DEPOT_NEXT, DEPOT_PREV, CHOOSE_GOAL, DRAFT, SEND, CLAIM, MAP,
               DEPOT_MAP, VEHICLE_MAP, RADIO_MAP, FLIGHT_MAP,
               FORUM_PREV, FORUM_NEXT, MESSAGE_PREV, MESSAGE_NEXT, FORUM_RECENT, RECENT_POST,
               SUPPLY_OPEN, SUPPLY_CHOOSE, SUPPLY_DECLINE, SUPPLY_COLLECT, SUPPLY_MAP,
               MILITIA_OPEN, MILITIA_PROMISE, MILITIA_DELIVER, MILITIA_BOOK,
               MILITIA_APPEAL, MILITIA_PUBLISH, MILITIA_FUND, MILITIA_COLLECT,
               MINE_OPEN, MINE_SELECT, MINE_PAGE, MINE_RATE, MINE_GOAL, MINE_ADJUST, MINE_CONFIRM, MINE_APPLY,
               VENGEANCE_FORUM, DL_SEND_STATEMENT };
constexpr int militia_detail = 1;
constexpr int mine_detail = 2;
constexpr int mines_per_page = 5;
constexpr const char vengeance_campaign_id[] = "tc-vengeance";
constexpr uint64_t vengeance_reply_tag = UINT64_C(0x1c00000000000000);
constexpr const char dl_campaign_id[] = "tc-deidranna-lives";
constexpr uint64_t dl_statement_tag = UINT64_C(0x1d00000000000000);
constexpr const char vacations_campaign_id[] = "tc-arulco-vacations";
constexpr const char afs_campaign_id[] = "tc-afs";
constexpr const char rr_campaign_id[] = "tc-renegade-republic";
constexpr const char bg_campaign_id[] = "tc-bloody-grounds";
constexpr const char fff_campaign_id[] = "tc-fight-for-freedom";
constexpr const char sr_campaign_id[] = "tc-sweet-revenge";
constexpr int militia_forum_detail = FIELD_WEB_THREAD_COUNT;
constexpr int militia_pledge_padding = 0;
static_assert(sizeof(SECTORINFO::bPadding) >= militia_pledge_padding + FIELD_WEB_MILITIA_SIZE,
              "local militia pledge save storage");
constexpr int width = 502;
constexpr int height = 398;
constexpr int depot_rows = 10;
constexpr int max_buttons = 20;
constexpr unsigned recent_rows = 6;
constexpr UINT32 color(unsigned r, unsigned g, unsigned b) { return r | (g << 8) | (b << 16); }
constexpr UINT32 navy = color(30, 48, 77);
constexpr UINT32 paper = color(227, 216, 179);
constexpr UINT32 slate = color(95, 105, 117);
constexpr UINT32 light = color(194, 203, 215);
constexpr UINT32 teal = color(25, 82, 72);
constexpr UINT8 ink = FONT_MCOLOR_BLACK;
constexpr UINT8 white = FONT_MCOLOR_WHITE;
constexpr UINT8 amber = FONT_MCOLOR_LTYELLOW;
constexpr UINT32 news_ink = color(94, 43, 42);
constexpr UINT32 grove = color(31, 52, 43);
constexpr UINT32 stock_ink = color(109, 67, 41);
constexpr UINT32 terminal = color(18, 30, 26);
constexpr UINT32 board_ink = color(93, 46, 34);
constexpr UINT32 air_blue = color(20, 67, 122);
constexpr UINT32 forum_blue = color(45, 50, 105);
constexpr UINT32 fund_blue = color(54, 51, 100);
static_assert(sizeof field_web_tiles / sizeof *field_web_tiles == FIELD_WEB_PAGE_COUNT, "one web tile per page");
static_assert(sizeof field_web_site_textures / sizeof *field_web_site_textures == FIELD_WEB_PAGE_COUNT,
              "one backdrop for each animated web badge");
static_assert(sizeof field_web_fund_brands / sizeof *field_web_fund_brands ==
              sizeof field_web_campaigns / sizeof *field_web_campaigns, "one badge per fund");

const FieldWebCampaign fallback = {
    "", FW_TEXT("Support Fund", "Unterstützerfonds", "Fonds de soutien", "Fundusz wsparcia", "Фонд поддержки"),
    u"Field notes from the first deployment",
    u"Starting a thread for the local team. Please post confirmed supply changes and reports here."
};
const FieldWebCampaign *campaign = &fallback;
const FieldWebFundBrand *fund_brand = nullptr;
FieldWebState site = field_web_home();
FieldWebFundraiser fundraiser{};
int forum_post_ids[FIELD_WEB_FORUM_SIZE]{};
struct ForumTopic {
    uint32_t root;
    int ambient;
    uint32_t activity;
    size_t sequence;
    unsigned phases;
    unsigned replies;
    uint8_t message_pages[FIELD_WEB_DAILY_PHASE_COUNT]{};
    uint8_t message_count = 0;
};
ForumTopic displayed_topics[FIELD_WEB_FORUM_SIZE]{};
std::vector<ForumTopic> forum_topics;
std::map<uint32_t, std::vector<size_t>> forum_post_index;
struct ForumUpdate {
    uint32_t root;
    uint16_t content;
    uint16_t speaker;
    uint32_t minute;
    unsigned page;
    size_t sequence;
    int special_thread = -1;
    uint8_t step = 0;
};
std::vector<ForumUpdate> forum_updates;
bool forum_recent = false;
unsigned recent_page = 0;
bool forum_has_more = false;
unsigned forum_page = 0;
unsigned message_page = 0;
size_t visible_feed_size = 0;
uint64_t visible_feed_branch = 0;
uint32_t forum_snapshot_minute = 0;
std::vector<FieldWebRecord> profile;
uint64_t campaign_key = 0;
uint64_t run_key = 0;
bool profile_available = false;
const CHAR16 *support_message = nullptr;
const CHAR16 *supply_message = nullptr;
int known_story = -1;
const FieldWebContact *known_contact = nullptr;
CHAR16 story_notice[256]{};
MOUSE_REGION home_region;
bool home_active = false;
MOUSE_REGION regions[max_buttons];
int region_count = 0;
MOUSE_REGION *pressed_region = nullptr;
bool rebuild_regions = false;
unsigned depot_page = 0;
unsigned archive_page = 0;
unsigned animation_frame = 0;
int selected_mine = -1;
int mine_page = 0;
unsigned mine_rate = 5;
unsigned mine_goal = 0;
bool mine_confirming = false;
bool mine_adjusting = false;
const CHAR16 *mine_message = nullptr;

struct DepotRow { int x, y, item; unsigned count; };
std::vector<DepotRow> depot;

constexpr const char profile_path[] = "Profiles/Shared/field-web-v1.tsv";
constexpr UINT8 run_magic[] = {'F', 'W', 'E', 'B'};
constexpr UINT8 branch_magic[] = {'F', 'W', 'B', 'R'};
constexpr UINT8 pending_magic[] = {'F', 'W', 'P', 'N'};
constexpr size_t branch_offset = sizeof run_magic + sizeof(uint64_t);
constexpr size_t pending_offset = branch_offset + sizeof branch_magic + sizeof(uint64_t);
constexpr size_t encounter_offset = pending_offset + sizeof pending_magic + sizeof(uint64_t);
constexpr size_t side_event_offset = encounter_offset + FIELD_WEB_ENCOUNTER_SIZE;
static_assert(sizeof LaptopSaveInfo.bPadding >= side_event_offset + FIELD_WEB_SIDE_EVENT_SIZE,
              "laptop forum and side event metadata");
static_assert(NUM_PROFILES <= FIELD_WEB_ENCOUNTER_PROFILES, "encounter storage for every native profile");

uint8_t *encounter_data() { return LaptopSaveInfo.bPadding + encounter_offset; }
uint8_t *side_event_data() { return LaptopSaveInfo.bPadding + side_event_offset; }

void import_legacy_encounters()
{
    auto *data = encounter_data();
    if (field_web_has_encounters(data)) return;
    field_web_clear_encounters(data);
    // Historical saves identify friendly, direct and recruit approaches with these profile bits.
    constexpr INT8 player_conversation = 0x01 | 0x02 | 0x08;
    for (unsigned id = 0; id < NUM_PROFILES; ++id) {
        const auto &npc = gMercProfiles[id];
        if (npc.ubLastDateSpokenTo && (npc.bApproached & player_conversation))
            field_web_note_encounter(data, id);
    }
}

uint64_t read_forum_id(size_t offset, const UINT8 (&magic)[4])
{
    const auto *bytes = LaptopSaveInfo.bPadding + offset;
    if (std::memcmp(bytes, magic, sizeof magic) != 0) return 0;
    uint64_t id = 0;
    for (unsigned i = 0; i < sizeof id; ++i)
        id |= static_cast<uint64_t>(bytes[sizeof magic + i]) << (8 * i);
    return id;
}

void write_forum_id(size_t offset, const UINT8 (&magic)[4], uint64_t id)
{
    auto *bytes = LaptopSaveInfo.bPadding + offset;
    std::memcpy(bytes, magic, sizeof magic);
    for (unsigned i = 0; i < sizeof id; ++i)
        bytes[sizeof magic + i] = static_cast<UINT8>(id >> (8 * i));
}

uint64_t read_run_id() { return read_forum_id(0, run_magic); }
void write_run_id(uint64_t id) { write_forum_id(0, run_magic, id); }

struct RecordKey {
    uint64_t campaign, run, key;
    int kind;
    bool operator==(const RecordKey &other) const {
        return campaign == other.campaign && run == other.run && key == other.key && kind == other.kind;
    }
};
struct RecordKeyHash {
    size_t operator()(const RecordKey &value) const {
        size_t hash = std::hash<uint64_t>{}(value.campaign);
        for (const auto part : {value.run, value.key, static_cast<uint64_t>(value.kind)})
            hash ^= std::hash<uint64_t>{}(part) + size_t(0x9e3779b9) + (hash << 6) + (hash >> 2);
        return hash;
    }
};

bool read_profile(std::vector<FieldWebRecord> &records)
{
    records.clear();
    const auto path = ja2_ci_path(profile_path);
    std::ifstream input(path);
    if (!input) return !FileExistsNoDB(const_cast<char *>(path.c_str()));
    std::string header;
    if (!std::getline(input, header) || (header != "JA2 FIELD WEB 1" && header != "JA2 FIELD WEB 2")) return false;
    std::unordered_set<RecordKey, RecordKeyHash> keys;
    std::string row;
    while (std::getline(input, row)) {
        std::istringstream parser(row);
        FieldWebRecord record{};
        int kind;
        const char *cursor = row.c_str();
        uint64_t *fields[] = {&record.campaign, &record.run, &record.key};
        bool fast = true;
        for (auto *field : fields) {
            while (*cursor == ' ' || *cursor == '\t') ++cursor;
            const char *start = cursor;
            if (!((*start >= '0' && *start <= '9') || (*start >= 'a' && *start <= 'f') ||
                  (*start >= 'A' && *start <= 'F'))) { fast = false; break; }
            errno = 0;
            char *end = nullptr;
            const auto value = std::strtoull(start, &end, 16);
            if (errno == ERANGE || end == start || (*end != ' ' && *end != '\t')) { fast = false; break; }
            *field = value;
            cursor = end;
        }
        if (fast) parser.str(std::string(cursor, static_cast<size_t>(row.data() + row.size() - cursor)));
        if (!(fast ? bool(parser >> std::dec >> kind >> record.value >> record.detail) :
              bool(parser >> std::hex >> record.campaign >> record.run >> record.key >>
                   std::dec >> kind >> record.value >> record.detail)) ||
            !(parser >> std::ws).eof() || kind < FIELD_WEB_PROJECT || kind > FIELD_WEB_MINE_CANCELLED ||
            record.value < -128 ||
            (kind != FIELD_WEB_FORUM_REPLY_TIME && kind != FIELD_WEB_MINE_PENDING &&
             kind != FIELD_WEB_MINE_PAID && record.value > FIELD_WEB_MAX_WEEKLY_SUPPORT) ||
            record.detail < 0 ||
            records.size() == FIELD_WEB_PROFILE_LIMIT)
            return false;
        record.kind = static_cast<FieldWebRecordKind>(kind);
        if ((record.kind == FIELD_WEB_PROJECT && (record.detail > 2 || record.value != 0)) ||
            (record.kind == FIELD_WEB_REPLY && (record.value < 0 || record.value > 4 ||
                                                !field_web_conduct_detail_valid(record.detail))) ||
            (record.kind == FIELD_WEB_FORUM_SLOT && (record.key >= FIELD_WEB_FORUM_SIZE ||
                                                    record.value != 0 || record.detail <= 0)) ||
            (record.kind == FIELD_WEB_FORUM_NOTICE && (record.value != 0 || record.detail != 0)) ||
            (record.kind == FIELD_WEB_FORUM_REPLY_TIME &&
             (!field_web_daily_text_valid(record.value) || record.detail == 0)) ||
            (record.kind == FIELD_WEB_MAIL_REPLY &&
             (!record.key || !record.run || !record.detail ||
              field_web_conduct_context(record.value) < FIELD_WEB_CONDUCT_BANTER_1)) ||
            ((record.kind == FIELD_WEB_MINE_PENDING || record.kind == FIELD_WEB_MINE_PAID) &&
             (!(record.key >> 8) || record.key >> 8 > UINT32_MAX ||
              !(record.key & 255) || (record.key & 255) > INT8_MAX || !record.run || record.value <= 0 ||
              record.detail > (record.kind == FIELD_WEB_MINE_PAID ? 2 : 0))) ||
            (record.kind == FIELD_WEB_MINE_CANCELLED &&
             (!record.key || !record.run || record.value || record.detail)) ||
            (record.kind == FIELD_WEB_BATTLE && record.value != -8 && record.value != 5) ||
            (record.kind == FIELD_WEB_DEATH && (record.value != -12 || record.key >= NUM_PROFILES)) ||
            ((record.kind == FIELD_WEB_RESERVATION || record.kind == FIELD_WEB_CREDITED) &&
             (record.value <= 0 || record.detail <= 0 || record.detail > FIELD_WEB_PROFILE_LIMIT * 4)))
            return false;
        if (!keys.insert({record.campaign, record.run, record.key, kind}).second) return false;
        records.push_back(record);
    }
    return !input.bad();
}

bool store_profile(const std::vector<FieldWebRecord> &records = profile)
{
    std::ostringstream data;
    data << "JA2 FIELD WEB 2\n";
    for (const auto &row : records)
        data << std::hex << row.campaign << '\t' << row.run << '\t' << row.key << '\t' <<
             std::dec << row.kind << '\t' << row.value << '\t' << row.detail << '\n';
    return ja2n_field_web::write_shared_profile(ja2_ci_path(profile_path), data.str());
}

bool append_profile(const FieldWebRecord &record)
{
    if (!profile_available || profile.size() >= FIELD_WEB_PROFILE_LIMIT ||
        field_web_find(profile.data(), profile.size(), record))
        return false;
    profile.push_back(record);
    if (store_profile()) return true;
    profile.pop_back();
    return false;
}

bool append_forum_reply(FieldWebRecord reply, int response_version)
{
    FieldWebRecord stamp = reply;
    stamp.kind = FIELD_WEB_FORUM_REPLY_TIME;
    stamp.value = response_version;
    const auto now = GetWorldTotalMin();
    stamp.detail = now > 0 ? static_cast<int>(now) : 1;
    if (!profile_available || field_web_find(profile.data(), profile.size(), reply)) return false;
    const auto *existing_stamp = field_web_find(profile.data(), profile.size(), stamp);
    if (profile.size() + (existing_stamp ? 1 : 2) > FIELD_WEB_PROFILE_LIMIT) return false;
    const auto size = profile.size();
    const auto stamp_index = existing_stamp ? static_cast<size_t>(existing_stamp - profile.data()) : size + 1;
    profile.push_back(reply);
    if (!existing_stamp) profile.push_back(stamp);
    if (store_profile()) {
        FieldWebDailyRegisterReply(profile[size], profile[stamp_index]);
        return true;
    }
    profile.resize(size);
    return false;
}

uint64_t battle_key(const Incident_Stats &event)
{
    return static_cast<uint64_t>(event.usTime) << 32 |
           static_cast<uint64_t>(event.usSector) << 24 |
           static_cast<uint64_t>(event.usLevel) << 16 | (event.usID & 0xFFFFu);
}

const FieldWebForumLocalPost *local_forum_post(int id)
{
    if (id < FIELD_WEB_LOCAL_POST) return nullptr;
    const unsigned voice = static_cast<unsigned>(id - FIELD_WEB_LOCAL_POST);
    for (const auto &post : forum_local_posts)
        if (post.voice == voice && std::strcmp(post.campaign, campaign->id) == 0) return &post;
    return nullptr;
}

FieldWebForumPost forum_topic_post(const ForumTopic &topic)
{
    if (topic.root) {
        const auto *story = FieldWebDailyConversation(static_cast<uint16_t>(topic.ambient));
        if (story) return {topic.ambient, 2, story->subject, FieldWebDailyMessageText(static_cast<uint16_t>(topic.ambient), 0)};
    }
    const int id = topic.ambient;
    if (const auto *post = local_forum_post(id)) return {id, post->voice, post->subject, post->body};
    for (const auto &post : forum_posts)
        if (post.id == id) return post;
    return {0, 0, campaign->forum_topic, campaign->forum_opening};
}

FieldWebForumPost forum_post(int thread)
{
    const int slot = field_web_ambient_slot(thread);
    return slot < 0 ? FieldWebForumPost{} : forum_topic_post(displayed_topics[slot]);
}

FieldWebRecord forum_topic_reply(const ForumTopic &topic, unsigned phase = 0)
{
    if (topic.root)
        return field_web_daily_reply(profile.data(), profile.size(), campaign_key, run_key, topic.root,
                                     static_cast<uint16_t>(topic.ambient), phase);
    return field_web_forum_reply(campaign_key, run_key, topic.ambient);
}

size_t current_feed_size()
{
    const auto &feed = FieldWebDailyPosts();
    const auto end = std::upper_bound(feed.begin(), feed.begin() + FieldWebDailyPublishedCount(), GetWorldTotalMin(),
        [](uint32_t minute, const ja2n_field_web::DailyPost &post) { return minute < post.minute; });
    return static_cast<size_t>(end - feed.begin());
}

void append_recent_forum_announcements(uint32_t now);

void sync_forum_post_index(size_t size)
{
    const auto branch = FieldWebDailyBranch();
    if (branch != visible_feed_branch || size < visible_feed_size) {
        forum_post_index.clear();
        visible_feed_size = 0;
        visible_feed_branch = branch;
    }
    const auto &feed = FieldWebDailyPosts();
    for (size_t i = visible_feed_size; i < size; ++i)
        forum_post_index[feed[i].thread].push_back(i);
    visible_feed_size = size;
}

void display_forum_page()
{
    const size_t last_page = forum_topics.empty() ? 0 : (forum_topics.size() - 1) / FIELD_WEB_FORUM_SIZE;
    forum_page = std::min<size_t>(forum_page, last_page);
    const size_t start = forum_page * FIELD_WEB_FORUM_SIZE;
    for (unsigned i = 0; i < FIELD_WEB_FORUM_SIZE; ++i)
        displayed_topics[i] = start + i < forum_topics.size() ? forum_topics[start + i] : ForumTopic{};
    forum_has_more = start + FIELD_WEB_FORUM_SIZE < forum_topics.size();
}

void refresh_forum_topics()
{
    sync_forum_post_index(current_feed_size());
    const uint32_t now = GetWorldTotalMin();
    forum_snapshot_minute = now;
    forum_updates.clear();
    auto &topics = forum_topics;
    topics.clear();
    std::unordered_map<uint32_t, size_t> by_root;
    for (const int id : forum_post_ids)
        topics.push_back({0, id, 0, 0, 1, 0});
    const auto &feed = FieldWebDailyPosts();
    for (size_t i = 0; i < visible_feed_size; ++i) {
        const auto &post = feed[i];
        if (!FieldWebDailyConversation(post.content)) continue;
        const bool has_origin = FieldWebDailyOrigin(post.content) != nullptr;
        const unsigned phase = FieldWebDailyMessagePhase(post.content, post.step, post.speaker == 4);
        if (!post.step) {
            by_root.emplace(post.thread, topics.size());
            topics.push_back({post.thread, post.content, post.minute, 0, has_origin ? 1u : 0u, 0});
            topics.back().message_count = has_origin;
        }
        const auto root = by_root.find(post.thread);
        if (root == by_root.end()) continue;
        auto &topic = topics[root->second];
        const auto page = topic.message_count++;
        topic.activity = post.minute;
        topic.phases |= 1u << phase;
        topic.message_pages[phase] = page;
        if (forum_recent)
            forum_updates.push_back({post.thread, post.content, post.speaker, post.minute, page, 0, -1, post.step});
    }
    struct ReplyActivity { size_t sequence; const FieldWebRecord *time; };
    std::unordered_map<uint64_t, ReplyActivity> replies;
    for (const auto &row : profile) {
        if (row.campaign != campaign_key || row.run != run_key) continue;
        if (row.kind == FIELD_WEB_REPLY) replies[row.key].sequence = &row - profile.data() + 1;
        if (row.kind == FIELD_WEB_FORUM_REPLY_TIME) replies[row.key].time = &row;
    }
    for (auto &topic : topics) {
        const auto content = static_cast<uint16_t>(topic.ambient);
        for (unsigned phase = 0; phase < FIELD_WEB_DAILY_PHASE_COUNT; ++phase) {
            if (!(topic.phases & (1u << phase))) continue;
            auto key = topic.root ? field_web_daily_reply_key(topic.root, content, phase) :
                field_web_forum_reply(campaign_key, run_key, topic.ambient).key;
            if (topic.root && phase < FIELD_WEB_DAILY_REVIVED) {
                const auto legacy = replies.find(field_web_daily_legacy_reply_key(topic.root, phase));
                if (legacy != replies.end() && legacy->second.time &&
                    legacy->second.time->value == field_web_daily_text_version(content, phase))
                    key = legacy->first;
            }
            const auto reply = replies.find(key);
            if (reply == replies.end() || !reply->second.sequence) continue;
            ++topic.replies;
            topic.sequence = std::max(topic.sequence, reply->second.sequence);
            if (const auto *when = reply->second.time) {
                const auto minute = static_cast<uint32_t>(when->detail);
                topic.activity = std::max(topic.activity, minute);
                if (forum_recent && minute <= now)
                    forum_updates.push_back({topic.root, content, 0, minute, topic.message_pages[phase],
                                             reply->second.sequence});
            }
        }
    }
    if (forum_recent) {
        append_recent_forum_announcements(now);
        std::stable_sort(forum_updates.begin(), forum_updates.end(), [](const auto &left, const auto &right) {
            if (left.minute != right.minute) return left.minute > right.minute;
            return left.sequence > right.sequence;
        });
        const size_t last_page = forum_updates.empty() ? 0 : (forum_updates.size() - 1) / recent_rows;
        recent_page = std::min<size_t>(recent_page, last_page);
    }
    std::stable_sort(topics.begin(), topics.end(), [](const ForumTopic &left, const ForumTopic &right) {
        if (left.activity != right.activity) return left.activity > right.activity;
        return left.sequence > right.sequence;
    });
    display_forum_page();
}

std::vector<const ja2n_field_web::DailyPost *> daily_messages(int thread)
{
    const int slot = field_web_ambient_slot(thread);
    std::vector<const ja2n_field_web::DailyPost *> messages;
    if (slot < 0 || !displayed_topics[slot].root) return messages;
    const auto thread_posts = forum_post_index.find(displayed_topics[slot].root);
    if (thread_posts == forum_post_index.end()) return messages;
    const auto &feed = FieldWebDailyPosts();
    messages.reserve(thread_posts->second.size());
    for (const size_t index : thread_posts->second)
        messages.push_back(&feed[index]);
    return messages;
}

struct ForumMessage {
    const ja2n_field_web::DailyPost *post;
    bool historical;
};

ForumMessage forum_message(const std::vector<const ja2n_field_web::DailyPost *> &messages, unsigned page)
{
    if (messages.empty()) return {};
    const unsigned origin = FieldWebDailyOrigin(messages.front()->content) != nullptr;
    if (page < origin) return {messages.front(), true};
    return {messages[std::min<size_t>(page - origin, messages.size() - 1)], false};
}

unsigned forum_message_count(const std::vector<const ja2n_field_web::DailyPost *> &messages)
{
    return messages.empty() ? 0 : messages.size() + (FieldWebDailyOrigin(messages.front()->content) != nullptr);
}

unsigned forum_message_phase(const ForumMessage &message)
{
    if (!message.post || message.historical) return FIELD_WEB_DAILY_OPENING;
    const auto &post = *message.post;
    return FieldWebDailyMessagePhase(post.content, post.step, post.speaker == 4);
}

bool forum_message_read(const ForumTopic &topic, const ForumMessage &message)
{
    if (FieldWebDailyWasRead(*message.post, message.historical)) return true;
    if (FieldWebDailyReadVersion(*message.post, message.historical)) return false;
    const auto reply = forum_topic_reply(topic, forum_message_phase(message));
    return field_web_find(profile.data(), profile.size(), reply) != nullptr;
}

unsigned first_unread_message(const ForumTopic &topic,
    const std::vector<const ja2n_field_web::DailyPost *> &messages)
{
    const unsigned count = forum_message_count(messages);
    for (unsigned page = 0; page < count; ++page)
        if (!forum_message_read(topic, forum_message(messages, page))) return page;
    return count;
}

void mark_open_message_read()
{
    const auto messages = daily_messages(site.detail);
    const auto message = forum_message(messages, message_page);
    if (message.post) FieldWebDailyMarkRead(*message.post, message.historical);
}

unsigned daily_reply_phase(int thread)
{
    if (thread != site.detail) return FIELD_WEB_DAILY_OPENING;
    return forum_message_phase(forum_message(daily_messages(thread), message_page));
}

int forum_response_version(int thread)
{
    const int slot = field_web_ambient_slot(thread);
    if (slot < 0) return 0;
    const auto &topic = displayed_topics[slot];
    const auto content = static_cast<uint16_t>(topic.ambient);
    if (!topic.root) {
        const auto *local = local_forum_post(content);
        const uint16_t reply_content = local ? local->reply_content : content;
        return reply_content && FieldWebDailyPlayerReplies(reply_content, FIELD_WEB_DAILY_OPENING_TEXT)
            ? field_web_daily_text_version(reply_content, FIELD_WEB_DAILY_OPENING_TEXT) : 0;
    }
    const auto message = thread == site.detail ? forum_message(daily_messages(thread), message_page) : ForumMessage{};
    const auto phase = forum_message_phase(message);
    const unsigned text_phase = phase == FIELD_WEB_DAILY_OPENING ?
        FieldWebDailyOpeningTextPhase(content) : phase;
    if (message.post && !message.historical && ja2n_field_web::is_reaction_step(message.post->step)) {
        const unsigned tone = message.post->step % FIELD_WEB_DAILY_REACTION_TONES;
        if (text_phase == FIELD_WEB_DAILY_EXTRA) {
            // Replies already sent from this post still resolve through their saved version.
            const int authored = field_web_daily_authored_legacy_text_version(content, tone);
            if (FieldWebDailyReplyOptions(authored)[0]) return authored;
        }
        return field_web_daily_variant_text_version(content, text_phase, tone);
    }
    if (FieldWebDailyPlayerReplies(content, text_phase)) return field_web_daily_text_version(content, text_phase);
    // Keep the ID of the actual choice set so a later translation of this message
    // cannot switch an already-sent reply to a newly added set.
    return field_web_daily_text_version(content, FIELD_WEB_DAILY_OPENING);
}

void prepare_forum()
{
    constexpr size_t shared_count = sizeof forum_posts / sizeof *forum_posts;
    FieldWebForumPostChoice pool[shared_count + 4];
    size_t choices = 0;
    for (const auto &post : forum_posts)
        pool[choices++] = {post.id, false};
    for (const auto &post : forum_local_posts)
        if (std::strcmp(post.campaign, campaign->id) == 0 && choices < sizeof pool / sizeof *pool)
            pool[choices++] = {FIELD_WEB_LOCAL_POST + static_cast<int>(post.voice), true};

    const size_t initial_size = profile.size();
    for (unsigned slot = 0; slot < FIELD_WEB_FORUM_SIZE; ++slot) {
        const int id = field_web_pick_forum_post(profile.data(), profile.size(), campaign_key, run_key,
                                                pool, choices, slot, forum_post_ids);
        forum_post_ids[slot] = id;
        const auto record = field_web_forum_slot(campaign_key, run_key, slot, id);
        if (id && profile_available && profile.size() < FIELD_WEB_PROFILE_LIMIT &&
            !field_web_find(profile.data(), profile.size(), record))
            profile.push_back(record);
    }
    if (profile.size() != initial_size && !store_profile()) {
        profile.resize(initial_size);
        profile_available = false;
    }
}

FieldWebRecord reply_record(int thread, const Incident_Stats *event)
{
    const int slot = field_web_ambient_slot(thread);
    if (slot >= 0) return forum_topic_reply(displayed_topics[slot], daily_reply_phase(thread));
    if (thread == FIELD_WEB_VENGEANCE_THREAD)
        return {campaign_key, run_key,
                vengeance_reply_tag | field_web_side_load(side_event_data()).sector,
                FIELD_WEB_REPLY, 0, 0};
    if (thread == FIELD_WEB_STORY_THREAD && known_contact)
        return {campaign_key, run_key, UINT64_C(0x3000000000000000) | known_contact->profile,
                FIELD_WEB_REPLY, 0, 0};
    if (thread == FIELD_WEB_STORY_THREAD && known_story >= 0)
        return {campaign_key, run_key, UINT64_C(0x2000000000000000) | static_cast<uint64_t>(known_story),
                FIELD_WEB_REPLY, 0, 0};
    const uint64_t event_tag = thread == FIELD_WEB_UPDATE_THREAD ? UINT64_C(0x4000000000000000) :
                                                                 UINT64_C(0x8000000000000000);
    return {campaign_key, event ? run_key : 0, event ? event_tag ^ battle_key(*event) : static_cast<uint64_t>(thread),
            FIELD_WEB_REPLY, 0, 0};
}

const FieldWebRecord *current_reply_time(FieldWebRecord key)
{
    key.kind = FIELD_WEB_FORUM_REPLY_TIME;
    const auto *when = field_web_find(profile.data(), profile.size(), key);
    return when && static_cast<uint32_t>(when->detail) <= GetWorldTotalMin() ? when : nullptr;
}

constexpr auto *dl_statement = FW_TEXT("Our team confirms the pickup point is ready. Put it in tomorrow's edition.",
    "Unser Trupp bestätigt, dass die Abholstelle bereit ist. Bringt das in der morgigen Ausgabe.",
    "Notre équipe confirme que le point de retrait est prêt. Mettez-le dans l'édition de demain.",
    "Nasz oddział potwierdza, że punkt odbioru jest gotowy. Dajcie to do jutrzejszego wydania.",
    "Наш отряд подтверждает, что пункт выдачи готов. Поставьте это в завтрашний номер.");

FieldWebRecord dl_statement_record(uint8_t sector)
{
    return {campaign_key, run_key, dl_statement_tag | sector, FIELD_WEB_REPLY, 0,
            field_web_conduct_detail(FIELD_WEB_CONDUCT_CONTRIBUTION, FIELD_WEB_CONDUCT_SELF_OR_CALLOUS)};
}

bool vengeance_thread_visible()
{
    if (!profile_available || !run_key || std::strcmp(campaign->id, vengeance_campaign_id) != 0) return false;
    const auto event = field_web_side_load(side_event_data());
    return event.id == FIELD_WEB_SIDE_VENGEANCE &&
        (event.status == FIELD_WEB_SIDE_WITHHELD ||
         current_reply_time(reply_record(FIELD_WEB_VENGEANCE_THREAD, nullptr)));
}

constexpr auto *vengeance_thread_subject = FW_TEXT("A word to the repair crew", "Ein Wort an die Werkstatt",
    "Un mot à l'atelier", "Słowo do warsztatu", "Слово ремонтной бригаде");

constexpr std::array<const CHAR16 *, 4> vengeance_replies = {
    FW_TEXT("We asked for special treatment. That was our call. Put our name at the end of the public repair list.",
        "Wir wollten zuerst drankommen. Das war unser Fehler. Setzt uns ans Ende der Liste.",
        "On a demandé un passe-droit. C'était notre décision. Mettez-nous en fin de liste.",
        "Prosiliśmy o pierwszeństwo. To była nasza decyzja. Dopiszcie nas na końcu publicznej listy.",
        "Мы хотели пройти без очереди. Наша ошибка. Запишите нас последними."),
    FW_TEXT("I can take a number. Does the ticket machine work, or is it on the repair list too?",
        "Ich zieh eine Nummer. Steht der Automat auch auf der Reparaturliste?",
        "Je veux bien prendre un ticket. La machine marche ou elle est sur la liste des réparations ?",
        "Wezmę numerek. Automat działa, czy też jest na liście do naprawy?",
        "Возьму талончик. Автомат уже починили?"),
    FW_TEXT("The list can wait. We paid for speed. Tell the people ahead of us to make room.",
        "Die Liste kann warten. Wir zahlen fürs Tempo. Die Leute vor uns sollen Platz machen.",
        "La liste attendra. On a payé pour aller vite. Dites aux autres de nous laisser passer.",
        "Lista poczeka. Płaciliśmy za tempo. Niech ludzie przed nami zrobią miejsce.",
        "Список подождёт. Мы платили за срочность. Пусть остальные подвинутся."),
    FW_TEXT("We owe the neighbors an apology. Finish their jobs first. We'll wait for a place like everyone else.",
        "Wir haben die Nachbarn übergangen. Das tut uns leid. Macht ihre Aufträge zuerst.",
        "On doit des excuses aux voisins. Terminez leurs travaux d'abord. On attendra notre tour.",
        "Jesteśmy winni sąsiadom przeprosiny. Skończcie najpierw ich zlecenia. Poczekamy na swoją kolej.",
        "Простите нас. Сперва разберитесь с заказами соседей. Мы подождём.")
};

void collect_known_story()
{
    known_story = -1;
    known_contact = nullptr;
    story_notice[0] = 0;
    for (const auto &contact : forum_contacts) {
        if (std::strcmp(campaign->id, contact.campaign) != 0) continue;
        const auto &npc = gMercProfiles[contact.profile];
        const FieldWebRecord legacy{campaign_key, run_key, UINT64_C(0x3000000000000000) | contact.profile,
                                    FIELD_WEB_REPLY, 0, 0};
        if (FieldWebDailyHasStoryContact(contact.profile) && !field_web_find(profile.data(), profile.size(), legacy))
            continue;
        if (FieldWebContactMet(contact) &&
            (!known_contact || npc.ubLastDateSpokenTo >= gMercProfiles[known_contact->profile].ubLastDateSpokenTo))
            known_contact = &contact;
    }
    for (unsigned quest = 0; quest < MAX_QUESTS; ++quest) {
        if (gubQuest[quest] != QUESTINPROGRESS) continue;
        GetQuestStartedString(static_cast<UINT8>(quest), story_notice);
        if (story_notice[0]) {
            known_story = static_cast<int>(quest);
            return;
        }
    }
}

bool has_forum_contact()
{
    return known_contact || known_story >= 0;
}

void record_battles()
{
    if (!profile_available) return;
    const size_t count = profile.size();
    std::unordered_set<RecordKey, RecordKeyHash> outcomes;
    for (const auto &row : profile)
        if (row.campaign == campaign_key && (row.kind == FIELD_WEB_BATTLE || row.kind == FIELD_WEB_DEATH))
            outcomes.insert({row.campaign, row.run, row.key, row.kind});
    const auto add_outcome = [&](const FieldWebRecord &record) {
        const RecordKey key{record.campaign, record.run, record.key, record.kind};
        const RecordKey legacy{record.campaign, 0, record.key, record.kind};
        if (outcomes.count(key) || ((record.run & FIELD_WEB_LEGACY_RUN_TAG) && outcomes.count(legacy))) return;
        outcomes.insert(key);
        profile.push_back(record);
    };
    for (const auto &event : gCampaignStats.mIncidentVector) {
        if (event.usParticipants[CAMPAIGNHISTORY_SD_MERC] == 0) continue;
        const FieldWebRecord record{campaign_key, run_key, battle_key(event), FIELD_WEB_BATTLE,
            field_web_reputation_delta(event.usIncidentFlags & INCIDENT_WIN, 0), 0};
        if (profile.size() == FIELD_WEB_PROFILE_LIMIT) break;
        add_outcome(record);
    }
    for (const int profile_id : LaptopSaveInfo.ubDeadCharactersList) {
        if (profile_id < 0 || profile_id >= NUM_PROFILES) continue;
        const FieldWebRecord record{campaign_key, run_key, static_cast<uint64_t>(profile_id),
            FIELD_WEB_DEATH, -12, 0};
        if (profile.size() == FIELD_WEB_PROFILE_LIMIT) break;
        add_outcome(record);
    }
    if (profile.size() != count && !store_profile()) profile.resize(count);
}

int px(int x) { return LAPTOP_SCREEN_UL_X + x; }
int py(int y) { return LAPTOP_SCREEN_WEB_UL_Y + y; }

void fill(int x, int y, int w, int h, UINT32 rgb)
{
    ColorFillVideoSurfaceArea(FRAME_BUFFER, px(x), py(y), px(x + w), py(y + h), Get16BPPColor(rgb));
}

void texture_palette(const FieldWebTexture &texture, UINT16 (&palette)[FIELD_WEB_TEXTURE_TONES])
{
    for (int shade = 0; shade < FIELD_WEB_TEXTURE_TONES; ++shade) {
        const int offset = (shade - 4) * texture.strength;
        const auto channel = [offset](int base) { return std::max(0, std::min(255, base + offset)); };
        palette[shade] = Get16BPPColor(color(channel(texture.red), channel(texture.green), channel(texture.blue)));
    }
}

int texture_axis(int coordinate)
{
    const int size = FIELD_WEB_TEXTURE_SIZE;
    const int phase = coordinate % (2 * size);
    return std::min(phase, 2 * size - 1 - phase);
}

void texture_area(const FieldWebTexture &texture, int left, int top, int w, int h)
{
    UINT32 pitch;
    auto *surface = reinterpret_cast<UINT16 *>(LockVideoSurface(FRAME_BUFFER, &pitch));
    if (!surface) {
        fill(left, top, w, h, color(texture.red, texture.green, texture.blue));
        return;
    }
    UINT16 palette[FIELD_WEB_TEXTURE_TONES];
    texture_palette(texture, palette);
    const unsigned stride = pitch / sizeof *surface;
    int columns[width];
    for (int x = 0; x < w; ++x) columns[x] = texture_axis(left + x);
    for (int y = 0; y < h; ++y) {
        auto *row = surface + py(top + y) * stride + px(left);
        const auto *pixels = texture.pixels + texture_axis(top + y) * FIELD_WEB_TEXTURE_SIZE;
        for (int x = 0; x < w; ++x) row[x] = palette[pixels[columns[x]] - '0'];
    }
    UnLockVideoSurface(FRAME_BUFFER);
}

void texture_background(const FieldWebTexture &texture, int w, int h)
{
    texture_area(texture, 0, 0, w, h);
}

const FieldWebTexture &fund_cloth()
{
    return fund_brand ? fund_brand->cloth : field_web_site_textures[FIELD_WEB_FUNDRAISER];
}

void line(const CHAR16 *value, int x, int y, int w, UINT32 font = FONT12ARIAL,
          UINT8 shade = white, bool centre = false)
{
    CHAR16 text[180];
    wcsncpy(text, value, sizeof text / sizeof *text - 1);
    text[sizeof text / sizeof *text - 1] = 0;
    for (size_t size = wcslen(text); size && StringPixLength(text, font) > w; )
        text[--size] = 0;
    SetFont(font);
    SetFontShadow(NO_SHADOW);
    DrawTextToScreen(text, px(x), py(y), w, font, shade, FONT_MCOLOR_BLACK, FALSE,
                     centre ? CENTER_JUSTIFIED : LEFT_JUSTIFIED);
    SetFontShadow(DEFAULT_SHADOW);
}

void paragraph(const CHAR16 *value, int x, int y, int w, UINT8 shade,
               UINT32 font = FONT12ARIAL, UINT8 gap = 3)
{
    CHAR16 text[256];
    wcsncpy(text, value, sizeof text / sizeof *text - 1);
    text[sizeof text / sizeof *text - 1] = 0;
    SetFont(font);
    SetFontShadow(NO_SHADOW);
    DisplayWrappedString(px(x), py(y), w, gap, font, shade, text,
                         FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED);
    SetFontShadow(DEFAULT_SHADOW);
}

void underlined_link(const CHAR16 *value, int x, int y, int w, UINT32 underline)
{
    line(value, x, y, w, FONT12ARIAL, ink);
    fill(x, y + 14, std::min<int>(w, StringPixLength(const_cast<CHAR16 *>(value), FONT12ARIAL)), 1, underline);
}

void short_paragraph(const CHAR16 *value, int x, int y, int w, int h, UINT8 shade)
{
    CHAR16 text[256];
    wcsncpy(text, value, sizeof text / sizeof *text - 1);
    text[sizeof text / sizeof *text - 1] = 0;
    if (IanWrappedStringHeight(0, 0, w, 3, FONT12ARIAL, shade, text,
                               FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED) > h) {
        size_t length = std::min<size_t>(wcslen(text), sizeof text / sizeof *text - 4);
        do {
            text[--length] = 0;
            while (length > 0 && text[length - 1] != u' ') text[--length] = 0;
            if (length > 0) --length;
            text[length] = text[length + 1] = text[length + 2] = u'.';
            text[length + 3] = 0;
        } while (length && IanWrappedStringHeight(0, 0, w, 3, FONT12ARIAL, shade, text,
                                                  FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED) > h);
    }
    paragraph(text, x, y, w, shade);
}

void box(int x, int y, int w, int h, UINT32 frame, UINT32 body)
{
    fill(x, y, w, h, frame);
    fill(x + 2, y + 2, w - 4, h - 4, body);
}

void bevel(int x, int y, int w, int h, UINT32 body, UINT32 highlight, UINT32 shadow)
{
    fill(x, y, w, h, body);
    fill(x, y, w - 1, 1, highlight);
    fill(x, y, 1, h - 1, highlight);
    fill(x + 1, y + h - 1, w - 1, 1, shadow);
    fill(x + w - 1, y + 1, 1, h - 1, shadow);
}

void pixel_loop(unsigned frame)
{
    const bool fund = site.page == FIELD_WEB_FUNDRAISER;
    const bool detail = fund && site.detail >= 0;
    if (detail && !fund_brand) return;
    const FieldWebTile &tile = fund && fund_brand ? fund_brand->badge : field_web_tiles[site.page];
    const int left = detail ? 452 : tile.x;
    const int top = detail ? 17 : tile.y;
    const auto &texture = fund ? fund_cloth() : field_web_site_textures[site.page];
    UINT32 pitch;
    auto *surface = reinterpret_cast<UINT16 *>(LockVideoSurface(FRAME_BUFFER, &pitch));
    if (!surface) return;
    const unsigned pulse[] = {0, 13, 30, 13};
    UINT16 palette[32] = {Get16BPPColor(tile.background)};
    UINT16 material[FIELD_WEB_TEXTURE_TONES];
    texture_palette(texture, material);
    for (unsigned index = 1; index < tile.palette_size; ++index) {
        const unsigned rgb = tile.palette[index];
        const unsigned red = rgb & 255, green = (rgb >> 8) & 255, blue = (rgb >> 16) & 255;
        const unsigned light = tile.motion == WEB_PULSE && std::max({red, green, blue}) >= 138 ? pulse[frame] : 0;
        palette[index] = Get16BPPColor(color(std::min(red + light, 255u), std::min(green + light, 255u),
                                           std::min(blue + light, 255u)));
    }
    const unsigned stride = pitch / sizeof *surface;
    const int scale = detail ? 1 : tile.scale;
    const int hover[] = {0, 1, 1, 0};
    for (int y = 0; y < tile.size; ++y) {
        const int source_y = y + (tile.motion == WEB_HOVER ? hover[frame] : 0);
        auto *row = surface + py(top + y * scale) * stride + px(left);
        for (int x = 0; x < tile.size; ++x) {
            const char pixel = source_y < tile.size ? tile.pixels[source_y * tile.size + x] : '.';
            unsigned index = 0;
            if (pixel >= 'A') index = pixel - 'A' + 10;
            else if (pixel >= '1') index = pixel - '0';
            for (int line = 0; line < scale; ++line) {
                auto *dest = row + line * stride + x * scale;
                if (index) {
                    std::fill_n(dest, scale, palette[index]);
                } else {
                    const int ty = texture_axis(top + y * scale + line);
                    const auto *pixels = texture.pixels + ty * FIELD_WEB_TEXTURE_SIZE;
                    for (int column = 0; column < scale; ++column)
                        dest[column] = material[pixels[texture_axis(left + x * scale + column)] - '0'];
                }
            }
        }
    }
    UnLockVideoSurface(FRAME_BUFFER);
    const int side = tile.size * scale;
    InvalidateRegion(px(left), py(top), px(left + side), py(top + side));
}

void waveform(int x, int y)
{
    for (int dy = 0; dy <= 30; dy += 10) fill(x, y + dy, 122, 1, color(40, 65, 43));
    for (int dx = 0; dx <= 120; dx += 10) fill(x + dx, y, 1, 31, color(40, 65, 43));
    const int offsets[] = {17, 16, 16, 13, 22, 18, 19, 17, 17, 4, 27, 15, 17, 17, 17, 11, 20, 17, 17, 17};
    for (unsigned i = 1; i < sizeof offsets / sizeof *offsets; ++i) {
        const int from = offsets[i - 1], to = offsets[i];
        fill(x + 6 * (i - 1), y + from, 6, 1, color(119, 191, 107));
        fill(x + 6 * i, y + std::min(from, to), 1, std::abs(to - from) + 1, color(119, 191, 107));
    }
}

void clear_regions()
{
    pressed_region = nullptr;
    while (region_count > 0) MSYS_RemoveRegion(&regions[--region_count]);
}

const Incident_Stats *incident(unsigned offset = 0)
{
    const auto &events = gCampaignStats.mIncidentVector;
    for (auto it = events.rbegin(); it != events.rend(); ++it) {
        if (it->usParticipants[CAMPAIGNHISTORY_SD_MERC] == 0) continue;
        if (offset == 0) return &*it;
        --offset;
    }
    return nullptr;
}

void append_recent_forum_announcements(uint32_t now)
{
    const auto *event = incident();
    if (event && event->usTime / NUM_SEC_IN_MIN <= now) {
        forum_updates.push_back({0, 0, 0, event->usTime / NUM_SEC_IN_MIN, 0, 0,
                                 FIELD_WEB_EVENT_THREAD});
    }
    const int threads[] = {FIELD_WEB_EVENT_THREAD, FIELD_WEB_UPDATE_THREAD, FIELD_WEB_STORY_THREAD, FIELD_WEB_VENGEANCE_THREAD};
    for (const int thread : threads) {
        const bool story = thread == FIELD_WEB_STORY_THREAD;
        const bool vengeance = thread == FIELD_WEB_VENGEANCE_THREAD;
        if (vengeance ? !vengeance_thread_visible() : story ? !has_forum_contact() : !event) continue;
        auto key = reply_record(thread, story || vengeance ? nullptr : event);
        const auto *posted = field_web_find(profile.data(), profile.size(), key);
        if (!posted) continue;
        key.kind = FIELD_WEB_FORUM_REPLY_TIME;
        const auto *when = field_web_find(profile.data(), profile.size(), key);
        if (when && static_cast<uint32_t>(when->detail) <= now)
            forum_updates.push_back({0, 0, 0, static_cast<uint32_t>(when->detail), 0,
                                     static_cast<size_t>(posted - profile.data()) + 1, thread});
    }
}

int forum_reply_context(int thread, const Incident_Stats *event)
{
    if (thread == FIELD_WEB_VENGEANCE_THREAD) return FIELD_WEB_CONDUCT_CONTRIBUTION;
    const auto post = forum_post(thread);
    if (FieldWebDailyIsStory(field_web_daily_text_content(forum_response_version(thread))))
        return FIELD_WEB_CONDUCT_CONTACT;
    if (post.subject) return FIELD_WEB_CONDUCT_BANTER_1 + static_cast<int>(post.voice);
    if (thread == FIELD_WEB_STORY_THREAD) return FIELD_WEB_CONDUCT_CONTACT;
    return event && (!(event->usIncidentFlags & INCIDENT_WIN) || event->usKills[CAMPAIGNHISTORY_SD_MERC])
        ? FIELD_WEB_CONDUCT_LOSS : FIELD_WEB_CONDUCT_VICTORY;
}

const CHAR16 *const *forum_reply_options(int context)
{
    const CHAR16 *const *const legacy[] = {reply_text, sensitive_text, update_text};
    return context < FIELD_WEB_CONDUCT_BANTER_1 ? legacy[context] : forum_replies[context - FIELD_WEB_CONDUCT_BANTER_1];
}

std::array<const CHAR16 *, 4> forum_drafted_options(int thread, int context)
{
    if (thread == FIELD_WEB_VENGEANCE_THREAD) return vengeance_replies;
    const auto options = FieldWebDailyReplyOptions(forum_response_version(thread));
    if (options[0]) return options;
    const auto *general = forum_reply_options(context);
    return {general[0], general[1], general[2], general[3]};
}

std::array<const CHAR16 *, 4> forum_stored_options(const FieldWebRecord &reply)
{
    if ((reply.key & ~UINT64_C(0xff)) == vengeance_reply_tag &&
        reply.campaign == field_web_hash(vengeance_campaign_id)) return vengeance_replies;
    if ((reply.key & ~UINT64_C(0xff)) == dl_statement_tag &&
        reply.campaign == field_web_hash(dl_campaign_id))
        return {dl_statement, dl_statement, dl_statement, dl_statement};
    auto key = reply;
    key.kind = FIELD_WEB_FORUM_REPLY_TIME;
    if (const auto *when = field_web_find(profile.data(), profile.size(), key)) {
        const auto options = FieldWebDailyReplyOptions(when->value);
        if (options[0]) return options;
    }
    const auto *general = forum_reply_options(field_web_conduct_context(reply.detail));
    return {general[0], general[1], general[2], general[3]};
}

void restore_fundraiser()
{
    fundraiser = {};
    if (!profile_available) return;
    fundraiser.fans = field_web_followers(profile.data(), profile.size());
    const FieldWebRecord project{campaign_key, 0, 0, FIELD_WEB_PROJECT, 0, 0};
    if (const auto *row = field_web_find(profile.data(), profile.size(), project))
        field_web_start_fundraiser(&fundraiser, row->detail);
    for (int thread = 0; thread < FIELD_WEB_THREAD_COUNT; ++thread) {
        const bool battle = thread == FIELD_WEB_EVENT_THREAD || thread == FIELD_WEB_UPDATE_THREAD;
        const auto *event = battle ? incident() : nullptr;
        const int ambient = field_web_ambient_slot(thread);
        if (ambient >= 0 && !displayed_topics[ambient].ambient) continue;
        if ((battle && !event) || (thread == FIELD_WEB_STORY_THREAD && !has_forum_contact())) continue;
        if (thread == FIELD_WEB_VENGEANCE_THREAD && !vengeance_thread_visible()) continue;
        const auto ref = reply_record(thread, event);
        if (const auto *row = field_web_find(profile.data(), profile.size(), ref)) {
            fundraiser.replies |= 1u << thread;
            fundraiser.posted[thread] = static_cast<FieldWebTone>(row->detail % FIELD_WEB_TONE_COUNT);
        }
    }
}

FieldWebConductScores conduct_scores()
{
    return field_web_conduct_scores(profile.data(), profile.size());
}

void forum_admin_notice(uint64_t subject_key, FieldWebAdminNotice notice)
{
    const uint64_t notice_key = field_web_forum_rank(campaign_key ^ field_web_forum_rank(run_key) ^
        field_web_forum_rank(subject_key ^ (static_cast<uint64_t>(notice) << 48)));
    const FieldWebRecord receipt{campaign_key, run_key, notice_key, FIELD_WEB_FORUM_NOTICE, 0, 0};
    if (!profile_available || profile.size() == FIELD_WEB_PROFILE_LIMIT ||
        field_web_find(profile.data(), profile.size(), receipt))
        return;
    if (AddFieldWebAdminEmail(notice_key, notice))
        append_profile(receipt);
}

void notify_supply_refusal(FieldWebConductMode mode);

void check_conduct_notice()
{
    const auto mode = field_web_conduct_mode(conduct_scores());
    notify_supply_refusal(mode);
    if (!incident() && !has_forum_contact()) return;
    switch (mode) {
    case FIELD_WEB_CONDUCT_PROFESSIONAL:
        forum_admin_notice(0, FIELD_WEB_ADMIN_PROFESSIONAL);
        break;
    case FIELD_WEB_CONDUCT_UNPREDICTABLE:
        forum_admin_notice(0, FIELD_WEB_ADMIN_UNPREDICTABLE);
        break;
    case FIELD_WEB_CONDUCT_RUTHLESS:
        forum_admin_notice(0, FIELD_WEB_ADMIN_RUTHLESS);
        break;
    default:
        break;
    }
}

struct CampaignSupply {
    const char *campaign;
    uint8_t id;
    INT16 x, y;
};

constexpr CampaignSupply campaign_supplies[] = {
    {"tc-metavira", FIELD_WEB_SIDE_METAVIRA, 11, 7},
    {"tc-legion2", FIELD_WEB_SIDE_LEGION, 12, 7},
    {"tc-night-ops", FIELD_WEB_SIDE_NIGHT_OPS, 0, 0},
    {"arulco-revisited", FIELD_WEB_SIDE_OMERTA, 9, 1},
    {"ja2-113", FIELD_WEB_SIDE_DRASSEN, 13, 2},
    {"tc-biohazard", FIELD_WEB_SIDE_BIOHAZARD, 0, 0},
    {"tracona-ub", FIELD_WEB_SIDE_TRACONA, 0, 0},
    {"tracona-expanded", FIELD_WEB_SIDE_TRACONA_EXPANDED, 0, 0},
    {"ub-b2b", FIELD_WEB_SIDE_BACK_TO_BUSINESS, 0, 0},
    {"ub-shady-job", FIELD_WEB_SIDE_SHADY_JOB, 0, 0},
    {"ub-sierra-gorda", FIELD_WEB_SIDE_SIERRA_GORDA, 0, 0},
    {"ub-sog69", FIELD_WEB_SIDE_SOG69, 0, 0},
    {"tc-urban-chaos", FIELD_WEB_SIDE_URBAN_CHAOS, 0, 0},
    {vengeance_campaign_id, FIELD_WEB_SIDE_VENGEANCE, 0, 0},
    {"tc-wildfire", FIELD_WEB_SIDE_WILDFIRE, 0, 0},
    {dl_campaign_id, FIELD_WEB_SIDE_DEIDRANNA_LIVES, 0, 0},
    {vacations_campaign_id, FIELD_WEB_SIDE_ARULCO_VACATIONS, 0, 0},
    {"tc-aimnas", FIELD_WEB_SIDE_AIMNAS, 0, 0},
    {afs_campaign_id, FIELD_WEB_SIDE_AFS, 0, 0},
    {rr_campaign_id, FIELD_WEB_SIDE_RENEGADE, 0, 0},
    {bg_campaign_id, FIELD_WEB_SIDE_BLOODY_GROUNDS, 0, 0},
    {fff_campaign_id, FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM, 0, 0},
    {sr_campaign_id, FIELD_WEB_SIDE_SWEET_REVENGE, 0, 0},
    {"tc-san-amaro", FIELD_WEB_SIDE_SAN_AMARO, 0, 0},
    {"ub-critical-edge", FIELD_WEB_SIDE_CRITICAL_EDGE, 0, 0},
    {"ub-hard-to-die", FIELD_WEB_SIDE_HARD_TO_DIE, 0, 0},
    {"ub-rubicon", FIELD_WEB_SIDE_RUBICON, 0, 0},
};

const CampaignSupply *campaign_supply(const char *id)
{
    if (!id) return nullptr;
    for (const auto &supply : campaign_supplies)
        if (std::strcmp(id, supply.campaign) == 0) return &supply;
    return nullptr;
}

const CampaignSupply *campaign_supply()
{
    return campaign_supply(campaign->id);
}

bool supply_secure(const CampaignSupply &supply)
{
    return GetSectorFlagStatus(supply.x, supply.y, 0, SF_ALREADY_VISITED) &&
        !StrategicMap[CALCULATE_STRATEGIC_INDEX(supply.x, supply.y)].fEnemyControlled &&
        NumEnemiesInAnySector(supply.x, supply.y, 0) == 0;
}

CampaignSupply supply_location(CampaignSupply supply, uint8_t sector)
{
    if (supply.id == FIELD_WEB_SIDE_NIGHT_OPS || supply.id == FIELD_WEB_SIDE_BIOHAZARD ||
        supply.id == FIELD_WEB_SIDE_TRACONA || supply.id == FIELD_WEB_SIDE_TRACONA_EXPANDED ||
        supply.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS || supply.id == FIELD_WEB_SIDE_SHADY_JOB ||
        supply.id == FIELD_WEB_SIDE_SIERRA_GORDA || supply.id == FIELD_WEB_SIDE_SOG69 ||
        supply.id == FIELD_WEB_SIDE_URBAN_CHAOS || supply.id == FIELD_WEB_SIDE_VENGEANCE ||
        supply.id == FIELD_WEB_SIDE_WILDFIRE || supply.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES ||
        supply.id == FIELD_WEB_SIDE_ARULCO_VACATIONS || supply.id == FIELD_WEB_SIDE_AIMNAS ||
        supply.id == FIELD_WEB_SIDE_AFS || supply.id == FIELD_WEB_SIDE_RENEGADE ||
        supply.id == FIELD_WEB_SIDE_BLOODY_GROUNDS || supply.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM ||
        supply.id == FIELD_WEB_SIDE_SWEET_REVENGE || supply.id == FIELD_WEB_SIDE_SAN_AMARO ||
        supply.id == FIELD_WEB_SIDE_CRITICAL_EDGE || supply.id == FIELD_WEB_SIDE_HARD_TO_DIE ||
        supply.id == FIELD_WEB_SIDE_RUBICON) {
        supply.x = SECTORX(sector);
        supply.y = SECTORY(sector);
    }
    return supply;
}

constexpr struct { INT16 dx, dy; UINT8 direction; } supply_routes[] = {
    {0, -1, NORTH_STRATEGIC_MOVE}, {1, 0, EAST_STRATEGIC_MOVE},
    {0, 1, SOUTH_STRATEGIC_MOVE}, {-1, 0, WEST_STRATEGIC_MOVE},
};

int known_supply_neighbor(const CampaignSupply &base, bool entered_tactical = false)
{
    const auto origin = SECTOR(base.x, base.y);
    GROUP on_foot{};
    on_foot.ubTransportationMask = FOOT;
    for (const auto &route : supply_routes) {
        auto neighbor = base;
        neighbor.x += route.dx;
        neighbor.y += route.dy;
        if (neighbor.x < 1 || neighbor.x > 16 || neighbor.y < 1 || neighbor.y > 16 ||
            GetSectorMvtTimeForGroup(origin, route.direction, &on_foot) < 0 ||
            (entered_tactical && !GetSectorFlagStatus(neighbor.x, neighbor.y, 0, SF_HAS_ENTERED_TACTICAL)) ||
            !supply_secure(neighbor)) continue;
        return SECTOR(neighbor.x, neighbor.y);
    }
    return -1;
}

bool known_surface_supply_stop(const CampaignSupply &stop)
{
    return stop.x >= 1 && stop.x <= 16 && stop.y >= 1 && stop.y <= 16 &&
        GetSectorFlagStatus(stop.x, stop.y, 0, SF_HAS_ENTERED_TACTICAL) && supply_secure(stop);
}

bool known_ground_supply_route(const CampaignSupply &stop, const CampaignSupply &destination)
{
    if (!known_surface_supply_stop(stop)) return false;
    if (stop.x == destination.x && stop.y == destination.y) return true;
    if (!known_surface_supply_stop(destination)) return false;
    for (const auto &route : supply_routes) {
        if (stop.x + route.dx != destination.x || stop.y + route.dy != destination.y) continue;
        GROUP on_foot{};
        on_foot.ubTransportationMask = FOOT;
        return GetSectorMvtTimeForGroup(SECTOR(stop.x, stop.y), route.direction, &on_foot) >= 0;
    }
    return false;
}

const VEHICLETYPE *known_ground_supply_vehicle(const SOLDIERTYPE *soldier)
{
    if (!soldier || !soldier->bActive || soldier->bTeam != gbPlayerNum || soldier->stats.bLife <= 0 ||
        !(soldier->flags.uiStatusFlags & SOLDIER_VEHICLE) || !VehicleIdIsValid(soldier->bVehicleID)) return nullptr;
    const auto &vehicle = pVehicleList[soldier->bVehicleID];
    if (vehicle.ubVehicleType == HELICOPTER || vehicle.fDestroyed || vehicle.fBetweenSectors || vehicle.sSectorZ)
        return nullptr;
    return &vehicle;
}

FieldWebSideEvent aimnas_driver_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    auto offer = field_web_side_offer(supply.id, true, conduct);
    if (!offer.id) return {};
    const auto set_route = [&](INT16 x, INT16 y) {
        const CampaignSupply stop{supply.campaign, supply.id, x, y};
        if (!known_surface_supply_stop(stop)) return false;
        const int next = known_supply_neighbor(stop, true);
        if (next < 0) return false;
        offer.sector = SECTOR(x, y);
        offer.alternate_sector = static_cast<uint8_t>(next);
        return true;
    };
    if (gbWorldSectorZ == 0 && set_route(gWorldSectorX, gWorldSectorY)) return offer;
    for (INT16 y = 1; y <= 16; ++y)
        for (INT16 x = 1; x <= 16; ++x)
            if (set_route(x, y)) return offer;

    for (const auto *soldier : MercPtrs) {
        const auto *vehicle = known_ground_supply_vehicle(soldier);
        if (!vehicle) continue;
        const CampaignSupply stop{supply.campaign, supply.id, vehicle->sSectorX, vehicle->sSectorY};
        if (!known_surface_supply_stop(stop)) continue;
        offer.sector = SECTOR(stop.x, stop.y);
        if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER) offer.status = FIELD_WEB_SIDE_AIMNAS_LOCAL_OFFER;
        else offer.alternate_sector = offer.sector;
        return offer;
    }
    return {};
}

FieldWebSideEvent afs_workshop_offer(const CampaignSupply &supply, FieldWebConductMode conduct);
bool current_callous_loss_reply();

CampaignSupply rr_known_stop(const CampaignSupply &supply)
{
    for (const auto &contact : forum_contacts) {
        if (std::strcmp(contact.campaign, rr_campaign_id) != 0 || !FieldWebContactMet(contact)) continue;
        const auto &npc = gMercProfiles[contact.profile];
        const CampaignSupply local{supply.campaign, supply.id, npc.sSectorX, npc.sSectorY};
        if (!npc.bSectorZ && known_surface_supply_stop(local)) return local;
        const CampaignSupply current{supply.campaign, supply.id, gWorldSectorX, gWorldSectorY};
        if (!gbWorldSectorZ && known_surface_supply_stop(current)) return current;
    }
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (!report.usTime || report.usTime > GetWorldTotalSeconds() || report.usLevel ||
            !report.usParticipants[CAMPAIGNHISTORY_SD_MERC]) continue;
        const auto stop = supply_location(supply, report.usSector);
        if (known_surface_supply_stop(stop)) return stop;
    }
    return supply;
}

FieldWebSideEvent rr_broker_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    const bool dispute = current_callous_loss_reply();
    if (conduct == FIELD_WEB_CONDUCT_MIXED && !dispute) return {};
    const auto stop = rr_known_stop(supply);
    if (!stop.x) return {};
    auto offer = field_web_side_offer(supply.id, true, dispute ? FIELD_WEB_CONDUCT_RUTHLESS : conduct);
    offer.sector = SECTOR(stop.x, stop.y);
    if (dispute) offer.status = FIELD_WEB_SIDE_RR_DISPUTE;
    if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const int neighbor = known_supply_neighbor(stop, true);
        offer.alternate_sector = neighbor < 0 ? offer.sector : static_cast<uint8_t>(neighbor);
    }
    return offer;
}

bool report_had_opposition(const Incident_Stats &report)
{
    for (int side = CAMPAIGNHISTORY_SD_ENEMY_ADMIN; side < CAMPAIGNHISTORY_SD_MAX; ++side)
        if (report.usParticipants[side] || report.usKills[side] || report.usWounds[side] ||
            report.usPrisoners[side] || report.usShots[side]) return true;
    return false;
}

bool san_amaro_stop(const CampaignSupply &stop)
{
    return stop.x == 15 && (stop.y == 14 || stop.y == 15) && known_surface_supply_stop(stop);
}

FieldWebSideEvent san_amaro_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    const uint8_t shop = SECTOR(15, 14), service = SECTOR(15, 15);
    const bool knows_shop = san_amaro_stop(supply_location(supply, shop));
    const bool knows_service = san_amaro_stop(supply_location(supply, service));
    if (!knows_shop && !knows_service) return {};
    const bool dispute = current_callous_loss_reply();
    const auto terms = dispute ? FIELD_WEB_CONDUCT_RUTHLESS :
        conduct == FIELD_WEB_CONDUCT_MIXED ? FIELD_WEB_CONDUCT_UNPREDICTABLE : conduct;
    auto offer = field_web_side_offer(supply.id, true, terms);
    if (!offer.id) return {};
    offer.sector = knows_shop ? shop : service;
    if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER)
        offer.alternate_sector = knows_service ? service : offer.sector;
    if (dispute) offer.status = FIELD_WEB_SIDE_SA_DISPUTE;
    return offer;
}

FieldWebSideEvent sr_return_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    const bool dispute = current_callous_loss_reply();
    auto offer = field_web_side_offer(supply.id, true, dispute ? FIELD_WEB_CONDUCT_RUTHLESS : conduct);
    if (!offer.id) return {};
    if (dispute) offer.status = FIELD_WEB_SIDE_SR_DISPUTE;
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (!report.usID || report.usTime > GetWorldTotalSeconds() || !report_had_opposition(report) ||
            !field_web_confirmed_victory(report.usIncidentFlags & INCIDENT_WIN, report.usLevel,
                                        report.usParticipants[CAMPAIGNHISTORY_SD_MERC], report.usTime) ||
            !known_surface_supply_stop(supply_location(supply, report.usSector))) continue;
        offer.sector = report.usSector;
        return offer;
    }
#ifndef JA2UB
    if (gubQuest[QUEST_DELIVER_LETTER] == QUESTDONE) {
        for (const uint8_t sector : {SEC_A10, SEC_A9}) {
            if (!known_surface_supply_stop(supply_location(supply, sector))) continue;
            offer.sector = sector;
            return offer;
        }
    }
#endif
    return {};
}

bool campaign_contact_met(const char *id)
{
    return std::any_of(std::begin(forum_contacts), std::end(forum_contacts),
        [&](const FieldWebContact &contact) {
            return std::strcmp(contact.campaign, id) == 0 && FieldWebContactMet(contact);
        });
}

FieldWebSideEvent critical_edge_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    if (!campaign_contact_met(supply.campaign)) return {};

    uint32_t first_clear = 0, last_need = 0;
    uint8_t stop = 0;
    const auto now = GetWorldTotalSeconds();
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (!report.usID || !report.usTime || report.usTime > now || report.usLevel ||
            !report.usParticipants[CAMPAIGNHISTORY_SD_MERC] || !report_had_opposition(report))
            continue;
        if (report.usWounds[CAMPAIGNHISTORY_SD_MERC] &&
            GetSectorFlagStatus(SECTORX(report.usSector), SECTORY(report.usSector), 0, SF_HAS_ENTERED_TACTICAL))
            last_need = std::max(last_need, report.usTime);
        if ((report.usSector == SEC_H8 || report.usSector == SEC_H9) &&
            (report.usIncidentFlags & INCIDENT_WIN) && (!first_clear || report.usTime < first_clear) &&
            known_surface_supply_stop(supply_location(supply, report.usSector))) {
            first_clear = report.usTime;
            stop = report.usSector;
        }
    }
    if (!first_clear || last_need < first_clear) return {};
    auto offer = field_web_side_offer(supply.id, true, conduct == FIELD_WEB_CONDUCT_MIXED ?
        FIELD_WEB_CONDUCT_UNPREDICTABLE : conduct);
    offer.sector = stop;
    return offer;
}

FieldWebSideEvent hard_to_die_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    if (!campaign_contact_met(supply.campaign)) return {};

    uint32_t first_report = 0;
    uint8_t stop = 0;
    const auto now = GetWorldTotalSeconds();
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (!report.usID || !report.usTime || report.usTime > now || report.usLevel ||
            (report.usSector != SEC_H8 && report.usSector != SEC_H9) ||
            !report.usParticipants[CAMPAIGNHISTORY_SD_MERC] || !report_had_opposition(report))
            continue;
        if ((report.usIncidentFlags & INCIDENT_WIN) &&
            !report.usWounds[CAMPAIGNHISTORY_SD_MERC] && !report.usKills[CAMPAIGNHISTORY_SD_MERC])
            continue;
        if ((!first_report || report.usTime < first_report) &&
            known_surface_supply_stop(supply_location(supply, report.usSector))) {
            first_report = report.usTime;
            stop = report.usSector;
        }
    }
    if (!first_report) return {};
    auto offer = field_web_side_offer(supply.id, true, conduct == FIELD_WEB_CONDUCT_MIXED ?
        FIELD_WEB_CONDUCT_UNPREDICTABLE : conduct);
    offer.sector = stop;
    return offer;
}

uint8_t hard_to_die_route_start(uint8_t stop)
{
    return stop == SEC_H8 ? SEC_H9 : SEC_H8;
}

bool hard_to_die_route_known(const CampaignSupply &supply, uint8_t stop)
{
    if (stop != SEC_H8 && stop != SEC_H9) return false;
    return known_ground_supply_route(supply_location(supply, hard_to_die_route_start(stop)), supply_location(supply, stop));
}

bool rubicon_crossing_known(const CampaignSupply &supply)
{
    return known_ground_supply_route(supply_location(supply, SEC_E4), supply_location(supply, SEC_E5));
}

FieldWebSideEvent rubicon_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    if (!GetSectorFlagStatus(SECTORX(SEC_E5), SECTORY(SEC_E5), 0, SF_FIELD_WEB_SECTOR_RETURN) ||
        !rubicon_crossing_known(supply) || !campaign_contact_met(supply.campaign))
        return {};
    auto offer = field_web_side_offer(supply.id, true, conduct == FIELD_WEB_CONDUCT_MIXED ?
        FIELD_WEB_CONDUCT_UNPREDICTABLE : conduct);
    offer.sector = SEC_E5;
    return offer;
}

FieldWebSideEvent bg_recovery_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    const bool dispute = current_callous_loss_reply();
    auto offer = field_web_side_offer(supply.id, true, dispute ? FIELD_WEB_CONDUCT_RUTHLESS : conduct);
    if (!offer.id) return {};
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (!report.usID || !report.usTime || report.usTime > GetWorldTotalSeconds() || report.usLevel ||
            !report.usParticipants[CAMPAIGNHISTORY_SD_MERC]) continue;
        if (!report_had_opposition(report) || !known_surface_supply_stop(supply_location(supply, report.usSector))) continue;
        if (dispute) offer.status = FIELD_WEB_SIDE_BG_DISPUTE;
        offer.sector = report.usSector;
        return offer;
    }
    return {};
}

FieldWebSideEvent fff_support_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    const bool dispute = current_callous_loss_reply();
    auto offer = field_web_side_offer(supply.id, true, dispute ? FIELD_WEB_CONDUCT_RUTHLESS : conduct);
    if (!offer.id) return {};
    for (const auto &contact : forum_contacts) {
        if (std::strcmp(contact.campaign, supply.campaign) != 0 || !FieldWebContactMet(contact)) continue;
        const auto &npc = gMercProfiles[contact.profile];
        if (!npc.bSectorZ && known_surface_supply_stop({supply.campaign, supply.id, npc.sSectorX, npc.sSectorY})) {
            offer.sector = SECTOR(npc.sSectorX, npc.sSectorY);
            if (dispute) offer.status = FIELD_WEB_SIDE_FFF_DISPUTE;
            return offer;
        }
    }
    for (unsigned sector = 0; sector < 256; ++sector) {
        const auto stop = supply_location(supply, static_cast<uint8_t>(sector));
        if (GetSectorFlagStatus(stop.x, stop.y, 0, SF_FIELD_WEB_LOCAL_TRAINING) && known_surface_supply_stop(stop)) {
            offer.sector = static_cast<uint8_t>(sector);
            if (dispute) offer.status = FIELD_WEB_SIDE_FFF_DISPUTE;
            return offer;
        }
    }
    return {};
}

void fff_choose_destination(const CampaignSupply &supply, FieldWebSideEvent &event)
{
    if (event.status != FIELD_WEB_SIDE_REBUILD_OFFER) return;
    const auto origin = supply_location(supply, event.sector);
    if (event.alternate_sector != event.sector &&
        known_ground_supply_route(origin, supply_location(supply, event.alternate_sector))) return;
    const int neighbor = known_supply_neighbor(origin, true);
    event.alternate_sector = neighbor < 0 ? event.sector : static_cast<uint8_t>(neighbor);
}

bool back_to_business_job_complete()
{
    // Quest slots used by both the Back to Business briefings and NPC end actions.
    // Do not count the inherited introduction (24) or the untouched Classic quests.
    constexpr UINT8 jobs[] = {1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 26};
    return std::any_of(std::begin(jobs), std::end(jobs),
                       [](UINT8 job) { return gubQuest[job] == QUESTDONE; });
}

bool shady_assignment_known()
{
    // NPC 121 starts this slot on accepting the locksmiths' Doboos job.
    constexpr UINT8 locksmith_job = 16;
    return gubQuest[locksmith_job] == QUESTINPROGRESS || gubQuest[locksmith_job] == QUESTDONE;
}

FieldWebSideEvent sierra_mountain_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
#ifdef JA2UB
    // The campaign replaces the two mountain maps east of the stock arrival,
    // in the order the squad reaches them from H7.
    for (const uint8_t sector : {SEC_H8, SEC_H9}) {
        const auto location = supply_location(supply, sector);
        if (!GetSectorFlagStatus(location.x, location.y, 0, SF_HAS_ENTERED_TACTICAL) ||
            !supply_secure(location)) continue;
        auto offer = field_web_side_offer(supply.id, true, conduct);
        offer.sector = sector;
        return offer;
    }
#else
    (void)supply;
    (void)conduct;
#endif
    return {};
}

bool omerta_report_confirmed(const CampaignSupply &supply)
{
    if (!supply_secure(supply)) return false;
    const auto sector = SECTOR(supply.x, supply.y);
    const auto &incidents = gCampaignStats.mIncidentVector;
    return std::any_of(incidents.begin(), incidents.end(), [&](const auto &report) {
        return report.usSector == sector &&
            field_web_confirmed_victory(report.usIncidentFlags & INCIDENT_WIN, report.usLevel,
                                        report.usParticipants[CAMPAIGNHISTORY_SD_MERC], report.usTime);
    });
}

bool current_callous_loss_reply()
{
    return std::any_of(profile.begin(), profile.end(), [](const FieldWebRecord &record) {
        if (record.campaign != campaign_key || record.run != run_key || record.kind != FIELD_WEB_REPLY ||
            record.detail != field_web_conduct_detail(FIELD_WEB_CONDUCT_LOSS, FIELD_WEB_CONDUCT_SELF_OR_CALLOUS))
            return false;
        return current_reply_time(record) != nullptr;
    });
}

FieldWebSideEvent sog_supply_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    if (current_callous_loss_reply())
        conduct = FIELD_WEB_CONDUCT_RUTHLESS;
    else if (conduct == FIELD_WEB_CONDUCT_RUTHLESS || conduct == FIELD_WEB_CONDUCT_MIXED)
        return {};
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (report.usTime > GetWorldTotalSeconds() ||
            !field_web_tracona_report(report.usLevel, report.usParticipants[CAMPAIGNHISTORY_SD_MERC], report.usTime))
            continue;
        const auto post = supply_location(supply, report.usSector);
        if (!GetSectorFlagStatus(post.x, post.y, 0, SF_HAS_ENTERED_TACTICAL) || !supply_secure(post))
            continue;
        auto offer = field_web_side_offer(supply.id, true, conduct);
        offer.sector = report.usSector;
        return offer;
    }
    return {};
}

SOLDIERTYPE *supply_recipient(const CampaignSupply &supply);

bool dl_second_community(const CampaignSupply &post)
{
    const auto home = GetTownIdForSector(post.x, post.y);
    if (home == BLANK_SECTOR) return false;
    for (INT16 y = 1; y <= 16; ++y) {
        for (INT16 x = 1; x <= 16; ++x) {
            const auto town = GetTownIdForSector(x, y);
            if (town != BLANK_SECTOR && town != home &&
                GetSectorFlagStatus(x, y, 0, SF_HAS_ENTERED_TACTICAL) && supply_secure({post.campaign, post.id, x, y}))
                return true;
        }
    }
    return false;
}

FieldWebSideEvent dl_editorial_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    if (current_callous_loss_reply())
        conduct = FIELD_WEB_CONDUCT_RUTHLESS;
    else if (conduct == FIELD_WEB_CONDUCT_RUTHLESS || conduct == FIELD_WEB_CONDUCT_MIXED)
        return {};
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (report.usTime > GetWorldTotalSeconds() ||
            !field_web_confirmed_victory(report.usIncidentFlags & INCIDENT_WIN, report.usLevel,
                                        report.usParticipants[CAMPAIGNHISTORY_SD_MERC], report.usTime)) continue;
        const auto post = supply_location(supply, report.usSector);
        if (!GetSectorFlagStatus(post.x, post.y, 0, SF_HAS_ENTERED_TACTICAL) || !supply_secure(post)) continue;
        if (conduct == FIELD_WEB_CONDUCT_PROFESSIONAL && !dl_second_community(post)) continue;
        auto offer = field_web_side_offer(supply.id, true, conduct);
        offer.sector = report.usSector;
        if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER) {
            const int neighbor = known_supply_neighbor(post, true);
            if (neighbor < 0) continue;
            offer.alternate_sector = static_cast<uint8_t>(neighbor);
        }
        return offer;
    }
    return {};
}

FieldWebSideEvent vacations_transport_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    if (conduct == FIELD_WEB_CONDUCT_MIXED) return {};
    for (const auto &report : gCampaignStats.mIncidentVector) {
        if (!report.usTime || report.usTime > GetWorldTotalSeconds() || report.usLevel ||
            !report.usParticipants[CAMPAIGNHISTORY_SD_MERC]) continue;
        const auto origin = supply_location(supply, report.usSector);
        if (!GetSectorFlagStatus(origin.x, origin.y, 0, SF_HAS_ENTERED_TACTICAL)) continue;
        auto offer = field_web_side_offer(supply.id, true, conduct);
        const int no_stop = 16 + 16;
        int best_distance = no_stop;
        for (const auto &destination : gPostalService.LookupDestinationList()) {
            const auto x = destination.ubMapX, y = destination.ubMapY;
            if (destination.ubMapZ || x < 1 || x > 16 || y < 1 || y > 16) continue;
            const int distance = std::abs(x - origin.x) + std::abs(y - origin.y);
            if (distance >= best_distance || !GetSectorFlagStatus(x, y, 0, SF_HAS_ENTERED_TACTICAL)) continue;
            const CampaignSupply stop = supply_location(supply, SECTOR(x, y));
            if (!supply_secure(stop)) continue;
            if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER) {
                const int next = known_supply_neighbor(stop, true);
                if (next < 0) continue;
                offer.alternate_sector = static_cast<uint8_t>(next);
            }
            offer.sector = SECTOR(x, y);
            best_distance = distance;
        }
        if (best_distance != no_stop) return offer;
    }
    return {};
}

bool vacations_may_withdraw(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        status == FIELD_WEB_SIDE_AV_BOOKED || status == FIELD_WEB_SIDE_AV_TOOLS || status == FIELD_WEB_SIDE_AV_PROVISIONS;
}

FieldWebSideEvent wildfire_delivery_offer(CampaignSupply supply, FieldWebConductMode conduct)
{
    if (!LaptopSaveInfo.fBobbyRSiteCanBeAccessed) return {};
    for (const auto &destination : gPostalService.LookupDestinationList()) {
        if (destination.ubMapZ != 0 || destination.ubMapX < 1 || destination.ubMapX > 16 ||
            destination.ubMapY < 1 || destination.ubMapY > 16) continue;
        supply.x = destination.ubMapX;
        supply.y = destination.ubMapY;
        if (!GetSectorFlagStatus(supply.x, supply.y, 0, SF_HAS_ENTERED_TACTICAL) || !supply_secure(supply)) continue;
        const int neighbor = known_supply_neighbor(supply, true);
        if (neighbor < 0) continue;
        auto offer = field_web_side_offer(supply.id, true, conduct);
        offer.sector = SECTOR(supply.x, supply.y);
        if (field_web_side_pair(offer.id, offer.status))
            offer.alternate_sector = static_cast<uint8_t>(neighbor);
        return offer;
    }
    return {};
}

FieldWebSideEvent vengeance_workshop_offer(CampaignSupply supply, FieldWebConductMode conduct)
{
    const auto x = gWorldSectorX;
    const auto y = gWorldSectorY;
    if (x < 1 || x > 16 || y < 1 || y > 16 || gbWorldSectorZ != 0 ||
        !GetSectorFlagStatus(x, y, 0, SF_FIELD_WEB_SECTOR_RETURN)) return {};
    supply.x = x;
    supply.y = y;
    if (!supply_recipient(supply)) return {};
    auto offer = field_web_side_offer(supply.id, true, conduct);
    offer.sector = SECTOR(x, y);
    if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const int neighbor = known_supply_neighbor(supply, true);
        if (neighbor < 0) return {};
        offer.alternate_sector = static_cast<uint8_t>(neighbor);
    }
    return offer;
}

FieldWebSideEvent urban_workshop_offer(CampaignSupply supply, FieldWebConductMode conduct)
{
    const auto x = gWorldSectorX;
    const auto y = gWorldSectorY;
    if (x < 1 || x > 16 || y < 1 || y > 16 || GetTownIdForSector(x, y) == BLANK_SECTOR ||
        !GetSectorFlagStatus(x, y, 0, SF_HAS_ENTERED_TACTICAL)) return {};
    supply.x = x;
    supply.y = y;
    if (!supply_recipient(supply)) return {};
    auto offer = field_web_side_offer(supply.id, true, conduct);
    offer.sector = SECTOR(x, y);
    return offer;
}

FieldWebSideEvent campaign_supply_offer(const CampaignSupply &supply)
{
    if (!run_key) return {};
    auto saved = field_web_side_load(side_event_data());
    if (saved.id) {
        if (saved.id != supply.id) return {};
        if (saved.id == FIELD_WEB_SIDE_VENGEANCE && saved.status == FIELD_WEB_SIDE_WITHHELD && profile_available) {
            const auto key = reply_record(FIELD_WEB_VENGEANCE_THREAD, nullptr);
            const auto *reply = field_web_find(profile.data(), profile.size(), key);
            const auto *when = current_reply_time(key);
            if (reply && when)
                field_web_vengeance_reply(&saved, field_web_conduct_tone(reply->detail), when->detail / NUM_MIN_IN_DAY);
        }
        if (saved.id == FIELD_WEB_SIDE_SOG69 && profile_available &&
            (saved.status == FIELD_WEB_SIDE_REBUILD_OFFER || saved.status == FIELD_WEB_SIDE_TRADE_OFFER ||
             saved.status == FIELD_WEB_SIDE_SOG_CONFIRM) && current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_WITHHELD;
            saved.day = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES && profile_available && field_web_dl_retractable(saved.status)) {
            if ((saved.status == FIELD_WEB_SIDE_DL_DRAFT || saved.status == FIELD_WEB_SIDE_DL_VERIFY) &&
                current_reply_time(dl_statement_record(saved.sector))) {
                saved.status = FIELD_WEB_SIDE_DL_UNVERIFIED;
            } else if (current_callous_loss_reply()) {
                saved.status = FIELD_WEB_SIDE_WITHHELD;
                saved.day = 0;
            }
        }
        if (saved.id == FIELD_WEB_SIDE_ARULCO_VACATIONS && vacations_may_withdraw(saved.status) &&
            current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_WITHHELD;
            saved.alternate_sector = 0;
            saved.day = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_AFS &&
            (saved.status == FIELD_WEB_SIDE_REBUILD_OFFER || saved.status == FIELD_WEB_SIDE_TRADE_OFFER ||
             (saved.status >= FIELD_WEB_SIDE_AFS_LOCAL_OFFER && saved.status <= FIELD_WEB_SIDE_AFS_REPLACE)) &&
            current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_WITHHELD;
            saved.alternate_sector = 0;
            saved.day = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_RENEGADE && field_web_rr_may_withdraw(saved.status) &&
            current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_RR_DISPUTE;
            saved.alternate_sector = 0;
            saved.day = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_BLOODY_GROUNDS && field_web_bg_may_withdraw(saved.status) &&
            current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_BG_DISPUTE;
            saved.day = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM) {
            if (field_web_fff_may_withdraw(saved.status) && current_callous_loss_reply()) {
                saved.status = FIELD_WEB_SIDE_FFF_DISPUTE;
                saved.alternate_sector = 0;
                saved.day = 0;
            }
            fff_choose_destination(supply, saved);
        }
        if (saved.id == FIELD_WEB_SIDE_SWEET_REVENGE &&
            !field_web_side_expire(&saved, GetWorldDay(), GetWorldHour()) &&
            field_web_sr_may_withdraw(saved.status) && current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_SR_DISPUTE;
            saved.day = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_SAN_AMARO &&
            !field_web_side_expire(&saved, GetWorldDay(), GetWorldHour()) &&
            field_web_sa_may_withdraw(saved.status) && current_callous_loss_reply()) {
            saved.status = FIELD_WEB_SIDE_SA_DISPUTE;
            saved.day = 0;
            saved.alternate_sector = 0;
        }
        if (saved.id == FIELD_WEB_SIDE_SAN_AMARO && saved.status == FIELD_WEB_SIDE_TRADE_OFFER) {
            const uint8_t other = SECTORY(saved.sector) == 14 ? SECTOR(15, 15) : SECTOR(15, 14);
            saved.alternate_sector = san_amaro_stop(supply_location(supply, other)) ? other : saved.sector;
        }
        field_web_side_expire(&saved, GetWorldDay(), GetWorldHour());
        return saved;
    }
    if (!profile_available) return {};
    const auto conduct = field_web_conduct_mode(conduct_scores());
    if (supply.id == FIELD_WEB_SIDE_SOG69) return sog_supply_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES) return dl_editorial_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_ARULCO_VACATIONS)
        return vacations_transport_offer(supply, current_callous_loss_reply() ? FIELD_WEB_CONDUCT_RUTHLESS : conduct);
    if (supply.id == FIELD_WEB_SIDE_AIMNAS) return aimnas_driver_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_AFS)
        return afs_workshop_offer(supply, current_callous_loss_reply() ? FIELD_WEB_CONDUCT_RUTHLESS : conduct);
    if (supply.id == FIELD_WEB_SIDE_RENEGADE) return rr_broker_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_BLOODY_GROUNDS) return bg_recovery_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_SWEET_REVENGE) return sr_return_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_SAN_AMARO) return san_amaro_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_CRITICAL_EDGE) return critical_edge_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_HARD_TO_DIE) return hard_to_die_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_RUBICON) return rubicon_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM) {
        auto offer = fff_support_offer(supply, conduct);
        offer.alternate_sector = offer.sector;
        fff_choose_destination(supply, offer);
        return offer;
    }
    if (conduct == FIELD_WEB_CONDUCT_MIXED) return {};
    if (supply.id == FIELD_WEB_SIDE_URBAN_CHAOS) return urban_workshop_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_VENGEANCE) return vengeance_workshop_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_WILDFIRE) return wildfire_delivery_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_SIERRA_GORDA) return sierra_mountain_offer(supply, conduct);
    if (supply.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS || supply.id == FIELD_WEB_SIDE_SHADY_JOB) {
        const bool known = supply.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS ? back_to_business_job_complete() :
            shady_assignment_known();
        if (gWorldSectorX < 1 || gWorldSectorX > 16 || gWorldSectorY < 1 || gWorldSectorY > 16 ||
            gbWorldSectorZ != 0 || !known) return {};
        const auto base = supply_location(supply, SECTOR(gWorldSectorX, gWorldSectorY));
        if (!supply_secure(base)) return {};
        auto offer = field_web_side_offer(supply.id, true, conduct);
        offer.sector = SECTOR(base.x, base.y);
        if (field_web_side_pair(offer.id, offer.status)) {
            const int forward = known_supply_neighbor(base);
            if (forward < 0) return {};
            offer.alternate_sector = static_cast<uint8_t>(forward);
        }
        return offer;
    }
    if (supply.id == FIELD_WEB_SIDE_OMERTA)
        return field_web_side_offer(supply.id, omerta_report_confirmed(supply), conduct);
    if (supply.id == FIELD_WEB_SIDE_TRACONA || supply.id == FIELD_WEB_SIDE_TRACONA_EXPANDED) {
        for (const auto &report : gCampaignStats.mIncidentVector) {
            const auto base = supply_location(supply, report.usSector);
            if (!field_web_tracona_report(report.usLevel, report.usParticipants[CAMPAIGNHISTORY_SD_MERC], report.usTime) ||
                !supply_secure(base)) continue;
            auto offer = field_web_side_offer(supply.id, true, conduct);
            offer.sector = report.usSector;
            if (supply.id == FIELD_WEB_SIDE_TRACONA_EXPANDED) {
                const int forward = known_supply_neighbor(base);
                if (forward < 0) continue;
                offer.alternate_sector = static_cast<uint8_t>(forward);
            }
            return offer;
        }
        return {};
    }
    if (supply.id == FIELD_WEB_SIDE_NIGHT_OPS || supply.id == FIELD_WEB_SIDE_BIOHAZARD) {
        const auto &incidents = gCampaignStats.mIncidentVector;
        for (auto report = incidents.rbegin(); report != incidents.rend(); ++report) {
            const auto mercs = report->usParticipants[CAMPAIGNHISTORY_SD_MERC];
            const bool qualifies = supply.id == FIELD_WEB_SIDE_NIGHT_OPS ?
                field_web_night_incident(report->usIncidentFlags & INCIDENT_WIN, true, report->usLevel, mercs, report->usTime) :
                field_web_biohazard_incident(report->usWounds[CAMPAIGNHISTORY_SD_MERC], report->usLevel, mercs, report->usTime);
            if (!qualifies || !supply_secure(supply_location(supply, report->usSector))) continue;
            auto offer = field_web_side_offer(supply.id, true, conduct);
            offer.sector = report->usSector;
            return offer;
        }
        return {};
    }
    if (!supply_secure(supply)) return {};
    for (const auto &contact : forum_contacts)
        if (std::strcmp(contact.campaign, supply.campaign) == 0)
            return field_web_side_offer(supply.id, FieldWebContactMet(contact), conduct);
    return {};
}

bool file_supply_refusal(FieldWebSideEvent &event)
{
    if (event.id == FIELD_WEB_SIDE_CRITICAL_EDGE && event.status == FIELD_WEB_SIDE_CE_MISSED)
        return AddFieldWebAdminEmail(field_web_forum_rank(read_run_id() ^
            field_web_hash("critical-edge-missed-dispatch")), FIELD_WEB_ADMIN_CE_MISSED);
    if (event.id == FIELD_WEB_SIDE_SAN_AMARO) {
        const bool missed = event.status == FIELD_WEB_SIDE_SA_MISSED;
        if (missed || event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_SA_DISPUTE) {
            const auto key = field_web_forum_rank(read_run_id() ^
                field_web_hash(missed ? "san-amaro-shop-missed" : "san-amaro-shop-refusal"));
            if (!AddFieldWebAdminEmail(key, missed ? FIELD_WEB_ADMIN_SA_MISSED : FIELD_WEB_ADMIN_SA_REFUSED))
                return false;
            if (!missed) event.status = FIELD_WEB_SIDE_SA_REFUSED;
        }
        return true;
    }
    if (event.id == FIELD_WEB_SIDE_SWEET_REVENGE) {
        const bool dispute = event.status == FIELD_WEB_SIDE_SR_DISPUTE;
        const bool missed = event.status == FIELD_WEB_SIDE_SR_MISSED;
        if (dispute || missed || event.status == FIELD_WEB_SIDE_WITHHELD) {
            const auto key = field_web_forum_rank(read_run_id() ^
                field_web_hash(missed ? "sr-missed-pickup" : "sr-withdrawal"));
            const auto notice = missed ? FIELD_WEB_ADMIN_SR_MISSED :
                dispute ? FIELD_WEB_ADMIN_SR_REFUSED_LOSS : FIELD_WEB_ADMIN_SR_REFUSED;
            if (!AddFieldWebAdminEmail(key, notice)) return false;
            if (!missed) event.status = dispute ? FIELD_WEB_SIDE_SR_REFUSED_LOSS : FIELD_WEB_SIDE_SR_REFUSED;
        }
        return true;
    }
    if (event.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM &&
        (event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_FFF_DISPUTE)) {
        const bool dispute = event.status == FIELD_WEB_SIDE_FFF_DISPUTE;
        const auto key = field_web_forum_rank(run_key ^ field_web_hash("fff-support-withdrawal"));
        if (!AddFieldWebAdminEmail(key, dispute ? FIELD_WEB_ADMIN_FFF_REFUSED_LOSS : FIELD_WEB_ADMIN_FFF_REFUSED))
            return false;
        event.status = dispute ? FIELD_WEB_SIDE_FFF_REFUSED_LOSS : FIELD_WEB_SIDE_FFF_REFUSED;
        return true;
    }
    if (event.id == FIELD_WEB_SIDE_BLOODY_GROUNDS &&
        (event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_BG_DISPUTE)) {
        const bool dispute = event.status == FIELD_WEB_SIDE_BG_DISPUTE;
        const auto key = field_web_forum_rank(run_key ^ field_web_hash("bg-recovery-withdrawal"));
        if (!AddFieldWebAdminEmail(key, dispute ? FIELD_WEB_ADMIN_BG_REFUSED_LOSS : FIELD_WEB_ADMIN_BG_REFUSED))
            return false;
        event.status = dispute ? FIELD_WEB_SIDE_BG_REFUSED_LOSS : FIELD_WEB_SIDE_BG_REFUSED;
        return true;
    }
    if (event.id == FIELD_WEB_SIDE_RENEGADE &&
        (event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_RR_DISPUTE)) {
        const bool dispute = event.status == FIELD_WEB_SIDE_RR_DISPUTE;
        const auto key = field_web_forum_rank(run_key ^ field_web_hash("rr-broker-withdrawal"));
        if (!AddFieldWebAdminEmail(key, dispute ? FIELD_WEB_ADMIN_RR_REFUSED_LOSS : FIELD_WEB_ADMIN_RR_REFUSED))
            return false;
        event.status = dispute ? FIELD_WEB_SIDE_RR_REFUSED_LOSS : FIELD_WEB_SIDE_RR_REFUSED;
        return true;
    }
    if (event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES &&
        (event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_DL_UNVERIFIED)) {
        const bool rumor = event.status == FIELD_WEB_SIDE_DL_UNVERIFIED;
        const auto key = field_web_forum_rank(run_key ^ field_web_hash(rumor ? "dl-rumor-retraction" : "dl-loss-retraction"));
        if (!AddFieldWebAdminEmail(key, rumor ? FIELD_WEB_ADMIN_DL_RETRACTED_RUMOR : FIELD_WEB_ADMIN_DL_RETRACTED_LOSS))
            return false;
        event.status = rumor ? FIELD_WEB_SIDE_DL_RETRACTED_RUMOR : FIELD_WEB_SIDE_DL_RETRACTED_LOSS;
        event.day = 0;
        return true;
    }
    if (event.status != FIELD_WEB_SIDE_WITHHELD) return true;
    if (event.id == FIELD_WEB_SIDE_SHADY_JOB) {
        if (!AddFieldWebAdminEmail(field_web_forum_rank(run_key ^ field_web_hash("shady-brief-note")),
                                  FIELD_WEB_ADMIN_SHADY_WITHDRAWAL)) return false;
        event.status = FIELD_WEB_SIDE_SHADY_WITHDRAWN;
    } else if (event.id == FIELD_WEB_SIDE_SOG69) {
        if (!AddFieldWebAdminEmail(field_web_forum_rank(run_key ^ field_web_hash("sog-field-letter")),
                                  FIELD_WEB_ADMIN_SOG_REFUSAL)) return false;
        event.status = FIELD_WEB_SIDE_SOG_REFUSED;
    } else if (event.id == FIELD_WEB_SIDE_ARULCO_VACATIONS) {
        if (!AddFieldWebAdminEmail(field_web_forum_rank(run_key ^ field_web_hash("av-return-transport")),
                                  FIELD_WEB_ADMIN_AV_REFUSAL)) return false;
        event.status = FIELD_WEB_SIDE_AV_REFUSED;
    }
    return true;
}

void notify_supply_refusal(FieldWebConductMode mode)
{
    const auto *supply = campaign_supply();
    if (!supply || (supply->id != FIELD_WEB_SIDE_SOG69 && supply->id != FIELD_WEB_SIDE_DEIDRANNA_LIVES &&
        supply->id != FIELD_WEB_SIDE_ARULCO_VACATIONS && supply->id != FIELD_WEB_SIDE_RENEGADE &&
        supply->id != FIELD_WEB_SIDE_BLOODY_GROUNDS &&
        supply->id != FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM &&
        supply->id != FIELD_WEB_SIDE_SWEET_REVENGE && supply->id != FIELD_WEB_SIDE_SAN_AMARO &&
        (supply->id != FIELD_WEB_SIDE_SHADY_JOB || mode != FIELD_WEB_CONDUCT_RUTHLESS))) return;
    if ((supply->id == FIELD_WEB_SIDE_ARULCO_VACATIONS || supply->id == FIELD_WEB_SIDE_RENEGADE ||
         supply->id == FIELD_WEB_SIDE_BLOODY_GROUNDS || supply->id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM ||
         supply->id == FIELD_WEB_SIDE_SWEET_REVENGE || supply->id == FIELD_WEB_SIDE_SAN_AMARO) &&
        mode != FIELD_WEB_CONDUCT_RUTHLESS &&
        !current_callous_loss_reply()) return;
    auto event = campaign_supply_offer(*supply);
    if ((event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_DL_UNVERIFIED ||
         event.status == FIELD_WEB_SIDE_RR_DISPUTE || event.status == FIELD_WEB_SIDE_BG_DISPUTE ||
         event.status == FIELD_WEB_SIDE_FFF_DISPUTE || event.status == FIELD_WEB_SIDE_SR_DISPUTE ||
         event.status == FIELD_WEB_SIDE_SA_DISPUTE) &&
        (file_supply_refusal(event) || event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES ||
         event.id == FIELD_WEB_SIDE_ARULCO_VACATIONS || event.id == FIELD_WEB_SIDE_RENEGADE ||
         event.id == FIELD_WEB_SIDE_BLOODY_GROUNDS || event.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM ||
         event.id == FIELD_WEB_SIDE_SWEET_REVENGE || event.id == FIELD_WEB_SIDE_SAN_AMARO))
        field_web_side_save(side_event_data(), event);
}

bool eligible_supply_merc(const SOLDIERTYPE *soldier, const CampaignSupply &supply)
{
    return soldier && soldier->bActive && soldier->bInSector && soldier->bTeam == gbPlayerNum &&
        soldier->stats.bLife >= OKLIFE && !soldier->flags.fBetweenSectors &&
        soldier->bAssignment != ASSIGNMENT_POW && soldier->bAssignment != ASSIGNMENT_DEAD &&
        !(soldier->flags.uiStatusFlags & (SOLDIER_VEHICLE | SOLDIER_ROBOT)) &&
        soldier->sSectorX == supply.x && soldier->sSectorY == supply.y &&
        soldier->bSectorZ == 0 && !TileIsOutOfBounds(soldier->sGridNo);
}

SOLDIERTYPE *supply_recipient(const CampaignSupply &supply)
{
    if (!gfWorldLoaded || gWorldSectorX != supply.x || gWorldSectorY != supply.y ||
        gbWorldSectorZ != 0 || (gTacticalStatus.uiFlags & INCOMBAT) || !supply_secure(supply))
        return nullptr;
    for (auto *soldier : MercPtrs)
        if (eligible_supply_merc(soldier, supply)) return soldier;
    return nullptr;
}

struct RecoveryStock {
    INT32 index = -1;
    unsigned count = 0;
};

struct BloodyGroundsInventory {
    RecoveryStock tools;
    RecoveryStock medical;
};

BloodyGroundsInventory bg_local_inventory(const SOLDIERTYPE &recipient)
{
    BloodyGroundsInventory inventory;
    for (size_t index = 0; index < gWorldItems.size(); ++index) {
        auto &item = gWorldItems[index];
        constexpr UINT16 excluded = WORLD_ITEM_ARMED_BOMB | WORLD_ITEM_DONTRENDER |
            WORLD_ITEM_MOVE_ASSIGNMENT_IGNORE;
        if (!item.fExists || item.bVisible != VISIBLE || !item.object.exists() ||
            item.object.usItem >= MAXITEMS || !(item.usFlags & WORLD_ITEM_REACHABLE) ||
            (item.usFlags & excluded) || TileIsOutOfBounds(item.sGridNo) ||
            item.ubLevel != recipient.pathing.bLevel || item.sGridNo == recipient.sGridNo) continue;
        const auto &type = Item[item.object.usItem];
        RecoveryStock *stock = type.toolkit ? &inventory.tools :
            (type.firstaidkit || type.medicalkit) ? &inventory.medical : nullptr;
        if (!stock) continue;
        bool safe = true;
        for (unsigned entry = 0; entry < item.object.ubNumberOfObjects; ++entry)
            safe &= item.object[entry]->data.bTrap <= 0;
        if (!safe) continue;
        if (stock->index < 0) stock->index = static_cast<INT32>(index);
        stock->count += item.object.ubNumberOfObjects;
    }
    return inventory;
}

uint8_t bg_move_recovery_stack(const SOLDIERTYPE &recipient, INT32 index)
{
    if (index < 0) return 0;
    const auto &source = gWorldItems[index];
    const auto from = source.sGridNo;
    const auto level = source.ubLevel;
    const auto owner = source.soldierID;
    auto remaining = source.object;
    const auto count = remaining.ubNumberOfObjects;
    constexpr UINT16 placement = WOLRD_ITEM_FIND_SWEETSPOT_FROM_GRIDNO | WORLD_ITEM_GRIDNO_NOT_SET_USE_ENTRY_POINT;
    const UINT16 flags = source.usFlags & ~placement;
    const auto limit = ItemSlotLimit(&remaining, STACK_SIZE_LIMIT);
    std::vector<INT32> placed;
    bool complete = true;
    while (remaining.exists()) {
        OBJECTTYPE chunk;
        const auto size = std::min(limit, remaining.ubNumberOfObjects);
        INT32 destination = -1;
        if (!size || remaining.MoveThisObjectTo(chunk, size) ||
            !AddItemToPoolAndGetIndex(recipient.sGridNo, &chunk, VISIBLE, level, flags, -1, owner, &destination)) {
            complete = false;
            break;
        }
        placed.push_back(destination);
        const auto &arrived = gWorldItems[destination];
        if (arrived.bVisible != VISIBLE || arrived.sGridNo != recipient.sGridNo || arrived.ubLevel != level) {
            complete = false;
            break;
        }
    }
    if (complete && RemoveItemFromPool(from, index, level)) return count;
    for (const auto destination : placed) {
        const auto &arrived = gWorldItems[destination];
        RemoveItemFromPool(arrived.sGridNo, destination, arrived.ubLevel);
    }
    return 0;
}

void collect_bg_recovery(const CampaignSupply &stop, FieldWebSideEvent event)
{
    if (!field_web_bg_ready(event, GetWorldDay())) return;
    const auto *recipient = supply_recipient(stop);
    if (!recipient) return;
    const auto inventory = bg_local_inventory(*recipient);
    const uint8_t tools = event.status == FIELD_WEB_SIDE_BG_MEDICAL ? 0 :
        bg_move_recovery_stack(*recipient, inventory.tools.index);
    const uint8_t medical = event.status == FIELD_WEB_SIDE_BG_TOOLS ? 0 :
        bg_move_recovery_stack(*recipient, inventory.medical.index);
    if (field_web_bg_record_recovery(&event, GetWorldDay(), tools, medical))
        field_web_side_save(side_event_data(), event);
}

struct SupplyPayment { OBJECTTYPE *object; unsigned index; };
using SupplyItemFlag = BOOLEAN INVTYPE::*;

SupplyPayment sector_supply_payment(const CampaignSupply &supply, UINT16 item, SupplyItemFlag flag = nullptr)
{
    if (item != NOTHING) {
        for (auto *soldier : MercPtrs) {
            if (!eligible_supply_merc(soldier, supply)) continue;
            for (size_t slot = 0; slot < soldier->inv.size(); ++slot) {
                auto &object = soldier->inv[slot];
                if (!object.exists() || object.usItem >= MAXITEMS) continue;
                if (flag ? !(Item[object.usItem].*flag) : object.usItem != item) continue;
                for (unsigned index = 0; index < object.ubNumberOfObjects; ++index)
                    if (object[index]->data.objectStatus > 0) return {&object, index};
            }
        }
    }
    return {};
}

bool hand_over_local_supply(const CampaignSupply &stop, UINT16 item, SupplyItemFlag flag)
{
    if (!supply_recipient(stop)) return false;
    const auto payment = sector_supply_payment(stop, item, flag);
    return payment.object && payment.object->RemoveObjectAtIndex(payment.index);
}

void fff_accept_local_donation(const CampaignSupply &stop, FieldWebSideEvent event)
{
    if (field_web_fff_reopen(&event, SECTOR(stop.x, stop.y), GetWorldDay()) &&
        hand_over_local_supply(stop, FIRSTAIDKIT, &INVTYPE::firstaidkit))
        field_web_side_save(side_event_data(), event);
}

void sr_accept_restitution(const CampaignSupply &stop, FieldWebSideEvent event)
{
    if (field_web_sr_repay(&event, GetWorldDay()) && hand_over_local_supply(stop, CANTEEN, &INVTYPE::canteen))
        field_web_side_save(side_event_data(), event);
}

SupplyPayment campaign_supply_payment(const CampaignSupply &supply, uint8_t status)
{
    if (status >= FIELD_WEB_SIDE_B2B_DISPATCH && status <= FIELD_WEB_SIDE_B2B_CASH)
        return sector_supply_payment(supply, CANTEEN);
    if (status == FIELD_WEB_SIDE_WILDFIRE_DONATE)
        return sector_supply_payment(supply, CANTEEN);
    if (status == FIELD_WEB_SIDE_URBAN_TOOLS || status == FIELD_WEB_SIDE_URBAN_MEDICAL)
        return sector_supply_payment(supply, CANTEEN);
    if (status == FIELD_WEB_SIDE_AV_TOOLS) return sector_supply_payment(supply, CANTEEN);
    if (status == FIELD_WEB_SIDE_AV_PROVISIONS) return sector_supply_payment(supply, TOOLKIT);
    if (status == FIELD_WEB_SIDE_AIMNAS_RETURN) return sector_supply_payment(supply, TOOLKIT, &INVTYPE::toolkit);
    if (status == FIELD_WEB_SIDE_RR_TOOL_TRADE) return sector_supply_payment(supply, FIRSTAIDKIT, &INVTYPE::firstaidkit);
    if (status == FIELD_WEB_SIDE_RR_AID_TRADE) return sector_supply_payment(supply, WIRECUTTERS, &INVTYPE::wirecutters);
    const bool first_aid = status == FIELD_WEB_SIDE_AID_WAIT || status == FIELD_WEB_SIDE_BIOHAZARD_AID ||
        status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE || status == FIELD_WEB_SIDE_EXPANDED_ARRIVAL ||
        status == FIELD_WEB_SIDE_SIERRA_AID || status == FIELD_WEB_SIDE_URBAN_SERVICE;
    const UINT16 requested = first_aid ? FIRSTAIDKIT :
        status == FIELD_WEB_SIDE_MEDICAL_TRADE || status == FIELD_WEB_SIDE_SIERRA_SWAP ? CANTEEN : NOTHING;
    return sector_supply_payment(supply, requested);
}

struct WorkshopInventory {
    OBJECTTYPE *item;
    unsigned index;
    INT16 target;
    unsigned toolkits, worn;
};

WorkshopInventory afs_workshop_inventory(const CampaignSupply &stop)
{
    WorkshopInventory result{};
    for (auto *soldier : MercPtrs) {
        if (!eligible_supply_merc(soldier, stop)) continue;
        for (size_t slot = 0; slot < soldier->inv.size(); ++slot) {
            auto &object = soldier->inv[slot];
            if (!object.exists() || object.usItem >= MAXITEMS) continue;
            const auto &item = Item[object.usItem];
            const bool equipment = (item.usItemClass & (IC_WEAPON | IC_ARMOUR)) != 0;
            for (unsigned index = 0; index < object.ubNumberOfObjects; ++index) {
                const auto &data = object[index]->data;
                if (data.objectStatus <= 0) continue;
                if (item.toolkit) ++result.toolkits;
                if (!item.repairable || item.toolkit ||
                    (gGameExternalOptions.fAdvRepairSystem && gGameExternalOptions.fOnlyRepairGunsArmour && !equipment))
                    continue;
                const int cap = gGameExternalOptions.fAdvRepairSystem && equipment ?
                    std::min<int>(100, data.sRepairThreshold) : 100;
                if (data.objectStatus >= cap) continue;
                ++result.worn;
                if (!result.item) {
                    result.item = &object;
                    result.index = index;
                    result.target = std::min(cap, data.objectStatus + 10);
                }
            }
        }
    }
    return result;
}

// These merchants are registered as repair dealers in Arulco Folding Stock.
constexpr UINT8 afs_repair_profiles[] = {74, 128, 130};

CampaignSupply afs_dealer_stop(const CampaignSupply &supply, UINT8 profile_id)
{
    const auto &profile = gMercProfiles[profile_id];
    if (profile.bMercStatus != MERC_IS_DEAD && !profile.bSectorZ && HasFieldWebEncounter(profile_id)) {
        const int dealer = GetArmsDealerIDFromMercID(profile_id);
        const CampaignSupply stop{supply.campaign, supply.id, profile.sSectorX, profile.sSectorY};
        if (dealer >= 0 && DoesDealerDoRepairs(dealer) && !gArmsDealerStatus[dealer].fOutOfBusiness &&
            known_surface_supply_stop(stop))
            return stop;
    }
    return {supply.campaign, supply.id, 0, 0};
}

bool afs_workshop_evidence(const CampaignSupply &stop)
{
    if (!known_surface_supply_stop(stop)) return false;
    for (const auto profile_id : afs_repair_profiles) {
        const auto dealer = afs_dealer_stop(stop, profile_id);
        if (dealer.x == stop.x && dealer.y == stop.y) return true;
    }
    for (const auto *soldier : MercPtrs) {
        const auto *vehicle = known_ground_supply_vehicle(soldier);
        if (vehicle && vehicle->sSectorX == stop.x && vehicle->sSectorY == stop.y) return true;
    }
    return sector_supply_payment(stop, TOOLKIT, &INVTYPE::toolkit).object != nullptr;
}

FieldWebSideEvent afs_workshop_offer(const CampaignSupply &supply, FieldWebConductMode conduct)
{
    auto offer = field_web_side_offer(supply.id, true, conduct);
    if (!offer.id) return {};
    auto stop = supply;
    const CampaignSupply current{supply.campaign, supply.id, gWorldSectorX, gWorldSectorY};
    if (!gbWorldSectorZ && afs_workshop_evidence(current)) stop = current;
    if (!stop.x) {
        for (const auto profile_id : afs_repair_profiles) {
            stop = afs_dealer_stop(supply, profile_id);
            if (stop.x) break;
        }
    }
    if (!stop.x) {
        for (const auto *soldier : MercPtrs) {
            const auto *vehicle = known_ground_supply_vehicle(soldier);
            if (!vehicle) continue;
            const CampaignSupply parked{supply.campaign, supply.id, vehicle->sSectorX, vehicle->sSectorY};
            if (!known_surface_supply_stop(parked)) continue;
            stop = parked;
            break;
        }
    }
    if (!stop.x) return {};
    offer.sector = SECTOR(stop.x, stop.y);
    if (offer.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        int next = -1;
        for (const auto profile_id : afs_repair_profiles) {
            const auto dealer = afs_dealer_stop(supply, profile_id);
            if (dealer.x && (dealer.x != stop.x || dealer.y != stop.y)) {
                next = SECTOR(dealer.x, dealer.y);
                break;
            }
        }
        if (next < 0) next = known_supply_neighbor(stop, true);
        if (next < 0) offer.status = FIELD_WEB_SIDE_AFS_LOCAL_OFFER;
        else offer.alternate_sector = static_cast<uint8_t>(next);
    }
    return offer;
}

uint8_t *militia_data(uint8_t sector)
{
    return reinterpret_cast<uint8_t *>(SectorInfo[sector].bPadding) + militia_pledge_padding;
}

bool local_militia_safe()
{
    return gfWorldLoaded && gWorldSectorX >= 1 && gWorldSectorX <= 16 &&
        gWorldSectorY >= 1 && gWorldSectorY <= 16 && gbWorldSectorZ == 0 &&
        !(gTacticalStatus.uiFlags & INCOMBAT) &&
        GetSectorFlagStatus(gWorldSectorX, gWorldSectorY, 0, SF_ALREADY_VISITED) &&
        SectorOursAndPeaceful(gWorldSectorX, gWorldSectorY, 0);
}

bool can_train_local_militia(SOLDIERTYPE *soldier, bool mobile)
{
    return mobile ? CanCharacterTrainMobileMilitia(soldier) : CanCharacterTrainMilitia(soldier);
}

bool local_paid_militia_course(bool mobile)
{
    if (!local_militia_safe()) return false;
    const auto &sector = SectorInfo[SECTOR(gWorldSectorX, gWorldSectorY)];
    if (!(mobile ? sector.fMobileMilitiaTrainingPaid : sector.fMilitiaTrainingPaid)) return false;
    const CampaignSupply local{nullptr, 0, gWorldSectorX, gWorldSectorY};
    for (auto *soldier : MercPtrs)
        if (eligible_supply_merc(soldier, local) && soldier->bAssignment == (mobile ? TRAIN_MOBILE : TRAIN_TOWN) &&
            can_train_local_militia(soldier, mobile))
            return true;
    return false;
}

bool any_local_paid_militia_course()
{
    return local_paid_militia_course(false) || local_paid_militia_course(true);
}

bool local_militia_training_site()
{
    if (!local_militia_safe()) return false;
    const CampaignSupply local{nullptr, 0, gWorldSectorX, gWorldSectorY};
    const auto pledge = field_web_militia_load(militia_data(SECTOR(local.x, local.y)));
    for (auto *soldier : MercPtrs) {
        if (!eligible_supply_merc(soldier, local)) continue;
        if (CanCharacterTrainMobileMilitia(soldier)) return true;
        if (CanCharacterTrainMilitia(soldier) && (pledge.pledge != FIELD_WEB_MILITIA_AVAILABLE ||
            pledge.appeal != FIELD_WEB_MILITIA_NO_APPEAL ||
            !IsMilitiaTrainableFromSoldiersSectorMaxed(soldier, GREEN_MILITIA)))
            return true;
    }
    return false;
}

void handle_militia_action(Command command)
{
    if (site.page != FIELD_WEB_FUNDRAISER || (!local_militia_training_site() && !any_local_paid_militia_course())) return;
    if (command == MILITIA_OPEN) {
        site.detail = militia_detail;
        return;
    }
    if (site.detail != militia_detail) return;
    auto *data = militia_data(SECTOR(gWorldSectorX, gWorldSectorY));
    auto pledge = field_web_militia_load(data);
    if (command == MILITIA_PROMISE) {
        if (!field_web_militia_promise(&pledge, GetWorldTotalMin())) return;
    } else {
        if (!field_web_militia_deliver(&pledge, GetWorldTotalMin())) return;
        const CampaignSupply local{nullptr, 0, gWorldSectorX, gWorldSectorY};
        const auto payment = sector_supply_payment(local, FIRSTAIDKIT);
        if (!payment.object || !payment.object->RemoveObjectAtIndex(payment.index)) return;
    }
    field_web_militia_save(data, pledge);
}

void handle_militia_material(Command command, int value)
{
    if (!local_militia_safe()) return;
    auto *data = militia_data(SECTOR(gWorldSectorX, gWorldSectorY));
    auto event = field_web_militia_load(data);
    const auto now = GetWorldTotalMin();
    switch (command) {
    case MILITIA_BOOK:
        if (site.page != FIELD_WEB_FUNDRAISER || site.detail != militia_detail ||
            !fundraiser.active || !local_militia_training_site() ||
            field_web_conduct_mode(conduct_scores()) != FIELD_WEB_CONDUCT_UNPREDICTABLE ||
            !field_web_militia_book(&event, now, value != 0)) return;
        break;
    case MILITIA_APPEAL:
        if ((site.page == FIELD_WEB_FORUM || (site.page == FIELD_WEB_FUNDRAISER && site.detail == militia_detail)) &&
            fundraiser.active && (any_local_paid_militia_course() || event.appeal != FIELD_WEB_MILITIA_NO_APPEAL)) {
            field_web_open(&site, FIELD_WEB_FORUM);
            forum_recent = false;
            site.detail = militia_forum_detail;
        }
        return;
    case MILITIA_PUBLISH:
        if (site.page != FIELD_WEB_FORUM || site.detail != militia_forum_detail ||
            !fundraiser.active || !local_paid_militia_course(value != 0) || !field_web_militia_post(&event, now, value != 0))
            return;
        break;
    case MILITIA_FUND:
        if (site.page == FIELD_WEB_FORUM && site.detail == militia_forum_detail) {
            field_web_open(&site, FIELD_WEB_FUNDRAISER);
            site.detail = militia_detail;
        }
        return;
    case MILITIA_COLLECT: {
        if (site.page != FIELD_WEB_FUNDRAISER || site.detail != militia_detail ||
            !local_paid_militia_course(event.mobile_appeal))
            return;
        const auto count = field_web_militia_material(event, now);
        const CampaignSupply local{nullptr, 0, gWorldSectorX, gWorldSectorY};
        auto *recipient = supply_recipient(local);
        OBJECTTYPE kit;
        if (!count || !recipient || !CreateItems(FIRSTAIDKIT, 100, count, &kit) ||
            !AddItemToPool(recipient->sGridNo, &kit, VISIBLE, recipient->pathing.bLevel, WORLD_ITEM_REACHABLE, -1))
            return;
        event.appeal = FIELD_WEB_MILITIA_COLLECTED;
        break;
    }
    default: return;
    }
    field_web_militia_save(data, event);
}

UINT16 supply_catalog_item(UINT16 standard, SupplyItemFlag flag)
{
    if (Item[standard].*flag) return standard;
    for (UINT16 item = 1; item < std::min<UINT32>(gMAXITEMS_READ, MAXITEMS); ++item)
        if (Item[item].*flag) return item;
    return NOTHING;
}

void collect_campaign_supplies(const CampaignSupply &supply, FieldWebSideEvent event)
{
    if (event.id == FIELD_WEB_SIDE_SAN_AMARO && !san_amaro_stop(supply)) return;
    if ((event.id == FIELD_WEB_SIDE_CRITICAL_EDGE || event.id == FIELD_WEB_SIDE_HARD_TO_DIE ||
         event.id == FIELD_WEB_SIDE_RUBICON) &&
        !known_surface_supply_stop(supply)) return;
    auto next = event;
    if (!field_web_side_collect(&next, GetWorldDay(), GetWorldHour())) return;
    auto *recipient = supply_recipient(supply);
    if (!recipient) return;
    switch (event.status) {
    case FIELD_WEB_SIDE_SA_CHECK:
        field_web_side_save(side_event_data(), next);
        return;
    case FIELD_WEB_SIDE_FFF_DISPATCH:
        if (known_ground_supply_route(supply, supply_location(supply, event.alternate_sector)))
            field_web_side_save(side_event_data(), next);
        return;
    case FIELD_WEB_SIDE_RR_INTRODUCTION:
        if (!AddFieldWebAdminEmail(field_web_forum_rank(run_key ^ field_web_hash("rr-supplier-introduction")),
                                  FIELD_WEB_ADMIN_RR_INTRODUCTION)) return;
        field_web_side_save(side_event_data(), next);
        return;
    case FIELD_WEB_SIDE_AFS_INVENTORY:
        if (!afs_workshop_evidence(supply)) return;
        field_web_side_save(side_event_data(), next);
        return;
    case FIELD_WEB_SIDE_AFS_PATCH: {
        const auto inventory = afs_workshop_inventory(supply);
        if (!inventory.item) return;
        (*inventory.item)[inventory.index]->data.objectStatus = inventory.target;
        field_web_side_save(side_event_data(), next);
        return;
    }
    default: break;
    }
    const bool departure = event.status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE;
    const bool dispatch = event.status == FIELD_WEB_SIDE_B2B_DISPATCH;
    const bool aimnas_dispatch = event.status == FIELD_WEB_SIDE_AIMNAS_DISPATCH;
    const bool aimnas_return = event.status == FIELD_WEB_SIDE_AIMNAS_RETURN;
    if ((aimnas_dispatch || aimnas_return) && !known_ground_supply_route(supply, supply_location(supply, event.alternate_sector)))
        return;
    if ((departure || dispatch) && (!supply_secure(supply_location(supply, event.alternate_sector)) ||
                                    !campaign_supply_payment(supply, event.status).object)) return;
    if (event.status == FIELD_WEB_SIDE_TRACONA_SIGNAL || event.status == FIELD_WEB_SIDE_SOG_CONFIRM ||
        event.status == FIELD_WEB_SIDE_DL_VERIFY ||
        departure || dispatch || aimnas_dispatch) {
        field_web_side_save(side_event_data(), next);
        return;
    }

    const bool donate_canteen = event.status == FIELD_WEB_SIDE_WILDFIRE_DONATE;
    const bool aid = event.status == FIELD_WEB_SIDE_AID_WAIT || event.status == FIELD_WEB_SIDE_BIOHAZARD_AID ||
        event.status == FIELD_WEB_SIDE_EXPANDED_ARRIVAL || event.status == FIELD_WEB_SIDE_SIERRA_AID ||
        event.status == FIELD_WEB_SIDE_URBAN_SERVICE;
    const bool urban_tools = event.status == FIELD_WEB_SIDE_URBAN_TOOLS;
    const bool urban_medical = event.status == FIELD_WEB_SIDE_URBAN_MEDICAL;
    const bool vacations_tools = event.status == FIELD_WEB_SIDE_AV_TOOLS;
    const bool vacations_provisions = event.status == FIELD_WEB_SIDE_AV_PROVISIONS;
    const bool rr_tools = event.status == FIELD_WEB_SIDE_RR_TOOL_TRADE;
    const bool rr_aid = event.status == FIELD_WEB_SIDE_RR_AID_TRADE;
    const bool rr_registered = event.status == FIELD_WEB_SIDE_RR_REGISTERED;
    const bool fff_transport = event.status == FIELD_WEB_SIDE_FFF_TRANSPORT;
    const bool fff_tools = event.status == FIELD_WEB_SIDE_FFF_TOOLS;
    const bool fff_medical = event.status == FIELD_WEB_SIDE_FFF_MEDICAL;
    const bool sr_full = event.status == FIELD_WEB_SIDE_SR_WINDOW || event.status == FIELD_WEB_SIDE_SR_REPAID;
    const bool sa_full = event.status == FIELD_WEB_SIDE_SA_BOOKED;
    const bool ce_full = event.status == FIELD_WEB_SIDE_CE_FULL;
    const bool hd_full = event.status == FIELD_WEB_SIDE_HD_FULL;
    const bool hd_tools = event.status == FIELD_WEB_SIDE_HD_TOOLS;
    const bool rubicon_full = event.status == FIELD_WEB_SIDE_RUBICON_FULL;
    const bool rubicon_repaid = event.status == FIELD_WEB_SIDE_RUBICON_REPAID;
    const INT32 cash = event.status == FIELD_WEB_SIDE_B2B_DELIVERY ? FIELD_WEB_B2B_DELIVERY_PAY :
                       event.status == FIELD_WEB_SIDE_B2B_CASH ? FIELD_WEB_B2B_SWAP_PAY : 0;
    const bool drop_reward = !aid && !donate_canteen && !cash && !aimnas_return;
    const auto payment = campaign_supply_payment(supply, event.status);
    if ((aid || donate_canteen || cash || event.status == FIELD_WEB_SIDE_MEDICAL_TRADE || event.status == FIELD_WEB_SIDE_B2B_TOOLS ||
         event.status == FIELD_WEB_SIDE_SIERRA_SWAP || urban_tools || urban_medical ||
         vacations_tools || vacations_provisions || aimnas_return || rr_tools || rr_aid) &&
        !payment.object) return;

    const bool clinic_supplies = event.status == FIELD_WEB_SIDE_BIOHAZARD_RESERVED || event.status == FIELD_WEB_SIDE_BIOHAZARD_FULL;
    const bool aimnas_long = event.status == FIELD_WEB_SIDE_AIMNAS_LONG;
    const bool afs_parts = event.status == FIELD_WEB_SIDE_AFS_BOOKED || event.status == FIELD_WEB_SIDE_AFS_REOPENED;
    const UINT16 extra_item = aimnas_long || ce_full || hd_full || rubicon_full ?
        supply_catalog_item(TOOLKIT, &INVTYPE::toolkit) :
        afs_parts ? supply_catalog_item(WIRECUTTERS, &INVTYPE::wirecutters) :
        fff_transport || sr_full || sa_full ? supply_catalog_item(FIRSTAIDKIT, &INVTYPE::firstaidkit) :
        fff_tools ? supply_catalog_item(WIRECUTTERS, &INVTYPE::wirecutters) :
        rr_registered || vacations_provisions || event.status == FIELD_WEB_SIDE_AV_BOOKED ? CANTEEN :
        event.status == FIELD_WEB_SIDE_NIGHT_BATTERIES ? BATTERIES :
        (event.status == FIELD_WEB_SIDE_OMERTA_CACHE || urban_tools || event.status == FIELD_WEB_SIDE_VENGEANCE_BOOKED) ?
            WIRECUTTERS : event.status == FIELD_WEB_SIDE_DL_BOOKED ? TOOLKIT : clinic_supplies ? MEDICKIT : NOTHING;
    OBJECTTYPE reward, previous, extra;
    if ((aimnas_long || afs_parts || ce_full || hd_full || rubicon_full) && extra_item == NOTHING) return;
    if (extra_item != NOTHING && !CreateItems(extra_item, 100, 1, &extra)) return;
    if (drop_reward) {
        const bool crew = event.status == FIELD_WEB_SIDE_LEGION_CREW;
        const bool toolbox = event.status == FIELD_WEB_SIDE_REBUILD_WAIT || event.status == FIELD_WEB_SIDE_B2B_TOOLS ||
            crew || supply.id == FIELD_WEB_SIDE_OMERTA || urban_tools || vacations_tools ||
            event.status == FIELD_WEB_SIDE_URBAN_REOPENED ||
            event.status == FIELD_WEB_SIDE_VENGEANCE_BOOKED ||
            event.status == FIELD_WEB_SIDE_VENGEANCE_CHECK_BENCH || event.status == FIELD_WEB_SIDE_VENGEANCE_REOPENED;
        const UINT16 item = supply.id == FIELD_WEB_SIDE_AIMNAS ? GAS_CAN :
            supply.id == FIELD_WEB_SIDE_AFS || rr_registered || rr_tools || fff_transport || fff_tools || sr_full ||
            sa_full || hd_tools || (event.id == FIELD_WEB_SIDE_SAN_AMARO && supply.y == 15) ?
                supply_catalog_item(TOOLKIT, &INVTYPE::toolkit) :
            rr_aid || fff_medical || event.id == FIELD_WEB_SIDE_SWEET_REVENGE || event.id == FIELD_WEB_SIDE_SAN_AMARO ||
            event.id == FIELD_WEB_SIDE_CRITICAL_EDGE || event.id == FIELD_WEB_SIDE_HARD_TO_DIE ||
            event.id == FIELD_WEB_SIDE_RUBICON ?
                supply_catalog_item(FIRSTAIDKIT, &INVTYPE::firstaidkit) : toolbox ? TOOLKIT :
            event.status == FIELD_WEB_SIDE_FFF_REOPENED ? CANTEEN :
            event.status == FIELD_WEB_SIDE_TRACONA_BATTERIES ? BATTERIES :
            event.status == FIELD_WEB_SIDE_URBAN_RETURN ? CANTEEN :
            event.status == FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR ? WIRECUTTERS : FIRSTAIDKIT;
        const unsigned medical_kits = field_web_shady_kits(event.status) +
            field_web_sierra_kits(event.status) + field_web_drassen_kits(event.status) + field_web_wildfire_kits(event.status);
        const bool pair = event.status == FIELD_WEB_SIDE_MEDICAL_WAIT || crew || event.status == FIELD_WEB_SIDE_SOG_RESERVED ||
            event.status == FIELD_WEB_SIDE_BIOHAZARD_FULL || event.status == FIELD_WEB_SIDE_BIOHAZARD_REOPENED ||
            event.status == FIELD_WEB_SIDE_TRACONA_MORNING || event.status == FIELD_WEB_SIDE_TRACONA_BATTERIES ||
            event.status == FIELD_WEB_SIDE_URBAN_SHARED || urban_medical || event.status == FIELD_WEB_SIDE_DL_PUBLISHED;
        const bool route_pair = event.status == FIELD_WEB_SIDE_EXPANDED_MAIN || event.status == FIELD_WEB_SIDE_EXPANDED_RESTORED;
        const bool full_fuel = event.status == FIELD_WEB_SIDE_AIMNAS_LONG || event.status == FIELD_WEB_SIDE_AIMNAS_FAR;
        const UINT8 count = (event.status == FIELD_WEB_SIDE_EXPANDED_FORWARD || event.status == FIELD_WEB_SIDE_SOG_WINDOW) ? 3 :
            medical_kits ? medical_kits : pair || route_pair || full_fuel || rr_aid || fff_medical || ce_full ||
            event.status == FIELD_WEB_SIDE_HD_MEDICAL || rubicon_full || rubicon_repaid ? 2 : 1;
        if ((fff_transport || fff_tools || sr_full || sa_full) && extra_item == NOTHING) return;
        if (item == NOTHING || !CreateItems(item, 100, count, &reward)) return;
    }
    if (payment.object) {
        previous = *payment.object;
        if (!payment.object->RemoveObjectAtIndex(payment.index)) return;
    }
    INT32 dropped = -1;
    if (cash && !BookFieldContractPayment(cash)) {
        *payment.object = previous;
        return;
    }
    if (drop_reward && !AddItemToPoolAndGetIndex(recipient->sGridNo, &reward, VISIBLE, recipient->pathing.bLevel,
                                          WORLD_ITEM_REACHABLE, -1, -1, &dropped)) {
        if (payment.object) *payment.object = previous;
        return;
    }
    if (extra_item != NOTHING && !AddItemToPool(recipient->sGridNo, &extra, VISIBLE, recipient->pathing.bLevel,
                                                WORLD_ITEM_REACHABLE, -1)) {
        const auto &item = gWorldItems[dropped];
        RemoveItemFromPool(item.sGridNo, dropped, item.ubLevel);
        if (payment.object) *payment.object = previous;
        return;
    }

    field_web_side_save(side_event_data(), next);
    supply_message = aid ? FW_TEXT("The aid kit has been handed over.", "Der Verbandskasten wurde abgegeben.",
        "La trousse a été remise.", "Apteczka została przekazana.", "Аптечка передана.") : nullptr;
}

bool support_offer(FieldWebRecord *offer)
{
    const UINT32 day = GetWorldDay();
    const auto mode = field_web_conduct_mode(conduct_scores());
    const auto percent = field_web_conduct_support_percent(mode, campaign_key, run_key, (day - 1) / 7);
    return field_web_adjusted_support_offer(profile.data(), profile.size(), campaign_key, run_key, day, percent, offer);
}

void claim_support()
{
    FieldWebRecord offer{};
    if (!profile_available || !fundraiser.active ||
        !support_offer(&offer))
        return;
    if (!append_profile(offer)) {
        support_message = FW_TEXT("Could not save this claim.", "Die Auszahlung konnte nicht vorgemerkt werden.",
                                  "Impossible d'enregistrer la demande.", "Nie zapisano wniosku.",
                                  "Не удалось записать заявку.");
        return;
    }

    const auto result = ja2n_support_book_credit(offer.value, GetWorldTotalMin());
    if (result == JA2N_SUPPORT_NOT_BOOKED) {
        profile.pop_back();
        if (store_profile()) {
            support_message = FW_TEXT("No credit was booked.", "Es wurde kein Geld gebucht.",
                                      "Aucun crédit n'a été comptabilisé.", "Nie zaksięgowano wpłaty.",
                                      "Средства не зачислены.");
            return;
        }
        profile.push_back(offer);
    } else if (result == JA2N_SUPPORT_BOOKED) {
        profile.back().kind = FIELD_WEB_CREDITED;
        if (store_profile()) {
            support_message = FW_TEXT("The credit is in your cash book.", "Die Spende steht im Kassenbuch.",
                                      "Le don figure dans votre livre de caisse.", "Wpłata widnieje w kasie.",
                                      "Пожертвование внесено в кассовую книгу.");
            return;
        }
        profile.back() = offer;
    }
    support_message = FW_TEXT("This claim is recorded and needs to be checked.", "Die Auszahlung ist vorgemerkt und wird geprüft.",
                              "La demande est enregistrée et doit être vérifiée.", "Wniosek zapisano do sprawdzenia.",
                              "Заявка записана и требует проверки.");
}
void sector_text(CHAR16 *text, int x, int y)
{
    if (x >= 1 && x <= 16 && y >= 1 && y <= 16)
        swprintf(text, u"%c%d", u'A' + y - 1, x);
    else
        swprintf(text, u"--");
}

void exit_to_map(Ja2StrategySectorAction action, int x, int y, int z)
{
    if (!HandleExit()) return;
    if (x != 0 && !ja2_strategy_request_sector_action(action, x, y, z, JA2_STRATEGY_NO_SOLDIER))
        return;
    SetLaptopExitScreen(MAP_SCREEN);
    fExitingLaptopFlag = TRUE;
}

void handle_supply_action(Command command, int value)
{
    if (site.page != FIELD_WEB_FUNDRAISER || (command != SUPPLY_OPEN && site.detail != 0)) return;
    const auto *supply = campaign_supply();
    if (!supply) return;
    auto event = campaign_supply_offer(*supply);
    if (!event.id) return;
    const auto location = supply_location(*supply, event.sector);
    switch (command) {
    case SUPPLY_OPEN:
        if (!file_supply_refusal(event) && event.id != FIELD_WEB_SIDE_DEIDRANNA_LIVES &&
            event.id != FIELD_WEB_SIDE_ARULCO_VACATIONS && event.id != FIELD_WEB_SIDE_RENEGADE &&
            event.id != FIELD_WEB_SIDE_BLOODY_GROUNDS && event.id != FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM) break;
        field_web_side_save(side_event_data(), event);
        supply_message = nullptr;
        site.detail = 0;
        break;
    case SUPPLY_CHOOSE:
        if (event.id == FIELD_WEB_SIDE_CRITICAL_EDGE &&
            (!known_surface_supply_stop(location) || !file_supply_refusal(event))) break;
        if (event.id == FIELD_WEB_SIDE_HARD_TO_DIE &&
            (!known_surface_supply_stop(location) ||
             (event.status == FIELD_WEB_SIDE_WITHHELD && !hard_to_die_route_known(*supply, event.sector)))) break;
        if (event.id == FIELD_WEB_SIDE_RUBICON && !known_surface_supply_stop(location)) break;
        if (event.id == FIELD_WEB_SIDE_OMERTA && event.status == FIELD_WEB_SIDE_TRADE_OFFER &&
            !omerta_report_confirmed(location)) break;
        if ((event.id == FIELD_WEB_SIDE_DRASSEN || event.id == FIELD_WEB_SIDE_BIOHAZARD ||
             event.id == FIELD_WEB_SIDE_SHADY_JOB || event.id == FIELD_WEB_SIDE_SIERRA_GORDA ||
             event.id == FIELD_WEB_SIDE_SOG69 || event.id == FIELD_WEB_SIDE_URBAN_CHAOS ||
             event.id == FIELD_WEB_SIDE_VENGEANCE || event.id == FIELD_WEB_SIDE_WILDFIRE ||
             (event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES && event.status != FIELD_WEB_SIDE_DL_DRAFT &&
              event.status != FIELD_WEB_SIDE_DL_VERIFY)) &&
            !supply_secure(location)) break;
        if (event.id == FIELD_WEB_SIDE_VENGEANCE && event.status == FIELD_WEB_SIDE_TRADE_OFFER &&
            value == FIELD_WEB_SIDE_TRADE && !supply_secure(supply_location(*supply, event.alternate_sector))) break;
        if (event.id == FIELD_WEB_SIDE_WILDFIRE && (event.status == FIELD_WEB_SIDE_WITHHELD ||
            (event.status == FIELD_WEB_SIDE_WILDFIRE_SHORT && value == FIELD_WEB_SIDE_TRADE)) &&
            !supply_secure(supply_location(*supply, event.alternate_sector))) break;
        if (event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES && event.status == FIELD_WEB_SIDE_TRADE_OFFER &&
            !supply_secure(supply_location(*supply, event.alternate_sector))) break;
        if (event.id == FIELD_WEB_SIDE_ARULCO_VACATIONS &&
            !supply_secure(event.status == FIELD_WEB_SIDE_TRADE_OFFER && value == FIELD_WEB_SIDE_TRADE ?
                supply_location(*supply, event.alternate_sector) : location)) break;
        if (event.id == FIELD_WEB_SIDE_AIMNAS &&
            (!known_surface_supply_stop(location) ||
             (field_web_side_pair(event.id, event.status) &&
              (event.status != FIELD_WEB_SIDE_TRADE_OFFER || value == FIELD_WEB_SIDE_TRADE) &&
              !known_ground_supply_route(location, supply_location(*supply, event.alternate_sector))))) break;
        if (event.id == FIELD_WEB_SIDE_AFS &&
            (!known_surface_supply_stop(location) ||
             (event.status == FIELD_WEB_SIDE_TRADE_OFFER && value == FIELD_WEB_SIDE_TRADE &&
              !known_surface_supply_stop(supply_location(*supply, event.alternate_sector))))) break;
        if (event.id == FIELD_WEB_SIDE_RENEGADE &&
            !known_surface_supply_stop(event.status == FIELD_WEB_SIDE_TRADE_OFFER && value == FIELD_WEB_SIDE_TRADE ?
                supply_location(*supply, event.alternate_sector) : location)) break;
        if (event.id == FIELD_WEB_SIDE_BLOODY_GROUNDS && !known_surface_supply_stop(location)) break;
        if (event.id == FIELD_WEB_SIDE_SWEET_REVENGE && !known_surface_supply_stop(location)) break;
        if (event.id == FIELD_WEB_SIDE_SAN_AMARO &&
            !san_amaro_stop(event.status == FIELD_WEB_SIDE_TRADE_OFFER && value == FIELD_WEB_SIDE_TRADE ?
                supply_location(*supply, event.alternate_sector) : location)) break;
        if (event.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM && (!known_surface_supply_stop(location) ||
            (event.status == FIELD_WEB_SIDE_REBUILD_OFFER &&
             !known_ground_supply_route(location, supply_location(*supply, event.alternate_sector))))) break;
        if (event.id == FIELD_WEB_SIDE_TRACONA && event.status != FIELD_WEB_SIDE_WITHHELD &&
            !supply_secure(location)) break;
        if (event.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS &&
            (!supply_secure(location) || !back_to_business_job_complete() ||
             (field_web_side_pair(event.id, event.status) &&
              !supply_secure(supply_location(*supply, event.alternate_sector))))) break;
        if (!field_web_side_accept_at(&event, static_cast<FieldWebSideChoice>(value), GetWorldDay(), GetWorldHour())) break;
        if (event.id == FIELD_WEB_SIDE_TRACONA_EXPANDED &&
            (!supply_secure(supply_location(*supply, event.sector)) ||
             (event.status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE &&
              !supply_secure(supply_location(*supply, event.alternate_sector))))) break;
        if (event.status == FIELD_WEB_SIDE_TRACONA_FILED &&
            !AddFieldWebAdminEmail(field_web_forum_rank(run_key ^ field_web_hash("tracona-written-contact")),
                                   FIELD_WEB_ADMIN_TRACONA_WRITTEN_CONTACT)) break;
        field_web_side_save(side_event_data(), event);
        break;
    case DL_SEND_STATEMENT:
        if (event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES && event.status == FIELD_WEB_SIDE_DL_DRAFT &&
            append_forum_reply(dl_statement_record(event.sector), 0)) {
            event.status = FIELD_WEB_SIDE_DL_UNVERIFIED;
            file_supply_refusal(event);
            field_web_side_save(side_event_data(), event);
            restore_fundraiser();
        }
        break;
    case SUPPLY_DECLINE:
        if (field_web_side_decline(&event))
            field_web_side_save(side_event_data(), event);
        break;
    case SUPPLY_COLLECT:
        if (event.id == FIELD_WEB_SIDE_BLOODY_GROUNDS) collect_bg_recovery(location, event);
        else if (event.status == FIELD_WEB_SIDE_FFF_REFUSED || event.status == FIELD_WEB_SIDE_FFF_REFUSED_LOSS)
            fff_accept_local_donation(location, event);
        else if (event.id == FIELD_WEB_SIDE_SWEET_REVENGE && field_web_sr_needs_terms(event.status))
            sr_accept_restitution(location, event);
        else if (event.id == FIELD_WEB_SIDE_SAN_AMARO && event.status == FIELD_WEB_SIDE_SA_REFUSED) {
            if (san_amaro_stop(location) && field_web_sa_reopen(&event, GetWorldDay()) &&
                hand_over_local_supply(location, CANTEEN, &INVTYPE::canteen))
                field_web_side_save(side_event_data(), event);
        }
        else if (event.id == FIELD_WEB_SIDE_RUBICON && event.status == FIELD_WEB_SIDE_WITHHELD) {
            if (known_surface_supply_stop(location) && field_web_rubicon_repay(&event, GetWorldDay()) &&
                hand_over_local_supply(location, TOOLKIT, &INVTYPE::toolkit))
                field_web_side_save(side_event_data(), event);
        }
        else collect_campaign_supplies(location, event);
        break;
    case SUPPLY_MAP:
        exit_to_map(JA2_STRATEGY_SECTOR_FOCUS, location.x, location.y, 0);
        break;
    default: break;
    }
}

void collect_depot()
{
    depot.clear();
    for (int y = 1; y <= 16; ++y) {
        for (int x = 1; x <= 16; ++x) {
            if (StrategicMap[CALCULATE_STRATEGIC_INDEX(x, y)].fEnemyControlled ||
                !GetSectorFlagStatus(x, y, 0, SF_ALREADY_VISITED))
                continue;
            const std::vector<WORLDITEM> *source = &gWorldItems;
            std::vector<WORLDITEM> stored;
            if (x != gWorldSectorX || y != gWorldSectorY || gbWorldSectorZ != 0) {
                if (!GetNumberOfVisibleWorldItemsFromSectorStructureForSector(x, y, 0) ||
                    !LoadWorldItemsFromTempItemFile(x, y, 0, stored))
                    continue;
                source = &stored;
            }
            std::map<int, unsigned> counts;
            for (const auto &item : *source) {
                if (item.object.usItem >= MAXITEMS) continue;
                if (IsMapScreenWorldItemVisibleInMapInventory(const_cast<WORLDITEM *>(&item)))
                    counts[item.object.usItem] += item.object.ubNumberOfObjects;
            }
            for (const auto &entry : counts)
                depot.push_back({x, y, entry.first, entry.second});
        }
    }
}

bool fund_mine_visible(int mine)
{
    return mine > 0 && mine <= INT8_MAX && mine < MAX_NUMBER_OF_MINES &&
           (field_web_mine_load(gMineStatus[mine].filler).rate || MineCanPledgeContribution(mine));
}

void handle_mine_action(Command command, int value)
{
    if (site.page != FIELD_WEB_FUNDRAISER) return;
    if (command == MINE_OPEN) {
        site.detail = mine_detail;
        selected_mine = -1;
        mine_confirming = false;
        mine_adjusting = false;
        mine_page = 0;
        return;
    }
    if (site.detail != mine_detail) return;
    switch (command) {
    case MINE_SELECT:
        if (!fund_mine_visible(value)) return;
        selected_mine = value;
        mine_rate = 5;
        mine_goal = 0;
        mine_message = nullptr;
        mine_confirming = false;
        mine_adjusting = false;
        return;
    case MINE_PAGE:
        mine_page = std::max(0, mine_page + value);
        return;
    default:
        break;
    }
    if (!fund_mine_visible(selected_mine)) return;
    const auto pledge = field_web_mine_load(gMineStatus[selected_mine].filler);
    switch (command) {
    case MINE_RATE: mine_rate = value; break;
    case MINE_GOAL: mine_goal = value; break;
    case MINE_ADJUST:
        if (pledge.rate) {
            mine_adjusting = true;
            mine_confirming = false;
            mine_rate = pledge.rate;
            mine_goal = pledge.goal;
            mine_message = nullptr;
        }
        break;
    case MINE_CONFIRM: mine_confirming = true; break;
    case MINE_APPLY:
        if (!mine_confirming) break;
        if (pledge.rate && mine_adjusting) {
            if (!ReallocateMineContribution(selected_mine, mine_rate, mine_goal)) {
                mine_message = FW_TEXT("The pledge change could not be saved.",
                    "Die geänderte Zusage konnte nicht gespeichert werden.",
                    "La modification de promesse est impossible à enregistrer.",
                    "Nie udało się zapisać zmiany deklaracji.",
                    "Не удалось сохранить изменение обязательства.");
            } else {
                mine_adjusting = false;
                mine_message = nullptr;
            }
        } else if (pledge.rate) {
            if (CancelMineContribution(selected_mine)) {
                profile_available = read_profile(profile);
                restore_fundraiser();
                selected_mine = -1;
            }
        } else if (!profile_available || !run_key || !PledgeMineContribution(selected_mine, mine_rate, mine_goal)) {
            mine_message = FW_TEXT("The pledge could not be saved.", "Die Zusage konnte nicht gespeichert werden.",
                "La promesse est impossible à enregistrer.", "Nie udało się zapisać deklaracji.",
                "Не удалось сохранить обязательство.");
        }
        mine_confirming = false;
        break;
    default: break;
    }
}

bool depot_match(const DepotRow &row)
{
    constexpr UINT32 classes[] = {~UINT32{0}, IC_AMMO, IC_MEDKIT, IC_KIT};
    return (Item[row.item].usItemClass & classes[site.filter]) != 0;
}

void select_command(MOUSE_REGION *region, INT32 reason)
{
    if (reason & MSYS_CALLBACK_REASON_LOST_MOUSE) {
        if (pressed_region == region) pressed_region = nullptr;
        return;
    }
    if (reason & MSYS_CALLBACK_REASON_LBUTTON_DWN) {
        pressed_region = region;
        return;
    }
    if (!(reason & MSYS_CALLBACK_REASON_LBUTTON_UP) || pressed_region != region) return;
    pressed_region = nullptr;
    const int value = MSYS_GetRegionUserData(region, 1);
    const auto command = static_cast<Command>(MSYS_GetRegionUserData(region, 0));
    switch (command) {
    case OPEN:
        if (field_web_open(&site, value)) {
            if (site.page == FIELD_WEB_DEPOT) {
                collect_depot();
                depot_page = 0;
            } else if (site.page == FIELD_WEB_FORUM) {
                prepare_forum();
                forum_page = 0;
                forum_recent = false;
                recent_page = 0;
                refresh_forum_topics();
                restore_fundraiser();
            }
        }
        break;
    case BACK:
    {
        if (site.page == FIELD_WEB_FUNDRAISER && site.detail == mine_detail) {
            if (mine_confirming) { mine_confirming = false; break; }
            if (mine_adjusting) { mine_adjusting = false; break; }
            if (selected_mine >= 0) { selected_mine = -1; break; }
        }
        if (site.page == FIELD_WEB_FORUM && forum_recent && site.detail < 0 && !site.archive) {
            forum_recent = false;
            refresh_forum_topics();
            restore_fundraiser();
            break;
        }
        const bool leaving_topic = site.page == FIELD_WEB_FORUM && site.detail >= 0 && site.pending_tone < 0;
        field_web_back(&site);
        if (leaving_topic) {
            refresh_forum_topics();
            restore_fundraiser();
        }
        break;
    }
    case THREAD: {
        const bool available = value == FIELD_WEB_STORY_THREAD ? has_forum_contact() :
            value == FIELD_WEB_VENGEANCE_THREAD ? vengeance_thread_visible() : incident() != nullptr;
        if (field_web_open_thread(&site, value, available)) {
            message_page = 0;
            const auto messages = daily_messages(value);
            if (!messages.empty()) {
                const auto &topic = displayed_topics[field_web_ambient_slot(value)];
                message_page = std::min(first_unread_message(topic, messages), forum_message_count(messages) - 1);
            }
            mark_open_message_read();
            restore_fundraiser();
        }
        break;
    }
    case FORUM_RECENT:
        forum_recent = true;
        recent_page = 0;
        refresh_forum_topics();
        restore_fundraiser();
        break;
    case RECENT_POST:
        if (value >= 0 && static_cast<size_t>(value) < forum_updates.size()) {
            const auto &entry = forum_updates[value];
            const int thread = entry.special_thread < 0 ? 0 : entry.special_thread;
            if (!field_web_open_thread(&site, thread, thread != FIELD_WEB_VENGEANCE_THREAD || vengeance_thread_visible())) break;
            if (entry.special_thread < 0) displayed_topics[0] = {entry.root, entry.content, entry.minute, 0, 0, 0};
            message_page = entry.page;
            mark_open_message_read();
            restore_fundraiser();
        }
        break;
    case FORUM_PREV:
    case FORUM_NEXT:
        if (current_feed_size() != visible_feed_size || FieldWebDailyBranch() != visible_feed_branch ||
            (forum_recent && forum_snapshot_minute != GetWorldTotalMin()))
            refresh_forum_topics();
        if (forum_recent) {
            if (MSYS_GetRegionUserData(region, 0) == FORUM_PREV && recent_page) --recent_page;
            else if (MSYS_GetRegionUserData(region, 0) == FORUM_NEXT &&
                     (recent_page + 1) * recent_rows < forum_updates.size()) ++recent_page;
        } else {
            if (MSYS_GetRegionUserData(region, 0) == FORUM_PREV && forum_page) --forum_page;
            else if (MSYS_GetRegionUserData(region, 0) == FORUM_NEXT && forum_has_more) ++forum_page;
            display_forum_page();
        }
        restore_fundraiser();
        break;
    case MESSAGE_PREV:
        if (message_page) --message_page;
        site.pending_tone = -1;
        mark_open_message_read();
        restore_fundraiser();
        break;
    case MESSAGE_NEXT:
        if (message_page + 1 < forum_message_count(daily_messages(site.detail))) ++message_page;
        site.pending_tone = -1;
        mark_open_message_read();
        restore_fundraiser();
        break;
    case ARCHIVE:
        if (field_web_archive(&site)) archive_page = 0;
        break;
    case ARCHIVE_NEXT:
        ++archive_page;
        break;
    case ARCHIVE_PREV:
        if (archive_page) --archive_page;
        break;
    case FILTER:
        if (field_web_filter(&site, value)) depot_page = 0;
        break;
    case DEPOT_NEXT:
        ++depot_page;
        break;
    case DEPOT_PREV:
        if (depot_page) --depot_page;
        break;
    case CHOOSE_GOAL:
        if (value >= 0 && value <= 2 && !fundraiser.active && incident() &&
            append_profile({campaign_key, 0, 0, FIELD_WEB_PROJECT, 0, value}))
            field_web_start_fundraiser(&fundraiser, value);
        break;
    case DRAFT:
        field_web_draft_tone(&site, &fundraiser, value);
        break;
    case SEND: {
        if (site.detail == FIELD_WEB_VENGEANCE_THREAD && !vengeance_thread_visible()) break;
        const auto *event = site.detail == FIELD_WEB_EVENT_THREAD || site.detail == FIELD_WEB_UPDATE_THREAD ?
            incident() : nullptr;
        const int context = forum_reply_context(site.detail, event);
        const bool sensitive = context == FIELD_WEB_CONDUCT_LOSS;
        auto updated = fundraiser;
        if (site.pending_tone >= 0 &&
            field_web_reply(&updated, site.detail, static_cast<FieldWebTone>(site.pending_tone), sensitive)) {
            auto record = reply_record(site.detail, event);
            record.value = static_cast<int>(updated.fans - fundraiser.fans);
            record.detail = field_web_conduct_detail(context, site.pending_tone);
            if (append_forum_reply(record, forum_response_version(site.detail))) {
                fundraiser = updated;
                site.pending_tone = -1;
                if (field_web_conduct_warn(&record))
                    forum_admin_notice(record.key, FIELD_WEB_ADMIN_LOSS_WARNING);
                check_conduct_notice();
            }
        }
        break;
    }
    case CLAIM:
        claim_support();
        break;
    case SUPPLY_OPEN:
    case SUPPLY_CHOOSE:
    case SUPPLY_DECLINE:
    case SUPPLY_COLLECT:
    case SUPPLY_MAP:
    case DL_SEND_STATEMENT:
        handle_supply_action(command, value);
        break;
    case VENGEANCE_FORUM:
        if (site.page == FIELD_WEB_FUNDRAISER && site.detail == 0 && vengeance_thread_visible()) {
            field_web_open(&site, FIELD_WEB_FORUM);
            prepare_forum();
            forum_recent = false;
            forum_page = 0;
            refresh_forum_topics();
            field_web_open_thread(&site, FIELD_WEB_VENGEANCE_THREAD, true);
            message_page = 0;
            restore_fundraiser();
        }
        break;
    case MILITIA_OPEN:
    case MILITIA_PROMISE:
    case MILITIA_DELIVER:
        handle_militia_action(command);
        break;
    case MILITIA_BOOK:
    case MILITIA_APPEAL:
    case MILITIA_PUBLISH:
    case MILITIA_FUND:
    case MILITIA_COLLECT:
        handle_militia_material(command, value);
        break;
    case MINE_OPEN:
    case MINE_SELECT:
    case MINE_PAGE:
    case MINE_RATE:
    case MINE_GOAL:
    case MINE_ADJUST:
    case MINE_CONFIRM:
    case MINE_APPLY:
        handle_mine_action(command, value);
        break;
    case MAP:
        exit_to_map(JA2_STRATEGY_SECTOR_FOCUS, 0, 0, 0);
        break;
    case DEPOT_MAP:
        exit_to_map(JA2_STRATEGY_SECTOR_INVENTORY, value / 32, value % 32, 0);
        break;
    case VEHICLE_MAP:
    case FLIGHT_MAP:
        if (VehicleIdIsValid(value)) {
            const auto &v = pVehicleList[value];
            const auto action = MSYS_GetRegionUserData(region, 0) == FLIGHT_MAP ?
                JA2_STRATEGY_SECTOR_HELICOPTER : JA2_STRATEGY_SECTOR_FOCUS;
            exit_to_map(action, v.sSectorX, v.sSectorY, v.sSectorZ);
        }
        break;
    case RADIO_MAP:
        if (value >= 0 && value < TOTAL_SOLDIERS) {
            const auto *merc = MercPtrs[value];
            if (merc && merc->bActive && merc->bTeam == OUR_TEAM && merc->stats.bLife)
                exit_to_map(JA2_STRATEGY_SECTOR_FOCUS, merc->sSectorX, merc->sSectorY, merc->bSectorZ);
        }
        break;
    }
    rebuild_regions = true;
    fReDrawScreenFlag = TRUE;
}

void link_area(int x, int y, int w, int h, Command command, int value)
{
    if (!rebuild_regions || region_count >= max_buttons) return;
    auto *region = &regions[region_count++];
    MSYS_DefineRegion(region, px(x), py(y), px(x + w - 1), py(y + h - 1), MSYS_PRIORITY_HIGH,
                      CURSOR_WWW, MSYS_NO_CALLBACK, select_command);
    MSYS_SetRegionUserData(region, 0, command);
    MSYS_SetRegionUserData(region, 1, value);
    MSYS_AddRegion(region);
}

void button(const CHAR16 *text, int x, int y, int w, int h, Command command, int value = 0,
            UINT32 background = navy, UINT8 shade = white)
{
    bevel(x, y, w, h, background, color(187, 194, 193), color(23, 28, 40));
    const int label_width = w - 10;
    const UINT32 font = StringPixLength(const_cast<CHAR16 *>(text), FONT12ARIAL) <= label_width
        ? FONT12ARIAL : FONT10ARIAL;
    line(text, x + 5, y + (h - GetFontHeight(font)) / 2, label_width, font, shade, true);
    link_area(x, y, w, h, command, value);
}

void forum_reply_card(const CHAR16 *value, int tone)
{
    constexpr int w = 226, h = 59, inset = 11, gap = 2;
    const int x = 17 + (tone % 2) * 235;
    const int y = 221 + (tone / 2) * 65;
    CHAR16 text[180];
    wcsncpy(text, value, sizeof text / sizeof *text - 1);
    text[sizeof text / sizeof *text - 1] = 0;
    const auto text_width = w - 2 * inset;
    UINT32 font = FONT12ARIAL;
    auto text_height = IanWrappedStringHeight(0, 0, text_width, gap, font, white, text,
                                             FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED);
    if (text_height > h - 10) {
        font = FONT10ARIAL;
        text_height = IanWrappedStringHeight(0, 0, text_width, gap, font, white, text,
                                             FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED);
    }
    bevel(x, y, w, h, navy, color(187, 194, 193), color(23, 28, 40));
    SetFont(font);
    SetFontShadow(NO_SHADOW);
    DisplayWrappedString(px(x + inset), py(y + (h - text_height + gap) / 2), text_width, gap, font, white,
                         text, FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED);
    SetFontShadow(DEFAULT_SHADOW);
    link_area(x, y, w, h, DRAFT, tone);
}

void directory()
{
    texture_background(field_web_site_textures[FIELD_WEB_DIRECTORY], width, height);
    fill(13, 69, 256, 307, color(229, 235, 248));
    for (int y = 81; y < 376; y += 14)
        fill(276 + (y * 17) % 216, y, 2, 1, color(111, 130, 176));
    line(site_names[FIELD_WEB_DIRECTORY], 24, 17, 449, FONT16ARIAL);
    line(FW_TEXT("Local links / campaign network", "Lokale Links / Kampagnennetz", "Liens locaux / réseau de campagne", "Linki lokalne / sieć kampanii", "Местные сайты / сеть кампании"), 24, 41, 449, FONT12ARIAL, amber);
    fill(13, 61, 475, 1, color(191, 176, 89));
    for (int page = FIELD_WEB_COURIER; page < FIELD_WEB_PAGE_COUNT; ++page) {
        const int row = page - FIELD_WEB_COURIER;
        const int y = 78 + row * 37;
        const UINT32 links[] = {news_ink, grove, stock_ink, terminal, board_ink, air_blue, forum_blue, fund_blue};
        fill(24, y + 5, 6, 6, links[row]);
        underlined_link(site_names[page], 37, y, 215, links[row]);
        line(site_notes[page], 37, y + 17, 215, FONT12ARIAL, ink);
        link_area(20, y - 2, 242, 34, OPEN, page);
    }
}

bool dl_courier_notice()
{
    const auto event = field_web_side_load(side_event_data());
    if (event.id != FIELD_WEB_SIDE_DEIDRANNA_LIVES || std::strcmp(campaign->id, dl_campaign_id) != 0) return false;
    const CHAR16 *headline = nullptr;
    const CHAR16 *format = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_DL_VERIFY:
    case FIELD_WEB_SIDE_DL_DRAFT:
        headline = FW_TEXT("Held for verification", "Prüfung steht aus", "Vérification en cours", "Czeka na sprawdzenie",
            "Ожидает проверки");
        format = FW_TEXT("We are checking the report about a pickup point in %s.",
            "Wir prüfen die Meldung über einen Abholpunkt in %s.",
            "Nous vérifions le signalement d'un point de retrait en %s.",
            "Sprawdzamy informację o punkcie odbioru w %s.",
            "Проверяем сообщение о пункте выдачи в %s.");
        break;
    case FIELD_WEB_SIDE_DL_PUBLISHED:
    case FIELD_WEB_SIDE_DL_COLLECTED:
        headline = FW_TEXT("Verified in the field", "Vor Ort bestätigt", "Vérifié sur place", "Potwierdzone na miejscu",
            "Проверено на месте");
        format = FW_TEXT("The team checked the pickup point in %s. The fund has the collection details.",
            "Der Trupp hat den Abholpunkt in %s geprüft. Die Abholdaten stehen beim Fonds.",
            "L'équipe a vérifié le point de retrait en %s. Le fonds publie les modalités.",
            "Oddział sprawdził punkt odbioru w %s. Fundusz podaje szczegóły.",
            "Отряд проверил пункт выдачи в %s. Условия получения указаны в фонде.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
    case FIELD_WEB_SIDE_DL_UNVERIFIED:
    case FIELD_WEB_SIDE_DL_RETRACTED_RUMOR:
    case FIELD_WEB_SIDE_DL_RETRACTED_LOSS:
        headline = FW_TEXT("Notice withdrawn", "Meldung zurückgezogen", "Avis retiré", "Ogłoszenie wycofane",
            "Объявление снято");
        format = FW_TEXT("The editors withdrew the pledge for %s. The extra pickup is cancelled.",
            "Die Redaktion hat die Zusage für %s zurückgezogen. Die Sonderabholung ist gestrichen.",
            "La rédaction a retiré son engagement pour %s. Le retrait supplémentaire est annulé.",
            "Redakcja wycofała zobowiązanie dla %s. Dodatkowy odbiór odwołano.",
            "Редакция отозвала обещание по сектору %s. Дополнительная выдача отменена.");
        break;
    default: return false;
    }

    CHAR16 location[12], message[140];
    sector_text(location, SECTORX(event.sector), SECTORY(event.sector));
    swprintf(message, format, location);
    box(28, 77, 291, 76, news_ink, color(229, 217, 180));
    line(headline, 39, 85, 268, FONT14ARIAL, ink);
    short_paragraph(message, 39, 107, 268, 41, ink);
    return true;
}

void courier()
{
    texture_background(field_web_paper, width, height);
    fill(14, 7, 471, 2, news_ink);
    line(site_names[site.page], 27, 15, 389, FONT16ARIAL, ink, true);
    line(FW_TEXT("Field edition  /  Local dispatches", "Feldausgabe  /  Lokale Meldungen", "Journal de campagne / Dépêches locales", "Wydanie polowe / Wieści lokalne", "Полевой выпуск / Местные вести"), 27, 35, 389, FONT10ARIAL, ink, true);
    fill(14, 52, 471, 1, news_ink);
    fill(14, 56, 471, 3, news_ink);
    fill(335, 71, 1, 259, color(158, 133, 95));
    const bool editorial = dl_courier_notice();
    const int report_offset = editorial ? 80 : 0;
    const auto *lead = incident();
    if (!lead) {
        paragraph(FW_TEXT("Waiting on the first dispatch", "Wir warten auf die erste Meldung", "Dans l'attente de la première dépêche", "Czekamy na pierwszą wiadomość", "Ждём первой сводки"), 34, 80 + report_offset, 286, ink);
        paragraph(FW_TEXT("The editor is holding the front page for confirmed news from the field.", "Die Redaktion wartet auf bestätigte Meldungen aus dem Einsatz.", "La une attend des informations confirmées du terrain.", "Na pierwszą stronę trafią potwierdzone wieści z terenu.", "На первую полосу попадут подтверждённые вести с фронта."), 34, 111 + report_offset, 286, ink);
    }
    texture_area(field_web_site_textures[FIELD_WEB_COURIER], 347, 75, 135, 242);
    line(FW_TEXT("DISPATCH WIRE", "NACHRICHTENDIENST", "Téléscripteur", "DALEKOPIS", "ЛЕНТА СВОДОК"), 352, 85, 125, FONT10ARIAL, ink, true);
    fill(354, 101, 121, 1, color(158, 133, 95));
    fill(20, 84, 5, 235, color(166, 119, 80));
    for (unsigned index = 0; index < (editorial ? 3u : 5u); ++index) {
        const auto *event = incident(index);
        if (!event) break;
        const int top = 72 + report_offset + 52 * static_cast<int>(index);
        const bool victory = event->usIncidentFlags & INCIDENT_WIN;
        CHAR16 sector[12], note[120];
        sector_text(sector, SECTORX(event->usSector), SECTORY(event->usSector));
        fill(30, top + 50, 290, 1, color(141, 118, 71));
        swprintf(note, u"%s  |  %s", sector, victory ? FW_TEXT("Position held", "Stellung gehalten", "Position tenue", "Pozycja utrzymana", "Позиция удержана") : FW_TEXT("Position lost", "Stellung verloren", "Position perdue", "Pozycja stracona", "Позиция потеряна"));
        line(note, 34, top + 12, 286, FONT14ARIAL, ink);
        swprintf(note, FW_TEXT("Day %d  /  %d wounded  /  %d lost", "Tag %d  /  Verwundet: %d  /  Gefallen: %d", "Jour %d  /  Blessés : %d  /  Pertes : %d", "Dzień %d  /  Ranni: %d  /  Straty: %d", "День %d  /  Ранено: %d  /  Погибло: %d"), event->usTime / NUM_SEC_IN_DAY,
                 event->usWounds[CAMPAIGNHISTORY_SD_MERC], event->usKills[CAMPAIGNHISTORY_SD_MERC]);
        line(note, 34, top + 33, 286, FONT12ARIAL, ink);
        line(sector, 352, 201 + index * 19, 125, FONT12ARIAL, ink, true);
    }
}

void garage()
{
    constexpr FieldWebTexture register_card{field_web_canvas_texture, 219, 209, 178, 3};
    texture_background(register_card, width, height);
    texture_background(field_web_steel, 127, height);
    line(site_names[site.page], 139, 20, 341, FONT16ARIAL, ink);
    line(FW_TEXT("Vehicle register", "Fahrzeugregister", "Registre des véhicules", "Rejestr pojazdów", "Реестр машин"), 139, 44, 341, FONT10ARIAL, ink);
    fill(139, 58, 349, 25, color(82, 69, 46));
    line(FW_TEXT("VEHICLE", "FAHRZEUG", "VÉHICULE", "POJAZD", "МАШИНА"), 145, 66, 122, FONT10ARIAL, amber);
    line(FW_TEXT("SECTOR", "SEKTOR", "SECTEUR", "SEKTOR", "СЕКТОР"), 278, 66, 55, FONT10ARIAL, amber);
    line(FW_TEXT("SEATS / CONDITION", "PLÄTZE / ZUSTAND", "PLACES / ÉTAT", "MIEJSCA / STAN", "МЕСТА / СОСТОЯНИЕ"), 345, 66, 136, FONT10ARIAL, amber);
    int row = 0;
    for (int id = 0; id < ubNumberOfVehicles && row < 7; ++id) {
        if (!VehicleIdIsValid(id)) continue;
        const auto &v = pVehicleList[id];
        const int type = v.ubVehicleType;
        if (type >= NUM_PROFILES || v.fDestroyed || !OKUseVehicle(v.ubProfileID) ||
            !GetSectorFlagStatus(v.sSectorX, v.sSectorY, v.sSectorZ, SF_ALREADY_VISITED))
            continue;
        const int y = 89 + row * 30;
        const bool repairs = DoesVehicleNeedAnyRepairs(id);
        fill(139, y, 349, 25, row % 2 ? color(226, 218, 187) : color(241, 231, 205));
        CHAR16 sector[12], stats[80];
        sector_text(sector, v.sSectorX, v.sSectorY);
        swprintf(stats, u"%d / %d  %s", GetNumberInVehicle(id), gNewVehicle[type].iNewSeatingCapacities,
                 repairs ? FW_TEXT("Service", "Reparatur fällig", "Entretien", "Wymaga naprawy", "Нужен ремонт") : FW_TEXT("Ready", "Einsatzbereit", "Disponible", "Gotowy", "Готова"));
        line(gNewVehicle[type].NewVehicleName, 145, y + 6, 125, FONT12ARIAL, ink);
        line(sector, 278, y + 6, 59, FONT12ARIAL, ink);
        line(stats, 345, y + 6, 127, FONT10ARIAL, ink);
        fill(476, y + 9, 6, 6, repairs ? color(223, 152, 55) : color(139, 217, 101));
        link_area(139, y, 349, 25, VEHICLE_MAP, id);
        ++row;
    }
    if (!row) paragraph(FW_TEXT("No known available vehicles on the register.", "Keine bekannten Fahrzeuge verfügbar.", "Aucun véhicule disponible connu.", "Brak znanych dostępnych pojazdów.", "Нет известных доступных машин."), 145, 107, 330, ink);
    if (!row) {
        bevel(141, 143, 347, 133, color(20, 41, 28), color(83, 115, 77), color(8, 24, 16));
        const UINT32 trace = color(63, 107, 67);
        for (int x = 150; x < 482; x += 16) fill(x, 148, 1, 122, color(28, 52, 33));
        for (int y = 154; y < 270; y += 16) fill(147, y, 335, 1, color(28, 52, 33));
        fill(184, 209, 137, 16, trace);
        fill(193, 184, 39, 25, trace);
        fill(198, 187, 29, 17, color(25, 50, 36));
        fill(238, 193, 77, 13, trace);
        fill(195, 220, 21, 21, color(112, 145, 90));
        fill(284, 220, 21, 21, color(112, 145, 90));
        fill(200, 225, 11, 11, color(15, 34, 24));
        fill(289, 225, 11, 11, color(15, 34, 24));
    }
    button(FW_TEXT("Strategic map", "Strategiekarte", "Carte stratégique", "Mapa strategiczna", "Стратегическая карта"), 329, 328, 150, 25, MAP, 0, teal);
}

void store()
{
    static const CHAR16 *const filters[] = {FW_TEXT("All", "Alle", "Tout", "Wszystko", "Всё"), FW_TEXT("Ammo", "Munition", "Munitions", "Amunicja", "Патроны"), FW_TEXT("Medical", "Sanität", "Soins", "Medyczne", "Медицина"), FW_TEXT("Tools", "Werkzeug", "Outils", "Narzędzia", "Инструменты")};
    texture_background(field_web_site_textures[FIELD_WEB_DEPOT], width, height);
    line(site_names[site.page], 17, 13, 420, FONT16ARIAL, ink);
    line(FW_TEXT("Inventory report / visited sectors under your control", "Bestandsbericht / besuchte eigene Sektoren", "Inventaire / secteurs visités sous contrôle", "Zapasy / odwiedzone sektory pod kontrolą", "Запасы / посещённые сектора под контролем"), 17, 40, 420, FONT10ARIAL, ink);
    fill(15, 57, 472, 1, stock_ink);
    for (int index = 0; index < FIELD_WEB_DEPOT_FILTER_COUNT; ++index)
        button(filters[index], 16 + index * 118, 65, 110, 24, FILTER, index,
               site.filter == index ? color(129, 83, 37) : color(220, 207, 176), site.filter == index ? white : ink);
    fill(15, 93, 472, 19, color(185, 157, 121));
    line(FW_TEXT("SECTOR", "SEKTOR", "SECTEUR", "SEKTOR", "СЕКТОР"), 20, 96, 95, FONT10ARIAL, ink);
    line(FW_TEXT("ITEM", "GEGENSTAND", "ARTICLE", "PRZEDMIOT", "ПРЕДМЕТ"), 107, 96, 250, FONT10ARIAL, ink);
    line(FW_TEXT("UNITS", "MENGE", "QUANTITÉ", "ILOŚĆ", "КОЛИЧЕСТВО"), 412, 96, 70, FONT10ARIAL, ink);
    unsigned matched = 0;
    const unsigned first = depot_page * depot_rows;
    for (const auto &entry : depot) {
        if (!depot_match(entry)) continue;
        const auto index = matched++;
        if (index < first || index >= first + depot_rows) continue;
        const int y = 114 + 19 * static_cast<int>(index - first);
        fill(15, y, 472, 18, index % 2 ? color(220, 210, 187) : color(237, 228, 209));
        CHAR16 sector[12], count[20];
        sector_text(sector, entry.x, entry.y);
        swprintf(count, u"%d", entry.count);
        line(sector, 20, y + 3, 90, FONT10ARIAL, ink);
        line(ShortItemNames[entry.item], 107, y + 3, 298, FONT12ARIAL, ink);
        line(count, 412, y + 3, 65, FONT10ARIAL, ink);
        link_area(15, y, 472, 18, DEPOT_MAP, entry.x * 32 + entry.y);
    }
    if (!matched) line(FW_TEXT("No visible stock matches this filter.", "Keine sichtbaren Bestände für diesen Filter.", "Aucun stock visible ne correspond à ce filtre.", "Brak widocznych zapasów pasujących do filtra.", "Нет видимых запасов по этому фильтру."), 20, 125, 458, FONT12ARIAL, ink);
    if (depot_page) button(FW_TEXT("< Previous", "< Zurück", "< Précédent", "< Wstecz", "< Назад"), 15, 322, 108, 24, DEPOT_PREV);
    if (matched > first + depot_rows) button(FW_TEXT("Next >", "Weiter >", "Suivant >", "Dalej >", "Далее >"), 135, 322, 108, 24, DEPOT_NEXT);
    button(FW_TEXT("Strategic map", "Strategiekarte", "Carte stratégique", "Mapa strategiczna", "Стратегическая карта"), 330, 322, 150, 24, MAP);
}

void radio()
{
    constexpr FieldWebTexture receiver{field_web_steel_texture, 33, 30, 39, 5};
    texture_background(receiver, width, height);
    box(375, 66, 116, 255, color(84, 76, 91), color(21, 21, 29));
    texture_area(field_web_site_textures[FIELD_WEB_RADIO], 376, 67, 114, 253);
    box(12, 66, 355, 255, color(84, 76, 91), color(23, 23, 29));
    line(site_names[site.page], 17, 15, 347, FONT16ARIAL, amber);
    line(FW_TEXT("TEAM CHANNEL / Monitor", "TEAMKANAL / Monitor", "CANAL ÉQUIPE / Écoute", "KANAŁ DRUŻYNY / Nasłuch", "КАНАЛ ОТРЯДА / Монитор"), 17, 41, 347, FONT10ARIAL, amber);
    for (int y = 73; y < 317; y += 4)
        fill(16, y, 347, 1, color(35, 29, 37));
    CHAR16 status[150];
    const UINT32 time = GetWorldMinutesInDay();
    swprintf(status, FW_TEXT("[ %02d:%02d ]   Secure channel open", "[ %02d:%02d ]   Sicherer Kanal offen", "[ %02d:%02d ]   Canal sécurisé ouvert", "[ %02d:%02d ]   Kanał zabezpieczony", "[ %02d:%02d ]   Защищённый канал открыт"), time / 60, time % 60);
    line(status, 22, 78, 333, FONT12ARIAL, amber);
    int row = 0;
    const auto &team = gTacticalStatus.Team[OUR_TEAM];
    for (int id = team.bFirstID; id <= team.bLastID && row < 8; ++id) {
        const auto *merc = MercPtrs[id];
        if (!merc || !merc->bActive || !merc->stats.bLife || !merc->bBleeding) continue;
        swprintf(status, FW_TEXT("%s: bleeding. Medical attention requested.", "%s blutet. Medizinische Hilfe angefordert.", "%s saigne. Assistance médicale demandée.", "%s krwawi. Potrzebna pomoc medyczna.", "%s истекает кровью. Нужна помощь."), merc->name);
        const int y = 105 + row * 25;
        line(status, 25, y, 332, FONT12ARIAL, amber);
        link_area(19, y - 2, 344, 23, RADIO_MAP, id);
        ++row;
    }
    if (!row) {
        line(FW_TEXT("Medical channel quiet.", "Keine Meldungen vom Sanitätskanal.", "Canal médical silencieux.", "Na kanale medycznym cisza.", "На медицинском канале тихо."), 25, 107, 332, FONT12ARIAL, amber);
    }
    if (row < 8) waveform(235, 286);
    button(FW_TEXT("Strategic map", "Strategiekarte", "Carte stratégique", "Mapa strategiczna", "Стратегическая карта"), 329, 328, 150, 25, MAP);
}

void board()
{
    texture_background(field_web_cork, width, height);
    fill(20, 19, 201, 49, color(103, 55, 35));
    fill(16, 14, 201, 49, color(237, 215, 159));
    line(site_names[site.page], 27, 29, 179, FONT16ARIAL, ink, true);
    short_paragraph(FW_TEXT("Notes received from known contacts", "Zettel von bekannten Kontakten", "Annonces des contacts connus", "Ogłoszenia od znanych kontaktów", "Записки от известных контактов"), 286, 21, 192, 40, white);
    fill(0, 55, 10, height - 55, color(84, 48, 30));
    fill(492, 55, 10, height - 55, color(84, 48, 30));
    int row = 0;
    for (unsigned quest = 0; quest < MAX_QUESTS && row < 6; ++quest) {
        if (gubQuest[quest] != QUESTINPROGRESS) continue;
        CHAR16 text[256]{};
        GetQuestStartedString(static_cast<UINT8>(quest), text);
        if (!text[0]) continue;
        const int x = row % 2 ? 267 : 23;
        const int y = (row % 2 ? 95 : 81) + (row / 2) * 83;
        fill(x + 3, y + 4, 222, 75, color(103, 55, 35));
        const FieldWebTexture note{field_web_paper_texture, row % 2 ? 219 : 237, row % 2 ? 220 : 215, 157, 3};
        texture_area(note, x, y, 222, 75);
        fill(x + 110, y + 4, 7, 7, color(153, 55, 39));
        fill(x + 111, y + 5, 3, 2, color(240, 128, 62));
        short_paragraph(text, x + 10, y + 16, 200, 54, ink);
        ++row;
    }
    if (!row) {
        box(37, 83, 428, 89, color(65, 43, 26), paper);
        paragraph(FW_TEXT("The board is empty. Notices from contacts appear after the team learns about their jobs.", "Das Brett ist leer. Bekannte Aufträge erscheinen nach Kontaktaufnahme.", "Le panneau est vide. Les annonces apparaissent après le contact.", "Tablica jest pusta. Ogłoszenia pojawią się po poznaniu zleceń.", "Доска пуста. Объявления появятся после получения заданий."),
                  55, 102, 391, ink);
    }
}

void flights()
{
    constexpr FieldWebTexture brochure{field_web_plaster_texture, 238, 230, 198, 4};
    texture_background(brochure, width, height);
    texture_area(field_web_site_textures[FIELD_WEB_FLIGHTS], 0, 0, 205, 308);
    for (int i = 0; i < 13; ++i) {
        const int ridge = 216 - i * 4;
        fill(i * 16, ridge, 16, 308 - ridge, color(92, 123, 108));
        fill(i * 16, 252 + ((i + 2) % 4) * 5, 16, 56 - ((i + 2) % 4) * 5, color(68, 96, 95));
    }
    fill(16, 279, 166, 12, color(42, 70, 81));
    for (int x = 22; x < 170; x += 22)
        fill(x, 284, 12, 2, color(235, 220, 159));
    line(site_names[site.page], 222, 29, 264, FONT16ARIAL, ink);
    short_paragraph(FW_TEXT("Flight enquiries / Domestic service", "Fluganfragen / Inlandsdienst", "Infos vols / Service intérieur", "Informacje o lotach / Krajowe", "Справка о рейсах / Местные рейсы"), 222, 58, 258, 46, ink);
    box(220, 118, 267, 155, color(141, 103, 61), color(250, 244, 219));
    line(FW_TEXT("STATUS BOARD", "ABFLUGTAFEL", "TABLEAU DE VOL", "TABLICA LOTÓW", "ТАБЛО РЕЙСОВ"), 231, 130, 247, FONT14ARIAL, ink);
    fill(232, 153, 241, 1, color(141, 103, 61));
    if (!fHelicopterAvailable || !VehicleIdIsValid(iHelicopterVehicleId)) {
        paragraph(FW_TEXT("No aircraft on the roster.", "Kein Fluggerät verfügbar.", "Aucun appareil disponible.", "Brak dostępnych maszyn.", "Нет доступного вертолёта."), 232, 172, 238, ink);
        return;
    }
    const auto &heli = pVehicleList[iHelicopterVehicleId];
    CHAR16 location[12], details[104];
    sector_text(location, heli.sSectorX, heli.sSectorY);
    swprintf(details, u"%s   /   %s", location, CanHelicopterFly() ? FW_TEXT("Available", "Verfügbar", "Disponible", "Dostępny", "Доступен") : FW_TEXT("Grounded", "Bleibt am Boden", "Cloué au sol", "Uziemiony", "Не летает"));
    paragraph(details, 232, 168, 238, ink);
    swprintf(details, FW_TEXT("Passengers: %d    /    Remaining range: %d sectors", "Passagiere: %d    /    Restreichweite: %d Sektoren", "Passagers : %d  /  Autonomie : %d secteurs", "Pasażerowie: %d  /  Zasięg: %d sektorów", "Пассажиры: %d  /  Дальность: %d сект."),
             GetNumberOfPassengersInHelicopter(), std::max(0, HowFurtherCanHelicopterTravel()));
    short_paragraph(details, 232, 208, 238, 57, ink);
    if (CanHelicopterFly())
        button(FW_TEXT("Plan flight", "Flug planen", "Planifier un vol", "Zaplanuj lot", "План полёта"),
               290, 305, 189, 28, FLIGHT_MAP, iHelicopterVehicleId, teal);
    else
        button(FW_TEXT("Strategic map", "Strategiekarte", "Carte stratégique", "Mapa strategiczna", "Стратегическая карта"),
               290, 305, 189, 28, MAP, 0, teal);
}

void forum_archive()
{
    constexpr unsigned page_size = 5;
    unsigned index = 0;
    const unsigned start = archive_page * page_size;
    for (auto record = profile.rbegin(); record != profile.rend(); ++record) {
        if (record->kind != FIELD_WEB_REPLY) continue;
        const unsigned ordinal = index++;
        if (ordinal < start || ordinal >= start + page_size) continue;
        const int y = 69 + static_cast<int>(ordinal - start) * 47;
        const CHAR16 *name = fallback.fund_name;
        for (const auto &known : field_web_campaigns) {
            if (field_web_hash(known.id) == record->campaign) {
                name = known.fund_name;
                break;
            }
        }
        box(17, y, 468, 41, slate, color(219, 224, 229));
        line(name, 24, y + 5, 335, FONT12ARIAL, ink);
        const auto tone = field_web_conduct_tone(record->detail);
        paragraph(forum_stored_options(*record)[tone], 26, y + 20, 446, ink, FONT10ARIAL, 1);
    }
    if (!index) line(FW_TEXT("No posts on record.", "Noch keine Beiträge im Archiv.", "Aucun message archivé.", "Brak zarchiwizowanych wpisów.", "В архиве пока нет записей."), 21, 86, 460, FONT12ARIAL, ink);
    if (archive_page) button(FW_TEXT("< Previous", "< Zurück", "< Précédent", "< Wstecz", "< Назад"), 17, 312, 108, 25, ARCHIVE_PREV);
    if (index > start + page_size) button(FW_TEXT("Next >", "Weiter >", "Suivant >", "Dalej >", "Далее >"), 135, 312, 108, 25, ARCHIVE_NEXT);
}

void forum_avatar(bool canteen)
{
    const UINT32 edge = color(119, 124, 174);
    box(60, 151, 30, 30, edge, color(24, 25, 50));
    if (canteen) {
        fill(66, 160, 14, 11, color(221, 193, 145));
        fill(68, 158, 10, 2, color(117, 68, 40));
        fill(80, 161, 4, 6, color(221, 193, 145));
        fill(80, 162, 2, 4, color(24, 25, 50));
        fill(65, 171, 18, 2, edge);
    } else {
        fill(70, 156, 10, 4, color(220, 207, 123));
        fill(67, 159, 16, 15, color(194, 146, 60));
        fill(69, 164, 12, 4, color(41, 44, 67));
        fill(70, 165, 3, 1, color(121, 186, 218));
        fill(77, 165, 3, 1, color(121, 186, 218));
    }
}

void forum_date(CHAR16 *date, uint32_t minute)
{
    swprintf(date, FW_TEXT("Day %d %02d:%02d", "Tag %d %02d:%02d", "Jour %d %02d:%02d",
                          "Dzień %d %02d:%02d", "День %d %02d:%02d"),
             minute / 1440, (minute / 60) % 24, minute % 60);
}

const CHAR16 *forum_subject(int thread, const FieldWebForumPost &post)
{
    if (post.subject) return post.subject;
    switch (thread) {
    case FIELD_WEB_VENGEANCE_THREAD: return vengeance_thread_subject;
    case FIELD_WEB_STORY_THREAD:
        if (known_contact) return contact_posts[known_contact->role].subject;
        return FW_TEXT("A notice from our contacts", "Auftrag von unseren Kontakten", "Avis de nos contacts",
                       "Wiadomość od kontaktów", "Записка от наших связных");
    case FIELD_WEB_UPDATE_THREAD:
        return FW_TEXT("Update from the Support Fund", "Neues vom Unterstützerfonds", "Nouvelles du fonds",
                       "Wieści z funduszu", "Новости фонда");
    default:
        return FW_TEXT("Report from the latest engagement", "Bericht vom letzten Gefecht", "Rapport du dernier engagement",
                       "Raport z ostatniego starcia", "Отчёт о последнем бое");
    }
}

const CHAR16 *forum_update_preview(const ForumUpdate &entry)
{
    if (entry.sequence && entry.sequence <= profile.size()) {
        const auto &reply = profile[entry.sequence - 1];
        return forum_stored_options(reply)[field_web_conduct_tone(reply.detail)];
    }
    return FieldWebDailyMessageText(entry.content, entry.step);
}

void forum_preview_line(const CHAR16 *value, int x, int y, int width)
{
    CHAR16 text[180];
    constexpr size_t limit = sizeof text / sizeof *text - 4;
    wcsncpy(text, value, limit);
    text[limit] = 0;
    size_t length = wcslen(text);
    if (value[length] || StringPixLength(text, FONT10ARIAL) > width) {
        CHAR16 ellipsis[] = u"...";
        const int room = width - StringPixLength(ellipsis, FONT10ARIAL);
        while (length && StringPixLength(text, FONT10ARIAL) > room) text[--length] = 0;
        wcscpy(text + length, ellipsis);
    }
    line(text, x, y, width, FONT10ARIAL, ink);
}

void recent_forum_posts()
{
    const UINT32 frame = color(127, 139, 102);
    fill(17, 68, 467, 24, color(78, 94, 60));
    line(FW_TEXT("THREAD", "THEMA", "SUJET", "TEMAT", "ТЕМА"), 24, 75, 235, FONT10ARIAL);
    line(FW_TEXT("AUTHOR", "AUTOR", "AUTEUR", "AUTOR", "АВТОР"), 266, 75, 108, FONT10ARIAL);
    line(FW_TEXT("POSTED", "GESENDET", "PUBLIÉ", "WYSŁANO", "ОТПРАВЛЕНО"), 379, 75, 100, FONT10ARIAL, white, true);
    const size_t start = recent_page * recent_rows;
    const auto end = std::min(start + recent_rows, forum_updates.size());
    for (size_t index = start; index < end; ++index) {
        const auto &entry = forum_updates[index];
        const int row = static_cast<int>(index - start);
        const int y = 92 + 35 * row;
        fill(17, y, 467, 35, row % 2 ? color(216, 223, 199) : color(245, 244, 224));
        fill(17, y + 34, 467, 1, frame);
        fill(255, y, 1, 35, frame);
        fill(374, y, 1, 35, frame);
        const auto topic = entry.special_thread < 0 ? forum_topic_post({entry.root, entry.content, 0, 0, 0, 0}) :
            FieldWebForumPost{};
        const auto *preview = forum_update_preview(entry);
        line(forum_subject(entry.special_thread, topic), 25, y + (preview ? 4 : 9), 222, FONT12ARIAL, ink);
        if (preview) forum_preview_line(preview, 25, y + 19, 222);
        const auto *author = FieldWebDailySpeaker(entry.speaker);
        if (entry.sequence) author = FW_TEXT("You", "Du", "Vous", "Ty", "Вы");
        else if (entry.special_thread >= 0)
            author = FW_TEXT("News Desk", "Redaktion", "Rédaction", "Redakcja", "Редакция");
        line(author, 266, y + 9, 105, FONT12ARIAL, ink);
        CHAR16 date[40];
        forum_date(date, entry.minute);
        line(date, 379, y + 11, 100, FONT10ARIAL, ink, true);
        link_area(17, y, 467, 34, RECENT_POST, static_cast<int>(index));
    }
    if (forum_updates.empty()) {
        line(FW_TEXT("No new posts yet.", "Noch keine neuen Beiträge.", "Aucun nouveau message.",
                     "Brak nowych wpisów.", "Новых сообщений пока нет."), 24, 105, 452, FONT12ARIAL, ink);
    }
    if (recent_page)
        button(FW_TEXT("< Newer", "< Neuer", "< Récent", "< Nowsze", "< Новее"), 17, 349, 142, 25, FORUM_PREV);
    if (end < forum_updates.size())
        button(FW_TEXT("Older >", "Älter >", "Ancien >", "Starsze >", "Старее >"), 175, 349, 142, 25, FORUM_NEXT);
}

bool militia_appeal_visible()
{
    return fundraiser.active && local_militia_safe() &&
        (any_local_paid_militia_course() || field_web_militia_load(
            militia_data(SECTOR(gWorldSectorX, gWorldSectorY))).appeal != FIELD_WEB_MILITIA_NO_APPEAL);
}

void militia_appeal_thread()
{
    const auto *title = FW_TEXT("First aid for militia training", "Verbandsmaterial für die Miliz",
        "Secours pour la milice", "Opatrunki dla milicji", "Аптечки для ополчения");
    line(title, 17, 69, 467, FONT14ARIAL, ink);
    if (!militia_appeal_visible()) {
        paragraph(FW_TEXT("Open this notice from the training sector.", "Öffne den Aufruf im Ausbildungssektor.",
                   "Ouvrez cet appel dans le secteur de formation.", "Otwórz apel w sektorze szkolenia.",
                   "Откройте объявление в секторе обучения."), 19, 110, 451, ink);
        return;
    }

    CHAR16 location[12], message[256];
    sector_text(location, gWorldSectorX, gWorldSectorY);
    swprintf(message, FW_TEXT("The militia course in %s needs first-aid supplies. Please leave them with our training team.",
                "Der Milizlehrgang in %s braucht Verbandsmaterial. Bitte gebt es beim Ausbildungsteam ab.",
                "La milice en %s a besoin de trousses de soins. Remettez-les à notre équipe de formation.",
                "Milicja w %s potrzebuje apteczek. Zostawcie je ekipie szkoleniowej.",
                "Для обучения в секторе %s нужны аптечки. Передайте их нашей учебной группе."), location);
    box(17, 91, 467, 105, color(127, 139, 102), color(247, 244, 224));
    paragraph(message, 30, 112, 432, ink);

    auto event = field_web_militia_load(militia_data(SECTOR(gWorldSectorX, gWorldSectorY)));
    if (event.appeal == FIELD_WEB_MILITIA_NO_APPEAL) {
        const bool town = local_paid_militia_course(false);
        const bool mobile = local_paid_militia_course(true);
        if ((!town && !mobile) || !field_web_militia_post(&event, GetWorldTotalMin(), !town)) {
            paragraph(FW_TEXT("The collection window is too close for a new appeal.", "Für einen neuen Aufruf ist die Ausgabe zu nah.",
                       "Le créneau approche, il est trop tard pour lancer un appel.", "Za mało czasu na nowy apel.",
                       "До выдачи осталось слишком мало времени."), 22, 216, 450, ink);
        } else {
            if (town)
                button(FW_TEXT("Appeal for town militia", "Aufruf für Stadtmiliz", "Appel pour la milice locale",
                            "Apel dla milicji miejskiej", "Помощь гарнизону"),
                       20, 214, 265, 29, MILITIA_PUBLISH, 0, grove);
            if (mobile)
                button(FW_TEXT("Appeal for mobile militia", "Aufruf für mobile Miliz", "Appel pour la milice mobile",
                            "Apel dla milicji mobilnej", "Помощь мобильному ополчению"),
                       20, town ? 253 : 214, 265, 29, MILITIA_PUBLISH, 1, grove);
        }
        return;
    }

    CHAR16 date[48];
    forum_date(date, event.posted);
    line(date, 22, 209, 205, FONT10ARIAL, ink);
    const auto *course = event.mobile_appeal ?
        FW_TEXT("Mobile militia", "Mobile Miliz", "Milice mobile", "Milicja mobilna", "Мобильное ополчение") :
        FW_TEXT("Town militia", "Stadtmiliz", "Milice locale", "Milicja miejska", "Гарнизон");
    line(course, 233, 209, 240, FONT10ARIAL, ink);
    const auto *status = event.appeal == FIELD_WEB_MILITIA_COLLECTED ?
        FW_TEXT("The team has collected the first-aid supplies.", "Das Team hat das Verbandsmaterial abgeholt.",
                "L'équipe a récupéré les trousses.", "Drużyna odebrała apteczki.", "Отряд забрал аптечки.") :
        event.appeal == FIELD_WEB_MILITIA_EXPIRED ||
            (field_web_militia_closes(event) && GetWorldTotalMin() >= field_web_militia_closes(event)) ?
        FW_TEXT("Collection has closed for this course.", "Die Ausgabe für diesen Lehrgang ist beendet.",
                "La remise est terminée pour cette session.", "Wydawanie dla tego szkolenia zakończone.",
                "Выдача для этого курса завершена.") :
        FW_TEXT("The fund is arranging the delivery. Collect it in this sector while the course is running.",
                "Der Fonds organisiert die Lieferung. Holt sie in diesem Sektor ab, solange der Lehrgang läuft.",
                "Le fonds organise la remise. Récupérez les trousses dans ce secteur pendant la formation.",
                "Fundusz organizuje dostawę. Odbierzcie ją w sektorze podczas szkolenia.",
                "Фонд готовит поставку. Заберите её в этом секторе, пока идёт обучение.");
    paragraph(status, 22, 232, 451, ink);
    button(FW_TEXT("Open the fund", "Zum Fonds", "Ouvrir le fonds", "Otwórz fundusz", "Открыть фонд"),
           22, 299, 265, 29, MILITIA_FUND, 0, grove);
}

void forum()
{
    texture_background(field_web_site_textures[FIELD_WEB_FORUM], width, height);
    fill(0, 0, width, 5, color(96, 116, 77));
    line(site_names[site.page], 16, 16, 413, FONT16ARIAL, ink);
    line(FW_TEXT("BOARD INDEX  /  SUPPLY  /  FIELD REPORTS  /  CANTEEN", "ÜBERSICHT  /  AUSRÜSTUNG  /  EINSÄTZE  /  KANTINE", "INDEX  /  MATÉRIEL  /  RAPPORTS  /  CANTINE", "FORUM  /  SPRZĘT  /  RAPORTY  /  KANTYNA", "ФОРУМ  /  СНАРЯЖЕНИЕ  /  ОТЧЁТЫ  /  СТОЛОВАЯ"), 17, 44, 467, FONT10ARIAL, ink);
    fill(12, 59, 478, 1, color(110, 125, 88));
    if (site.detail == militia_forum_detail) {
        militia_appeal_thread();
        return;
    }
    const auto *event = incident();
    const auto author = [](int thread, const FieldWebForumPost &post) {
        if (thread == FIELD_WEB_VENGEANCE_THREAD)
            return FW_TEXT("Repair crew", "Werkstatt", "L'atelier", "Warsztat", "Рембригада");
        if (thread == FIELD_WEB_STORY_THREAD && known_contact)
            return static_cast<const CHAR16 *>(gMercProfiles[known_contact->profile].zNickname);
        const auto messages = daily_messages(thread);
        if (!messages.empty()) return FieldWebDailySpeaker(messages.front()->speaker);
        return post.subject ? forum_authors[post.voice] : thread == FIELD_WEB_UPDATE_THREAD
            ? FW_TEXT("News Desk", "Redaktion", "Rédaction", "Redakcja", "Редакция") : forum_authors[2];
    };
    if (site.archive) {
        forum_archive();
        return;
    }
    if (site.detail < 0) {
        const auto *recent_label = FW_TEXT("New posts", "Neue Beiträge", "Nouveaux messages", "Nowe wpisy", "Новые сообщения");
        if (forum_recent) {
            line(recent_label, 291, 18, 132, FONT12ARIAL, ink, true);
            recent_forum_posts();
            return;
        }
        button(recent_label, 286, 12, 142, 26, FORUM_RECENT, 0, color(78, 94, 60));
        const UINT32 frame = color(127, 139, 102);
        fill(17, 68, 467, 24, color(78, 94, 60));
        line(FW_TEXT("THREAD", "THEMA", "SUJET", "TEMAT", "ТЕМА"), 24, 75, 235, FONT10ARIAL);
        line(FW_TEXT("AUTHOR", "AUTOR", "AUTEUR", "AUTOR", "АВТОР"), 292, 75, 116, FONT10ARIAL);
        line(FW_TEXT("POSTS", "BEITRÄGE", "MESSAGES", "WPISY", "СООБЩЕНИЯ"), 417, 75, 63, FONT10ARIAL, white, true);
        const bool vengeance = vengeance_thread_visible();
        const int row_height = vengeance ? 30 : 35;
        const int initial_order[] = {0, 1, 2, FIELD_WEB_FOURTH_POST, FIELD_WEB_EVENT_THREAD,
                                     FIELD_WEB_STORY_THREAD, FIELD_WEB_VENGEANCE_THREAD};
        struct ThreadActivity { int thread; uint32_t minute; size_t latest_reply; int initial_index; };
        ThreadActivity thread_order[sizeof initial_order / sizeof *initial_order];
        for (size_t i = 0; i < sizeof initial_order / sizeof *initial_order; ++i) {
            const int thread = initial_order[i];
            auto key = reply_record(thread, thread == FIELD_WEB_EVENT_THREAD ? event : nullptr);
            const auto *reply = field_web_find(profile.data(), profile.size(), key);
            const int slot = field_web_ambient_slot(thread);
            const size_t latest = slot >= 0 ? displayed_topics[slot].sequence :
                (reply ? static_cast<size_t>(reply - profile.data()) + 1 : 0);
            uint32_t minute = slot >= 0 ? displayed_topics[slot].activity :
                thread == FIELD_WEB_EVENT_THREAD && event ? event->usTime / NUM_SEC_IN_MIN : 0;
            key.kind = FIELD_WEB_FORUM_REPLY_TIME;
            if (const auto *when = field_web_find(profile.data(), profile.size(), key))
                minute = std::max(minute, static_cast<uint32_t>(when->detail));
            thread_order[i] = {thread, minute, latest, static_cast<int>(i)};
        }
        std::sort(std::begin(thread_order), std::end(thread_order), [](const auto &left, const auto &right) {
            if (left.minute != right.minute) return left.minute > right.minute;
            if (left.latest_reply != right.latest_reply) return left.latest_reply > right.latest_reply;
            return left.initial_index < right.initial_index;
        });
        int index = 0;
        for (const auto &entry : thread_order) {
            const int thread = entry.thread;
            const int slot = field_web_ambient_slot(thread);
            if (slot >= 0 && !displayed_topics[slot].ambient) continue;
            if ((thread == FIELD_WEB_EVENT_THREAD && !event) ||
                (thread == FIELD_WEB_STORY_THREAD && !has_forum_contact()) ||
                (thread == FIELD_WEB_VENGEANCE_THREAD && !vengeance)) continue;
            const auto post = forum_post(thread);
            const int y = 92 + row_height * index;
            const UINT32 body = index % 2 ? color(216, 223, 199) : color(245, 244, 224);
            fill(17, y, 467, row_height, body);
            fill(17, y + row_height - 1, 467, 1, frame);
            fill(282, y, 1, row_height, frame);
            fill(411, y, 1, row_height, frame);
            fill(28, y + 9, 10, 3, color(150, 100, 54));
            fill(27, y + 12, 18, 11, color(175, 123, 61));
            fill(28, y + 13, 16, 7, color(234, 186, 98));
            line(forum_subject(thread, post), 55, y + 9, 222, FONT12ARIAL, ink);
            line(author(thread, post), 292, y + 9, 114, FONT12ARIAL, ink);
            link_area(17, y, 467, row_height - 1, THREAD, thread);
            CHAR16 posts[12];
            const unsigned replied = slot >= 0 ? displayed_topics[slot].replies : (fundraiser.replies >> thread) & 1u;
            const auto messages = daily_messages(thread);
            const unsigned automatic = forum_message_count(messages);
            if (automatic && first_unread_message(displayed_topics[slot], messages) < automatic)
                box(38, y + 6, 8, 8, color(100, 79, 45), color(251, 212, 87));
            const unsigned base_count = automatic ? automatic : 1;
            swprintf(posts, u"%d", base_count + replied);
            line(posts, 417, y + 9, 63, FONT12ARIAL, ink, true);
            ++index;
        }
        const bool militia = militia_appeal_visible();
        if (incident() && fundraiser.active)
            button(FW_TEXT("Post a field update", "Einsatzupdate posten", "Publier un rapport", "Opublikuj raport", "Опубликовать сводку"),
                   19, 309, militia ? 145 : 218, 29, THREAD, FIELD_WEB_UPDATE_THREAD);
        if (militia)
            button(FW_TEXT("Militia notice", "Milizaufruf", "Appel pour la milice", "Apel milicji", "Запрос ополчения"),
                   178, 309, 145, 29, MILITIA_APPEAL);
        button(FW_TEXT("Campaign archive", "Kampagnenarchiv", "Archives de campagne", "Archiwum kampanii", "Архив кампаний"),
               militia ? 337 : 260, 309, militia ? 145 : 222, 29, ARCHIVE);
        if (forum_page)
            button(FW_TEXT("< Newer", "< Neuer", "< Récent", "< Nowsze", "< Новее"), 17, 349, 142, 25, FORUM_PREV);
        if (forum_has_more)
            button(FW_TEXT("Older >", "Älter >", "Ancien >", "Starsze >", "Старее >"), 175, 349, 142, 25, FORUM_NEXT);
        return;
    }
    const auto post = forum_post(site.detail);
    line(forum_subject(site.detail, post), 15, 68, 472, FONT14ARIAL, ink);
    box(17, 91, 467, 101, color(127, 139, 102), color(247, 244, 224));
    fill(21, 95, 109, 93, color(78, 94, 60));
    const auto messages = daily_messages(site.detail);
    const auto *origin = messages.empty() ? nullptr : FieldWebDailyOrigin(messages.front()->content);
    const unsigned message_count = forum_message_count(messages);
    const auto index = message_count ? std::min(message_page, message_count - 1) : 0;
    const auto message = forum_message(messages, index);
    const bool historical = message.historical;
    const auto *shown = historical ? nullptr : message.post;
    line(shown ? FieldWebDailySpeaker(shown->speaker) : author(site.detail, post), 25, 114, 100, FONT10ARIAL, white, true);
    if (shown) {
        CHAR16 date[40];
        forum_date(date, shown->minute);
        line(date, 25, 137, 100, FONT10ARIAL, amber, true);
    } else {
        line(historical ? FW_TEXT("OLD POST", "ALTER BEITRAG", "ANCIEN POST", "STARY WPIS", "СТАРАЯ ЗАПИСЬ")
                        : FW_TEXT("MEMBER", "MITGLIED", "MEMBRE", "CZŁONEK", "УЧАСТНИК"),
             25, 137, 100, FONT10ARIAL, amber, true);
    }
    if (message_count > 1) {
        CHAR16 position[20];
        swprintf(position, u"%d / %d", index + 1, message_count);
        line(position, 51, 163, 48, FONT10ARIAL, white, true);
        if (index) button(u"<", 27, 154, 23, 24, MESSAGE_PREV);
        if (index + 1 < message_count) button(u">", 101, 154, 23, 24, MESSAGE_NEXT);
    } else {
        forum_avatar(post.subject && post.voice == 3);
    }
    const int context = forum_reply_context(site.detail, event);
    const auto responses = forum_drafted_options(site.detail, context);
    if (site.detail == FIELD_WEB_VENGEANCE_THREAD) {
        short_paragraph(FW_TEXT("You asked us to move your repairs ahead of the neighbors'. That stopped the private appointment. Say in this thread whose decision it was. There is still a public queue.",
            "Ihr wolltet vor den Nachbarn drankommen. Damit ist der private Termin geplatzt. Sagt hier im Forum, von wem die Idee kam. Die öffentliche Warteliste gibt es noch.",
            "Vous vouliez passer avant les voisins. Le rendez-vous privé est annulé. Dites ici qui a pris cette décision. La file publique reste ouverte.",
            "Chcieliście wyprzedzić sąsiadów. Prywatny termin przepadł. Napiszcie tutaj, czyja to była decyzja. Wspólna kolejka wciąż działa.",
            "Вы хотели пройти раньше соседей. Личная запись отменена. Скажите здесь, кто так решил. Общая очередь ещё открыта."),
            143, 105, 327, 78, ink);
    } else if (site.detail == FIELD_WEB_STORY_THREAD) {
        const auto *message = known_contact ? contact_posts[known_contact->role].message : story_notice;
        short_paragraph(message, 143, 105, 327, 78, ink);
    } else if (post.subject) {
        const auto *body = historical ? origin : shown ? FieldWebDailyMessageText(shown->content, shown->step) : nullptr;
        const bool reacting = shown && ja2n_field_web::is_reaction_step(shown->step);
        if (reacting) {
            const auto *label = FW_TEXT("In reply to you", "Antwort an dich", "En réponse à votre message",
                                       "W odpowiedzi na twój wpis", "Ответ на ваш пост");
            CHAR16 source[100];
            if (ja2n_field_web::is_contextual_reaction(shown->step)) {
                const auto phase = ja2n_field_web::reaction_target_phase(shown->step);
                const auto target = std::find_if(messages.begin(), messages.end(), [&](const auto *row) {
                    return FieldWebDailyMessagePhase(row->content, row->step, row->speaker == 4) == phase;
                });
                if (target != messages.end()) {
                    const int page = static_cast<int>(target - messages.begin()) + (origin ? 2 : 1);
                    swprintf(source, FW_TEXT("In reply to you on post %d", "Antwort an dich zu Beitrag %d",
                                             "Réponse à votre message sur le post %d",
                                             "Odpowiedź na twój wpis pod postem %d",
                                             "Ответ на ваше сообщение к посту %d"), page);
                    label = source;
                }
            }
            line(label, 143, 102, 327, FONT10ARIAL, ink);
        }
        short_paragraph(body ? body : post.body, 143, reacting ? 119 : 105, 327, reacting ? 64 : 78, ink);
    } else {
        if (event) {
            CHAR16 sector[12], text[140];
            sector_text(sector, SECTORX(event->usSector), SECTORY(event->usSector));
            swprintf(text, FW_TEXT("Report from %s. %s Team losses: %d.",
                                  "Meldung aus %s. %s Gefallene im Team: %d.",
                                  "Rapport du secteur %s. %s Pertes de l'équipe : %d.",
                                  "Raport z sektora %s. %s Straty drużyny: %d.",
                                  "Донесение из сектора %s. %s Потери отряда: %d."), sector,
                     event->usIncidentFlags & INCIDENT_WIN ?
                        FW_TEXT("The position held.", "Die Stellung wurde gehalten.", "La position a tenu.",
                                "Utrzymano pozycję.", "Позицию удержали.") :
                        FW_TEXT("The team lost the fight.", "Das Team hat das Gefecht verloren.", "L'équipe a perdu le combat.",
                                "Drużyna przegrała starcie.", "Отряд проиграл бой."),
                     event->usKills[CAMPAIGNHISTORY_SD_MERC]);
            paragraph(text, 143, 105, 327, ink);
        }
    }
    const unsigned bit = 1u << site.detail;
    if (fundraiser.replies & bit) {
        box(17, 207, 467, 82, slate, color(225, 226, 218));
        line(site.detail == FIELD_WEB_UPDATE_THREAD ? FW_TEXT("YOUR UPDATE", "DEIN UPDATE", "VOTRE NOUVELLE", "TWÓJ RAPORT", "ВАША СВОДКА") : FW_TEXT("YOUR REPLY", "DEINE ANTWORT", "Votre réponse", "TWOJA ODPOWIEDŹ", "ВАШ ОТВЕТ"), 29, 216, 432, FONT10ARIAL, ink);
        const auto ref = reply_record(site.detail, event);
        if (const auto *row = field_web_find(profile.data(), profile.size(), ref)) {
            const int tone = field_web_conduct_tone(row->detail);
            paragraph(forum_stored_options(*row)[tone], 29, 239, 428, ink);
        }
    } else if (site.pending_tone >= 0) {
        box(17, 207, 467, 82, slate, color(225, 226, 218));
        line(FW_TEXT("PREVIEW", "VORSCHAU", "Aperçu", "PODGLĄD", "ПРЕДПРОСМОТР"), 29, 216, 432, FONT10ARIAL, ink);
        paragraph(responses[site.pending_tone], 29, 239, 428, ink);
        button(FW_TEXT("Choose another", "Andere Antwort", "Autre réponse", "Inna odpowiedź", "Другой ответ"), 17, 302, 197, 29, BACK);
        button(FW_TEXT("Send", "Absenden", "Envoyer", "Wyślij", "Отправить"), 289, 302, 194, 29, SEND);
    } else {
        line(FW_TEXT("Choose a reply", "Antwort auswählen", "Choisir une réponse", "Wybierz odpowiedź", "Выберите ответ"), 17, 204, 467, FONT12ARIAL, ink);
        for (int tone = 0; tone < FIELD_WEB_TONE_COUNT; ++tone)
            forum_reply_card(responses[tone], tone);
    }
}

const CHAR16 *const conduct_effects[] = {
    FW_TEXT("The usual supporters have checked in.", "Die bisherigen Unterstützer haben sich gemeldet.", "Les habitués ont donné signe de vie.", "Stali darczyńcy już się odezwali.", "Постоянные сторонники вышли на связь."),
    FW_TEXT("Several supporters have raised their pledges.", "Einige Unterstützer haben ihre Zusagen erhöht.", "Plusieurs donateurs ont augmenté leurs promesses.", "Część darczyńców obiecała wpłacić więcej.", "Некоторые сторонники обещали дать больше."),
    FW_TEXT("Supporters are making new pledges each week.", "Die Unterstützer geben jede Woche neue Zusagen.", "Les promesses changent d'une semaine à l'autre.", "Darczyńcy składają nowe deklaracje co tydzień.", "Сторонники дают новые обещания каждую неделю."),
    FW_TEXT("Some supporters have scaled back their pledges.", "Manche Unterstützer haben ihre Zusagen gekürzt.", "Certains donateurs ont revu leur promesse à la baisse.", "Niektórzy darczyńcy zmniejszyli deklarowane kwoty.", "Некоторые сторонники сократили обещанные взносы."),
};

void fund_page_backing(UINT32 trim)
{
    constexpr FieldWebTexture board{field_web_canvas_texture, 221, 193, 159, 6};
    texture_background(board, width, height);
    box(9, 8, 484, 332, trim, color(248, 238, 215));
    texture_area(field_web_fund_paper, 10, 10, 482, 328);
    if (site.detail >= 0 && fund_brand)
        texture_area(fund_cloth(), 450, 15, 32, 32);
}

void supply_page_background(const CHAR16 *title)
{
    const UINT32 trim = color(148, 88, 88);
    fund_page_backing(trim);
    line(title, 19, 20, 426, FONT16ARIAL, ink);
    fill(19, 48, 461, 1, trim);
}

void supply_decline_button()
{
    button(FW_TEXT("Decline", "Ablehnen", "Refuser", "Odrzuć", "Отказаться"),
           22, 258, 135, 27, SUPPLY_DECLINE, 0, color(111, 63, 68));
}

void metavira_supply_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    supply_page_background(FW_TEXT("Supplies at G11", "Vorräte in G11", "Ravitaillement en G11",
                                   "Zapasy w G11", "Припасы в G11"));

    static const CHAR16 *const messages[] = {u"",
        FW_TEXT("Brenda set aside a toolkit for rebuilding. Your team can collect it in G11.",
                "Brenda hat einen Werkzeugkasten für den Wiederaufbau zurückgelegt. Euer Team kann ihn in G11 abholen.",
                "Brenda a mis une caisse à outils de côté pour la reconstruction. Votre équipe peut la retirer en G11.",
                "Brenda odłożyła skrzynkę narzędziową do odbudowy. Wasza ekipa może ją odebrać w G11.",
                "Бренда отложила инструменты для восстановления. Ваш отряд может забрать их в G11."),
        FW_TEXT("The clinic can spare one first-aid kit today if you bring a canteen. Tomorrow's shipment means two kits and you keep the canteen.",
                "Die Krankenstation hat heute einen Verbandskasten übrig und braucht eine Feldflasche. Mit der Lieferung morgen gibt es zwei Kästen, und ihr könnt die Flasche behalten.",
                "Le dispensaire peut céder une trousse aujourd'hui contre une gourde. Avec la livraison de demain, vous aurez deux trousses et vous garderez la gourde.",
                "Punkt medyczny ma dziś jedną apteczkę na wymianę za manierkę. Po jutrzejszej dostawie dostaniecie dwie i zatrzymacie manierkę.",
                "Сегодня в медпункте дадут одну аптечку в обмен на флягу. Завтра подвезут запасы: получите две аптечки, и фляга останется у вас."),
        FW_TEXT("The supplies are for the residents. Bring them a usable first-aid kit starting tomorrow to reopen the arrangement.",
                "Die Vorräte bleiben bei den Bewohnern. Bringt ihnen ab morgen einen brauchbaren Verbandskasten, um wieder Hilfe zu bekommen.",
                "Le dispensaire garde ses réserves pour les habitants. À partir de demain, apportez-lui une trousse qui contient encore de quoi soigner quelqu'un.",
                "Zapasy zostają u mieszkańców. Jeśli chcecie wrócić do rozmów, przynieście od jutra apteczkę z zapasem opatrunków.",
                "Запасы оставили жителям. Если хотите снова договориться, принесите им аптечку с перевязочными материалами. Приём с завтрашнего дня."),
        FW_TEXT("A toolkit is reserved for your team in G11.", "Ein Werkzeugkasten ist für euer Team in G11 reserviert.",
                "Une caisse à outils est réservée à votre équipe en G11.", "W G11 czeka na was skrzynka narzędziowa.",
                "В G11 для вашего отряда отложен ящик с инструментами."),
        FW_TEXT("Exchange a usable canteen from your inventory for one first-aid kit in G11.",
                "Tauscht in G11 eine brauchbare Feldflasche aus dem Inventar gegen einen Verbandskasten.",
                "En G11, apportez une gourde avec de l'eau pour l'échanger contre une trousse de secours.",
                "W G11 wymieńcie manierkę z wodą na jedną apteczkę.",
                "В G11 обменяйте флягу с водой на одну аптечку."),
        FW_TEXT("Two first-aid kits are reserved for your team in G11.", "Zwei Verbandskästen sind für euer Team in G11 reserviert.",
                "Deux trousses de secours sont réservées à votre équipe en G11.", "W G11 czekają na was dwie apteczki.",
                "В G11 для вашего отряда отложены две аптечки."),
        FW_TEXT("Deliver one usable first-aid kit from your inventory to the residents in G11.",
                "Gebt den Bewohnern in G11 einen brauchbaren Verbandskasten aus eurem Inventar.",
                "Remettez aux habitants de G11 une trousse de secours qui contient encore de quoi faire un pansement.",
                "Dajcie mieszkańcom G11 jedną apteczkę z zapasem opatrunków.",
                "Передайте жителям G11 аптечку, в которой ещё остались перевязочные материалы."),
        FW_TEXT("The supplies were placed near your team in G11.", "Die Vorräte wurden bei eurem Team in G11 abgelegt.",
                "Les fournitures ont été déposées près de votre équipe en G11.", "Zapasy są obok waszej ekipy w G11.",
                "Припасы оставлены рядом с вашим отрядом в G11."),
        FW_TEXT("Your team declined this arrangement.", "Euer Team hat das Angebot abgelehnt.",
                "Votre équipe a décliné l'offre.", "Wasza ekipa odrzuciła ofertę.", "Ваш отряд отказался от предложения.")
    };
    static_assert(sizeof messages / sizeof *messages == FIELD_WEB_SIDE_DECLINED + 1, "supply status text");
    short_paragraph(messages[event.status], 22, 65, 451, 72, ink);

    if (event.status <= FIELD_WEB_SIDE_WITHHELD) {
        const auto *label = event.status == FIELD_WEB_SIDE_TRADE_OFFER ?
            FW_TEXT("Reserve two kits for tomorrow", "Zwei Verbandskästen für morgen", "Réserver deux trousses pour demain",
                    "Zarezerwuj dwie apteczki na jutro", "Заказать две аптечки на завтра") :
            event.status == FIELD_WEB_SIDE_WITHHELD ?
            FW_TEXT("Help the residents", "Den Bewohnern helfen", "Aider les habitants", "Pomóż mieszkańcom", "Помочь жителям") :
            FW_TEXT("Accept the toolkit", "Werkzeugkasten annehmen", "Accepter la caisse à outils", "Przyjmij skrzynkę narzędziową", "Принять инструменты");
        button(label, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("Trade a canteen today", "Heute Feldflasche tauschen", "Échanger une gourde aujourd'hui",
                           "Wymień manierkę dzisiaj", "Обменять флягу сегодня"),
                   22, 185, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
    } else if (event.status < FIELD_WEB_SIDE_SETTLED) {
        if (!field_web_side_due(event, GetWorldDay())) {
            CHAR16 date[104];
            swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                                  "Dostępne od dnia %d", "Доступно с %d-го дня"), event.day);
            line(date, 22, 150, 450, FONT12ARIAL, ink);
        } else if (!supply_recipient(supply)) {
            short_paragraph(FW_TEXT("Enter secure G11 with your team and reopen the laptop.",
                "Betretet das gesicherte G11 mit eurem Team und öffnet dort den Laptop.",
                "Entrez avec votre équipe en G11 sécurisé puis rouvrez le portable.",
                "Wejdźcie z ekipą do zabezpieczonego G11 i otwórzcie tam laptop.",
                "Войдите отрядом в безопасный сектор G11 и снова откройте ноутбук."),
                22, 146, 451, 64, ink);
            button(FW_TEXT("Find G11 on the map", "G11 auf der Karte zeigen", "Voir G11 sur la carte",
                           "Pokaż G11 na mapie", "Показать G11 на карте"),
                   22, 214, 322, 30, SUPPLY_MAP, 0, teal);
        } else if ((event.status == FIELD_WEB_SIDE_AID_WAIT || event.status == FIELD_WEB_SIDE_MEDICAL_TRADE) &&
                   !campaign_supply_payment(supply, event.status).object) {
            short_paragraph(FW_TEXT("A team member in G11 needs the item listed above.", "Ein Teammitglied in G11 braucht den genannten Gegenstand.",
                 "Un membre de l'équipe en G11 doit avoir l'objet indiqué.", "Ktoś z ekipy w G11 musi mieć wskazany przedmiot.",
                 "У бойца в G11 должен быть указанный предмет."), 22, 146, 451, 62, ink);
        } else {
            const auto *label = event.status == FIELD_WEB_SIDE_AID_WAIT ?
                FW_TEXT("Hand over first-aid kit", "Verbandskasten abgeben", "Remettre la trousse", "Przekaż apteczkę", "Передать аптечку") :
                FW_TEXT("Collect supplies in G11", "Vorräte in G11 abholen", "Retirer les fournitures en G11",
                        "Odbierz zapasy w G11", "Забрать припасы в G11");
            button(label, 22, 146, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (event.status < FIELD_WEB_SIDE_SETTLED) supply_decline_button();
    if (supply_message) line(supply_message, 22, 300, 451, FONT12ARIAL, ink);
}

void legion_supply_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    supply_page_background(FW_TEXT("G12 supply ledger", "Bestandsbuch G12", "Registre des stocks de G12",
                                   "Rejestr zapasów G12", "Ведомость запасов G12"));
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("Fatima sent the signed inventory. The repair crew can put aside two toolkits for your team by tomorrow.",
                          "Fatima hat die unterschriebene Bestandsliste geschickt. Die Werkstatt legt euch bis morgen zwei Werkzeugkästen zurück.",
                          "Fatima a transmis l'inventaire signé. L'atelier peut vous mettre deux caisses à outils de côté pour demain.",
                          "Fatima przysłała podpisany spis. Do jutra warsztat może odłożyć dla was dwie skrzynki narzędziowe.",
                          "Фатима прислала опись с подписью. К завтрашнему дню мастерская может отложить для вас два набора инструментов.");
        accept = FW_TEXT("Reserve two toolkits", "Zwei Werkzeugkästen reservieren", "Réserver deux caisses à outils",
                         "Zarezerwuj dwie skrzynki narzędziowe", "Заказать два набора инструментов");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The workshop says it's got a toolkit now. The medics say they'll have two first-aid kits tomorrow. Both lists are right, which is a first.",
                          "Die Werkstatt hat jetzt einen Werkzeugkasten. Die Sanitäter haben morgen zwei Verbandskästen. Zur Abwechslung stimmen beide Listen.",
                          "L'atelier a une caisse à outils tout de suite. Les soignants auront deux trousses demain. Pour une fois, les deux listes disent vrai.",
                          "Warsztat ma od ręki skrzynkę narzędziową. Sanitariusze jutro będą mieli dwie apteczki. Tym razem oba spisy się zgadzają.",
                          "В мастерской уже есть ящик с инструментами. У медиков завтра будут две аптечки. В кои-то веки обеим ведомостям можно верить.");
        accept = FW_TEXT("Reserve two first-aid kits", "Zwei Verbandskästen reservieren", "Réserver deux trousses de secours",
                         "Zarezerwuj dwie apteczki", "Заказать две аптечки");
        button(FW_TEXT("Take the workshop toolkit", "Werkzeugkasten wählen", "Choisir la caisse à outils de l'atelier",
                       "Wybierz skrzynkę z warsztatu", "Выбрать ящик с инструментами"),
               22, 185, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The storekeepers crossed you off the early list. They can still spare one first-aid kit at the regular issue in two days. Miss the shift and it goes back into stock.",
                          "Die Lagerleute haben euch von der Liste für die Vorausgabe gestrichen. Bei der regulären Ausgabe übermorgen ist noch ein Verbandskasten frei. Wer zu spät kommt, geht leer aus.",
                          "Le dépôt vous a retirés de la liste prioritaire. Il reste une trousse pour la distribution d'après-demain. Passé le créneau, elle retourne en réserve.",
                          "Magazynierzy skreślili was z listy pierwszeństwa. Na zwykłym wydaniu pojutrze znajdzie się dla was apteczka. Po dyżurze wróci na półkę.",
                          "Кладовщики вычеркнули вас из списка на досрочную выдачу. Послезавтра в общей очереди вам оставят одну аптечку. Опоздаете - она вернётся на склад.");
        accept = FW_TEXT("Book the regular issue", "Regulären Abholtermin buchen", "Réserver le créneau de distribution",
                         "Zapisz się na zwykłe wydanie", "Записаться на общую выдачу");
        break;
    case FIELD_WEB_SIDE_REBUILD_WAIT:
        message = FW_TEXT("The workshop is holding one toolkit for the team in G12.",
                          "Die Werkstatt hält einen Werkzeugkasten für euch in G12 bereit.",
                          "L'atelier vous garde une caisse à outils en G12.",
                          "Warsztat w G12 trzyma dla was skrzynkę narzędziową.",
                          "Мастерская в G12 держит для вас ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_MEDICAL_WAIT:
        message = FW_TEXT("The medics will put two first-aid kits aside for you in G12.",
                          "Die Sanitäter legen euch zwei Verbandskästen in G12 zurück.",
                          "Les soignants vous mettent deux trousses de secours de côté en G12.",
                          "Sanitariusze odłożą dla was dwie apteczki w G12.",
                          "Медики отложат для вас две аптечки в G12.");
        break;
    case FIELD_WEB_SIDE_LEGION_CREW:
        message = FW_TEXT("The repair crew will have both toolkits at its post in G12.",
                          "Beide Werkzeugkästen liegen zur Abholung bei der Werkstatt in G12 bereit.",
                          "Les deux caisses à outils vous attendront à l'atelier de G12.",
                          "Obie skrzynki będą czekać na was w warsztacie w G12.",
                          "Оба набора инструментов будут ждать вас в мастерской в G12.");
        break;
    case FIELD_WEB_SIDE_LEGION_WINDOW:
        message = FW_TEXT("The depot can release one first-aid kit in G12 at the agreed time.",
                          "Das Lager gibt euch zum vereinbarten Termin einen Verbandskasten in G12 aus.",
                          "Le dépôt de G12 vous remettra une trousse au créneau convenu.",
                          "Magazyn w G12 wyda wam apteczkę w umówionym terminie.",
                          "На складе в G12 вам выдадут одну аптечку в назначенное время.");
        break;
    case FIELD_WEB_SIDE_LEGION_MISSED:
        message = FW_TEXT("The shift is over. The first-aid kit went back onto the shelf.",
                          "Die Schicht ist vorbei. Der Verbandskasten ist wieder im Lagerbestand.",
                          "La permanence est terminée. La trousse est retournée en réserve.",
                          "Dyżur się skończył. Apteczka wróciła na półkę.",
                          "Смена закончилась. Аптечку вернули на склад.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The stores have signed out your supplies. They're beside your team in G12.",
                          "Die Ausgabe ist im Bestandsbuch vermerkt. Die Vorräte liegen bei eurem Team in G12.",
                          "La sortie est inscrite dans le registre. Le matériel est à côté de votre équipe en G12.",
                          "Wydanie wpisano do rejestru. Zapasy są obok waszej ekipy w G12.",
                          "Выдачу отметили в ведомости. Припасы лежат рядом с вашим отрядом в G12.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("Your team turned down this issue.",
                          "Euer Team hat auf diese Ausgabe verzichtet.",
                          "Votre équipe a renoncé à cette distribution.",
                          "Wasza ekipa zrezygnowała z tej dostawy.",
                          "Ваш отряд отказался от этой выдачи.");
        break;
    default: return;
    }
    short_paragraph(message, 22, 65, 451, 72, ink);

    if (accept) {
        button(accept, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.day) {
        CHAR16 date[104];
        if (event.status == FIELD_WEB_SIDE_LEGION_WINDOW) {
            swprintf(date, FW_TEXT("Day %d, %02d:00 to %02d:00", "Tag %d, %02d:00 bis %02d:00",
                                  "Jour %d, de %02d:00 à %02d:00", "Dzień %d, od %02d:00 do %02d:00",
                                  "День %d, с %02d:00 до %02d:00"),
                     event.day, FIELD_WEB_LEGION_OPEN_HOUR, FIELD_WEB_LEGION_CLOSE_HOUR);
        } else {
            swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                                  "Dostępne od dnia %d", "Доступно с %d-го дня"), event.day);
        }
        line(date, 22, 150, 320, FONT12ARIAL, ink);
        if (!supply_recipient(supply)) {
            button(FW_TEXT("Find G12 on the map", "G12 auf der Karte zeigen", "Voir G12 sur la carte",
                           "Pokaż G12 na mapie", "Показать G12 на карте"),
                   22, 184, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            button(FW_TEXT("Collect supplies in G12", "Vorräte in G12 abholen", "Retirer le matériel en G12",
                           "Odbierz zapasy w G12", "Забрать припасы в G12"),
                   22, 184, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (accept || event.day) supply_decline_button();
}

void night_relay_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    CHAR16 location[12], title[100];
    sector_text(location, supply.x, supply.y);
    swprintf(title, FW_TEXT("Night relay in %s", "Nachtfunk in %s", "Relais de nuit en %s",
                           "Nocna łączność w %s", "Ночная связь в %s"), location);
    supply_page_background(title);

    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The watch saw your night report. Check in at the relay next evening and pick up a first-aid kit.",
            "Die Nachtwache hat euren Einsatzbericht gelesen. Meldet euch am nächsten Abend an der Funkstelle und holt einen Verbandskasten ab.",
            "La garde a lu votre rapport de nuit. Passez au relais le soir venu pour vous signaler et prendre une trousse de secours.",
            "Warta przeczytała wasz nocny meldunek. Zgłoście się najbliższego wieczoru w punkcie łączności i odbierzcie apteczkę.",
            "Караул прочитал ваш ночной рапорт. В ближайший вечер отметьтесь на посту связи и заберите аптечку.");
        accept = FW_TEXT("Reserve the night relay", "Nachtfunk vereinbaren", "Réserver le relais de nuit",
                         "Umów nocną łączność", "Записаться на ночную связь");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("A radio operator can bring batteries along with your first-aid kit. That visit lasts an hour. The ordinary night pickup lasts until dawn.",
            "Der Funker kann zum Verbandskasten Batterien mitbringen. Dafür ist er nur eine Stunde da. Die normale Nachtabholung läuft bis zum Morgen.",
            "L'opérateur peut joindre des piles à la trousse, mais il ne restera qu'une heure. Le retrait habituel reste possible jusqu'à l'aube.",
            "Radiooperator może dorzucić baterie do apteczki, ale będzie tylko przez godzinę. Zwykły odbiór nocny jest możliwy aż do rana.",
            "Связист может принести к аптечке батарейки, но пробудет только час. Обычная ночная выдача открыта до рассвета.");
        accept = FW_TEXT("Take the regular night slot", "Normale Nachtabholung wählen",
                         "Choisir le créneau de nuit habituel", "Wybierz zwykły odbiór nocny", "Выбрать обычную ночную выдачу");
        button(FW_TEXT("Book the shorter slot with batteries", "Kurzen Termin mit Batterien buchen",
                       "Réserver le créneau court avec piles", "Zarezerwuj krótszy termin z bateriami", "Выбрать короткое окно с батарейками"),
               22, 185, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The watch called off the private relay. You can still reserve a first-aid kit at the regular day desk.",
            "Die Nachtwache hat den privaten Funktermin gestrichen. Bei der normalen Tagesausgabe könnt ihr weiterhin einen Verbandskasten reservieren.",
            "La garde annule le rendez-vous radio privé. Vous pouvez encore réserver une trousse au guichet de jour.",
            "Warta odwołała prywatny termin łączności. Nadal możecie zarezerwować apteczkę w dziennym punkcie wydawania.",
            "Караул отменил отдельный сеанс связи. Аптечку по-прежнему можно заказать на обычной дневной выдаче.");
        accept = FW_TEXT("Reserve at the day desk", "Bei der Tagesausgabe reservieren",
                         "Réserver au guichet de jour", "Zarezerwuj odbiór za dnia", "Заказать на дневной выдаче");
        break;
    case FIELD_WEB_SIDE_NIGHT_RELAY:
        message = FW_TEXT("The watch will confirm your call and issue a first-aid kit during the booked night shift.",
            "Die Nachtwache bestätigt euren Funkspruch und gibt während der gebuchten Nachtschicht einen Verbandskasten aus.",
            "La garde confirmera votre appel et vous remettra une trousse pendant le créneau de nuit réservé.",
            "Warta potwierdzi wasze zgłoszenie i wyda apteczkę podczas umówionej nocnej zmiany.",
            "Караул подтвердит ваш вызов и выдаст аптечку в назначенную ночную смену.");
        break;
    case FIELD_WEB_SIDE_NIGHT_BATTERIES:
        message = FW_TEXT("The radio operator has one first-aid kit and a pack of batteries for you. Check in during the agreed hour.",
            "Der Funker hat einen Verbandskasten und eine Packung Batterien für euch. Meldet euch innerhalb der vereinbarten Stunde.",
            "L'opérateur vous garde une trousse et un paquet de piles. Signalez-vous pendant l'heure convenue.",
            "Radiooperator ma dla was apteczkę i opakowanie baterii. Zgłoście się w ciągu umówionej godziny.",
            "Связист отложил аптечку и упаковку батареек. Выйдите на связь в назначенный час.");
        break;
    case FIELD_WEB_SIDE_NIGHT_DAY_DESK:
        message = FW_TEXT("A first-aid kit is reserved at the day desk. Your team can collect it on a day shift.",
            "Bei der Tagesausgabe ist ein Verbandskasten reserviert. Euer Team kann ihn während einer Tagschicht abholen.",
            "Une trousse est réservée au guichet de jour. Votre équipe peut la prendre pendant une permanence.",
            "W dziennym punkcie wydawania odłożono apteczkę. Możecie ją odebrać podczas dziennej zmiany.",
            "На дневной выдаче для вас отложили аптечку. Забрать её можно в дневную смену.");
        break;
    case FIELD_WEB_SIDE_NIGHT_MISSED:
        message = FW_TEXT("Your relay window has closed. The watch returned the supplies to its reserve.",
            "Euer Funkfenster ist vorbei. Die Nachtwache hat die Vorräte wieder eingelagert.",
            "Votre créneau radio est terminé. La garde a remis le matériel en réserve.",
            "Wasz termin łączności minął. Warta odłożyła zapasy z powrotem do magazynu.",
            "Ваш сеанс связи закончился. Караул вернул припасы на склад.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The handover is confirmed. The supplies are beside your team.",
            "Die Übergabe ist bestätigt. Die Vorräte liegen bei eurem Team.",
            "La remise est confirmée. Le matériel est à côté de votre équipe.",
            "Przekazanie potwierdzone. Zapasy są obok waszej ekipy.",
            "Передача подтверждена. Припасы лежат рядом с вашим отрядом.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("Your team turned down this arrangement.", "Euer Team hat das Angebot abgelehnt.",
            "Votre équipe a décliné cette proposition.", "Wasza ekipa odrzuciła tę propozycję.", "Ваш отряд отказался от этого предложения.");
        break;
    default: return;
    }
    short_paragraph(message, 22, 65, 451, 72, ink);

    if (accept) {
        button(accept, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.day) {
        CHAR16 date[104];
        if (event.status == FIELD_WEB_SIDE_NIGHT_RELAY) {
            swprintf(date, FW_TEXT("Day %d %02d:00 to Day %d %02d:00", "Tag %d %02d:00 bis Tag %d %02d:00",
                                  "Du jour %d à %02d:00 au jour %d à %02d:00",
                                  "Od dnia %d, %02d:00 do dnia %d, %02d:00",
                                  "С дня %d, %02d:00 до дня %d, %02d:00"),
                     event.day, FIELD_WEB_NIGHT_DUSK, event.day + 1, FIELD_WEB_NIGHT_DAWN);
        } else if (event.status == FIELD_WEB_SIDE_NIGHT_BATTERIES) {
            swprintf(date, FW_TEXT("Day %d, %02d:00 to %02d:00", "Tag %d, %02d:00 bis %02d:00",
                                  "Jour %d, de %02d:00 à %02d:00", "Dzień %d, od %02d:00 do %02d:00",
                                  "День %d, с %02d:00 до %02d:00"),
                     event.day + 1, FIELD_WEB_NIGHT_BATTERY_OPEN, FIELD_WEB_NIGHT_BATTERY_CLOSE);
        } else {
            swprintf(date, FW_TEXT("From Day %d, %02d:00 to %02d:00 daily",
                                  "Ab Tag %d täglich %02d:00 bis %02d:00",
                                  "Dès le jour %d, de %02d:00 à %02d:00 chaque jour",
                                  "Od dnia %d codziennie od %02d:00 do %02d:00",
                                  "С дня %d ежедневно с %02d:00 до %02d:00"),
                     event.day, FIELD_WEB_NIGHT_DAWN, FIELD_WEB_NIGHT_DUSK);
        }
        line(date, 22, 150, 320, FONT12ARIAL, ink);
        if (!supply_recipient(supply)) {
            button(FW_TEXT("Show handover sector", "Übergabesektor anzeigen", "Afficher le secteur de remise",
                           "Pokaż sektor przekazania", "Показать сектор передачи"),
                   22, 184, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const auto *label = event.status == FIELD_WEB_SIDE_NIGHT_DAY_DESK ?
                FW_TEXT("Collect at the day desk", "Bei der Tagesausgabe abholen", "Retirer au guichet de jour",
                        "Odbierz zapasy za dnia", "Забрать на дневной выдаче") :
                FW_TEXT("Check in and collect supplies", "Einfunken und Vorräte abholen", "Se signaler et retirer le matériel",
                        "Zgłoś się i odbierz zapasy", "Выйти на связь и забрать припасы");
            button(label, 22, 184, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (accept || event.day) supply_decline_button();
}

void omerta_workshop_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    supply_page_background(FW_TEXT("Omerta workshop", "Werkstatt von Omerta", "Atelier d'Omerta",
                                   "Warsztat w Omercie", "Мастерская Омерты"));
    const CHAR16 *message = nullptr;
    const CHAR16 *reply = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The shop crew found a parts crate while clearing A9. They can set aside a toolkit and wire cutters for your team.",
            "Beim Aufräumen in A9 hat die Werkstatt eine Ersatzteilkiste gefunden. Sie legt euch einen Werkzeugkasten und einen Drahtschneider zurück.",
            "En déblayant A9, l'équipe de l'atelier a trouvé une caisse de pièces. Elle peut vous mettre de côté une caisse à outils et une pince coupante.",
            "Podczas porządków w A9 ekipa warsztatu znalazła skrzynię z częściami. Może odłożyć dla was skrzynkę narzędziową i nożyce do drutu.",
            "При расчистке A9 рабочие нашли ящик запчастей. Для вашего отряда могут отложить набор инструментов и кусачки.");
        accept = FW_TEXT("Reserve the tools", "Werkzeug reservieren", "Réserver les outils",
                         "Zarezerwuj narzędzia", "Зарезервировать инструменты");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (!omerta_report_confirmed(supply)) {
            message = FW_TEXT("The runner will wait until A9 is secure before passing on your report.",
                "Der Rückkehrer wartet mit eurem Bericht, bis A9 wieder sicher ist.",
                "Le coursier attendra qu'A9 soit sécurisé avant de transmettre votre rapport.",
                "Kurier przekaże wasz meldunek, gdy w A9 znów będzie bezpiecznie.",
                "Курьер передаст ваш рапорт, когда в A9 снова будет безопасно.");
            break;
        }
        message = FW_TEXT("One set of directions says A9 is clear. The other says to stay away. A runner asks for your confirmed report and will leave a toolkit tomorrow.",
            "Auf einem Zettel steht, A9 sei frei. Auf dem anderen steht, man solle wegbleiben. Ein Rückkehrer bittet um euren bestätigten Bericht und bringt morgen Werkzeug.",
            "Un itinéraire indique qu'A9 est sûr. L'autre déconseille d'y passer. Un coursier demande votre rapport confirmé et déposera des outils demain.",
            "Jedna kartka mówi, że w A9 jest spokojnie. Druga każe omijać sektor. Kurier prosi o potwierdzony meldunek i jutro zostawi narzędzia.",
            "На одной схеме A9 отмечен как безопасный, на другой велено обходить его. Курьер просит подтверждённый рапорт и завтра оставит инструменты.");
        reply = FW_TEXT("Our team secured A9. Check again before you set out.",
                        "Unser Trupp hat A9 gesichert. Prüft die Lage noch einmal, bevor ihr aufbrecht.",
                        "Notre équipe a sécurisé A9. Vérifiez la situation avant de partir.",
                        "Nasz oddział zabezpieczył A9. Przed wyruszeniem sprawdźcie, czy sytuacja się nie zmieniła.",
                        "Наш отряд зачистил A9. Перед выходом ещё раз проверьте обстановку.");
        accept = FW_TEXT("Pass on the A9 report", "A9-Bericht weitergeben", "Transmettre le rapport sur A9",
                         "Przekaż meldunek z A9", "Передать рапорт по A9");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("After complaints from the shop crew, the foreman withdrew the offer. An apology will get you a new time to pick up a toolkit.",
            "Nach Beschwerden aus der Werkstatt hat der Vorarbeiter die Zusage zurückgezogen. Nach einer Entschuldigung gibt er euch einen neuen Termin für den Werkzeugkasten.",
            "Après des plaintes de l'équipe, le chef d'atelier a retiré son offre. Des excuses permettront de fixer un nouveau retrait pour une caisse à outils.",
            "Po skargach ekipy kierownik warsztatu wycofał ofertę. Po przeprosinach wyznaczy nowy termin odbioru skrzynki narzędziowej.",
            "После жалоб рабочих мастер отозвал предложение. Если извинитесь, он назначит новое время выдачи инструментов.");
        reply = FW_TEXT("I spoke out of turn. Sorry for putting your crew on the spot.",
                        "Ich hab mich im Ton vergriffen. Tut mir leid, dass ich eure Leute in die Klemme gebracht hab.",
                        "J'ai parlé trop vite. Pardon d'avoir mis votre équipe dans l'embarras.",
                        "To było nie na miejscu. Przepraszam, że wasza ekipa znalazła się w trudnej sytuacji.",
                        "С моей стороны это было лишнее. Простите, что поставил вашу бригаду в неловкое положение.");
        accept = FW_TEXT("Send the apology", "Entschuldigung abschicken", "Envoyer les excuses",
                         "Wyślij przeprosiny", "Отправить извинение");
        break;
    case FIELD_WEB_SIDE_OMERTA_CACHE:
        message = FW_TEXT("The crew has the toolkit and wire cutters ready in A9.",
            "Die Werkstatt hat den Werkzeugkasten und den Drahtschneider in A9 bereitgelegt.",
            "La caisse à outils et la pince coupante sont prêtes à l'atelier d'A9.",
            "Skrzynka narzędziowa i nożyce czekają w A9.",
            "Инструменты и кусачки ждут вас в A9.");
        break;
    case FIELD_WEB_SIDE_OMERTA_REPORT:
        message = FW_TEXT("The runner passed on your report and will leave a toolkit with the crew in A9.",
            "Der Rückkehrer hat euren Bericht weitergegeben und hinterlegt einen Werkzeugkasten bei der Werkstatt in A9.",
            "Le coursier a transmis votre rapport. Il laissera une caisse à outils à l'atelier d'A9.",
            "Kurier przekazał meldunek i zostawi skrzynkę narzędziową w warsztacie w A9.",
            "Курьер передал ваш рапорт. Набор инструментов он оставит в мастерской в A9.");
        break;
    case FIELD_WEB_SIDE_OMERTA_APOLOGY:
        message = FW_TEXT("The foreman accepted your apology. The toolkit will be held in A9 for the shift below.",
            "Der Vorarbeiter hat eure Entschuldigung angenommen. In A9 liegt während der angegebenen Schicht ein Werkzeugkasten für euch bereit.",
            "Le chef d'atelier a accepté vos excuses. La caisse à outils vous attendra en A9 aux heures indiquées.",
            "Kierownik przyjął przeprosiny. Skrzynka narzędziowa będzie do odbioru w A9 podczas podanej zmiany.",
            "Мастер принял извинения. Набор инструментов можно будет забрать в A9 в указанную смену.");
        break;
    case FIELD_WEB_SIDE_OMERTA_MISSED:
        message = FW_TEXT("The shift ended. The foreman put the toolkit back in stock.",
            "Die Schicht ist vorbei. Der Vorarbeiter hat den Werkzeugkasten wieder eingelagert.",
            "La permanence est terminée. Le chef d'atelier a remis la caisse à outils en réserve.",
            "Zmiana się skończyła. Kierownik odłożył skrzynkę narzędziową do magazynu.",
            "Смена закончилась. Мастер вернул инструменты на склад.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The workshop logged the delivery and left the tools beside your team in A9.",
            "Die Werkstatt hat die Ausgabe in A9 verbucht und das Werkzeug bei eurem Team abgelegt.",
            "L'atelier a enregistré la remise et déposé les outils près de votre équipe en A9.",
            "Warsztat odnotował wydanie i zostawił narzędzia obok waszego oddziału w A9.",
            "В мастерской отметили выдачу, а инструменты оставили рядом с вашим отрядом в A9.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("Your team turned down the offer.", "Euer Team hat das Angebot abgelehnt.",
            "Votre équipe a décliné l'offre.", "Wasz oddział odrzucił ofertę.", "Ваш отряд отказался от предложения.");
        break;
    default: return;
    }
    short_paragraph(message, 22, 65, 451, 61, ink);
    if (reply) {
        box(22, 122, 336, 56, color(148, 88, 88), color(253, 241, 220));
        short_paragraph(reply, 31, 129, 318, 42, ink);
    }
    if (accept) {
        button(accept, 22, reply ? 184 : 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.day) {
        CHAR16 date[104];
        if (event.status == FIELD_WEB_SIDE_OMERTA_APOLOGY) {
            swprintf(date, FW_TEXT("Day %d, %02d:00 to %02d:00", "Tag %d, %02d:00 bis %02d:00",
                                  "Jour %d, de %02d:00 à %02d:00", "Dzień %d, od %02d:00 do %02d:00",
                                  "День %d, с %02d:00 до %02d:00"),
                     event.day, FIELD_WEB_OMERTA_OPEN_HOUR, FIELD_WEB_OMERTA_CLOSE_HOUR);
        } else {
            swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d",
                                  "Disponible dès le jour %d", "Do odbioru od dnia %d", "Выдача с дня %d"),
                     event.day);
        }
        line(date, 22, 150, 320, FONT12ARIAL, ink);
        if (!supply_recipient(supply)) {
            button(FW_TEXT("Show A9 on the map", "A9 auf der Karte zeigen", "Voir A9 sur la carte",
                           "Pokaż A9 na mapie", "Показать A9 на карте"),
                   22, 184, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            button(FW_TEXT("Collect the workshop tools", "Werkzeug abholen", "Retirer les outils",
                           "Odbierz narzędzia", "Забрать инструменты"),
                   22, 184, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (accept || event.day || event.status == FIELD_WEB_SIDE_TRADE_OFFER) supply_decline_button();
}

const auto *drassen_delivery_title = FW_TEXT("Drassen aid pickup", "Sanitätsnachschub Drassen", "Secours à Drassen",
                                             "Apteczki z Drassen", "Аптечки в Драссене");

void drassen_delivery_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    supply_page_background(drassen_delivery_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("Fatima put us in touch. The airport volunteers can set aside three first aid kits. We finally found a crate marked medical that contained bandages.",
            "Fatima hat uns vermittelt. Die Helfer am Flughafen können drei Verbandskästen zurücklegen. Endlich waren in einer Kiste mit der Aufschrift Sanität auch mal Verbände.",
            "Fatima nous a mis en contact. Les bénévoles de l'aéroport peuvent réserver trois trousses. Pour une fois, la caisse marquée secours contenait bien des pansements.",
            "Fatima dała nam kontakt. Ochotnicy z lotniska mogą odłożyć trzy apteczki. Wreszcie w skrzyni z napisem Medyczne znaleźliśmy bandaże.",
            "Фатима нас познакомила. Добровольцы в аэропорту могут отложить три аптечки. Наконец-то в ящике с надписью Медицина нашлись бинты.");
        accept = FW_TEXT("Reserve three kits", "Drei Kästen reservieren", "Réserver trois trousses",
                         "Zarezerwuj trzy apteczki", "Зарезервировать три аптечки");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The courier can leave one first aid kit at the airport today, or bring two with tomorrow's run. Same stool, different manifest.",
            "Der Kurier kann heute einen Verbandskasten am Flughafen lassen oder morgen zwei mitbringen. Gleicher Hocker, anderer Lieferschein.",
            "Le coursier peut laisser une trousse à l'aéroport aujourd'hui ou en apporter deux demain. Même tabouret, autre bon de livraison.",
            "Kurier może dziś zostawić na lotnisku jedną apteczkę albo jutro przywieźć dwie. Ten sam stołek, inny kwit.",
            "Курьер оставит в аэропорту одну аптечку сегодня или привезёт две завтра. Табурет тот же, накладная другая.");
        accept = FW_TEXT("Two kits tomorrow", "Morgen zwei Kästen", "Deux trousses demain",
                         "Dwie apteczki jutro", "Две аптечки завтра");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The courier won't leave supplies unattended. One first aid kit is available tomorrow from nine to four. The chair stays until four. So does the courier.",
            "Der Kurier lässt keine Vorräte unbeaufsichtigt. Morgen gibt es von neun bis vier einen Verbandskasten. Der Klappstuhl bleibt bis vier stehen. Der Kurier auch.",
            "Le coursier ne laisse plus de matériel sans surveillance. Une trousse demain, de neuf à seize heures. La chaise reste jusqu'à seize heures. Lui aussi.",
            "Kurier nie zostawi zapasów bez nadzoru. Jedna apteczka jutro od dziewiątej do szesnastej. Krzesło zostaje do szesnastej. Kurier też.",
            "Курьер не оставит припасы без присмотра. Завтра с девяти до четырёх можно забрать одну аптечку. Стул будет до четырёх. Курьер тоже.");
        accept = FW_TEXT("Book the pickup", "Abholung zusagen", "Confirmer le retrait",
                         "Potwierdź odbiór", "Подтвердить выдачу");
        break;
    case FIELD_WEB_SIDE_DRASSEN_RESERVED:
    case FIELD_WEB_SIDE_DRASSEN_EARLY:
    case FIELD_WEB_SIDE_DRASSEN_FULL:
    case FIELD_WEB_SIDE_DRASSEN_WINDOW:
        message = FW_TEXT("The airport volunteers have your booking at B13. They will bring the supplies to your team there.",
            "Die Helfer am Flughafen haben eure Zusage für B13 eingetragen. Sie bringen die Vorräte dort zu eurem Trupp.",
            "Les bénévoles de l'aéroport ont noté votre réservation en B13. Ils apporteront les trousses à votre équipe sur place.",
            "Ochotnicy z lotniska zapisali rezerwację w B13. Przyniosą zapasy waszemu oddziałowi na miejscu.",
            "Добровольцы в аэропорту записали вашу заявку в B13. Они принесут припасы вашему отряду на месте.");
        break;
    case FIELD_WEB_SIDE_DRASSEN_MISSED:
        message = FW_TEXT("Pickup closed at four. The volunteers put the kit back in stock.",
            "Um vier war Schluss. Die Helfer haben den Verbandskasten wieder eingelagert.",
            "Le retrait a fermé à seize heures. Les bénévoles ont remis la trousse en réserve.",
            "Odbiór zamknięto o szesnastej. Ochotnicy odłożyli apteczkę do magazynu.",
            "Выдача закрылась в четыре. Добровольцы вернули аптечку на склад.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The courier logged the delivery and left the supplies beside your team.",
            "Der Kurier hat die Lieferung eingetragen und die Vorräte bei eurem Trupp abgelegt.",
            "Le coursier a noté la remise et laissé les trousses auprès de votre équipe.",
            "Kurier wpisał dostawę i zostawił zapasy przy waszym oddziale.",
            "Курьер отметил выдачу и оставил припасы рядом с вашим отрядом.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The volunteers released the reservation.",
            "Die Helfer haben die Reservierung aufgehoben.", "Les bénévoles ont annulé la réservation.",
            "Ochotnicy zwolnili rezerwację.", "Добровольцы отменили бронь.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (accept && supply_secure(supply)) {
        button(accept, 22, 150, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("One kit today", "Heute ein Kasten", "Une trousse aujourd'hui",
                           "Jedna apteczka dziś", "Одна аптечка сегодня"),
                   22, 187, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
    } else if (accept) {
        short_paragraph(FW_TEXT("Bookings resume when B13 is secure.", "Buchungen sind wieder möglich, sobald B13 sicher ist.",
            "Les réservations reprendront quand B13 sera sécurisé.", "Rezerwacje wrócą po zabezpieczeniu B13.",
            "Запись возобновится, когда B13 будет безопасен."), 22, 150, 451, 40, ink);
    } else if (event.day) {
        CHAR16 date[104];
        if (event.status == FIELD_WEB_SIDE_DRASSEN_WINDOW) {
            swprintf(date, FW_TEXT("Day %d, %02d:00 to %02d:00", "Tag %d, %02d:00 bis %02d:00",
                                  "Jour %d, de %02d:00 à %02d:00", "Dzień %d, od %02d:00 do %02d:00",
                                  "День %d, с %02d:00 до %02d:00"),
                     event.day, FIELD_WEB_DRASSEN_OPEN_HOUR, FIELD_WEB_DRASSEN_CLOSE_HOUR);
        } else {
            swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d",
                                  "Disponible dès le jour %d", "Do odbioru od dnia %d", "Выдача с дня %d"),
                     event.day);
        }
        line(date, 22, 150, 320, FONT12ARIAL, ink);
        if (!supply_recipient(supply)) {
            button(FW_TEXT("Show B13 on the map", "B13 auf der Karte zeigen", "Voir B13 sur la carte",
                           "Pokaż B13 na mapie", "Показать B13 на карте"),
                   22, 184, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            button(FW_TEXT("Collect the first aid kits", "Verbandskästen abholen", "Retirer les trousses",
                           "Odbierz apteczki", "Забрать аптечки"),
                   22, 184, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (accept || event.day) supply_decline_button();
}

constexpr auto *biohazard_clinic_title = FW_TEXT("Field clinic", "Sanitätsstelle", "Poste de secours",
                                               "Punkt medyczny", "Медпункт");

void biohazard_clinic_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    supply_page_background(biohazard_clinic_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We've read the casualty report. There is a first aid kit and a medical bag for your team. The bag has a handle. This is our luxury model.",
            "Wir haben den Bericht über die Verwundeten gelesen. Ein Verbandskasten und ein Arztkoffer sind für euch vorgesehen. Der Koffer hat einen Griff. Das ist unser Luxusmodell.",
            "On a lu le bilan des blessés. Une trousse et une mallette médicale vous attendent. La mallette a une poignée. C'est notre modèle de luxe.",
            "Przeczytaliśmy raport o rannych. Mamy dla was apteczkę i torbę medyczną. Torba ma uchwyt. To nasz model luksusowy.",
            "Мы прочитали донесение о раненых. Для вас есть аптечка и медицинская сумка. У сумки есть ручка. Это наша модель класса люкс.");
        accept = FW_TEXT("Reserve the medical supplies", "Sanitätsvorräte reservieren", "Réserver le matériel",
                         "Zarezerwuj zapasy medyczne", "Зарезервировать припасы");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("Our runner can leave one first aid kit today. Tomorrow the clinic can spare two kits and a medical bag. How much time can you give us?",
            "Unser Bote kann heute einen Verbandskasten bringen. Morgen hat die Sanitätsstelle zwei Kästen und einen Arztkoffer übrig. Wie viel Zeit habt ihr?",
            "Notre coursier peut vous laisser une trousse aujourd'hui. Demain, le poste pourra fournir deux trousses et une mallette. Vous pouvez attendre combien de temps ?",
            "Goniec może dziś zostawić jedną apteczkę. Jutro punkt medyczny może dać dwie apteczki i torbę. Ile macie czasu?",
            "Посыльный может оставить одну аптечку сегодня. Завтра медпункт выдаст две аптечки и медицинскую сумку. Сколько времени у вас есть?");
        accept = FW_TEXT("Take the full supply tomorrow", "Morgen die volle Lieferung", "Tout prendre demain",
                         "Odbierz pełną dostawę jutro", "Забрать полный набор завтра");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The clinic sent its reserve to civilians. Your team's reputation got here first. A first aid kit for the next shift would help change their minds.",
            "Die Reserve ging an Zivilisten. Euer Ruf war schneller hier als ihr. Ein Verbandskasten für die nächste Schicht könnte die Helfer umstimmen.",
            "La réserve est partie aux civils. Votre réputation est arrivée avant vous. Une trousse pour la prochaine garde pourrait changer la donne.",
            "Rezerwa poszła do cywilów. Wasza reputacja dotarła tu przed wami. Apteczka na następną zmianę mogłaby zmienić zdanie ochotników.",
            "Резерв отдали мирным жителям. Слухи о вас прибыли раньше вас. Аптечка для следующей смены могла бы изменить мнение добровольцев.");
        accept = FW_TEXT("Offer a first aid kit", "Einen Verbandskasten anbieten", "Proposer une trousse",
                         "Zaoferuj apteczkę", "Предложить аптечку");
        break;
    case FIELD_WEB_SIDE_BIOHAZARD_AID:
        message = FW_TEXT("Bring one usable first aid kit to the clinic. The volunteers will sign for it and arrange two fresh kits for your team the next day.",
            "Bringt der Sanitätsstelle einen brauchbaren Verbandskasten. Die Helfer quittieren die Abgabe und legen für den Folgetag zwei frische Kästen zurück.",
            "Apportez une trousse utilisable au poste. Les bénévoles signeront le reçu et vous prépareront deux trousses neuves pour le lendemain.",
            "Przynieście sprawną apteczkę do punktu. Ochotnicy pokwitują odbiór i przygotują dla was dwie nowe na następny dzień.",
            "Принесите в медпункт пригодную аптечку. Добровольцы примут её под расписку и отложат для вас две новые на следующий день.");
        break;
    case FIELD_WEB_SIDE_BIOHAZARD_REOPENED:
        message = FW_TEXT("The volunteers logged your contribution. They have put two fresh kits aside for your pickup.",
            "Die Helfer haben eure Abgabe eingetragen. Zwei frische Kästen sind für euch reserviert.",
            "Les bénévoles ont enregistré votre don. Deux trousses neuves sont mises de côté pour vous.",
            "Ochotnicy zapisali waszą darowiznę. Odłożyli dla was dwie nowe apteczki.",
            "Добровольцы записали ваш взнос и отложили для вас две новые аптечки.");
        break;
    case FIELD_WEB_SIDE_BIOHAZARD_RESERVED:
    case FIELD_WEB_SIDE_BIOHAZARD_EARLY:
    case FIELD_WEB_SIDE_BIOHAZARD_FULL:
        message = FW_TEXT("The clinic logged your request. The volunteers will hand the supplies to your team at the agreed sector.",
            "Die Sanitätsstelle hat eure Anfrage eingetragen. Die Helfer übergeben die Vorräte im vereinbarten Sektor.",
            "Le poste a noté votre demande. Les bénévoles remettront le matériel à votre équipe dans le secteur convenu.",
            "Punkt medyczny zapisał prośbę. Ochotnicy przekażą zapasy w umówionym sektorze.",
            "В медпункте записали вашу заявку. Добровольцы передадут припасы вашему отряду в оговорённом секторе.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The volunteers signed off the delivery. The supplies are beside your team.",
            "Die Helfer haben die Ausgabe quittiert. Die Vorräte liegen bei eurem Team.",
            "Les bénévoles ont signé le bon. Le matériel est à côté de votre équipe.",
            "Ochotnicy podpisali wydanie. Zapasy są obok waszego oddziału.",
            "Добровольцы отметили выдачу. Припасы лежат рядом с вашим отрядом.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The clinic closed the request at your team's instruction.",
            "Die Sanitätsstelle hat die Anfrage auf euren Wunsch geschlossen.",
            "Le poste a clos la demande à votre demande.", "Punkt medyczny zamknął sprawę na waszą prośbę.",
            "В медпункте закрыли заявку по вашей просьбе.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    const bool active = accept || event.day;
    const bool secure = active && supply_secure(supply);
    if (active) {
        CHAR16 sector[80];
        swprintf(sector, FW_TEXT("Handover sector %c%u", "Übergabesektor %c%u", "Secteur de remise %c%u",
                               "Sektor odbioru %c%u", "Сектор выдачи %c%u"),
                 u'A' + supply.y - 1, static_cast<unsigned>(supply.x));
        line(sector, 22, 142, 430, FONT12ARIAL, ink);
    }
    if (accept && secure) {
        button(accept, 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("One first aid kit today", "Heute einen Verbandskasten", "Une trousse aujourd'hui",
                           "Jedna apteczka dziś", "Одна аптечка сегодня"),
                   22, 202, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
    } else if (active && !secure) {
        short_paragraph(FW_TEXT("The clinic will resume when the sector is secure.", "Die Ausgabe geht weiter, sobald der Sektor wieder sicher ist.",
            "Le poste reprendra les remises quand le secteur sera sûr.", "Wydawanie wróci po zabezpieczeniu sektora.",
            "Медпункт возобновит выдачу, когда сектор будет безопасен."), 22, 165, 451, 40, ink);
    } else if (event.day) {
        const bool donation = event.status == FIELD_WEB_SIDE_BIOHAZARD_AID;
        if (!donation) {
            CHAR16 date[80];
            swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d",
                                  "Disponible dès le jour %d", "Do odbioru od dnia %d", "Выдача с дня %d"), event.day);
            line(date, 22, 162, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(supply)) {
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                           "Pokaż sektor na mapie", "Показать сектор на карте"),
                   22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (donation && !campaign_supply_payment(supply, event.status).object) {
            short_paragraph(FW_TEXT("Your team needs a usable first aid kit to give.", "Euer Team braucht einen brauchbaren Verbandskasten zum Abgeben.",
                "Votre équipe doit avoir une trousse utilisable à remettre.", "Oddział musi mieć sprawną apteczkę do przekazania.",
                "У отряда должна быть пригодная аптечка для передачи."), 22, 189, 451, 40, ink);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const auto *label = donation ?
                FW_TEXT("Hand over one first aid kit", "Einen Verbandskasten abgeben", "Remettre une trousse",
                        "Przekaż jedną apteczkę", "Передать одну аптечку") :
                FW_TEXT("Collect the supplies", "Vorräte abholen", "Retirer le matériel",
                        "Odbierz zapasy", "Забрать припасы");
            button(label, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (active) supply_decline_button();
}

constexpr auto *tracona_radio_title = FW_TEXT("Tracona radio post", "Funkstelle Tracona", "Poste radio de Tracona",
                                              "Radiostacja Tracony", "Радиопост Траконы");

void tracona_radio_detail(const CampaignSupply &supply, FieldWebSideEvent event)
{
    supply_page_background(tracona_radio_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We received your first report. The morning operator can set aside two first aid kits. Eight to noon every day. At noon they take the kettle off the radio.",
            "Euer erster Bericht ist angekommen. Die Frühschicht kann zwei Verbandskästen zurücklegen. Täglich von acht bis zwölf. Um zwölf nehmen sie den Kessel vom Funkgerät.",
            "Votre premier rapport est arrivé. L'équipe du matin peut mettre deux trousses de côté. Tous les jours de huit heures à midi. À midi, on retire la bouilloire du poste.",
            "Pierwszy meldunek dotarł. Poranna zmiana może odłożyć dwie apteczki. Codziennie od ósmej do południa. W południe zdejmują czajnik z radia.",
            "Ваш первый рапорт получен. Утренняя смена отложит две аптечки. Каждый день с восьми до полудня. В полдень с рации снимают чайник.");
        accept = FW_TEXT("Book the morning check-in", "Morgentermin vereinbaren", "Réserver le créneau du matin",
                         "Zarezerwuj poranny meldunek", "Записаться на утренний сеанс");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("I have an old case with two batteries. Confirm you can hear us from the handover sector and they're yours. The case says fragile. I think it means the latch.",
            "Ich habe einen alten Koffer mit zwei Batterien. Bestätigt aus dem Übergabesektor, dass ihr uns hört, dann gehören sie euch. Auf dem Koffer steht zerbrechlich. Gemeint ist wohl der Verschluss.",
            "J'ai une vieille mallette avec deux piles. Confirmez la réception depuis le secteur de remise et elles sont à vous. Fragile, dit l'étiquette. Ça doit être le fermoir.",
            "Mam starą walizkę z dwiema bateriami. Potwierdźcie odbiór z sektora przekazania, a są wasze. Na walizce napisano kruche. Pewnie chodzi o zatrzask.",
            "У меня старый ящик с двумя батареями. Подтвердите приём из сектора выдачи, и они ваши. На ящике написано Хрупкое. Наверное, речь о защёлке.");
        accept = FW_TEXT("Arrange a radio check", "Funkprobe vereinbaren", "Organiser un essai radio",
                         "Ustal próbę łączności", "Договориться о проверке связи");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("We have your field report. The post has cancelled the advance. The operator will put the next contact in writing. We have three pencils and an excellent supply of silence.",
            "Euer Feldbericht ist da. Die Funkstelle hat den Vorschuss gestrichen. Der Funker hält den nächsten Kontakt schriftlich fest. Wir haben drei Bleistifte und reichlich Funkstille.",
            "Votre rapport est arrivé. Le poste annule l'avance. Le prochain contact se fera par écrit. Nous avons trois crayons et une bonne réserve de silence.",
            "Meldunek dotarł. Radiostacja odwołała zaliczkę. Następny kontakt będzie na piśmie. Mamy trzy ołówki i duży zapas ciszy.",
            "Рапорт получен. Радиопост отменил аванс. О следующем контакте сообщим письменно. У нас три карандаша и большой запас тишины.");
        accept = FW_TEXT("Request the written note", "Schriftliche Nachricht anfordern", "Demander la note écrite",
                         "Poproś o pisemną wiadomość", "Запросить письменную записку");
        break;
    case FIELD_WEB_SIDE_TRACONA_MORNING:
        message = FW_TEXT("The morning operator has your booking. Come by during the shift for two first aid kits.",
            "Die Frühschicht hat euren Termin eingetragen. Während der Schicht könnt ihr zwei Verbandskästen abholen.",
            "L'équipe du matin a noté votre réservation. Passez pendant son service pour les deux trousses.",
            "Poranna zmiana zapisała wasz termin. Zgłoście się po dwie apteczki w czasie dyżuru.",
            "Утренняя смена записала вашу заявку. Заберите две аптечки во время дежурства.");
        break;
    case FIELD_WEB_SIDE_TRACONA_SIGNAL:
        message = FW_TEXT("Come to the handover sector and confirm reception. The operator will send the batteries the following day.",
            "Kommt in den Übergabesektor und bestätigt den Empfang. Der Funker schickt die Batterien am Folgetag.",
            "Rejoignez le secteur de remise et accusez réception. L'opérateur enverra les piles le lendemain.",
            "Przyjdźcie do sektora przekazania i potwierdźcie odbiór. Radiowiec wyśle baterie następnego dnia.",
            "Прибудьте в сектор выдачи и подтвердите приём. Радист пришлёт батареи на следующий день.");
        break;
    case FIELD_WEB_SIDE_TRACONA_BATTERIES:
        message = FW_TEXT("The signal got through. Two batteries are on the handover list.",
            "Das Signal ist angekommen. Zwei Batterien stehen auf der Übergabeliste.",
            "Le signal est passé. Deux piles figurent sur le bon de remise.",
            "Sygnał dotarł. Dwie baterie wpisano na listę przekazania.",
            "Сигнал прошёл. В ведомости выдачи записаны две батареи.");
        break;
    case FIELD_WEB_SIDE_TRACONA_FILED:
        message = FW_TEXT("The Forum Admin forwarded the operator's written note to your mailbox.",
            "Der Forum-Admin hat die schriftliche Nachricht des Funkers an euer Postfach weitergeleitet.",
            "L'administrateur du forum a transmis la note de l'opérateur dans votre boîte.",
            "Administrator forum przekazał notatkę radiowca do waszej skrzynki.",
            "Админ форума переслал письменную записку радиста в ваш почтовый ящик.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The handover is complete. The supplies are beside your team.",
            "Die Übergabe ist abgeschlossen. Die Vorräte liegen bei eurem Team.",
            "La remise est terminée. Le matériel est à côté de votre équipe.",
            "Przekazanie zakończone. Zapasy są obok waszego oddziału.",
            "Выдача завершена. Припасы лежат рядом с вашим отрядом.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The operator crossed out the request.", "Der Funker hat die Anfrage gestrichen.",
            "L'opérateur a rayé la demande.", "Radiowiec skreślił zgłoszenie.", "Радист вычеркнул заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    const bool active = accept || event.day;
    const bool can_book = event.status == FIELD_WEB_SIDE_WITHHELD || (active && supply_secure(supply));
    if (active) {
        CHAR16 sector[80];
        swprintf(sector, FW_TEXT("Check-in sector %c%u", "Meldesektor %c%u", "Secteur de contact %c%u",
                               "Sektor meldunku %c%u", "Сектор связи %c%u"),
                 u'A' + supply.y - 1, static_cast<unsigned>(supply.x));
        line(sector, 22, 142, 430, FONT12ARIAL, ink);
    }
    if (accept && can_book) {
        button(accept, 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (active && !can_book) {
        short_paragraph(FW_TEXT("The operator will wait until the sector is secure.", "Der Funker wartet, bis der Sektor wieder sicher ist.",
            "L'opérateur attendra que le secteur soit sécurisé.", "Radiowiec poczeka na zabezpieczenie sektora.",
            "Радист подождёт, пока сектор снова будет безопасен."), 22, 165, 451, 40, ink);
    } else if (event.day) {
        if (event.status != FIELD_WEB_SIDE_TRACONA_SIGNAL) {
            CHAR16 date[104];
            if (event.status == FIELD_WEB_SIDE_TRACONA_MORNING) {
                swprintf(date, FW_TEXT("From Day %d, daily %02d:00 to %02d:00", "Ab Tag %d täglich %02d:00 bis %02d:00",
                                      "Dès le jour %d, chaque jour de %02d:00 à %02d:00",
                                      "Od dnia %d codziennie od %02d:00 do %02d:00",
                                      "С дня %d, ежедневно с %02d:00 до %02d:00"),
                         event.day, FIELD_WEB_TRACONA_OPEN_HOUR, FIELD_WEB_TRACONA_CLOSE_HOUR);
            } else {
                swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d",
                                      "Disponible dès le jour %d", "Do odbioru od dnia %d", "Выдача с дня %d"), event.day);
            }
            line(date, 22, 162, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(supply)) {
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                           "Pokaż sektor na mapie", "Показать сектор на карте"),
                   22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const auto *label = event.status == FIELD_WEB_SIDE_TRACONA_SIGNAL ?
                FW_TEXT("Confirm reception", "Empfang bestätigen", "Confirmer la réception",
                        "Potwierdź odbiór sygnału", "Подтвердить приём") :
                FW_TEXT("Collect the supplies", "Vorräte abholen", "Retirer le matériel",
                        "Odbierz zapasy", "Забрать припасы");
            button(label, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (active) supply_decline_button();
}

constexpr auto *expanded_supply_title = FW_TEXT("Tracona supply detail", "Versorgungstrupp Tracona", "Équipe de ravitaillement",
                                                "Ekipa zaopatrzenia", "Группа снабжения");

void expanded_supply_detail(const CampaignSupply &location, FieldWebSideEvent event)
{
    supply_page_background(expanded_supply_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("You've cleared a stage and scouted the next one. Two first aid kits will be at the staging sector tomorrow. We'll put them with the crate that actually says first aid.",
            "Ihr habt eine Etappe gesichert und die nächste erkundet. Morgen liegen im Ausgangssektor zwei Verbandskästen bereit. Wir stellen sie zu der Kiste, auf der tatsächlich Sanität steht.",
            "Vous avez sécurisé une étape et reconnu la suivante. Demain, deux trousses seront à la base, près de la caisse qui porte vraiment la mention Secours.",
            "Zabezpieczyliście etap i rozpoznaliście następny. Jutro w punkcie wyjścia będą dwie apteczki, obok skrzyni z prawdziwym napisem Pierwsza pomoc.",
            "Вы закрепились на одном участке и разведали следующий. Завтра на исходном рубеже будут две аптечки. Положим их у ящика, где и правда написано Аптечки.");
        accept = FW_TEXT("Reserve the two kits", "Zwei Kästen reservieren", "Réserver les deux trousses",
                         "Zarezerwuj dwie apteczki", "Зарезервировать две аптечки");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The driver can leave one first aid kit here today, or three at the next sector tomorrow. He insists both were on the schedule. His schedule is a glove.",
            "Der Fahrer kann hier heute einen Verbandskasten abgeben oder morgen im nächsten Sektor drei. Beides steht laut ihm im Fahrplan. Sein Fahrplan ist ein Handschuh.",
            "Le chauffeur peut laisser une trousse ici aujourd'hui ou trois au secteur suivant demain. Selon lui, tout est prévu. Son planning tient sur un gant.",
            "Kierowca może zostawić tu dziś jedną apteczkę albo jutro oddać trzy w następnym sektorze. Twierdzi, że tak jest w rozkładzie. Rozkład zapisał na rękawiczce.",
            "Водитель оставит одну аптечку здесь сегодня или три на следующем участке завтра. Говорит, всё по расписанию. Расписание у него на перчатке.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The small shipment went to the civilians. If you want the crew to work with you again, help them carry a first aid kit from the staging sector to the next post.",
            "Die kleine Lieferung ging an die Zivilisten. Wenn der Versorgungstrupp wieder mit euch arbeiten soll, bringt einen Verbandskasten vom Ausgangssektor zum nächsten Stützpunkt.",
            "Le petit lot est parti aux civils. Pour renouer avec l'équipe, transportez une trousse de la base au poste suivant.",
            "Mała dostawa poszła do cywilów. Jeśli chcecie odzyskać zaufanie ekipy, przewieźcie apteczkę z punktu wyjścia do następnej placówki.",
            "Малую партию отдали мирным жителям. Хотите вернуть доверие группы, доставьте аптечку с исходной позиции на следующий пост.");
        accept = FW_TEXT("Volunteer for the next transport", "Den nächsten Transport übernehmen", "Assurer le prochain transport",
                         "Zgłoś się do następnego transportu", "Взяться за следующую доставку");
        break;
    case FIELD_WEB_SIDE_EXPANDED_DEPARTURE:
        message = FW_TEXT("Check in at the staging sector with a usable first aid kit. The crew will then expect delivery at the next post from tomorrow.",
            "Meldet euch mit einem brauchbaren Verbandskasten im Ausgangssektor. Ab morgen erwartet der Trupp die Lieferung am nächsten Stützpunkt.",
            "Présentez une trousse utilisable à la base. L'équipe attendra ensuite sa livraison au poste suivant dès demain.",
            "Zgłoście się z użyteczną apteczką w punkcie wyjścia. Od jutra ekipa będzie na nią czekać w następnej placówce.",
            "Отметьтесь на исходной позиции с годной аптечкой. Со следующего дня её будут ждать на следующем посту.");
        break;
    case FIELD_WEB_SIDE_EXPANDED_ARRIVAL:
        message = FW_TEXT("The next post has your dispatch note. Give the crew one usable first aid kit from your inventory.",
            "Am nächsten Stützpunkt liegt euer Transportschein. Übergebt dem Trupp einen brauchbaren Verbandskasten aus eurem Inventar.",
            "Le poste suivant a reçu votre bon. Remettez à l'équipe une trousse utilisable de votre inventaire.",
            "Następna placówka ma wasz list przewozowy. Przekażcie ekipie użyteczną apteczkę z ekwipunku.",
            "На следующем посту получили вашу накладную. Передайте группе годную аптечку из снаряжения.");
        break;
    case FIELD_WEB_SIDE_EXPANDED_RESTORED:
        message = FW_TEXT("The crew signed for your kit and reopened supply to your team. Two first aid kits are reserved for collection here.",
            "Der Trupp hat euren Kasten quittiert und nimmt die Versorgung wieder auf. Zwei Verbandskästen sind hier für euch reserviert.",
            "L'équipe a signé le reçu et reprend votre ravitaillement. Deux trousses sont réservées ici.",
            "Ekipa pokwitowała odbiór i przywróciła wam zaopatrzenie. Dwie apteczki czekają tutaj na odbiór.",
            "Группа приняла аптечку под расписку и возобновила снабжение. Здесь для вас отложены две аптечки.");
        break;
    case FIELD_WEB_SIDE_EXPANDED_MAIN:
    case FIELD_WEB_SIDE_EXPANDED_NEAR:
    case FIELD_WEB_SIDE_EXPANDED_FORWARD:
        message = FW_TEXT("The driver logged this handover. The supplies will be issued in the agreed sector.",
            "Der Fahrer hat die Übergabe eingetragen. Die Vorräte werden im vereinbarten Sektor ausgegeben.",
            "Le chauffeur a noté la remise. Le matériel sera distribué dans le secteur convenu.",
            "Kierowca zapisał wydanie. Zapasy odbierzecie w umówionym sektorze.",
            "Водитель записал передачу. Припасы выдадут в согласованном секторе.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The crew signed off. The supplies are beside your team.", "Der Trupp hat die Ausgabe quittiert. Die Vorräte liegen bei euch.",
            "L'équipe a signé la remise. Le matériel est à côté de vous.", "Ekipa potwierdziła wydanie. Zapasy leżą obok was.",
            "Выдачу подтвердили. Припасы лежат рядом с вашим отрядом.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The driver closed the request.", "Der Fahrer hat die Anfrage geschlossen.", "Le chauffeur a classé la demande.",
            "Kierowca zamknął zgłoszenie.", "Водитель закрыл заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    const bool choice = event.status <= FIELD_WEB_SIDE_WITHHELD;
    const bool departure = event.status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE;
    const bool arrival = event.status == FIELD_WEB_SIDE_EXPANDED_ARRIVAL;
    const bool pair = field_web_expanded_route_pending(event.status);
    const bool active = pair || event.day;
    const auto forward = supply_location(location, event.alternate_sector);
    const bool secure = active && supply_secure(location);
    const bool forward_secure = pair && supply_secure(forward);
    if (active) {
        CHAR16 sector[104];
        if (pair)
            swprintf(sector, FW_TEXT("Staging %c%u   Forward post %c%u", "Ausgang %c%u   Vorposten %c%u",
                "Base %c%u   Poste avancé %c%u", "Punkt wyjścia %c%u   Placówka %c%u", "Исходная %c%u   Пост %c%u"),
                u'A' + location.y - 1, static_cast<unsigned>(location.x), u'A' + forward.y - 1, static_cast<unsigned>(forward.x));
        else
            swprintf(sector, FW_TEXT("Handover sector %c%u", "Übergabesektor %c%u", "Secteur de remise %c%u",
                "Sektor przekazania %c%u", "Сектор выдачи %c%u"), u'A' + location.y - 1, static_cast<unsigned>(location.x));
        line(sector, 22, 142, 430, FONT12ARIAL, ink);
    }

    if (choice) {
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
            if (secure)
                button(FW_TEXT("One kit at staging today", "Heute ein Kasten im Ausgangssektor", "Une trousse à la base aujourd'hui",
                    "Jedna apteczka w punkcie wyjścia dziś", "Одна аптечка на исходной сегодня"),
                    22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
            if (forward_secure)
                button(FW_TEXT("Three kits at the forward post tomorrow", "Morgen drei Kästen am Vorposten", "Trois trousses au poste avancé demain",
                    "Trzy apteczki w placówce jutro", "Три аптечки на посту завтра"),
                    22, 202, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        } else if (secure && (event.status != FIELD_WEB_SIDE_WITHHELD || forward_secure)) {
            button(accept, 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        }
    } else if (active && secure && (!departure || forward_secure)) {
        if (event.day) {
            CHAR16 date[80];
            swprintf(date, FW_TEXT("Handover from Day %d", "Übergabe ab Tag %d", "Remise à partir du jour %d",
                                  "Przekazanie od dnia %d", "Выдача с дня %d"), event.day);
            line(date, 22, 161, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(location)) {
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                           "Pokaż sektor na mapie", "Показать сектор на карте"),
                   22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            if ((departure || arrival) && !campaign_supply_payment(location, event.status).object) {
                short_paragraph(FW_TEXT("Your team needs a usable kit in this sector.",
                    "Euer Team braucht in diesem Sektor einen brauchbaren Verbandskasten.", "Il faut une trousse utilisable dans ce secteur.",
                    "Oddział potrzebuje tutaj użytecznej apteczki.", "Отряду нужна годная аптечка в этом секторе."),
                    22, 189, 451, 40, ink);
            } else {
                const auto *label = departure ?
                    FW_TEXT("Check in with the kit", "Mit dem Verbandskasten melden", "Présenter la trousse",
                            "Zgłoś się z apteczką", "Отметиться с аптечкой") : arrival ?
                    FW_TEXT("Deliver the kit", "Verbandskasten übergeben", "Remettre la trousse", "Przekaż apteczkę", "Передать аптечку") :
                    FW_TEXT("Collect the supplies", "Vorräte abholen", "Retirer le matériel", "Odbierz zapasy", "Забрать припасы");
                button(label, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
            }
        }
    }
    if (active && (!secure || (pair && !forward_secure))) {
        line(FW_TEXT("Handover paused in the unsafe sector.", "Übergabe im unsicheren Sektor pausiert.",
            "Remise suspendue dans le secteur dangereux.", "Przekazanie w niebezpiecznym sektorze wstrzymane.",
            "Выдача в опасном секторе приостановлена."), 22, 237, 430, FONT12ARIAL, ink);
    }
    if (active) supply_decline_button();
}

constexpr auto *b2b_contract_title = FW_TEXT("Return freight", "Frachtauftrag", "Course de fret",
                                            "Zlecenie przewozu", "Заказ на доставку");

void b2b_contract_detail(const CampaignSupply &location, FieldWebSideEvent event)
{
    supply_page_background(b2b_contract_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    const CHAR16 *handover = nullptr;
    CHAR16 paid_offer[512];
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        swprintf(paid_offer, FW_TEXT(
            "I heard you finished the job. I've got $%d for a usable canteen at the next post. Check in here first. Last batch arrived as a box of caps.",
            "Wie ich höre, habt ihr den Auftrag erledigt. Am nächsten Posten zahle ich $%d für eine brauchbare Feldflasche. Meldet euch zuerst hier. Die letzte Lieferung bestand nur aus Verschlüssen.",
            "On m'a dit que vous aviez bouclé la mission. Je paie $%d pour une gourde en état au prochain poste. Passez d'abord ici. La dernière caisse ne contenait que des bouchons.",
            "Słyszałem, że robota skończona. Dam $%d za sprawną manierkę w następnej placówce. Najpierw zgłoście się tutaj. W ostatniej dostawie były same korki.",
            "Слышал, вы закончили дело. Плачу $%d за годную флягу на следующем посту. Сперва отметьтесь здесь. В прошлый раз привезли ящик пробок."),
            FIELD_WEB_B2B_DELIVERY_PAY);
        message = paid_offer;
        accept = FW_TEXT("Take the freight job", "Frachtauftrag annehmen", "Accepter la course", "Przyjmij zlecenie", "Взяться за доставку");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("I'll trade cash or a toolbox for one usable canteen. I'd offer you a map, but the driver used it to line his boots.",
            "Für eine brauchbare Feldflasche gibt's Bargeld oder Werkzeug. Eine Karte hätte ich auch gehabt, aber der Fahrer hat damit seine Stiefel ausgelegt.",
            "Une gourde en état contre du liquide ou une caisse à outils. J'avais aussi une carte, mais le chauffeur en a tapissé ses bottes.",
            "Za sprawną manierkę dam gotówkę albo skrzynkę narzędziową. Miałem też mapę, ale kierowca wyłożył nią buty.",
            "За годную флягу дам деньги или набор инструментов. Была ещё карта, но водитель подложил её в сапоги.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("Send a copy of the last job's completion record. I learned to ask after someone billed me for a bridge I'd just watched go downstream.",
            "Schickt mir eine Kopie vom letzten Abschlussbericht. Seit mir jemand eine Brücke berechnet hat, die ich flussabwärts treiben sah, frage ich lieber nach.",
            "Envoyez une copie du rapport de fin de mission. Je demande depuis qu'on m'a facturé un pont que je venais de voir partir au fil de l'eau.",
            "Podeślijcie kopię raportu z wykonania zadania. Odkąd ktoś wystawił mi rachunek za most, który widziałem spływający rzeką, wolę sprawdzić.",
            "Пришлите копию отчёта о завершении задания. С тех пор как мне выставили счёт за мост, который на моих глазах уплыл по реке, я всё проверяю.");
        accept = FW_TEXT("Send completion record", "Abschlussbericht schicken", "Envoyer le rapport",
            "Wyślij raport z wykonania", "Отправить отчёт");
        break;
    case FIELD_WEB_SIDE_B2B_PROOF:
        message = FW_TEXT("I have your report. Once I've checked it, I'll offer cash or a toolbox for a usable canteen.",
            "Euer Bericht ist angekommen. Sobald ich ihn geprüft habe, biete ich Bargeld oder Werkzeug für eine brauchbare Feldflasche.",
            "J'ai reçu votre rapport. Une fois vérifié, je vous proposerai du liquide ou des outils contre une gourde en état.",
            "Mam wasz raport. Po sprawdzeniu wymienię gotówkę albo narzędzia na sprawną manierkę.",
            "Отчёт получил. После проверки предложу деньги или инструменты за годную флягу.");
        break;
    case FIELD_WEB_SIDE_B2B_DISPATCH:
        message = FW_TEXT("Bring a usable canteen to check in at the staging sector. The next post can sign for it from tomorrow.",
            "Meldet euch mit einer brauchbaren Feldflasche am Ausgangspunkt. Ab morgen kann der nächste Posten den Empfang quittieren.",
            "Présentez une gourde en état à la base. Le prochain poste pourra signer le reçu dès demain.",
            "Zgłoście się ze sprawną manierką w punkcie wyjścia. Od jutra następna placówka może podpisać odbiór.",
            "Отметьтесь на исходной позиции с годной флягой. С завтрашнего дня на следующем посту смогут расписаться за неё.");
        handover = FW_TEXT("Check in with the canteen", "Mit Feldflasche melden", "Présenter la gourde",
            "Zgłoś się z manierką", "Отметиться с флягой");
        break;
    case FIELD_WEB_SIDE_B2B_DELIVERY:
        message = FW_TEXT("Your receipt is at the forward post. Hand over the canteen and I'll pay into the team account.",
            "Euer Beleg liegt am Vorposten. Gebt die Feldflasche ab, dann überweise ich aufs Mannschaftskonto.",
            "Votre reçu est au poste avancé. Remettez la gourde et je verse la somme sur le compte de l'équipe.",
            "Pokwitowanie czeka w następnej placówce. Oddajcie manierkę, a wpłacę pieniądze na konto drużyny.",
            "Квитанция на передовом посту. Отдайте флягу, и я переведу деньги на счёт отряда.");
        handover = FW_TEXT("Deliver the canteen", "Feldflasche abgeben", "Remettre la gourde", "Oddaj manierkę", "Передать флягу");
        break;
    case FIELD_WEB_SIDE_B2B_TOOLS:
    case FIELD_WEB_SIDE_B2B_CASH:
        message = FW_TEXT("Bring a usable canteen to the agreed sector for the exchange.",
            "Bringt für den Tausch eine brauchbare Feldflasche in den vereinbarten Sektor.",
            "Apportez une gourde en état dans le secteur convenu pour l'échange.",
            "Przynieście sprawną manierkę do ustalonego sektora na wymianę.",
            "Принесите годную флягу в оговорённый сектор для обмена.");
        handover = FW_TEXT("Make the exchange", "Tausch durchführen", "Faire l'échange", "Dokonaj wymiany", "Обменять флягу");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("I have the receipt. We're square.", "Ich habe die Quittung. Wir sind quitt.",
            "J'ai le reçu. On est quittes.", "Mam pokwitowanie. Jesteśmy kwita.", "Квитанция у меня. Мы в расчёте.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("I closed the offer.", "Ich habe das Angebot geschlossen.", "J'ai retiré l'offre.",
            "Oferta zamknięta.", "Предложение закрыто.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (!accept && !handover && !event.day && event.status != FIELD_WEB_SIDE_TRADE_OFFER) return;
    const auto now = GetWorldDay();
    const bool pair = field_web_side_pair(event.id, event.status);
    const auto forward = supply_location(location, event.alternate_sector);
    CHAR16 sector[104];
    if (pair)
        swprintf(sector, FW_TEXT("Staging %c%u   Forward post %c%u", "Ausgang %c%u   Vorposten %c%u",
            "Base %c%u   Poste avancé %c%u", "Punkt wyjścia %c%u   Placówka %c%u", "Исходная %c%u   Пост %c%u"),
            u'A' + location.y - 1, static_cast<unsigned>(location.x), u'A' + forward.y - 1, static_cast<unsigned>(forward.x));
    else
        swprintf(sector, FW_TEXT("Handover sector %c%u", "Übergabesektor %c%u", "Secteur de remise %c%u",
            "Sektor przekazania %c%u", "Сектор выдачи %c%u"), u'A' + location.y - 1, static_cast<unsigned>(location.x));
    line(sector, 22, 142, 430, FONT12ARIAL, ink);

    if (!supply_secure(location) || (pair && !supply_secure(forward))) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 237, 430, FONT12ARIAL, ink);
    } else if (event.day > now) {
        CHAR16 date[80];
        swprintf(date, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
            "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
        line(date, 22, 161, 430, FONT12ARIAL, ink);
    } else if (accept) {
        button(accept, 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.status == FIELD_WEB_SIDE_TRADE_OFFER || event.status == FIELD_WEB_SIDE_B2B_PROOF) {
        CHAR16 cash[80];
        swprintf(cash, FW_TEXT("Trade for $%d", "Gegen $%d tauschen", "Échanger contre $%d",
            "Wymień za $%d", "Обменять на $%d"), FIELD_WEB_B2B_SWAP_PAY);
        button(FW_TEXT("Trade for a toolbox", "Gegen Werkzeug tauschen", "Échanger contre des outils",
            "Wymień na narzędzia", "Обменять на инструменты"), 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        button(cash, 22, 202, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
    } else if (handover) {
        if (!supply_recipient(location))
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        else if (!campaign_supply_payment(location, event.status).object)
            short_paragraph(FW_TEXT("Your team needs a usable canteen in this sector.",
                "Euer Team braucht in diesem Sektor eine brauchbare Feldflasche.", "Il faut une gourde en état dans ce secteur.",
                "Oddział potrzebuje tutaj sprawnej manierki.", "Отряду нужна годная фляга в этом секторе."),
                22, 189, 451, 40, ink);
        else if (field_web_side_available(event, now, GetWorldHour()))
            button(handover, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
    }
    supply_decline_button();
}

constexpr auto *shady_supply_title = FW_TEXT("Locksmiths' parcel", "Paket der Schlosser", "Colis des serruriers",
                                            "Paczka ślusarzy", "Посылка слесарей");

void shady_supply_detail(const CampaignSupply &location, FieldWebSideEvent event)
{
    supply_page_background(shady_supply_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The locksmiths say you know the job. Two first aid kits will be ready in this sector from tomorrow. No fee. The parcel is marked SPARE SOCKS. Please leave it that way.",
            "Die Schlosser sagen, ihr kennt den Auftrag. Zwei Verbandskästen liegen ab morgen hier bereit. Kostenlos. Auf dem Paket steht ERSATZSOCKEN. Lasst den Zettel bitte dran.",
            "Les serruriers disent que vous connaissez le boulot. Deux trousses seront disponibles ici dès demain. C'est offert. Sur le colis, il est écrit CHAUSSETTES. Laissez l'étiquette.",
            "Ślusarze mówią, że znacie robotę. Od jutra będą tu dwie apteczki. Za darmo. Na paczce jest napis ZAPASOWE SKARPETY. Proszę go zostawić.",
            "Слесари говорят, вы в курсе дела. С завтрашнего дня здесь будут две аптечки. Бесплатно. На свёртке написано ЗАПАСНЫЕ НОСКИ. Не снимайте бирку.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("I can leave one kit here now or hold three for tomorrow from 08:00 until noon. At noon the driver leaves, even when he has to push.",
            "Ich kann jetzt einen Kasten hierlassen oder morgen von 08:00 bis vor 12:00 Uhr drei bereithalten. Um zwölf fährt der Fahrer los, auch wenn er schieben muss.",
            "Je peux laisser une trousse ici maintenant ou en garder trois demain, de 8 h à midi. À midi le chauffeur part, même s'il doit pousser.",
            "Mogę zostawić tu teraz jedną apteczkę albo odłożyć trzy na jutro od ósmej do południa. W południe kierowca rusza, choćby miał pchać.",
            "Могу оставить здесь одну аптечку сейчас или придержать три на завтра с восьми до полудня. В полдень водитель отправится, даже если придётся толкать машину.");
        break;
    case FIELD_WEB_SIDE_SHADY_STANDARD:
    case FIELD_WEB_SIDE_SHADY_WINDOW:
    case FIELD_WEB_SIDE_SHADY_SMALL:
        message = FW_TEXT("The parcel is logged under Socks. Pick it up in person in the agreed sector.",
            "Das Paket steht unter Socken in der Liste. Holt es persönlich im vereinbarten Sektor ab.",
            "Le colis figure sous Chaussettes. Venez le retirer en personne dans le secteur convenu.",
            "Paczka figuruje jako Skarpety. Odbierzcie ją osobiście w umówionym sektorze.",
            "Свёрток записали как Носки. Заберите его лично в оговорённом секторе.");
        break;
    case FIELD_WEB_SIDE_SHADY_WITHDRAWN:
        message = FW_TEXT("The extra deal is off. The forum admin forwarded the go-between's note to your inbox.",
            "Die zusätzliche Übergabe ist abgesagt. Der Forum-Admin hat euch die Nachricht des Vermittlers weitergeleitet.",
            "La remise supplémentaire est annulée. L'administrateur du forum vous a transmis le mot de l'intermédiaire.",
            "Dodatkowa dostawa odwołana. Administrator forum przesłał wam wiadomość od pośrednika.",
            "Дополнительную передачу отменили. Администратор форума переслал вам записку посредника.");
        break;
    case FIELD_WEB_SIDE_SHADY_MISSED:
        message = FW_TEXT("The driver left with the parcel at noon. He left an apology with the empty parking spot.",
            "Der Fahrer ist um zwölf mit dem Paket los. Die Entschuldigung hat er auf dem leeren Parkplatz hinterlassen.",
            "Le chauffeur est parti à midi avec le colis. Il a laissé ses excuses sur la place de parking vide.",
            "Kierowca odjechał w południe z paczką. Przeprosiny zostawił na pustym miejscu parkingowym.",
            "В полдень водитель уехал со свёртком. Извинения оставил на пустом парковочном месте.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("You have the parcel. The rest of the docket is between you and the locksmiths.",
            "Ihr habt das Paket. Den Rest klärt ihr mit den Schlossern.", "Vous avez le colis. Pour le reste, voyez les serruriers.",
            "Macie paczkę. Resztę ustalcie ze ślusarzami.", "Свёрток у вас. Остальное обсудите со слесарями.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The go-between filed the refusal.", "Der Vermittler hat die Absage vermerkt.",
            "L'intermédiaire a classé le refus.", "Pośrednik odnotował odmowę.", "Посредник записал отказ.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    const bool offer = event.status == FIELD_WEB_SIDE_REBUILD_OFFER || event.status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (!offer && !event.day) return;
    CHAR16 summary[104];
    swprintf(summary, FW_TEXT("Handover sector %c%u", "Übergabesektor %c%u", "Secteur de remise %c%u",
        "Sektor przekazania %c%u", "Сектор выдачи %c%u"), u'A' + location.y - 1, static_cast<unsigned>(location.x));
    line(summary, 22, 142, 430, FONT12ARIAL, ink);

    if (!supply_secure(location)) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 237, 430, FONT12ARIAL, ink);
    } else if (offer) {
        if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER)
            button(FW_TEXT("Reserve the two kits", "Zwei Kästen reservieren", "Réserver les deux trousses",
                "Zarezerwuj dwie apteczki", "Зарезервировать две аптечки"), 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        else {
            button(FW_TEXT("Three kits tomorrow morning", "Drei Kästen morgen früh", "Trois trousses demain matin",
                "Trzy apteczki jutro rano", "Три аптечки завтра утром"), 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
            button(FW_TEXT("One kit available now", "Ein Kasten ab sofort", "Une trousse dès maintenant",
                "Jedna apteczka od zaraz", "Одна аптечка уже сейчас"), 22, 202, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        }
    } else {
        if (event.status == FIELD_WEB_SIDE_SHADY_WINDOW)
            swprintf(summary, FW_TEXT("Day %d, 08:00 until noon", "Tag %d, 08:00 bis vor 12:00 Uhr",
                "Jour %d, de 8 h à midi", "Dzień %d, od 8:00 do południa", "День %d, с 08:00 до полудня"), event.day);
        else
            swprintf(summary, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
        line(summary, 22, 161, 430, FONT12ARIAL, ink);
        if (!supply_recipient(location))
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        else if (field_web_side_available(event, GetWorldDay(), GetWorldHour()))
            button(FW_TEXT("Collect the parcel", "Paket abholen", "Retirer le colis", "Odbierz paczkę", "Забрать посылку"),
                22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
    }
    supply_decline_button();
}

constexpr auto *sierra_supply_title = FW_TEXT("Mountain courier", "Gebirgskurier", "Courrier de montagne",
                                              "Górski kurier", "Горный курьер");

void sierra_supply_detail(const CampaignSupply &location, FieldWebSideEvent event)
{
    supply_page_background(sierra_supply_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *accept = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We have word you've come up the ridge. I can leave two first aid kits here tomorrow. The flat spot on the map is where somebody set down a cup.",
            "Wir haben gehört, dass ihr den Kamm erreicht habt. Ich kann hier morgen zwei Verbandskästen hinterlegen. Die ebene Stelle auf der Karte kommt von einer Kaffeetasse.",
            "On m'a dit que vous avez atteint la crête. Je peux laisser deux trousses ici demain. Le seul replat sur la carte, c'est la trace d'une tasse.",
            "Dotarła wieść, że jesteście na grani. Mogę jutro zostawić tu dwie apteczki. Jedyne płaskie miejsce na mapie to ślad po kubku.",
            "Слышал, вы добрались до гребня. Завтра оставлю здесь две аптечки. Единственное ровное место на карте осталось от кружки.");
        accept = FW_TEXT("Reserve the two kits", "Zwei Kästen reservieren", "Réserver les deux trousses",
                         "Zarezerwuj dwie apteczki", "Зарезервировать две аптечки");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("Take the early call tomorrow for one kit, or wait two days and trade a usable canteen for three. Leave the mountain off the call. It repeats everything.",
            "Beim frühen Rückruf morgen gibt's einen Kasten. Oder wartet zwei Tage und tauscht eine brauchbare Feldflasche gegen drei. Lasst den Berg beim Rückruf raus. Der wiederholt alles.",
            "Au rappel de demain matin, vous aurez une trousse. Dans deux jours, j'en donne trois contre une gourde en état. Évitez de mettre la montagne sur écoute. Elle répète tout.",
            "Na jutrzejsze poranne wezwanie dostaniecie jedną apteczkę. Za dwa dni wymienię sprawną manierkę na trzy. Nie włączajcie góry do rozmowy. Wszystko powtarza.",
            "Выйдете на связь завтра утром, получите одну аптечку. Через два дня обменяю годную флягу на три. Гору к разговору не подключайте. Она всё повторяет.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The villages stopped the private runs. Hand a usable first aid kit over to the aid post here. A signed delivery would get us talking again.",
            "Die Dörfer haben die privaten Fahrten eingestellt. Gebt hier bei der Hilfsstelle einen brauchbaren Verbandskasten ab. Mit einer quittierten Lieferung kommen wir wieder ins Gespräch.",
            "Les villages ont suspendu les transports privés. Remettez une trousse en état au poste de secours ici. Un reçu nous permettra de reprendre contact.",
            "Wsie wstrzymały prywatne kursy. Oddajcie tu sprawną apteczkę w punkcie pomocy. Pokwitowanie pozwoli nam wrócić do rozmów.",
            "Деревни отменили частные рейсы. Передайте здесь на медпункт годную аптечку. С распиской сможем снова поговорить.");
        accept = FW_TEXT("Offer to make the delivery", "Hilfslieferung zusagen", "Proposer la livraison",
                         "Zaoferuj dostawę", "Предложить помощь");
        break;
    case FIELD_WEB_SIDE_SIERRA_PICKUP:
        message = FW_TEXT("Two first aid kits are reserved. Pick them up in the agreed sector.",
            "Zwei Verbandskästen sind reserviert. Holt sie im vereinbarten Sektor ab.",
            "Deux trousses sont réservées. Retirez-les dans le secteur convenu.",
            "Dwie apteczki są odłożone. Odbierzcie je w ustalonym sektorze.",
            "Две аптечки отложены. Заберите их в оговорённом секторе.");
        break;
    case FIELD_WEB_SIDE_SIERRA_CALLBACK:
        message = FW_TEXT("Answer the guide's call in the agreed sector and he'll tell you where he left one first aid kit.",
            "Bestätigt den Rückruf des Führers im vereinbarten Sektor. Er sagt euch, wo er den Verbandskasten hinterlegt hat.",
            "Répondez à l'appel du guide dans le secteur convenu. Il vous dira où il a laissé une trousse.",
            "Odpowiedzcie na wezwanie przewodnika w ustalonym sektorze. Powie, gdzie zostawił apteczkę.",
            "Ответьте на вызов проводника в оговорённом секторе. Он скажет, где оставил аптечку.");
        break;
    case FIELD_WEB_SIDE_SIERRA_SWAP:
        message = FW_TEXT("Bring one usable canteen from your inventory. The guide will hand over three first aid kits.",
            "Bringt eine brauchbare Feldflasche aus eurem Inventar. Der Führer gibt euch dafür drei Verbandskästen.",
            "Apportez une gourde en état de votre inventaire. Le guide remettra trois trousses en échange.",
            "Przynieście sprawną manierkę z ekwipunku. Przewodnik odda w zamian trzy apteczki.",
            "Принесите годную флягу из снаряжения. Проводник передаст три аптечки.");
        break;
    case FIELD_WEB_SIDE_SIERRA_AID:
        message = FW_TEXT("The aid post will sign for one usable first aid kit from your inventory.",
            "Die Hilfsstelle quittiert einen brauchbaren Verbandskasten aus eurem Inventar.",
            "Le poste de secours signera pour une trousse en état de votre inventaire.",
            "Punkt pomocy pokwituje odbiór sprawnej apteczki z waszego ekwipunku.",
            "На медпункте распишутся за одну годную аптечку из вашего снаряжения.");
        break;
    case FIELD_WEB_SIDE_SIERRA_REOPENED:
        message = FW_TEXT("The aid post signed the receipt. The villages have reopened the route and set aside two first aid kits.",
            "Die Hilfsstelle hat den Empfang quittiert. Die Dörfer haben die Route wieder geöffnet und zwei Verbandskästen zurückgelegt.",
            "Le poste de secours a signé le reçu. Les villages ont rouvert la route et mis deux trousses de côté.",
            "Punkt pomocy podpisał pokwitowanie. Wsie odblokowały trasę i odłożyły dwie apteczki.",
            "На медпункте подписали расписку. Деревни снова открыли маршрут и отложили две аптечки.");
        break;
    case FIELD_WEB_SIDE_SIERRA_MISSED:
        message = FW_TEXT("The guide closed the call. The rest of the morning belongs to the people hauling boxes.",
            "Der Führer hat den Funktermin geschlossen. Den Rest des Vormittags brauchen die Leute zum Kistenschleppen.",
            "Le guide a fermé le créneau. Le reste de la matinée est pour ceux qui portent les caisses.",
            "Przewodnik zakończył dyżur. Resztę poranka ludzie przeznaczą na noszenie skrzyń.",
            "Проводник закончил сеанс связи. Остаток утра нужен тем, кто таскает ящики.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The courier marked the handover complete.", "Der Kurier hat die Übergabe quittiert.",
            "Le courrier a confirmé la remise.", "Kurier potwierdził przekazanie.", "Курьер подтвердил передачу.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The courier closed the request.", "Der Kurier hat die Anfrage geschlossen.",
            "Le courrier a classé la demande.", "Kurier zamknął zgłoszenie.", "Курьер закрыл заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (!accept && !event.day && event.status != FIELD_WEB_SIDE_TRADE_OFFER) return;
    CHAR16 summary[104];
    swprintf(summary, FW_TEXT("Mountain post in %c%u", "Bergstation in %c%u", "Poste de montagne en %c%u",
        "Górska placówka w %c%u", "Горный пост в %c%u"), u'A' + location.y - 1, static_cast<unsigned>(location.x));
    line(summary, 22, 142, 430, FONT12ARIAL, ink);

    if (!supply_secure(location)) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 237, 430, FONT12ARIAL, ink);
    } else if (accept) {
        button(accept, 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        button(FW_TEXT("Early call tomorrow", "Morgen früh zurückrufen", "Rappel tôt demain",
            "Jutrzejsze poranne wezwanie", "Ранний вызов завтра"), 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        button(FW_TEXT("Trade in two days", "In zwei Tagen tauschen", "Échange dans deux jours",
            "Wymiana za dwa dni", "Обмен через два дня"), 22, 202, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
    } else {
        if (event.status == FIELD_WEB_SIDE_SIERRA_CALLBACK)
            swprintf(summary, FW_TEXT("Day %d, 07:00 until 10:00", "Tag %d, 07:00 bis vor 10:00 Uhr",
                "Jour %d, de 7 h à 10 h", "Dzień %d, od 7:00 do 10:00", "День %d, с 07:00 до 10:00"), event.day);
        else
            swprintf(summary, FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
        line(summary, 22, 161, 430, FONT12ARIAL, ink);
        if (!supply_recipient(location)) {
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const bool aid = event.status == FIELD_WEB_SIDE_SIERRA_AID;
            const bool swap = event.status == FIELD_WEB_SIDE_SIERRA_SWAP;
            if ((aid || swap) && !campaign_supply_payment(location, event.status).object) {
                const auto *needed = aid ?
                    FW_TEXT("You need a usable first aid kit here.", "Ihr braucht hier einen brauchbaren Verbandskasten.",
                        "Il faut une trousse en état ici.", "Potrzebujecie tu sprawnej apteczki.", "Здесь нужна годная аптечка.") :
                    FW_TEXT("You need a usable canteen here.", "Ihr braucht hier eine brauchbare Feldflasche.",
                        "Il faut une gourde en état ici.", "Potrzebujecie tu sprawnej manierki.", "Здесь нужна годная фляга.");
                short_paragraph(needed, 22, 189, 451, 40, ink);
            } else {
                const auto *label = aid ?
                    FW_TEXT("Hand over the aid kit", "Verbandskasten übergeben", "Remettre la trousse",
                        "Przekaż apteczkę", "Передать аптечку") : swap ?
                    FW_TEXT("Trade the canteen", "Feldflasche tauschen", "Échanger la gourde", "Wymień manierkę", "Обменять флягу") :
                    event.status == FIELD_WEB_SIDE_SIERRA_CALLBACK ?
                    FW_TEXT("Answer the guide's call", "Beim Führer zurückrufen", "Répondre au guide",
                        "Odpowiedz przewodnikowi", "Ответить проводнику") :
                    FW_TEXT("Collect the kits", "Kästen abholen", "Retirer les trousses", "Odbierz apteczki", "Забрать аптечки");
                button(label, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
            }
        }
    }
    supply_decline_button();
}

constexpr auto *sog_supply_title = FW_TEXT("Relay field dispatch", "Feldmeldung der Funkstelle",
    "Dépêche du relais", "Depesza z placówki", "Депеша узла связи");

void sog_supply_detail(const CampaignSupply &post, FieldWebSideEvent event)
{
    supply_page_background(sog_supply_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *action = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We received your field report. I can put two first aid kits aside at the reported position tomorrow. Sign for two. The clerk counts the carbon copy as his third kit.",
            "Euer Feldbericht ist angekommen. Ab morgen liegen am gemeldeten Punkt zwei Verbandskästen bereit. Quittiert zwei. Der Schreiber zählt seinen Durchschlag als dritten Kasten.",
            "Rapport reçu. Dès demain, deux trousses vous attendront au point signalé. Signez pour deux. Le secrétaire compte son double carbone comme troisième trousse.",
            "Meldunek dotarł. Od jutra w podanym miejscu czekają dwie apteczki. Pokwitujcie dwie. Kancelista liczy kalkę za trzecią apteczkę.",
            "Донесение получено. С завтрашнего дня на указанной позиции будут две аптечки. Распишитесь за две. Писарь считает копирку третьей аптечкой.");
        action = FW_TEXT("Reserve two kits", "Zwei Kästen reservieren", "Réserver deux trousses",
            "Zarezerwuj dwie apteczki", "Зарезервировать две аптечки");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The spare relay has three kits and one slot. Confirm the position with a merc on the ground. Pickup is from eight until ten on the day after confirmation.",
            "Das Ersatzrelais hat drei Kästen und ein Zeitfenster. Bestätigt die Position mit einem Söldner vor Ort. Abholung ist am Tag nach der Bestätigung von acht bis zehn.",
            "Le relais de secours a trois trousses et un seul créneau. Confirmez la position avec un mercenaire sur place. Retrait le lendemain de la confirmation, de 8 h à 10 h.",
            "Zapasowa placówka ma trzy apteczki i tylko jedno okno. Potwierdźcie pozycję z najemnikiem na miejscu. Odbiór nazajutrz po potwierdzeniu, od ósmej do dziesiątej.",
            "На запасном узле три аптечки и одно окно для выдачи. Подтвердите позицию наёмником на месте. Получение на следующий день после подтверждения, с восьми до десяти.");
        action = FW_TEXT("Request the relay slot", "Relaistermin anfragen", "Demander le créneau",
            "Poproś o okno łączności", "Запросить время выдачи");
        break;
    case FIELD_WEB_SIDE_SOG_CONFIRM:
        message = FW_TEXT("The relay is waiting for confirmation from the position in your report. A merc must be on the ground. The operator got three different answers from the map.",
            "Die Funkstelle wartet auf eine Bestätigung vom gemeldeten Punkt. Ein Söldner muss vor Ort sein. Die Karte hat dem Funker drei verschiedene Antworten gegeben.",
            "Le relais attend une confirmation depuis le point du rapport. Il faut un mercenaire sur place. La carte a déjà donné trois réponses différentes au radio.",
            "Placówka czeka na potwierdzenie z miejsca podanego w meldunku. Potrzebny jest najemnik na miejscu. Mapa dała radiotelegrafiście trzy różne odpowiedzi.",
            "Узел ждёт подтверждения с позиции из донесения. На месте должен быть наёмник. Карта уже дала радисту три разных ответа.");
        break;
    case FIELD_WEB_SIDE_SOG_RESERVED:
        message = FW_TEXT("Two first aid kits are on the list. Collect them at the agreed position.",
            "Zwei Verbandskästen stehen auf der Liste. Holt sie am vereinbarten Punkt ab.",
            "Deux trousses sont inscrites. Retirez-les au point convenu.",
            "Dwie apteczki są wpisane na listę. Odbierzcie je w ustalonym miejscu.",
            "Две аптечки внесены в список. Заберите их в оговорённом месте.");
        break;
    case FIELD_WEB_SIDE_SOG_WINDOW:
        message = FW_TEXT("Position confirmed. Three first aid kits will be ready for the single pickup slot.",
            "Position bestätigt. Drei Verbandskästen liegen zum vereinbarten Abholtermin bereit.",
            "Position confirmée. Trois trousses seront prêtes pour l'unique créneau.",
            "Pozycja potwierdzona. Trzy apteczki będą gotowe w jedynym oknie odbioru.",
            "Позиция подтверждена. Три аптечки будут готовы к единственному сроку выдачи.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
    case FIELD_WEB_SIDE_SOG_REFUSED:
        message = FW_TEXT("The relay cancelled the extra pickup after the casualty thread. The operator sent a field letter.",
            "Nach dem Forumsbeitrag über die Verluste hat die Funkstelle die zusätzliche Abholung gestrichen. Der Funker hat einen Feldbrief geschickt.",
            "Le relais a annulé le retrait supplémentaire après le fil sur les pertes. Le radio a envoyé une lettre.",
            "Po wątku o stratach placówka odwołała dodatkowy odbiór. Radiotelegrafista wysłał list.",
            "После обсуждения потерь узел отменил дополнительную выдачу. Радист отправил письмо.");
        break;
    case FIELD_WEB_SIDE_SOG_MISSED:
        message = FW_TEXT("The relay closed the slot. The operator crossed out the pickup in both copies.",
            "Die Funkstelle hat das Zeitfenster geschlossen. Der Funker hat die Abholung auf beiden Durchschlägen durchgestrichen.",
            "Le relais a fermé le créneau. Le radio a rayé le retrait sur les deux exemplaires.",
            "Placówka zamknęła okno. Radiotelegrafista skreślił odbiór na obu kopiach.",
            "Узел закрыл окно выдачи. Радист вычеркнул получение на обоих экземплярах.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Collected. The relay signed off on the dispatch.", "Abgeholt. Die Funkstelle hat die Meldung abgezeichnet.",
            "Retiré. Le relais a signé la dépêche.", "Odebrano. Placówka zatwierdziła depeszę.", "Получено. Узел заверил депешу.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The relay closed the request.", "Die Funkstelle hat die Anfrage geschlossen.",
            "Le relais a classé la demande.", "Placówka zamknęła zgłoszenie.", "Узел закрыл заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    const bool confirm = event.status == FIELD_WEB_SIDE_SOG_CONFIRM;
    if (!action && !confirm && !event.day) return;
    CHAR16 text[104];
    swprintf(text, FW_TEXT("Reported sector %c%u", "Gemeldeter Sektor %c%u", "Secteur signalé %c%u",
        "Zgłoszony sektor %c%u", "Указанный сектор %c%u"), u'A' + post.y - 1, static_cast<unsigned>(post.x));
    line(text, 22, 142, 430, FONT12ARIAL, ink);

    if (!supply_secure(post)) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 189, 430, FONT12ARIAL, ink);
    } else if (action) {
        button(action, 22, 165, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else {
        if (event.day) {
            const auto *schedule = event.status == FIELD_WEB_SIDE_SOG_WINDOW ?
                FW_TEXT("Day %d, 08:00 until 10:00", "Tag %d, 08:00 bis vor 10:00 Uhr", "Jour %d, de 8 h à 10 h",
                    "Dzień %d, od 8:00 do 10:00", "День %d, с 08:00 до 10:00") :
                FW_TEXT("Available from Day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                    "Dostępne od dnia %d", "Доступно с дня %d");
            swprintf(text, schedule, event.day);
            line(text, 22, 161, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(post)) {
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const auto *label = confirm ?
                FW_TEXT("Confirm this position", "Position bestätigen", "Confirmer la position",
                    "Potwierdź pozycję", "Подтвердить позицию") :
                FW_TEXT("Collect the kits", "Kästen abholen", "Retirer les trousses",
                    "Odbierz apteczki", "Забрать аптечки");
            button(label, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    supply_decline_button();
}

constexpr auto *urban_workshop_title = FW_TEXT("Neighborhood workshop", "Stadtteilwerkstatt",
    "Atelier de quartier", "Warsztat dzielnicowy", "Районная мастерская");

void urban_workshop_detail(const CampaignSupply &post, FieldWebSideEvent event)
{
    supply_page_background(urban_workshop_title);
    const CHAR16 *message = nullptr;
    const CHAR16 *choice = nullptr;
    const CHAR16 *action = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The neighbors have set two first aid kits aside from tomorrow. The workshop is open from nine to five. Knock on the door marked Loading. The one marked Office is the toilet.",
            "Die Nachbarn legen ab morgen zwei Verbandskästen bereit. Die Werkstatt öffnet von 9 bis 17 Uhr. Klopft an der Tür mit dem Schild Warenannahme. Büro steht am Klo.",
            "Les voisins gardent deux trousses pour vous dès demain, de 9 h à 17 h. Frappez à la porte Livraison. Celle marquée Bureau mène aux toilettes.",
            "Sąsiedzi od jutra odkładają dwie apteczki. Warsztat działa od dziewiątej do siedemnastej. Pukajcie do drzwi z napisem Dostawy. Biuro to toaleta.",
            "Соседи отложат две аптечки с завтрашнего дня. Мастерская открыта с девяти до пяти. Стучите в дверь с табличкой Приёмка. Конторой здесь зовут туалет.");
        choice = FW_TEXT("Book the neighborhood pickup", "Abholung vereinbaren", "Réserver le retrait",
            "Umów odbiór", "Договориться о выдаче");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("Bring a usable canteen for either package. Take a toolkit and wire cutters and we keep the canteen. Take two first aid kits and we'll give you a replacement canteen the next day.",
            "Für beide Pakete braucht ihr eine brauchbare Feldflasche. Für Werkzeugkasten und Drahtschere behalten wir sie. Für zwei Verbandskästen gibt es am nächsten Tag eine Ersatzflasche.",
            "Apportez une gourde en état. On la garde contre la caisse à outils et la pince. Avec les deux trousses de secours, vous récupérez une autre gourde le lendemain.",
            "Do obu wymian potrzebna jest sprawna manierka. Za narzędzia i nożyce ją zatrzymamy. Za dwie apteczki damy następnego dnia manierkę na wymianę.",
            "Для обоих наборов нужна целая фляга. За ящик с инструментами и кусачки флягу оставим себе. За две аптечки на следующий день выдадим другую флягу.");
        choice = FW_TEXT("Tools and wire cutters", "Werkzeug und Drahtschere", "Outils et pince coupante",
            "Narzędzia i nożyce", "Инструменты и кусачки");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The neighbors locked the private storeroom. Bring a usable first aid kit for the public shelf and the workshop will set a toolkit aside for you the next day. The shelf could use a second box.",
            "Die Nachbarn haben das private Lager zugesperrt. Legt einen brauchbaren Verbandskasten ins Regal für alle. Dann hält die Werkstatt am nächsten Tag einen Werkzeugkasten für euch bereit.",
            "Les voisins ont fermé leur réserve privée. Laissez une trousse en état sur l'étagère commune. L'atelier vous réservera une caisse à outils le lendemain.",
            "Sąsiedzi zamknęli prywatny magazyn. Zostawcie sprawną apteczkę na wspólnej półce. Następnego dnia warsztat odłoży dla was skrzynkę narzędziową.",
            "Соседи заперли частный склад. Оставьте целую аптечку на общей полке, и на следующий день мастерская отложит вам ящик с инструментами.");
        choice = FW_TEXT("Agree to restock the shelf", "Kasten fürs Regal zusagen", "Proposer une trousse",
            "Zadeklaruj apteczkę", "Пообещать аптечку");
        break;
    case FIELD_WEB_SIDE_URBAN_SHARED:
        message = FW_TEXT("Two first aid kits are on the list. Your team can collect them during workshop hours.",
            "Zwei Verbandskästen stehen auf der Liste. Holt sie während der Öffnungszeiten ab.",
            "Deux trousses sont réservées. Venez les chercher aux heures d'ouverture.",
            "Dwie apteczki czekają. Odbierzcie je w godzinach pracy warsztatu.",
            "Две аптечки отложены. Заберите их в часы работы мастерской.");
        break;
    case FIELD_WEB_SIDE_URBAN_TOOLS:
        message = FW_TEXT("A toolkit and wire cutters for one usable canteen. The canteen stays here.",
            "Ein Werkzeugkasten und eine Drahtschere gegen eine brauchbare Feldflasche. Die Flasche bleibt hier.",
            "Une caisse à outils et une pince contre une gourde en état. La gourde reste ici.",
            "Skrzynka narzędziowa i nożyce za sprawną manierkę. Manierka zostaje u nas.",
            "Ящик с инструментами и кусачки за целую флягу. Фляга остаётся у нас.");
        break;
    case FIELD_WEB_SIDE_URBAN_MEDICAL:
        message = FW_TEXT("Two first aid kits for one usable canteen. Come back the following day for a replacement canteen.",
            "Zwei Verbandskästen gegen eine brauchbare Feldflasche. Kommt am nächsten Tag für die Ersatzflasche wieder.",
            "Deux trousses contre une gourde en état. Revenez le lendemain chercher une gourde de remplacement.",
            "Dwie apteczki za sprawną manierkę. Wróćcie nazajutrz po drugą manierkę.",
            "Две аптечки за целую флягу. На следующий день приходите за другой флягой.");
        break;
    case FIELD_WEB_SIDE_URBAN_RETURN:
        message = FW_TEXT("The first aid kits went out. Collect your replacement canteen here. Ours has a lid that fits.",
            "Die Verbandskästen sind abgeholt. Eure Ersatzflasche gibt es hier. Auf unsere passt der Deckel.",
            "Les trousses ont été retirées. Votre gourde de remplacement vous attend ici. Le bouchon est à la bonne taille.",
            "Apteczki wydane. Odbierzcie tu manierkę na wymianę. Do naszej pasuje zakrętka.",
            "Аптечки выданы. Заберите здесь другую флягу. У нашей крышка подходит.");
        action = FW_TEXT("Collect replacement canteen", "Ersatzflasche abholen", "Retirer la gourde",
            "Odbierz manierkę", "Забрать флягу");
        break;
    case FIELD_WEB_SIDE_URBAN_SERVICE:
        message = FW_TEXT("The public shelf is by the door. Hand over one usable first aid kit and collect the toolkit from the next day.",
            "Das Regal für alle steht an der Tür. Gebt einen brauchbaren Verbandskasten ab und holt den Werkzeugkasten ab dem nächsten Tag.",
            "L'étagère commune est près de la porte. Laissez une trousse en état et retirez votre caisse à outils dès le lendemain.",
            "Wspólna półka stoi przy drzwiach. Zostawcie sprawną apteczkę i odbierzcie narzędzia od następnego dnia.",
            "Общая полка у двери. Оставьте целую аптечку и со следующего дня можете забрать ящик с инструментами.");
        action = FW_TEXT("Donate the first aid kit", "Verbandskasten abgeben", "Donner la trousse",
            "Oddaj apteczkę", "Передать аптечку");
        break;
    case FIELD_WEB_SIDE_URBAN_REOPENED:
        message = FW_TEXT("Your kit is on the public shelf. Collect the toolkit at the workshop.",
            "Euer Kasten steht im Regal für alle. Holt den Werkzeugkasten in der Werkstatt ab.",
            "Votre trousse est sur l'étagère commune. Retirez la caisse à outils à l'atelier.",
            "Wasza apteczka jest na wspólnej półce. Odbierzcie narzędzia w warsztacie.",
            "Ваша аптечка на общей полке. Заберите ящик с инструментами в мастерской.");
        action = FW_TEXT("Collect the toolkit", "Werkzeugkasten abholen", "Retirer la caisse à outils",
            "Odbierz skrzynkę narzędziową", "Забрать ящик с инструментами");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Handed over. The neighbors signed the ledger.", "Übergeben. Die Nachbarn haben im Buch unterschrieben.",
            "Remis. Les voisins ont signé le registre.", "Przekazano. Sąsiedzi podpisali rejestr.",
            "Выдано. Соседи расписались в журнале.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The workshop closed this request.", "Die Werkstatt hat die Anfrage geschlossen.",
            "L'atelier a classé la demande.", "Warsztat zamknął zgłoszenie.", "Мастерская закрыла заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (!choice && !event.day) return;
    CHAR16 text[104];
    const auto town = GetTownIdForSector(post.x, post.y);
    const auto *name = town > BLANK_SECTOR && town < MAX_TOWNS ? pTownNames[town] : u"";
    swprintf(text, u"%c%u  %s", u'A' + post.y - 1, static_cast<unsigned>(post.x), name);
    line(text, 22, 137, 430, FONT12ARIAL, ink);
    if (!supply_secure(post)) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 189, 430, FONT12ARIAL, ink);
    } else if (choice) {
        button(choice, 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("Two kits with canteen replacement", "Zwei Kästen mit Ersatzflasche", "Deux trousses avec gourde de remplacement",
                "Dwie apteczki i wymiana manierki", "Две аптечки с заменой фляги"),
                22, 196, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
    } else {
        if (event.status == FIELD_WEB_SIDE_URBAN_SHARED) {
            swprintf(text, FW_TEXT("From day %d, 09:00 until 17:00", "Ab Tag %d, 09:00 bis vor 17:00 Uhr",
                "Dès le jour %d, de 9 h à 17 h", "Od dnia %d, od 9:00 do 17:00",
                "С дня %d, с 09:00 до 17:00"), event.day);
            line(text, 22, 158, 430, FONT12ARIAL, ink);
        } else if (event.status == FIELD_WEB_SIDE_URBAN_RETURN || event.status == FIELD_WEB_SIDE_URBAN_REOPENED) {
            swprintf(text, FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
            line(text, 22, 158, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(post)) {
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const bool trade = event.status == FIELD_WEB_SIDE_URBAN_TOOLS || event.status == FIELD_WEB_SIDE_URBAN_MEDICAL;
            if ((trade || event.status == FIELD_WEB_SIDE_URBAN_SERVICE) &&
                !campaign_supply_payment(post, event.status).object) {
                line(trade ? FW_TEXT("Bring a usable canteen.", "Eine brauchbare Feldflasche mitbringen.",
                        "Apportez une gourde en état.", "Przynieście sprawną manierkę.", "Принесите целую флягу.") :
                    FW_TEXT("Bring a usable first aid kit.", "Einen brauchbaren Verbandskasten mitbringen.",
                        "Apportez une trousse en état.", "Przynieście sprawną apteczkę.", "Принесите целую аптечку."),
                    22, 189, 430, FONT12ARIAL, ink);
            } else {
                if (!action) action = trade ?
                    FW_TEXT("Make the exchange", "Tausch abschließen", "Faire l'échange", "Dokonaj wymiany", "Обменять") :
                    FW_TEXT("Collect the kits", "Kästen abholen", "Retirer les trousses", "Odbierz apteczki", "Забрать аптечки");
                button(action, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
            }
        }
    }
    auto closed = event;
    if (field_web_side_decline(&closed)) supply_decline_button();
}

constexpr auto *vengeance_workshop_title = FW_TEXT("The old repair list", "Die alte Reparaturliste",
    "L'ancienne liste de l'atelier", "Stara lista napraw", "Старый список ремонта");

void vengeance_workshop_detail(const CampaignSupply &post, FieldWebSideEvent event)
{
    supply_page_background(vengeance_workshop_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We kept your old slot. From tomorrow, the workshop has a toolkit and cutters for you between ten and four. The list survived the occupation. The clipboard changed sides twice.",
            "Euer alter Termin steht noch drin. Ab morgen geben wir von 10 bis vor 16 Uhr einen Werkzeugkasten und eine Drahtschere aus. Die Liste hat die Besatzung überstanden. Das Klemmbrett hat zweimal die Seite gewechselt.",
            "Votre ancien créneau tient toujours. Dès demain, prenez la caisse à outils et la pince entre 10 h et 16 h. La liste a survécu à l'occupation. Le porte-bloc a changé deux fois de camp.",
            "Stary termin nadal obowiązuje. Od jutra między dziesiątą a szesnastą wydajemy narzędzia i nożyce. Lista przetrwała okupację. Podkładka dwa razy zmieniła stronę.",
            "Старая запись в силе. С завтрашнего дня с десяти до четырёх выдаём инструменты и кусачки. Список пережил оккупацию. Планшет дважды менял сторону.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("One returnee swears the cutters never left this sector. The other says the toolkit went to the next block. Pick one account and check the spot with a merc. The second bench opens tomorrow.",
            "Ein Rückkehrer schwört, die Drahtschere sei noch hier. Der andere sagt, der Werkzeugkasten sei im Nachbarblock. Wählt eine Aussage und schickt einen Söldner zum Ort. Die zweite Werkbank öffnet morgen.",
            "Un habitué jure que la pince est restée ici. L'autre situe la caisse dans le quartier voisin. Choisissez un témoignage et vérifiez sur place. Le second atelier ouvre demain.",
            "Jeden z powracających przysięga, że nożyce zostały tutaj. Drugi wskazuje skrzynkę w sąsiednim sektorze. Wybierzcie wersję i wyślijcie kogoś na miejsce. Drugi warsztat otwiera jutro.",
            "Один вернувшийся клянётся, что кусачки остались здесь. Другой говорит, что ящик в соседнем квартале. Выберите одну версию и проверьте её на месте. Вторая мастерская откроется завтра.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The crew struck your name off the private list. They want you to own the decision in the forum. The public queue is still open.",
            "Die Werkstatt hat euch von der privaten Liste gestrichen. Ihr sollt im Forum die Verantwortung übernehmen. Die öffentliche Warteliste ist noch offen.",
            "L'atelier vous a rayés de la liste privée. Il vous demande d'assumer votre décision sur le forum. La file publique reste ouverte.",
            "Warsztat skreślił was z prywatnej listy. Weźcie w forum odpowiedzialność za decyzję. Wspólna kolejka wciąż działa.",
            "Мастерская вычеркнула вас из личной записи. Признайте на форуме, чьим было решение. Общая очередь ещё открыта.");
        break;
    case FIELD_WEB_SIDE_VENGEANCE_BOOKED:
        message = FW_TEXT("Your toolkit and cutters are on the list. Collect them during workshop hours.",
            "Werkzeugkasten und Drahtschere stehen auf der Liste. Holt sie während der Öffnungszeit ab.",
            "La caisse et la pince sont sur la liste. Retirez-les aux heures d'ouverture.",
            "Narzędzia i nożyce są na liście. Odbierzcie je w godzinach pracy warsztatu.",
            "Инструменты и кусачки в списке. Заберите их в часы работы мастерской.");
        break;
    case FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR:
        message = FW_TEXT("Check the first account in person here. If the returnee got his facts straight, the cutters will be waiting.",
            "Prüft die erste Aussage hier vor Ort. Wenn der Rückkehrer recht hat, liegt die Drahtschere bereit.",
            "Vérifiez le premier témoignage sur place. Si l'habitué a raison, la pince vous attend.",
            "Sprawdźcie pierwszą wersję osobiście. Jeśli świadek miał rację, nożyce będą czekać.",
            "Проверьте первую версию на месте. Если свидетель прав, кусачки ждут вас здесь.");
        break;
    case FIELD_WEB_SIDE_VENGEANCE_CHECK_BENCH:
        message = FW_TEXT("Check the second account at the other bench. Your team can take the toolkit if it turns up there.",
            "Prüft die zweite Aussage an der anderen Werkbank. Wenn der Werkzeugkasten dort ist, könnt ihr ihn mitnehmen.",
            "Vérifiez le second témoignage à l'autre établi. Si la caisse est là, vous pourrez l'emporter.",
            "Sprawdźcie drugą wersję w sąsiednim warsztacie. Jeśli skrzynka tam jest, możecie ją zabrać.",
            "Проверьте вторую версию в соседней мастерской. Если ящик окажется там, можете его забрать.");
        break;
    case FIELD_WEB_SIDE_VENGEANCE_REOPENED:
        message = FW_TEXT("We read your post. You have a place on the public list and a toolkit to collect. The neighbors ahead of you kept their slots.",
            "Wir haben euren Beitrag gelesen. Auf der öffentlichen Liste ist ein Platz für euch und ein Werkzeugkasten liegt bereit. Die Nachbarn behalten ihre Termine.",
            "On a lu votre message. Vous avez une place sur la liste publique et une caisse à retirer. Les voisins gardent leurs créneaux.",
            "Przeczytaliśmy wasz wpis. Macie miejsce na wspólnej liście i skrzynkę do odbioru. Sąsiedzi zachowali swoje terminy.",
            "Мы прочитали ваш ответ. Ваше место в общей очереди и ящик инструментов за вами. Запись соседей осталась в силе.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Handed over. The crew crossed off the entry.", "Übergeben. Die Werkstatt hat den Eintrag abgehakt.",
            "Remis. L'atelier a coché la ligne.", "Przekazano. Warsztat odhaczył wpis.", "Выдано. Бригада отметила запись.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The crew closed this request.", "Die Werkstatt hat die Anfrage geschlossen.",
            "L'atelier a classé la demande.", "Warsztat zamknął zgłoszenie.", "Бригада закрыла заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;
    CHAR16 text[104];
    swprintf(text, FW_TEXT("Workshop sector %c%u", "Werkstatt in %c%u", "Atelier en %c%u",
        "Warsztat w %c%u", "Мастерская в %c%u"), u'A' + post.y - 1, static_cast<unsigned>(post.x));
    line(text, 22, 137, 430, FONT12ARIAL, ink);
    if (event.status == FIELD_WEB_SIDE_WITHHELD) {
        button(FW_TEXT("Read the public forum thread", "Öffentlichen Beitrag lesen", "Lire le fil public",
            "Otwórz publiczny wątek", "Открыть общую тему"), 22, 158, 322, 30, VENGEANCE_FORUM, 0, teal);
    } else if (!supply_secure(post)) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 194, 430, FONT12ARIAL, ink);
    } else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER) {
        button(FW_TEXT("Book the repair slot", "Reparaturtermin vormerken", "Réserver le créneau",
            "Zarezerwuj termin", "Записаться в мастерскую"), 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        swprintf(text, FW_TEXT("Check %c%u today for cutters", "Drahtschere in %c%u heute prüfen", "Chercher la pince en %c%u aujourd'hui",
            "Sprawdź dziś nożyce w %c%u", "Проверить кусачки в %c%u сегодня"), u'A' + post.y - 1, static_cast<unsigned>(post.x));
        button(text, 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        const auto other = supply_location(post, event.alternate_sector);
        if (supply_secure(other)) {
            swprintf(text, FW_TEXT("Check %c%u from tomorrow for tools", "Werkzeug in %c%u ab morgen prüfen",
                "Chercher la caisse en %c%u dès demain", "Sprawdź narzędzia w %c%u od jutra",
                "Проверить инструменты в %c%u с завтра"), u'A' + other.y - 1, static_cast<unsigned>(other.x));
            button(text, 22, 196, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        }
    } else {
        const auto *schedule = event.status == FIELD_WEB_SIDE_VENGEANCE_BOOKED ?
            FW_TEXT("From day %d, 10:00 until 16:00", "Ab Tag %d, 10:00 bis vor 16:00 Uhr", "Dès le jour %d, de 10 h à 16 h",
                "Od dnia %d, od 10:00 do 16:00", "С дня %d, с 10:00 до 16:00") :
            FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                "Dostępne od dnia %d", "Доступно с дня %d");
        swprintf(text, schedule, event.day);
        line(text, 22, 158, 430, FONT12ARIAL, ink);
        if (!supply_recipient(post))
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const bool verify = event.status == FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR || event.status == FIELD_WEB_SIDE_VENGEANCE_CHECK_BENCH;
            const auto *action = verify ?
                FW_TEXT("Verify the account here", "Aussage vor Ort bestätigen", "Confirmer le témoignage",
                    "Potwierdź wersję na miejscu", "Подтвердить версию на месте") :
                FW_TEXT("Collect the equipment", "Ausrüstung abholen", "Retirer le matériel",
                    "Odbierz wyposażenie", "Забрать снаряжение");
            button(action, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    supply_decline_button();
}

constexpr auto *wildfire_delivery_title = FW_TEXT("Neighborhood delivery list", "Lieferliste der Nachbarschaft",
    "Livraisons de quartier", "Lista dostaw dla sąsiadów", "Список поставок для соседей");

void wildfire_delivery_detail(const CampaignSupply &post, FieldWebSideEvent event)
{
    supply_page_background(wildfire_delivery_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The neighbors have confirmed the supply route. We can put three first aid kits aside from tomorrow. Collection is from eight to five. If the clerk says two, ask him to open the box.",
            "Die Nachbarn haben den Lieferweg bestätigt. Ab morgen sind drei Verbandskästen für euch vorgemerkt. Ausgabe von 8 bis vor 17 Uhr. Wenn der Schreiber zwei sagt, soll er die Kiste aufmachen.",
            "Les voisins ont confirmé la route. On vous garde trois trousses dès demain, de 8 h à 17 h. Si le préposé en compte deux, demandez-lui d'ouvrir la caisse.",
            "Sąsiedzi potwierdzili trasę. Od jutra odkładamy trzy apteczki. Odbiór od ósmej do siedemnastej. Jeśli magazynier naliczy dwie, niech otworzy skrzynkę.",
            "Соседи подтвердили маршрут. С завтрашнего дня за вами три аптечки. Выдаём с восьми до пяти. Если кладовщик насчитает две, пусть откроет ящик.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("Two deliveries are on the list. The van was due here and the handcart is booked for the neighboring sector tomorrow. The dispatcher has a fresh tally. Read it before choosing where to collect.",
            "Zwei Lieferungen stehen auf der Liste. Der Lieferwagen sollte hierher, der Handkarren fährt morgen in den Nachbarsektor. Die Ausgabestelle hat eine neue Meldung. Lest sie vor der Buchung.",
            "Deux livraisons sont prévues. La camionnette doit passer ici, la charrette dans le secteur voisin demain. Le répartiteur a un nouveau relevé. Lisez-le avant de choisir.",
            "Na liście są dwie dostawy. Furgonetka miała przyjechać tutaj, a wózek jutro do sektora obok. Dyspozytor ma nowy wykaz. Przeczytajcie go przed wyborem.",
            "В списке две поставки. Фургон ждали здесь, тележку ждут завтра в соседнем секторе. У диспетчера новая сводка. Прочитайте её перед выбором.");
        break;
    case FIELD_WEB_SIDE_WILDFIRE_SHORT:
        message = FW_TEXT("The van is off the list. The mechanic stamped the breakdown slip twice for emphasis. Take the one kit left here now, or wait until tomorrow for the handcart's two in the neighboring sector.",
            "Der Lieferwagen fällt aus. Der Mechaniker hat den Pannenzettel sicherheitshalber zweimal gestempelt. Holt den letzten Kasten gleich hier oder morgen die zwei vom Handkarren im Nachbarsektor.",
            "La camionnette est annulée. Le mécanicien a tamponné deux fois la fiche de panne. Prenez la dernière trousse ici ou attendez les deux de la charrette demain dans le secteur voisin.",
            "Furgonetka wypadła z listy. Mechanik dla pewności podbił kwit awarii dwa razy. Weźcie ostatnią apteczkę tutaj albo zaczekajcie na dwie z wózka jutro w sąsiednim sektorze.",
            "Фургон вычеркнули. Механик дважды проштамповал акт о поломке. Заберите последнюю аптечку здесь или подождите до завтра две с тележки в соседнем секторе.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The neighborhood sent the private shipment to local households. Bring a usable canteen to the volunteers in the neighboring sector. Once it is handed over, they will reserve two first aid kits there for the next day.",
            "Die Nachbarschaft hat die private Lieferung an Familien verteilt. Bringt den Helfern im Nachbarsektor eine brauchbare Feldflasche. Nach der Übergabe legen sie dort für morgen zwei Verbandskästen zurück.",
            "Les voisins ont distribué le lot privé aux familles. Remettez une gourde en état aux bénévoles du secteur voisin. Après la remise, ils y garderont deux trousses pour le lendemain.",
            "Sąsiedzi przekazali prywatną dostawę rodzinom. Zanieście sprawną manierkę wolontariuszom w sąsiednim sektorze. Po przekazaniu odłożą tam dwie apteczki na następny dzień.",
            "Соседи отдали частную поставку местным семьям. Передайте волонтёрам в соседнем секторе целую флягу. После передачи они оставят там две аптечки на следующий день.");
        break;
    case FIELD_WEB_SIDE_WILDFIRE_BOOKED:
        message = FW_TEXT("Three first aid kits are on the list. Collect them during depot hours.",
            "Drei Verbandskästen stehen auf der Liste. Holt sie zu den Öffnungszeiten des Depots ab.",
            "Trois trousses sont réservées. Retirez-les aux heures d'ouverture du dépôt.",
            "Trzy apteczki czekają. Odbierzcie je w godzinach pracy magazynu.",
            "Три аптечки отложены. Заберите их в часы работы склада.");
        break;
    case FIELD_WEB_SIDE_WILDFIRE_SMALL:
        message = FW_TEXT("The depot set aside its last first aid kit. Your team can collect it now.",
            "Das Depot hat den letzten Verbandskasten zurückgelegt. Euer Trupp kann ihn jetzt abholen.",
            "Le dépôt a mis sa dernière trousse de côté. Vous pouvez la retirer tout de suite.",
            "Magazyn odłożył ostatnią apteczkę. Możecie ją odebrać od razu.",
            "Склад отложил последнюю аптечку. Ваш отряд может забрать её сейчас.");
        break;
    case FIELD_WEB_SIDE_WILDFIRE_REMAINING:
        message = FW_TEXT("The handcart is still on the list. Collect its two first aid kits from the agreed day.",
            "Der Handkarren steht noch auf der Liste. Holt seine zwei Verbandskästen ab dem vereinbarten Tag ab.",
            "La charrette est toujours prévue. Retirez ses deux trousses à partir du jour convenu.",
            "Wózek wciąż jest na liście. Odbierzcie z niego dwie apteczki od ustalonego dnia.",
            "Тележка осталась в списке. Заберите с неё две аптечки с оговорённого дня.");
        break;
    case FIELD_WEB_SIDE_WILDFIRE_DONATE:
        message = FW_TEXT("Give one usable canteen to the volunteers here. They will put two first aid kits aside for the next day.",
            "Gebt den Helfern hier eine brauchbare Feldflasche. Sie legen für den nächsten Tag zwei Verbandskästen zurück.",
            "Donnez ici une gourde en état aux bénévoles. Ils garderont deux trousses pour le lendemain.",
            "Oddajcie tutaj wolontariuszom sprawną manierkę. Odłożą dwie apteczki na następny dzień.",
            "Передайте здесь волонтёрам целую флягу. Они оставят две аптечки на следующий день.");
        break;
    case FIELD_WEB_SIDE_WILDFIRE_REOPENED:
        message = FW_TEXT("The volunteers received your canteen. Two first aid kits are reserved here.",
            "Die Helfer haben eure Feldflasche erhalten. Zwei Verbandskästen sind hier für euch vorgemerkt.",
            "Les bénévoles ont reçu votre gourde. Deux trousses sont réservées ici.",
            "Wolontariusze przyjęli waszą manierkę. Tutaj czekają dwie apteczki dla was.",
            "Волонтёры получили вашу флягу. Здесь для вас отложены две аптечки.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Collected. The volunteers signed the list.", "Abgeholt. Die Helfer haben auf der Liste unterschrieben.",
            "Retiré. Les bénévoles ont signé la liste.", "Odebrano. Wolontariusze podpisali listę.", "Выдано. Волонтёры расписались в списке.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The volunteers closed the request.", "Die Helfer haben die Anfrage geschlossen.",
            "Les bénévoles ont classé la demande.", "Wolontariusze zamknęli zgłoszenie.", "Волонтёры закрыли заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;
    CHAR16 text[104];
    swprintf(text, FW_TEXT("Delivery point %c%u", "Übergabe in %c%u", "Point de remise %c%u",
        "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + post.y - 1, static_cast<unsigned>(post.x));
    line(text, 22, 137, 430, FONT12ARIAL, ink);
    const auto *on_hold = FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
        "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.", "Приостановлено до зачистки сектора.");
    if (!supply_secure(post)) {
        line(on_hold, 22, 194, 430, FONT12ARIAL, ink);
    } else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER) {
        button(FW_TEXT("Book the delivery", "Lieferung vormerken", "Réserver la livraison",
            "Zarezerwuj dostawę", "Забронировать поставку"), 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        button(FW_TEXT("Read the updated list", "Neue Meldung lesen", "Lire le nouveau relevé",
            "Przeczytaj nowy wykaz", "Прочитать новую сводку"), 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else if (event.status == FIELD_WEB_SIDE_WILDFIRE_SHORT || event.status == FIELD_WEB_SIDE_WITHHELD) {
        const auto other = supply_location(post, event.alternate_sector);
        const bool emergency = event.status == FIELD_WEB_SIDE_WILDFIRE_SHORT;
        if (emergency)
            button(FW_TEXT("Reserve one kit here now", "Einen Kasten hier reservieren", "Réserver une trousse ici",
                "Zarezerwuj tutaj jedną apteczkę", "Зарезервировать одну аптечку здесь"),
                22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        const int row = emergency ? 196 : 158;
        if (supply_secure(other)) {
            const auto *label = emergency ?
                FW_TEXT("Reserve two kits in %c%u", "Zwei Kästen in %c%u reservieren", "Réserver deux trousses en %c%u",
                    "Zarezerwuj dwie apteczki w %c%u", "Зарезервировать две аптечки в %c%u") :
                FW_TEXT("Bring a canteen to %c%u", "Feldflasche nach %c%u bringen", "Apporter une gourde en %c%u",
                    "Zanieś manierkę do %c%u", "Отнести флягу в %c%u");
            swprintf(text, label, u'A' + other.y - 1, static_cast<unsigned>(other.x));
            button(text, 22, row, 322, 30, SUPPLY_CHOOSE, emergency ? FIELD_WEB_SIDE_TRADE : FIELD_WEB_SIDE_AGREE, teal);
        } else {
            line(on_hold, 22, row + 7, 430, FONT12ARIAL, ink);
        }
    } else {
        const bool donation = event.status == FIELD_WEB_SIDE_WILDFIRE_DONATE;
        if (!donation) {
            const auto *schedule = event.status == FIELD_WEB_SIDE_WILDFIRE_BOOKED ?
                FW_TEXT("From day %d, 08:00 until 17:00", "Ab Tag %d, 08:00 bis vor 17:00 Uhr", "Dès le jour %d, de 8 h à 17 h",
                    "Od dnia %d, od 8:00 do 17:00", "С дня %d, с 08:00 до 17:00") :
                FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                    "Dostępne od dnia %d", "Доступно с дня %d");
            swprintf(text, schedule, event.day);
            line(text, 22, 158, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(post))
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            if (donation && !campaign_supply_payment(post, event.status).object)
                line(FW_TEXT("Bring a usable canteen.", "Eine brauchbare Feldflasche mitbringen.",
                    "Apportez une gourde en état.", "Przynieście sprawną manierkę.", "Принесите целую флягу."),
                    22, 194, 430, FONT12ARIAL, ink);
            else {
                const auto *action = donation ?
                    FW_TEXT("Hand over the canteen", "Feldflasche abgeben", "Remettre la gourde",
                        "Oddaj manierkę", "Передать флягу") :
                    FW_TEXT("Collect the delivery", "Lieferung abholen", "Retirer la livraison",
                        "Odbierz dostawę", "Забрать поставку");
                button(action, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
            }
        }
    }
    auto closed = event;
    if (field_web_side_decline(&closed)) supply_decline_button();
}

constexpr auto *dl_collection_title = FW_TEXT("The editors' collection notice", "Sammelmeldung der Redaktion",
    "Avis de collecte de la rédaction", "Ogłoszenie redakcji o zbiórce", "Объявление редакции о сборе");

void dl_collection_detail(const CampaignSupply &post, FieldWebSideEvent event)
{
    supply_page_background(dl_collection_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("Two communities checked the report and put a kit and a toolbox on the list. Collect them from tomorrow between nine and five. The toolbox comes with all the tools listed on the lid.",
            "Zwei Gemeinden haben den Bericht geprüft und einen Verbandskasten und einen Werkzeugkasten zugesagt. Abholung ab morgen von 9 bis vor 17 Uhr. Im Kasten ist alles, was auf dem Deckel steht.",
            "Deux communes ont vérifié le rapport et réservé une trousse et une caisse à outils. Retrait dès demain, de 9 h à 17 h. Tous les outils inscrits sur le couvercle sont dans la caisse.",
            "Dwie gminy sprawdziły meldunek i odłożyły apteczkę oraz skrzynkę narzędziową. Odbiór od jutra między dziewiątą a siedemnastą. Narzędzia z listy na wieku są w środku.",
            "Две общины проверили донесение и отложили аптечку и ящик с инструментами. Выдача с завтрашнего дня с девяти до пяти. Всё, что написано на крышке, внутри.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("We heard the neighboring post can take a collection. The last person to confirm a rumor from a desk was the man who sold us this desk. Have someone check on the ground before we print it.",
            "Angeblich ist der Abholpunkt im Nachbarsektor bereit. Beim letzten Gerücht vom Schreibtisch war die Quelle der Kerl, der uns den Schreibtisch verkauft hat. Schickt vor dem Druck jemanden hin.",
            "On dit que le point de retrait voisin est prêt. Le dernier à confirmer une rumeur depuis ce bureau nous avait vendu le bureau. Envoyez quelqu'un vérifier avant l'impression.",
            "Podobno sąsiedni punkt odbioru jest gotowy. Ostatni, kto potwierdził plotkę zza tego biurka, sprzedał nam to biurko. Wyślijcie kogoś przed drukiem.",
            "Говорят, соседний пункт выдачи готов. В прошлый раз слух из-за стола подтвердил тот, кто нам этот стол продал. Пошлите кого-нибудь проверить до печати.");
        break;
    case FIELD_WEB_SIDE_DL_BOOKED:
        message = FW_TEXT("One first aid kit and one toolbox are reserved. Collect them during the posted hours.",
            "Ein Verbandskasten und ein Werkzeugkasten sind reserviert. Holt sie zu den angegebenen Zeiten ab.",
            "Une trousse et une caisse à outils sont réservées. Retirez-les aux heures indiquées.",
            "Apteczka i skrzynka narzędziowa są zarezerwowane. Odbierzcie je w podanych godzinach.",
            "Аптечка и ящик с инструментами отложены. Заберите их в часы выдачи.");
        break;
    case FIELD_WEB_SIDE_DL_VERIFY:
        message = FW_TEXT("The report is on hold. Have a merc present in the named sector and confirm the pickup point. Once it is checked, the editors will print the notice and reserve two kits for tomorrow.",
            "Die Meldung ist vorläufig zurückgestellt. Bestätigt den Abholpunkt mit einem Söldner vor Ort. Nach der Prüfung druckt die Redaktion die Meldung und legt zwei Kästen für morgen zurück.",
            "L'annonce est en attente. Confirmez le point de retrait avec un mercenaire sur place. Une fois la vérification faite, la rédaction publiera l'avis et réservera deux trousses pour demain.",
            "Ogłoszenie wstrzymano. Potwierdźcie punkt odbioru z najemnikiem na miejscu. Po sprawdzeniu redakcja opublikuje ogłoszenie i odłoży dwie apteczki na jutro.",
            "Объявление на проверке. Подтвердите пункт выдачи наёмником на месте. После проверки редакция напечатает объявление и отложит две аптечки на завтра.");
        break;
    case FIELD_WEB_SIDE_DL_DRAFT:
        message = FW_TEXT("The pickup point has yet to be verified. Your draft to the editors reads as follows.",
            "Die Prüfung des Abholpunkts steht noch aus. So lautet euer Entwurf an die Redaktion.",
            "Le point de retrait reste à vérifier. Voici le texte destiné à la rédaction.",
            "Punkt odbioru czeka na sprawdzenie. Tak brzmi wasz szkic do redakcji.",
            "Пункт выдачи ещё не проверен. Вот ваш черновик для редакции.");
        break;
    case FIELD_WEB_SIDE_DL_PUBLISHED:
        message = FW_TEXT("The editors printed your verified notice. Two first aid kits are reserved at the checked point.",
            "Die Redaktion hat eure geprüfte Meldung gedruckt. Zwei Verbandskästen sind am bestätigten Abholpunkt reserviert.",
            "La rédaction a publié votre avis vérifié. Deux trousses sont réservées au point contrôlé.",
            "Redakcja wydrukowała sprawdzone ogłoszenie. Dwie apteczki czekają w potwierdzonym punkcie.",
            "Редакция напечатала проверенное объявление. В подтверждённом пункте отложены две аптечки.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
    case FIELD_WEB_SIDE_DL_RETRACTED_LOSS:
        message = FW_TEXT("The editors withdrew the pledge after your forum reply about casualties. The extra pickup is closed.",
            "Die Redaktion hat die Zusage nach eurer Forumsantwort über die Gefallenen zurückgezogen. Die Sonderabholung ist gestrichen.",
            "La rédaction a retiré son engagement après votre réponse sur les victimes. Le retrait supplémentaire est annulé.",
            "Redakcja wycofała zobowiązanie po waszej odpowiedzi o poległych. Dodatkowy odbiór odwołano.",
            "Редакция отозвала обещание после вашего ответа о погибших. Дополнительная выдача отменена.");
        break;
    case FIELD_WEB_SIDE_DL_UNVERIFIED:
    case FIELD_WEB_SIDE_DL_RETRACTED_RUMOR:
        message = FW_TEXT("The editors received your statement, withdrew the unverified notice and stopped the collection.",
            "Die Redaktion hat eure Erklärung erhalten, die ungeprüfte Meldung zurückgezogen und die Sammlung gestoppt.",
            "La rédaction a reçu votre déclaration, retiré l'avis non vérifié et annulé la collecte.",
            "Redakcja otrzymała waszą deklarację, wycofała niesprawdzone ogłoszenie i odwołała zbiórkę.",
            "Редакция получила ваше заявление, сняла непроверенное объявление и остановила сбор.");
        break;
    case FIELD_WEB_SIDE_DL_COLLECTED:
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Collected. The volunteers signed for the handover.", "Abgeholt. Die Helfer haben die Übergabe abgezeichnet.",
            "Retiré. Les bénévoles ont signé la remise.", "Odebrano. Wolontariusze podpisali przekazanie.",
            "Выдано. Волонтёры отметили передачу.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The editors closed the request.", "Die Redaktion hat die Anfrage geschlossen.",
            "La rédaction a classé la demande.", "Redakcja zamknęła zgłoszenie.", "Редакция закрыла заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED ||
        event.status == FIELD_WEB_SIDE_WITHHELD || event.status >= FIELD_WEB_SIDE_DL_COLLECTED)
        return;
    CHAR16 text[104];
    auto location = post;
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) location = supply_location(post, event.alternate_sector);
    swprintf(text, FW_TEXT("Pickup point %c%u", "Abholpunkt %c%u", "Point de retrait %c%u",
        "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + location.y - 1, static_cast<unsigned>(location.x));
    if (event.status == FIELD_WEB_SIDE_DL_DRAFT) {
        box(22, 120, 322, 64, slate, color(225, 226, 218));
        short_paragraph(dl_statement, 32, 130, 300, 44, ink);
        button(FW_TEXT("Send the statement", "Erklärung abschicken", "Envoyer la déclaration",
            "Wyślij deklarację", "Отправить заявление"), 22, 235, 208, 30, DL_SEND_STATEMENT, 0, teal);
        button(FW_TEXT("Back to verification", "Zurück zur Prüfung", "Retour à la vérification",
            "Wróć do sprawdzania", "Вернуться к проверке"), 253, 235, 220, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        return;
    }
    line(text, 22, 137, 430, FONT12ARIAL, ink);
    if (!supply_secure(post) || !supply_secure(location)) {
        line(FW_TEXT("On hold until the sector is secure.", "Pausiert, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Wstrzymano do zabezpieczenia sektora.",
            "Приостановлено до зачистки сектора."), 22, 190, 430, FONT12ARIAL, ink);
    } else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER || event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const auto *label = event.status == FIELD_WEB_SIDE_REBUILD_OFFER ?
            FW_TEXT("Book the community collection", "Sammlung vormerken", "Réserver le retrait",
                "Zarezerwuj odbiór", "Договориться о выдаче") :
            FW_TEXT("Check the report", "Meldung prüfen", "Vérifier le signalement",
                "Sprawdź meldunek", "Проверить донесение");
        button(label, 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    } else {
        const bool verify = event.status == FIELD_WEB_SIDE_DL_VERIFY;
        if (!verify) {
            const auto *schedule = event.status == FIELD_WEB_SIDE_DL_BOOKED ?
                FW_TEXT("From day %d, 09:00 until 17:00", "Ab Tag %d, 09:00 bis vor 17:00 Uhr", "Dès le jour %d, de 9 h à 17 h",
                    "Od dnia %d, od 9:00 do 17:00", "С дня %d, с 09:00 до 17:00") :
                FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                    "Dostępne od dnia %d", "Доступно с дня %d");
            swprintf(text, schedule, event.day);
            line(text, 22, 158, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(post))
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
        else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const auto *label = verify ?
                FW_TEXT("Confirm the pickup point", "Abholpunkt bestätigen", "Confirmer le point de retrait",
                    "Potwierdź punkt odbioru", "Подтвердить пункт выдачи") :
                FW_TEXT("Collect the supplies", "Vorräte abholen", "Retirer le matériel",
                    "Odbierz zapasy", "Забрать припасы");
            button(label, 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
        if (verify)
            button(FW_TEXT("Review an unverified statement", "Ungeprüfte Erklärung ansehen", "Relire une déclaration non vérifiée",
                "Przejrzyj niesprawdzoną deklarację", "Просмотреть непроверенное заявление"),
                22, 222, 322, 29, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, color(111, 63, 68));
    }
    if (event.status != FIELD_WEB_SIDE_DL_PUBLISHED) supply_decline_button();
}

constexpr auto *vacations_transport_title = FW_TEXT("Return transport desk", "Büro der Heimkehrhilfe",
    "Bureau des retours", "Punkt pomocy w powrotach", "Бюро помощи возвращающимся");

void vacations_transport_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(vacations_transport_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The return transport is running late. We put a first aid kit and a canteen aside for your team. The driver says the delay builds character. His character is due tomorrow at noon.",
            "Der Rücktransport hat Verspätung. Für euch liegen ein Verbandskasten und eine Feldflasche bereit. Laut Fahrer stählt Warten den Charakter. Seiner kommt morgen um zwölf.",
            "Le transport de retour est en retard. Une trousse et une gourde sont réservées pour vous. Le chauffeur dit que l'attente forge le caractère. Le sien arrive demain à midi.",
            "Transport powrotny się spóźnia. Odłożyliśmy dla was apteczkę i manierkę. Kierowca mówi, że czekanie hartuje charakter. Jego dojedzie jutro w południe.",
            "Обратный рейс задерживается. Для вас отложили аптечку и флягу. Водитель говорит, что ожидание закаляет характер. Его характер прибудет завтра к полудню.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The baggage counter and the volunteers put two different stops on the leaflet. Turns out they run separate swaps. Pick a stop now and bring the listed item when you get there.",
            "Gepäckbüro und Helfer haben zwei verschiedene Halte aufs Flugblatt geschrieben. Beide bieten einen Tausch an. Wählt einen Halt und bringt den jeweils genannten Gegenstand mit.",
            "Le comptoir des bagages et les bénévoles ont indiqué deux arrêts différents. Chacun propose son propre échange. Choisissez un arrêt et apportez l'objet demandé.",
            "Punkt bagażowy i wolontariusze podali na ulotce różne przystanki. Każdy proponuje inną wymianę. Wybierzcie przystanek i przynieście wskazany przedmiot.",
            "Багажная служба и волонтёры указали в листовке разные остановки. У каждого свой обмен. Выберите остановку и принесите указанный предмет.");
        break;
    case FIELD_WEB_SIDE_AV_BOOKED:
        message = FW_TEXT("Your kit and canteen are on the list. Ask for the parcel during the posted hours.",
            "Verbandskasten und Feldflasche stehen auf der Liste. Holt das Paket zu den angegebenen Zeiten ab.",
            "Votre trousse et votre gourde sont sur la liste. Demandez le colis aux heures indiquées.",
            "Apteczka i manierka są na liście. Odbierzcie pakunek w podanych godzinach.",
            "Аптечка и фляга записаны в ведомости. Заберите посылку в часы выдачи.");
        break;
    case FIELD_WEB_SIDE_AV_TOOLS:
        message = FW_TEXT("Bring a usable canteen to the baggage counter. The attendant will trade one toolbox for it.",
            "Bringt eine brauchbare Feldflasche zum Gepäckschalter. Dafür gibt euch der Mitarbeiter einen Werkzeugkasten.",
            "Apportez une gourde en état au comptoir des bagages. Le préposé vous donnera une caisse à outils en échange.",
            "Przynieście sprawną manierkę do punktu bagażowego. Pracownik wymieni ją na skrzynkę narzędziową.",
            "Принесите исправную флягу к багажной стойке. Дежурный обменяет её на ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_AV_PROVISIONS:
        message = FW_TEXT("Bring a usable toolbox to the volunteers. They will trade a canteen and a first aid kit for it.",
            "Bringt den Helfern einen brauchbaren Werkzeugkasten. Dafür bekommt ihr eine Feldflasche und einen Verbandskasten.",
            "Apportez une caisse à outils en état aux bénévoles. Ils l'échangeront contre une gourde et une trousse.",
            "Przynieście wolontariuszom sprawną skrzynkę narzędziową. Dostaniecie za nią manierkę i apteczkę.",
            "Принесите волонтёрам исправный ящик с инструментами. За него дадут флягу и аптечку.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
    case FIELD_WEB_SIDE_AV_REFUSED:
        message = FW_TEXT("The volunteers cancelled your extra transport slot. The family list is still at the desk.",
            "Die Heimkehrhilfe hat euren Sondertransport gestrichen. Die Familienliste liegt weiterhin am Schalter.",
            "Les bénévoles ont annulé votre place sur le transport spécial. La liste des familles reste au comptoir.",
            "Wolontariusze skreślili was z dodatkowego transportu. Lista rodzin nadal leży w punkcie.",
            "Волонтёры сняли вашу бронь на дополнительный рейс. Список семей по-прежнему у стойки.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Parcel handed over. The desk has crossed your name off this list.",
            "Paket übergeben. Am Schalter wurde euer Name auf dieser Liste abgehakt.",
            "Colis remis. Le comptoir a coché votre nom sur cette liste.",
            "Pakunek przekazany. W punkcie odhaczono was na liście.",
            "Посылка выдана. В ведомости напротив вашего имени поставили галочку.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The desk closed your request.", "Das Büro hat eure Anfrage geschlossen.",
            "Le bureau a classé votre demande.", "Punkt zamknął wasze zgłoszenie.", "Бюро закрыло вашу заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_AV_REFUSED ||
        event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;

    CHAR16 text[104];
    const auto *on_hold = FW_TEXT("Service paused until the sector is secure.", "Ausgabe pausiert, bis der Sektor gesichert ist.",
        "Service suspendu jusqu'à la sécurisation du secteur.", "Odbiór wstrzymany do zabezpieczenia sektora.",
        "Выдача приостановлена до зачистки сектора.");
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const auto next = supply_location(stop, event.alternate_sector);
        const auto *tools = FW_TEXT("%c%u   Canteen for toolbox", "%c%u   Feldflasche gegen Werkzeug",
            "%c%u   Gourde contre outils", "%c%u   Manierka za narzędzia", "%c%u   Фляга за инструменты");
        const auto *provisions = FW_TEXT("%c%u   Toolbox for provisions", "%c%u   Werkzeug gegen Reiseproviant",
            "%c%u   Outils contre provisions", "%c%u   Narzędzia za prowiant", "%c%u   Инструменты за припасы");
        swprintf(text, tools, u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        if (supply_secure(stop)) button(text, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        else line(text, 31, 154, 312, FONT12ARIAL, slate);
        swprintf(text, provisions, u'A' + next.y - 1, static_cast<unsigned>(next.x));
        if (supply_secure(next)) button(text, 22, 188, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        else line(text, 31, 196, 312, FONT12ARIAL, slate);
        if (!supply_secure(stop) || !supply_secure(next)) line(on_hold, 22, 229, 430, FONT12ARIAL, slate);
    } else {
        swprintf(text, FW_TEXT("Pickup point %c%u", "Abholpunkt %c%u", "Point de retrait %c%u",
            "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        line(text, 22, 137, 430, FONT12ARIAL, ink);
        if (!supply_secure(stop)) {
            line(on_hold, 22, 187, 430, FONT12ARIAL, ink);
        } else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER) {
            button(FW_TEXT("Reserve the parcel", "Paket vormerken", "Réserver le colis", "Zarezerwuj pakunek",
                "Забронировать посылку"), 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        } else {
            const bool booked = event.status == FIELD_WEB_SIDE_AV_BOOKED;
            if (booked) {
                swprintf(text, FW_TEXT("From day %d, noon until 18:00", "Ab Tag %d, 12:00 bis vor 18:00 Uhr",
                    "Dès le jour %d, de midi à 18 h", "Od dnia %d, od 12:00 do 18:00",
                    "С дня %d, с 12:00 до 18:00"), event.day);
                line(text, 22, 158, 430, FONT12ARIAL, ink);
            }
            if (!supply_recipient(stop))
                button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                    "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
            else if (!booked && !campaign_supply_payment(stop, event.status).object)
                line(FW_TEXT("The team here needs the item listed above.", "Das Team vor Ort braucht den genannten Gegenstand.",
                    "L'équipe sur place doit apporter l'objet indiqué.", "Oddział na miejscu musi mieć wskazany przedmiot.",
                    "Отряду на месте нужен указанный предмет."), 22, 192, 430, FONT12ARIAL, ink);
            else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
                const auto *pickup = booked ?
                    FW_TEXT("Collect the parcel", "Paket abholen", "Retirer le colis", "Odbierz pakunek", "Забрать посылку") :
                    FW_TEXT("Make the exchange", "Tausch abschließen", "Faire l'échange", "Dokonaj wymiany", "Обменять");
                button(pickup, 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
            }
        }
    }
    supply_decline_button();
}

constexpr auto *aimnas_driver_title = FW_TEXT("Driver's freight sheet", "Frachtliste des Fahrers",
    "Feuille de route du chauffeur", "Karta przewozowa kierowcy", "Путевой лист водителя");

void aimnas_driver_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(aimnas_driver_title);
    const bool paired = field_web_side_pair(event.id, event.status);
    const bool local = paired && event.sector == event.alternate_sector;
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = local ?
            FW_TEXT("I can bring one fuel can to this stop tomorrow. Sign the loading sheet here to get it on the truck.",
                "Morgen kann ich einen Benzinkanister hierher bringen. Unterschreibt die Ladeliste an diesem Halt.",
                "Je peux livrer un bidon demain ici. Signez la feuille de chargement à cet arrêt.",
                "Jutro mogę tu dowieźć jeden kanister. Podpiszcie listę załadunku na tym postoju.",
                "Завтра привезу сюда одну канистру. Подпишите погрузочную ведомость на этой остановке.") :
            FW_TEXT("Sign the loading sheet at the first stop. I'll fit two fuel cans and a toolbox on the shared run. Give me two days. The suspension thinks that's optimistic.",
                "Unterschreibt die Ladeliste am ersten Halt. Auf der Sammelfahrt nehme ich zwei Benzinkanister und einen Werkzeugkasten mit. Gebt mir zwei Tage. Die Federung hält das für optimistisch.",
                "Signez la feuille au premier arrêt. Je prends deux bidons et une caisse à outils sur la tournée. Donnez-moi deux jours. La suspension trouve ça optimiste.",
                "Podpiszcie listę na pierwszym postoju. Zabiorę dwa kanistry i skrzynkę narzędziową. Dajcie mi dwa dni. Zawieszenie uważa to za optymizm.",
                "Подпишите ведомость на первой остановке. Возьму две канистры и ящик с инструментами. Дайте два дня. Подвеска считает, что это оптимистично.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("There are two stops on today's sheet. Take one fuel can here now or leave room in tomorrow's load for two at the next stop.",
            "Heute stehen zwei Halte auf der Liste. Holt hier sofort einen Benzinkanister oder reserviert zwei für morgen am nächsten Halt.",
            "Deux arrêts sont inscrits aujourd'hui. Prenez un bidon ici maintenant ou réservez-en deux pour demain au prochain arrêt.",
            "Dziś na liście są dwa postoje. Weźcie tu od razu jeden kanister albo zamówcie dwa na jutro na kolejnym postoju.",
            "Сегодня в ведомости две остановки. Возьмите одну канистру здесь сейчас или закажите две на завтра на следующей остановке.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_LOCAL_OFFER:
        message = FW_TEXT("I know this stop by your vehicle. There is one fuel can here now. I can put a second stop on the sheet once your team has been there.",
            "Diesen Halt kenne ich von eurem Fahrzeug. Hier ist jetzt ein Benzinkanister zu haben. Sobald ihr einen Nachbarsektor besucht habt, kann ich einen zweiten Halt anbieten.",
            "Je connais cet arrêt grâce à votre véhicule. Un bidon est disponible ici. Je pourrai proposer un second arrêt après votre passage.",
            "Znam ten postój dzięki waszemu pojazdowi. Jest tu jeden kanister. Drugi postój dopiszę, gdy już tam zajrzycie.",
            "Я знаю эту остановку по вашей машине. Здесь есть одна канистра. Добавлю вторую остановку, когда вы там побываете.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("Return a usable toolkit at the first stop. Once I sign for it, I'll carry one fuel can to the pickup point on tomorrow's run.",
            "Gebt am ersten Halt brauchbares Werkzeug zurück. Sobald ich die Rückgabe bestätigt habe, bringe ich morgen einen Benzinkanister zum Abholpunkt.",
            "Rendez une trousse à outils en état au premier arrêt. Dès que j'aurai signé le reçu, je livrerai demain un bidon au point de retrait.",
            "Oddajcie sprawny zestaw narzędzi na pierwszym postoju. Po pokwitowaniu zwrotu dowiozę jutro kanister do punktu odbioru.",
            "Верните исправный набор инструментов на первой остановке. После расписки привезу завтра канистру к месту выдачи.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_DISPATCH:
        message = FW_TEXT("Have a merc sign the loading sheet at the first stop. The wait begins when the driver takes the load.",
            "Ein Söldner muss die Ladeliste am ersten Halt unterschreiben. Die Wartezeit beginnt mit der Abfahrt.",
            "Faites signer la feuille par un mercenaire au premier arrêt. Le délai commence au départ du chauffeur.",
            "Najemnik musi podpisać listę na pierwszym postoju. Czas liczymy od wyjazdu kierowcy.",
            "Наёмник должен подписать ведомость на первой остановке. Срок отсчитывается с выезда.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_RETURN:
        message = FW_TEXT("Hand over one usable toolkit at the first stop. A signed return puts a fuel can back on the schedule.",
            "Übergebt am ersten Halt ein brauchbares Werkzeugset. Mit der quittierten Rückgabe kommt ein Benzinkanister auf die Liste.",
            "Remettez des outils en état au premier arrêt. Le reçu permet de remettre un bidon au programme.",
            "Oddajcie sprawny zestaw narzędzi na pierwszym postoju. Pokwitowanie przywróci kanister na listę.",
            "Сдайте исправный набор инструментов на первой остановке. После расписки канистру снова внесут в ведомость.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_LONG:
        message = FW_TEXT("The driver took the load. Two fuel cans and a toolbox are on the freight sheet.",
            "Der Fahrer ist abgefahren. Zwei Benzinkanister und ein Werkzeugkasten stehen auf der Frachtliste.",
            "Le chauffeur est parti. La feuille indique deux bidons et une caisse à outils.",
            "Kierowca ruszył. Na liście są dwa kanistry i skrzynka narzędziowa.",
            "Водитель выехал. В ведомости две канистры и ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_FAR:
        message = FW_TEXT("Two fuel cans are reserved for the next stop.", "Am nächsten Halt sind zwei Benzinkanister reserviert.",
            "Deux bidons sont réservés au prochain arrêt.", "Na kolejnym postoju czekają dwa kanistry.",
            "На следующей остановке отложены две канистры.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_REOPENED:
        message = FW_TEXT("The driver signed for the tools. One fuel can is on the next run.",
            "Der Fahrer hat die Rückgabe quittiert. Ein Benzinkanister kommt mit der nächsten Fahrt.",
            "Le chauffeur a signé le reçu. Un bidon part avec la prochaine tournée.",
            "Kierowca pokwitował zwrot. Jeden kanister pojedzie następnym kursem.",
            "Водитель расписался за инструменты. Одна канистра поедет следующим рейсом.");
        break;
    case FIELD_WEB_SIDE_AIMNAS_LOCAL:
    case FIELD_WEB_SIDE_AIMNAS_NEAR:
        message = FW_TEXT("One fuel can is reserved at this stop.", "An diesem Halt ist ein Benzinkanister reserviert.",
            "Un bidon est réservé à cet arrêt.", "Na tym postoju czeka jeden kanister.",
            "На этой остановке отложена одна канистра.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Freight collected. The driver crossed the load off his sheet.", "Fracht abgeholt. Der Fahrer hat die Lieferung abgehakt.",
            "Fret retiré. Le chauffeur a coché la livraison.", "Ładunek odebrany. Kierowca odhaczył dostawę.",
            "Груз выдан. Водитель отметил доставку.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The driver closed your request.", "Der Fahrer hat eure Anfrage geschlossen.",
            "Le chauffeur a classé votre demande.", "Kierowca zamknął wasze zgłoszenie.", "Водитель закрыл вашу заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;

    const auto destination = supply_location(stop, event.alternate_sector);
    const auto *paused = FW_TEXT("The route is on hold until the way is clear.", "Die Fahrt wartet, bis der Weg frei ist.",
        "La tournée attend que la route soit libre.", "Kurs wstrzymany, dopóki droga nie będzie wolna.",
        "Рейс отложен, пока путь не освободится.");
    const bool secure = known_surface_supply_stop(stop);
    const bool route_open = paired && known_ground_supply_route(stop, destination);
    const bool choice = event.status == FIELD_WEB_SIDE_TRADE_OFFER;
    CHAR16 text[104];
    if (choice) {
        const auto *near_label = FW_TEXT("%c%u   One can now", "%c%u   Ein Kanister sofort",
            "%c%u   Un bidon maintenant", "%c%u   Jeden kanister od razu", "%c%u   Одна канистра сейчас");
        const auto *far_label = FW_TEXT("%c%u   Two cans tomorrow", "%c%u   Zwei Kanister morgen",
            "%c%u   Deux bidons demain", "%c%u   Dwa kanistry jutro", "%c%u   Две канистры завтра");
        swprintf(text, near_label, u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        if (secure) button(text, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        else line(text, 31, 154, 312, FONT12ARIAL, slate);
        swprintf(text, far_label, u'A' + destination.y - 1, static_cast<unsigned>(destination.x));
        if (route_open) button(text, 22, 188, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        else line(paused, 22, 191, 430, FONT12ARIAL, ink);
    } else {
        if (paired && !local)
            swprintf(text, FW_TEXT("First stop %c%u   /   Pickup %c%u", "Erster Halt %c%u   /   Abholung %c%u",
                "Premier arrêt %c%u   /   Retrait %c%u", "Pierwszy postój %c%u   /   Odbiór %c%u",
                "Первая остановка %c%u   /   Выдача %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x),
                u'A' + destination.y - 1, static_cast<unsigned>(destination.x));
        else
            swprintf(text, FW_TEXT("Stop %c%u", "Halt %c%u", "Arrêt %c%u", "Postój %c%u", "Остановка %c%u"),
                u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        line(text, 22, 137, 430, FONT12ARIAL, ink);
        if (!secure || (paired && !route_open)) {
            line(paused, 22, 187, 430, FONT12ARIAL, ink);
        } else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER || event.status == FIELD_WEB_SIDE_WITHHELD ||
                   event.status == FIELD_WEB_SIDE_AIMNAS_LOCAL_OFFER) {
            const auto *reserve = event.status == FIELD_WEB_SIDE_WITHHELD ?
                FW_TEXT("Arrange the return", "Rückgabe vereinbaren", "Prévoir la restitution",
                    "Umów zwrot", "Договориться о возврате") :
                FW_TEXT("Reserve the load", "Fracht vormerken", "Réserver le fret",
                    "Zarezerwuj ładunek", "Забронировать груз");
            button(reserve, 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        } else {
            if (event.day) {
                swprintf(text, FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                    "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
                line(text, 22, 158, 430, FONT12ARIAL, ink);
            }
            if (!supply_recipient(stop))
                button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                    "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
            else if (event.status == FIELD_WEB_SIDE_AIMNAS_RETURN && !campaign_supply_payment(stop, event.status).object)
                line(FW_TEXT("The team here needs a usable toolkit.", "Der Trupp vor Ort braucht brauchbares Werkzeug.",
                    "L'équipe sur place doit apporter des outils en état.", "Oddział na miejscu musi mieć sprawne narzędzia.",
                    "Отряду на месте нужны исправные инструменты."), 22, 192, 430, FONT12ARIAL, ink);
            else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
                const auto *action = event.status == FIELD_WEB_SIDE_AIMNAS_DISPATCH ?
                    FW_TEXT("Sign the loading sheet", "Ladeliste unterschreiben", "Signer la feuille de chargement",
                        "Podpisz listę załadunku", "Подписать ведомость") :
                    event.status == FIELD_WEB_SIDE_AIMNAS_RETURN ?
                    FW_TEXT("Return the toolkit", "Werkzeug zurückgeben", "Rendre les outils", "Oddaj narzędzia", "Вернуть инструменты") :
                    FW_TEXT("Collect the freight", "Fracht abholen", "Retirer le fret", "Odbierz ładunek", "Забрать груз");
                button(action, 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
            }
        }
    }
    if (event.status != FIELD_WEB_SIDE_AIMNAS_REOPENED) supply_decline_button();
}

constexpr auto *afs_workshop_title = FW_TEXT("Folding Stock workshop ledger", "Werkstattliste von Folding Stock",
    "Registre de l'atelier Folding Stock", "Rejestr warsztatu Folding Stock", "Журнал мастерской Folding Stock");

void afs_workshop_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(afs_workshop_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The foreman has a toolbox and wire cutters for your crew. Check the inventory with someone on site first. Last week the manifest listed six spanners and one very large spoon.",
            "Der Werkstattleiter hat einen Werkzeugkasten und einen Seitenschneider für euch. Prüft zuerst den Bestand vor Ort. Letzte Woche standen sechs Schraubenschlüssel und ein sehr großer Löffel auf der Liste.",
            "Le chef a une caisse à outils et une pince coupante pour vous. Faites vérifier le stock sur place. La semaine dernière, la liste comptait six clés et une très grande cuillère.",
            "Majster ma dla was skrzynkę narzędziową i obcinak. Najpierw sprawdźcie stan na miejscu. W zeszłym tygodniu na liście było sześć kluczy i jedna ogromna łyżka.",
            "У мастера есть для вас ящик с инструментами и кусачки. Сначала сверьте опись на месте. На прошлой неделе в ней было шесть ключей и одна очень большая ложка.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("Two workshops want the same crate. The first can patch one worn item right away. The second can put a spare toolbox aside for tomorrow.",
            "Zwei Werkstätten wollen dieselbe Kiste. Die erste kann ein beschädigtes Stück sofort ausbessern. Die zweite legt für morgen einen Ersatz-Werkzeugkasten zurück.",
            "Deux ateliers réclament la même caisse. Le premier peut remettre une pièce en état tout de suite. Le second peut réserver une caisse à outils pour demain.",
            "Dwa warsztaty chcą tej samej skrzyni. Pierwszy od razu podreperuje jeden przedmiot. Drugi odłoży na jutro zapasową skrzynkę narzędziową.",
            "Две мастерские претендуют на один ящик. Первая сразу подлатает одну вещь. Вторая отложит запасной ящик с инструментами на завтра.");
        break;
    case FIELD_WEB_SIDE_AFS_LOCAL_OFFER:
        message = FW_TEXT("Only one bench is on the ledger. It can patch one worn item today.",
            "Ein Werkplatz steht auf der Liste. Dort lässt sich heute ein beschädigtes Stück ausbessern.",
            "Un seul établi figure au registre. Il peut réparer une pièce aujourd'hui.",
            "Na liście jest jedno stanowisko. Dziś można na nim podreperować jedną rzecz.",
            "В журнале один верстак. Сегодня на нём можно подлатать одну вещь.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        message = FW_TEXT("The foreman struck your supply credit off the ledger. Complete one repair on assignment in this sector and he will put it back.",
            "Der Werkstattleiter hat euren Materialkredit gestrichen. Schließt in diesem Sektor einen Reparaturauftrag ab. Dann trägt er euch wieder ein.",
            "Le chef a rayé votre crédit. Terminez une réparation en affectation dans ce secteur et il vous le rendra.",
            "Majster skreślił wasz kredyt. Dokończcie naprawę w tym sektorze w ramach przydziału, a wpisze was z powrotem.",
            "Мастер вычеркнул ваш кредит. Завершите ремонт по назначению в этом секторе, и он восстановит запись.");
        break;
    case FIELD_WEB_SIDE_AFS_INVENTORY:
        message = FW_TEXT("A merc on site can sign for the inventory. The supplies will be ready on the following day.",
            "Ein Söldner vor Ort kann den Bestand bestätigen. Das Material ist am Folgetag abholbereit.",
            "Un mercenaire sur place peut viser l'inventaire. Le matériel sera prêt le lendemain.",
            "Najemnik na miejscu może zatwierdzić spis. Sprzęt będzie gotowy następnego dnia.",
            "Наёмник на месте может подписать опись. Снаряжение будет готово на следующий день.");
        break;
    case FIELD_WEB_SIDE_AFS_BOOKED:
        message = FW_TEXT("The inventory is signed. One toolbox and one pair of wire cutters are on the list.",
            "Der Bestand ist bestätigt. Ein Werkzeugkasten und ein Seitenschneider stehen auf der Liste.",
            "L'inventaire est signé. Une caisse à outils et une pince coupante sont réservées.",
            "Spis podpisany. Odłożono skrzynkę narzędziową i obcinak.",
            "Опись подписана. Отложены ящик с инструментами и кусачки.");
        break;
    case FIELD_WEB_SIDE_AFS_PATCH:
        message = FW_TEXT("The bench can give one carried item up to ten points of condition, within its repair limit.",
            "Die Werkstatt kann den Zustand eines mitgebrachten Gegenstands um bis zu zehn Punkte verbessern. Die Reparaturgrenze gilt weiter.",
            "L'établi peut rendre jusqu'à dix points d'état à un objet porté, dans sa limite de réparation.",
            "Warsztat poprawi stan jednego niesionego przedmiotu o najwyżej dziesięć punktów, w granicach naprawy.",
            "Мастерская добавит до десяти очков состояния одной вещи в пределах её порога ремонта.");
        break;
    case FIELD_WEB_SIDE_AFS_REPLACE:
        message = FW_TEXT("One spare toolbox is reserved at this workshop.", "An diesem Werkplatz ist ein Ersatz-Werkzeugkasten reserviert.",
            "Une caisse à outils de rechange est réservée à cet atelier.", "Tu czeka zapasowa skrzynka narzędziowa.",
            "В этой мастерской отложен запасной ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_AFS_WORK:
        message = FW_TEXT("Assign a merc to Repair in this sector. The foreman is waiting for one item to reach its repair limit.",
            "Weist einem Söldner in diesem Sektor Reparatur zu. Der Werkstattleiter wartet darauf, dass ein Gegenstand seine Reparaturgrenze erreicht.",
            "Affectez un mercenaire à la réparation dans ce secteur. Le chef attend qu'un objet atteigne sa limite de réparation.",
            "Przydzielcie najemnika do naprawy w tym sektorze. Majster czeka, aż jeden przedmiot osiągnie swój limit naprawy.",
            "Назначьте наёмнику ремонт в этом секторе. Мастер ждёт, пока одна вещь достигнет порога ремонта.");
        break;
    case FIELD_WEB_SIDE_AFS_REOPENED:
        message = FW_TEXT("The completed repair is in the ledger. Your supply credit is back. A toolbox and wire cutters are reserved.",
            "Die fertige Reparatur steht im Buch. Euer Materialkredit gilt wieder. Werkzeugkasten und Seitenschneider sind reserviert.",
            "La réparation terminée figure au registre. Le crédit est rétabli. Caisse et pince sont réservées.",
            "Zakończona naprawa jest w rejestrze. Kredyt przywrócono. Skrzynka i obcinak czekają.",
            "Готовый ремонт в журнале. Кредит восстановлен. Ящик и кусачки отложены.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The foreman closed the job.", "Der Werkstattleiter hat den Auftrag abgehakt.",
            "Le chef a clos la fiche.", "Majster odhaczył zlecenie.", "Мастер закрыл заказ.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The workshop closed your request.", "Die Werkstatt hat eure Anfrage geschlossen.",
            "L'atelier a classé la demande.", "Warsztat zamknął zgłoszenie.", "Мастерская закрыла заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;

    CHAR16 text[128];
    const bool secure = known_surface_supply_stop(stop);
    const auto *on_hold = FW_TEXT("The workshop is waiting for the sector to be secured.", "Die Werkstatt wartet, bis der Sektor gesichert ist.",
        "L'atelier attend que le secteur soit sécurisé.", "Warsztat czeka na zabezpieczenie sektora.",
        "Мастерская ждёт, пока сектор станет безопасным.");
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const auto other = supply_location(stop, event.alternate_sector);
        swprintf(text, FW_TEXT("%c%u   Small repair now", "%c%u   Kleine Reparatur sofort",
            "%c%u   Petite réparation immédiate", "%c%u   Drobna naprawa od razu", "%c%u   Небольшой ремонт сейчас"),
            u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        if (secure) button(text, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        else line(text, 31, 154, 312, FONT12ARIAL, slate);
        swprintf(text, FW_TEXT("%c%u   Spare toolbox tomorrow", "%c%u   Ersatzwerkzeug morgen",
            "%c%u   Caisse de rechange demain", "%c%u   Zapasowe narzędzia jutro", "%c%u   Запасные инструменты завтра"),
            u'A' + other.y - 1, static_cast<unsigned>(other.x));
        if (known_surface_supply_stop(other)) button(text, 22, 188, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        else line(text, 31, 196, 312, FONT12ARIAL, slate);
        if (!secure || !known_surface_supply_stop(other)) line(on_hold, 22, 229, 430, FONT12ARIAL, ink);
    } else {
        swprintf(text, FW_TEXT("Workshop %c%u", "Werkstatt %c%u", "Atelier %c%u", "Warsztat %c%u", "Мастерская %c%u"),
            u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        line(text, 22, 137, 430, FONT12ARIAL, ink);
        if (!secure) line(on_hold, 22, 187, 430, FONT12ARIAL, ink);
        else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER || event.status == FIELD_WEB_SIDE_WITHHELD ||
                 event.status == FIELD_WEB_SIDE_AFS_LOCAL_OFFER) {
            const auto *label = event.status == FIELD_WEB_SIDE_REBUILD_OFFER ?
                FW_TEXT("Arrange an inventory check", "Bestandsprüfung vereinbaren", "Prévoir un contrôle",
                    "Umów sprawdzenie spisu", "Договориться о проверке") :
                event.status == FIELD_WEB_SIDE_WITHHELD ?
                FW_TEXT("Accept the repair order", "Reparaturauftrag annehmen", "Accepter la réparation",
                    "Przyjmij zlecenie naprawy", "Принять заказ на ремонт") :
                FW_TEXT("Book the small repair", "Kleine Reparatur vormerken", "Réserver la petite réparation",
                    "Zarezerwuj drobną naprawę", "Записаться на ремонт");
            button(label, 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        } else {
            if (event.day && event.status != FIELD_WEB_SIDE_AFS_PATCH) {
                swprintf(text, FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                    "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
                line(text, 22, 158, 430, FONT12ARIAL, ink);
            }
            if (!supply_recipient(stop) || event.status == FIELD_WEB_SIDE_AFS_WORK)
                button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                    "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
            else if (event.status == FIELD_WEB_SIDE_AFS_INVENTORY || event.status == FIELD_WEB_SIDE_AFS_PATCH) {
                const auto inventory = afs_workshop_inventory(stop);
                if (event.status == FIELD_WEB_SIDE_AFS_INVENTORY) {
                    swprintf(text, FW_TEXT("Toolkits %u   /   Worn items %u", "Werkzeugsets %u   /   Beschädigte Stücke %u",
                        "Caisses %u   /   Pièces abîmées %u", "Zestawy %u   /   Uszkodzone rzeczy %u",
                        "Наборы %u   /   Повреждённые вещи %u"), inventory.toolkits, inventory.worn);
                    line(text, 22, 158, 430, FONT12ARIAL, ink);
                    if (afs_workshop_evidence(stop))
                        button(FW_TEXT("Sign the inventory", "Bestand bestätigen", "Signer l'inventaire",
                            "Podpisz spis", "Подписать опись"), 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
                    else
                        line(FW_TEXT("Bring a usable toolkit to verify the inventory.", "Bringt brauchbares Werkzeug zur Bestandsprüfung mit.",
                            "Apportez des outils en état pour vérifier l'inventaire.", "Przynieście sprawne narzędzia do sprawdzenia spisu.",
                            "Принесите исправные инструменты для сверки."), 22, 192, 430, FONT12ARIAL, ink);
                } else if (inventory.item) {
                    const auto *name = ShortItemNames[inventory.item->usItem];
                    line(name, 22, 158, 260, FONT12ARIAL, ink);
                    SetFont(FONT12ARIAL);
                    SetFontShadow(NO_SHADOW);
                    SetFontForeground(ink);
                    SetFontBackground(FONT_MCOLOR_BLACK);
                    mprintf(px(285), py(158), u"%d%% > %d%%",
                            (*inventory.item)[inventory.index]->data.objectStatus, inventory.target);
                    SetFontShadow(DEFAULT_SHADOW);
                    button(FW_TEXT("Repair this item", "Dieses Stück ausbessern", "Réparer cet objet",
                        "Napraw ten przedmiot", "Отремонтировать вещь"), 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
                } else
                    line(FW_TEXT("Bring a worn, repairable item to the bench.", "Bringt ein beschädigtes, reparierbares Stück zur Werkbank.",
                        "Apportez un objet usé et réparable à l'établi.", "Przynieście zużyty przedmiot, który można naprawić.",
                        "Принесите к верстаку вещь, которую можно починить."), 22, 192, 430, FONT12ARIAL, ink);
            } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour()))
                button(FW_TEXT("Collect the workshop supplies", "Werkstattmaterial abholen", "Retirer le matériel",
                    "Odbierz sprzęt z warsztatu", "Забрать материалы"), 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    if (event.status != FIELD_WEB_SIDE_AFS_REOPENED) supply_decline_button();
}

constexpr auto *rr_broker_title = FW_TEXT("Local broker's desk", "Büro des Vermittlers",
    "Bureau du médiateur", "Biuro pośrednika", "Контора посредника");

void rr_broker_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(rr_broker_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("I can introduce your crew to a local supplier. Come by the desk so I can put a face to the name. Last week I introduced a crate to a dentist. Both were disappointed.",
            "Ich kann euch einem örtlichen Zulieferer vorstellen. Kommt am Schalter vorbei, damit ich zum Namen ein Gesicht habe. Letzte Woche habe ich eine Kiste einem Zahnarzt vorgestellt. Beide waren enttäuscht.",
            "Je peux vous présenter à un fournisseur. Passez me voir que je mette un visage sur votre nom. La semaine dernière, j'ai présenté une caisse à un dentiste. Tous deux ont été déçus.",
            "Mogę przedstawić was dostawcy. Wpadnijcie, żebym znał wasze twarze. W zeszłym tygodniu przedstawiłem skrzynię dentyście. Oboje byli rozczarowani.",
            "Я могу познакомить вас с местным поставщиком. Зайдите, чтобы я знал вас в лицо. На прошлой неделе я познакомил ящик с зубным врачом. Оба остались недовольны.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The stock clerk wants a usable first aid kit and offers a toolbox. The medic wants usable wire cutters and offers two first aid kits. You can pick either deal.",
            "Der Lagerverwalter bietet einen Werkzeugkasten für einen brauchbaren Verbandskasten. Der Sanitäter gibt zwei Verbandskästen für einen brauchbaren Seitenschneider. Ihr könnt euch für eines der Angebote entscheiden.",
            "Le magasinier offre une caisse à outils contre une trousse en état. Le soignant offre deux trousses contre une pince coupante en état. Choisissez l'un des deux échanges.",
            "Magazynier wymieni skrzynkę narzędziową na sprawną apteczkę. Sanitariusz da dwie apteczki za sprawny obcinak. Możecie wybrać jedną ofertę.",
            "Кладовщик отдаст ящик с инструментами за годную аптечку. Санитар даст две аптечки за исправные кусачки. Можете выбрать любую из двух сделок.");
        break;
    case FIELD_WEB_SIDE_RR_INTRODUCTION:
        message = FW_TEXT("Have a merc check in with the broker at the marked stop. The supplier will send the pickup note to your inbox.",
            "Ein Söldner muss sich am angegebenen Ort beim Vermittler melden. Die Abholnotiz vom Zulieferer kommt in euren Posteingang.",
            "Envoyez un mercenaire au rendez-vous avec le médiateur. Le fournisseur enverra la note de retrait dans votre boîte.",
            "Niech najemnik zamelduje się u pośrednika w podanym miejscu. Dostawca wyśle wam wiadomość o odbiorze.",
            "Пусть наёмник отметится у посредника в указанном месте. Поставщик пришлёт по почте записку о выдаче.");
        break;
    case FIELD_WEB_SIDE_RR_REGISTERED:
        message = FW_TEXT("The supplier knows your name now. One toolbox and one canteen are on the list.",
            "Der Zulieferer kennt jetzt euren Namen. Ein Werkzeugkasten und eine Feldflasche stehen auf der Liste.",
            "Le fournisseur connaît votre nom. Une caisse à outils et une gourde sont sur la liste.",
            "Dostawca zna już wasze nazwisko. Na liście są skrzynka narzędziowa i manierka.",
            "Поставщик уже знает ваше имя. В списке ящик с инструментами и фляга.");
        break;
    case FIELD_WEB_SIDE_RR_TOOL_TRADE:
        message = FW_TEXT("Bring one usable first aid kit to the stock clerk. He will trade it for a toolbox.",
            "Bringt dem Lagerverwalter einen brauchbaren Verbandskasten. Dafür bekommt ihr einen Werkzeugkasten.",
            "Apportez une trousse en état au magasinier. Il vous donnera une caisse à outils en échange.",
            "Przynieście sprawną apteczkę magazynierowi. Da wam za nią skrzynkę narzędziową.",
            "Принесите кладовщику годную аптечку. Он обменяет её на ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_RR_AID_TRADE:
        message = FW_TEXT("Bring one usable wire cutter to the medic. Two first aid kits are waiting.",
            "Bringt dem Sanitäter einen brauchbaren Seitenschneider. Zwei Verbandskästen liegen bereit.",
            "Apportez une pince coupante en état au soignant. Deux trousses vous attendent.",
            "Przynieście sprawny obcinak sanitariuszowi. Czekają na was dwie apteczki.",
            "Принесите санитару исправные кусачки. Для вас отложены две аптечки.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
    case FIELD_WEB_SIDE_RR_REFUSED:
        message = FW_TEXT("The broker withdrew his guarantee. The Admin has his reasons in writing.",
            "Der Vermittler hat seine Bürgschaft zurückgezogen. Seine Gründe hat er dem Forum-Admin geschrieben.",
            "Le médiateur a retiré sa garantie. L'admin connaît ses raisons par écrit.",
            "Pośrednik wycofał poręczenie. Admin dostał jego wyjaśnienie na piśmie.",
            "Посредник отозвал поручительство. Он письменно объяснил причины администратору.");
        break;
    case FIELD_WEB_SIDE_RR_DISPUTE:
    case FIELD_WEB_SIDE_RR_REFUSED_LOSS:
        message = FW_TEXT("The broker cancelled the pickup after your forum reply about casualties. The desk has closed the file.",
            "Nach eurer Forumsantwort über die Gefallenen hat der Vermittler die Abholung gestrichen. Die Akte ist geschlossen.",
            "Le médiateur a annulé le retrait après votre réponse sur les victimes. Le dossier est clos.",
            "Po odpowiedzi o poległych pośrednik odwołał odbiór. Sprawa jest zamknięta.",
            "После вашего ответа о погибших посредник отменил выдачу. Дело закрыто.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Supplies handed over. The desk crossed your order off its list.",
            "Vorräte übergeben. Am Schalter wurde eure Bestellung abgehakt.",
            "Matériel remis. La commande a été cochée au bureau.",
            "Zaopatrzenie wydane. W biurze odhaczono zamówienie.",
            "Припасы выданы. Заказ отмечен в ведомости.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The desk closed your request.", "Das Büro hat eure Anfrage geschlossen.",
            "Le bureau a classé votre demande.", "Biuro zamknęło zgłoszenie.", "Контора закрыла заявку.");
        break;
    default: return;
    }

    short_paragraph(message, 22, 65, 451, 72, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED ||
        event.status == FIELD_WEB_SIDE_WITHHELD || event.status >= FIELD_WEB_SIDE_RR_DISPUTE) return;

    CHAR16 text[104];
    const bool secure = known_surface_supply_stop(stop);
    const auto *on_hold = FW_TEXT("The desk is waiting for a secure sector.", "Das Büro wartet, bis der Sektor gesichert ist.",
        "Le bureau attend que le secteur soit sécurisé.", "Biuro czeka na zabezpieczenie sektora.",
        "Контора ждёт, пока сектор станет безопасным.");
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const auto other = supply_location(stop, event.alternate_sector);
        const bool other_secure = known_surface_supply_stop(other);
        swprintf(text, FW_TEXT("%c%u   Stock clerk", "%c%u   Lagerverwalter", "%c%u   Magasinier",
            "%c%u   Magazynier", "%c%u   Кладовщик"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
        if (secure) button(text, 22, 146, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        else line(text, 31, 154, 312, FONT12ARIAL, slate);
        swprintf(text, FW_TEXT("%c%u   Medic", "%c%u   Sanitäter", "%c%u   Soignant",
            "%c%u   Sanitariusz", "%c%u   Санитар"), u'A' + other.y - 1, static_cast<unsigned>(other.x));
        if (other_secure) button(text, 22, 188, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        else line(text, 31, 196, 312, FONT12ARIAL, slate);
        if (!secure || !other_secure) line(on_hold, 22, 229, 430, FONT12ARIAL, ink);
        button(FW_TEXT("Decline both offers", "Beide Angebote ablehnen", "Refuser les deux offres",
            "Odrzuć obie oferty", "Отклонить оба предложения"),
            22, 258, 240, 26, SUPPLY_DECLINE, 0, color(111, 63, 68));
        return;
    }

    swprintf(text, FW_TEXT("Meeting point %c%u", "Treffpunkt %c%u", "Rendez-vous %c%u",
        "Miejsce spotkania %c%u", "Место встречи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 137, 430, FONT12ARIAL, ink);
    if (!secure) line(on_hold, 22, 187, 430, FONT12ARIAL, ink);
    else if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER)
        button(FW_TEXT("Arrange the introduction", "Vermittlung vereinbaren", "Prévoir la présentation",
            "Umów przedstawienie", "Договориться о знакомстве"), 22, 158, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
    else {
        const bool intro = event.status == FIELD_WEB_SIDE_RR_INTRODUCTION;
        const bool trade = event.status == FIELD_WEB_SIDE_RR_TOOL_TRADE || event.status == FIELD_WEB_SIDE_RR_AID_TRADE;
        if (event.status == FIELD_WEB_SIDE_RR_REGISTERED) {
            swprintf(text, FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
            line(text, 22, 158, 430, FONT12ARIAL, ink);
        }
        if (!supply_recipient(stop))
            button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
                "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
        else if (trade && !campaign_supply_payment(stop, event.status).object)
            line(FW_TEXT("The team here needs the item listed above.", "Der Trupp vor Ort braucht den genannten Gegenstand.",
                "L'équipe sur place doit apporter l'objet indiqué.", "Oddział na miejscu musi mieć wskazany przedmiot.",
                "Отряду на месте нужен указанный предмет."), 22, 192, 430, FONT12ARIAL, ink);
        else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
            const auto *label = intro ?
                FW_TEXT("Check in with the broker", "Beim Vermittler melden", "Se présenter au médiateur",
                    "Zamelduj się u pośrednika", "Отметиться у посредника") :
                trade ? FW_TEXT("Make the exchange", "Tausch abschließen", "Faire l'échange", "Dokonaj wymiany", "Обменять") :
                FW_TEXT("Collect the supplies", "Vorräte abholen", "Retirer le matériel", "Odbierz zapasy", "Забрать припасы");
            button(label, 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
        }
    }
    supply_decline_button();
}

constexpr auto *bg_recovery_title = FW_TEXT("Recovery crew's ledger", "Liste des Bergungstrupps",
    "Registre de récupération", "Rejestr ekipy odzysku", "Журнал поисковой группы");

void bg_recovery_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(bg_recovery_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We read the after-action report. Starting tomorrow, we can bring one stack of tools and one of medical supplies to your team. It has to be in the open and reachable.",
            "Wir haben den Gefechtsbericht gelesen. Ab morgen bringen wir euch je einen Stapel Werkzeug und Sanitätsmaterial. Was wir holen, muss offen liegen und erreichbar sein.",
            "On a lu le compte rendu. Dès demain, on peut apporter un lot d'outils et un lot de matériel médical. Il faut que le matériel soit visible et accessible.",
            "Przeczytaliśmy meldunek. Od jutra możemy przynieść po jednym pakiecie narzędzi i środków medycznych. Muszą leżeć na widoku i w dostępnym miejscu.",
            "Мы прочли отчёт о бое. С завтрашнего дня можем принести по одной стопке инструментов и медикаментов. Они должны быть на виду и в доступном месте.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The list says 'tools, maybe' and something under a boot print. Could be medical. Pick one category and we'll bring a stack if we find it.",
            "Auf der Liste steht 'Werkzeug, vielleicht'. Unter dem Stiefelabdruck könnte 'Sanitätszeug' stehen. Wählt eine Kategorie. Wenn wir etwas finden, bringen wir einen Stapel.",
            "La liste dit 'outils, peut-être'. Sous l'empreinte de botte, c'est peut-être 'soins'. Choisissez une catégorie. On vous apportera un lot si on en trouve un.",
            "Na liście jest 'narzędzia, chyba'. Pod śladem buta może być 'medyczne'. Wybierzcie kategorię. Jak znajdziemy pakiet, przyniesiemy go.",
            "В списке 'инструменты, возможно'. Под следом сапога вроде бы 'медикаменты'. Выберите категорию. Принесём стопку, если найдём.");
        break;
    case FIELD_WEB_SIDE_BG_BOOKED:
    case FIELD_WEB_SIDE_BG_TOOLS:
    case FIELD_WEB_SIDE_BG_MEDICAL:
        message = FW_TEXT("We'll leave the recovered gear at the feet of a merc in the sector. If the gear is picked up before we get there, we'll leave the space empty.",
            "Wir legen die geborgene Ausrüstung einem Söldner im Sektor vor die Füße. Wenn sie vorher jemand mitnimmt, bleibt der Platz frei.",
            "On déposera le matériel aux pieds d'un mercenaire du secteur. Si quelqu'un l'a déjà ramassé, on laissera la place vide.",
            "Położymy odzyskany sprzęt pod nogami najemnika w tym sektorze. Jeśli ktoś go wcześniej zabierze, zostawimy puste miejsce.",
            "Положим найденное снаряжение у ног наёмника в секторе. Если его уже забрали, место останется пустым.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Receipt filed. Everything on it was moved to the team's position.",
            "Liste abgeheftet. Alles darauf wurde zum Trupp gebracht.",
            "Reçu classé. Tout ce qui y figure a été déposé auprès de l'équipe.",
            "Pokwitowanie złożone. Ujęty w nim sprzęt trafił na pozycję drużyny.",
            "Квитанция подшита. Всё указанное в ней доставлено к отряду.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The team declined the recovery.", "Der Trupp hat die Bergung abgelehnt.",
            "L'équipe a refusé la récupération.", "Drużyna zrezygnowała z odzysku.", "Отряд отказался от помощи.");
        break;
    case FIELD_WEB_SIDE_BG_DISPUTE:
    case FIELD_WEB_SIDE_BG_REFUSED_LOSS:
        message = FW_TEXT("The crew stopped the recovery after reading your reply about the dead. See the admin's mail.",
            "Der Bergungstrupp hat eure Antwort über die Gefallenen gelesen und den Auftrag eingestellt. Siehe Admin-Mail.",
            "L'équipe a arrêté la récupération après votre réponse sur les morts. Voyez le courriel de l'admin.",
            "Ekipa przerwała odzysk po waszej odpowiedzi o poległych. Zajrzyjcie do poczty od administratora.",
            "Группа прекратила работы после вашего ответа о погибших. Смотрите письмо администратора.");
        break;
    default:
        message = FW_TEXT("The crew turned this job down. The forum admin has their reason.",
            "Der Bergungstrupp hat abgesagt. Der Forum-Admin hat die Begründung.",
            "L'équipe a refusé la mission. L'admin du forum a reçu le motif.",
            "Ekipa odrzuciła zlecenie. Administrator forum zna powód.",
            "Группа отказалась от задания. Администратор форума знает причину.");
        break;
    }
    paragraph(message, 22, 65, 451, ink);
    CHAR16 text[104];
    swprintf(text, FW_TEXT("Reported sector %c%u", "Gemeldeter Sektor %c%u", "Secteur signalé %c%u",
        "Zgłoszony sektor %c%u", "Сектор по отчёту %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 129, 430, FONT12ARIAL, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED) {
        swprintf(text, FW_TEXT("Moved: tools %u   medical supplies %u", "Geborgen: Werkzeug %u   Sanitätsmaterial %u",
            "Récupérés : outils %u   matériel médical %u", "Odzyskano: narzędzia %u   środki medyczne %u",
            "Доставлено: инструменты %u   медикаменты %u"),
            static_cast<unsigned>(event.day & 0xff), static_cast<unsigned>(event.day >> 8));
        line(text, 22, 154, 430, FONT12ARIAL, ink);
        return;
    }
    if (!field_web_bg_may_withdraw(event.status)) return;
    supply_decline_button();
    if (!known_surface_supply_stop(stop)) {
        line(FW_TEXT("On hold until the sector is secure.", "Bergung wartet, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Odzysk czeka na zabezpieczenie sektora.",
            "Работы приостановлены, пока сектор опасен."), 22, 157, 430, FONT12ARIAL, ink);
        return;
    }
    if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER) {
        button(FW_TEXT("Book the recovery", "Bergung vormerken", "Réserver la récupération", "Zleć odzysk",
            "Запланировать работы"), 22, 157, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        return;
    }
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        button(FW_TEXT("Prioritize tools", "Werkzeug zuerst", "Priorité aux outils", "Najpierw narzędzia",
            "Сначала инструменты"), 22, 148, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        button(FW_TEXT("Prioritize medical supplies", "Sanitätsmaterial zuerst", "Priorité au matériel médical",
            "Najpierw środki medyczne", "Сначала медикаменты"), 22, 189, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        return;
    }

    const auto *recipient = supply_recipient(stop);
    if (!recipient) {
        button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
            "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
        return;
    }
    const auto inventory = bg_local_inventory(*recipient);
    if (event.status == FIELD_WEB_SIDE_BG_BOOKED) {
        swprintf(text, FW_TEXT("Reachable: tools %u   medical supplies %u", "Erreichbar: Werkzeug %u   Sanitätsmaterial %u",
            "Accessibles : outils %u   matériel médical %u", "Dostępne: narzędzia %u   środki medyczne %u",
            "Доступно: инструменты %u   медикаменты %u"), inventory.tools.count, inventory.medical.count);
    } else {
        const auto *priority = event.status == FIELD_WEB_SIDE_BG_TOOLS ?
            FW_TEXT("Priority: tools", "Vorrang: Werkzeug", "Priorité : outils", "Priorytet: narzędzia", "Приоритет: инструменты") :
            FW_TEXT("Priority: medical supplies", "Vorrang: Sanitätsmaterial", "Priorité : matériel médical",
                "Priorytet: środki medyczne", "Приоритет: медикаменты");
        swprintf(text, u"%s", priority);
    }
    line(text, 22, 155, 430, FONT12ARIAL, ink);
    if (!field_web_bg_ready(event, GetWorldDay())) {
        swprintf(text, FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
            "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
        line(text, 22, 185, 430, FONT12ARIAL, ink);
        return;
    }
    const bool ready = (event.status != FIELD_WEB_SIDE_BG_MEDICAL && inventory.tools.index >= 0) ||
        (event.status != FIELD_WEB_SIDE_BG_TOOLS && inventory.medical.index >= 0);
    if (ready)
        button(FW_TEXT("Bring the listed gear", "Ausrüstung zum Trupp bringen", "Apporter le matériel indiqué",
            "Przynieś wskazany sprzęt", "Принести снаряжение из списка"), 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
    else
        line(FW_TEXT("No reachable gear found.", "Keine Ausrüstung erreichbar.",
            "Aucun matériel accessible.", "Brak dostępnego sprzętu.",
            "Снаряжение недоступно."), 22, 192, 430, FONT12ARIAL, ink);
}

constexpr auto *fff_support_title = FW_TEXT("Volunteers' dispatch board", "Tafel der Freiwilligen",
    "Tableau des volontaires", "Tablica ochotników", "Доска добровольцев");

void fff_support_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(fff_support_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("The volunteers have a toolbox and a first aid kit. Sign for the run at the first stop. They can take the crate to a nearby sector you have already visited.",
            "Die Freiwilligen haben einen Werkzeugkasten und einen Verbandskasten. Bestätigt die Fahrt am Startort. Sie bringen die Kiste in einen Nachbarsektor, den ihr schon besucht habt.",
            "Les volontaires ont une caisse à outils et une trousse. Confirmez le départ sur place. Ils peuvent livrer dans un secteur voisin que vous avez déjà visité.",
            "Ochotnicy mają skrzynkę narzędziową i apteczkę. Potwierdźcie kurs na miejscu. Dowiozą skrzynię do sąsiedniego sektora, w którym już byliście.",
            "У добровольцев есть ящик с инструментами и аптечка. Подтвердите отправку на месте. Груз отвезут в соседний сектор, где вы уже побывали.");
        break;
    case FIELD_WEB_SIDE_FFF_DISPATCH:
        message = FW_TEXT("The driver will leave once a merc at the first stop signs the list. The delivery takes until the next day. Tell the driver which end of the crate says 'this side up'.",
            "Der Fahrer legt los, sobald ein Söldner am Startort die Liste abzeichnet. Die Lieferung dauert bis morgen. Zeigt ihm die Seite der Kiste, auf der 'Oben' steht.",
            "Le chauffeur part quand un mercenaire signe la liste au départ. La livraison prend jusqu'au lendemain. Montrez-lui le côté marqué 'haut'.",
            "Kierowca ruszy, gdy najemnik podpisze listę na miejscu. Dostawa dotrze nazajutrz. Pokażcie mu, po której stronie skrzyni napisano 'góra'.",
            "Водитель выезжает, когда наёмник на месте подписывает список. Груз прибудет завтра. Покажите ему, на какой стороне ящика написано 'верх'.");
        break;
    case FIELD_WEB_SIDE_FFF_TRANSPORT:
        message = FW_TEXT("The volunteers have the signed dispatch. Send a merc to the receiving point to collect the toolbox and the first aid kit.",
            "Die Fahrt ist bestätigt. Schickt einen Söldner zum Zielort. Dort liegen der Werkzeugkasten und der Verbandskasten zur Abholung bereit.",
            "Le départ est signé. Envoyez un mercenaire au point d'arrivée pour retirer la caisse à outils et la trousse.",
            "List przewozowy jest podpisany. Wyślijcie najemnika po skrzynkę narzędziową i apteczkę do punktu odbioru.",
            "Накладная подписана. Отправьте наёмника на пункт выдачи за ящиком с инструментами и аптечкой.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("One crate holds a toolbox and wire cutters. The other holds two first aid kits. You can have one. The volunteer with the pencil has already counted twice.",
            "In einer Kiste liegen Werkzeugkasten und Seitenschneider, in der anderen zwei Verbandskästen. Ihr bekommt eine Kiste. Der Freiwillige mit dem Bleistift hat zweimal nachgezählt.",
            "Une caisse contient des outils et une pince coupante, l'autre deux trousses. Vous pouvez prendre une caisse. Le volontaire au crayon a compté deux fois.",
            "W jednej skrzyni są narzędzia i szczypce, w drugiej dwie apteczki. Możecie wziąć jedną skrzynię. Ochotnik z ołówkiem liczył dwa razy.",
            "В одном ящике инструменты и кусачки, в другом две аптечки. Вам положен один ящик. Доброволец с карандашом уже пересчитал всё дважды.");
        break;
    case FIELD_WEB_SIDE_FFF_TOOLS:
    case FIELD_WEB_SIDE_FFF_MEDICAL:
        message = event.status == FIELD_WEB_SIDE_FFF_TOOLS ?
            FW_TEXT("The toolbox and wire cutters are ready for pickup.", "Werkzeugkasten und Seitenschneider sind abholbereit.",
                "La caisse à outils et la pince sont prêtes.", "Skrzynka narzędziowa i szczypce czekają.",
                "Ящик с инструментами и кусачки готовы к выдаче.") :
            FW_TEXT("The two first aid kits are ready for pickup.", "Die beiden Verbandskästen sind abholbereit.",
                "Les deux trousses sont prêtes.", "Dwie apteczki czekają.", "Две аптечки готовы к выдаче.");
        break;
    case FIELD_WEB_SIDE_FFF_REFUSED:
    case FIELD_WEB_SIDE_FFF_REFUSED_LOSS:
        message = FW_TEXT("The offer is on hold. Donate a usable first aid kit here or train local militia in a safe sector you've visited. See the admin's mail.",
            "Die Hilfe ruht. Spendet hier einen brauchbaren Verbandskasten oder bildet Miliz in einem besuchten, sicheren Sektor aus. Den Grund erklärt die Admin-Mail.",
            "L'aide est suspendue. Donnez une trousse en bon état ici ou formez la milice dans un secteur sûr déjà visité. L'admin explique le refus.",
            "Pomoc jest wstrzymana. Oddajcie tu sprawną apteczkę albo wyszkolcie milicję w odwiedzonym, bezpiecznym sektorze. Powód podaje administrator.",
            "Помощь приостановлена. Отдайте здесь исправную аптечку или обучите ополчение в посещённом безопасном секторе. Причина в письме администратора.");
        break;
    case FIELD_WEB_SIDE_FFF_REOPENED:
        message = FW_TEXT("The volunteers logged your help. They've offered to leave a canteen from the next day. Bring a merc to collect it.",
            "Die Freiwilligen haben eure Hilfe eingetragen. Ab morgen liegt eine Feldflasche bereit. Schickt einen Söldner zur Abholung.",
            "Les volontaires ont noté votre aide. Une gourde sera disponible dès demain. Envoyez un mercenaire la chercher.",
            "Ochotnicy odnotowali waszą pomoc. Od jutra można odebrać manierkę. Wyślijcie po nią najemnika.",
            "Добровольцы записали, что вы помогли. С завтрашнего дня можно забрать флягу. Пришлите за ней наёмника.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("The volunteers filed the pickup receipt.", "Die Freiwilligen haben den Abholbeleg abgeheftet.",
            "Les volontaires ont classé le reçu.", "Ochotnicy odłożyli pokwitowanie.", "Добровольцы подшили квитанцию о получении.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The team declined the arrangement.", "Der Trupp hat das Angebot abgelehnt.",
            "L'équipe a refusé l'offre.", "Drużyna odrzuciła ofertę.", "Отряд отказался от предложения.");
        break;
    default:
        message = FW_TEXT("The offer is suspended while the admin forwards the volunteers' note.",
            "Das Angebot ruht. Der Forum-Admin leitet die Nachricht der Freiwilligen weiter.",
            "L'offre est suspendue. L'admin transmet le message des volontaires.",
            "Oferta jest wstrzymana. Administrator przekazuje wiadomość ochotników.",
            "Предложение приостановлено. Администратор пересылает записку добровольцев.");
        break;
    }
    paragraph(message, 22, 65, 451, ink);
    const bool paired = field_web_side_pair(event.id, event.status) && event.sector != event.alternate_sector;
    const auto destination = supply_location(stop, event.alternate_sector);
    CHAR16 text[104];
    if (paired)
        swprintf(text, FW_TEXT("Route %c%u to %c%u", "Strecke %c%u nach %c%u", "Trajet de %c%u à %c%u",
            "Trasa z %c%u do %c%u", "Маршрут от %c%u до %c%u"),
            u'A' + stop.y - 1, static_cast<unsigned>(stop.x),
            u'A' + destination.y - 1, static_cast<unsigned>(destination.x));
    else
        swprintf(text, FW_TEXT("Meeting point %c%u", "Treffpunkt %c%u", "Rendez-vous %c%u",
            "Miejsce spotkania %c%u", "Место встречи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 131, 430, FONT12ARIAL, ink);

    auto closed = event;
    if (field_web_side_decline(&closed)) supply_decline_button();
    const bool refused = event.status == FIELD_WEB_SIDE_FFF_REFUSED || event.status == FIELD_WEB_SIDE_FFF_REFUSED_LOSS;
    if (!refused && !field_web_fff_may_withdraw(event.status) &&
        event.status != FIELD_WEB_SIDE_FFF_TRANSPORT && event.status != FIELD_WEB_SIDE_FFF_REOPENED) return;
    if (!known_surface_supply_stop(stop) || (paired && !known_ground_supply_route(stop, destination))) {
        line(FW_TEXT("On hold until the route is safe.", "Wartet auf eine sichere Strecke.",
            "En attente d'un trajet sûr.", "Oczekiwanie na bezpieczną trasę.", "Ожидаем безопасного пути."),
            22, 158, 430, FONT12ARIAL, ink);
        return;
    }
    if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER) {
        if (paired)
            button(FW_TEXT("Reserve the run", "Fahrt vormerken", "Réserver le trajet", "Zarezerwuj kurs",
                "Зарезервировать рейс"), 22, 157, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        else
            line(FW_TEXT("Visit a safe neighboring sector on a passable route.", "Besucht einen sicheren, begehbaren Nachbarsektor.",
                "Visitez un secteur voisin sûr et accessible.", "Odwiedźcie bezpieczny, dostępny sąsiedni sektor.",
                "Посетите доступный безопасный соседний сектор."), 22, 158, 430, FONT12ARIAL, ink);
        return;
    }
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        button(FW_TEXT("Tools crate", "Werkzeugkiste", "Caisse d'outils", "Skrzynia z narzędziami",
            "Ящик с инструментами"), 22, 148, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        button(FW_TEXT("Medical crate", "Sanitätskiste", "Caisse de soins", "Skrzynia medyczna",
            "Ящик с аптечками"), 22, 189, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        return;
    }
    if (!supply_recipient(stop))
        button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
            "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 185, 322, 30, SUPPLY_MAP, 0, teal);
    else if (refused) {
        if (sector_supply_payment(stop, FIRSTAIDKIT, &INVTYPE::firstaidkit).object)
            button(FW_TEXT("Donate a first aid kit", "Verbandskasten spenden", "Donner une trousse",
                "Oddaj apteczkę", "Передать аптечку"), 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
        else
            line(FW_TEXT("A usable first aid kit is needed here.", "Hier wird ein brauchbarer Verbandskasten gebraucht.",
                "Il faut une trousse en état.", "Potrzebna jest sprawna apteczka.", "Здесь нужна исправная аптечка."),
                22, 191, 430, FONT12ARIAL, ink);
    } else if (event.day && GetWorldDay() < event.day) {
        swprintf(text, FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
            "Dostępne od dnia %d", "Доступно с дня %d"), event.day);
        line(text, 22, 190, 430, FONT12ARIAL, ink);
    } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
        const auto *label = event.status == FIELD_WEB_SIDE_FFF_DISPATCH ?
            FW_TEXT("Sign and send the crate", "Fracht abzeichnen und losschicken", "Signer et expédier la caisse",
                "Podpisz i wyślij skrzynię", "Подписать накладную и отправить") :
            FW_TEXT("Collect the supplies", "Vorräte abholen", "Retirer le matériel",
                "Odbierz zapasy", "Забрать припасы");
        button(label, 22, 185, 322, 30, SUPPLY_COLLECT, 0, teal);
    }
}

constexpr auto *sr_return_title = FW_TEXT("Return desk ledger", "Liste der Rückkehrstelle",
    "Registre du bureau de retour", "Rejestr punktu powrotnego", "Журнал пункта возвращения");

constexpr auto *sa_shop_title = FW_TEXT("Shop counter in San Amaro", "Ladentheke in San Amaro",
    "Comptoir de San Amaro", "Sklep w San Amaro", "Прилавок Сан-Амаро");

void san_amaro_shop_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(sa_shop_title);
    const CHAR16 *note = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        note = FW_TEXT("I can put a toolbox and a first aid kit behind the counter tomorrow. Pick them up between nine and five. The cat won't sign for you.",
            "Morgen kann ich Werkzeug und einen Verbandskasten hinter die Theke legen. Abholung von neun bis fünf. Die Katze unterschreibt nicht für euch.",
            "Demain, je peux mettre une caisse à outils et une trousse de côté, de neuf à dix-sept heures. Le chat ne signera pas pour vous.",
            "Jutro mogę odłożyć skrzynkę narzędziową i apteczkę. Odbiór od dziewiątej do siedemnastej. Kot za was nie podpisze.",
            "Завтра отложу ящик с инструментами и аптечку. Забирайте с девяти до пяти. Кот за вас не распишется.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        note = FW_TEXT("The courier wrote the stock list on two receipts. Pick a report and confirm it with someone on the spot. One report is enough.",
            "Der Kurier hat den Bestand auf zwei Kassazettel verteilt. Wählt eine Meldung und bestätigt sie vor Ort. Eine reicht.",
            "Le coursier a noté le stock sur deux tickets. Choisissez un avis et faites-le vérifier sur place. Un seul suffit.",
            "Kurier rozpisał zapasy na dwóch paragonach. Wybierzcie zgłoszenie i potwierdźcie je na miejscu. Wystarczy jedno.",
            "Курьер записал остатки на двух чеках. Выберите сводку и подтвердите её на месте. Одной хватит.");
        break;
    case FIELD_WEB_SIDE_SA_CHECK:
        note = FW_TEXT("The courier is keeping your slip at the chosen stop. A merc on the ground can confirm the stock.",
            "Der Kurier wartet mit eurem Zettel am gewählten Treffpunkt. Ein Söldner vor Ort kann den Bestand bestätigen.",
            "Le coursier garde votre ticket au point choisi. Un mercenaire sur place peut confirmer le stock.",
            "Kurier trzyma wasz paragon w wybranym punkcie. Najemnik na miejscu może potwierdzić stan zapasów.",
            "Курьер держит ваш чек в выбранном пункте. Наёмник на месте может подтвердить остатки.");
        break;
    case FIELD_WEB_SIDE_SA_BOOKED:
    case FIELD_WEB_SIDE_SA_CONFIRMED:
    case FIELD_WEB_SIDE_SA_REBOOKED:
        note = FW_TEXT("Your name is on the parcel. The shop also put a name on the cat. The cat refuses to wear it.",
            "Euer Name steht auf dem Paket. Die Katze bekam auch ein Namensschild. Sie weigert sich, es zu tragen.",
            "Votre nom est sur le colis. Le chat a aussi reçu une étiquette. Il refuse de la porter.",
            "Wasze nazwisko jest na paczce. Kot też dostał plakietkę. Odmówił noszenia.",
            "Ваше имя на посылке. Коту тоже выдали табличку с именем. Носить её он отказался.");
        break;
    case FIELD_WEB_SIDE_SA_MISSED:
        note = FW_TEXT("The shop closed with nobody at the counter. Ask them to hold one item again. The original bundle has gone back on the shelf.",
            "Bei Ladenschluss war niemand von euch da. Ihr könnt einen Gegenstand neu vormerken. Das ursprüngliche Paket steht wieder im Regal.",
            "Personne de votre équipe n'est venu avant la fermeture. Faites remettre un article de côté. Le colis initial a regagné le rayon.",
            "Do zamknięcia nikt z was nie przyszedł. Możecie odłożyć jeden przedmiot. Pierwotna paczka wróciła na półkę.",
            "До закрытия никто из ваших не пришёл. Можно снова отложить один предмет. Прежний набор вернулся на полку.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        note = FW_TEXT("Picked up. The receipt is filed.", "Abgeholt. Der Beleg ist abgeheftet.",
            "Retiré. Le reçu est classé.", "Odebrano. Pokwitowanie odłożone.", "Выдано. Квитанция подшита.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        note = FW_TEXT("The team passed on the offer.", "Der Trupp hat abgelehnt.",
            "L'équipe a décliné l'offre.", "Oddział odrzucił ofertę.", "Отряд отказался от предложения.");
        break;
    default:
        note = FW_TEXT("The shop stopped putting stock aside on your word. Normal trade is open. Leave a usable canteen here to arrange a smaller pickup.",
            "Der Laden legt auf euer Wort hin nichts mehr zurück. Regulärer Handel ist möglich. Gebt hier eine brauchbare Feldflasche ab, um eine kleinere Abholung zu vereinbaren.",
            "Le magasin ne réserve plus sur votre seule parole. Le commerce reste ouvert. Déposez ici une gourde en bon état pour organiser un plus petit retrait.",
            "Sklep nie odkłada już towaru na słowo. Zwykły handel trwa. Zostawcie tutaj sprawną manierkę, by umówić mniejszy odbiór.",
            "Магазин больше не откладывает товар на слово. Обычная торговля продолжается. Оставьте здесь исправную флягу, чтобы договориться о малой выдаче.");
        break;
    }
    paragraph(note, 22, 65, 451, ink);
    auto declined = event;
    if (field_web_side_decline(&declined)) supply_decline_button();
    CHAR16 text[120];
    if (event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        const auto other = supply_location(stop, event.alternate_sector);
        const auto report = [&](const CampaignSupply &place, int y, FieldWebSideChoice choice) {
            if (!san_amaro_stop(place)) return;
            const auto *label = place.y == 14 ?
                FW_TEXT("N15  First aid stock", "N15  Verbandsvorrat", "N15  Trousses de secours",
                    "N15  Zapas apteczek", "N15  Аптечки") :
                FW_TEXT("O15  Toolbox stock", "O15  Werkzeugbestand", "O15  Caisses à outils",
                    "O15  Skrzynki narzędziowe", "O15  Ящики с инструментами");
            button(label, 22, y, 322, 30, SUPPLY_CHOOSE, choice, teal);
        };
        report(stop, 148, FIELD_WEB_SIDE_AGREE);
        if (event.sector != event.alternate_sector) report(other, 189, FIELD_WEB_SIDE_TRADE);
        return;
    }
    swprintf(text, FW_TEXT("Pickup point %c%u", "Abholort %c%u", "Retrait en %c%u",
        "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 131, 430, FONT12ARIAL, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;
    if (!san_amaro_stop(stop)) {
        line(FW_TEXT("On hold until the sector is secure.", "Die Ausgabe wartet, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Odbiór po zabezpieczeniu sektora.",
            "Выдача приостановлена, пока сектор опасен."), 22, 158, 430, FONT12ARIAL, ink);
        return;
    }
    if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER || event.status == FIELD_WEB_SIDE_SA_MISSED) {
        button(FW_TEXT("Book the pickup", "Abholung vormerken", "Réserver le retrait", "Zarezerwuj odbiór",
            "Зарезервировать выдачу"), 22, 148, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        return;
    }
    if (event.day) {
        swprintf(text, FW_TEXT("Day %d, 09:00 to 17:00", "Tag %d, 09:00 bis 17:00",
            "Jour %d, de 9 h à 17 h", "Dzień %d, od 9:00 do 17:00", "День %d, с 09:00 до 17:00"), event.day);
        line(text, 22, 158, 430, FONT12ARIAL, ink);
        if (event.status == FIELD_WEB_SIDE_SA_REBOOKED)
            line(FW_TEXT("The shop holds it from that day onward.", "Ab diesem Tag bleibt das Stück zurückgelegt.",
                "L'article reste réservé après cette date.", "Od tego dnia towar pozostaje odłożony.",
                "С этого дня товар остаётся в резерве."), 22, 176, 430, FONT12ARIAL, ink);
    }
    if (!supply_recipient(stop)) {
        button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
            "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
    } else if (event.status == FIELD_WEB_SIDE_SA_REFUSED) {
        if (sector_supply_payment(stop, CANTEEN, &INVTYPE::canteen).object)
            button(FW_TEXT("Leave a usable canteen", "Brauchbare Feldflasche abgeben", "Laisser une gourde en bon état",
                "Oddaj sprawną manierkę", "Оставить исправную флягу"), 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
    } else if (field_web_side_available(event, GetWorldDay(), GetWorldHour())) {
        const auto *label = event.status == FIELD_WEB_SIDE_SA_CHECK ?
            FW_TEXT("Confirm the stock report", "Bestandsmeldung bestätigen", "Confirmer le stock",
                "Potwierdź stan zapasów", "Подтвердить остатки") :
            FW_TEXT("Collect the parcel", "Paket abholen", "Retirer le colis", "Odbierz paczkę", "Забрать посылку");
        button(label, 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
    }
}

constexpr auto *critical_edge_dispatch_title = FW_TEXT("Critical Edge dispatch", "Nachschubstelle Critical Edge",
    "Ravitaillement Critical Edge", "Zaopatrzenie Critical Edge", "Снабжение Critical Edge");

void critical_edge_dispatch_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(critical_edge_dispatch_title);
    const CHAR16 *note;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        note = FW_TEXT("The pilot's route report is filed. After your casualty report we can reserve two first aid kits and a toolbox for tomorrow's shift.",
            "Der Streckenbericht des Piloten liegt vor. Nach eurer Verwundetenmeldung können wir zwei Verbandskästen und einen Werkzeugkasten für morgen zurücklegen.",
            "Le rapport du pilote est classé. Après le bilan de vos blessés, on peut réserver deux trousses et une caisse à outils pour demain.",
            "Meldunek pilota o trasie jest w aktach. Po raporcie o rannych możemy odłożyć dwie apteczki i skrzynkę narzędziową na jutro.",
            "Отчёт пилота о маршруте принят. По сводке о раненых отложим две аптечки и ящик с инструментами на завтра.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        note = FW_TEXT("The pilot marked the route. One first aid kit can go on the next shift. Tomorrow's full load has two kits and a toolbox. Choose one shipment.",
            "Der Pilot hat die Strecke gemeldet. In der nächsten Schicht ist ein Verbandskasten frei. Morgen gibt es zwei Kästen und einen Werkzeugkasten. Wählt eine Lieferung.",
            "Le pilote a indiqué la route. Une trousse part à la prochaine permanence. Demain, le colis contient deux trousses et une caisse à outils. Choisissez un envoi.",
            "Pilot wskazał trasę. Na najbliższej zmianie będzie jedna apteczka. Jutro będą dwie i skrzynka narzędziowa. Wybierzcie jedną dostawę.",
            "Пилот отметил маршрут. В ближайшую смену есть одна аптечка. Завтра будут две аптечки и ящик с инструментами. Выберите одну поставку.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        note = FW_TEXT("Your team is back on the standard list. The clerk can reserve one kit from the day after tomorrow.",
            "Euer Trupp steht wieder auf der regulären Liste. Die Nachschubstelle kann ab übermorgen einen Verbandskasten zurücklegen.",
            "Votre équipe repasse sur la liste normale. Le guichet peut mettre une trousse de côté à partir d'après-demain.",
            "Wracacie na zwykłą listę. Magazyn może odłożyć jedną apteczkę od pojutrza.",
            "Ваш отряд снова в общей очереди. Дежурный может отложить одну аптечку с послезавтра.");
        break;
    case FIELD_WEB_SIDE_CE_MISSED:
        note = FW_TEXT("The dispatch desk passed your slot to the next team and sent a note to the Forum Admin. You can request one kit on the standard list.",
            "Die Nachschubstelle hat euren Platz an den nächsten Trupp weitergegeben und dem Forum-Admin geschrieben. Ihr könnt einen Verbandskasten auf der regulären Liste vormerken.",
            "Le guichet a donné votre créneau à l'équipe suivante et a prévenu l'admin du forum. Vous pouvez réserver une trousse sur la liste normale.",
            "Wasz termin dostał następny oddział. Magazyn powiadomił administratora forum. Możecie zarezerwować jedną apteczkę na zwykłej liście.",
            "Ваше время передали следующему отряду и сообщили администратору форума. В общей очереди можно отложить одну аптечку.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        note = FW_TEXT("Collected. Receipt signed and filed.", "Abgeholt. Der Beleg ist unterschrieben und abgeheftet.",
            "Retiré. Reçu signé et classé.", "Odebrano. Pokwitowanie podpisano i odłożono.", "Выдано. Квитанция подписана и подшита.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        note = FW_TEXT("The shipment was declined.", "Der Trupp hat die Lieferung abgelehnt.",
            "L'envoi a été refusé.", "Dostawa została odrzucona.", "Отряд отказался от груза.");
        break;
    case FIELD_WEB_SIDE_CE_FULL:
        note = FW_TEXT("Reserved: two first aid kits and a toolbox.", "Vorgemerkt sind zwei Verbandskästen und ein Werkzeugkasten.",
            "Deux trousses et une caisse à outils sont réservées.", "Odłożono dwie apteczki i skrzynkę narzędziową.",
            "Отложены две аптечки и ящик с инструментами.");
        break;
    default:
        note = FW_TEXT("One first aid kit reserved.", "Ein Verbandskasten ist vorgemerkt.",
            "Une trousse est réservée.", "Odłożono jedną apteczkę.", "Отложена одна аптечка.");
        break;
    }
    paragraph(note, 22, 65, 451, ink);
    CHAR16 text[120];
    swprintf(text, FW_TEXT("Pickup point %c%u", "Abholort %c%u", "Retrait en %c%u",
        "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 130, 430, FONT12ARIAL, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;
    if (!known_surface_supply_stop(stop)) {
        paragraph(FW_TEXT("Pickup is suspended until the sector is secure.", "Die Ausgabe wartet, bis der Sektor gesichert ist.",
            "Le retrait est suspendu tant que le secteur est dangereux.", "Odbiór po zabezpieczeniu sektora.",
            "Выдача приостановлена, пока сектор опасен."), 22, 159, 430, ink);
        return;
    }
    auto declined = event;
    if (field_web_side_decline(&declined)) supply_decline_button();
    if (!event.day) {
        const bool smaller = event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_CE_MISSED;
        const auto *label = smaller ?
            FW_TEXT("Request a standard slot", "Regulären Termin anfragen", "Demander un créneau normal",
                "Poproś o zwykły termin", "Записаться в общую очередь") :
            FW_TEXT("Book the full load for tomorrow", "Volle Lieferung für morgen buchen", "Réserver le colis complet pour demain",
                "Zarezerwuj pełną dostawę na jutro", "Записать полный груз на завтра");
        button(label, 22, 157, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("Take one kit on the next shift", "Einen Kasten für die nächste Schicht buchen",
                "Réserver une trousse pour la prochaine permanence", "Zarezerwuj apteczkę na najbliższą zmianę",
                "Записать одну аптечку на ближайшую смену"), 22, 198, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        return;
    }
    const auto *date = event.status == FIELD_WEB_SIDE_CE_REBOOKED ?
        FW_TEXT("From day %d, 08:00 to 18:00", "Ab Tag %d, 08:00 bis 18:00", "Dès le jour %d, de 8 h à 18 h",
                "Od dnia %d, od 8:00 do 18:00", "С дня %d, с 08:00 до 18:00") :
        FW_TEXT("Day %d, 08:00 to 18:00", "Tag %d, 08:00 bis 18:00", "Jour %d, de 8 h à 18 h",
                "Dzień %d, od 8:00 do 18:00", "День %d, с 08:00 до 18:00");
    swprintf(text, date, event.day);
    line(text, 22, 158, 430, FONT12ARIAL, ink);
    if (!supply_recipient(stop))
        button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
            "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
    else if (field_web_side_available(event, GetWorldDay(), GetWorldHour()))
        button(FW_TEXT("Collect the shipment", "Lieferung abholen", "Retirer le colis", "Odbierz dostawę",
            "Забрать груз"), 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
}

constexpr auto *hard_to_die_recovery_title = FW_TEXT("Recovery desk", "Bergungsstelle",
    "Bureau de récupération", "Punkt odzysku", "Пункт снабжения");

void hard_to_die_recovery_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(hard_to_die_recovery_title);
    const CHAR16 *note;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        note = FW_TEXT("Jerry sent over your field report. We can put a toolbox and a first aid kit aside for tomorrow. The toolbox even closes.",
            "Jerry hat euren Feldbericht weitergegeben. Wir können für morgen einen Werkzeugkasten und einen Verbandskasten zurücklegen. Der Werkzeugkasten geht sogar zu.",
            "Jerry nous a transmis votre rapport. On peut garder une caisse à outils et une trousse pour demain. La caisse ferme, en plus.",
            "Jerry przekazał nam wasz meldunek. Na jutro odłożymy skrzynkę narzędziową i apteczkę. Skrzynka nawet się domyka.",
            "Джерри передал ваш рапорт. Отложим на завтра ящик с инструментами и аптечку. Ящик даже закрывается.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        note = FW_TEXT("One runner is free. Choose two first aid kits on the next shift or a toolbox tomorrow. He packed the bandages under the wrenches. That explains a lot.",
            "Wir haben einen Kurier frei. Wählt zwei Verbandskästen zur nächsten Schicht oder einen Werkzeugkasten für morgen. Er hat die Verbände unter die Schraubenschlüssel gepackt. Das erklärt einiges.",
            "On a un coursier de libre. Deux trousses à la prochaine permanence ou une caisse à outils demain. Il a rangé les pansements sous les clés. Ça explique bien des choses.",
            "Mamy wolnego gońca. Dwie apteczki na najbliższej zmianie albo skrzynka narzędziowa jutro. Bandaże wsadził pod klucze. Wiele to wyjaśnia.",
            "Есть свободный курьер. Две аптечки в ближайшую смену или ящик с инструментами завтра. Бинты он уложил под гаечные ключи. Многое объясняет.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        note = FW_TEXT("The crew is staying put. File a route from the neighboring sector, then have your team walk it in. We can spare a kit once someone has made the trip.",
            "Der Bergungstrupp bleibt vor Ort. Meldet eine Route aus dem Nachbarsektor und geht sie zu Fuß ab. Sobald euer Trupp angekommen ist, legen wir einen Verbandskasten zurück.",
            "L'équipe reste sur place. Déclarez un trajet depuis le secteur voisin et faites-le à pied. Une fois sur place, on vous réserve une trousse.",
            "Ekipa zostaje na miejscu. Zgłoście trasę z sąsiedniego sektora i przejdźcie ją pieszo. Po dotarciu odłożymy wam apteczkę.",
            "Бригада остаётся на месте. Заявите маршрут из соседнего сектора и пройдите его пешком. Когда доберётесь, отложим аптечку.");
        break;
    case FIELD_WEB_SIDE_HD_ROUTE:
        note = FW_TEXT("Route filed. Make the crossing on foot with your squad. The desk will confirm when you arrive.",
            "Route gemeldet. Überquert die Sektorgrenze mit eurem Trupp zu Fuß. Die Bergungsstelle bestätigt eure Ankunft.",
            "Trajet déclaré. Traversez à pied avec votre escouade. Le bureau confirmera votre arrivée.",
            "Trasa zgłoszona. Przejdźcie ją pieszo z oddziałem. Punkt potwierdzi wasze przybycie.",
            "Маршрут заявлен. Пройдите его пешком с отрядом. В пункте подтвердят прибытие.");
        break;
    case FIELD_WEB_SIDE_HD_FULL:
        note = FW_TEXT("Reserved. One toolbox and one first aid kit.", "Vorgemerkt sind ein Werkzeugkasten und ein Verbandskasten.",
            "Une caisse à outils et une trousse sont réservées.", "Odłożono skrzynkę narzędziową i apteczkę.",
            "Отложены ящик с инструментами и аптечка.");
        break;
    case FIELD_WEB_SIDE_HD_TOOLS:
        note = FW_TEXT("Reserved. One toolbox.", "Ein Werkzeugkasten ist vorgemerkt.", "Une caisse à outils est réservée.",
            "Odłożono skrzynkę narzędziową.", "Отложен ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_HD_MEDICAL:
        note = FW_TEXT("Reserved. Two first aid kits.", "Zwei Verbandskästen sind vorgemerkt.", "Deux trousses sont réservées.",
            "Odłożono dwie apteczki.", "Отложены две аптечки.");
        break;
    case FIELD_WEB_SIDE_HD_REBOOKED:
        note = FW_TEXT("Crossing confirmed. One first aid kit is reserved.", "Übergang bestätigt. Ein Verbandskasten ist vorgemerkt.",
            "Traversée confirmée. Une trousse est réservée.", "Przejście potwierdzone. Odłożono apteczkę.",
            "Переход подтверждён. Отложена аптечка.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        note = FW_TEXT("Collected. Receipt closed.", "Abgeholt. Der Vorgang ist abgeschlossen.",
            "Matériel retiré. Dossier clos.", "Odebrano sprzęt. Sprawa zamknięta.", "Груз выдан. Дело закрыто.");
        break;
    default:
        note = FW_TEXT("The crew closed this request.", "Der Bergungstrupp hat die Anfrage geschlossen.",
            "L'équipe a clos cette demande.", "Ekipa zamknęła zgłoszenie.", "Бригада закрыла заявку.");
        break;
    }
    paragraph(note, 22, 65, 451, ink);
    CHAR16 text[120];
    swprintf(text, FW_TEXT("Pickup point %c%u", "Abholort %c%u", "Retrait en %c%u",
        "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 130, 430, FONT12ARIAL, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;
    if (!known_surface_supply_stop(stop)) {
        paragraph(FW_TEXT("The crew is waiting until the sector is secure.", "Der Bergungstrupp wartet, bis der Sektor gesichert ist.",
            "L'équipe attend que le secteur soit sécurisé.", "Ekipa czeka na zabezpieczenie sektora.",
            "Бригада ждёт, пока сектор станет безопасным."), 22, 160, 430, ink);
        return;
    }
    supply_decline_button();
    if (event.status == FIELD_WEB_SIDE_WITHHELD || event.status == FIELD_WEB_SIDE_HD_ROUTE) {
        if (hard_to_die_route_known(stop, event.sector)) {
            const auto from = hard_to_die_route_start(event.sector);
            swprintf(text, FW_TEXT("On foot from %c%u to %c%u", "Zu Fuß von %c%u nach %c%u", "À pied de %c%u à %c%u",
                "Pieszo z %c%u do %c%u", "Пешком из %c%u в %c%u"), u'A' + SECTORY(from) - 1,
                static_cast<unsigned>(SECTORX(from)), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
            line(text, 22, 157, 430, FONT12ARIAL, ink);
            if (event.status == FIELD_WEB_SIDE_WITHHELD)
                button(FW_TEXT("File this route", "Diese Route melden", "Déclarer ce trajet",
                    "Zgłoś tę trasę", "Заявить этот маршрут"), 22, 188, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        } else {
            paragraph(FW_TEXT("Both ends of the route must be visited and secure.", "Beide Sektoren müssen besucht und gesichert sein.",
                "Il faut avoir visité et sécurisé les deux secteurs.", "Odwiedźcie i zabezpieczcie oba sektory.",
                "Нужно посетить и обезопасить оба сектора."), 22, 158, 430, ink);
        }
        return;
    }
    if (!event.day) {
        const auto *label = event.status == FIELD_WEB_SIDE_TRADE_OFFER ?
            FW_TEXT("Book the toolbox for tomorrow", "Werkzeugkasten für morgen buchen", "Réserver les outils pour demain",
                "Zarezerwuj narzędzia na jutro", "Записаться за инструментами") :
            FW_TEXT("Book both kits for tomorrow", "Beide Kästen für morgen buchen", "Réserver les deux caisses pour demain",
                "Zarezerwuj skrzynkę i apteczkę na jutro", "Записаться за обоими наборами");
        button(label, 22, 157, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("Take two first aid kits next shift", "Zwei Verbandskästen zur nächsten Schicht",
                "Deux trousses à la prochaine permanence", "Dwie apteczki na najbliższą zmianę",
                "Две аптечки в ближайшую смену"), 22, 198, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        return;
    }
    const auto *date = event.status == FIELD_WEB_SIDE_HD_REBOOKED ?
        FW_TEXT("From day %d, 09:00 to 17:00", "Ab Tag %d, 09:00 bis 17:00", "Dès le jour %d, de 9 h à 17 h",
                "Od dnia %d, od 9:00 do 17:00", "С дня %d, с 09:00 до 17:00") :
        FW_TEXT("Day %d, 09:00 to 17:00", "Tag %d, 09:00 bis 17:00", "Jour %d, de 9 h à 17 h",
                "Dzień %d, od 9:00 do 17:00", "День %d, с 09:00 до 17:00");
    swprintf(text, date, event.day);
    line(text, 22, 158, 430, FONT12ARIAL, ink);
    if (!supply_recipient(stop))
        button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
            "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
    else if (field_web_side_available(event, GetWorldDay(), GetWorldHour()))
        button(FW_TEXT("Collect supplies", "Vorräte abholen", "Retirer le matériel",
            "Odbierz zapasy", "Забрать груз"), 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
}

constexpr auto *rubicon_counter_title = FW_TEXT("Oskar's supply counter", "Oskars Ausgabestelle",
    "Le comptoir d'Oskar", "Punkt zaopatrzenia Oskara", "Склад Оскара");

void rubicon_counter_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(rubicon_counter_title);
    const CHAR16 *note;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        note = FW_TEXT("Oskar got word that you made it across. His contact can hold two first aid kits and a toolbox tomorrow afternoon. The box is locked. The key is included this time.",
            "Oskar hat gehört, dass ihr drüben angekommen seid. Sein Kontakt legt morgen Nachmittag zwei Verbandskästen und einen Werkzeugkasten zurück. Der Kasten ist versperrt. Der Schlüssel ist diesmal dabei.",
            "Oskar sait que vous avez traversé. Son contact réserve deux trousses et une caisse à outils pour demain après-midi. La caisse est fermée. Cette fois, la clé est fournie.",
            "Oskar wie, że przeszliście. Jego kontakt odłoży jutro po południu dwie apteczki i skrzynkę narzędziową. Skrzynka jest zamknięta. Tym razem dają też klucz.",
            "Оскар знает, что вы добрались. Его человек отложит на завтра две аптечки и ящик с инструментами. Ящик заперт. На этот раз ключ в комплекте.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        note = FW_TEXT("Oskar's contact has one kit on the morning shift. Tomorrow afternoon there'll be two kits and a toolbox. The runner can carry either. His back is very particular.",
            "Bei Oskars Kontakt ist in der Frühschicht ein Verbandskasten frei. Morgen Nachmittag gibt es zwei Kästen und Werkzeug. Der Kurier nimmt eine Lieferung mit. Sein Rücken hat da ein Mitspracherecht.",
            "Le contact d'Oskar a une trousse pour le matin. Demain après-midi, il aura deux trousses et une caisse à outils. Le coursier prend un seul colis. Son dos y tient.",
            "Kontakt Oskara ma jedną apteczkę na rano. Jutro po południu będą dwie i skrzynka narzędziowa. Goniec weźmie jedną paczkę. Plecy mu na więcej nie pozwalają.",
            "У человека Оскара утром есть одна аптечка. Завтра после обеда будут две и ящик с инструментами. Курьер возьмёт один груз. Так решила его спина.");
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        note = FW_TEXT("The advance is off. Deliver one working toolbox here and the contact will reserve two first aid kits from tomorrow afternoon. The tools stay with the counter.",
            "Der Vorschuss ist gestrichen. Gebt hier einen brauchbaren Werkzeugkasten ab. Dafür legt der Kontakt ab morgen Nachmittag zwei Verbandskästen zurück. Das Werkzeug bleibt bei der Ausgabestelle.",
            "L'avance est annulée. Déposez ici une caisse à outils en état. Le contact réservera deux trousses dès demain après-midi. Les outils restent au comptoir.",
            "Zaliczka przepadła. Oddajcie tu sprawną skrzynkę narzędziową. Kontakt odłoży dwie apteczki od jutra po południu. Narzędzia zostają w punkcie.",
            "Аванса не будет. Сдайте здесь исправный ящик с инструментами. Со второй половины завтрашнего дня для вас будут две аптечки. Инструменты останутся на складе.");
        break;
    case FIELD_WEB_SIDE_RUBICON_EARLY:
        note = FW_TEXT("Reserved. One first aid kit on the morning shift.", "Vorgemerkt ist ein Verbandskasten für die Frühschicht.",
            "Une trousse est réservée pour le matin.", "Odłożono apteczkę na rano.", "На утро отложена одна аптечка.");
        break;
    case FIELD_WEB_SIDE_RUBICON_FULL:
        note = FW_TEXT("Reserved. Two first aid kits and a toolbox.", "Vorgemerkt sind zwei Verbandskästen und ein Werkzeugkasten.",
            "Deux trousses et une caisse à outils sont réservées.", "Odłożono dwie apteczki i skrzynkę narzędziową.",
            "Отложены две аптечки и ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_RUBICON_REPAID:
        note = FW_TEXT("Toolbox received. Two first aid kits are on the list.", "Werkzeugkasten erhalten. Zwei Verbandskästen sind vorgemerkt.",
            "Outils reçus. Deux trousses sont réservées.", "Narzędzia przyjęte. Odłożono dwie apteczki.",
            "Инструменты приняты. Отложены две аптечки.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        note = FW_TEXT("Picked up. Oskar has your receipt.", "Abgeholt. Oskar hat euren Beleg.",
            "Colis retiré. Oskar a votre reçu.", "Odebrano. Pokwitowanie ma Oskar.", "Груз выдан. Расписка у Оскара.");
        break;
    default:
        note = FW_TEXT("The counter closed this request.", "Die Ausgabestelle hat die Anfrage geschlossen.",
            "Le comptoir a clos la demande.", "Punkt zamknął zgłoszenie.", "Заявка на складе закрыта.");
        break;
    }
    paragraph(note, 22, 65, 451, ink);
    CHAR16 text[120];
    swprintf(text, FW_TEXT("Pickup point %c%u", "Abholort %c%u", "Retrait en %c%u",
        "Punkt odbioru %c%u", "Пункт выдачи %c%u"), u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 130, 430, FONT12ARIAL, ink);
    if (event.status == FIELD_WEB_SIDE_SETTLED || event.status == FIELD_WEB_SIDE_DECLINED) return;
    if (!known_surface_supply_stop(stop)) {
        paragraph(FW_TEXT("The counter is closed until the sector is secure.", "Die Ausgabe bleibt geschlossen, bis der Sektor gesichert ist.",
            "Le comptoir reste fermé tant que le secteur est dangereux.", "Punkt jest zamknięty do czasu zabezpieczenia sektora.",
            "Склад закрыт, пока сектор опасен."), 22, 158, 430, ink);
        return;
    }

    auto declined = event;
    if (field_web_side_decline(&declined)) supply_decline_button();
    const auto *map_label = FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
        "Pokaż sektor na mapie", "Показать сектор на карте");
    if (event.status == FIELD_WEB_SIDE_WITHHELD) {
        if (!supply_recipient(stop))
            button(map_label, 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        else if (sector_supply_payment(stop, TOOLKIT, &INVTYPE::toolkit).object)
            button(FW_TEXT("Hand over a toolbox", "Werkzeugkasten abgeben", "Déposer une caisse à outils",
                "Oddaj skrzynkę narzędziową", "Сдать ящик с инструментами"), 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
        else
            paragraph(FW_TEXT("Bring a working toolbox in a merc's inventory.", "Bringt einen brauchbaren Werkzeugkasten im Inventar mit.",
                "Apportez une caisse à outils en état dans l'inventaire d'un mercenaire.", "Przynieście sprawną skrzynkę narzędziową w ekwipunku najemnika.",
                "Пусть наёмник принесёт исправный ящик с инструментами."), 22, 158, 430, ink);
        return;
    }

    const auto *morning = FW_TEXT("Day %u, 08:00 to 12:00", "Tag %u, 08:00 bis 12:00", "Jour %u, de 8 h à 12 h",
        "Dzień %u, od 8:00 do 12:00", "День %u, с 08:00 до 12:00");
    const auto *afternoon = FW_TEXT("Day %u, 13:00 to 18:00", "Tag %u, 13:00 bis 18:00", "Jour %u, de 13 h à 18 h",
        "Dzień %u, od 13:00 do 18:00", "День %u, с 13:00 до 18:00");
    if (!event.day) {
        const auto day = GetWorldDay();
        if (day >= UINT16_MAX) return;
        const bool trade = event.status == FIELD_WEB_SIDE_TRADE_OFFER;
        if (trade) {
            swprintf(text, morning, day + (GetWorldHour() >= FIELD_WEB_RUBICON_EARLY_CLOSE));
            line(text, 22, 153, 430, FONT12ARIAL, ink);
            button(FW_TEXT("Book one first aid kit", "Einen Verbandskasten buchen", "Réserver une trousse de secours",
                "Zarezerwuj jedną apteczkę", "Записаться за одной аптечкой"), 22, 168, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        }
        swprintf(text, afternoon, day + 1);
        const int row = trade ? 209 : 153;
        line(text, 22, row, 430, FONT12ARIAL, ink);
        button(FW_TEXT("Book the full shipment", "Volle Lieferung buchen", "Réserver le colis complet",
            "Zarezerwuj całą dostawę", "Записаться за полным грузом"), 22, row + 15, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        return;
    }

    const auto *date = event.status == FIELD_WEB_SIDE_RUBICON_EARLY ? morning :
        event.status == FIELD_WEB_SIDE_RUBICON_REPAID ?
        FW_TEXT("From day %u, 13:00 to 18:00", "Ab Tag %u, 13:00 bis 18:00", "Dès le jour %u, de 13 h à 18 h",
                "Od dnia %u, od 13:00 do 18:00", "С дня %u, с 13:00 до 18:00") : afternoon;
    swprintf(text, date, static_cast<unsigned>(event.day));
    line(text, 22, 158, 430, FONT12ARIAL, ink);
    if (!supply_recipient(stop))
        button(map_label, 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
    else if (field_web_side_available(event, GetWorldDay(), GetWorldHour()))
        button(FW_TEXT("Collect supplies", "Vorräte abholen", "Retirer le matériel",
            "Odbierz zapasy", "Забрать груз"), 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
}

void sr_return_detail(const CampaignSupply &stop, FieldWebSideEvent event)
{
    supply_page_background(sr_return_title);
    const CHAR16 *message = nullptr;
    switch (event.status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        message = FW_TEXT("We received word that the job is done. We'll put aside a toolbox and a first aid kit. Tomorrow, between eight and four, someone will actually be at the desk.",
            "Der Auftrag ist als erledigt gemeldet. Wir legen einen Werkzeugkasten und einen Verbandskasten zurück. Morgen von acht bis vier sitzt tatsächlich jemand am Schalter.",
            "Votre mission est terminée. On réserve une caisse à outils et une trousse. Demain, de huit à seize heures, il y aura vraiment quelqu'un au guichet.",
            "Mamy potwierdzenie wykonania zadania. Odłożymy skrzynkę narzędziową i apteczkę. Jutro od ósmej do szesnastej naprawdę ktoś będzie przy okienku.",
            "Мы получили подтверждение, что дело сделано. Отложим ящик с инструментами и аптечку. Завтра с восьми до шестнадцати за стойкой и правда кто-то будет.");
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        message = FW_TEXT("The desk owes you a favor for the last job. Call it in for one first aid kit now, or keep it on the books for a toolbox and a first aid kit tomorrow.",
            "Für den letzten Einsatz schulden wir euch einen Gefallen. Löst ihn jetzt für einen Verbandskasten ein. Wenn ihr bis morgen wartet, gibt es dazu einen Werkzeugkasten.",
            "Pour la dernière mission, on vous doit un service. Demandez une trousse maintenant ou attendez demain pour recevoir aussi une caisse à outils.",
            "Za ostatnie zadanie jesteśmy wam winni przysługę. Możecie dostać apteczkę teraz albo zaczekać do jutra i dostać też skrzynkę narzędziową.",
            "За последнее дело мы у вас в долгу. Можете забрать аптечку сейчас или подождать до завтра и получить ещё ящик с инструментами.");
        break;
    case FIELD_WEB_SIDE_SR_WINDOW:
        message = FW_TEXT("Toolbox and first aid kit reserved. Pickup is from 08:00 to before 16:00 on the posted day. After four the storeroom gets its shelf back.",
            "Werkzeugkasten und Verbandskasten sind vorgemerkt. Abholung am angegebenen Tag von 08:00 bis vor 16:00 Uhr. Ab vier braucht das Lager sein Regal zurück.",
            "La caisse et la trousse sont réservées. Retrait de 8 h à 16 h le jour indiqué. À seize heures, le magasin récupère son étagère.",
            "Skrzynka i apteczka są odłożone na podany dzień, od 8.00 do 16.00. Po szesnastej magazyn odzyskuje półkę.",
            "Ящик и аптечка отложены на указанный день, с 08:00 до 16:00. В четыре кладовщик заберёт свою полку обратно.");
        break;
    case FIELD_WEB_SIDE_SR_EARLY:
        message = FW_TEXT("The favor is marked used. One first aid kit is ready.", "Der Gefallen ist eingelöst. Ein Verbandskasten liegt bereit.",
            "Le service est rendu. Une trousse vous attend.", "Przysługa zapisana. Apteczka czeka.",
            "Долг погашен. Одна аптечка ждёт выдачи.");
        break;
    case FIELD_WEB_SIDE_SR_MISSED:
        message = FW_TEXT("The pickup window closed. Make a fresh agreement for one kit in two days, or hand over a usable canteen here and restore the full parcel for tomorrow.",
            "Die Abholfrist ist vorbei. Vereinbart einen Kasten in zwei Tagen oder gebt hier eine brauchbare Feldflasche ab. Dann gibt es morgen das ganze Paket.",
            "Le délai est passé. Convenez d'une trousse dans deux jours ou donnez ici une gourde en bon état pour retrouver le colis complet demain.",
            "Termin odbioru minął. Umówcie apteczkę za dwa dni albo oddajcie tu sprawną manierkę, żeby jutro dostać pełną paczkę.",
            "Срок выдачи прошёл. Договоритесь об аптечке через два дня или отдайте здесь исправную флягу и завтра заберите полный набор.");
        break;
    case FIELD_WEB_SIDE_SR_REFUSED:
    case FIELD_WEB_SIDE_SR_REFUSED_LOSS:
        message = FW_TEXT("The desk withdrew its original terms. Start again with one kit in two days, or give a usable canteen here to restore the full parcel for tomorrow.",
            "Die Rückkehrstelle hat ihr Angebot zurückgezogen. Vereinbart einen Kasten in zwei Tagen oder gebt hier eine brauchbare Feldflasche ab. Dann gibt es morgen das ganze Paket.",
            "Le bureau a retiré son offre. Demandez une trousse dans deux jours ou donnez ici une gourde en bon état pour retrouver le colis complet demain.",
            "Punkt wycofał ofertę. Umówcie apteczkę za dwa dni albo oddajcie tu sprawną manierkę, żeby jutro dostać pełną paczkę.",
            "Пункт отозвал предложение. Договоритесь об аптечке через два дня или отдайте здесь исправную флягу и завтра заберите полный набор.");
        break;
    case FIELD_WEB_SIDE_SR_NEW_TERMS:
        message = FW_TEXT("A fresh agreement is on file for one first aid kit.", "Die neue Vereinbarung über einen Verbandskasten ist eingetragen.",
            "Le nouvel accord prévoit une trousse.", "Nowa umowa obejmuje jedną apteczkę.",
            "Новое соглашение на одну аптечку записано.");
        break;
    case FIELD_WEB_SIDE_SR_REPAID:
        message = FW_TEXT("The desk entered your canteen on the return slip. The toolbox and first aid kit are reserved again.",
            "Die Feldflasche steht auf dem Rückgabeschein. Werkzeugkasten und Verbandskasten sind wieder vorgemerkt.",
            "La gourde figure sur le reçu. La caisse et la trousse sont à nouveau réservées.",
            "Manierka jest na pokwitowaniu. Skrzynka i apteczka znów odłożone.",
            "Фляга записана в квитанции. Ящик и аптечка снова отложены.");
        break;
    case FIELD_WEB_SIDE_SETTLED:
        message = FW_TEXT("Pickup completed. The desk has filed the receipt.", "Abgeholt. Die Rückkehrstelle hat den Beleg abgeheftet.",
            "Retrait effectué. Le bureau a classé le reçu.", "Odbiór zakończony. Punkt odłożył pokwitowanie.",
            "Выдача завершена. Квитанция подшита.");
        break;
    case FIELD_WEB_SIDE_DECLINED:
        message = FW_TEXT("The team declined the arrangement.", "Der Trupp hat das Angebot abgelehnt.",
            "L'équipe a refusé l'offre.", "Drużyna odrzuciła ofertę.", "Отряд отказался от предложения.");
        break;
    default:
        message = FW_TEXT("The desk is holding the parcel. The forum admin will forward the reason.",
            "Die Rückkehrstelle hält das Paket zurück. Der Forum-Admin leitet den Grund weiter.",
            "Le bureau retient le colis. L'admin du forum vous en expliquera la raison.",
            "Punkt wstrzymał paczkę. Administrator przekaże powód.",
            "Пункт задержал посылку. Администратор форума передаст причину.");
        break;
    }
    paragraph(message, 22, 65, 451, ink);
    CHAR16 text[104];
    swprintf(text, FW_TEXT("Pickup point %c%u", "Abholort %c%u", "Retrait en %c%u", "Punkt odbioru %c%u", "Пункт выдачи %c%u"),
        u'A' + stop.y - 1, static_cast<unsigned>(stop.x));
    line(text, 22, 131, 430, FONT12ARIAL, ink);

    auto closed = event;
    if (field_web_side_decline(&closed)) supply_decline_button();
    const bool terms = field_web_sr_needs_terms(event.status);
    if (!terms && !field_web_sr_may_withdraw(event.status) &&
        event.status != FIELD_WEB_SIDE_SR_REPAID && event.status != FIELD_WEB_SIDE_SR_NEW_TERMS) return;
    if (!known_surface_supply_stop(stop)) {
        line(FW_TEXT("On hold until the sector is secure.", "Die Ausgabe wartet, bis der Sektor gesichert ist.",
            "En attente de sécurisation du secteur.", "Odbiór po zabezpieczeniu sektora.",
            "Выдача приостановлена, пока сектор опасен."), 22, 158, 430, FONT12ARIAL, ink);
        return;
    }
    if (event.status == FIELD_WEB_SIDE_REBUILD_OFFER || event.status == FIELD_WEB_SIDE_TRADE_OFFER) {
        button(FW_TEXT("Book the full parcel", "Ganzes Paket vormerken", "Réserver le colis complet",
            "Zarezerwuj pełną paczkę", "Зарезервировать полный набор"), 22, 148, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (event.status == FIELD_WEB_SIDE_TRADE_OFFER)
            button(FW_TEXT("Use the favor for a kit now", "Gefallen sofort für einen Kasten einlösen", "Demander une trousse maintenant",
                "Wykorzystaj przysługę na apteczkę", "Получить аптечку в счёт долга"), 22, 189, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_TRADE, teal);
        return;
    }
    const auto *recipient = supply_recipient(stop);
    if (terms) {
        button(FW_TEXT("Make a new agreement", "Neue Vereinbarung treffen", "Conclure un nouvel accord",
            "Zawrzyj nową umowę", "Заключить новое соглашение"), 22, 148, 322, 30, SUPPLY_CHOOSE, FIELD_WEB_SIDE_AGREE, teal);
        if (recipient && sector_supply_payment(stop, CANTEEN, &INVTYPE::canteen).object)
            button(FW_TEXT("Give a canteen to restore the parcel", "Feldflasche für das ganze Paket abgeben", "Donner une gourde pour le colis",
                "Oddaj manierkę za pełną paczkę", "Обменять флягу на полный набор"), 22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
        else if (recipient)
            line(FW_TEXT("A usable canteen is needed here.", "Hier wird eine brauchbare Feldflasche gebraucht.",
                "Il faut une gourde en état.", "Potrzebna jest sprawna manierka.", "Здесь нужна исправная фляга."),
                22, 195, 430, FONT12ARIAL, ink);
    }
    if (!recipient) {
        button(FW_TEXT("Show sector on the map", "Sektor auf der Karte zeigen", "Voir le secteur sur la carte",
            "Pokaż sektor na mapie", "Показать сектор на карте"), 22, 189, 322, 30, SUPPLY_MAP, 0, teal);
        return;
    }
    if (terms) return;
    if (event.status == FIELD_WEB_SIDE_SR_WINDOW || GetWorldDay() < event.day) {
        const auto *format = event.status == FIELD_WEB_SIDE_SR_WINDOW ?
            FW_TEXT("Day %d, 08:00 to before 16:00", "Tag %d, 08:00 bis vor 16:00 Uhr", "Jour %d, de 8 h à 16 h",
                "Dzień %d, od 8.00 do 16.00", "День %d, с 08:00 до 16:00") :
            FW_TEXT("Available from day %d", "Verfügbar ab Tag %d", "Disponible à partir du jour %d",
                "Dostępne od dnia %d", "Доступно с дня %d");
        swprintf(text, format, event.day);
        line(text, 22, 158, 430, FONT12ARIAL, ink);
    }
    if (field_web_side_available(event, GetWorldDay(), GetWorldHour()))
        button(FW_TEXT("Collect the parcel", "Paket abholen", "Retirer le colis", "Odbierz paczkę", "Забрать посылку"),
            22, 189, 322, 30, SUPPLY_COLLECT, 0, teal);
}

void militia_fund_material(FieldWebMilitia event, uint32_t now)
{
    const auto closes = field_web_militia_closes(event);
    if (event.appeal == FIELD_WEB_MILITIA_COLLECTED) {
        line(FW_TEXT("Delivery collected", "Lieferung abgeholt", "Livraison récupérée", "Dostawa odebrana", "Поставка получена"),
             22, 276, 322, FONT12ARIAL, ink);
    } else if (event.appeal == FIELD_WEB_MILITIA_EXPIRED || (closes && now >= closes)) {
        line(FW_TEXT("Collection closed", "Ausgabe geschlossen", "Remise terminée", "Odbiór zamknięty", "Выдача завершена"),
             22, 276, 322, FONT12ARIAL, ink);
    } else if (event.appeal == FIELD_WEB_MILITIA_POSTED) {
        const auto count = field_web_militia_material(event, now);
        if (count && local_paid_militia_course(event.mobile_appeal)) {
            button(FW_TEXT("Collect the first-aid supplies", "Verbandsmaterial abholen", "Retirer les trousses",
                        "Odbierz apteczki", "Забрать аптечки"), 22, 268, 322, 30, MILITIA_COLLECT, 0, teal);
        } else {
            CHAR16 date[48], status[160];
            forum_date(date, field_web_militia_ready(event));
            swprintf(status, FW_TEXT("Collection from %s during the course", "Ausgabe ab %s bei laufendem Lehrgang",
                "Remise à partir de %s pendant le cours", "Odbiór od %s w czasie szkolenia", "Выдача с %s во время занятий"), date);
            paragraph(status, 22, 266, 322, ink);
        }
    } else if (fundraiser.active && any_local_paid_militia_course()) {
        button(FW_TEXT("Open the appeal on the forum", "Zum Materialaufruf im Forum", "Appel sur le forum",
                    "Otwórz apel na forum", "Открыть объявление на форуме"), 22, 268, 322, 30, MILITIA_APPEAL, 0, teal);
    }
}

void militia_pledge()
{
    const UINT32 trim = color(148, 88, 88);
    fund_page_backing(trim);
    line(FW_TEXT("Militia training arrangements", "Ausbildungsabsprachen der Miliz", "Organisation de la formation",
                 "Ustalenia szkolenia milicji", "Подготовка ополчения"), 22, 23, 423, FONT16ARIAL, ink);
    if (!local_militia_training_site() && !any_local_paid_militia_course()) {
        paragraph(FW_TEXT("Open this page in a secure sector where your team can train militia.",
                 "Öffne diese Seite in einem gesicherten Sektor, in dem dein Team Miliz ausbilden kann.",
                 "Ouvrez cette page dans un secteur sécurisé où votre équipe peut former la milice.",
                 "Otwórz tę stronę w bezpiecznym sektorze, gdzie drużyna może szkolić milicję.",
                 "Откройте страницу в безопасном секторе, где отряд может обучать ополчение."),
                 22, 86, 453, ink);
        return;
    }

    CHAR16 location[12];
    sector_text(location, gWorldSectorX, gWorldSectorY);
    line(location, 22, 54, 445, FONT12ARIAL, ink);
    auto pledge = field_web_militia_load(militia_data(SECTOR(gWorldSectorX, gWorldSectorY)));
    const auto now = GetWorldTotalMin();
    field_web_militia_expire(&pledge, now);
    militia_fund_material(pledge, now);
    switch (pledge.pledge) {
    case FIELD_WEB_MILITIA_AVAILABLE:
        if (pledge.appeal == FIELD_WEB_MILITIA_NO_APPEAL &&
            field_web_conduct_mode(conduct_scores()) == FIELD_WEB_CONDUCT_UNPREDICTABLE &&
            local_militia_training_site()) {
            if (!fundraiser.active) {
                paragraph(FW_TEXT("Start a project on the fund page to arrange a supply pickup with the instructors.",
                        "Starte auf der Fondsseite ein Projekt, um mit den Ausbildern eine Abholung zu vereinbaren.",
                        "Lancez un projet sur la page du fonds pour fixer un retrait avec les instructeurs.",
                        "Załóż projekt na stronie funduszu, aby uzgodnić odbiór z instruktorami.",
                        "Запустите проект на странице фонда, чтобы договориться с инструкторами о выдаче."),
                        22, 86, 451, ink);
                return;
            }
            paragraph(FW_TEXT("Two instructors want the depot key. One can spare a kit soon, the other two later. The fund takes requests during a paid course.",
                      "Zwei Ausbilder wollen den Lagerschlüssel. Einer kann bald einen Verbandskasten abgeben, der andere später zwei. Der Fonds nimmt Aufrufe während eines bezahlten Lehrgangs an.",
                      "Deux instructeurs veulent la clé du dépôt. L'un propose une trousse bientôt, l'autre deux plus tard. Le fonds répond pendant une formation payée.",
                      "Dwóch instruktorów chce klucz do magazynu. Jeden da szybko apteczkę, drugi później dwie. Fundusz przyjmuje apele w trakcie opłaconego szkolenia.",
                      "Двум инструкторам нужен ключ от склада. Один скоро даст аптечку, другой позже даст две. Фонд принимает заявки во время оплаченного курса."),
                      22, 86, 451, ink);
            button(FW_TEXT("One kit in 2 hours, open for 2 hours", "Ein Kasten in 2 Std., Ausgabe 2 Std.",
                           "Une trousse dans 2 h, retrait pendant 2 h", "Jedna apteczka za 2 godz., odbiór przez 2 godz.",
                           "Одна аптечка через 2 ч, выдача 2 ч"),
                   22, 171, 342, 30, MILITIA_BOOK, 0, teal);
            button(FW_TEXT("Two kits in 24 hours, open for 6 hours", "Zwei Kästen in 24 Std., Ausgabe 6 Std.",
                           "Deux trousses dans 24 h, retrait pendant 6 h", "Dwie apteczki za 24 godz., odbiór przez 6 godz.",
                           "Две аптечки через 24 ч, выдача 6 ч"),
                   22, 210, 342, 30, MILITIA_BOOK, 1, teal);
            return;
        }
        paragraph(FW_TEXT("The training office is short of first-aid supplies. Offer one first aid kit within 24 hours.",
                  "Der Miliz fehlen Sanitätsvorräte für den Lehrgang. Sag einen Verbandskasten innerhalb von 24 Stunden zu.",
                  "Le bureau manque de matériel de secours. Proposez une trousse de soins sous 24 heures.",
                  "Brakuje zapasów medycznych na szkolenie. Zaoferuj jedną apteczkę w ciągu 24 godzin.",
                  "Для занятий не хватает перевязочных средств. Пообещайте доставить аптечку за 24 часа."),
                  22, 86, 451, ink);
        button(FW_TEXT("Pledge one first aid kit", "Einen Verbandskasten zusagen", "Promettre une trousse",
                       "Obiecaj jedną apteczkę", "Пообещать аптечку"),
               22, 177, 322, 30, MILITIA_PROMISE, 0, teal);
        return;
    case FIELD_WEB_MILITIA_PROMISED: {
        CHAR16 date[140];
        swprintf(date, FW_TEXT("Delivery by day %u, %02u:%02u.", "Abgabe bis Tag %u um %02u:%02u Uhr.",
                    "Remise avant le jour %u à %02u:%02u.", "Termin: dzień %u, %02u:%02u.",
                    "Срок: день %u, %02u:%02u."), pledge.due / FIELD_WEB_MILITIA_DAY,
                    pledge.due / 60 % 24, pledge.due % 60);
        paragraph(date, 22, 86, 451, ink);
        break;
    }
    case FIELD_WEB_MILITIA_MISSED:
        paragraph(FW_TEXT("The kit missed the deadline. The office will still accept it and clear the matter.",
                  "Die Frist ist vorbei. Mit der Abgabe kannst du die Sache beim Milizbüro in Ordnung bringen.",
                  "Le délai est dépassé. Le bureau accepte encore la trousse pour clore l'affaire.",
                  "Termin minął. Biuro wciąż przyjmie apteczkę i zamknie sprawę.",
                  "Срок истёк. Штаб всё ещё примет аптечку и закроет вопрос."), 22, 86, 451, ink);
        break;
    case FIELD_WEB_MILITIA_EARLY:
    case FIELD_WEB_MILITIA_LATE: {
        CHAR16 opening[48], closing[48], notice[256];
        forum_date(opening, pledge.due);
        forum_date(closing, field_web_militia_closes(pledge));
        swprintf(notice, FW_TEXT("Window reserved from %s to %s. Post a material appeal during a paid course.",
                  "Ausgabe von %s bis %s reserviert. Veröffentliche den Materialaufruf während eines bezahlten Lehrgangs.",
                  "Créneau réservé de %s à %s. Publiez l'appel pendant une formation payée.",
                  "Odbiór od %s do %s. Opublikuj apel podczas opłaconego szkolenia.",
                  "Выдача с %s до %s. Опубликуйте заявку во время оплаченного курса."), opening, closing);
        paragraph(notice, 22, 86, 451, ink);
        return;
    }
    default:
        paragraph(FW_TEXT("The office has received your kit. You can arrange training on the strategic map.",
                  "Das Milizbüro hat deinen Verbandskasten erhalten. Die Ausbildung startest du auf der Strategiekarte.",
                  "Le bureau a reçu la trousse. Lancez la formation depuis la carte stratégique.",
                  "Biuro otrzymało apteczkę. Szkolenie rozpoczniesz na mapie strategicznej.",
                  "Штаб получил аптечку. Начать обучение можно на стратегической карте."),
                  22, 86, 451, ink);
        return;
    }
    const CampaignSupply local{nullptr, 0, gWorldSectorX, gWorldSectorY};
    if (sector_supply_payment(local, FIRSTAIDKIT).object) {
        button(FW_TEXT("Hand over one first aid kit", "Einen Verbandskasten abgeben",
                       "Remettre une trousse", "Przekaż jedną apteczkę", "Передать одну аптечку"),
               22, 177, 322, 30, MILITIA_DELIVER, 0, teal);
    } else {
        paragraph(FW_TEXT("Bring a usable first aid kit in a squad member's inventory.",
                  "Ein Teammitglied vor Ort braucht einen brauchbaren Verbandskasten im Inventar.",
                  "Apportez une trousse utilisable dans l'inventaire d'un membre de l'équipe.",
                  "Ktoś z drużyny musi mieć sprawną apteczkę w ekwipunku.",
                  "У бойца в секторе должна быть пригодная аптечка."),
                  22, 158, 451, ink);
    }
}

void mine_fund()
{
    static const CHAR16 *const purposes[] = {
        FW_TEXT("Medical supplies", "Sanitätsmaterial", "Matériel médical", "Środki medyczne", "Медикаменты"),
        FW_TEXT("Civil repairs", "Zivile Reparaturen", "Réparations civiles", "Naprawy cywilne", "Ремонт для жителей"),
        FW_TEXT("Local training", "Örtliche Ausbildung", "Formation locale", "Szkolenie miejscowych", "Местное обучение")
    };
    const UINT32 trim = color(148, 88, 88);
    fund_page_backing(trim);
    line(FW_TEXT("Mine income contributions", "Abgaben aus Minenerträgen", "Dons sur recettes minières",
                 "Wpłaty z dochodów kopalni", "Взносы из доходов шахт"), 22, 23, 423, FONT16ARIAL, ink);
    if (!fund_mine_visible(selected_mine)) {
        int ordinal = 0;
        const int start = mine_page * mines_per_page;
        for (int mine = 1; mine < MAX_NUMBER_OF_MINES && mine <= INT8_MAX; ++mine) {
            if (!fund_mine_visible(mine)) continue;
            const int row = ordinal++ - start;
            if (row < 0 || row >= mines_per_page) continue;
            const auto &status = gMineStatus[mine];
            const auto pledge = field_web_mine_load(status.filler);
            CHAR16 name[84], sector[12];
            sector_text(sector, status.sSectorX, status.sSectorY);
            swprintf(name, u"%s  %s", sector, pledge.rate ?
                     FW_TEXT("Pledge active", "Zusage eingerichtet", "Don programmé", "Deklaracja aktywna", "Взнос назначен") :
                     FW_TEXT("Producing mine", "Produzierende Mine", "Mine en activité", "Czynna kopalnia", "Действующая шахта"));
            button(name, 22, 66 + 42 * row, 452, 31, MINE_SELECT, mine, teal);
        }
        if (mine_page > 0) button(u"<<", 22, 294, 72, 26, MINE_PAGE, -1, trim);
        if (ordinal > start + mines_per_page) button(u">>", 402, 294, 72, 26, MINE_PAGE, 1, trim);
        if (ordinal == 0) paragraph(FW_TEXT("No producing mines are available.", "Keine produzierende Mine verfügbar.",
            "Aucune mine n'est en activité.", "Brak czynnych kopalń.", "Нет действующих шахт."), 22, 74, 445, ink);
        return;
    }

    const auto &status = gMineStatus[selected_mine];
    const auto pledge = field_web_mine_load(status.filler);
    CHAR16 location[12];
    sector_text(location, status.sSectorX, status.sSectorY);
    line(location, 22, 54, 445, FONT12ARIAL, ink);
    if (pledge.rate) {
        if (mine_adjusting) {
            if (mine_confirming) {
                CHAR16 draft[320];
                swprintf(draft, FW_TEXT(
                    "Apply updated pledge: %u percent of this mine's credited income for %s. Your existing scheduled payment date and credited income stay unchanged.",
                    "Geänderte Zusage übernehmen: %u Prozent des gutgeschriebenen Ertrags dieser Mine für %s. Der bisherige Fälligkeitstermin und gutgeschriebene Ertrag bleiben unverändert.",
                    "Appliquer la promesse modifiée : %u pour cent des recettes créditées de cette mine pour %s. La date d'échéance et les recettes déjà créditées restent inchangées.",
                    "Zastosuj zmienioną deklarację: %u proc. zaksięgowanych dochodów tej kopalni na %s. Dotychczasowy termin wpłaty i zaksięgowany dochód pozostają bez zmian.",
                    "Применить обновленное обязательство: %u процентов зачисленного дохода этой шахты на %s. Текущий срок взноса и зачисленный доход сохраняются."),
                    mine_rate, purposes[mine_goal]);
                paragraph(draft, 22, 85, 445, ink);
                button(FW_TEXT("Save changes", "Änderungen speichern", "Enregistrer", "Zapisz zmiany", "Сохранить изменения"),
                       22, 282, 265, 30, MINE_APPLY, 0, teal);
                return;
            }
            paragraph(FW_TEXT("Choose a new share of this mine's credited income and a local purpose.",
                "Wähle einen neuen Anteil am gutgeschriebenen Ertrag dieser Mine und einen örtlichen Zweck.",
                "Choisissez une nouvelle part des recettes de cette mine et un projet local.",
                "Wybierz nową część zaksięgowanego dochodu kopalni oraz lokalny cel.",
                "Выберите новую долю зачисленного дохода шахты и местный проект."), 22, 82, 445, ink);
            for (unsigned i = 0; i < 3; ++i) {
                CHAR16 rate[32];
                const unsigned share = 5 * (i + 1);
                swprintf(rate, FW_TEXT("%u percent", "%u Prozent", "%u pour cent", "%u proc.", "%u процентов"), share);
                button(rate, 22 + 153 * i, 128, 143, 27, MINE_RATE, share, mine_rate == share ? teal : trim);
                button(purposes[i], 22 + 153 * i, 174, 143, 32, MINE_GOAL, i, mine_goal == i ? teal : trim);
            }
            if (mine_message) paragraph(mine_message, 22, 226, 445, ink);
            button(FW_TEXT("Review change", "Änderung ansehen", "Relire le changement", "Sprawdź zmianę", "Проверить изменение"),
                   22, 282, 265, 30, MINE_CONFIRM, 0, teal);
            return;
        }
        CHAR16 terms[120], figures[180];
        swprintf(terms, FW_TEXT("%u percent for %s", "%u Prozent für %s", "%u pour cent pour %s",
                                "%u proc. na %s", "%u процентов на %s"),
                 pledge.rate, purposes[pledge.goal]);
        line(terms, 22, 81, 445, FONT12ARIAL, ink);
        swprintf(figures, FW_TEXT("Credited income: $%u. Estimated payment: $%d.",
                                  "Gutgeschriebener Ertrag: $%u. Voraussichtliche Abgabe: $%d.",
                                  "Recettes créditées : %u $. Don prévu : %d $.",
                                  "Zaksięgowany dochód: %u $. Przewidywana wpłata: %d $.",
                                  "Зачисленный доход: %u $. Ожидаемый взнос: %d $."),
                 pledge.credited, field_web_mine_due_amount(pledge));
        paragraph(figures, 22, 108, 445, ink);
        swprintf(terms, FW_TEXT("Due on day %u at %02u:%02u.", "Fällig an Tag %u um %02u:%02u Uhr.",
                                "Échéance le jour %u à %02u:%02u.", "Termin: dzień %u, %02u:%02u.",
                                "Срок: день %u, %02u:%02u."),
                 pledge.due / 1440, pledge.due / 60 % 24, pledge.due % 60);
        line(terms, 22, 149, 445, FONT12ARIAL, ink);
        if (!PlayerControlsMine(selected_mine) || status.fEmpty || status.fShutDown)
            paragraph(FW_TEXT("Pledge paused until you control the mine and it produces again.",
                "Zusage pausiert, bis die eigene Mine wieder fördert.",
                "Promesse suspendue jusqu'à la reprise de la production sous votre contrôle.",
                "Wpłata wstrzymana do wznowienia wydobycia w kopalni pod twoją kontrolą.",
                "Взносы приостановлены, пока вы не вернёте шахту в работу."), 22, 176, 445, ink);
        else if (!pledge.producing)
            paragraph(FW_TEXT("Waiting for a credited shift. Missed payments do not carry over.",
                "Wartet auf eine gutgeschriebene Schicht. Ausgefallene Abgaben werden nicht nachgefordert.",
                "En attente d'une recette de la mine. Aucun don manqué n'est reporté.",
                "Oczekiwanie na zaksięgowanie zmiany. Zaległe wpłaty nie przechodzą dalej.",
                "Ожидается выручка за смену. Пропущенные взносы не накапливаются."), 22, 176, 445, ink);
        const FieldWebRecord *last = nullptr;
        for (const auto &row : profile)
            if (row.kind == FIELD_WEB_MINE_PAID && row.campaign == campaign_key && row.run == run_key &&
                (row.key & 255) == static_cast<unsigned>(selected_mine) &&
                (row.key >> 8) <= static_cast<uint64_t>(GetWorldTotalMin()) &&
                HasMineContributionTransaction(selected_mine, row.value, static_cast<uint32_t>(row.key >> 8)) &&
                (!last || row.key > last->key))
                last = &row;
        if (last) {
            swprintf(terms, FW_TEXT("Last payment: $%d on day %u.", "Letzte Abgabe: $%d an Tag %u.",
                                    "Dernier versement : %d $ au jour %u.", "Ostatnia wpłata: %d $, dzień %u.",
                                    "Последний взнос: %d $, день %u."),
                     last->value, static_cast<unsigned>(last->key >> 8) / 1440);
            line(terms, 22, 218, 445, FONT12ARIAL, ink);
            if (!mine_confirming)
                paragraph(field_web_mine_usage_report(pledge.goal, static_cast<unsigned>(selected_mine),
                                                      static_cast<uint32_t>(last->key >> 8)),
                          22, 236, 445, ink);
        }
        if (mine_confirming) {
            paragraph(FW_TEXT("End this pledge to the local fund?", "Diese Zusage an den örtlichen Fonds beenden?",
                "Mettre fin à cette promesse de don ?", "Zakończyć tę deklarację do lokalnego funduszu?",
                "Отменить обязательство перед местным фондом?"), 22, 247, 445, ink);
            button(FW_TEXT("End pledge", "Zusage beenden", "Confirmer l'arrêt", "Zakończ deklarację", "Отменить взнос"),
                   22, 282, 248, 30, MINE_APPLY, 0, trim);
        } else {
            button(FW_TEXT("Change pledge", "Zusage ändern", "Modifier la promesse", "Zmień deklarację", "Изменить взнос"),
                   22, 282, 215, 30, MINE_ADJUST, 0, teal);
            button(FW_TEXT("Cancel pledge", "Zusage kündigen", "Arrêter ce don", "Anuluj deklarację", "Отменить взнос"),
                   252, 282, 215, 30, MINE_CONFIRM, 0, trim);
        }
        return;
    }

    if (mine_confirming) {
        CHAR16 draft[320];
        swprintf(draft, FW_TEXT(
            "To the local fund: You have our word for %u percent of this mine's credited income for %s. The first payment is in 30 days, if the mine is still ours and producing.",
            "An den örtlichen Fonds: Wir sagen %u Prozent des gutgeschriebenen Ertrags dieser Mine für %s zu. Die erste Abgabe kommt in 30 Tagen, wenn die Mine noch uns gehört und fördert.",
            "Au fonds local : Nous promettons %u pour cent des recettes créditées de cette mine pour %s. Le premier versement aura lieu dans 30 jours si la mine est toujours à nous et en activité.",
            "Do lokalnego funduszu: Deklarujemy %u proc. zaksięgowanych dochodów tej kopalni na %s. Pierwsza wpłata za 30 dni, jeśli nadal mamy kopalnię i trwa wydobycie.",
            "Местному фонду: Обещаем выделять %u процентов зачисленного дохода этой шахты на %s. Первый взнос через 30 дней, если шахта по-прежнему наша и работает."),
            mine_rate, purposes[mine_goal]);
        paragraph(draft, 22, 85, 445, ink);
        button(FW_TEXT("Send pledge", "Zusage abschicken", "Envoyer la promesse", "Wyślij deklarację", "Отправить обязательство"),
               22, 282, 265, 30, MINE_APPLY, 0, teal);
        return;
    }

    paragraph(FW_TEXT("Choose a share of this mine's credited income and a local purpose.",
        "Wähle einen Anteil am gutgeschriebenen Ertrag dieser Mine und einen örtlichen Zweck.",
        "Choisissez une part des recettes de cette mine et un projet local.",
        "Wybierz część zaksięgowanego dochodu kopalni oraz lokalny cel.",
        "Выберите долю зачисленного дохода шахты и местный проект."), 22, 82, 445, ink);
    for (unsigned i = 0; i < 3; ++i) {
        CHAR16 rate[32];
        const unsigned share = 5 * (i + 1);
        swprintf(rate, FW_TEXT("%u percent", "%u Prozent", "%u pour cent", "%u proc.", "%u процентов"), share);
        button(rate, 22 + 153 * i, 128, 143, 27, MINE_RATE, share, mine_rate == share ? teal : trim);
        button(purposes[i], 22 + 153 * i, 174, 143, 32, MINE_GOAL, i, mine_goal == i ? teal : trim);
    }
    if (mine_message) paragraph(mine_message, 22, 226, 445, ink);
    button(FW_TEXT("Review pledge", "Zusage ansehen", "Relire la promesse", "Sprawdź deklarację", "Проверить обязательство"),
           22, 282, 265, 30, MINE_CONFIRM, 0, teal);
}

void fund()
{
    if (site.detail == militia_detail) {
        militia_pledge();
        return;
    }
    if (site.detail == mine_detail) {
        mine_fund();
        return;
    }
    const auto *supply = campaign_supply();
    const auto supplies = supply ? campaign_supply_offer(*supply) : FieldWebSideEvent{};
    if (supplies.id && site.detail == 0) {
        if (supplies.id == FIELD_WEB_SIDE_NIGHT_OPS) night_relay_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_LEGION) legion_supply_detail(*supply, supplies);
        else if (supplies.id == FIELD_WEB_SIDE_OMERTA) omerta_workshop_detail(*supply, supplies);
        else if (supplies.id == FIELD_WEB_SIDE_DRASSEN) drassen_delivery_detail(*supply, supplies);
        else if (supplies.id == FIELD_WEB_SIDE_BIOHAZARD) biohazard_clinic_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_TRACONA) tracona_radio_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_TRACONA_EXPANDED) expanded_supply_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS) b2b_contract_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_SHADY_JOB) shady_supply_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_SIERRA_GORDA) sierra_supply_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_SOG69) sog_supply_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_URBAN_CHAOS) urban_workshop_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_VENGEANCE) vengeance_workshop_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_WILDFIRE) wildfire_delivery_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES) dl_collection_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_ARULCO_VACATIONS) vacations_transport_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_AIMNAS) aimnas_driver_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_AFS) afs_workshop_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_RENEGADE) rr_broker_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_BLOODY_GROUNDS) bg_recovery_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM) fff_support_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_SWEET_REVENGE) sr_return_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_SAN_AMARO) san_amaro_shop_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_CRITICAL_EDGE) critical_edge_dispatch_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_HARD_TO_DIE) hard_to_die_recovery_detail(supply_location(*supply, supplies.sector), supplies);
        else if (supplies.id == FIELD_WEB_SIDE_RUBICON) rubicon_counter_detail(supply_location(*supply, supplies.sector), supplies);
        else metavira_supply_detail(*supply, supplies);
        return;
    }
    const UINT32 trim = color(148, 88, 88);
    fund_page_backing(trim);
    fill(9, 8, 484, 2, trim);
    line(campaign->fund_name, 18, 19, 468, FONT16ARIAL, ink);
    fill(18, 45, 468, 1, trim);
    box(17, 55, 129, 272, trim, color(236, 207, 183));
    texture_area(fund_cloth(), 23, 63, 117, 107);
    const auto *fund_label = FW_TEXT("Community support", "Hilfe vor Ort", "Soutien local", "Pomoc lokalna", "Местная помощь");
    line(fund_label, 23, 176, 114, FONT10ARIAL, ink, true);
    CHAR16 fans[20];
    swprintf(fans, u"%d", fundraiser.fans);
    fill(23, 200, 117, 2, trim);
    line(FW_TEXT("Forum readers", "Stammleser", "Lecteurs", "Czytelnicy", "Читатели"), 24, 211, 115, FONT10ARIAL, ink, true);
    line(fans, 24, 225, 115, FONT16ARIAL, ink, true);
    bool show_mines = false;
    for (int mine = 1; mine < MAX_NUMBER_OF_MINES && mine <= INT8_MAX && !show_mines; ++mine)
        show_mines = fund_mine_visible(mine);
    if (show_mines)
        button(FW_TEXT("Mine income", "Minenertrag", "Recettes des mines", "Dochody kopalni", "Доходы шахт"),
               25, 252, 114, 22, MINE_OPEN, 0, teal);
    if (local_militia_training_site() || any_local_paid_militia_course())
        button(FW_TEXT("Militia", "Miliz", "Milice", "Milicja", "Ополчение"),
               25, 278, 114, 22, MILITIA_OPEN, 0, teal);
    fill(158, 55, 327, 24, trim);
    line(FW_TEXT("Field projects", "Projekte", "Projets", "Projekty", "Проекты"), 168, 61, 305, FONT12ARIAL);
    if (supplies.id) {
        const auto *label = supplies.id == FIELD_WEB_SIDE_NIGHT_OPS ?
            FW_TEXT("Night relay", "Nachtfunk", "Relais de nuit", "Nocna łączność", "Ночная связь") :
            supplies.id == FIELD_WEB_SIDE_OMERTA ?
            FW_TEXT("Omerta workshop", "Werkstatt von Omerta", "Atelier d'Omerta", "Warsztat w Omercie", "Мастерская Омерты") :
            supplies.id == FIELD_WEB_SIDE_DRASSEN ? drassen_delivery_title :
            supplies.id == FIELD_WEB_SIDE_BIOHAZARD ? biohazard_clinic_title :
            supplies.id == FIELD_WEB_SIDE_TRACONA ? tracona_radio_title :
            supplies.id == FIELD_WEB_SIDE_TRACONA_EXPANDED ? expanded_supply_title :
            supplies.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS ? b2b_contract_title :
            supplies.id == FIELD_WEB_SIDE_SHADY_JOB ? shady_supply_title :
            supplies.id == FIELD_WEB_SIDE_SIERRA_GORDA ? sierra_supply_title :
            supplies.id == FIELD_WEB_SIDE_SOG69 ? sog_supply_title :
            supplies.id == FIELD_WEB_SIDE_URBAN_CHAOS ? urban_workshop_title :
            supplies.id == FIELD_WEB_SIDE_VENGEANCE ? vengeance_workshop_title :
            supplies.id == FIELD_WEB_SIDE_WILDFIRE ? wildfire_delivery_title :
            supplies.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES ? dl_collection_title :
            supplies.id == FIELD_WEB_SIDE_ARULCO_VACATIONS ? vacations_transport_title :
            supplies.id == FIELD_WEB_SIDE_AIMNAS ? aimnas_driver_title :
            supplies.id == FIELD_WEB_SIDE_AFS ? afs_workshop_title :
            supplies.id == FIELD_WEB_SIDE_RENEGADE ? rr_broker_title :
            supplies.id == FIELD_WEB_SIDE_BLOODY_GROUNDS ? bg_recovery_title :
            supplies.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM ? fff_support_title :
            supplies.id == FIELD_WEB_SIDE_SWEET_REVENGE ? sr_return_title :
            supplies.id == FIELD_WEB_SIDE_SAN_AMARO ? sa_shop_title :
            supplies.id == FIELD_WEB_SIDE_CRITICAL_EDGE ? critical_edge_dispatch_title :
            supplies.id == FIELD_WEB_SIDE_HARD_TO_DIE ? hard_to_die_recovery_title :
            supplies.id == FIELD_WEB_SIDE_RUBICON ? rubicon_counter_title :
            supplies.id == FIELD_WEB_SIDE_LEGION ?
            FW_TEXT("G12 supply ledger", "Bestandsbuch G12", "Registre des stocks de G12",
                    "Rejestr zapasów G12", "Ведомость запасов G12") :
            FW_TEXT("Metavira supply arrangements", "Versorgungsangebot für Metavira", "Ravitaillement de Metavira",
                    "Zaopatrzenie Metaviry", "Припасы для Метавиры");
        button(label, 169, 273, 305, 27, SUPPLY_OPEN, 0, teal);
    }
    if (!profile_available) {
        paragraph(FW_TEXT("The local profile could not be opened.", "Das lokale Profil konnte nicht geöffnet werden.", "Impossible d'ouvrir le profil local.", "Nie można otworzyć profilu lokalnego.", "Не удалось открыть местный профиль."), 171, 90, 300, ink);
        return;
    }
    if (!fundraiser.active) {
        if (!incident()) {
            paragraph(FW_TEXT("The local contact is waiting for the team's first confirmed field report.", "Der lokale Kontakt wartet auf den ersten bestätigten Einsatzbericht.", "Le contact local attend le premier rapport confirmé.", "Lokalny kontakt czeka na pierwszy potwierdzony raport.", "Местный связной ждёт первого подтверждённого донесения."),
                      171, 90, 300, ink);
            return;
        }
        paragraph(FW_TEXT("Choose the first project to put on your support page. The forum is where supporters hear from the team.", "Wähle ein erstes Projekt. Deine Unterstützer erfahren im Forum, wie es dem Team geht.", "Choisissez un premier projet. Le forum donne des nouvelles de l'équipe.", "Wybierz pierwszy projekt. Darczyńcy poznają wieści o drużynie na forum.", "Выберите первый проект. Сторонники узнают новости отряда на форуме."),
                  171, 91, 300, ink);
        for (int goal = 0; goal < 3; ++goal)
            button(goals[goal], 168, 150 + 44 * goal, 307, 30, CHOOSE_GOAL, goal, color(111, 63, 68));
        return;
    }
    box(158, 81, 327, 112, trim, color(253, 241, 220));
    line(goals[fundraiser.goal], 169, 97, 305, FONT16ARIAL, ink);
    const int bar_width = std::min(fundraiser.fans, 40u) * 7;
    bevel(169, 124, 284, 12, color(211, 179, 152), trim, color(254, 245, 233));
    if (bar_width) fill(171, 126, bar_width, 8, trim);
    const auto mode = field_web_conduct_mode(conduct_scores());
    short_paragraph(conduct_effects[mode], 169, 151, 302, 37, ink);
    button(FW_TEXT("Visit the forum", "Zum Forum", "Aller au forum", "Przejdź na forum", "Открыть форум"),
           25, 303, 114, 22, OPEN, FIELD_WEB_FORUM, color(111, 63, 68));
    FieldWebRecord offer{};
    if (support_offer(&offer)) {
        CHAR16 claim[104];
        swprintf(claim, FW_TEXT("Collect $%d in support", "$%d Spenden abrufen", "Encaisser %d $", "Odbierz %d $", "Получить %d $"), offer.value);
        button(claim, 169, 202, 305, 30, CLAIM, 0, teal);
    }
    int total = 0;
    for (const auto &record : profile)
        if (record.kind == FIELD_WEB_CREDITED) total += record.value;
    CHAR16 credited[100];
    swprintf(credited, FW_TEXT("Total received: $%d", "Erhaltene Spenden: $%d", "Total reçu : %d $",
                               "Otrzymano łącznie: %d $", "Получено всего: %d $"), total);
    fill(158, 245, 327, 1, trim);
    line(credited, 169, 259, 303, FONT12ARIAL, ink);
    if (support_message) short_paragraph(support_message, 169, supplies.id ? 305 : 281, 303, supplies.id ? 28 : 48, ink);
}

void open_directory(MOUSE_REGION *, INT32 reason)
{
    if (reason & MSYS_CALLBACK_REASON_LBUTTON_UP) {
        gfShowBookmarks = FALSE;
        guiCurrentWWWMode = LAPTOP_MODE_FIELD_WEB;
        guiCurrentLaptopMode = LAPTOP_MODE_FIELD_WEB;
        fReDrawScreenFlag = TRUE;
    }
}
}

void ExpireFieldWebPickup()
{
    auto event = field_web_side_load(side_event_data());
    if ((event.id != FIELD_WEB_SIDE_DRASSEN && event.id != FIELD_WEB_SIDE_SWEET_REVENGE &&
         event.id != FIELD_WEB_SIDE_SAN_AMARO && event.id != FIELD_WEB_SIDE_CRITICAL_EDGE &&
         event.id != FIELD_WEB_SIDE_HARD_TO_DIE && event.id != FIELD_WEB_SIDE_RUBICON) ||
        !field_web_side_expire(&event, GetWorldDay(), GetWorldHour())) return;
    if (event.id == FIELD_WEB_SIDE_HARD_TO_DIE || event.id == FIELD_WEB_SIDE_RUBICON) {
        field_web_side_save(side_event_data(), event);
        return;
    }
    const auto run = read_run_id();
    if (!run) return;
    const bool mailed = event.id != FIELD_WEB_SIDE_DRASSEN ? file_supply_refusal(event) :
        AddFieldWebAdminEmail(field_web_forum_rank(run ^ field_web_hash("drassen-missed-pickup")),
                              FIELD_WEB_ADMIN_DRASSEN_MISSED);
    if (mailed)
        field_web_side_save(side_event_data(), event);
}

void InitFieldWebRunId()
{
    static uint64_t previous = 0;
    const auto ticks = std::chrono::system_clock::now().time_since_epoch();
    const uint64_t id = std::max(previous + 1,
        static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(ticks).count()));
    previous = id;
    write_run_id(id);
    write_forum_id(branch_offset, branch_magic, 0);
    write_forum_id(pending_offset, pending_magic, 0);
    field_web_clear_encounters(encounter_data());
    field_web_side_save(side_event_data(), {});
}

static FieldWebRecord current_run_record(FieldWebRecordKind kind, uint64_t key)
{
    const char *campaign_id = std::getenv("JA2N_CAMPAIGN_ID");
    return {field_web_hash(campaign_id && *campaign_id ? campaign_id : "ja2-113"),
            read_run_id(), key, kind, 0, 0};
}

bool ReadFieldWebMailReply(uint64_t key, FieldWebMailReceipt &receipt)
{
    const auto lookup = current_run_record(FIELD_WEB_MAIL_REPLY, key);
    std::vector<FieldWebRecord> records;
    if (!lookup.run || !read_profile(records)) return false;
    const auto *existing = field_web_find(records.data(), records.size(), lookup);
    if (!existing) return false;
    receipt = {field_web_conduct_tone(existing->value), static_cast<uint32_t>(existing->detail)};
    return true;
}

bool RecordFieldWebMailReply(uint64_t key, int context, int choice, FieldWebMailReceipt &receipt)
{
    auto reply = current_run_record(FIELD_WEB_MAIL_REPLY, key);
    const auto now = GetWorldTotalMin();
    const int conduct = field_web_conduct_detail(context, choice);
    std::vector<FieldWebRecord> records;
    if (!key || !reply.run || !now || now > INT32_MAX || context < FIELD_WEB_CONDUCT_BANTER_1 ||
        conduct < 0 || !read_profile(records))
        return false;
    // A replay of this message shows the original sent reply, even after loading an older save.
    if (const auto *existing = field_web_find(records.data(), records.size(), reply)) {
        receipt = {field_web_conduct_tone(existing->value), static_cast<uint32_t>(existing->detail)};
        return true;
    }
    if (records.size() >= FIELD_WEB_PROFILE_LIMIT) return false;
    reply.value = conduct;
    reply.detail = static_cast<int>(now);
    records.push_back(reply);
    if (!store_profile(records)) return false;
    receipt = {choice, now};
    return true;
}

static int MineContributionReputation(const std::vector<FieldWebRecord> &records, const FieldWebRecord &entry)
{
    const auto period = (entry.key >> 8) / FIELD_WEB_MINE_MONTH;
    const bool already_rewarded = std::any_of(records.begin(), records.end(), [&](const FieldWebRecord &row) {
        return row.kind == FIELD_WEB_MINE_PAID && row.detail != 0 && row.campaign == entry.campaign &&
               row.run == entry.run && (row.key >> 8) / FIELD_WEB_MINE_MONTH == period;
    });
    return already_rewarded ? 0 : 2;
}

static void ReconcileMineContributions(std::vector<FieldWebRecord> &records)
{
    const auto run = current_run_record(FIELD_WEB_MINE_PENDING, 0);
    bool changed = false;
    for (size_t i = 0; i < records.size(); ) {
        auto &row = records[i];
        if (row.kind != FIELD_WEB_MINE_PENDING || row.campaign != run.campaign || row.run != run.run ||
            !HasMineContributionTransaction(row.key & 255, row.value, row.key >> 8)) {
            ++i;
            continue;
        }
        auto paid = row;
        paid.kind = FIELD_WEB_MINE_PAID;
        if (field_web_find(records.data(), records.size(), paid)) {
            records.erase(records.begin() + i);
            changed = true;
            continue;
        }
        paid.detail = MineContributionReputation(records, paid);
        row = paid;
        changed = true;
        ++i;
    }
    if (changed) store_profile(records);
}

bool PayFieldWebMineContribution(uint8_t mine, uint32_t due, int32_t amount)
{
    const uint64_t key = (static_cast<uint64_t>(due) << 8) | mine;
    auto entry = current_run_record(FIELD_WEB_MINE_PENDING, key);
    std::vector<FieldWebRecord> records;
    if (!entry.run || !due || amount <= 0 || !read_profile(records))
        return false;
    ReconcileMineContributions(records);
    auto paid = entry;
    paid.kind = FIELD_WEB_MINE_PAID;
    FieldWebRecord *existing = nullptr;
    for (auto &row : records) {
        if (row.kind == FIELD_WEB_MINE_PAID && row.campaign == paid.campaign &&
            row.run == paid.run && row.key == paid.key) {
            existing = &row;
            break;
        }
    }
    if (existing) {
        if (HasMineContributionTransaction(mine, existing->value, due)) {
            return existing->value == amount;
        }
        const int stale_value = existing->value;
        const int stale_detail = existing->detail;
        existing->kind = FIELD_WEB_MINE_PENDING;
        existing->value = amount;
        existing->detail = 0;
        const int rep_detail = MineContributionReputation(records, paid);
        if (!store_profile(records)) return false;
        if (ja2n_book_mine_contribution(mine, amount, due) == JA2N_SUPPORT_NOT_BOOKED) {
            existing->kind = FIELD_WEB_MINE_PAID;
            existing->value = stale_value;
            existing->detail = stale_detail;
            store_profile(records);
            return false;
        }
        existing->kind = FIELD_WEB_MINE_PAID;
        existing->value = amount;
        existing->detail = rep_detail;
        records.erase(std::remove_if(records.begin(), records.end(), [&](const FieldWebRecord &r) {
            return r.kind == FIELD_WEB_MINE_PENDING && r.campaign == paid.campaign &&
                   r.run == paid.run && r.key == paid.key;
        }), records.end());
        store_profile(records);
        return true;
    }
    if (records.size() >= FIELD_WEB_PROFILE_LIMIT || field_web_find(records.data(), records.size(), entry))
        return false;
    entry.value = paid.value = amount;
    paid.detail = MineContributionReputation(records, paid);
    records.push_back(entry);
    if (!store_profile(records)) return false;
    if (ja2n_book_mine_contribution(mine, amount, due) == JA2N_SUPPORT_NOT_BOOKED) {
        records.pop_back();
        store_profile(records);
        return false;
    }
    records.back() = paid;
    store_profile(records);
    return true;
}

void RecordFieldWebMineCancellation(uint8_t mine, uint32_t due)
{
    auto entry = current_run_record(FIELD_WEB_MINE_CANCELLED,
        ((static_cast<uint64_t>(due) / FIELD_WEB_MINE_MONTH + 1) << 8) | mine);
    std::vector<FieldWebRecord> records;
    if (!entry.run || !read_profile(records) || records.size() >= FIELD_WEB_PROFILE_LIMIT ||
        field_web_find(records.data(), records.size(), entry))
        return;
    records.push_back(entry);
    store_profile(records);
}

void BeginFieldWebMilitiaTraining(uint8_t sector, bool recruiting, bool mobile)
{
    auto *data = militia_data(sector);
    auto pledge = field_web_militia_load(data);
    auto mode = FIELD_WEB_CONDUCT_MIXED;
    const auto now = GetWorldTotalMin();
    field_web_militia_end(&pledge, mobile);
    field_web_militia_expire(&pledge, now);
    if (recruiting && !pledge.used && (pledge.pledge == FIELD_WEB_MILITIA_DELIVERED ||
                                      pledge.pledge == FIELD_WEB_MILITIA_MISSED)) {
        std::vector<FieldWebRecord> records;
        if (read_profile(records))
            mode = field_web_conduct_mode(field_web_conduct_scores(records.data(), records.size()));
    }
    field_web_militia_begin(&pledge, now, mode, mobile);
    field_web_militia_save(data, pledge);
}

void EndFieldWebMilitiaTraining(uint8_t sector, bool mobile)
{
    auto *data = militia_data(sector);
    auto event = field_web_militia_load(data);
    if (event.appeal != FIELD_WEB_MILITIA_POSTED || event.mobile_appeal != mobile) return;
    field_web_militia_end(&event, mobile);
    field_web_militia_save(data, event);
}

unsigned FieldWebMilitiaTrainingProgress(uint8_t sector, uint16_t points, bool mobile)
{
    auto *data = militia_data(sector);
    auto pledge = field_web_militia_load(data);
    if (!(mobile ? pledge.mobile_rate : pledge.rate)) return points;
    const auto progress = field_web_militia_progress(&pledge, points, mobile);
    field_web_militia_save(data, pledge);
    return progress;
}

void ResumeFieldWebDailyGame(uint64_t legacy_seed)
{
    import_legacy_encounters();
    uint64_t run = read_run_id();
    if (!run && legacy_seed) {
        run = field_web_forum_rank(legacy_seed) | FIELD_WEB_LEGACY_RUN_TAG;
        write_run_id(run);
        write_forum_id(branch_offset, branch_magic, 0);
        write_forum_id(pending_offset, pending_magic, 0);
    }
    const char *id = std::getenv("JA2N_CAMPAIGN_ID");
    if (legacy_seed) RepairLegion2FatimaPlacement(id);
    const auto pending = read_forum_id(pending_offset, pending_magic);
    FieldWebDailyBegin(id && *id ? id : "ja2-113", run,
                       read_forum_id(branch_offset, branch_magic), GetWorldTotalMin() + 1,
                       pending && pending <= UINT32_MAX ? static_cast<uint32_t>(pending) : UINT32_MAX);
    if (run) {
        std::vector<FieldWebRecord> records;
        if (read_profile(records)) FieldWebDailyRestoreReplies(records.data(), records.size());
    }
}

void RecordFieldWebEncounter(uint8_t npc, uint8_t merc, int8_t approach)
{
    switch (approach) {
    case APPROACH_FRIENDLY:
    case APPROACH_DIRECT:
    case APPROACH_RECRUIT:
    case APPROACH_GIVINGITEM:
    case NPC_INITIAL_QUOTE:
    case NPC_INITIATING_CONV:
        break;
    default:
        return;
    }

    if (npc >= NUM_PROFILES || merc >= NUM_PROFILES || field_web_has_encounter(encounter_data(), npc))
        return;
    const auto *target = FindSoldierByProfileID(npc, FALSE);
    const auto *speaker = FindSoldierByProfileID(merc, TRUE);
    if (target && target->bActive && target->bInSector && target->bTeam != gbPlayerNum && target->stats.bLife > 0 &&
        speaker && speaker->bActive && speaker->bInSector && speaker->bTeam == gbPlayerNum && speaker->stats.bLife > 0)
        field_web_note_encounter(encounter_data(), npc);
}

void RecordFieldWebSectorReturn(int16_t x, int16_t y, int8_t level)
{
    if (level || x < 1 || x > 16 || y < 1 || y > 16) return;
    const char *campaign_id = std::getenv("JA2N_CAMPAIGN_ID");
    if (campaign_id && std::strcmp(campaign_id, vengeance_campaign_id) == 0 &&
        GetSectorFlagStatus(x, y, 0, SF_HAS_ENTERED_TACTICAL))
        SetSectorFlag(x, y, 0, SF_FIELD_WEB_SECTOR_RETURN);
}

void RecordFieldWebGroundArrival(uint8_t from, uint8_t to)
{
    if (from == SEC_E4 && to == SEC_E5) {
        const auto *supply = campaign_supply(std::getenv("JA2N_CAMPAIGN_ID"));
        if (supply && supply->id == FIELD_WEB_SIDE_RUBICON)
            SetSectorFlag(SECTORX(to), SECTORY(to), 0, SF_FIELD_WEB_SECTOR_RETURN);
        return;
    }
    if ((to != SEC_H8 && to != SEC_H9) || from != hard_to_die_route_start(to)) return;
    auto *data = side_event_data();
    auto event = field_web_side_load(data);
    if (!field_web_hd_confirm_route(&event, to, GetWorldDay())) return;
    const auto *supply = campaign_supply(std::getenv("JA2N_CAMPAIGN_ID"));
    if (supply && supply->id == event.id)
        field_web_side_save(data, event);
}

#ifdef JA2UB
void RecordFieldWebConquestArrivals(int16_t x, int16_t y, int8_t z)
{
    if (z || x < 1 || x > 16 || y < 1 || y > 16) return;
    bool recorded[256] = {};
    for (const GROUP* group = gpGroupList; group; group = group->next) {
        if (!group->fPlayer || group->fVehicle || group->fBetweenSectors ||
            group->ubSectorX != x || group->ubSectorY != y || group->ubSectorZ ||
            group->ubPrevX < 1 || group->ubPrevX > 16 ||
            group->ubPrevY < 1 || group->ubPrevY > 16)
            continue;
        const auto from = SECTOR(group->ubPrevX, group->ubPrevY);
        if (recorded[from]) continue;
        for (const PLAYERGROUP* member = group->pPlayerList; member; member = member->next) {
            if (member->pSoldier && member->pSoldier->stats.bLife > 0) {
                RecordFieldWebGroundArrival(from, SECTOR(x, y));
                recorded[from] = true;
                break;
            }
        }
    }
}
#endif

void RecordFieldWebRepair(int16_t x, int16_t y, int8_t level)
{
    if (level || x < 1 || x > 16 || y < 1 || y > 16) return;
    auto *data = side_event_data();
    auto event = field_web_side_load(data);
    if (!field_web_afs_record_repair(&event, SECTOR(x, y), GetWorldDay())) return;
    const auto *campaign_id = std::getenv("JA2N_CAMPAIGN_ID");
    if (campaign_id && std::strcmp(campaign_id, afs_campaign_id) == 0 &&
        known_surface_supply_stop({afs_campaign_id, event.id, x, y}))
        field_web_side_save(data, event);
}

bool HasFieldWebEncounter(uint8_t npc) { return field_web_has_encounter(encounter_data(), npc); }

void RecordFieldWebLocalTraining(int16_t x, int16_t y, int8_t level)
{
    const auto *campaign_id = std::getenv("JA2N_CAMPAIGN_ID");
    if (level || x < 1 || x > 16 || y < 1 || y > 16 ||
        !campaign_id || std::strcmp(campaign_id, fff_campaign_id) != 0) return;
    SetSectorFlag(x, y, 0, SF_FIELD_WEB_LOCAL_TRAINING);
    auto *data = side_event_data();
    auto event = field_web_side_load(data);
    if (known_surface_supply_stop({fff_campaign_id, event.id, x, y}) &&
        field_web_fff_reopen(&event, event.sector, GetWorldDay()))
        field_web_side_save(data, event);
}

void SaveFieldWebDailyGame()
{
    write_forum_id(branch_offset, branch_magic, FieldWebDailyBranch());
    write_forum_id(pending_offset, pending_magic, FieldWebDailyPendingMinute());
}

void EnterFieldWebHomeLink()
{
    if (home_active) return;
    MSYS_DefineRegion(&home_region, px(267), py(302), px(482), py(352), MSYS_PRIORITY_HIGH,
                      CURSOR_WWW, MSYS_NO_CALLBACK, open_directory);
    MSYS_AddRegion(&home_region);
    home_active = true;
}

void ExitFieldWebHomeLink()
{
    if (!home_active) return;
    MSYS_RemoveRegion(&home_region);
    home_active = false;
}

void RenderFieldWebHomeLink()
{
    box(267, 302, 216, 51, slate, navy);
    line(site_names[FIELD_WEB_DIRECTORY], 275, 313, 201, FONT14ARIAL, white, true);
    line(FW_TEXT("Browse local sites", "Lokale Seiten ansehen", "Voir les sites locaux", "Przeglądaj lokalne strony", "Просмотр местных сайтов"), 275, 334, 201, FONT12ARIAL, amber, true);
}

void EnterFieldWeb()
{
    site = field_web_home();
    std::fill_n(forum_post_ids, FIELD_WEB_FORUM_SIZE, 0);
    std::fill_n(displayed_topics, FIELD_WEB_FORUM_SIZE, ForumTopic{});
    forum_topics.clear();
    forum_post_index.clear();
    visible_feed_size = 0;
    visible_feed_branch = 0;
    support_message = nullptr;
    campaign = &fallback;
    const char *id = std::getenv("JA2N_CAMPAIGN_ID");
    if (id)
        for (const auto &entry : field_web_campaigns)
            if (std::strcmp(id, entry.id) == 0) {
                campaign = &entry;
                break;
            }
    fund_brand = nullptr;
    for (const auto &brand : field_web_fund_brands)
        if (std::strcmp(campaign->id, brand.campaign) == 0) {
            fund_brand = &brand;
            break;
        }
    campaign_key = field_web_hash(id && *id ? id : "ja2-113");
    run_key = read_run_id();
    ExpireFieldWebPickup();
    profile_available = read_profile(profile);
    if (profile_available) ReconcileMineContributions(profile);
    collect_known_story();
    record_battles();
    restore_fundraiser();
    check_conduct_notice();
    rebuild_regions = true;
}

void ExitFieldWeb()
{
    clear_regions();
    depot.clear();
    profile.clear();
    forum_updates.clear();
    forum_topics.clear();
    forum_post_index.clear();
}

const CHAR16 *FieldWebTitle()
{
    if (site.page == FIELD_WEB_FUNDRAISER &&
        StringPixLength(const_cast<CHAR16 *>(campaign->fund_name), FONT14ARIAL) <= 340)
        return campaign->fund_name;
    return site_names[site.page];
}

void RenderFieldWeb()
{
    if (rebuild_regions) clear_regions();
    switch (site.page) {
    case FIELD_WEB_DIRECTORY: directory(); break;
    case FIELD_WEB_COURIER: courier(); break;
    case FIELD_WEB_GARAGE: garage(); break;
    case FIELD_WEB_DEPOT: store(); break;
    case FIELD_WEB_RADIO: radio(); break;
    case FIELD_WEB_BOARD: board(); break;
    case FIELD_WEB_FLIGHTS: flights(); break;
    case FIELD_WEB_FORUM: forum(); break;
    case FIELD_WEB_FUNDRAISER: fund(); break;
    default: break;
    }
    if (site.page != FIELD_WEB_DIRECTORY) {
        const auto *back = site.detail >= 0 || site.archive || (site.page == FIELD_WEB_FORUM && forum_recent) ?
            FW_TEXT("< Thread list", "< Themenliste", "< Liste des sujets", "< Lista tematów", "< Список тем") :
            FW_TEXT("< Web Directory", "< Webverzeichnis", "< Annuaire Web", "< Katalog stron", "< Каталог сайтов");
        switch (site.page) {
        case FIELD_WEB_COURIER:
        case FIELD_WEB_DEPOT:
            underlined_link(back, 16, 355, 157, news_ink);
            link_area(13, 346, 167, 29, BACK, 0);
            break;
        case FIELD_WEB_GARAGE:
            button(FW_TEXT("< Directory", "< Verzeichnis", "< Annuaire", "< Katalog", "< Каталог"),
                   7, 349, 113, 25, BACK, 0, color(85, 68, 43));
            break;
        case FIELD_WEB_RADIO:
            button(back, 163, 349, 155, 25, BACK, 0, terminal);
            break;
        case FIELD_WEB_BOARD:
            button(back, 15, 349, 156, 25, BACK, 0, paper, ink);
            break;
        case FIELD_WEB_FLIGHTS:
            button(back, 220, 349, 155, 25, BACK, 0, air_blue);
            break;
        case FIELD_WEB_FORUM:
            button(back, 328, 349, 156, 25, BACK, 0, color(78, 94, 60));
            break;
        case FIELD_WEB_FUNDRAISER:
            button(site.detail >= 0 ?
                FW_TEXT("< Fund", "< Zum Fonds", "< Au fonds", "< Do funduszu", "< К фонду") : back,
                17, 349, 163, 25, BACK, 0, color(111, 63, 68));
            break;
        default: break;
        }
    }
    animation_frame = GetJA2Clock() / field_web_tiles[site.page].frame_ms % 4;
    pixel_loop(animation_frame);
    rebuild_regions = false;
}

void HandleFieldWeb()
{
    if (site.page == FIELD_WEB_FORUM && !site.archive &&
        (current_feed_size() != visible_feed_size || FieldWebDailyBranch() != visible_feed_branch)) {
        if (site.detail < 0) {
            refresh_forum_topics();
            restore_fundraiser();
        } else {
            sync_forum_post_index(current_feed_size());
        }
        rebuild_regions = true;
        fPausedReDrawScreenFlag = TRUE;
    }
    const unsigned frame = GetJA2Clock() / field_web_tiles[site.page].frame_ms % 4;
    if (frame == animation_frame) return;
    animation_frame = frame;
    pixel_loop(frame);
}
