// Unit test for classic I.M.P. quiz to 1.13 trait mapping (imp_quiz_map.h).
#include "../../src/Laptop/imp_quiz_map.h"

#include <cassert>
#include <cstdio>

using namespace ja2n_imp_quiz;

static void t_empty_quiz_defaults_to_normal_and_none()
{
	IMPQuizResult r = map_classic_quiz(nullptr, 0, nullptr, 0, nullptr, 0, true, true, false, 2, 3);
	assert(r.character_trait == 0);
	assert(r.disability == 0);
	assert(r.num_major == 0);
	assert(r.num_minor == 0);

	IMPQuizResult old_r = map_classic_quiz(nullptr, 0, nullptr, 0, nullptr, 0, false, true, false, 2, 2);
	assert(old_r.character_trait == 0);
	assert(old_r.disability == 0);
	assert(old_r.num_old == 0);
	assert(!old_r.old_expert);
}

static void t_disability_threshold_requires_two_hits()
{
	int att[] = { 3, 3, 1 };      // ATT_OPTIMIST -> CHAR_TRAIT_OPTIMIST (3)
	int pers1[] = { 7 };          // single PSYCHO hit -> NO_DISABILITY
	IMPQuizResult r1 = map_classic_quiz(att, 3, pers1, 1, nullptr, 0, true, true, false, 2, 3);
	assert(r1.character_trait == 3);
	assert(r1.disability == 0);

	int pers2[] = { 3, 7, 7 };    // PSYCHO twice -> IMP_DISABILITY_PSYCHO (7)
	IMPQuizResult r2 = map_classic_quiz(att, 3, pers2, 3, nullptr, 0, true, true, false, 2, 3);
	assert(r2.disability == 7);
}

static void t_new_trait_system_major_expert_and_minor()
{
	int att[] = { 5, 5 }; // ATT_AGGRESSIVE -> CHAR_TRAIT_AGGRESSIVE (7)
	int skills[] = {
		OT_AUTO_WEAPS, OT_AUTO_WEAPS, // expert Auto Weapons (2 total points)
		OT_NIGHTOPS, OT_NIGHTOPS,
		OT_THROWING,
	};
	IMPQuizResult r = map_classic_quiz(att, 2, nullptr, 0, skills, 5, true, true, false, 2, 3);
	assert(r.character_trait == 7);
	assert(r.num_major == 1);
	assert(r.major_slots[0] == NMAJ_AUTO_WEAPONS);
	assert(r.major_expert[0] == true);
	// 2 slots used by Expert Auto Weapons, 1 slot remaining out of max_total=3
	assert(r.num_minor == 1);
	assert(r.minor_slots[0] == NMIN_NIGHT_OPS);
}

static void t_big_body_and_female_demote_martial_arts_to_melee_or_hand2hand()
{
	int skills[] = { OT_MARTIALARTS, OT_MARTIALARTS };

	IMPQuizResult male_big = map_classic_quiz(nullptr, 0, nullptr, 0, skills, 2, true, true, true, 2, 3);
	assert(male_big.num_major == 0);
	assert(male_big.num_minor == 1);
	assert(male_big.minor_slots[0] == NMIN_MELEE);

	IMPQuizResult female_new = map_classic_quiz(nullptr, 0, nullptr, 0, skills, 2, true, false, false, 2, 3);
	assert(female_new.num_major == 0);
	assert(female_new.num_minor == 1);
	assert(female_new.minor_slots[0] == NMIN_MELEE);

	IMPQuizResult old_big = map_classic_quiz(nullptr, 0, nullptr, 0, skills, 2, false, true, true, 2, 2);
	assert(old_big.num_old == 1);
	assert(old_big.old_slots[0] == OB_HAND_2_HAND);
	assert(old_big.old_expert == true);
}

static void t_old_trait_system_two_distinct_skills()
{
	int att[] = { 9, 9 }; // ATT_COWARD -> 9 in old system, 10 in new system
	int skills[] = { OT_LOCKPICKING, OT_STEALTHY };

	IMPQuizResult r = map_classic_quiz(att, 2, nullptr, 0, skills, 2, false, true, false, 2, 2);
	assert(r.character_trait == 9);
	assert(r.num_old == 2);
	assert(!r.old_expert);
	assert(r.old_slots[0] == OB_LOCKPICK);
	assert(r.old_slots[1] == OB_STEALTHY);
}

int main()
{
	t_empty_quiz_defaults_to_normal_and_none();
	t_disability_threshold_requires_two_hits();
	t_new_trait_system_major_expert_and_minor();
	t_big_body_and_female_demote_martial_arts_to_melee_or_hand2hand();
	t_old_trait_system_two_distinct_skills();
	std::puts("imp_quiz_map_test: all assertions passed");
	return 0;
}
