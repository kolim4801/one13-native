#include "FieldWebCampaign.h"
#include "FieldWebModel.h"
#include "FieldWebProfile.h"
#include <cassert>
#include <iterator>
#include <set>
#include <string_view>
#include <utility>

using CHAR16 = char16_t;
#include "FieldWebForum.h"

struct ReplySet {
    uint16_t content;
    unsigned phase;
    const CHAR16 *choices[FIELD_WEB_TONE_COUNT];
};

static const ReplySet replies[] = {
#include "FieldWebAmbientReplies.inc"
#include "FieldWebCampaignIntroReplies.inc"
};

int main()
{
    std::set<int> pending;
    std::set<std::u16string_view> wording;
    std::set<std::pair<std::string_view, unsigned>> campaign_topics;
    for (const auto &campaign : field_web_campaigns)
        for (unsigned voice = 0; voice < std::size(forum_authors); ++voice)
            assert(campaign_topics.emplace(campaign.id, voice).second);

    for (const auto &post : forum_posts)
        assert(pending.insert(post.id).second);
    for (const auto &post : forum_local_posts) {
        assert(campaign_topics.erase({post.campaign, post.voice}) == 1);
        assert(post.reply_content != 0);
        assert(pending.insert(post.reply_content).second);
    }
    assert(campaign_topics.empty());

    for (const auto &set : replies) {
        assert(pending.erase(set.content) == 1);
        assert(set.phase == FIELD_WEB_DAILY_OPENING_TEXT);
        const int version = field_web_daily_text_version(set.content, set.phase);
        assert(field_web_daily_text_valid(version));
        assert(field_web_daily_text_content(version) == set.content);
        assert(field_web_daily_text_phase(version) == set.phase);
        for (const auto *choice : set.choices) {
            assert(choice && *choice);
            assert(wording.insert(choice).second);
        }
    }

    assert(pending.empty());
}
