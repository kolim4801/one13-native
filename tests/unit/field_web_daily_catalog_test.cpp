#include "FieldWebCampaign.h"
#include "FieldWebDaily.h"
#include "FieldWebModel.h"
#include "FieldWebProfile.h"
#include <array>
#include <cassert>
#include <cstdio>
#include <map>
#include <set>
#include <string_view>

using CHAR16 = char16_t;
#include "FieldWebForum.h"

namespace {
#if defined(RUSSIAN)
constexpr bool is_russian = true;
#else
constexpr bool is_russian = false;
#endif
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
struct RevivalContinuation { uint16_t id; bool moderator; const CHAR16 *middle; const CHAR16 *closing; };
const RevivalContinuation revival_continuations[] = {
#include "FieldWebDailyRevivalText.inc"
};
struct DailyPlayerReplies {
    uint16_t content;
    unsigned phase;
    const CHAR16 *choices[4];
};
constexpr DailyPlayerReplies other_player_responses[] = {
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

static const struct {
    uint16_t content;
    unsigned phase;
    const char16_t *choices[FIELD_WEB_TONE_COUNT];
} opening_replies[] = {
#include "FieldWebAmbientReplies.inc"
#include "FieldWebCampaignIntroReplies.inc"
};

struct ReactionText {
    uint16_t content;
    unsigned target_phase;
    unsigned wording_phase;
    const char16_t *reaction[FIELD_WEB_TONE_COUNT];
    const char16_t *ending[FIELD_WEB_TONE_COUNT];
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
    std::array<std::array<const char16_t *, 4>, 4> by_reaction;
};
const ReactionReplyOptions reaction_reply_options[] = {
#include "FieldWebDailyFollowups.inc"
#include "FieldWebDailyFollowupsStory.inc"
#include "FieldWebDailyFollowupsContacts.inc"
#include "FieldWebDailyFollowupsCore.inc"
#include "FieldWebDailyFollowupsWorkshopLocal.inc"
};

// Keep in sync with CreateEnglishTransTable in Font.cpp.
bool is_supported_glyph(char16_t ch, bool russian)
{
    if (!russian && ch >= 0x0400 && ch <= 0x04ff) return false;
    if (ch >= 0x20 && ch <= 0x7e && ch != u'`') return true;
    if (ch >= 1040 && ch <= 1103) return true;
    switch (ch) {
    case 196: case 214: case 220: case 228: case 246: case 252: case 223:
    case 8470: case 1025: case 1030: case 1038: case 1105: case 1110:
    case 1118: case 1168: case 1028: case 1031: case 1169: case 1108: case 1111:
    case 260: case 262: case 280: case 321: case 323: case 211: case 346:
    case 379: case 377: case 261: case 263: case 281: case 322: case 324:
    case 243: case 347: case 380: case 378:
    case 192: case 194: case 199: case 200: case 201: case 202: case 203:
    case 206: case 207: case 212: case 217: case 219: case 376: case 224:
    case 226: case 231: case 232: case 233: case 234: case 235: case 238:
    case 239: case 244: case 249: case 251: case 255: case 204: case 236:
    case 210: case 242: case 198: case 338: case 230: case 339:
        return true;
    default:
        return false;
    }
}

void check_supported_glyphs(const char16_t *text, bool russian)
{
    assert(text != nullptr);
    for (const char16_t *p = text; *p; ++p) {
        if (!is_supported_glyph(*p, russian)) {
            std::fprintf(stderr, "unsupported glyph U+%04X%s\n", static_cast<unsigned>(*p),
                         !russian && *p >= 0x0400 && *p <= 0x04ff ? " (Cyrillic in non-Russian text)" : "");
            assert(false && "unsupported catalog glyph");
        }
    }
}

bool is_valid_string(const char16_t *s, size_t max_len)
{
    if (!s || !*s) return false;
    check_supported_glyphs(s, is_russian);
    size_t len = 0;
    for (const char16_t *p = s; *p; ++p) {
        if (*p < 0x20) return false;
        ++len;
    }
    return len <= max_len;
}

void check_reaction_choices(const char16_t *const choices[FIELD_WEB_TONE_COUNT], size_t max_len)
{
    std::set<std::u16string_view> wordings;
    for (int i = 0; i < FIELD_WEB_TONE_COUNT; ++i) {
        const auto *choice = choices[i];
        assert(is_valid_string(choice, max_len));
        assert(wordings.emplace(choice).second);
    }
}

void check_followup_choices(const std::array<const char16_t *, 4> &choices, size_t max_len, const char16_t *const (&parent_reactions)[FIELD_WEB_TONE_COUNT])
{
    std::set<std::u16string_view> wordings;
    for (const auto *choice : choices) {
        assert(is_valid_string(choice, max_len));
        assert(wordings.emplace(choice).second);
        for (int pi = 0; pi < FIELD_WEB_TONE_COUNT; ++pi) {
            assert(std::u16string_view(choice) != parent_reactions[pi]);
        }
    }
}

const ReactionText *find_reaction_text(uint16_t id, unsigned phase, bool require_contextual)
{
    for (const auto &entry : reaction_texts) {
        if (entry.content == id && entry.target_phase == phase &&
            (!require_contextual || entry.contextual) &&
            (entry.wording_phase == phase ||
             (phase == FIELD_WEB_DAILY_OPENING &&
              (entry.wording_phase == FIELD_WEB_DAILY_OPENING_TEXT ||
               entry.wording_phase == FIELD_WEB_DAILY_HISTORY_TEXT)))) {
            return &entry;
        }
    }
    return nullptr;
}

const ReactionReplyOptions *find_reaction_reply_options(uint16_t id, unsigned phase)
{
    unsigned expected_phase = FIELD_WEB_DAILY_REACTION_BASE + phase;
    for (const auto &entry : reaction_reply_options) {
        if (entry.content == id && entry.phase == expected_phase) {
            return &entry;
        }
    }
    return nullptr;
}

const ReactionText *find_legacy_reaction(uint16_t id)
{
    for (const auto &row : reaction_texts) {
        if (row.content == id && !row.contextual) return &row;
    }
    return nullptr;
}

const ReactionReplyOptions *find_authored_legacy_reply_options(uint16_t id)
{
    for (const auto &row : reaction_reply_options) {
        if (row.content == id && row.phase == FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT) return &row;
    }
    return nullptr;
}

bool add_wording(std::map<std::u16string_view, uint16_t> &wordings,
                 const FieldWebConversation &topic)
{
    assert(topic.subject && *topic.subject);
    check_supported_glyphs(topic.subject, is_russian);
    for (const auto *post : topic.posts) {
        assert(post && *post);
        check_supported_glyphs(post, is_russian);
        const auto row = wordings.emplace(post, topic.id);
        if (!row.second) {
            std::fprintf(stderr, "forum topics %u and %u repeat the same automatic post\n",
                         row.first->second, topic.id);
            return false;
        }
    }
    return true;
}

void check_replies(const char16_t *const (&choices)[4])
{
    std::set<std::u16string_view> wordings;
    for (const auto *choice : choices) {
        assert(choice && *choice);
        check_supported_glyphs(choice, is_russian);
        assert(wordings.emplace(choice).second);
    }
}
}

int main()
{
    assert(is_supported_glyph(u'A', false));
    assert(is_supported_glyph(u'Я', true));
    assert(!is_supported_glyph(u'Я', false));
    for (const char16_t ch : {u'`', u'—', u'«', u'»', u'“', u'”', u'„', u'’', u'°', u'ا', u'م'}) {
        assert(!is_supported_glyph(ch, true));
        assert(!is_supported_glyph(ch, false));
    }

    const auto check_conversation = [](const FieldWebConversation &topic) {
        check_supported_glyphs(topic.subject, is_russian);
        for (const auto *post : topic.posts) check_supported_glyphs(post, is_russian);
    };
    for (const auto &topic : conversations) check_conversation(topic);
    for (const auto &row : long_campaign_discussions) {
        check_conversation(row.conversation);
        for (const auto *choice : row.choices) check_supported_glyphs(choice, is_russian);
        for (const auto &choices : row.later_choices)
            for (const auto *choice : choices)
                if (choice) check_supported_glyphs(choice, is_russian);
    }
    for (const auto &row : story_discussions) {
        check_conversation(row.conversation);
        for (const auto *choice : row.choices) check_supported_glyphs(choice, is_russian);
    }
    for (const auto &row : archive_origins) check_supported_glyphs(row.text, is_russian);
    for (const auto &row : revival_continuations) {
        check_supported_glyphs(row.middle, is_russian);
        if (row.closing) check_supported_glyphs(row.closing, is_russian);
    }
    for (const auto &row : opening_replies)
        for (const auto *choice : row.choices) check_supported_glyphs(choice, is_russian);
    for (const auto &row : other_player_responses)
        for (const auto *choice : row.choices) check_supported_glyphs(choice, is_russian);
    for (const auto &row : reaction_texts) {
        for (const auto *text : row.reaction) check_supported_glyphs(text, is_russian);
        for (const auto *text : row.ending) if (text) check_supported_glyphs(text, is_russian);
    }
    for (const auto &row : reaction_reply_options)
        for (const auto &branch : row.by_reaction)
            for (const auto *choice : branch) check_supported_glyphs(choice, is_russian);
    for (const auto &campaign : field_web_campaigns) {
        check_supported_glyphs(campaign.fund_name, is_russian);
        check_supported_glyphs(campaign.forum_topic, is_russian);
        check_supported_glyphs(campaign.forum_opening, is_russian);
    }
    for (const auto &post : forum_posts) {
        check_supported_glyphs(post.subject, is_russian);
        check_supported_glyphs(post.body, is_russian);
    }
    for (const auto &post : forum_local_posts) {
        check_supported_glyphs(post.subject, is_russian);
        check_supported_glyphs(post.body, is_russian);
    }

    uint16_t previous = 0;
    for (const auto &topic : conversations) {
        assert(topic.id > previous);
        previous = topic.id;
    }

    for (const auto &row : long_campaign_discussions) {
        assert(row.conversation.id > previous);
        previous = row.conversation.id;
        check_replies(row.choices);
        for (const auto &choices : row.later_choices) {
            if (choices[0]) check_replies(choices);
        }
        for (const auto &resp : opening_replies) {
            assert(!(resp.phase == FIELD_WEB_DAILY_OPENING_TEXT && resp.content == row.conversation.id));
        }
        for (const unsigned phase : {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
            const int version = field_web_daily_text_version(row.conversation.id, phase);
            assert(field_web_daily_text_valid(version));
            assert(field_web_daily_text_content(version) == row.conversation.id);
            assert(field_web_daily_text_phase(version) == phase);
        }
    }

    for (uint16_t id = 3200; id <= 3234; ++id) {
        if (id >= 3227) {
            for (const unsigned phase : {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
                const auto *text_entry = find_reaction_text(id, phase, true);
                assert(text_entry != nullptr);
                check_reaction_choices(text_entry->reaction, ((id == 3230 || id == 3231) && phase == FIELD_WEB_DAILY_OPENING) ? 135 : 125);
                const auto *reply_entry = find_reaction_reply_options(id, phase);
                assert(reply_entry != nullptr);
                for (const auto &branch : reply_entry->by_reaction) {
                    check_followup_choices(branch, 125, text_entry->reaction);
                }
            }
        } else if (id == 3226) {
            for (const unsigned phase : {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
                const auto *text_entry = find_reaction_text(id, phase, false);
                assert(text_entry != nullptr);
                check_reaction_choices(text_entry->reaction, 150);
                const auto *reply_entry = find_reaction_reply_options(id, phase);
                assert(reply_entry != nullptr);
                for (const auto &branch : reply_entry->by_reaction) {
                    check_followup_choices(branch, 150, text_entry->reaction);
                }
            }
        } else if (id >= 3208) {
            for (const unsigned phase : {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
                const auto *text_entry = find_reaction_text(id, phase, true);
                assert(text_entry != nullptr);
                check_reaction_choices(text_entry->reaction, 150);
                const auto *reply_entry = find_reaction_reply_options(id, phase);
                assert(reply_entry != nullptr);
                for (const auto &branch : reply_entry->by_reaction) {
                    check_followup_choices(branch, 150, text_entry->reaction);
                }
            }
        } else {
            if (id < 3207) {
                const auto *opening_entry = find_reaction_text(id, FIELD_WEB_DAILY_OPENING, false);
                assert(opening_entry != nullptr);
                check_reaction_choices(opening_entry->reaction, 150);
            }
            for (const unsigned phase : {FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
                const auto *text_entry = find_reaction_text(id, phase, true);
                assert(text_entry != nullptr);
                check_reaction_choices(text_entry->reaction, 150);
                const auto *reply_entry = find_reaction_reply_options(id, phase);
                assert(reply_entry != nullptr);
                for (const auto &branch : reply_entry->by_reaction) {
                    check_followup_choices(branch, 150, text_entry->reaction);
                }
            }
        }
    }

    const auto check_contextual = [](uint16_t id, unsigned phase) {
        const auto *text_entry = find_reaction_text(id, phase, true);
        assert(text_entry != nullptr);
        check_reaction_choices(text_entry->reaction, 150);
        const auto *reply_entry = find_reaction_reply_options(id, phase);
        assert(reply_entry != nullptr);
        for (const auto &branch : reply_entry->by_reaction) {
            check_followup_choices(branch, 150, text_entry->reaction);
        }
    };
    const auto check_legacy = [](uint16_t id) {
        const auto *text_entry = find_legacy_reaction(id);
        assert(text_entry != nullptr);
        check_reaction_choices(text_entry->reaction, 150);
        const auto *reply_entry = find_authored_legacy_reply_options(id);
        assert(reply_entry != nullptr);
        for (const auto &branch : reply_entry->by_reaction) {
            check_followup_choices(branch, 150, text_entry->reaction);
        }
    };

    for (uint16_t id = 3000; id <= 3019; ++id) {
        const bool archive_origin = id == 3000 || id == 3006 || id == 3011 || id == 3017;
        check_contextual(id, archive_origin ? FIELD_WEB_DAILY_REVIVED : FIELD_WEB_DAILY_OPENING);
        check_contextual(id, archive_origin ? FIELD_WEB_DAILY_ADMIN : FIELD_WEB_DAILY_MIDDLE);
        check_contextual(id, FIELD_WEB_DAILY_CLOSING);
    }
    for (uint16_t id = 3400; id <= 3403; ++id) {
        check_legacy(id);
        for (const unsigned phase : {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_REVIVED, FIELD_WEB_DAILY_CLOSING}) {
            check_contextual(id, phase);
        }
        const auto *opening_entry = find_reaction_text(id, FIELD_WEB_DAILY_OPENING, true);
        assert(opening_entry != nullptr);
        assert(opening_entry->wording_phase == FIELD_WEB_DAILY_HISTORY_TEXT);
    }
    for (uint16_t id = 3300; id <= 3305; ++id) {
        check_legacy(id);
        for (const unsigned phase : {FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
            check_contextual(id, phase);
        }
    }
    for (uint16_t id = 3340; id <= 3347; ++id) {
        check_legacy(id);
        for (const unsigned phase : {FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
            check_contextual(id, phase);
        }
    }
    for (uint16_t id = 3348; id <= 3356; ++id) {
        for (const unsigned phase : {FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING}) {
            check_contextual(id, phase);
        }
    }

    for (const auto &campaign : field_web_campaigns) {
        std::map<std::u16string_view, uint16_t> wordings;
        for (const auto &topic : conversations)
            if (!add_wording(wordings, topic)) return 1;
        for (const auto &row : long_campaign_discussions)
            if ((!row.campaign || std::string_view(row.campaign) == campaign.id) &&
                !add_wording(wordings, row.conversation)) return 1;
    }
}
