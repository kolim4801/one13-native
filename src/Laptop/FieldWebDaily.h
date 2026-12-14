/* JA2 Native Port background laptop forum. */
#ifndef JA2N_FIELD_WEB_DAILY_H
#define JA2N_FIELD_WEB_DAILY_H

#include "FieldWebDailyStore.h"
#include <array>
#include <cstddef>

struct FieldWebRecord;

struct FieldWebConversation {
    uint16_t id;
    uint8_t flags;
    const char16_t *subject;
    const char16_t *posts[3];
};

void FieldWebDailyBegin(const char *campaign, uint64_t run, uint64_t branch, uint32_t first_minute,
                        uint32_t saved_pending);
void FieldWebDailyAdvance(uint32_t seconds);
void FieldWebDailyRegisterReply(const FieldWebRecord &reply, const FieldWebRecord &when);
void FieldWebDailyRestoreReplies(const FieldWebRecord *records, std::size_t count);
bool FieldWebDailyHasStoryContact(uint8_t profile);
bool FieldWebDailyIsStory(uint16_t content);
uint64_t FieldWebDailyBranch();
uint32_t FieldWebDailyPendingMinute();
const std::vector<ja2n_field_web::DailyPost> &FieldWebDailyPosts();
std::size_t FieldWebDailyPublishedCount();
bool FieldWebDailyWasRead(const ja2n_field_web::DailyPost &post, bool historical);
bool FieldWebDailyReadVersion(const ja2n_field_web::DailyPost &post, bool historical);
void FieldWebDailyMarkRead(const ja2n_field_web::DailyPost &post, bool historical);
const FieldWebConversation *FieldWebDailyConversation(uint16_t content);
const char16_t *FieldWebDailyMessageText(uint16_t content, unsigned step);
unsigned FieldWebDailyMessagePhase(uint16_t content, unsigned step, bool admin);
unsigned FieldWebDailyOpeningTextPhase(uint16_t content);
const char16_t *FieldWebDailyOrigin(uint16_t content);
const char16_t *FieldWebDailySpeaker(uint16_t speaker);
const char16_t *const *FieldWebDailyPlayerReplies(uint16_t content, unsigned phase);
std::array<const char16_t *, 4> FieldWebDailyReplyOptions(int version);

#endif
