/* JA2 Native Port shared campaign reputation. */
#ifndef JA2N_FIELD_WEB_PROFILE_H
#define JA2N_FIELD_WEB_PROFILE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum FieldWebRecordKind {
    FIELD_WEB_PROJECT = 1, FIELD_WEB_BATTLE, FIELD_WEB_REPLY, FIELD_WEB_DEATH,
    FIELD_WEB_RESERVATION, FIELD_WEB_CREDITED, FIELD_WEB_FORUM_SLOT, FIELD_WEB_FORUM_NOTICE,
    FIELD_WEB_FORUM_REPLY_TIME, FIELD_WEB_MAIL_REPLY, FIELD_WEB_MINE_PENDING,
    FIELD_WEB_MINE_PAID, FIELD_WEB_MINE_CANCELLED
};
enum { FIELD_WEB_PROFILE_LIMIT = 16384, FIELD_WEB_MAX_WEEKLY_SUPPORT = 500, FIELD_WEB_FORUM_SIZE = 4 };

enum FieldWebDailyReplyPhase {
    FIELD_WEB_DAILY_OPENING, FIELD_WEB_DAILY_ADMIN, FIELD_WEB_DAILY_REVIVED,
    FIELD_WEB_DAILY_MIDDLE, FIELD_WEB_DAILY_CLOSING, FIELD_WEB_DAILY_EXTRA,
    FIELD_WEB_DAILY_HISTORY_TEXT, FIELD_WEB_DAILY_OPENING_TEXT,
    FIELD_WEB_DAILY_REACTION_BASE,
    FIELD_WEB_DAILY_PHASE_COUNT = FIELD_WEB_DAILY_REACTION_BASE + 8,
    FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT = FIELD_WEB_DAILY_PHASE_COUNT
};

enum {
    FIELD_WEB_DAILY_TEXT_TAG = 0x80000,
    FIELD_WEB_DAILY_REACTION_TEXT_TAG = 0x200000,
    FIELD_WEB_DAILY_VARIANT_TEXT_TAG = 0x300000,
    FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG = 0x600000,
    FIELD_WEB_DAILY_REACTION_TONES = 4,
    FIELD_WEB_DAILY_LEGACY_VARIANT_ROW = FIELD_WEB_DAILY_PHASE_COUNT - FIELD_WEB_DAILY_REACTION_BASE,
    FIELD_WEB_DAILY_VARIANT_COUNT = (FIELD_WEB_DAILY_LEGACY_VARIANT_ROW + 1) * FIELD_WEB_DAILY_REACTION_TONES
};

#define FIELD_WEB_LEGACY_RUN_TAG UINT64_C(0x8000000000000000)

struct FieldWebRecord {
    uint64_t campaign;
    uint64_t run;
    uint64_t key;
    enum FieldWebRecordKind kind;
    int value;
    int detail;
};

static inline uint64_t field_web_hash(const char *text)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (; *text; ++text) {
        hash ^= (unsigned char)*text;
        hash *= UINT64_C(1099511628211);
    }
    return hash;
}

static inline const struct FieldWebRecord *field_web_find(const struct FieldWebRecord *log, size_t count,
                                                           struct FieldWebRecord record)
{
    for (size_t i = 0; i < count; ++i) {
        if (log[i].kind == record.kind && log[i].campaign == record.campaign &&
            log[i].run == record.run && log[i].key == record.key)
            return &log[i];
    }
    return NULL;
}

static inline bool field_web_known_outcome(const struct FieldWebRecord *log, size_t count,
                                          struct FieldWebRecord record)
{
    if (field_web_find(log, count, record)) return true;
    if (!(record.run & FIELD_WEB_LEGACY_RUN_TAG)) return false;
    record.run = 0;
    return field_web_find(log, count, record) != NULL;
}

struct FieldWebForumPostChoice {
    int id;
    bool local;
};

static inline struct FieldWebRecord field_web_forum_slot(uint64_t campaign, uint64_t run,
                                                         unsigned slot, int post)
{
    const struct FieldWebRecord record = {campaign, run, slot, FIELD_WEB_FORUM_SLOT, 0, post};
    return record;
}

static inline struct FieldWebRecord field_web_forum_reply(uint64_t campaign, uint64_t run, int post)
{
    const struct FieldWebRecord record = {
        campaign, run, UINT64_C(0x1000000000000000) | (unsigned)post, FIELD_WEB_REPLY, 0, 0
    };
    return record;
}

static inline uint64_t field_web_daily_reply_key(uint32_t root, uint16_t content, unsigned phase)
{
    if (phase >= FIELD_WEB_DAILY_REACTION_BASE)
        return UINT64_C(0x1b00000000000000) | ((uint64_t)root << 19) | ((uint64_t)content << 3) |
            (phase - FIELD_WEB_DAILY_REACTION_BASE);
    if (phase >= FIELD_WEB_DAILY_REVIVED)
        return UINT64_C(0x1a00000000000000) | ((uint64_t)root << 19) | ((uint64_t)content << 3) | phase;
    return UINT64_C(0x1900000000000000) | ((uint64_t)root << 17) | ((uint64_t)content << 1) | phase;
}

static inline uint64_t field_web_daily_legacy_reply_key(uint32_t root, unsigned phase)
{
    return UINT64_C(0x1800000000000000) | ((uint64_t)root << 1) | phase;
}

static inline struct FieldWebRecord field_web_daily_reply(const struct FieldWebRecord *log, size_t count,
    uint64_t campaign, uint64_t run, uint32_t root, uint16_t content, unsigned phase)
{
    struct FieldWebRecord record = {
        campaign, run, field_web_daily_reply_key(root, content, phase), FIELD_WEB_REPLY, 0, 0
    };
    if (phase < FIELD_WEB_DAILY_REVIVED) {
        const struct FieldWebRecord legacy = {
            campaign, run, field_web_daily_legacy_reply_key(root, phase), FIELD_WEB_FORUM_REPLY_TIME, 0, 0
        };
        const struct FieldWebRecord *old = field_web_find(log, count, legacy);
        if (old && old->value == (int)content * 2 + (int)phase) record.key = legacy.key;
    }
    return record;
}

static inline unsigned field_web_daily_message_phase(bool has_origin, unsigned step, bool is_admin)
{
    if (!step) return has_origin ? FIELD_WEB_DAILY_REVIVED : FIELD_WEB_DAILY_OPENING;
    if (has_origin && step == 1 && is_admin) return FIELD_WEB_DAILY_ADMIN;
    return step + 2;
}

static inline int field_web_daily_text_version(uint16_t content, unsigned phase)
{
    if (phase >= FIELD_WEB_DAILY_REACTION_BASE)
        return FIELD_WEB_DAILY_REACTION_TEXT_TAG + 8 * content + (phase - FIELD_WEB_DAILY_REACTION_BASE);
    if (phase < FIELD_WEB_DAILY_REVIVED) return 2 * content + phase;
    return FIELD_WEB_DAILY_TEXT_TAG + 8 * content + phase;
}

static inline int field_web_daily_variant_text_version(uint16_t content, unsigned phase, unsigned tone)
{
    // Keep the published reaction's tone separate from the player's next reply tone.
    const unsigned row = phase == FIELD_WEB_DAILY_EXTRA ? (unsigned)FIELD_WEB_DAILY_LEGACY_VARIANT_ROW :
        phase - FIELD_WEB_DAILY_REACTION_BASE;
    return FIELD_WEB_DAILY_VARIANT_TEXT_TAG + FIELD_WEB_DAILY_VARIANT_COUNT * content +
        FIELD_WEB_DAILY_REACTION_TONES * row + tone;
}

static inline int field_web_daily_authored_legacy_text_version(uint16_t content, unsigned tone)
{
    return FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG + FIELD_WEB_DAILY_REACTION_TONES * content + tone;
}

static inline int field_web_daily_text_variant(int version)
{
    if (version >= FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG)
        return (version - FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG) % FIELD_WEB_DAILY_REACTION_TONES;
    return version >= FIELD_WEB_DAILY_VARIANT_TEXT_TAG ?
        (version - FIELD_WEB_DAILY_VARIANT_TEXT_TAG) % FIELD_WEB_DAILY_REACTION_TONES : -1;
}

static inline bool field_web_daily_text_valid(int version)
{
    if (version >= 0 && version <= 2 * UINT16_MAX + 1) return true;
    if (version >= FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG)
        return version < FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG + FIELD_WEB_DAILY_REACTION_TONES * (UINT16_MAX + 1);
    if (version >= FIELD_WEB_DAILY_VARIANT_TEXT_TAG)
        return version < FIELD_WEB_DAILY_VARIANT_TEXT_TAG + FIELD_WEB_DAILY_VARIANT_COUNT * (UINT16_MAX + 1);
    if (version >= FIELD_WEB_DAILY_REACTION_TEXT_TAG)
        return version < FIELD_WEB_DAILY_REACTION_TEXT_TAG + FIELD_WEB_DAILY_TEXT_TAG;
    return version >= FIELD_WEB_DAILY_TEXT_TAG && version < 2 * FIELD_WEB_DAILY_TEXT_TAG &&
        version % 8 >= FIELD_WEB_DAILY_REVIVED;
}

static inline uint16_t field_web_daily_text_content(int version)
{
    if (version >= FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG)
        return (version - FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG) / FIELD_WEB_DAILY_REACTION_TONES;
    if (version >= FIELD_WEB_DAILY_VARIANT_TEXT_TAG)
        return (version - FIELD_WEB_DAILY_VARIANT_TEXT_TAG) / FIELD_WEB_DAILY_VARIANT_COUNT;
    if (version >= FIELD_WEB_DAILY_REACTION_TEXT_TAG)
        return (version - FIELD_WEB_DAILY_REACTION_TEXT_TAG) / 8;
    return version >= FIELD_WEB_DAILY_TEXT_TAG ? (version - FIELD_WEB_DAILY_TEXT_TAG) / 8 : version / 2;
}

static inline unsigned field_web_daily_text_phase(int version)
{
    if (version >= FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT_TAG) return FIELD_WEB_DAILY_AUTHORED_LEGACY_TEXT;
    if (version >= FIELD_WEB_DAILY_VARIANT_TEXT_TAG) {
        const unsigned row = (version - FIELD_WEB_DAILY_VARIANT_TEXT_TAG) %
            FIELD_WEB_DAILY_VARIANT_COUNT / FIELD_WEB_DAILY_REACTION_TONES;
        return row == FIELD_WEB_DAILY_LEGACY_VARIANT_ROW ?
            (unsigned)FIELD_WEB_DAILY_EXTRA : FIELD_WEB_DAILY_REACTION_BASE + row;
    }
    if (version >= FIELD_WEB_DAILY_REACTION_TEXT_TAG) return FIELD_WEB_DAILY_REACTION_BASE + version % 8;
    return version >= FIELD_WEB_DAILY_TEXT_TAG ? version % 8 : version % 2;
}

static inline uint64_t field_web_forum_rank(uint64_t number)
{
    number = (number ^ (number >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
    number = (number ^ (number >> 27)) * UINT64_C(0x94d049bb133111eb);
    return number ^ (number >> 31);
}

static inline int field_web_pick_forum_post(const struct FieldWebRecord *log, size_t count,
                                           uint64_t campaign, uint64_t run,
                                           const struct FieldWebForumPostChoice *pool, size_t pool_size,
                                           unsigned slot, const int selected[FIELD_WEB_FORUM_SIZE])
{
    const struct FieldWebRecord *saved = field_web_find(log, count, field_web_forum_slot(campaign, run, slot, 0));
    if (saved) return saved->detail;

    size_t minimum = count + 1;
    bool preferred = false;
    uint64_t best_rank = 0;
    int result = 0;
    for (size_t index = 0; index < pool_size; ++index) {
        const int id = pool[index].id;
        unsigned assigned = 0;
        while (assigned < slot && selected[assigned] != id) ++assigned;
        if (assigned < slot) continue;

        size_t used = 0;
        for (size_t row = 0; row < count; ++row)
            if (log[row].kind == FIELD_WEB_FORUM_SLOT && log[row].campaign == campaign && log[row].detail == id)
                ++used;
        const bool prefer_local = pool[index].local == (slot == 0);
        const uint64_t rank = field_web_forum_rank(campaign ^ run ^ ((uint64_t)(unsigned)id << 8) ^ slot);
        if (used < minimum ||
            (used == minimum && (prefer_local > preferred || (prefer_local == preferred && rank > best_rank)))) {
            minimum = used;
            preferred = prefer_local;
            best_rank = rank;
            result = id;
        }
    }
    return result;
}

static inline bool field_web_push(struct FieldWebRecord *log, size_t *count, size_t capacity,
                                   struct FieldWebRecord record)
{
    if (*count >= capacity || field_web_find(log, *count, record))
        return false;
    log[(*count)++] = record;
    return true;
}

static inline int field_web_reputation(const struct FieldWebRecord *log, size_t count)
{
    int score = 0;
    for (size_t i = 0; i < count; ++i)
        if (log[i].kind == FIELD_WEB_BATTLE || log[i].kind == FIELD_WEB_DEATH)
            score += log[i].value;
    return score;
}

static inline unsigned field_web_followers(const struct FieldWebRecord *log, size_t count)
{
    unsigned followers = 0;
    for (size_t i = 0; i < count; ++i)
        if (log[i].kind == FIELD_WEB_REPLY && log[i].value > 0)
            followers += (unsigned)log[i].value;
    return followers;
}

static inline bool field_web_adjusted_support_offer(const struct FieldWebRecord *log, size_t count,
                                                    uint64_t campaign, uint64_t run, uint32_t day,
                                                    unsigned percent, struct FieldWebRecord *offer)
{
    if (day < 8 || percent < 1 || percent > 200)
        return false;
    const uint64_t week = (day - 1) / 7;
    unsigned claimed_readers = 0;
    for (size_t i = 0; i < count; ++i) {
        const struct FieldWebRecord *record = &log[i];
        if (record->kind != FIELD_WEB_RESERVATION && record->kind != FIELD_WEB_CREDITED)
            continue;
        if (record->campaign == campaign && record->run == run && record->key >= week)
            return false;
        if (record->detail >= 0 && (unsigned)record->detail > claimed_readers)
            claimed_readers = (unsigned)record->detail;
    }

    const unsigned readers = field_web_followers(log, count);
    const int reputation = field_web_reputation(log, count);
    if (readers <= claimed_readers || reputation <= -50)
        return false;
    const unsigned base_rate = reputation > 100 ? 50 : 25 + reputation / 4;
    const unsigned adjusted_rate = (base_rate * percent + 50) / 100;
    const unsigned rate = adjusted_rate ? adjusted_rate : 1;
    const unsigned available_readers = readers - claimed_readers;
    const unsigned max_paid = FIELD_WEB_MAX_WEEKLY_SUPPORT / (unsigned)rate;
    const unsigned paid_readers = available_readers < max_paid ? available_readers : max_paid;
    const int amount = (int)paid_readers * rate;
    const struct FieldWebRecord entry = {
        campaign, run, week, FIELD_WEB_RESERVATION, amount, (int)(claimed_readers + paid_readers)
    };
    *offer = entry;
    return true;
}

static inline bool field_web_support_offer(const struct FieldWebRecord *log, size_t count,
                                           uint64_t campaign, uint64_t run, uint32_t day,
                                           struct FieldWebRecord *offer)
{
    return field_web_adjusted_support_offer(log, count, campaign, run, day, 100, offer);
}

#endif
