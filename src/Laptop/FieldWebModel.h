/* JA2 Native Port field web navigation. The same rules serve keyboard and pointer input. */
#ifndef JA2N_FIELD_WEB_MODEL_H
#define JA2N_FIELD_WEB_MODEL_H

#include <stdbool.h>

enum FieldWebPage {
    FIELD_WEB_DIRECTORY,
    FIELD_WEB_COURIER,
    FIELD_WEB_GARAGE,
    FIELD_WEB_DEPOT,
    FIELD_WEB_RADIO,
    FIELD_WEB_BOARD,
    FIELD_WEB_FLIGHTS,
    FIELD_WEB_FORUM,
    FIELD_WEB_FUNDRAISER,
    FIELD_WEB_PAGE_COUNT
};

enum {
    FIELD_WEB_EVENT_THREAD = 3, FIELD_WEB_UPDATE_THREAD, FIELD_WEB_STORY_THREAD,
    FIELD_WEB_FOURTH_POST, FIELD_WEB_VENGEANCE_THREAD, FIELD_WEB_THREAD_COUNT,
    FIELD_WEB_DEPOT_FILTER_COUNT = 4
};

enum FieldWebTone { FIELD_WEB_PLAIN, FIELD_WEB_DRY, FIELD_WEB_SELF_DEPRECATING,
                    FIELD_WEB_KIND, FIELD_WEB_TONE_COUNT };

struct FieldWebFundraiser {
    bool active;
    unsigned goal;
    unsigned fans;
    unsigned replies;
    enum FieldWebTone posted[FIELD_WEB_THREAD_COUNT];
};

static inline int field_web_reputation_delta(bool victory, unsigned casualties)
{
    /* A single battle record can report several losses. Cap invalid or extreme values. */
    const unsigned losses = casualties > 10 ? 10 : casualties;
    return (victory ? 5 : -8) - (int)losses * 12;
}

static inline bool field_web_start_fundraiser(struct FieldWebFundraiser *fundraiser, unsigned goal)
{
    if (fundraiser->active || goal > 2)
        return false;
    fundraiser->active = true;
    fundraiser->goal = goal;
    return true;
}

static inline bool field_web_reply(struct FieldWebFundraiser *fundraiser, unsigned thread,
                                   enum FieldWebTone tone, bool sensitive)
{
    if (thread >= FIELD_WEB_THREAD_COUNT ||
        (unsigned)tone >= FIELD_WEB_TONE_COUNT)
        return false;
    const unsigned bit = 1u << thread;
    if (fundraiser->replies & bit)
        return false;
    fundraiser->replies |= bit;
    fundraiser->posted[thread] = tone;
    if (sensitive)
        fundraiser->fans += tone == FIELD_WEB_KIND ? 4 : tone == FIELD_WEB_PLAIN ? 2 : 0;
    else
        fundraiser->fans += tone == FIELD_WEB_DRY || tone == FIELD_WEB_SELF_DEPRECATING ? 3 : 1;
    return true;
}

static inline int field_web_ambient_slot(int thread)
{
    return thread >= 0 && thread < FIELD_WEB_EVENT_THREAD ? thread :
           thread == FIELD_WEB_FOURTH_POST ? 3 : -1;
}

struct FieldWebState {
    enum FieldWebPage page;
    int detail;
    int filter;
    int pending_tone;
    bool archive;
};

static inline struct FieldWebState field_web_home(void)
{
    struct FieldWebState state = { FIELD_WEB_DIRECTORY, -1, 0, -1, false };
    return state;
}

static inline bool field_web_open(struct FieldWebState *state, int page)
{
    if (page < FIELD_WEB_DIRECTORY || page >= FIELD_WEB_PAGE_COUNT)
        return false;
    *state = field_web_home();
    state->page = (enum FieldWebPage)page;
    return true;
}

static inline bool field_web_open_thread(struct FieldWebState *state, int thread, bool has_event)
{
    if (state->page != FIELD_WEB_FORUM || state->archive || thread < 0 ||
        thread >= FIELD_WEB_THREAD_COUNT || (field_web_ambient_slot(thread) < 0 && !has_event))
        return false;
    state->detail = thread;
    state->pending_tone = -1;
    return true;
}

static inline bool field_web_archive(struct FieldWebState *state)
{
    if (state->page != FIELD_WEB_FORUM || state->detail >= 0)
        return false;
    state->archive = true;
    return true;
}

static inline bool field_web_draft_tone(struct FieldWebState *state, const struct FieldWebFundraiser *fundraiser,
                                        int tone)
{
    if (state->page != FIELD_WEB_FORUM || state->detail < 0 || state->detail >= FIELD_WEB_THREAD_COUNT ||
        (fundraiser->replies & (1u << state->detail)) ||
        tone < 0 || tone >= FIELD_WEB_TONE_COUNT)
        return false;
    state->pending_tone = tone;
    return true;
}

static inline void field_web_back(struct FieldWebState *state)
{
    if (state->archive)
        state->archive = false;
    else if (state->pending_tone >= 0)
        state->pending_tone = -1;
    else if (state->detail >= 0)
        state->detail = -1;
    else
        *state = field_web_home();
}

static inline bool field_web_filter(struct FieldWebState *state, int filter)
{
    if (state->page != FIELD_WEB_DEPOT || filter < 0 || filter >= FIELD_WEB_DEPOT_FILTER_COUNT)
        return false;
    state->filter = filter;
    return true;
}

#endif
