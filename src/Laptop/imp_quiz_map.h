// Added 2026-11-23 by the JA2 Native Port contributors: pure mapping from classic I.M.P. quiz accumulators to 1.13 traits.
#ifndef JA2N_IMP_QUIZ_MAP_H
#define JA2N_IMP_QUIZ_MAP_H

#include <algorithm>
#include <array>

namespace ja2n_imp_quiz {

// Mirror enum integer values from Tactical/soldier profile type.h and Laptop/IMP*Trait.h
// so this helper stays self-contained and directly unit-testable without SGP/VFS headers.
enum OldSkillTrait {
	OT_NONE = 0,
	OT_LOCKPICKING = 1,
	OT_HANDTOHAND = 2,
	OT_ELECTRONICS = 3,
	OT_NIGHTOPS = 4,
	OT_THROWING = 5,
	OT_TEACHING = 6,
	OT_HEAVY_WEAPS = 7,
	OT_AUTO_WEAPS = 8,
	OT_STEALTHY = 9,
	OT_AMBIDEXT = 10,
	OT_THIEF = 11,
	OT_MARTIALARTS = 12,
	OT_KNIFING = 13,
	OT_PROF_SNIPER = 14,
	OT_CAMOUFLAGED = 15,
	OT_COUNT = 16,
};

enum OldImpBtn {
	OB_LOCKPICK = 0,
	OB_HAND_2_HAND = 1,
	OB_ELECTRONICS = 2,
	OB_NIGHT_OPS = 3,
	OB_THROWING = 4,
	OB_TEACHING = 5,
	OB_HEAVY_WEAPONS = 6,
	OB_AUTO_WEAPONS = 7,
	OB_STEALTHY = 8,
	OB_AMBIDEXTROUS = 9,
	OB_KNIFING = 10,
	OB_PROF_SNIPER = 11,
	OB_CAMO = 12,
	OB_MARTIAL_ARTS = 13,
	OB_NONE = 14,
};

enum NewMajorBtn {
	NMAJ_AUTO_WEAPONS = 0,
	NMAJ_HEAVY_WEAPONS = 1,
	NMAJ_PROF_SNIPER = 2,
	NMAJ_RANGER = 3,
	NMAJ_GUNSLINGER = 4,
	NMAJ_MARTIAL_ARTS = 5,
	NMAJ_SQUADLEADER = 6,
	NMAJ_TECHNICIAN = 7,
	NMAJ_DOCTOR = 8,
	NMAJ_COVERT = 9,
	NMAJ_NONE = 10,
};

enum NewMinorBtn {
	NMIN_AMBIDEXTROUS = 0,
	NMIN_MELEE = 1,
	NMIN_THROWING = 2,
	NMIN_NIGHT_OPS = 3,
	NMIN_STEALTHY = 4,
	NMIN_ATHLETICS = 5,
	NMIN_BODYBUILDING = 6,
	NMIN_DEMOLITIONS = 7,
	NMIN_TEACHING = 8,
	NMIN_SCOUTING = 9,
	NMIN_RADIO_OPERATOR = 10,
	NMIN_NONE = 11,
};

struct IMPQuizResult {
	int character_trait;
	int disability;
	int major_slots[2];
	bool major_expert[2];
	int minor_slots[4];
	int num_major;
	int num_minor;
	int old_slots[2];
	bool old_expert;
	int num_old;
};

inline int map_attitude_to_new_character_trait(int att)
{
	// Attitudes: 0=NORMAL,1=FRIENDLY,2=LONER,3=OPTIMIST,4=PESSIMIST,
	// 5=AGGRESSIVE,6=ARROGANT,7=BIG_SHOT,8=ASSHOLE,9=COWARD
	static constexpr int kMap[10] = {
		0,  // ATT_NORMAL -> CHAR_TRAIT_NORMAL
		1,  // ATT_FRIENDLY -> CHAR_TRAIT_SOCIABLE
		2,  // ATT_LONER -> CHAR_TRAIT_LONER
		3,  // ATT_OPTIMIST -> CHAR_TRAIT_OPTIMIST
		8,  // ATT_PESSIMIST -> CHAR_TRAIT_PHLEGMATIC
		7,  // ATT_AGGRESSIVE -> CHAR_TRAIT_AGGRESSIVE
		4,  // ATT_ARROGANT -> CHAR_TRAIT_ASSERTIVE
		12, // ATT_BIG_SHOT -> CHAR_TRAIT_SHOWOFF
		11, // ATT_ASSHOLE -> CHAR_TRAIT_MALICIOUS
		10, // ATT_COWARD -> CHAR_TRAIT_PACIFIST
	};
	return (att >= 0 && att < 10) ? kMap[att] : 0;
}

inline int map_old_skill_to_old_button(int ot)
{
	switch (ot) {
	case OT_LOCKPICKING: return OB_LOCKPICK;
	case OT_HANDTOHAND:  return OB_HAND_2_HAND;
	case OT_ELECTRONICS: return OB_ELECTRONICS;
	case OT_NIGHTOPS:    return OB_NIGHT_OPS;
	case OT_THROWING:    return OB_THROWING;
	case OT_TEACHING:    return OB_TEACHING;
	case OT_HEAVY_WEAPS: return OB_HEAVY_WEAPONS;
	case OT_AUTO_WEAPS:  return OB_AUTO_WEAPONS;
	case OT_STEALTHY:    return OB_STEALTHY;
	case OT_AMBIDEXT:    return OB_AMBIDEXTROUS;
	case OT_KNIFING:     return OB_KNIFING;
	case OT_PROF_SNIPER: return OB_PROF_SNIPER;
	case OT_CAMOUFLAGED: return OB_CAMO;
	case OT_MARTIALARTS: return OB_MARTIAL_ARTS;
	default:             return -1;
	}
}

inline bool map_old_skill_to_new_button(int ot, bool &is_major, int &btn_idx)
{
	switch (ot) {
	case OT_AUTO_WEAPS:
		is_major = true;
		btn_idx = NMAJ_AUTO_WEAPONS;
		return true;
	case OT_MARTIALARTS:
		is_major = true;
		btn_idx = NMAJ_MARTIAL_ARTS;
		return true;
	case OT_LOCKPICKING:
	case OT_ELECTRONICS:
		is_major = true;
		btn_idx = NMAJ_TECHNICIAN;
		return true;
	case OT_AMBIDEXT:
		is_major = false;
		btn_idx = NMIN_AMBIDEXTROUS;
		return true;
	case OT_HANDTOHAND:
	case OT_KNIFING:
		is_major = false;
		btn_idx = NMIN_MELEE;
		return true;
	case OT_THROWING:
		is_major = false;
		btn_idx = NMIN_THROWING;
		return true;
	case OT_NIGHTOPS:
		is_major = false;
		btn_idx = NMIN_NIGHT_OPS;
		return true;
	case OT_STEALTHY:
		is_major = false;
		btn_idx = NMIN_STEALTHY;
		return true;
	case OT_TEACHING:
		is_major = false;
		btn_idx = NMIN_TEACHING;
		return true;
	default:
		return false;
	}
}

template <size_t N>
inline int pick_top_from_hist(const std::array<int, N> &counts, int min_count)
{
	int best_idx = 0;
	int best_cnt = 0;
	for (size_t i = 0; i < N; ++i) {
		if (counts[i] > best_cnt) {
			best_cnt = counts[i];
			best_idx = static_cast<int>(i);
		}
	}
	return (best_cnt >= min_count) ? best_idx : 0;
}

inline IMPQuizResult map_classic_quiz(
	const int *attitudes, int num_attitudes,
	const int *personalities, int num_personalities,
	const int *skills, int num_skills,
	bool new_trait_system, bool is_male, bool is_big_body,
	int max_major, int max_total)
{
	IMPQuizResult r{};
	r.major_slots[0] = r.major_slots[1] = -1;
	r.old_slots[0] = r.old_slots[1] = -1;
	for (int &m : r.minor_slots) m = -1;

	// 1. Attitude -> Character trait (or attitude when old trait system)
	std::array<int, 16> att_counts{};
	for (int i = 0; i < num_attitudes; ++i) {
		int a = attitudes[i];
		if (a >= 0 && a < static_cast<int>(att_counts.size())) {
			att_counts[a]++;
		}
	}
	int top_att = pick_top_from_hist(att_counts, 1);
	if (top_att > 9) top_att = 0;
	r.character_trait = new_trait_system ? map_attitude_to_new_character_trait(top_att) : top_att;

	// 2. Personality -> Disability (classic JA2 grants disability when picked >= 2 times)
	std::array<int, 16> pers_counts{};
	for (int i = 0; i < num_personalities; ++i) {
		int p = personalities[i];
		if (p > 0 && p < 10) {
			pers_counts[p]++;
		}
	}
	r.disability = pick_top_from_hist(pers_counts, 2);

	// 3. Collect normalized old-skill frequencies
	std::array<int, OT_COUNT> raw_ot_counts{};
	for (int i = 0; i < num_skills; ++i) {
		int sk = skills[i];
		if (sk == OT_MARTIALARTS && (!is_male || is_big_body)) {
			sk = OT_HANDTOHAND;
		}
		if (sk > 0 && sk < OT_COUNT) {
			raw_ot_counts[sk]++;
		}
	}

	if (!new_trait_system) {
		std::array<int, OB_NONE> btn_counts{};
		for (int sk = 1; sk < OT_COUNT; ++sk) {
			if (raw_ot_counts[sk] <= 0) continue;
			int b = map_old_skill_to_old_button(sk);
			if (b >= 0 && b < OB_NONE) btn_counts[b] += raw_ot_counts[sk];
		}
		std::array<int, OB_NONE> order{};
		int order_n = 0;
		for (int b = 0; b < OB_NONE; ++b) {
			if (btn_counts[b] > 0) order[order_n++] = b;
		}
		std::sort(order.begin(), order.begin() + order_n, [&](int a, int b) {
			return (btn_counts[a] != btn_counts[b]) ? (btn_counts[a] > btn_counts[b]) : (a < b);
		});
		if (order_n == 1) {
			int b = order[0];
			r.old_slots[0] = b;
			r.num_old = 1;
			if (btn_counts[b] >= 2) {
				r.old_expert = true;
			}
		} else if (order_n >= 2) {
			int b0 = order[0];
			int b1 = order[1];
			if (btn_counts[b0] >= 3 && btn_counts[b0] > btn_counts[b1]) {
				r.old_slots[0] = b0;
				r.old_expert = true;
				r.num_old = 1;
			} else {
				r.old_slots[0] = b0;
				r.old_slots[1] = b1;
				r.num_old = 2;
			}
		}
		return r;
	}

	// New 1.13 Trait System mapping
	if (max_major < 0) max_major = 0;
	if (max_major > 2) max_major = 2;
	if (max_total < 0) max_total = 0;
	if (max_total > 4) max_total = 4;

	std::array<int, NMAJ_NONE> maj_counts{};
	std::array<int, NMIN_NONE> min_counts{};
	for (int sk = 1; sk < OT_COUNT; ++sk) {
		if (raw_ot_counts[sk] <= 0) continue;
		bool is_maj = false;
		int btn = -1;
		if (!map_old_skill_to_new_button(sk, is_maj, btn)) continue;
		if (is_maj) {
			maj_counts[btn] += raw_ot_counts[sk];
		} else {
			min_counts[btn] += raw_ot_counts[sk];
		}
	}

	std::array<int, NMAJ_NONE> maj_order{};
	int maj_n = 0;
	for (int b = 0; b < NMAJ_NONE; ++b) {
		if (maj_counts[b] > 0) maj_order[maj_n++] = b;
	}
	std::sort(maj_order.begin(), maj_order.begin() + maj_n, [&](int a, int b) {
		return (maj_counts[a] != maj_counts[b]) ? (maj_counts[a] > maj_counts[b]) : (a < b);
	});

	std::array<int, NMIN_NONE> min_order{};
	int min_n = 0;
	for (int b = 0; b < NMIN_NONE; ++b) {
		if (min_counts[b] > 0) min_order[min_n++] = b;
	}
	std::sort(min_order.begin(), min_order.begin() + min_n, [&](int a, int b) {
		return (min_counts[a] != min_counts[b]) ? (min_counts[a] > min_counts[b]) : (a < b);
	});

	int used_total = 0;
	for (int i = 0; i < maj_n && r.num_major < max_major && used_total < max_total; ++i) {
		int b = maj_order[i];
		r.major_slots[r.num_major] = b;
		used_total++;
		if (maj_counts[b] >= 2 && used_total < max_total) {
			r.major_expert[r.num_major] = true;
			used_total++;
		}
		r.num_major++;
	}

	for (int i = 0; i < min_n && r.num_minor < 4 && used_total < max_total; ++i) {
		r.minor_slots[r.num_minor++] = min_order[i];
		used_total++;
	}

	return r;
}

} // namespace ja2n_imp_quiz

#endif
