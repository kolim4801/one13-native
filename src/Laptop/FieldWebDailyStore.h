// Modified 2026-12-15 by the JA2 Native Port contributors: expose scoped Field Web persistence.
/* JA2 Native Port daily Field Web publication journal. */
#ifndef JA2N_FIELD_WEB_DAILY_STORE_H
#define JA2N_FIELD_WEB_DAILY_STORE_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace ja2n_field_web {

bool write_shared_profile(const std::string& path, const std::string& data);

struct DailyPost {
    std::uint32_t minute;
    std::uint32_t thread;
    std::uint16_t content;
    std::uint16_t speaker;
    std::uint8_t step;
};

enum : std::uint8_t {
    reaction_step_base = 16, reaction_step_end = 20,
    contextual_reaction_step_base = 32, contextual_reaction_step_end = 64
};
constexpr bool is_contextual_reaction(unsigned step)
{
    return step >= contextual_reaction_step_base && step < contextual_reaction_step_end;
}

constexpr bool is_reaction_step(unsigned step)
{
    return (step >= reaction_step_base && step < reaction_step_end) || is_contextual_reaction(step);
}

constexpr unsigned reaction_target_phase(unsigned step)
{
    return (step - contextual_reaction_step_base) / 4;
}

constexpr std::uint8_t contextual_reaction_step(unsigned target_phase, unsigned tone)
{
    return static_cast<std::uint8_t>(contextual_reaction_step_base + target_phase * 4 + tone);
}

constexpr std::uint16_t reaction_target_mask(unsigned step)
{
    return is_contextual_reaction(step) ? static_cast<std::uint16_t>(2u << reaction_target_phase(step)) :
        is_reaction_step(step) ? 1u : 0u;
}

// Content and speaker IDs are assigned by the caller's content tables.
bool daily_post_valid(const DailyPost& post);
std::string daily_feed_name(std::uint64_t campaign, std::uint64_t run, std::uint64_t branch);
std::string daily_read_name(std::uint64_t campaign, std::uint64_t run);
// Each content ID maps to the ordinary publication steps seen in other runs.
std::map<std::uint16_t, std::uint8_t> other_daily_steps(
    const std::string& directory, std::uint64_t campaign, std::uint64_t run);

class DailyJournal {
public:
    bool load(const std::string& path, std::uint32_t fallback_start);
    std::uint32_t start() const { return start_; }
    const std::vector<DailyPost>& posts() const { return posts_; }
    bool publish(DailyPost post);
    // Keep the published prefix and replace the pending entry in another save's timeline.
    bool fork_at(const std::string& path, DailyPost replacement);

private:
    std::string path_;
    std::uint32_t start_ = 0;
    std::vector<DailyPost> posts_;
};

class DailyReadHistory {
public:
    bool load(const std::string& path);
    bool contains(DailyPost post, bool historical = false) const;
    bool contains_version(DailyPost post, bool historical = false) const;
    bool mark(DailyPost post, bool historical = false);

private:
    std::string path_;
    std::vector<DailyPost> posts_;
};

} // namespace ja2n_field_web

#endif
