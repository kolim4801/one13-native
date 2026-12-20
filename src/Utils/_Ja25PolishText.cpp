// Modified 2026-12-16 by the JA2 Native Port contributors: remove stray format specifiers from the autofire trait help.
// Modified 2026-12-15 by the JA2 Native Port contributors: fix the cover display separator and Polish UTF-8 labels.
// Modified 2026-10-30 by the JA2 Native Port contributors: wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: This pragma should not be needed anymore for Polish version, after we set the encoding to UTF8 
// WANNE: Yes we need this here exclusivly in Polish version, because we do not have a codepage in the code like for other versions.
//#pragma setlocale("POLISH")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
	#include "_Ja25PolishText.h"
#else
	#include "Language Defines.h"
	#ifdef POLISH
		#include "Text.h"
		#include "FileMan.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_Ja25PolishText_public_symbol(void){;}

#ifdef POLISH

// VERY TRUNCATED FILE COPIED FROM JA2.5 FOR ITS FEATURES FOR JA2 GOLD

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SANDRO - New STOMP laptop strings
//these strings match up with the defines in IMP Skill trait.cpp
STR16 gzIMPSkillTraitsText[]=
{
	u"Otwieranie zamków",
	u"Walka wręcz",
	u"Elektronika",
	u"Operacje nocne",
	u"Rzucanie",
	u"Szkolenie",
	u"Broñ ciężka",
	u"Broñ automatyczna",
	u"Skradanie się",
	u"Oburęczność",
	u"Broñ biała",
	u"Snajper",
	u"Kamuflaż",
	u"Sztuki walki",

	u"Brak",
	u"Umiejętności",
	u"(Ekspert)",

};

//added another set of skill texts for new major traits
STR16 gzIMPSkillTraitsTextNewMajor[]=
{
	u"Broñ automatyczna",
	u"Broñ ciężka",
	u"Strzelec wyborowy",
	u"£owca",
	u"Rewolwerowiec",
	u"Walka wręcz",
	u"Zastępca szeryfa",
	u"Technik",
	u"Paramedyk",
	u"Covert Ops",	// TODO.Translate

	u"None",
	u"Główne cechy I.M.P",
	// second names
	u"Strzelec CKM",
	u"Bombardier",
	u"Snajper",
	u"Leśniczy",
	u"Rewolwerowiec",
	u"Walka wręcz",
	u"Dowódca drużyny",
	u"Inżynier",
	u"Doktor",
	u"Spy",	// TODO.Translate
};

//added another set of skill texts for new minor traits
STR16 gzIMPSkillTraitsTextNewMinor[]=
{
	u"Oburęczność",
	u"Walka wręcz",
	u"Rzucanie",
	u"Operacje nocne",
	u"Cichy",
	u"Atletyka",
	u"Bodybuilding",
	u"£adunki wybuchowe",
	u"Nauczanie",
	u"Zwiad",
	u"Radio Operator",

	u"Brak",
	u"Pomniejsze cechy I.M.P",
};

//these texts are for help popup windows, describing trait properties
STR16 gzIMPMajorTraitsHelpTextsAutoWeapons[]=
{
	u"+%d%s do szansy trafienia karabinem szturmowym\n",
	u"+%d%s do szansy trafienia pistoletem maszynowym\n",
	u"+%d%s do szansy trafienia erkaemem\n",
	u"-%d%s do liczby PA potrzebnych do strzału erkaemem w trybie automatycznym lub serią\n",
	u"-%d%s do liczby PA potrzebnych do przygotowania erkaemu\n",
	u"Kara do szansy trafienia ogniem automatycznym/serią jest zmniejszona o %d%s\n",
	u"Zmniejszona szansa na wystrzelenie przez przypadek większej liczby pocisków w ogniu automatycznym\n",

};
STR16 gzIMPMajorTraitsHelpTextsHeavyWeapons[]=
{
	u"-%d%s do liczby PA potrzebnych do strzału z granatnika\n",
	u"-%d%s do liczby PA potrzebnych do strzału z wyrzutni rakiet\n",
	u"+%d%s do szansy trafienia grantnikiem\n",
	u"+%d%s do szansy trafienia wyrzutnią rakiet\n",
	u"-%d%s do liczby PA potrzebnych do strzału z moździerza\n",
	u"Reduced penalty for mortar CtH by %d%s\n",
	u"+%d%s damage to tanks with heavy weapons, grenades and explosives\n",
	u"+%d%s damage to other targets with heavy weapons\n",
};

STR16 gzIMPMajorTraitsHelpTextsSniper[]=
{
	u"+%d%s CtH with Rifles\n",
	u"+%d%s CtH with Sniper Rifles\n",
	u"-%d%s effective range to target with all weapons\n",
	u"+%d%s aiming bonus per aim click (except for handguns)\n",
	u"+%d%s damage on shot",
	u" plus",
	u" per every aim click",
	u" after first",
	u" after second",
	u" after third",
	u" after fourth",
	u" after fifth",
	u" after sixth",
	u" after seventh",
	u"-%d%s APs to chamber a round with bolt-action rifles \n",
	u"Adds one more aim click for rifle-type guns\n",
	u"Adds %d more aim clicks for rifle-type guns\n",
	u"Makes aiming faster with rifle-type guns by one aim click\n",
	u"Makes aiming faster with rifle-type guns by %d aim clicks\n",
};

STR16 gzIMPMajorTraitsHelpTextsRanger[]=
{
	u"+%d%s CtH with Rifles\n",
	u"+%d%s CtH with Shotguns\n",
	u"-%d%s APs needed to pump Shotguns\n",
	u"-%d%s APs to fire Shotguns\n",
	u"Adds %d more aim click for Shotguns\n",
	u"Adds %d more aim clicks for Shotguns\n",
	u"+%d%s group traveling speed between sectors if traveling by foot\n",
	u"+%d%s group traveling speed between sectors if traveling in vehicle (except helicopter)\n",
	u"-%d%s less energy spent for travelling between sectors\n",
	u"-%d%s weather penalties\n",
	u"+%d%s camouflage effectiveness\n",
	u"-%d%s worn out speed of camouflage by water or time\n",
};

STR16 gzIMPMajorTraitsHelpTextsGunslinger[]=
{
	u"-%d%s APs to fire with pistols and revolvers\n",
	u"+%d%s effective range with pistols and revolvers\n",
	u"+%d%s CtH with pistols and revolvers\n",
	u"+%d%s CtH with machine pistols",
	u" (on single shots only)",
	u"+%d%s aiming bonus per click with pistols, machine pistols and revolvers\n",
	u"-%d%s APs to ready pistols and revolvers\n",
	u"-%d%s APs to reload pistols, machine pistols and revolvers\n",
	u"Adds %d more aim click for pistols, machine pistols and revolvers\n",
	u"Adds %d more aim clicks for pistols, machine pistols and revolvers\n",
};

STR16 gzIMPMajorTraitsHelpTextsMartialArts[]=
{
	u"-%d%s AP for hand to hand attacks(bare hands or with brass knuckles)\n",
	u"+%d%s CtH with hand to hand attacks with bare hands\n",
	u"+%d%s CtH with hand to hand attacks with brass knuckles\n",
	u"+%d%s damage of hand to hand attacks(bare hands or with brass knuckles)\n",
	u"+%d%s breath damage of hand to hand attacks(bare hands or with brass knuckles)\n",
	u"Enemy knocked out due to your HtH attacks takes slightly longer to recuperate\n",
	u"Enemy knocked out due to your HtH attacks takes longer to recuperate\n",
	u"Enemy knocked out due to your HtH attacks takes much longer to recuperate\n",
	u"Enemy knocked out due to your HtH attacks takes very long to recuperate\n",
	u"Enemy knocked out due to your HtH attacks takes extremely long to recuperate\n",
	u"Enemy knocked out due to your HtH attacks takes long hours to recuperate\n",
	u"Enemy knocked out due to your HtH attacks probably never stand up\n",
	u"Focused (aimed) punch deals +%d%s more damage\n",
	u"Special spinning kick deals +%d%s more damage\n",
	u"+%d%s chance to dodge hand to hand attacks\n",
	u"+%d%s additional chance to dodge HtH attacks with bare hands",
	u" or brass knuckles",
	u" (+%d%s with brass knuckles)",
	u"+%d%s additional chance to dodge HtH attacks with brass knuckles\n",
	u"+%d%s chance to dodge attacks by any melee weapon\n",
	u"-%d%s APs to steal weapon from enemy hands\n",
	u"-%d%s APs to change stance (stand, crouch, lie down), turn around, climb on/off roof and jump obstacles\n",
	u"-%d%s APs to change stance (stand, crouch, lie down)\n",
	u"-%d%s APs to turn around\n",
	u"-%d%s APs to climb on/off roof and jump obstacles\n",
	u"+%d%s chance to kick open doors\n",
	u"Gains special animations for hand to hand combat\n",
	u"-%d%s chance to be interrupted when charging towards an enemy on close range\n",
};

STR16 gzIMPMajorTraitsHelpTextsSquadleader[]=
{
	u"+%d%s APs per round of other mercs in vicinity\n",
	u"+%d effective exp level of other mercs in vicinity, which have lesser level than the %s\n",
	u"+%d effective exp level to count as a standby when counting friends' bonus for suppression\n",
	u"+%d%s total suppression tolerance for other mercs in the vicinity and %s himself\n",
	u"+%d morale gain for other mercs in the vicinity\n",
	u"-%d morale loss for other mercs in the vicinity\n",
	u"The vicinity for bonuses is %d tiles",
	u" (%d tiles with extended ears)",
	u"(Max simultaneous bonuses for one soldier is %d)\n",
	u"+%d%s fear resistence of %s\n",
	u"Drawback: %dx morale loss for %s's death for all other mercs\n",
	u"+%d%s chance to trigger collective interrupts\n",
};

STR16 gzIMPMajorTraitsHelpTextsTechnician[]=
{
	u"+%d%s to repair speed\n",
	u"+%d%s to lockpick (normal/electronic locks)\n",
	u"+%d%s to disarm electronic traps\n",
	u"+%d%s to attach special items and combining things\n",
	u"+%d%s to unjamm a gun in combat\n",
	u"Reduced penalty to repair electronic items by %d%s\n",
	u"Increased chance to detect traps and mines (+%d detect level)\n",
	u"+%d%s robot's CtH controlled by the %s\n",
	u"%s trait grants ability to repair the robot\n",
	u"Reduced penalty to repair speed of the robot by %d%s\n",
};

STR16 gzIMPMajorTraitsHelpTextsDoctor[]=
{
	u"Able to use medical bag to perform surgical intervention on wounded soldier\n",
	u"Surgery instantly returns %d%s of lost health back.",
	u" (This will deplete the medical bag.)",
	u"Able to heal lost stats (from critical hits) by",
	u" surgery or",
	u" doctor assignment.\n",
	u"+%d%s effectiveness on doctor-patient assignment\n",
	u"+%d%s bandaging speed\n",
	u"+%d%s natural regeneration speed for all soldiers in the same sector",
	u" (max %d of these bonuses per sector stack)",
};

STR16 gzIMPMajorTraitsHelpTextsCovertOps[]=
{
	u"Able to disguise as a civilian or soldier to slip behind enemy lines.\n",
	u"Will be detected if performing suspicious actions, having\nsuspicious gear or being near fresh corpses.\n",
	u"Will be detected if disguised as a soldier and\ncloser than %d tiles to the enemy.\n",
	u"Will be detected if disguised as a soldier and\ncloser than %d tiles to a fresh corpse.\n",
	u"+%d%s CtH with covert melee weapons\n",
	u"+%d%s chance of instakill with covert melee weapons\n",
	u"Disguise AP cost lowered by %d%s.\n",
};

STR16 gzIMPMajorTraitsHelpTextsRadioOperator[]=	// TODO.Translate
{
	u"Can use communications equipment\n", 
	u"Can call in artillery strikes from allies in neighbouring sectors.\n",
	u"Via Frequency Scan assignment, enemy patrols can be located.\n",
	u"Communications can be jammed sector-wide.\n",
	u"If communications are jammed, a operator can scan for the jamming device.\n",
	u"Can call in militia reinforcements from neighbouring sectors.\n",
};

STR16 gzIMPMajorTraitsHelpTextsNone[]=
{
	u"No bonuses",
};

STR16 gzIMPMinorTraitsHelpTextsAmbidextrous[]=
{
	u"Reduced penalty to shoot dual weapons by %d%s\n",
	u"+%d%s speed on reloading guns with magazines\n",
	u"+%d%s speed on reloading guns with loose rounds\n",
	u"-%d%s APs to pickup items\n",
	u"-%d%s APs to work backpack\n",
	u"-%d%s APs to handle doors\n",
	u"-%d%s APs to plant/remove bombs and mines\n",
	u"-%d%s APs to attach items\n",
};

STR16 gzIMPMinorTraitsHelpTextsMelee[]=
{
	u"-%d%s APs to attack with blades\n",
	u"+%d%s CtH with blades\n",
	u"+%d%s CtH with blunt melee weapons\n",
	u"+%d%s damage with blades\n",
	u"+%d%s damage with blunt melee weapons\n",
	u"Aimed attack with any melee weapon deals +%d%s damage\n",
	u"+%d%s chance to dodge attack from melee blades\n",
	u"+%d%s additional chance to dodge melee blades if holding a blade\n",
	u"+%d%s chance to dodge attack from blunt melee weapons\n",
	u"+%d%s additional chance to dodge blunt melee weapons if holding a blade\n",
};

STR16 gzIMPMinorTraitsHelpTextsThrowing[]=
{
	u"-%d%s basic APs to throw blades\n",
	u"+%d%s max range when throwing blades\n",
	u"+%d%s CtH when throwing blades\n",
	u"+%d%s CtH when throwing blades per aim click\n",
	u"+%d%s damage with throwing blades\n",
	u"+%d%s damage with throwing blades per aim click\n",
	u"+%d%s chance to inflict critical hit with throwing blade if not seen or heard\n",
	u"+%d critical hit with throwing blade multiplier\n",
	u"Adds %d more aim click for throwing blades\n",
	u"Adds %d more aim clicks for throwing blades\n",
};

STR16 gzIMPMinorTraitsHelpTextsNightOps[]=
{
	u"+%d to effective sight range in the dark\n",
	u"+%d to general effective hearing range\n",
	u"+%d additional hearing range in the dark\n",
	u"+%d to interrupts modifier in the dark\n",
	u"-%d need to sleep\n",
};

STR16 gzIMPMinorTraitsHelpTextsStealthy[]=
{
	u"-%d%s APs to move quietly\n",
	u"+%d%s chance to move quietly\n",
	u"+%d%s stealth (being 'invisible' if unnoticed)\n",
	u"Reduced cover penalty for movement by %d%s\n",
	u"-%d%s chance to be interrupted\n",
};

STR16 gzIMPMinorTraitsHelpTextsAthletics[]=
{
	u"-%d%s APs for movement (running, walking, squatting, crawling, swimming, etc.)\n",
	u"-%d%s energy spent for moving, roof-climbing, obstacle-jumping, swimming, etc.\n",
};

STR16 gzIMPMinorTraitsHelpTextsBodybuilding[]=
{
	u"%d%s damage resistance\n",
	u"+%d%s effective strength for carrying weight capacity\n",
	u"Reduced energy lost when hit by HtH attack by %d%s\n",
	u"Increased damage needed to fall down by %d%s if hit on legs\n",
};

STR16 gzIMPMinorTraitsHelpTextsDemolitions[]=
{
	u"-%d%s APs to throw grenades\n",
	u"+%d%s max range when throwing grenades\n",
	u"+%d%s CtH when throwing grenades\n",
	u"+%d%s damage for set bombs and mines\n",
	u"+%d%s to attaching detonators check\n",
	u"+%d%s to planting/removing bombs check\n",
	u"Decreased chance of enemy detecting your bombs and mines (+%d bomb level)\n",
	u"Increased chance for shaped charge on opening doors (damage multiplied by %d)\n",
};

STR16 gzIMPMinorTraitsHelpTextsTeaching[]=
{
	u"+%d%s bonus to militia training speed\n",
	u"+%d%s bonus to effective leadership for determining militia training\n",
	u"+%d%s bonus to teach other mercs\n",
	u"Skill value treated to be +%d higher for being able to teach this skill to other mercs\n",
	u"+%d%s bonus to train stats through self-practice assignment\n",
};

STR16 gzIMPMinorTraitsHelpTextsScouting[]=
{
	u"+%d to effective sight range with scopes on weapons\n",
	u"+%d to effective sight range with binoculars (and scopes separated from weapons)\n",
	u"-%d tunnel vision with binoculars (and scopes separated from weapons)\n",
	u"If in sector, adjacent sectors will show exact number of enemies\n",
	u"If in sector, adjacent sectors will show presence of enemies, if any\n",
	u"Prevents enemy ambushes on your squad\n",
	u"Prevents bloodcat ambushes on your squad\n",
};
STR16 gzIMPMinorTraitsHelpTextsSnitch[]=
{
	u"Okazyjnie poinformuje cię o opiniach kolegów z oddziału.\n",
	u"Zapobiega złemu zachowaniu kolegów z oddziału (narkotyki, alkohol, kradzieże).\n",
	u"Może szerzyć propagandę w miastach.\n",
	u"Może zbierać plotki w miastach.\n",
	u"Może zostać umieszczony w więzieniu jako tajniak.\n",
	u"Jeżeli w dobrym nastroju, poprawia twoją reputację o %d każdego dnia.\n",
	u"+%d zasięg słuchu\n",
	
};
STR16 gzIMPMinorTraitsHelpTextsNone[]=
{
	u"No bonuses",
};

STR16 gzIMPOldSkillTraitsHelpTexts[]=
{
	u"+%d%s bonus to lockpicking\n",	// 0
	u"+%d%s hand to hand chance to hit\n",
	u"+%d%s hand to hand damage\n",
	u"+%d%s chance to dodge hand to hand attacks\n",
	u"Eliminates penalty to repair and handle\nelectronic things (locks, traps, rem. detonators, robot, etc.)\n",
	u"+%d to effective sight range in the dark\n",
	u"+%d to general effective hearing range\n",
	u"+%d extra hearing range in the dark\n",
	u"+%d to interrupts modifier in the dark\n",
	u"-%d need to sleep\n",
	u"+%d%s max range when throwing anything\n",	// 10
	u"+%d%s chance to hit when throwing anything\n",
	u"+%d%s chance to instantly kill by throwing knife if not seen or heard\n",
	u"+%d%s bonus to militia training and other mercs instructing speed\n",
	u"+%d%s effective leadership for militia training calculations\n",
	u"+%d%s chance to hit with rocket/grenade launchers and mortar\n",
	u"Auto fire/burst chance to hit penalty is divided by %d\n",
	u"Reduced chance for shooting unwanted bullets on autofire\n",
	u"+%d%s chance to move quietly\n",
	u"+%d%s stealth (being 'invisible' if unnoticed)\n",
	u"Eliminates CtH penalty when firing two weapons at once\n",	// 20
	u"+%d%s chance to hit with melee blades\n",
	u"+%d%s chance to dodge attacks by melee blades if having blade in hands\n",
	u"+%d%s chance to dodge attacks by melee blades if having anything else in hands\n",
	u"+%d%s chance to dodge hand to hand attacks if having blade in hands\n",
	u"-%d%s effective range to target with all weapons\n",
	u"+%d%s aiming bonus per aim click\n",
	u"Provides permanent camouflage\n",
	u"+%d%s hand to hand chance to hit\n",
	u"+%d%s hand to hand damage\n",
	u"+%d%s chance to dodge hand to hand attacks if having empty hands\n",	// 30
	u"+%d%s chance to dodge hand to hand attacks if not having empty hands\n",
	u"+%d%s chance to dodge attacks by melee blades\n",
	u"Can perform spinning kick attack on weakened enemies to deal double damage\n",
	u"Gains special animations for hand to hand combat\n",
	u"No bonuses",
};

STR16 gzIMPNewCharacterTraitsHelpTexts[]=
{
	u"A: No advantage.\nD: No disadvantage.",
	u"A: Better performance when a couple of mercs are nearby.\nD: Gains no morale when no other merc is nearby.",
	u"A: Better performance when no other merc is nearby.\nD: Gains no morale when in a group.",
	u"A: Morale sinks a little slower and grows faster than normal.\nD: Lower chance to detect traps and mines.",
	u"A: Bonus on training militia and is better at communicating with people.\nD: Gains no morale for actions of other mercs.",
	u"A: Slightly faster learning when self-practicing or as a student.\nD: Lower suppression and fear resistance.",
	u"A: Energy goes down a bit slower except on assignments such as doctor, repairman, militia trainer or if learning certain skills.\nD: Wisdom, leadership, explosives, mechanical and medical skills improve slightly slower.",
	u"A: Slightly better CtH on burst/autofire and inflicts slightly bigger damage in close combat\n    Gains a little more morale for killing.\nD: Penalty for actions that need patience like repairing items, picking locks, removing traps, doctoring, training militia.",
	u"A: Bonus for actions that need patience like repairing items, picking locks, removing traps, doctoring and training militia.\nD: Interrupt chance is slightly lowered.",
	u"A: Higher suppression and fear resistance.\n    Morale loss for taking damage and companions deaths is lower.\nD: Higher chance to be hit and enemy's penalty reduced when oneself is the moving target.",
	u"A: Gains morale on non-combat assignments (except training militia).\nD: Gains no morale for killing.",
	u"A: Higher chance for inflicting stat loss, which may also inflict special painful wounds.\n   Gains bonus morale for inflicting stat loss.\nD: Penalty in communicating with people and morale sinks faster while not in battle.",
	u"A: Better performance when mercs of opposite gender are nearby.\nD: Morale for mercs of the same gender grows slower when nearby.",
};

STR16 gzIMPDisabilitiesHelpTexts[]=
{
	u"No effects.",
	u"Problems with breathing and reduced overall performance when in tropical or desert sectors.",
	u"Will suffer panic attack if left alone in certain situations.",
	u"Overall performance is reduced when underground.",
	u"Will drown easily if attempt to swim.",
	u"A look at large insects can cause big problems\nand being in tropical sectors also reduces performance a bit.",
	u"Sometimes forgets orders given and will lose some APs if it happens in combat.",
	u"Will go psycho and shoot like mad once in a while\nand will lose morale if unable to do so with equipped weapon.",
	u"Drastically reduced hearing.",
	u"Reduced sight range.",
};


STR16 gzIMPProfileCostText[]=
{
	u"The profile cost is $%d. Authorize payment?",
};

STR16 zGioNewTraitsImpossibleText[]=
{
	u"You cannot choose the New Trait System with PROFEX utility deactivated. Check your JA2_Options.ini for entry: READ_PROFILE_DATA_FROM_XML.",
};
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//@@@:  New string as of March 3, 2000.
STR16	gzIronManModeWarningText[]=
{
	u"Wybrałeś tryb CZŁOWIEKA Z ŻELAZA. Opcja ta sprawi, że gra będzie dużo trudniejsza, ponieważ nie będzie możliwości zapisywania gry podczas walki. Będzie to miało wpływ na cały przebieg rozgrywki. Czy na pewno chcesz grać w trybie CZŁOWIEKA Z ŻELAZA?",
	u"Wybrałeś tryb CZŁOWIEKA Z ŻELIWA. Opcja ta sprawi, że gra będzie nieco trudniejsza, gdyż nie będziesz miał możliwości zapisywania gry podczas walki w trybie turowym. Będzie to miało wpływ na cały przebieg rozgrywki.  Czy na pewno chcesz grać w trybie CZŁOWIEKA Z ŻELIWA?",
	u"Wybrałeś tryb CZŁOWIEKA ZE STALI. Opcja ta sprawi, że gra będzie znacznie trudniejsza, gdyż będziesz mógł zapisać grę zaledwie raz dziennie, o %02d:00. Będzie to miało wpływ na cały przebieg rozgrywki. Jesteś pewien, że gra w trybie CZŁOWIEKA ZE STALI to dobry pomysł?",
};

STR16 gzDisplayCoverText[]=
{
	u"Osłona: %d/100 %s, Oświetlenie: %d/100",
	u"Zasięg broni: %d/%d pól, Szansa trafienia: %d/100",
	u"Zasięg broni: %d/%d pól, Stabilność broni: %d/100",
	u"Ukryj wyświetlani informacji o osłonie",
	u"Pokaż zasięg wzroku postaci",
	u"Pokaż stefy zagrożenia postaci",
	u"Las", // wanted to use jungle , but wood is shorter in german too (dschungel vs wald)
	u"Miasto",
	u"Pustynia",
	u"Śnieg",
	u"Las i pustynia",
	u"Las i miasto",
	u"Las i śnieg",
	u"Pustynia i miasto",
	u"Pustynia i śnieg",
	u"Miasto i śnieg",
	u"-", // yes empty for now
	u"Osłona: %d/100, Oświetlenie: %d/100",
	u"Odgłos kroków",
	u"Trudność skradania",
	u"Poziom pułapek",
};


#endif
