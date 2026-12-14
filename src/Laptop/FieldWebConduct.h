/* JA2 Native Port shared Field Web conduct from forum and mail replies. */
#ifndef JA2N_FIELD_WEB_CONDUCT_H
#define JA2N_FIELD_WEB_CONDUCT_H

#include "FieldWebProfile.h"

enum FieldWebConductContext {
    FIELD_WEB_CONDUCT_LEGACY_0 = 0,
    FIELD_WEB_CONDUCT_LEGACY_1 = 1,
    FIELD_WEB_CONDUCT_LEGACY_2 = 2,
    FIELD_WEB_CONDUCT_BANTER_1 = 3,
    FIELD_WEB_CONDUCT_BANTER_2 = 4,
    FIELD_WEB_CONDUCT_BANTER_3 = 5,
    FIELD_WEB_CONDUCT_BANTER_4 = 6,
    FIELD_WEB_CONDUCT_VICTORY = 7,
    FIELD_WEB_CONDUCT_LOSS = 8,
    FIELD_WEB_CONDUCT_CONTACT = 9,
    FIELD_WEB_CONDUCT_CONTRIBUTION,
    FIELD_WEB_CONDUCT_CONTEXT_COUNT
};

enum {
    FIELD_WEB_CONDUCT_PLAIN = 0,
    FIELD_WEB_CONDUCT_DRY = 1,
    FIELD_WEB_CONDUCT_SELF_OR_CALLOUS = 2,
    FIELD_WEB_CONDUCT_KIND = 3,
    FIELD_WEB_CONDUCT_TONE_COUNT
};

enum FieldWebConductMode {
    FIELD_WEB_CONDUCT_MIXED,
    FIELD_WEB_CONDUCT_PROFESSIONAL,
    FIELD_WEB_CONDUCT_UNPREDICTABLE,
    FIELD_WEB_CONDUCT_RUTHLESS
};

struct FieldWebConductScores {
    int professional;
    int unpredictable;
    int ruthless;
};

static inline bool field_web_conduct_detail_valid(int detail)
{
    return detail >= 0 && detail < FIELD_WEB_CONDUCT_CONTEXT_COUNT * FIELD_WEB_CONDUCT_TONE_COUNT;
}

static inline int field_web_conduct_detail(int context, int tone)
{
    if (context < 0 || context >= FIELD_WEB_CONDUCT_CONTEXT_COUNT ||
        tone < 0 || tone >= FIELD_WEB_CONDUCT_TONE_COUNT)
        return -1;
    return context * FIELD_WEB_CONDUCT_TONE_COUNT + tone;
}

static inline int field_web_conduct_tone(int detail)
{
    return field_web_conduct_detail_valid(detail) ? detail % FIELD_WEB_CONDUCT_TONE_COUNT : -1;
}

static inline int field_web_conduct_context(int detail)
{
    return field_web_conduct_detail_valid(detail) ? detail / FIELD_WEB_CONDUCT_TONE_COUNT : -1;
}

static inline struct FieldWebConductScores field_web_conduct_delta(int detail)
{
    /* Rows are contexts. Columns are plain, dry, self-deprecating (callous after
       a loss), and kind. Saved legacy details retain their tone and have zero impact. */
    static const struct FieldWebConductScores changes
        [FIELD_WEB_CONDUCT_CONTEXT_COUNT][FIELD_WEB_CONDUCT_TONE_COUNT] = {
        {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
        {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
        {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
        {{1, -1, 0}, {0, 2, 0}, {-1, 1, -1}, {1, -1, -1}},
        {{1, 0, 0}, {0, 1, 0}, {0, 2, -1}, {1, 0, -2}},
        {{1, -1, 0}, {-1, 2, 0}, {0, 2, -1}, {1, -1, -1}},
        {{1, -1, 0}, {0, 2, 0}, {0, 1, -1}, {1, 0, -1}},
        {{2, -1, 0}, {0, 2, 0}, {0, 1, -1}, {2, 0, -1}},
        {{2, -1, -1}, {-1, 2, 1}, {-2, -1, 3}, {3, -2, -2}},
        {{2, -1, 0}, {0, 1, 0}, {0, 2, -1}, {2, 0, -2}},
        {{1, -1, 0}, {0, 2, 0}, {-2, 0, 2}, {1, 0, -1}}
    };
    const struct FieldWebConductScores neutral = {0, 0, 0};
    if (!field_web_conduct_detail_valid(detail))
        return neutral;
    return changes[field_web_conduct_context(detail)][field_web_conduct_tone(detail)];
}

static inline struct FieldWebConductScores field_web_conduct_scores(const struct FieldWebRecord *log,
                                                                    size_t count)
{
    struct FieldWebConductScores scores = {0, 0, 0};
    for (size_t i = 0; i < count; ++i) {
        if (log[i].kind == FIELD_WEB_MINE_PAID) {
            scores.professional += log[i].detail;
            continue;
        }
        if (log[i].kind == FIELD_WEB_MINE_CANCELLED) {
            scores.professional -= 1;
            continue;
        }
        if (log[i].kind != FIELD_WEB_REPLY && log[i].kind != FIELD_WEB_MAIL_REPLY)
            continue;
        const int detail = log[i].kind == FIELD_WEB_MAIL_REPLY ? log[i].value : log[i].detail;
        const struct FieldWebConductScores delta = field_web_conduct_delta(detail);
        scores.professional += delta.professional;
        scores.unpredictable += delta.unpredictable;
        scores.ruthless += delta.ruthless;
    }
    return scores;
}

static inline enum FieldWebConductMode field_web_conduct_mode(struct FieldWebConductScores scores)
{
    const int64_t professional = scores.professional;
    const int64_t unpredictable = scores.unpredictable;
    const int64_t ruthless = scores.ruthless;
    if (professional >= 4 && professional - unpredictable >= 2 && professional - ruthless >= 2)
        return FIELD_WEB_CONDUCT_PROFESSIONAL;
    if (unpredictable >= 4 && unpredictable - professional >= 2 && unpredictable - ruthless >= 2)
        return FIELD_WEB_CONDUCT_UNPREDICTABLE;
    if (ruthless >= 4 && ruthless - professional >= 2 && ruthless - unpredictable >= 2)
        return FIELD_WEB_CONDUCT_RUTHLESS;
    return FIELD_WEB_CONDUCT_MIXED;
}

static inline unsigned field_web_conduct_support_percent(enum FieldWebConductMode mode,
                                                         uint64_t campaign, uint64_t run, uint64_t week)
{
    switch (mode) {
    case FIELD_WEB_CONDUCT_PROFESSIONAL:
        return 115;
    case FIELD_WEB_CONDUCT_UNPREDICTABLE: {
        const uint64_t seed = campaign ^ field_web_forum_rank(run) ^
            field_web_forum_rank(week + UINT64_C(0x9e3779b97f4a7c15));
        return 90 + (unsigned)(field_web_forum_rank(seed) % 21);
    }
    case FIELD_WEB_CONDUCT_RUTHLESS:
        return 75;
    default:
        return 100;
    }
}

/* A predicate on the stored reply. The caller handles one-time mail delivery. */
static inline bool field_web_conduct_warn(const struct FieldWebRecord *reply)
{
    if (!reply || reply->kind != FIELD_WEB_REPLY ||
        field_web_conduct_context(reply->detail) != FIELD_WEB_CONDUCT_LOSS)
        return false;
    const int tone = field_web_conduct_tone(reply->detail);
    return tone == FIELD_WEB_CONDUCT_DRY || tone == FIELD_WEB_CONDUCT_SELF_OR_CALLOUS;
}

#endif
