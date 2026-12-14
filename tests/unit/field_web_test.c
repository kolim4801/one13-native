#include "FieldWebModel.h"
#include "FieldWebProfile.h"
#include "FieldWebEncounter.h"
#include <assert.h>

static void navigation(void)
{
    struct FieldWebState site = field_web_home();
    assert(site.page == FIELD_WEB_DIRECTORY);
    assert(!field_web_open(&site, FIELD_WEB_PAGE_COUNT));
    for (int page = FIELD_WEB_COURIER; page < FIELD_WEB_PAGE_COUNT; page++) {
        assert(field_web_open(&site, page));
        assert((int)site.page == page && site.detail == -1 && site.filter == 0);
        field_web_back(&site);
        assert(site.page == FIELD_WEB_DIRECTORY);
    }

    assert(field_web_open(&site, FIELD_WEB_FORUM));
    assert(!field_web_open_thread(&site, FIELD_WEB_EVENT_THREAD, false));
    assert(!field_web_open_thread(&site, FIELD_WEB_UPDATE_THREAD, false));
    assert(field_web_open_thread(&site, FIELD_WEB_EVENT_THREAD, true));
    struct FieldWebFundraiser fundraiser = {0};
    assert(field_web_draft_tone(&site, &fundraiser, FIELD_WEB_DRY));
    assert(field_web_start_fundraiser(&fundraiser, 1));
    assert(field_web_draft_tone(&site, &fundraiser, FIELD_WEB_DRY));
    assert(site.pending_tone == FIELD_WEB_DRY && fundraiser.fans == 0);
    field_web_back(&site);
    assert(site.detail == FIELD_WEB_EVENT_THREAD && site.pending_tone == -1);
    field_web_back(&site);
    assert(site.page == FIELD_WEB_FORUM && site.detail == -1);
    assert(field_web_archive(&site));
    assert(!field_web_open_thread(&site, 0, true));
    field_web_back(&site);
    assert(site.page == FIELD_WEB_FORUM && !site.archive);
    assert(field_web_open_thread(&site, FIELD_WEB_FOURTH_POST, false));
    field_web_back(&site);

    assert(field_web_open(&site, FIELD_WEB_DEPOT));
    assert(field_web_filter(&site, 2));
    assert(!field_web_filter(&site, FIELD_WEB_DEPOT_FILTER_COUNT));
    assert(site.filter == 2);
}

static void fundraiser_replies(void)
{
    struct FieldWebFundraiser fundraiser = {0};
    assert(field_web_reply(&fundraiser, FIELD_WEB_FOURTH_POST, FIELD_WEB_DRY, false));
    assert(field_web_start_fundraiser(&fundraiser, 1));
    assert(!field_web_start_fundraiser(&fundraiser, 0));
    assert(field_web_reply(&fundraiser, 0, FIELD_WEB_DRY, false));
    const unsigned fans = fundraiser.fans;
    assert(fans > 0);
    assert(!field_web_reply(&fundraiser, 0, FIELD_WEB_KIND, false));
    assert(field_web_reply(&fundraiser, FIELD_WEB_EVENT_THREAD, FIELD_WEB_DRY, true));
    assert(fundraiser.fans == fans);
    assert(field_web_reply(&fundraiser, FIELD_WEB_UPDATE_THREAD, FIELD_WEB_KIND, true));
    assert(fundraiser.fans > fans);
}

static void shared_reputation(void)
{
    assert(field_web_reputation_delta(true, 0) > 0);
    assert(field_web_reputation_delta(false, 0) < 0);
    assert(field_web_reputation_delta(false, 1) < field_web_reputation_delta(false, 0));
    assert(field_web_reputation_delta(true, 2) < 0);

    struct FieldWebRecord log[8] = {0};
    size_t count = 0;
    const uint64_t arulco = field_web_hash("ja2-113");
    const uint64_t tracona = field_web_hash("tracona-ub");
    assert(arulco != tracona);
    const struct FieldWebRecord won = {arulco, 1, 23, FIELD_WEB_BATTLE, 5, 0};
    const struct FieldWebRecord lost = {tracona, 1, 23, FIELD_WEB_BATTLE, -8, 0};
    const struct FieldWebRecord dead = {tracona, 1, 6, FIELD_WEB_DEATH, -12, 0};
    const struct FieldWebRecord repeat = {tracona, 2, 23, FIELD_WEB_BATTLE, 5, 0};
    const struct FieldWebRecord reply = {tracona, 1, 4, FIELD_WEB_REPLY, 4, FIELD_WEB_KIND};
    assert(field_web_push(log, &count, 8, won));
    assert(!field_web_push(log, &count, 8, won));
    assert(field_web_push(log, &count, 8, lost));
    assert(!field_web_push(log, &count, 8, lost));
    assert(field_web_push(log, &count, 8, dead));
    assert(!field_web_push(log, &count, 8, dead));
    assert(field_web_push(log, &count, 8, repeat));
    assert(field_web_push(log, &count, 8, reply));
    assert(field_web_reputation(log, count) == -10);
    assert(field_web_followers(log, count) == 4);
}

static void support_credit(void)
{
    size_t count = 0;
    struct FieldWebRecord log[8] = {0};
    const uint64_t arulco = field_web_hash("ja2-113");
    const uint64_t tracona = field_web_hash("tracona-ub");
    struct FieldWebRecord offer = {0};
    assert(!field_web_support_offer(log, count, arulco, 1, 8, &offer));

    const struct FieldWebRecord reply = {arulco, 1, 2, FIELD_WEB_REPLY, 4, FIELD_WEB_PLAIN};
    assert(field_web_push(log, &count, 8, reply));
    assert(!field_web_support_offer(log, count, arulco, 1, 7, &offer));
    assert(field_web_support_offer(log, count, arulco, 1, 8, &offer));
    assert(offer.kind == FIELD_WEB_RESERVATION && offer.value > 0 && offer.value <= 500 && offer.detail == 4);
    const int normal = offer.value;
    assert(field_web_adjusted_support_offer(log, count, arulco, 1, 8, 115, &offer) && offer.value > normal);
    assert(field_web_adjusted_support_offer(log, count, arulco, 1, 8, 75, &offer) && offer.value < normal);
    assert(field_web_support_offer(log, count, arulco, 1, 8, &offer));
    assert(field_web_push(log, &count, 8, offer));
    assert(!field_web_support_offer(log, count, arulco, 1, 8, &offer));
    assert(!field_web_support_offer(log, count, tracona, 2, 8, &offer));

    const struct FieldWebRecord post = {tracona, 2, 2, FIELD_WEB_REPLY, 1, FIELD_WEB_PLAIN};
    assert(field_web_push(log, &count, 8, post));
    assert(!field_web_support_offer(log, count, arulco, 1, 10, &offer));
    assert(field_web_support_offer(log, count, tracona, 2, 8, &offer));
    assert(offer.detail == 5 && offer.value < 100);
}

static void forum_across_runs(void)
{
    const uint64_t campaign = field_web_hash("ja2-113");
    const uint64_t other = field_web_hash("tracona-expanded");
    struct FieldWebRecord log[72] = {0};
    struct FieldWebForumPostChoice pool[42];
    bool seen[42] = {false};
    size_t count = 0;
    for (unsigned index = 0; index < 42; ++index)
        pool[index] = (struct FieldWebForumPostChoice){1000 + (int)index, index >= 38};

    for (uint64_t run = 1; run <= 11; ++run) {
        int selected[FIELD_WEB_FORUM_SIZE] = {0};
        for (unsigned slot = 0; slot < FIELD_WEB_FORUM_SIZE; ++slot) {
            selected[slot] = field_web_pick_forum_post(log, count, campaign, run,
                                                       pool, 42, slot, selected);
            assert(selected[slot] >= 1000 && selected[slot] < 1042);
            const unsigned index = (unsigned)(selected[slot] - 1000);
            if (run <= 10 || slot < 2) assert(!seen[index]);
            seen[index] = true;
            const struct FieldWebRecord record = field_web_forum_slot(campaign, run, slot, selected[slot]);
            assert(field_web_push(log, &count, 72, record));
        }
        for (unsigned slot = 0; slot < FIELD_WEB_FORUM_SIZE; ++slot)
            assert(field_web_pick_forum_post(log, count, campaign, run, pool, 42, slot, selected) == selected[slot]);
    }

    unsigned first_cycle = 0;
    for (unsigned index = 0; index < 42; ++index) first_cycle += seen[index];
    assert(first_cycle == 42);
    const int selected[FIELD_WEB_FORUM_SIZE] = {0};
    const int other_post = field_web_pick_forum_post(log, count, other, 11, pool, 42, 0, selected);
    assert(other_post >= 1038);

    const struct FieldWebRecord first = field_web_forum_reply(campaign, 11, 1000);
    const struct FieldWebRecord replay = field_web_forum_reply(campaign, 12, 1000);
    assert(field_web_push(log, &count, 72, first));
    assert(!field_web_push(log, &count, 72, first));
    assert(field_web_push(log, &count, 72, replay));
    assert(field_web_push(log, &count, 72, field_web_forum_reply(other, 11, 1000)));
    assert(field_web_followers(log, count) == 0);
}

static void legacy_outcome_migration(void)
{
    struct FieldWebRecord outcome = {87, 0, 29, FIELD_WEB_BATTLE, 5, 0};
    const struct FieldWebRecord log[] = {outcome};
    assert(field_web_known_outcome(log, 1, outcome));
    outcome.run = FIELD_WEB_LEGACY_RUN_TAG | 81;
    assert(field_web_known_outcome(log, 1, outcome));
    outcome.run = 82;
    assert(!field_web_known_outcome(log, 1, outcome));
    outcome.run = FIELD_WEB_LEGACY_RUN_TAG | 81;
    ++outcome.campaign;
    assert(!field_web_known_outcome(log, 1, outcome));
    --outcome.campaign;
    outcome.kind = FIELD_WEB_DEATH;
    assert(!field_web_known_outcome(log, 1, outcome));
}

static void daily_replies_follow_their_actual_topic(void)
{
    const uint64_t campaign = 7, run = 11;
    const uint32_t root = 2110;
    const uint64_t old_key = UINT64_C(0x1800000000000000) | ((uint64_t)root << 1);
    const struct FieldWebRecord old[] = {
        {campaign, run, old_key, FIELD_WEB_REPLY, 0, 0},
        {campaign, run, old_key, FIELD_WEB_FORUM_REPLY_TIME, 6004, 2220},
    };
    const struct FieldWebRecord same = field_web_daily_reply(old, 2, campaign, run, root, 3002, false);
    const struct FieldWebRecord story = field_web_daily_reply(old, 2, campaign, run, root, 3200, false);
    const struct FieldWebRecord fresh = field_web_daily_reply(NULL, 0, campaign, run, root, 3002, false);
    const struct FieldWebRecord other_phase = field_web_daily_reply(old, 2, campaign, run, root, 3200, true);
    assert(same.key == old_key);
    assert(story.key != old_key && story.key != fresh.key && story.key != other_phase.key);
    assert(fresh.key != old_key);
}

static void daily_replies_distinguish_posts_in_the_same_thread(void)
{
    const uint64_t campaign = 7, run = 11;
    const uint32_t root = 2110;
    const uint16_t content = 3002;
    const struct FieldWebRecord opener = field_web_daily_reply(NULL, 0, campaign, run, root, content, 0);
    const struct FieldWebRecord admin = field_web_daily_reply(NULL, 0, campaign, run, root, content, 1);
    const struct FieldWebRecord revived = field_web_daily_reply(NULL, 0, campaign, run, root, content, 2);
    const struct FieldWebRecord middle = field_web_daily_reply(NULL, 0, campaign, run, root, content, 3);
    const struct FieldWebRecord closing = field_web_daily_reply(NULL, 0, campaign, run, root, content, 4);
    const struct FieldWebRecord fork = field_web_daily_reply(NULL, 0, campaign, run, root, content + 1, 4);
    const struct FieldWebRecord reused = field_web_daily_reply(NULL, 0, campaign, run, root + 1, content, 4);

    assert(opener.key != admin.key && admin.key != revived.key && revived.key != middle.key);
    assert(middle.key != closing.key && closing.key != fork.key && closing.key != reused.key);
    const uint64_t legacy_reaction = field_web_daily_reply_key(root, content, FIELD_WEB_DAILY_EXTRA);
    const uint64_t middle_reaction = field_web_daily_reply_key(root, content,
        FIELD_WEB_DAILY_REACTION_BASE + FIELD_WEB_DAILY_MIDDLE);
    const uint64_t closing_reaction = field_web_daily_reply_key(root, content,
        FIELD_WEB_DAILY_REACTION_BASE + FIELD_WEB_DAILY_CLOSING);
    assert(middle_reaction != middle.key && closing_reaction != closing.key);
    assert(middle_reaction != closing_reaction && middle_reaction != legacy_reaction &&
           closing_reaction != legacy_reaction);
    const struct FieldWebRecord history[] = { middle };
    assert(field_web_find(history, 1, middle) && !field_web_find(history, 1, closing));

    assert(field_web_daily_text_version(content, FIELD_WEB_DAILY_ADMIN) == 6005);
    assert(field_web_daily_text_content(6005) == content && field_web_daily_text_phase(6005) == 1);
    for (unsigned phase = 0; phase < FIELD_WEB_DAILY_PHASE_COUNT; ++phase) {
        const int version = field_web_daily_text_version(UINT16_MAX, phase);
        assert(field_web_daily_text_valid(version));
        assert(field_web_daily_text_content(version) == UINT16_MAX);
        assert(field_web_daily_text_phase(version) == phase);
    }
    assert(!field_web_daily_text_valid(FIELD_WEB_DAILY_TEXT_TAG + 1));
    assert(!field_web_daily_text_valid(2 * FIELD_WEB_DAILY_TEXT_TAG));
    assert(!field_web_daily_text_valid(FIELD_WEB_DAILY_REACTION_TEXT_TAG + FIELD_WEB_DAILY_TEXT_TAG));
    assert(field_web_daily_message_phase(false, 0, false) == FIELD_WEB_DAILY_OPENING);
    assert(field_web_daily_message_phase(false, 1, false) == FIELD_WEB_DAILY_MIDDLE);
    assert(field_web_daily_message_phase(false, 2, false) == FIELD_WEB_DAILY_CLOSING);
    assert(field_web_daily_message_phase(true, 0, false) == FIELD_WEB_DAILY_REVIVED);
    assert(field_web_daily_message_phase(true, 1, true) == FIELD_WEB_DAILY_ADMIN);
    assert(field_web_daily_message_phase(true, 1, false) == FIELD_WEB_DAILY_MIDDLE);
}

static void saved_followups_keep_their_reaction_variant(void)
{
    const unsigned phases[] = {
        FIELD_WEB_DAILY_EXTRA,
        FIELD_WEB_DAILY_REACTION_BASE + FIELD_WEB_DAILY_OPENING,
        FIELD_WEB_DAILY_REACTION_BASE + FIELD_WEB_DAILY_MIDDLE,
        FIELD_WEB_DAILY_REACTION_BASE + FIELD_WEB_DAILY_CLOSING,
        FIELD_WEB_DAILY_PHASE_COUNT - 1
    };
    for (unsigned i = 0; i < sizeof phases / sizeof *phases; ++i) {
        const unsigned phase = phases[i];
        const int old = field_web_daily_text_version(UINT16_MAX, phase);
        assert(field_web_daily_text_variant(old) == -1);
        for (unsigned tone = 0; tone < FIELD_WEB_TONE_COUNT; ++tone) {
            const int version = field_web_daily_variant_text_version(UINT16_MAX, phase, tone);
            assert(field_web_daily_text_valid(version));
            assert(field_web_daily_text_content(version) == UINT16_MAX);
            assert(field_web_daily_text_phase(version) == phase);
            assert(field_web_daily_text_variant(version) == (int)tone);
        }
    }
    assert(!field_web_daily_text_valid(
        field_web_daily_variant_text_version(UINT16_MAX, FIELD_WEB_DAILY_EXTRA, FIELD_WEB_KIND) + 1));

    for (unsigned tone = 0; tone < FIELD_WEB_TONE_COUNT; ++tone) {
        const int legacy = field_web_daily_variant_text_version(UINT16_MAX, FIELD_WEB_DAILY_EXTRA, tone);
        const int authored = field_web_daily_authored_legacy_text_version(UINT16_MAX, tone);
        assert(authored != legacy && field_web_daily_text_valid(authored));
        assert(field_web_daily_text_content(authored) == UINT16_MAX);
        assert(field_web_daily_text_phase(authored) == FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT);
        assert(field_web_daily_text_variant(authored) == (int)tone);
        assert(field_web_daily_text_phase(legacy) == FIELD_WEB_DAILY_EXTRA);
    }
    assert(!field_web_daily_text_valid(
        field_web_daily_authored_legacy_text_version(UINT16_MAX, FIELD_WEB_KIND) + 1));
}

static void encounters_are_local_to_the_save(void)
{
    uint8_t older[FIELD_WEB_ENCOUNTER_SIZE + 1] = {0};
    uint8_t later[FIELD_WEB_ENCOUNTER_SIZE + 1] = {0};
    char copy[FIELD_WEB_ENCOUNTER_SIZE];
    later[FIELD_WEB_ENCOUNTER_SIZE] = 0x95;

    field_web_note_encounter(older, 101);
    assert(!field_web_has_encounter(older, 101));
    field_web_clear_encounters(later);
    field_web_note_encounter(later, 0);
    field_web_note_encounter(later, 101);
    field_web_note_encounter(later, 254);
    field_web_note_encounter(later, 255);
    assert(field_web_has_encounter(later, 0));
    assert(field_web_has_encounter(later, 101));
    assert(field_web_has_encounter(later, 254));
    assert(!field_web_has_encounter(later, 102));
    assert(!field_web_has_encounter(later, 255));
    assert(later[FIELD_WEB_ENCOUNTER_SIZE] == 0x95);

    memcpy(copy, later, sizeof copy);
    field_web_note_encounter(later, 101);
    assert(memcmp(copy, later, sizeof copy) == 0);
    field_web_clear_encounters(later);
    assert(!field_web_has_encounter(later, 101));
    memcpy(later, copy, sizeof copy);
    assert(field_web_has_encounter(later, 101));
    assert(!field_web_has_encounter(older, 101));
}

int main(void)
{
    navigation();
    fundraiser_replies();
    shared_reputation();
    support_credit();
    forum_across_runs();
    daily_replies_follow_their_actual_topic();
    daily_replies_distinguish_posts_in_the_same_thread();
    saved_followups_keep_their_reaction_variant();
    encounters_are_local_to_the_save();
    legacy_outcome_migration();
    return 0;
}
