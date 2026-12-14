#include "FieldWebConduct.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

static void check_scores(struct FieldWebConductScores score, int professional, int unpredictable, int ruthless)
{
    assert(score.professional == professional);
    assert(score.unpredictable == unpredictable);
    assert(score.ruthless == ruthless);
}

static struct FieldWebRecord make_reply(uint64_t campaign, uint64_t run, int post, int context, int tone)
{
    struct FieldWebRecord record = field_web_forum_reply(campaign, run, post);
    record.detail = field_web_conduct_detail(context, tone);
    return record;
}

static void test_detail(void)
{
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_BANTER_1, 0) == 12);
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_BANTER_4, 3) == 27);
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_VICTORY, 0) == 28);
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_LOSS, 2) == 34);
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_CONTACT, 3) == 39);
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_CONTRIBUTION, 0) == 40);
    for (int detail = 0; detail <= 43; ++detail) {
        assert(field_web_conduct_detail_valid(detail));
        assert(field_web_conduct_context(detail) == detail / 4);
        assert(field_web_conduct_tone(detail) == detail % 4);
        assert(field_web_conduct_detail(detail / 4, detail % 4) == detail);
        if (detail < 12)
            check_scores(field_web_conduct_delta(detail), 0, 0, 0);
    }
    assert(!field_web_conduct_detail_valid(-1));
    assert(!field_web_conduct_detail_valid(44));
    assert(field_web_conduct_tone(INT_MIN) == -1);
    assert(field_web_conduct_context(INT_MAX) == -1);
    assert(field_web_conduct_detail(-1, 2) == -1);
    assert(field_web_conduct_detail(FIELD_WEB_CONDUCT_CONTEXT_COUNT, 0) == -1);
    assert(field_web_conduct_detail(9, -1) == -1);
    assert(field_web_conduct_detail(9, 4) == -1);
    check_scores(field_web_conduct_delta(INT_MAX), 0, 0, 0);
}

static void test_cross_campaign_replies(void)
{
    struct FieldWebRecord log[8] = {{0}};
    size_t count = 0;
    const struct FieldWebRecord friendly = make_reply(1, 4, 12, FIELD_WEB_CONDUCT_LOSS, 3);
    const struct FieldWebRecord dry = make_reply(2, 8, 41, FIELD_WEB_CONDUCT_BANTER_1, 1);
    const struct FieldWebRecord callous = make_reply(2, 8, 83, FIELD_WEB_CONDUCT_LOSS, 2);
    const struct FieldWebRecord legacy = make_reply(1, 4, 15, FIELD_WEB_CONDUCT_LEGACY_2, 1);
    const struct FieldWebRecord battle = {1, 4, 10, FIELD_WEB_BATTLE, 100, friendly.detail};
    assert(field_web_push(log, &count, 8, friendly));
    assert(field_web_push(log, &count, 8, dry));
    assert(field_web_push(log, &count, 8, callous));
    assert(field_web_push(log, &count, 8, legacy));
    assert(field_web_push(log, &count, 8, battle));
    check_scores(field_web_conduct_scores(log, count), 1, -1, 1);
    assert(field_web_conduct_mode(field_web_conduct_scores(log, count)) == FIELD_WEB_CONDUCT_MIXED);
    assert(!field_web_push(log, &count, 8, friendly));
    const struct FieldWebRecord later = make_reply(1, 5, 12, FIELD_WEB_CONDUCT_LOSS, 3);
    assert(field_web_push(log, &count, 8, later));
    struct FieldWebRecord saved[8];
    memcpy(saved, log, sizeof(saved));
    check_scores(field_web_conduct_scores(log, count), 4, -3, -1);
    check_scores(field_web_conduct_scores(log, count), 4, -3, -1);
    assert(memcmp(saved, log, sizeof(saved)) == 0);
    assert(count == 6);

    const struct FieldWebConductScores respectful =
        field_web_conduct_delta(field_web_conduct_detail(FIELD_WEB_CONDUCT_VICTORY, 0));
    assert(respectful.professional > 0);
    const struct FieldWebConductScores banter =
        field_web_conduct_delta(field_web_conduct_detail(FIELD_WEB_CONDUCT_BANTER_3, 2));
    assert(banter.unpredictable > 0 && banter.ruthless < 0);
    const struct FieldWebConductScores mean = field_web_conduct_delta(callous.detail);
    assert(mean.professional < 0 && mean.unpredictable < 0 && mean.ruthless > 0);
    check_scores(field_web_conduct_scores(NULL, 0), 0, 0, 0);
}

static void test_mode_and_fundraiser(void)
{
    assert(field_web_conduct_mode((struct FieldWebConductScores){0, 0, 0}) == FIELD_WEB_CONDUCT_MIXED);
    assert(field_web_conduct_mode((struct FieldWebConductScores){3, 0, 0}) == FIELD_WEB_CONDUCT_MIXED);
    assert(field_web_conduct_mode((struct FieldWebConductScores){4, 3, 0}) == FIELD_WEB_CONDUCT_MIXED);
    assert(field_web_conduct_mode((struct FieldWebConductScores){4, 4, 0}) == FIELD_WEB_CONDUCT_MIXED);
    assert(field_web_conduct_mode((struct FieldWebConductScores){4, 2, 2}) == FIELD_WEB_CONDUCT_PROFESSIONAL);
    assert(field_web_conduct_mode((struct FieldWebConductScores){-3, 4, 1}) == FIELD_WEB_CONDUCT_UNPREDICTABLE);
    assert(field_web_conduct_mode((struct FieldWebConductScores){3, 0, 5}) == FIELD_WEB_CONDUCT_RUTHLESS);
    assert(field_web_conduct_mode((struct FieldWebConductScores){INT_MAX, INT_MIN, INT_MIN}) ==
           FIELD_WEB_CONDUCT_PROFESSIONAL);

    assert(field_web_conduct_support_percent(FIELD_WEB_CONDUCT_MIXED, 1, 2, 3) == 100);
    assert(field_web_conduct_support_percent(FIELD_WEB_CONDUCT_PROFESSIONAL, 1, 2, 3) == 115);
    assert(field_web_conduct_support_percent(FIELD_WEB_CONDUCT_RUTHLESS, 1, 2, 3) == 75);
    bool raised = false, lowered = false;
    for (uint64_t week = 1; week <= 52; ++week) {
        const unsigned swing = field_web_conduct_support_percent(FIELD_WEB_CONDUCT_UNPREDICTABLE, 1, 2, week);
        assert(swing == field_web_conduct_support_percent(FIELD_WEB_CONDUCT_UNPREDICTABLE, 1, 2, week));
        assert(swing >= 90 && swing <= 110);
        raised |= swing > 100;
        lowered |= swing < 100;
    }
    assert(raised && lowered);
    const unsigned last = field_web_conduct_support_percent(FIELD_WEB_CONDUCT_UNPREDICTABLE,
                                                            UINT64_MAX, UINT64_MAX, UINT64_MAX);
    assert(last >= 90 && last <= 110);
}

static void test_mail_replies(void)
{
    const int dry = field_web_conduct_detail(FIELD_WEB_CONDUCT_LOSS, FIELD_WEB_CONDUCT_DRY);
    const struct FieldWebRecord mail = {2, 8, 41, FIELD_WEB_MAIL_REPLY, dry, 2000};
    const struct FieldWebRecord forum = make_reply(1, 4, 12, FIELD_WEB_CONDUCT_CONTACT, FIELD_WEB_CONDUCT_KIND);
    struct FieldWebRecord log[3];
    size_t count = 0;
    assert(field_web_push(log, &count, 3, mail));
    assert(field_web_push(log, &count, 3, forum));
    check_scores(field_web_conduct_scores(log, count), 1, 2, -1);
    assert(!field_web_push(log, &count, 3, mail));
    assert(field_web_find(log, count, mail)->detail == 2000);
    check_scores(field_web_conduct_scores(log, count), 1, 2, -1);
}

static void test_mine_contributions(void)
{
    const int favor = field_web_conduct_detail(FIELD_WEB_CONDUCT_CONTRIBUTION, FIELD_WEB_CONDUCT_SELF_OR_CALLOUS);
    const struct FieldWebRecord log[] = {
        {1, 1, 11, FIELD_WEB_MINE_PENDING, 75, 0},
        {1, 1, 12, FIELD_WEB_MINE_PAID, 75, 2},
        {1, 1, 13, FIELD_WEB_MINE_PAID, 200, 0},
        {2, 2, 14, FIELD_WEB_MINE_CANCELLED, 0, 0},
        {2, 2, 15, FIELD_WEB_MAIL_REPLY, favor, 2000},
    };
    check_scores(field_web_conduct_scores(log, sizeof(log) / sizeof(log[0])), -1, 0, 2);
}

static void test_warning(void)
{
    struct FieldWebRecord reply = make_reply(1, 2, 12, FIELD_WEB_CONDUCT_LOSS, 0);
    for (int detail = 0; detail <= 40; ++detail) {
        reply.detail = detail;
        assert(field_web_conduct_warn(&reply) == (detail == 33 || detail == 34));
    }
    reply.detail = 34;
    reply.kind = FIELD_WEB_DEATH;
    assert(!field_web_conduct_warn(&reply));
    assert(!field_web_conduct_warn(NULL));
}

static void test_full_profile_width(void)
{
    static struct FieldWebRecord log[FIELD_WEB_PROFILE_LIMIT];
    for (int post = 0; post < FIELD_WEB_PROFILE_LIMIT; ++post)
        log[post] = make_reply(1, 2, post, FIELD_WEB_CONDUCT_LOSS, 2);
    check_scores(field_web_conduct_scores(log, FIELD_WEB_PROFILE_LIMIT),
                 -2 * FIELD_WEB_PROFILE_LIMIT, -FIELD_WEB_PROFILE_LIMIT, 3 * FIELD_WEB_PROFILE_LIMIT);
}

int main(void)
{
    test_detail();
    test_cross_campaign_replies();
    test_mail_replies();
    test_mine_contributions();
    test_mode_and_fundraiser();
    test_warning();
    test_full_profile_width();
    puts("FieldWeb conduct tests passed");
    return 0;
}
