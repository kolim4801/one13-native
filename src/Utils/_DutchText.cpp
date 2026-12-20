// Modified 2026-12-16 by the JA2 Native Port contributors: restore the item sale and personnel contract labels and distinguish the no-skills message. Add the final weapon tooltip entry.
// Modified 2026-12-15 by the JA2 Native Port contributors: align web titles with laptop modes and separate helicopter ETA messages.
// Modified 2026-10-30 by the JA2 Native Port contributors: encyclopedia filter text sizes, wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("DUTCH")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
#else
	#include "Language Defines.h"
	#if defined( DUTCH )
		#include "Text.h"
		#include "FileMan.h"
		#include "Scheduling.h"
		#include "EditorMercs.h"
		#include "Item Statistics.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_DutchText_public_symbol(void){;}

#ifdef DUTCH



/*

******************************************************************************************************
**                                  IMPORTANT TRANSLATION NOTES                                     **
******************************************************************************************************

GENERAL INSTRUCTIONS
- Always be aware that foreign strings should be of equal or shorter length than the English equivalent.  
	I know that this is difficult to do on many occasions due to the nature of foreign languages when 
	compared to English.  By doing so, this will greatly reduce the amount of work on both sides.  In 
	most cases (but not all), JA2 interfaces were designed with just enough space to fit the English word.  
	The general rule is if the string is very short (less than 10 characters), then it's short because of 
	interface limitations.  On the other hand, full sentences commonly have little limitations for length.  
	Strings in between are a little dicey.
- Never translate a string to appear on multiple lines.  All strings L"This is a really long string...", 
	must fit on a single line no matter how long the string is.  All strings start with L" and end with ",
- Never remove any extra spaces in strings.  In addition, all strings containing multiple sentences only 
	have one space after a period, which is different than standard typing convention.  Never modify sections 
	of strings contain combinations of % characters.  These are special format characters and are always 
	used in conjunction with other characters.  For example, %s means string, and is commonly used for names,
	locations, items, etc.  %d is used for numbers.  %c%d is a character and a number (such as A9).  
	%% is how a single % character is built.  There are countless types, but strings containing these 
	special characters are usually commented to explain what they mean.  If it isn't commented, then 
	if you can't figure out the context, then feel free to ask SirTech.
- Comments are always started with // Anything following these two characters on the same line are 
	considered to be comments.  Do not translate comments.  Comments are always applied to the following 
	string(s) on the next line(s), unless the comment is on the same line as a string.  
- All new comments made by SirTech will use "//@@@ comment" (without the quotes) notation.  By searching 
	for @@@ everytime you recieve a new version, it will simplify your task and identify special instructions.
  Commonly, these types of comments will be used to ask you to abbreviate a string.  Please leave the 
	comments intact, and SirTech will remove them once the translation for that particular area is resolved.
- If you have a problem or question with translating certain strings, please use "//!!! comment" 
	(without the quotes).  The syntax is important, and should be identical to the comments used with @@@ 
	symbols.  SirTech will search for !!! to look for your problems and questions.  This is a more 
	efficient method than detailing questions in email, so try to do this whenever possible.


	
FAST HELP TEXT -- Explains how the syntax of fast help text works.
**************

1) BOLDED LETTERS
	The popup help text system supports special characters to specify the hot key(s) for a button.  
	Anytime you see a '|' symbol within the help text string, that means the following key is assigned
	to activate the action which is usually a button.  

	EX:  L"|Map Screen" 

	This means the 'M' is the hotkey.  In the game, when somebody hits the 'M' key, it activates that
	button.  When translating the text to another language, it is best to attempt to choose a word that
	uses 'M'.  If you can't always find a match, then the best thing to do is append the 'M' at the end
	of the string in this format:

	EX:  L"Ecran De Carte (|M)"  (this is the French translation)

	Other examples are used multiple times, like the Esc key  or "|E|s|c" or Space -> (|S|p|a|c|e)

2) NEWLINE
  Any place you see a \n within the string, you are looking at another string that is part of the fast help
	text system.  \n notation doesn't need to be precisely placed within that string, but whereever you wish 
	to start a new line. 

	EX:  L"Clears all the mercs' positions,\nand allows you to re-enter them manually." 

	Would appear as:

				Clears all the mercs' positions,
				and allows you to re-enter them manually.

	NOTE:  It is important that you don't pad the characters adjacent to the \n with spaces.  If we did this
	       in the above example, we would see

	WRONG WAY -- spaces before and after the \n
	EX:  L"Clears all the mercs' positions, \n and allows you to re-enter them manually." 

	Would appear as: (the second line is moved in a character)
		
				Clears all the mercs' positions,
 				 and allows you to re-enter them manually.


@@@ NOTATION
************

	Throughout the text files, you'll find an assortment of comments.  Comments are used to describe the
	text to make translation easier, but comments don't need to be translated.  A good thing is to search for
	"@@@" after receiving new version of the text file, and address the special notes in this manner.  

!!! NOTATION
************

	As described above, the "!!!" notation should be used by you to ask questions and address problems as
	SirTech uses the "@@@" notation.

*/

CHAR16	XMLTacticalMessages[1000][MAX_MESSAGE_NAMES_CHARS] = 
{
	u"",
};
//Encyclopedia

STR16 pMenuStrings[] =
{
	//Encyclopedia
	u"Locations", // 0
	u"Characters",
	u"Items",
	u"Quests",
	u"Menu 5",
	u"Menu 6", //5
	u"Menu 7", 
	u"Menu 8",
	u"Menu 9",
	u"Menu 10",
	u"Menu 11", //10
	u"Menu 12",
	u"Menu 13",
	u"Menu 14",
	u"Menu 15",
	u"Menu 15", // 15
	
	//Briefing Room
	u"Enter",
};

STR16	pOtherButtonsText[] =
{
	u"Briefing", 
	u"Accept",
};

STR16	pOtherButtonsHelpText[] =
{
	u"Briefing",
	u"Accept missions",
};


STR16	pLocationPageText[] =
{
	u"Prev page",
	u"Photo", 
	u"Next page",
};

STR16	pSectorPageText[] =
{
	u"<<",
	u"Main page",
	u">>",
	u"Type: ",
	u"Empty data",
	u"Missing of defined missions. Add missions to the file TableData\\BriefingRoom\\BriefingRoom.xml. First mission has to be visible. Put value Hidden = 0.",
	u"Briefing Room. Please click the 'Enter' button.",		// TODO.Translate
};

STR16	pEncyclopediaTypeText[] = 
{
	u"Unknown",// 0 - unknown
	u"City", //1 - cities
	u"SAM Site", //2 - SAM Site
	u"Other location", //3 - other location
	u"Mines", //4 - mines 
	u"Military complex", //5 - military complex 
	u"Laboratory complex",  //6 - laboratory complex 
	u"Factory complex", //7 - factory complex 
	u"Hospital", //8 - hospital 
	u"Prison", //9 - prison
    u"Airport", //10 - air port 
};

STR16	pEncyclopediaHelpCharacterText[] = 
{
	u"Show all",
	u"Show AIM",
	u"Show MERC",
	u"Show RPC",
	u"Show NPC",
	u"Show Pojazd",
	u"Show IMP",
	u"Show EPC",
	u"Filter",
};

STR16	pEncyclopediaShortCharacterText[] = 
{
	u"All",
	u"AIM",
	u"MERC",
	u"RPC",
	u"NPC",
	u"Veh.",
	u"IMP",
	u"EPC",
	u"Filter",
};

STR16	pEncyclopediaHelpText[] = 
{
	u"Show all",
	u"Show cities",
	u"Show SAM Sites",
	u"Show other location",
	u"Show mines",
	u"Show military complex",
	u"Show laboratory complex",
	u"Show Factory complex",
	u"Show hospital",
	u"Show prison",
	u"Show air port",
};

STR16	pEncyclopediaSkrotyText[] = 
{
	u"All",
	u"City",
	u"SAM",
	u"Other",
	u"Mine",
	u"Mil.",
	u"Lab.",
	u"Fact.",
	u"Hosp.",
	u"Prison",
	u"Air.",
};

// TODO.Translate
STR16	pEncyclopediaFilterLocationText[] =
{//major location filter button text max 7 chars
//..L"------v"
	u"All",//0
	u"City",
	u"SAM",
	u"Mine",
	u"Airport",
	u"Wilder.",
	u"Underg.",
	u"Facil.",
	u"Other",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Show All",//facility index + 1
	u"Show Cities",
	u"Show SAM sites",
	u"Show mines",
	u"Show airports",
	u"Show sectors in wilderness",
	u"Show underground sectors",
	u"Show sectors with facilities\n[|L|B]toggle filter\n[|R|B]reset filter",
	u"Show Other sectors",
};

STR16 pEncyclopediaSubFilterLocationText[] =
{//item subfilter button text max 7 chars
//..L"------v"
	u"",//reserved. Insert new city filters above!
	u"",//reserved. Insert new SAM filters above!
	u"",//reserved. Insert new mine filters above!
	u"",//reserved. Insert new airport filters above!
	u"",//reserved. Insert new wilderness filters above!
	u"",//reserved. Insert new underground sector filters above!
	u"",//reserved. facility filter texts are dynamicly loaded, leave this marker empty!
	u"",//reserved. Insert new other filters above!
};
// TODO.Translate
STR16	pEncyclopediaFilterCharText[] =
{//major char filter button text
//..L"------v"
	u"All",//0
	u"A.I.M.",
	u"MERC",
	u"RPC",
	u"NPC",
	u"IMP",
	u"Other",//add new filter buttons before other
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Show All",//Other index + 1
	u"Show A.I.M. members",
	u"Show M.E.R.C staff",
	u"Show Rebels",
	u"Show Non-hirable Characters",
	u"Show Player created Characters",
	u"Show Other\n[|L|B] toggle filter\n[|R|B] reset filter",
};
// TODO.Translate
STR16	pEncyclopediaSubFilterCharText[] =
{//item subfilter button text
//..L"------v"
	u"",//reserved. Insert new AIM filters above!
	u"",//reserved. Insert new MERC filters above!
	u"",//reserved. Insert new RPC filters above!
	u"",//reserved. Insert new NPC filters above!
	u"",//reserved. Insert new IMP filters above!
//Other-----v"
	u"Vehic.",
	u"EPC",
	u"",//reserved. Insert new Other filters above!
};
// TODO.Translate
STR16	pEncyclopediaFilterItemText[] = 
{//major item filter button text max 7 chars
//..L"------v"
	u"All",//0
	u"Gun",
	u"Ammo",
	u"Armor",
	u"LBE",
	u"Attach.",
	u"Misc",//add new filter buttons before misc
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Show All",//misc index + 1
	u"Show Guns\n[|L|B] toggle filter\n[|R|B] reset filter",
	u"Show Amunition\n[|L|B] toggle filter\n[|R|B] reset filter",
	u"Show Armor Gear\n[|L|B] toggle filter\n[|R|B] reset filter",
	u"Show LBE Gear\n[|L|B] toggle filter\n[|R|B] reset filter",
	u"Show Attachments\n[|L|B] toggle filter\n[|R|B] reset filter",
	u"Show Misc Items\n[|L|B] toggle filter\n[|R|B] reset filter",
};
// TODO.Translate
STR16 pEncyclopediaSubFilterItemText[] =
{//item subfilter button text max 7 chars
//..L"------v"
//Guns......v"
	u"Pistol",
	u"M.Pist.",
	u"SMG",
	u"Rifle",
	u"SN Rif.",
	u"AS Rif.",
	u"MG",
	u"Shotgun",
	u"H.Weap.",
	u"",//reserved. insert new gun filters above!
//Amunition.v"
	u"Pistol",
	u"M.Pist.",
	u"SMG",
	u"Rifle",
	u"SN Rif.",
	u"AS Rif.",
	u"MG",
	u"Shotgun",
	u"H.Weap.",
	u"",//reserved. insert new ammo filters above!
//Armor.....v"
	u"Helmet",
	u"Vest",
	u"Pant",
	u"Plate",
	u"",//reserved. insert new armor filters above!
//LBE.......v"
	u"Tight",
	u"Vest",
	u"Combat",
	u"Backp.",
	u"Pocket",
	u"Other",
	u"",//reserved. insert new LBE filters above!
//Attachments"
	u"Optic",
	u"Side",
	u"Muzzle",
	u"Extern.",
	u"Intern.",
	u"Other",
	u"",//reserved. insert new attachment filters above!
//Misc......v"
	u"Blade",
	u"T.Knife",
	u"Punch",
	u"Grenade",
	u"Bomb",
	u"Medikit",
	u"Kit",
	u"Face",
	u"Other",
	u"",//reserved. insert new misc filters above!
//add filters for a new button here
};
// TODO.Translate
STR16 pEncyclopediaFilterQuestText[] =
{//major quest filter button text max 7 chars
//..L"------v"
	u"All",
	u"Active",
	u"Compl.",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Show All",//misc index + 1
	u"Show Active Quests",
	u"Show Completed Quests",
};

STR16 pEncyclopediaSubFilterQuestText[] =
{//Quest subfilter button text max 7 chars, not used, but needed if any subfilters are added
//..L"------v"
	u"",//reserved. insert new active quest subfilters above!
	u"",//reserved. insert new completed quest subfilters above!
};
#ifdef JA2_NATIVE
// Modified 2026-10-30 by the JA2 Native Port contributors: element counts for GameInitEncyclopediaData_NEW().
UINT32 guiEncyclopediaSubFilterTextSize[4] = {
	sizeof(pEncyclopediaSubFilterLocationText) / sizeof(STR16), sizeof(pEncyclopediaSubFilterCharText) / sizeof(STR16),
	sizeof(pEncyclopediaSubFilterItemText) / sizeof(STR16), sizeof(pEncyclopediaSubFilterQuestText) / sizeof(STR16) };
#endif

STR16	pEncyclopediaShortInventoryText[] = 
{
	u"All", //0
	u"Gun",
	u"Ammo",
	u"LBE",
	u"Misc",
	
	u"All", //5
	u"Gun",
	u"Ammo",
	u"LBE Gear",
	u"Misc",
};

STR16			BoxFilter[] =
{
	// Guns
	u"Heavy",
	u"Pistol",
	u"M. Pist.",
	u"SMG",
	u"Rifle",
	u"S. Rifle",
	u"A. Rifle",
	u"MG",
	u"Shotgun",

	// Ammo
	u"Pistol",
	u"M. Pist.", //10
	u"SMG",
	u"Rifle",
	u"S. Rifle",
	u"A. Rifle",
	u"MG",
	u"Shotgun",

	// Used
	u"Guns",
	u"Armor",
	u"LBE Gear",
	u"Misc", //20

	// Armour
	u"Helmets",
	u"Vests",
	u"Leggings",
	u"Plates",

	// Misc
	u"Blades",
	u"Th. Knife",
	u"Melee",
	u"Grenades",
	u"Bombs",
	u"Med.", //30
	u"Kits",
	u"Face",
	u"LBE",
	u"Misc.", //34
};
//-----------

// Editor
//Editor Taskbar Creation.cpp
STR16 iEditorItemStatsButtonsText[] =
{
	u"Delete",
	u"Delete item (|D|e|l)",
};

STR16 FaceDirs[8] = 
{ 
	u"north",
	u"northeast",
	u"east",
	u"southeast",
	u"south",
	u"southwest",
	u"west",
	u"northwest"
};

STR16 iEditorMercsToolbarText[] = 
{
 u"Toggle viewing of players", //0
 u"Toggle viewing of enemies",
 u"Toggle viewing of creatures",
 u"Toggle viewing of rebels",
 u"Toggle viewing of civilians",
 
 u"Player",
 u"Enemy",
 u"Creature",
 u"Rebels",
 u"Civilian",
 
 u"DETAILED PLACEMENT", //10
 u"General information mode",
 u"Physical appearance mode",
 u"Attributes mode",
 u"Inventory mode",
 u"Profile ID mode",
 u"Schedule mode",
 u"Schedule mode",
 u"DELETE",
 u"Delete currently selected merc (|D|e|l)",
 u"NEXT", //20
 u"Find next merc (|S|p|a|c|e)\nFind previous merc (|C|t|r|l+|S|p|a|c|e)",
 u"Toggle priority existance",
 u"Toggle whether or not placement\nhas access to all doors",
 
 //Orders
 u"STATIONARY",
 u"ON GUARD",
 u"ON CALL",
 u"SEEK ENEMY",
 u"CLOSE PATROL",
 u"FAR PATROL",
 u"POINT PATROL", //30
 u"RND PT PATROL",
 
 //Attitudes
 u"DEFENSIVE",
 u"BRAVE SOLO",
 u"BRAVE AID",
 u"AGGRESSIVE",
 u"CUNNING SOLO",
 u"CUNNING AID",
 
 u"Set merc to face %s",
 
 u"Find",
 u"BAD", //40
 u"POOR",
 u"AVERAGE",
 u"GOOD",
 u"GREAT",
 
 u"BAD",
 u"POOR",
 u"AVERAGE",
 u"GOOD",
 u"GREAT",
 
 u"Previous color set", //50
 u"Next color set",
 
 u"Previous body type",
 u"Next body type",
 
 u"Toggle time variance (+ or - 15 minutes)",
 u"Toggle time variance (+ or - 15 minutes)",
 u"Toggle time variance (+ or - 15 minutes)",
 u"Toggle time variance (+ or - 15 minutes)",
 
 u"No action",
 u"No action",
 u"No action", //60
 u"No action",
 
 u"Clear Schedule",
 
 u"Find selected merc",
};

STR16 iEditorBuildingsToolbarText[] =
{
	u"ROOFS",  //0
	u"WALLS",
	u"ROOM INFO",

	u"Place walls using selection method",
	u"Place doors using selection method",
	u"Place roofs using selection method",
	u"Place windows using selection method",
	u"Place damaged walls using selection method.",
	u"Place furniture using selection method",
	u"Place wall decals using selection method",
	u"Place floors using selection method", //10
	u"Place generic furniture using selection method",
	u"Place walls using smart method",
	u"Place doors using smart method",
	u"Place windows using smart method",
	u"Place damaged walls using smart method",
	u"Lock or trap existing doors",

	u"Add a new room",
	u"Edit cave walls.",
	u"Remove an area from existing building.",
	u"Remove a building", //20
	u"Add/replace building's roof with new flat roof.",
	u"Copy a building",
	u"Move a building",
	u"Draw room number\n(Hold |S|h|i|f|t to reuse room number)",
	u"Erase room numbers",

	u"Toggle |Erase mode",
	u"Undo last change (|B|a|c|k|s|p|a|c|e)",
	u"Cycle brush size (|A/|Z)",
	u"Roofs (|H)",
	u"|Walls", //30
	u"Room Info (|N)",
};

STR16 iEditorItemsToolbarText[] =
{
	u"Wpns", //0
	u"Ammo",
	u"Armour",
	u"LBE",
	u"Exp",
	u"E1",
	u"E2",
	u"E3",
	u"Triggers",
	u"Keys",
	u"Rnd", //10
	u"Previous (|,)",		// previous page
	u"Next (|.)",		// next page
};

STR16 iEditorMapInfoToolbarText[] =
{
	u"Add ambient light source", //0
	u"Toggle fake ambient lights.",
	u"Add exit grids (r-clk to query existing).",
	u"Cycle brush size (|A/|Z)",
	u"Undo last change (|B|a|c|k|s|p|a|c|e)",
	u"Toggle |Erase mode",
	u"Specify north point for validation purposes.",
	u"Specify west point for validation purposes.",
	u"Specify east point for validation purposes.",
	u"Specify south point for validation purposes.",
	u"Specify center point for validation purposes.", //10
	u"Specify isolated point for validation purposes.",
};

STR16 iEditorOptionsToolbarText[]=
{
	u"New outdoor level",  //0
	u"New basement",
	u"New cave level",
	u"Save map (|C|t|r|l+|S)",
	u"Load map (|C|t|r|l+|L)",
	u"Select tileset",
	u"Leave Editor mode",
	u"Exit game (|A|l|t+|X)",
	u"Create radar map",
	u"When checked, the map will be saved in original JA2 map format. Items with ID > 350 will be lost.\nThis option is only valid on 'normal' size maps that do not reference grid numbers (e.g: exit grids) > 25600.",
	u"When checked and you load a map, the map will be enlarged automatically depending on the selected Rows and Cols.",
};

STR16 iEditorTerrainToolbarText[] =
{
	u"Draw |Ground textures", //0
	u"Set map ground textures",
	u"Place banks and |Cliffs",
	u"Draw roads (|P)",
	u"Draw |Debris",
	u"Place |Trees & bushes",
	u"Place |Rocks",
	u"Place barrels & |Other junk",
	u"Fill area",
	u"Undo last change (|B|a|c|k|s|p|a|c|e)",
	u"Toggle |Erase mode", //10
	u"Cycle brush size (|A/|Z)",
	u"Raise brush density (|])",
	u"Lower brush density (|[)",
};

STR16 iEditorTaskbarInternalText[]=
{
	u"Terrain", //0
	u"Buildings",
	u"Items",
	u"Mercs",
	u"Map Info",
	u"Options",
	u"|./|,: Cycle 'width: xx' dimensions\n|P|g |U|p/|P|g |D|n: Previous/Next tile for selected object(s)/in smart method", //Terrain fasthelp text
	u"|./|,: Cycle 'width: xx' dimensions\n|P|g |U|p/|P|g |D|n: Previous/Next tile for selected object(s)/in smart method", //Buildings fasthelp text
	u"|S|p|a|c|e: Select next item\n|C|t|r|l+|S|p|a|c|e: Select previous item\n \n|/: Place same item under mouse cursor\n|C|t|r|l+|/: Place new item under mouse cursor", //Items fasthelp text
	u"|1-|9: Set waypoints\n|C|t|r|l+|C/|C|t|r|l+|V: Copy/Paste merc", //Mercs fasthelp text
	u"|C|t|r|l+|G: Go to grid no\n|S|h|i|f|t: Scroll beyond map boundary\n \n|I: Toggle overhead map\n|J: Toggle draw high ground\n|K: Toggle high ground markers\n|S|h|i|f|t+|L: Toggle map edge points\n|S|h|i|f|t+|T: Toggle treetops\n|U: Toggle world raise\n \n|./|,: Cycle 'width: xx' dimensions", //Map Info fasthelp text
	u"|C|t|r|l+|N: Create new map\n \n|F|5: Show Summary Info/Country Map\n|F|1|0: Remove all lights\n|F|1|1: Reverse schedules\n|F|1|2: Clear schedules\n \n|S|h|i|f|t+|R: Toggle random placement based on quantity of selected object(s)\n \nCommand Line options\n|-|D|O|M|A|P|S: Batch radarmap generation\n|-|D|O|M|A|P|S|C|N|V: Batch radarmap generation and covert maps to latest version", //Options fasthelp text
};

//Editor Taskbar Utils.cpp

STR16 iRenderMapEntryPointsAndLightsText[] =
{
	u"North Entry Point", //0
	u"West Entry Point",
	u"East Entry Point",
	u"South Entry Point",
	u"Center Entry Point",
	u"Isolated Entry Point",
	
	u"Prime",
	u"Night",
	u"24Hour",
};

STR16 iBuildTriggerNameText[] =
{
	u"Panic Trigger1", //0
	u"Panic Trigger2",
	u"Panic Trigger3",
	u"Trigger%d",
	 
	u"Pressure Action",
	u"Panic Action1",
	u"Panic Action2",
	u"Panic Action3",
	u"Action%d",
};

STR16 iRenderDoorLockInfoText[]=
{
	u"No Lock ID", //0
	u"Explosion Trap",
	u"Electric Trap",
	u"Siren Trap",
	u"Silent Alarm",
	u"Super Electric Trap", //5
	u"Brothel Siren Trap",
	u"Trap Level %d",
};

STR16 iRenderEditorInfoText[]=
{
	u"Save map in vanilla JA2 (v1.12) map format (Version: 5.00 / 25)", //0
	u"No map currently loaded.",
	u"File:  %S, Current Tileset:  %s",
	u"Enlarge map on loading",
};
//EditorBuildings.cpp
STR16 iUpdateBuildingsInfoText[] =
{
	u"TOGGLE", //0
	u"VIEWS",
	u"SELECTION METHOD",
	u"SMART METHOD",
	u"BUILDING METHOD",
	u"Room#", //5
};

STR16 iRenderDoorEditingWindowText[] =
{
	u"Editing lock attributes at map index %d.",
	u"Lock ID",
	u"Trap Type",
	u"Trap Level",
	u"Locked",
};

//EditorItems.cpp

STR16 pInitEditorItemsInfoText[] = 
{
	u"Pressure Action", //0
	u"Panic Action1",
	u"Panic Action2",
	u"Panic Action3",
	u"Action%d",
	
	u"Panic Trigger1", //5
	u"Panic Trigger2",
	u"Panic Trigger3",
	u"Trigger%d",
};

STR16 pDisplayItemStatisticsTex[] =
{
	u"Status Info Line 1",
	u"Status Info Line 2",
	u"Status Info Line 3",
	u"Status Info Line 4",
	u"Status Info Line 5",
};

//EditorMapInfo.cpp
STR16 pUpdateMapInfoText[] =
{
	u"R", //0
	u"G",
	u"B",
	
	u"Prime",
	u"Night",
	u"24Hrs", //5

	u"Radius",

	u"Underground",
	u"Light Level",

	u"Outdoors",
	u"Basement", //10
	u"Caves",

	u"Restricted",
	u"Scroll ID",

	u"Destination",
	u"Sector", //15
	u"Destination",
	u"Bsmt. Level",
	u"Dest.",
	u"GridNo",
};
//EditorMercs.cpp
CHAR16 gszScheduleActions[ 11 ][20] =
{
	u"No action",
	u"Lock door",
	u"Unlock door",
	u"Open door",
	u"Close door",
	u"Move to gridno",
	u"Leave sector",
	u"Enter sector",
	u"Stay in sector",
	u"Sleep",
	u"Ignore this!"
};

STR16 zDiffNames[5] = 
{ 
	u"Wimp", 
	u"Easy", 
	u"Average",
	u"Tough", 
	u"Steroid Users Only" 
};

STR16 EditMercStat[12] = 
{ 
	u"Max Health",
	u"Cur Health",
	u"Strength",
	u"Agility",
	u"Dexterity",
	u"Charisma",
	u"Wisdom",
	u"Marksmanship",
	u"Explosives",
	u"Medical",
	u"Scientific",
	u"Exp Level", 
};


STR16 EditMercOrders[8] = 
{ 
	u"Stationary",
	u"On Guard",
	u"Close Patrol",
	u"Far Patrol",
	u"Point Patrol",
	u"On Call",
	u"Seek Enemy", 
	u"Random Point Patrol",
};

STR16 EditMercAttitudes[6] = 
{ 
	u"Defensive",
	u"Brave Loner",
	u"Brave Buddy",
	u"Cunning Loner",
	u"Cunning Buddy",
	u"Aggressive", 
};

STR16 pDisplayEditMercWindowText[] =
{
	u"Merc Name:", //0
	u"Orders:",
	u"Combat Attitude:",
};

STR16 pCreateEditMercWindowText[] = 
{
	u"Merc Colors", //0
	u"Done",
	
	u"Previous merc standing orders",
	u"Next merc standing orders", 
	
	u"Previous merc combat attitude",
	u"Next merc combat attitude",	//5
	
	u"Decrease merc stat",
	u"Increase merc stat",
};

STR16 pDisplayBodyTypeInfoText[] =
{
	u"Random", //0
	u"Reg Male",
	u"Big Male",
	u"Stocky Male",
	u"Reg Female",
	u"NE Tank", //5
	u"NW Tank",
	u"Fat Civilian",
	u"M Civilian",
	u"Miniskirt",
	u"F Civilian", //10
	u"Kid w/ Hat",
	u"Humvee",
	u"Eldorado",
	u"Icecream Truck",
	u"Jeep", //15
	u"Kid Civilian",
	u"Domestic Cow",
	u"Cripple",
	u"Unarmed Robot",
	u"Larvae", //20
	u"Infant",
	u"Yng F Monster",
	u"Yng M Monster",
	u"Adt F Monster",
	u"Adt M Monster", //25
	u"Queen Monster",
	u"Bloodcat",
};

STR16 pUpdateMercsInfoText[] = 
{
	u" --=ORDERS=-- ", //0
	u"--=ATTITUDE=--",
	
	u"RELATIVE",
	u"ATTRIBUTES",
	
	u"RELATIVE",
	u"EQUIPMENT",
			
	u"RELATIVE",
	u"ATTRIBUTES",
	
	u"Army",
	u"Admin",
	u"Elite", //10
	
	u"Exp. Level",
	u"Life",
	u"LifeMax",
	u"Marksmanship",
	u"Strength",
	u"Agility",
	u"Dexterity",
	u"Wisdom",
	u"Leadership",
	u"Explosives", //20
	u"Medical",
	u"Mechanical",
	u"Morale",
	
	u"Hair color:",
	u"Skin color:",
	u"Vest color:",
	u"Pant color:",
	
	u"RANDOM",
	u"RANDOM",
	u"RANDOM", //30
	u"RANDOM",
	
	u"By specifying a profile index, all of the information will be extracted from the profile ",
	u"and override any values that you have edited.  It will also disable the editing features ",
	u"though, you will still be able to view stats, etc.  Pressing ENTER will automatically ",
	u"extract the number you have typed.  A blank field will clear the profile.  The current ",
	u"number of profiles range from 0 to ",
	
	u"Current Profile:  n/a              ",
	u"Current Profile: %s",
	
	u"STATIONARY",
	u"ON CALL", //40
	u"ON GUARD",
	u"SEEK ENEMY",
	u"CLOSE PATROL",
	u"FAR PATROL",
	u"POINT PATROL",
	u"RND PT PATROL",

	u"Action",
	u"Time",
	u"V",
	u"GridNo 1", //50
	u"GridNo 2",
	u"1)",
	u"2)",
	u"3)",
	u"4)",
	
	u"lock",
	u"unlock",
	u"open",
	u"close",
	
	u"Click on the gridno adjacent to the door that you wish to %s.", //60
	u"Click on the gridno where you wish to move after you %s the door.",
	u"Click on the gridno where you wish to move to.",
	u"Click on the gridno where you wish to sleep at.	Person will automatically return to original position after waking up.",
	u" Hit ESC to abort entering this line in the schedule.",
};

CHAR16 pRenderMercStringsText[][100] =
{
	u"Slot #%d",
	u"Patrol orders with no waypoints",
	u"Waypoints with no patrol orders",
};

STR16 pClearCurrentScheduleText[] =
{
	u"No action",
};

STR16 pCopyMercPlacementText[] =
{
	u"Placement not copied because no placement selected.",
	u"Placement copied.",
};

STR16 pPasteMercPlacementText[] = 
{
	u"Placement not pasted as no placement is saved in buffer.",
	u"Placement pasted.",
	u"Placement not pasted as the maximum number of placements for this team has been reached.",
};

//editscreen.cpp
STR16 pEditModeShutdownText[] = 
{
	u"Exit editor?",
};

STR16 pHandleKeyboardShortcutsText[] = 
{
	u"Are you sure you wish to remove all lights?", //0
	u"Are you sure you wish to reverse the schedules?",
	u"Are you sure you wish to clear all of the schedules?",
	
	u"Clicked Placement Enabled",
	u"Clicked Placement Disabled",
	
	u"Draw High Ground Enabled", //5
	u"Draw High Ground Disabled",
	
	u"Number of edge points: N=%d E=%d S=%d W=%d",
	
	u"Random Placement Enabled",
	u"Random Placement Disabled",
	
	u"Removing Treetops", //10
	u"Showing Treetops",
	
	u"World Raise Reset",
	
	u"World Raise Set Old",
	u"World Raise Set",
};

STR16 pPerformSelectedActionText[] = 
{
	u"Creating radar map for %S", //0
	
	u"Delete current map and start a new basement level?",
	u"Delete current map and start a new cave level?",
	u"Delete current map and start a new outdoor level?",
	
	u" Wipe out ground textures? ",
};

STR16 pWaitForHelpScreenResponseText[] = 
{
	u"HOME", //0
	u"Toggle fake editor lighting ON/OFF",

	u"INSERT",
	u"Toggle fill mode ON/OFF",

	u"BKSPC",
	u"Undo last change",

	u"DEL",
	u"Quick erase object under mouse cursor",

	u"ESC",
	u"Exit editor",

	u"PGUP/PGDN", //10
	u"Change object to be pasted",

	u"F1",
	u"This help screen",

	u"F10",
	u"Save current map",

	u"F11",
	u"Load map as current",

	u"+/-",
	u"Change shadow darkness by .01",

	u"SHFT +/-",  //20
	u"Change shadow darkness by .05",

	u"0 - 9",
	u"Change map/tileset filename",

	u"b",
	u"Change brush size",

	u"d",
	u"Draw debris",

	u"o",
	u"Draw obstacle",

	u"r", //30
	u"Draw rocks",

	u"t",
	u"Toggle trees display ON/OFF",

	u"g",
	u"Draw ground textures",

	u"w",
	u"Draw building walls",

	u"e",
	u"Toggle erase mode ON/OFF",

	u"h",  //40
	u"Toggle roofs ON/OFF",
};

STR16 pAutoLoadMapText[] =
{
	u"Map data has just been corrupted.  Don't save, don't quit, get Kris!  If he's not here, save the map using a temp filename and document everything you just did, especially your last action!",
	u"Schedule data has just been corrupted.  Don't save, don't quit, get Kris!  If he's not here, save the map using a temp filename and document everything you just did, especially your last action!",
};

STR16 pShowHighGroundText[] =
{
	u"Showing High Ground Markers",
	u"Hiding High Ground Markers",
};

//Item Statistics.cpp 
/*
CHAR16 gszActionItemDesc[ 34 ][ 30 ] =	// NUM_ACTIONITEMS = 34
{
	L"Klaxon Mine",
	L"Flare Mine",
	L"Teargas Explosion",
	L"Stun Explosion",
	L"Smoke Explosion",
	L"Mustard Gas",
	L"Land Mine",
	L"Open Door",
	L"Close Door",
	L"3x3 Hidden Pit",
	L"5x5 Hidden Pit",
	L"Small Explosion",
	L"Medium Explosion",
	L"Large Explosion",
	L"Toggle Door",
	L"Toggle Action1s",
	L"Toggle Action2s",
	L"Toggle Action3s",
	L"Toggle Action4s",
	L"Enter Brothel",
	L"Exit Brothel",
	L"Kingpin Alarm",
	L"Sex with Prostitute",
	L"Reveal Room",
	L"Local Alarm",
	L"Global Alarm",
	L"Klaxon Sound",
	L"Unlock door",
	L"Toggle lock",
	L"Untrap door",
	L"Tog pressure items",
	L"Museum alarm",
	L"Bloodcat alarm",
	L"Big teargas",
};
*/
STR16 pUpdateItemStatsPanelText[] =
{
	u"Toggle hide flag", //0
	u"No item selected.",
	u"Slot available for",
	u"random generation.",
	u"Keys not editable.",
	u"ProfileID of owner",
	u"Item class not implemented.",
	u"Slot locked as empty.",
	u"Status",
	u"Rounds",
	u"Trap Level", //10
	u"Quantity",
	u"Trap Level",
	u"Status",
	u"Trap Level",
	u"Status",
	u"Quantity",
	u"Trap Level",
	u"Dollars",
	u"Status",
	u"Trap Level", //20
	u"Trap Level",
	u"Tolerance",
	u"Alarm Trigger",
	u"Exist Chance",
	u"B",
	u"R",
	u"S",
};

STR16 pSetupGameTypeFlagsText[] =
{
	u"Item appears in both Sci-Fi and Realistic modes", //0
	u"Item appears in Realistic mode only",
	u"Item appears in Sci-Fi mode only",
};

STR16 pSetupGunGUIText[] =
{
	u"SILENCER", //0
	u"SNIPERSCOPE",
	u"LASERSCOPE",
	u"BIPOD",
	u"DUCKBILL",
	u"G-LAUNCHER", //5
};

STR16 pSetupArmourGUIText[] =
{
	u"CERAMIC PLATES", //0
};

STR16 pSetupExplosivesGUIText[] =
{
	u"DETONATOR",
};

STR16 pSetupTriggersGUIText[] =
{
	u"If the panic trigger is an alarm trigger,\nenemies won't attempt to use it if they\nare already aware of your presence.",
};

//Sector Summary.cpp

STR16 pCreateSummaryWindowText[]=
{
	u"Okay", //0
	u"A",
	u"G",
	u"B1",
	u"B2",
	u"B3", //5
	u"LOAD",
	u"SAVE",
	u"Update",
};

STR16 pRenderSectorInformationText[] =
{
	u"Tileset:  %s", //0
	u"Version Info:  Summary:  1.%02d,  Map:  %1.2f / %02d",
	u"Number of items:  %d", 
	u"Number of lights:  %d",
	u"Number of entry points:  %d",
	
	u"N",
	u"E",
	u"S",
	u"W",
	u"C",
	u"I", //10
	
	u"Number of rooms:  %d",
	u"Total map population:  %d",
	u"Enemies:  %d",
	u"Admins:  %d",
	
	u"(%d detailed, %d profile -- %d have priority existance)",
	u"Troops:  %d",
	
	u"(%d detailed, %d profile -- %d have priority existance)",
	u"Elites:  %d",
	
	u"(%d detailed, %d profile -- %d have priority existance)",
	u"Civilians:  %d",  //20
	
	u"(%d detailed, %d profile -- %d have priority existance)",
	
	u"Humans:  %d",
	u"Cows:  %d",
	u"Bloodcats:  %d",
	
	u"Creatures:  %d",
	
	u"Monsters:  %d",
	u"Bloodcats:  %d",
	
	u"Number of locked and/or trapped doors:  %d",
	u"Locked:  %d",
	u"Trapped:  %d", //30
	u"Locked & Trapped:  %d",
	
	u"Civilians with schedules:  %d",
	
	u"Too many exit grid destinations (more than 4)...",
	u"ExitGrids:  %d (%d with a long distance destination)",
	u"ExitGrids:  none",
	u"ExitGrids:  1 destination using %d exitgrids",
	u"ExitGrids:  2 -- 1) Qty: %d, 2) Qty: %d",
	u"ExitGrids:  3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d",
	u"ExitGrids:  3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d, 4) Qty: %d",
	u"Enemy Relative Attributes:  %d bad, %d poor, %d norm, %d good, %d great (%+d Overall)", //40
	u"Enemy Relative Equipment:  %d bad, %d poor, %d norm, %d good, %d great (%+d Overall)",
	u"%d placements have patrol orders without any waypoints defined.",
	u"%d placements have waypoints, but without any patrol orders.",
	u"%d gridnos have questionable room numbers.  Please validate.",
	
};

STR16 pRenderItemDetailsText[] =
{
	u"R",  //0
	u"S",
	u"Enemy",
	
	u"TOO MANY ITEMS TO DISPLAY!",
	
	u"Panic1",
	u"Panic2",
	u"Panic3",
	u"Norm1",
	u"Norm2",
	u"Norm3",
	u"Norm4", //10
	u"Pressure Actions",
	
	u"TOO MANY ITEMS TO DISPLAY!",
	
	u"PRIORITY ENEMY DROPPED ITEMS",
	u"None",
	
	u"TOO MANY ITEMS TO DISPLAY!",
	u"NORMAL ENEMY DROPPED ITEMS",
	u"TOO MANY ITEMS TO DISPLAY!",
	u"None",
	u"TOO MANY ITEMS TO DISPLAY!",
	u"ERROR:  Can't load the items for this map.  Reason unknown.", //20	
};

STR16 pRenderSummaryWindowText[] =
{
	u"CAMPAIGN EDITOR -- %s Version 1.%02d", //0
	u"(NO MAP LOADED).",
	u"You currently have %d outdated maps.",
	u"The more maps that need to be updated, the longer it takes.  It'll take ",
	u"approximately 4 minutes on a P200MMX to analyse 100 maps, so",
	u"depending on your computer, it may vary.",
	u"Do you wish to regenerate info for ALL these maps at this time (y/n)?",
	
	u"There is no sector currently selected.",
	
	u"Entering a temp file name that doesn't follow campaign editor conventions...",
	
	u"You need to either load an existing map or create a new map before being",
	u"able to enter the editor, or you can quit (ESC or Alt+x).", //10

	u", ground level",					
	u", underground level 1",	
	u", underground level 2",	
	u", underground level 3",	
	u", alternate G level",					
	u", alternate B1 level",	
	u", alternate B2 level",	
	u", alternate B3 level",
	
	u"ITEM DETAILS -- sector %s",
	u"Summary Information for sector %s:", //20
	
	u"Summary Information for sector %s",
	u"does not exist.",
	
	u"Summary Information for sector %s",
	u"does not exist.",
	
	u"No information exists for sector %s.",
	
	u"No information exists for sector %s.",
	
	u"FILE:  %s",
	
	u"FILE:  %s",
	
	u"Override READONLY",
	u"Overwrite File", //30
	
	u"You currently have no summary data.  By creating one, you will be able to keep track",
	u"of information pertaining to all of the sectors you edit and save.  The creation process",
	u"will analyse all maps in your \\MAPS directory, and generate a new one.  This could",
	u"take a few minutes depending on how many valid maps you have.  Valid maps are",
	u"maps following the proper naming convention from a1.dat - p16.dat.  Underground maps", 
	u"are signified by appending _b1 to _b3 before the .dat (ex:  a9_b1.dat). ",
	
	u"Do you wish to do this now (y/n)?",
	
	u"No summary info.  Creation denied.",
	
	u"Grid",
	u"Progress", //40
	u"Use Alternate Maps",
	
	u"Summary",
	u"Items",
};

STR16 pUpdateSectorSummaryText[] =
{
	u"Analyzing map:  %s...",
};

STR16 pSummaryLoadMapCallbackText[] =
{
	u"Loading map:  %s",
};

STR16 pReportErrorText[] =
{
	u"Skipping update for %s.  Probably due to tileset conflicts...",
};

STR16 pRegenerateSummaryInfoForAllOutdatedMapsText[] =
{
	u"Generating map information",
};

STR16 pSummaryUpdateCallbackText[] =
{
	u"Generating map summary",
};

STR16 pApologizeOverrideAndForceUpdateEverythingText[] =
{
	u"MAJOR VERSION UPDATE",
	u"There are %d maps requiring a major version update.",
	u"Updating all outdated maps",
};

//selectwin.cpp
STR16 pDisplaySelectionWindowGraphicalInformationText[] =
{
	u"%S[%d] from default tileset %s (%d, %S)",
	u"File: %S, subindex: %d (%d, %S)",
	u"Tileset:  %s",
};

STR16 pDisplaySelectionWindowButtonText[] =
{
	u"Accept selections (|E|n|t|e|r)",
	u"Cancel selections (|E|s|c)\nClear selections (|S|p|a|c|e)",
	u"Scroll window up (|U|p)",
	u"Scroll window down (|D|o|w|n)",
};

//Cursor Modes.cpp
STR16 wszSelType[6] = {
 u"Small", 
 u"Medium", 
 u"Large", 
 u"XLarge", 
 u"Width: xx", 
 u"Area" 
 };
 
//---

// TODO.Translate
CHAR16  gszAimPages[ 6 ][ 20 ] =
{
	u"Page 1/2", //0
	u"Page 2/2",
	
	u"Page 1/3",
	u"Page 2/3",
	u"Page 3/3",
	
	u"Page 1/1", //5
};

// by Jazz: TODO.Translate
CHAR16 zGrod[][500] =
{
	u"Robot", //0    // Robot
};

STR16 pCreditsJA2113[] =
{
	u"@T,{;JA2 v1.13 Development Team",
	u"@T,C144,R134,{;Coding",
	u"@T,C144,R134,{;Graphics and Sounds",
	u"@};(Various other mods!)",
	u"@T,C144,R134,{;Items",
	u"@T,C144,R134,{;Other Contributors",
	u"@};(All other community members who contributed input and feedback!)",
};

CHAR16 ItemNames[MAXITEMS][80] =
{
	u"",
};


CHAR16 ShortItemNames[MAXITEMS][80] =
{
	u"",
};

// Different weapon calibres
// CAWS is Close Assault Weapon System and should probably be left as it is
// NATO is the North Atlantic Treaty Organization
// WP is Warsaw Pact
// cal is an abbreviation for calibre
CHAR16 AmmoCaliber[MAXITEMS][20];// =
//{
//	L"0",
//	L".38 kal",
//	L"9mm",
//	L".45 kal",
//	L".357 kal",
//	L"12 gauge",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm NAVO",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monster",
//	L"Raket",
//	L"", // dart
//	L"", // flame
//};

// This BobbyRayAmmoCaliber is virtually the same as AmmoCaliber however the bobby version doesnt have as much room for the words.
// 
// Different weapon calibres
// CAWS is Close Assault Weapon System and should probably be left as it is
// NATO is the North Atlantic Treaty Organization
// WP is Warsaw Pact
// cal is an abbreviation for calibre
CHAR16 BobbyRayAmmoCaliber[MAXITEMS][20] ;//=
//{
//	L"0",
//	L".38 kal",
//	L"9mm",
//	L".45 kal",
//	L".357 kal",
//	L"12 gauge",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm N.",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monster",
//	L"Raket",
//	L"", // dart
//};


CHAR16 WeaponType[][30] =
{
	u"Other",
	u"Pistol",
	u"Machine pistol",
	u"Machine Gun",
	u"Rifle",
	u"Sniper Rifle",
	u"Attack weapon",
	u"Light machine gun",
	u"Shotgun",
};

CHAR16 TeamTurnString[][STRING_LENGTH] =
{
	u"Beurt speler",
	u"Beurt opponent",
	u"Beurt beest",
	u"Beurt militie",
	u"Beurt burgers",
	u"Player_Plan",// planning turn
	u"Client #1",//hayden
	u"Client #2",//hayden
	u"Client #3",//hayden
	u"Client #4",//hayden
};

CHAR16 Message[][STRING_LENGTH] =
{
	u"",

	// In the following 8 strings, the %s is the merc's name, and the %d (if any) is a number.

	u"%s geraakt in hoofd en verliest een intelligentiepunt!",
	u"%s geraakt in de schouder en verliest een handigheidspunt!",
	u"%s geraakt in de borst en verliest een krachtspunt!",
	u"%s geraakt in het benen en verliest een beweeglijkspunt!",
	u"%s geraakt in het hoofd en verliest %d wijsheidspunten!",
	u"%s geraakt in de schouder en verliest %d handigheidspunten!",
	u"%s geraakt in de borst en verliest %d krachtspunten!",
	u"%s geraakt in de benen en verliest %d beweeglijkheidspunten!",
	u"Storing!",

	// The first %s is a merc's name, the second is a string from pNoiseVolStr,
	// the third is a string from pNoiseTypeStr, and the last is a string from pDirectionStr

	u"", //OBSOLETE
	u"Je versterkingen zijn gearriveerd!",

	// In the following four lines, all %s's are merc names

	u"%s herlaad.",
	u"%s heeft niet genoeg actiepunten!",
	u"%s verricht eerste hulp. (Druk een toets om te stoppen.)",
	u"%s en %s verrichten eerste hulp. (Druk een toets om te stoppen.)",
	// the following 17 strings are used to create lists of gun advantages and disadvantages
	// (separated by commas)
	u"reliable",
	u"unreliable",
	u"easy to repair",
	u"hard to repair",
	u"much damage",
	u"low damage",
	u"quick fire",
	u"slow fire",
	u"long range",
	u"short range",
	u"light",
	u"heavy",
	u"small",
	u"quick salvo",
	u"no salvo",
	u"large magazine",
	u"small magazine",

	// In the following two lines, all %s's are merc names

	u"%s's camouflage is verdwenen.",
	u"%s's camouflage is afgespoelt.",

	// The first %s is a merc name and the second %s is an item name

	u"Tweede wapen is leeg!",
	u"%s heeft %s gestolen.",

	// The %s is a merc name

	u"%s's wapen vuurt geen salvo.",

	u"Je hebt er al één van die vastgemaakt.",
	u"Samen voegen?",

	// Both %s's are item names

	u"Je verbindt %s niet met %s.",
	u"Geen",
	u"Eject ammo",
	u"Toebehoren",
	
	//You cannot use "item(s)" and your "other item" at the same time.
	//Ex:  You cannot use sun goggles and you gas mask at the same time.
	u"%s en %s zijn niet tegelijk te gebruiken.",

	u"Het item dat je aanwijst, kan vastgemaakt worden aan een bepaald item door het in een van de vier uitbreidingssloten te plaatsen.",
	u"Het item dat je aanwijst, kan vastgemaakt worden aan een bepaald item door het in een van de vier uitbreidingssloten te plaatsen. (Echter, het item is niet compatibel.)",
	u"Er zijn nog vijanden in de sector!",
	u"Je moet %s %s nog geven",
	u"kogel doorboorde %s in zijn hoofd!",
	u"Gevecht verlaten?",
	u"Dit samenvoegen is permanent. Verdergaan?",
	u"%s heeft meer energie!",
	u"%s is uitgegleden!",
	u"%s heeft %s niet gepakt!",
	u"%s repareert de %s",
	u"Stoppen voor ",
	u"Overgeven?",
	u"Deze persoon weigert je hulp.",
	u"Ik denk het NIET!",
	u"Chopper van Skyrider gebruiken? Eerst huurlingen TOEWIJZEN aan VOERTUIG/HELIKOPTER.",
	u"%s had tijd maar EEN geweer te herladen",
	u"Beurt bloodcats",
	u"automatic",
	u"no full auto",
	u"accurate",
	u"inaccurate",
	u"no semi auto",
	u"The enemy has no more items to steal!",
	u"The enemy has no item in its hand!",
// TODO.Translate
	u"%s's desert camouflage has worn off.",
	u"%s's desert camouflage has washed off.",
	
	u"%s's wood camouflage has worn off.",
	u"%s's wood camouflage has washed off.",
	
	u"%s's urban camouflage has worn off.",
	u"%s's urban camouflage has washed off.",
	
	u"%s's snow camouflage snow has worn off.",
	u"%s's snow camouflage has washed off.",

	u"You cannot attach %s to this slot.",
	u"The %s will not fit in any open slots.",
	u"There's not enough space for this pocket.", //TODO.Translate

	u"%s has repaired the %s as much as possible.", // TODO.Translate
	u"%s has repaired %s's %s as much as possible.",
};

// the country and its noun in the game
CHAR16 pCountryNames[][MAX_TOWN_NAME_LENGHT] =
{
#ifdef JA2UB
	u"Tracona",
	u"Traconian",
#else
	u"Arulco",
	u"Arulcan",
#endif
};

// the names of the towns in the game
CHAR16 pTownNames[MAX_TOWNS][MAX_TOWN_NAME_LENGHT] =
{
	u"",
	u"Omerta",
	u"Drassen",
	u"Alma",
	u"Grumm",
	u"Tixa",
	u"Cambria",
	u"San Mona",
	u"Estoni",
	u"Orta",
	u"Balime",
	u"Meduna",
	u"Chitzena",
};

// the types of time compression. For example: is the timer paused? at normal speed, 5 minutes per second, etc.
// min is an abbreviation for minutes

STR16 sTimeStrings[] =
{
	u"Pause",
	u"Normal",
	u"5 min",
	u"30 min",
	u"60 min",
	u"6 uur", 
};


// Assignment Strings: what assignment does the merc  have right now? For example, are they on a squad, training, 
// administering medical aid (doctor) or training a town. All are abbreviated. 8 letters is the longest it can be.

STR16 pAssignmentStrings[] =
{
	u"Team 1",
	u"Team 2",
	u"Team 3",
	u"Team 4",
	u"Team 5",
	u"Team 6",
	u"Team 7",
	u"Team 8",
	u"Team 9",
	u"Team 10",
	u"Team 11",
	u"Team 12",
	u"Team 13",
	u"Team 14",
	u"Team 15",
	u"Team 16",
	u"Team 17",
	u"Team 18",
	u"Team 19",
	u"Team 20",
	u"Dienst", // on active duty
	u"Dokter", // administering medical aid
	u"Patiënt", // getting medical aid
	u"Voertuig", // in a vehicle
	u"Onderweg", // in transit - abbreviated form
	u"Repareer", // repairing
	u"Radio Scan",	// scanning for nearby patrols	// TODO.Translate
	u"Oefenen", // training themselves  
	u"Militie", // training a town to revolt 
	u"M.Militia", //training moving militia units		// TODO.Translate
	u"Trainer", // training a teammate
	u"Student", // being trained by someone else 
	u"Get Item",	// get items	// TODO.Translate
	u"Staff", // operating a strategic facility			// TODO.Translate
	u"Eat",		// eating at a facility (cantina etc.)	// TODO.Translate
	u"Rest", // Resting at a facility					// TODO.Translate
	u"Prison",		// Flugente: interrogate prisoners
	u"Dood", // dead
	u"Uitgesc.", // abbreviation for incapacitated
	u"POW", // Prisoner of war - captured
	u"Kliniek", // patient in a hospital 
	u"Leeg",	// Vehicle is empty
	u"Snitch",	// facility: undercover prisoner (snitch)	// TODO.Translate
	u"Propag.",	// facility: spread propaganda
	u"Propag.",	// facility: spread propaganda (globally)
	u"Rumours",	// facility: gather information
	u"Propag.",	// spread propaganda
	u"Rumours",	// gather information
	u"Command",	// militia movement orders
	u"Diagnose", // disease diagnosis	//TODO.Translate
	u"Treat D.", // treat disease among the population
};


STR16 pMilitiaString[] =
{
	u"Militie", // the title of the militia box
	u"Unassigned", //the number of unassigned militia troops
	u"Milities kunnen niet herplaatst worden als er nog vijanden in de buurt zijn!",
	u"Some militia were not assigned to a sector. Would you like to disband them?", // TODO.Translate
};


STR16 pMilitiaButtonString[] =
{
	u"Auto", // auto place the militia troops for the player
	u"OK", // done placing militia troops
	u"Disband", // HEADROCK HAM 3.6: Disband militia	// TODO.Translate
	u"Unassign All", // move all milita troops to unassigned pool	// TODO.Translate
};

STR16 pConditionStrings[] = 
{
	u"Excellent", //the state of a soldier .. excellent health
	u"Good", // good health
	u"Fair", // fair health     
	u"Wounded", // wounded health
	u"Tired", // tired
	u"Bleeding", // bleeding to death
	u"Knocked out", // knocked out
	u"Dying", // near death 
	u"Dead", // dead
};

STR16 pEpcMenuStrings[] =
{
	u"On duty", // set merc on active duty
	u"Patient", // set as a patient to receive medical aid
	u"Vehicle", // tell merc to enter vehicle
	u"Alone", // let the escorted character go off on their own
	u"Close", // close this menu
};


// look at pAssignmentString above for comments

STR16 pPersonnelAssignmentStrings[] =
{
	u"Team 1",
	u"Team 2",
	u"Team 3",
	u"Team 4",
	u"Team 5",
	u"Team 6",
	u"Team 7",
	u"Team 8",
	u"Team 9",
	u"Team 10",
	u"Team 11",
	u"Team 12",
	u"Team 13",
	u"Team 14",
	u"Team 15",
	u"Team 16",
	u"Team 17",
	u"Team 18",
	u"Team 19",
	u"Team 20",
	u"Dienst", // on active duty
	u"Dokter", // administering medical aid
	u"Patiënt", // getting medical aid
	u"Voertuig", // in a vehicle
	u"Onderweg", // in transit - abbreviated form
	u"Repareer", // repairing
	u"Radio Scan",	// radio scan	// TODO.Translate
	u"Oefenen", // training themselves  
	u"Militie", // training a town to revolt 
	u"Training Mobile Militia",	// TODO.Translate
	u"Trainer", // training a teammate
	u"Student", // being trained by someone else
	u"Get Item",	// get items	// TODO.Translate
	u"Facility Staff",			// TODO.Translate
	u"Eat",		// eating at a facility (cantina etc.)	// TODO.Translate
	u"Resting at Facility",		// TODO.Translate
	u"Interrogate prisoners",		// Flugente: interrogate prisoners	TODO.Translate
	u"Dood", // dead
	u"Uitgesc.", // abbreviation for incapacitated
	u"POW", // Prisoner of war - captured
	u"Kliniek", // patient in a hospital 
	u"Leeg",	// Vehicle is empty
	u"Undercover Snitch",	// TODO.Translate	// facility: undercover prisoner (snitch)
	u"Spreading Propaganda",// TODO.Translate	// facility: spread propaganda
	u"Spreading Propaganda",// TODO.Translate	// facility: spread propaganda (globally)
	u"Gathering Rumours",// TODO.Translate			// facility: gather rumours	
	u"Spreading Propaganda",// TODO.Translate	// spread propaganda
	u"Gathering Rumours",// TODO.Translate			// gather information
	u"Commanding Militia",	// militia movement orders	// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// refer to above for comments

STR16 pLongAssignmentStrings[] =
{
	u"Team 1",
	u"Team 2",
	u"Team 3",
	u"Team 4",
	u"Team 5",
	u"Team 6",
	u"Team 7",
	u"Team 8",
	u"Team 9",
	u"Team 10",
	u"Team 11",
	u"Team 12",
	u"Team 13",
	u"Team 14",
	u"Team 15",
	u"Team 16",
	u"Team 17",
	u"Team 18",
	u"Team 19",
	u"Team 20",
	u"Dienst", // on active duty
	u"Dokter", // administering medical aid
	u"Patiënt", // getting medical aid
	u"Voertuig", // in a vehicle
	u"Onderweg", // in transit - abbreviated form
	u"Repareer", // repairing
	u"Radio Scan",	// radio scan	// TODO.Translate
	u"Oefenen", // training themselves  
	u"Militie", // training a town to revolt
	u"Train Mobiles",		// TODO.Translate
	u"Trainer", // training a teammate
	u"Student", // being trained by someone else
	u"Get Item",	// get items	// TODO.Translate
	u"Staff Facility",		// TODO.Translate
	u"Rest at Facility",	// TODO.Translate
	u"Interrogate prisoners",		// Flugente: interrogate prisoners TODO.Translate
	u"Dood", // dead
	u"Uitgesc.", // abbreviation for incapacitated
	u"POW", // Prisoner of war - captured
	u"Kliniek", // patient in a hospital 
	u"Leeg",	// Vehicle is empty
	u"Undercover Snitch",	// TODO.Translate	// facility: undercover prisoner (snitch)
	u"Spread Propaganda",// TODO.Translate	// facility: spread propaganda
	u"Spread Propaganda",// TODO.Translate	// facility: spread propaganda (globally)
	u"Gather Rumours",// TODO.Translate			// facility: gather rumours	
	u"Spread Propaganda",// TODO.Translate	// spread propaganda
	u"Gather Rumours",// TODO.Translate			// gather information
	u"Commanding Militia",	// militia movement orders	// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// the contract options

STR16 pContractStrings[] =
{
	u"Contract Opties:", 
	u"", // a blank line, required
	u"Voor een dag", // offer merc a one day contract extension
	u"Voor een week", // 1 week
	u"Voor twee weken", // 2 week
	u"Ontslag", // end merc's contract
	u"Stop", // stop showing this menu
};

STR16 pPOWStrings[] =
{
	u"POW",  //an acronym for Prisoner of War
	u"??",
};

STR16 pLongAttributeStrings[] =
{
	u"KRACHT",
	u"HANDIGHEID",
	u"BEWEEGLIJKHEID",
	u"WIJSHEID",
	u"TREFZEKERHEID",
	u"MEDISCH",
	u"TECHNISCH",
	u"LEIDERSCHAP",
	u"EXPLOSIEVEN",
	u"NIVEAU",
};

STR16 pInvPanelTitleStrings[] =
{
	u"Wapen", // the armor rating of the merc
	u"Gew.", // the weight the merc is carrying
	u"Camo", // the merc's camouflage rating
	u"Camouflage:",
	u"Protection:",
};

STR16 pShortAttributeStrings[] =
{
	u"Bew", // the abbreviated version of : agility
	u"Han", // dexterity
	u"Kra", // strength
	u"Ldr", // leadership
	u"Wij", // wisdom
	u"Niv", // experience level
	u"Tre", // marksmanship skill
	u"Tec", // mechanical skill
	u"Exp", // explosive skill
	u"Med", // medical skill
};


STR16 pUpperLeftMapScreenStrings[] =
{
	u"Opdracht", // the mercs current assignment 
	u"Contract", // the contract info about the merc
	u"Gezond", // the health level of the current merc
	u"Moraal", // the morale of the current merc
	u"Cond.",	// the condition of the current vehicle
	u"Tank",	// the fuel level of the current vehicle
};

STR16 pTrainingStrings[] =
{
	u"Oefen", // tell merc to train self 
	u"Militie", // tell merc to train town 
	u"Trainer", // tell merc to act as trainer
	u"Student", // tell merc to be train by other 
};

STR16 pGuardMenuStrings[] =
{
	u"Schietniveau:", // the allowable rate of fire for a merc who is guarding
	u" Agressief vuren", // the merc can be aggressive in their choice of fire rates
	u" Spaar Munitie", // conserve ammo 
	u" Afzien van Vuren", // fire only when the merc needs to
	u"Andere Opties:", // other options available to merc
	u" Kan Vluchten", // merc can retreat
	u" Kan Dekking Zoeken",  // merc is allowed to seek cover
	u" Kan Team Helpen", // merc can assist teammates
	u"OK", // done with this menu
	u"Stop", // cancel this menu
};

// This string has the same comments as above, however the * denotes the option has been selected by the player

STR16 pOtherGuardMenuStrings[] =
{
	u"Schietniveau:",
	u" *Agressief vuren*",
	u" *Spaar Munitie*",
	u" *Afzien van Vuren*",
	u"Andere Opties:",
	u" *Kan Vluchten*",
	u" *Kan Dekking Zoeken*",
	u" *Kan Team Helpen*",
	u"OK",
	u"Stop",
};

STR16 pAssignMenuStrings[] =
{
	u"On duty", // merc is on active duty
	u"Doctor", // the merc is acting as a doctor
	u"Disease", // merc is a doctor doing diagnosis TODO.Translate
	u"Patient", // the merc is receiving medical attention
	u"Vehicle", // the merc is in a vehicle     
	u"Repair", // the merc is repairing items
	u"Radio Scan", // Flugente: the merc is scanning for patrols in neighbouring sectors
	u"Snitch", // TODO.Translate // anv: snitch actions
	u"Train", // the merc is training
	u"Get Item",	// get items	// TODO.Translate
	u"Facility", // the merc is using/staffing a facility	// TODO.Translate
	u"Stop", // cancel this menu
};

//lal
STR16 pMilitiaControlMenuStrings[] =
{
	u"Attack", // set militia to aggresive
	u"Hold Position", // set militia to stationary
	u"Retreat", // retreat militia
	u"Come to me", // retreat militia
	u"Get down", // retreat militia	
	u"Crouch",	// TODO.Translate
	u"Take cover",
	u"All: Attack", 
	u"All: Hold Position",
	u"All: Retreat",
	u"All: Come to me",
	u"All: Spread out",
	u"All: Get down",
	u"All: Crouch",	// TODO.Translate
	u"All: Take cover",
	//L"All: Find items",
	u"Cancel", // cancel this menu
};

//Flugente
STR16 pTraitSkillsMenuStrings[] =	// TODO.Translate
{
	// radio operator
	u"Artillery Strike",
	u"Jam communications",
	u"Scan frequencies",
	u"Eavesdrop",
	u"Call reinforcements",
	u"Switch off radio set",

	// various
	u"Spotter",		// TODO.Translate
};

//Flugente: short description of the above skills for the skill selection menu
STR16 pTraitSkillsMenuDescStrings[] =
{
	// radio operator
	u"Order an artillery strike from sector...",
	u"Fill all radio frequencies with white noise, making communications impossible.",
	u"Scan for jamming signals.",
	u"Use your radio equipment to continously listen for enemy movement.",
	u"Call in reinforcements from neighbouring sectors.",
	u"Turn off radio set to save batteries.",

	// various
	u"Observe an area, granting allied snipers a bonus to cth on anything you see.",	// TODO.Translate
};

STR16 pTraitSkillsDenialStrings[] =
{
	u"Requires:\n",
	u" - %d AP\n",
	u" - %s\n",
	u" - %s or higher\n",
	u" - %s or higher or\n",
	u" - %d minutes to be ready\n",
	u" - mortar positions in neighbouring sectors\n",
	u" - %s |o|r %s |a|n|d %s or %s or higher\n"
	u" - possession by a demon",
};

STR16 pSkillMenuStrings[] =	// TODO.Translate
{
	u"Militia",
	u"Other Squads",
	u"Cancel",
	u"%d Militia",

	u"All Militia",
};

// TODO.Translate
STR16 pSnitchMenuStrings[] =
{
	// snitch
	u"Team Informant",
	u"Town Assignment",	
	u"Cancel",
};

STR16 pSnitchMenuDescStrings[] =
{
	// snitch
	u"Discuss snitch's behaviour towards his teammates.",
	u"Take an assignment in this sector.",
	u"Cancel",
};

STR16 pSnitchToggleMenuStrings[] =
{
	// toggle snitching
	u"Report complaints",
	u"Don't report",
	u"Prevent misbehaviour",
	u"Ignore misbehaviour",
	u"Cancel",
};

STR16 pSnitchToggleMenuDescStrings[] =
{
	u"Report any complaints you hear from other mercs to your commander.",
	u"Don't report anything.",
	u"Try to stop other mercs from getting wasted and scrounging.",
	u"Don't care what other mercs do.",
	u"Cancel",
};

STR16 pSnitchSectorMenuStrings[] =
{
	// sector assignments
	u"Spread propaganda",
	u"Gather rumours",
	u"Cancel",
};

STR16 pSnitchSectorMenuDescStrings[] =
{
	u"Glorify mercs' actions to increase town loyalty and suppress any bad news. ",
	u"Keep an ear to the ground on any rumours about enemy forces activity.",
	u"",
};

STR16 pPrisonerMenuStrings[] =	// TODO.Translate
{
	u"Interrogate admins",
	u"Interrogate troops",
	u"Interrogate elites",
	u"Interrogate officers",
	u"Interrogate generals",
	u"Cancel",
};

STR16 pPrisonerMenuDescStrings[] =
{
	u"Administrators are easy to process, but give only poor results",
	u"Regular troops are common an don't give you high rewards.",
	u"If elite troops defect to you, they can become veteran militia.",
	u"Interrogating enemy officers can lead you to find enemy generals.",
	u"Generals cannot join your militia, but lead to high ransoms.",
	u"Cancel",
};

STR16 pSnitchPrisonExposedStrings[] =
{
	u"%s was exposed as a snitch but managed to notice it and get out alive.",
	u"%s was exposed as a snitch but managed to defuse situation and get out alive.",
	u"%s was exposed as a snitch but managed to avoid assassination attempt.",
	u"%s was exposed as a snitch but guards managed to prevent any violence outbursts.",

	u"%s was exposed as a snitch and almost drowned by other inmates before guards saved him.",
	u"%s was exposed as a snitch and almost beaten to death before guards saved him.",
	u"%s was exposed as a snitch and almost stabbed to death before guards saved him.",
	u"%s was exposed as a snitch and strangled to death before guards saved him.",

	u"%s was exposed as a snitch and drowned in toilet by other inmates.",
	u"%s was exposed as a snitch and beaten to death by other inmates.",
	u"%s was exposed as a snitch and shanked to death by other inmates.",
	u"%s was exposed as a snitch and strangled to death by other inmates.",
};

STR16 pSnitchGatheringRumoursResultStrings[] =
{
	u"%s heard rumours about enemy activity in %d sectors.",

};
// /TODO.Translate

STR16 pRemoveMercStrings[] =
{
	u"Verw.Huurl.", // remove dead merc from current team
	u"Stop",
};

STR16 pAttributeMenuStrings[] =
{
	u"Gezondheid",
	u"Lenigheid",
	u"Behendigheid",
	u"Kracht",
	u"Leiderschap",
	u"Scherpschutterskunst",
	u"Mechanisch",
	u"Explosief",
	u"Medisch",
	u"Annuleren",
};

STR16 pTrainingMenuStrings[] =
{
 u"Oefenen", // train yourself 
 u"Militie", // train the town 
 u"Mobile Militia",		// TODO.Translate
 u"Trainer", // train your teammates 
 u"Student",  // be trained by an instructor 
 u"Stop", // cancel this menu
};


STR16 pSquadMenuStrings[] =
{
	u"Team  1",
	u"Team  2",
	u"Team  3",
	u"Team  4",
	u"Team  5",
	u"Team  6",
	u"Team  7",
	u"Team  8",
	u"Team  9",
	u"Team 10",
	u"Team 11",
	u"Team 12",
	u"Team 13",
	u"Team 14",
	u"Team 15",
	u"Team 16",
	u"Team 17",
	u"Team 18",
	u"Team 19",
	u"Team 20",
	u"Stop",
};

STR16 pPersonnelTitle[] =
{
	u"Dossiers", // the title for the personnel screen/program application
};

STR16 pPersonnelScreenStrings[] =
{
	u"Gezondheid: ", // health of merc
	u"Beweeglijkheid: ", 
	u"Handigheid: ",
	u"Kracht: ",
	u"Leiderschap; ",
	u"Wijsheid: ",
	u"Erv. Niv.: ", // experience level
	u"Trefzekerheid: ",
	u"Techniek: ",
	u"Explosieven: ",
	u"Medisch: ",
	u"Med. Kosten: ", // amount of medical deposit put down on the merc
	u"Rest Contract: ", // cost of current contract
	u"Doden: ", // number of kills by merc
	u"Hulp: ", // number of assists on kills by merc
	u"Dag. Kosten:", // daily cost of merc
	u"Huidige Tot. Kosten:", // total cost of merc
	u"Contract:", // cost of current contract
	u"Huidige Tot. Service:", // total service rendered by merc
	u"Salaris Tegoed:", // amount left on MERC merc to be paid
	u"Trefzekerheid:", // percentage of shots that hit target
	u"Gevechten:", // number of battles fought
	u"Keren Gewond:", // number of times merc has been wounded
	u"Vaardigheden:",
	u"Geen vaardigheden",
	u"Achievements:", // added by SANDRO
};

// SANDRO - helptexts for merc records
STR16 pPersonnelRecordsHelpTexts[] =
{
	u"Elite soldiers: %d\n",
	u"Regular soldiers: %d\n",
	u"Admin soldiers: %d\n",
	u"Hostile groups: %d\n",
	u"Creatures: %d\n",
	u"Tanks: %d\n", 
	u"Others: %d\n",

	u"Mercs: %d\n",
	u"Militia: %d\n",
	u"Others: %d\n",

	u"Shots fired: %d\n",
	u"Missiles fired: %d\n",
	u"Grenades thrown: %d\n",
	u"Knives thrown: %d\n",
	u"Blade attacks: %d\n",
	u"Hand to hand attacks: %d\n",
	u"Successful hits: %d\n",

	u"Locks picked: %d\n",
	u"Locks breached: %d\n",
	u"Traps removed: %d\n",
	u"Explosives detonated: %d\n",
	u"Items repaired: %d\n",
	u"Items combined: %d\n",
	u"Items stolen: %d\n",
	u"Militia trained: %d\n",
	u"Mercs bandaged: %d\n",
	u"Surgeries made: %d\n",
	u"Persons met: %d\n",
	u"Sectors discovered: %d\n",
	u"Ambushes prevented: %d\n",
	u"Quests handled: %d\n",

	u"Tactical battles: %d\n",
	u"Autoresolve battles: %d\n",
	u"Times retreated: %d\n",
	u"Ambushes experienced: %d\n",
	u"Hardest battle: %d Enemies\n",

	u"Shot: %d\n",
	u"Stabbed: %d\n",
	u"Punched: %d\n",
	u"Blasted: %d\n",
	u"Suffered damages in facilities: %d\n",
	u"Surgeries undergone: %d\n",
	u"Facility accidents: %d\n",

	u"Character:",
	u"Weakness:",

	u"Attitudes:",	// WANNE: For old traits display instead of "Character:"!

	u"Zombies: %d\n", // TODO.Translate

	u"Background:", // TODO.Translate
	u"Personality:", // TODO.Translate
};


//These string correspond to enums used in by the SkillTrait enums in SoldierProfileType.h
STR16 gzMercSkillText[] = 
{
	u"No Skill",
	u"Forceer slot",
	u"Man-tot-man",
	u"Elektronica",
	u"Nachtops",
	u"Werpen",
	u"Lesgeven",
	u"Zware Wapens",
	u"Auto Wapens",
	u"Sluipen",
	u"Handig",
	u"Dief",
	u"Vechtkunsten",
	u"Mesworp",
	u"Sniper",
	u"Camouflaged",					
	u"(Expert)",
};

//////////////////////////////////////////////////////////
// SANDRO - added this
STR16 gzMercSkillTextNew[] = 
{
	// Major traits
	u"No Skill",		// 0
	u"Auto Weapons",	// 1
	u"Heavy Weapons",
	u"Marksman",
	u"Hunter",
	u"Gunslinger",		// 5
	u"Hand to Hand",
	u"Deputy",
	u"Technician",
	u"Paramedic",		// 9	
	// Minor traits
	u"Ambidextrous",	// 10
	u"Melee",
	u"Throwing",
	u"Night Ops",
	u"Stealthy",
	u"Athletics",		// 15
	u"Bodybuilding",
	u"Demolitions",
	u"Teaching",
	u"Scouting",		// 19
	// covert ops is a major trait that was added later
	u"Covert Ops",		// 20
	// new minor traits
	u"Radio Operator",	// 21
	u"Snitch",	// 22	// TODO.Translate

	// second names for major skills
	u"Machinegunner",	// 23
	u"Bombardier",
	u"Sniper",
	u"Ranger",
	u"Gunfighter",		// 27
	u"Martial Arts",
	u"Squadleader",
	u"Engineer",
	u"Doctor",			// 31	
	// placeholders for minor traits
	u"Placeholder",		// 32
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",		// 37
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",		// 41
	u"Spy",				// 42
	u"Placeholder",		// for radio operator (minor trait)
	u"Placeholder",		// for snitch (minor trait)
	u"More...",
	u"various",			// for VARIOUSSKILLS	// TODO.Translate
};
//////////////////////////////////////////////////////////


// This is pop up help text for the options that are available to the merc

STR16 pTacticalPopupButtonStrings[] =
{
	u"|Staan/Lopen",
	u"Hurken/Gehurkt lopen (|C)",
	u"Staan/|Rennen",
	u"Liggen/Kruipen (|P)",
	u"Kijk (|L)",
	u"Actie",
	u"Praat",
	u"Bekijk (|C|t|r|l)",

	// Pop up door menu
	u"Handm. openen",
	u"Zoek boobytraps",
	u"Forceer",
	u"Met geweld",
	u"Verwijder boobytrap",
	u"Sluiten",
	u"Maak open",
	u"Gebruik explosief",
	u"Gebruik breekijzer",
	u"Stoppen (|E|s|c)",
	u"Stop",
};

// Door Traps. When we examine a door, it could have a particular trap on it. These are the traps.

STR16 pDoorTrapStrings[] =
{
	u"geen val",
	u"een explosie",
	u"een elektrische val",
	u"alarm",
	u"stil alarm",
};

// Contract Extension. These are used for the contract extension with AIM mercenaries.

STR16 pContractExtendStrings[] =
{
	u"dag",
	u"week",
	u"twee weken",
};

// On the map screen, there are four columns. This text is popup help text that identifies the individual columns.

STR16 pMapScreenMouseRegionHelpText[] =
{
	u"Selecteer Karakter",
	u"Contracteer huurling",
	u"Plan Route",
	u"Huurling |Contract",
	u"Verwijder Huurling",
	u"Slaap",
};

// volumes of noises 

STR16 pNoiseVolStr[] =
{
	u"VAAG",
	u"ZEKER",
	u"HARD",
	u"ERG HARD",
};

// types of noises 

STR16 pNoiseTypeStr[] = // OBSOLETE
{
	u"ONBEKEND",
	u"geluid van BEWEGING",
	u"GEKRAAK",
	u"PLONZEN",
	u"INSLAG",
	u"SCHOT",
	u"EXPLOSIE",
	u"GEGIL",
	u"INSLAG",
	u"INSLAG",
	u"BARSTEN",
	u"DREUN",
};

// Directions that are used to report noises

STR16 pDirectionStr[] = 
{
	u"het NOORDOOSTEN",
	u"het OOSTEN",
	u"het ZUIDOOSTEN",
	u"het ZUIDEN",
	u"het ZUIDWESTEN",
	u"het WESTEN",
	u"het NOORDWESTEN",
	u"het NOORDEN",
};

// These are the different terrain types. 

STR16 pLandTypeStrings[] =
{
	u"Stad",
	u"Weg",
	u"Vlaktes",
	u"Woestijn",
	u"Bossen",
	u"Woud",
	u"Moeras",
	u"Water",
	u"Heuvels",
	u"Onbegaanbaar",
	u"Rivier",	//river from north to south
	u"Rivier",	//river from east to west
	u"Buitenland",
	//NONE of the following are used for directional travel, just for the sector description.
	u"Tropisch",
	u"Landbouwgrond",
	u"Vlaktes, weg",
	u"Bossen, weg",
	u"Boerderij, weg",
	u"Tropisch, weg",
	u"Woud, weg",
	u"Kustlijn",
	u"Bergen, weg",
	u"Kust-, weg",
	u"Woestijn, weg",
	u"Moeras, weg",
	u"Bossen, SAM-stelling",
	u"Woestijn, SAM-stelling",
	u"Tropisch, SAM-stelling",
	u"Meduna, SAM-stelling",
	
	//These are descriptions for special sectors
	u"Cambria Ziekenhuis",
	u"Drassen Vliegveld",
	u"Meduna Vliegveld",
	u"SAM-stelling",
	u"Refuel site", // TODO.Translate
	u"Schuilplaats Rebellen",	//The rebel base underground in sector A10
	u"Tixa Kerker",			//The basement of the Tixa Prison (J9)
	u"Hol Beest",			//Any mine sector with creatures in it
	u"Orta Basis",			//The basement of Orta (K4)
	u"Tunnel",				//The tunnel access from the maze garden in Meduna 
										//leading to the secret shelter underneath the palace
	u"Schuilplaats",			//The shelter underneath the queen's palace
	u"",					//Unused
};

STR16 gpStrategicString[] =
{
	u"",	//Unused
	u"%s zijn ontdekt in sector %c%d en een ander team arriveert binnenkort.",	//STR_DETECTED_SINGULAR
	u"%s zijn ontdekt in sector %c%d en andere teams arriveren binnenkort.",	//STR_DETECTED_PLURAL
	u"Wil je een gezamenlijke aankomst coördineren?",					//STR_COORDINATE

	//Dialog strings for enemies.

	u"De vijand geeft je de kans om je over te geven.",			//STR_ENEMY_SURRENDER_OFFER
	u"De vijand heeft je overgebleven bewusteloze huurlingen gevangen.",	//STR_ENEMY_CAPTURED

	//The text that goes on the autoresolve buttons							

	u"Vluchten", 	//The retreat button			//STR_AR_RETREAT_BUTTON
	u"OK",		//The done button				//STR_AR_DONE_BUTTON

	//The headers are for the autoresolve type (MUST BE UPPERCASE)

	u"VERDEDIGEN",								//STR_AR_DEFEND_HEADER
	u"AANVALLEN",								//STR_AR_ATTACK_HEADER
	u"ONTDEKKEN",								//STR_AR_ENCOUNTER_HEADER
	u"Sector",		//The Sector A9 part of the header		//STR_AR_SECTOR_HEADER

	//The battle ending conditions						

	u"VICTORIE!",								//STR_AR_OVER_VICTORY
	u"NEDERLAAG!",								//STR_AR_OVER_DEFEAT
	u"OVERGEGEVEN!",							//STR_AR_OVER_SURRENDERED
	u"GEVANGEN!",								//STR_AR_OVER_CAPTURED
	u"GEVLUCHT!",								//STR_AR_OVER_RETREATED

	//These are the labels for the different types of enemies we fight in autoresolve.

	u"Militie",							//STR_AR_MILITIA_NAME,
	u"Elite",							//STR_AR_ELITE_NAME,
	u"Troep",							//STR_AR_TROOP_NAME,
	u"Admin",							//STR_AR_ADMINISTRATOR_NAME,
	u"Wezen",							//STR_AR_CREATURE_NAME,

	//Label for the length of time the battle took

	u"Tijd verstreken",							//STR_AR_TIME_ELAPSED,

	//Labels for status of merc if retreating.  (UPPERCASE)			

	u"GEVLUCHT",							//STR_AR_MERC_RETREATED,
	u"VLUCHTEN",							//STR_AR_MERC_RETREATING,
	u"VLUCHT",								//STR_AR_MERC_RETREAT,

	//PRE BATTLE INTERFACE STRINGS 
	//Goes on the three buttons in the prebattle interface.  The Auto resolve button represents
	//a system that automatically resolves the combat for the player without having to do anything.
	//These strings must be short (two lines -- 6-8 chars per line)

	u"Autom. Opl.",			//!!! 1			//STR_PB_AUTORESOLVE_BTN,
	u"Naar Sector",						//STR_PB_GOTOSECTOR_BTN,
	u"Terug- trekken",			//!!! 2		//STR_PB_RETREATMERCS_BTN,

	//The different headers(titles) for the prebattle interface.
	u"VIJAND ONTDEKT",						//STR_PB_ENEMYENCOUNTER_HEADER,
	u"INVASIE VIJAND",						//STR_PB_ENEMYINVASION_HEADER, // 30
	u"HINDERLAAG VIJAND",						//STR_PB_ENEMYAMBUSH_HEADER
	u"BINNENGAAN VIJANDIGE SECTOR",				//STR_PB_ENTERINGENEMYSECTOR_HEADER
	u"AANVAL BEEST",							//STR_PB_CREATUREATTACK_HEADER
	u"BLOODCAT VAL",							//STR_PB_BLOODCATAMBUSH_HEADER
	u"BINNENGAAN HOL BLOODCAT",			//STR_PB_ENTERINGBLOODCATLAIR_HEADER

	//Various single words for direct translation.  The Civilians represent the civilian
	//militia occupying the sector being attacked.  Limited to 9-10 chars

	u"Locatie",
	u"Vijanden",
	u"Huurlingen",
	u"Milities",
	u"Beesten",
	u"Bloodcats",
	u"Sector",
	u"Geen",		//If there are no uninvolved mercs in this fight.
	u"NVT",			//Acronym of Not Applicable
	u"d",			//One letter abbreviation of day
	u"u",			//One letter abbreviation of hour

	//TACTICAL PLACEMENT USER INTERFACE STRINGS
	//The four buttons 

	u"Weggaan",
	u"Verspreid",
	u"Groeperen",
	u"OK",

	//The help text for the four buttons.  Use \n to denote new line (just like enter).

	u"Maakt posities van huurlingen vrij en\nmaakt handmatig herinvoer mogelijk. (|C)",
	u"Ver|spreidt willekeurig je huurlingen\nelke keer als je de toets indrukt.",
	u"Hiermee is het mogelijk de huurlingen te |groeperen.",
	u"Druk op deze toets als je klaar bent met\nhet positioneren van je huurlingen. (|E|n|t|e|r)",
	u"Je moet al je huurlingen positioneren\nvoor je het gevecht kunt starten.",

	//Various strings (translate word for word)

	u"Sector",
	u"Kies posities binnenkomst",

	//Strings used for various popup message boxes.  Can be as long as desired.

	u"Ziet er hier niet goed uit. Het is onbegaanbaar. Probeer een andere locatie.",
	u"Plaats je huurlingen in de gemarkeerde sectie van de kaart.",

	//This message is for mercs arriving in sectors.  Ex:  Red has arrived in sector A9.
	//Don't uppercase first character, or add spaces on either end.

	u"is gearriveerd in sector", 

	//These entries are for button popup help text for the prebattle interface.  All popup help
	//text supports the use of \n to denote new line.  Do not use spaces before or after the \n.
	u"Lost het gevecht |Automatisch\nop zonder de kaart te laden.",
	u"Automatisch oplossen niet\nmogelijk als de speler aanvalt.",
	u"Ga sector binnen om tegen\nde vijand te strijden. (|E)",
	u"T|rek groep terug en ga naar de vorige sector.",			//singular version
	u"T|rek alle groepen terug en\nga naar hun vorige sectors.", //multiple groups with same previous sector

	//various popup messages for battle conditions.  

	//%c%d is the sector -- ex:  A9
	u"Vijanden vallen je militie aan in sector %c%d.",
	//%c%d is the sector -- ex:  A9
	u"Beesten vallen je militie aan in sector %c%d.",
	//1st %d refers to the number of civilians eaten by monsters,  %c%d is the sector -- ex:  A9
	//Note:  the minimum number of civilians eaten will be two.
	u"Beesten vallen aan en doden %d burgers in sector %s.",
	//%s is the sector location -- ex:  A9: Omerta
	u"Vijand valt je huurlingen aan in sector %s. Geen enkele huurling kan vechten!",
	//%s is the sector location -- ex:  A9: Omerta
	u"Beesten vallen je huurlingen aan in sector %s. Geen enkele huurling kan vechten!",

	// Flugente: militia movement forbidden due to limited roaming	// TODO.Translate
	u"Militia cannot move here (RESTRICT_ROAMING = TRUE).",
	u"War room isn't staffed - militia move aborted!",
};

STR16 gpGameClockString[] = 
{
	//This is the day represented in the game clock.  Must be very short, 4 characters max.
	u"Dag",
};

//When the merc finds a key, they can get a description of it which 
//tells them where and when they found it.
STR16 sKeyDescriptionStrings[2] =
{
	u"Sector gevonden:",
	u"Dag gevonden:",
};

//The headers used to describe various weapon statistics.

CHAR16		gWeaponStatsDesc[][ 19 ] =
{
	// HEADROCK: Changed this for Extended Description project
	u"Status:",
	u"Gewicht:",
	u"AP Costs",	
	u"Afst:",		// Range
	u"Sch:",		// Damage
	u"Munitie:", 		// Number of bullets left in a magazine
	u"AP:",			// abbreviation for Action Points
	u"=",
	u"=",
						//Lal: additional strings for tooltips
	u"Accuracy:",	//9
	u"Range:",		//10	
	u"Damage:", 	//11
	u"Weight:",		//12
	u"Stun Damage:",//13
	// HEADROCK: Added new strings for extended description ** REDUNDANT **
	u"Attachments:",	//14	// TODO.Translate
	u"AUTO/5:",		//15
	u"Remaining ammo:",		//16	// TODO.Translate

	// TODO.Translate
	u"Default:",	//17 //WarmSteel - So we can also display default attachments
	u"Dirt:",	// 18	//added by Flugente	// TODO.Translate
	u"Space:", // 19 //space left on Molle items // TODO.Translate

};

// HEADROCK: Several arrays of tooltip text for new Extended Description Box
STR16		gzWeaponStatsFasthelpTactical[ 33 ] =
{
	// TODO.Translate
	u"|R|a|n|g|e\n \nThe effective range of this weapon. Attacking from\nbeyond this range will lead to massive penalties.\n \nHigher is better.",
	u"|D|a|m|a|g|e\n \nThis is the damage potential of the weapon.\nIt will usually deliver this much damage\n(or close to it) to any unprotected target.\n \nHigher is better.",
	u"|A|c|c|u|r|a|c|y\n \nThis is an innate Chance-to-Hit Bonus (or\npenalty!) given by this gun due to its\nparticular good (or bad) design.\n \nHigher is better.",
	u"|A|i|m|i|n|g |L|e|v|e|l|s\n \nThis is the maximum number of aiming clicks allowed\nwhen using this gun.\n \nEach aiming-click will make an attack more\naccurate.\n \nHigher is better.",
	u"|A|i|m|i|n|g |M|o|d|i|f|i|e|r\n \nA flat modifier, which alters the effectiveness\nof each aiming click you make while using this\nweapon.\n \nHigher is better.",
	u"|M|i|n|. |R|a|n|g|e |f|o|r |A|i|m|i|n|g |B|o|n|u|s\n \nThe minimum range-to-target required before this\nweapon can make use of its Aiming Modifier.\n \nIf the target is closer than this many tiles,\naiming clicks will stay at their default\neffectiveness.\n \nLower is better.",
	u"|T|o|-|H|i|t |M|o|d|i|f|i|e|r\n \nA flat modifier to Chance-to-Hit with any\nattack made using this weapon.\n \nHigher is better.",
	u"|B|e|s|t |L|a|s|e|r |R|a|n|g|e\n \nThe range (in tiles) at which the laser installed\non this weapon will be at its full effectiveness.\n \nWhen attacking a target beyond this range, the\nlaser will provide a smaller bonus or none at all.\n \nHigher is better.",
	u"|F|l|a|s|h |S|u|p|p|r|e|s|s|i|o|n\n \nWhen this icon appears, it means that the gun\ndoes not make a flash when it fires. This helps the\nshooter remain concealed.",
	u"|L|o|u|d|n|e|s|s\n \nAttacks made with this weapon can be heard up to\nthe listed distance (in tiles).\n \nLower is better.\n(unless deliberately trying to draw in enemies...)",
	u"|R|e|l|i|a|b|i|l|i|t|y\n \nThis value indicates (in general) how quickly\nthis weapon will degrade when used in combat.\n \nHigher is better.",
	u"|R|e|p|a|i|r |E|a|s|e\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only Technicians and special\nNPCs can repair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
	u"",	//12
	u"APs to ready",
	u"APs to fire Single",
	u"APs to fire Burst",
	u"APs to fire Auto",
	u"APs to Reload",
	u"APs to Reload Manually",
	u"Burst Penalty (Lower is better)",	//19
	u"Bipod Modifier",
	u"Autofire shots per 5 AP",
	u"Autofire Penalty (Lower is better)",
	u"Burst/Auto Penalty (Lower is better)",	//23
	u"APs to Throw",
	u"APs to Launch",
	u"APs to Stab",
	u"No Single Shot!",
	u"No Burst Mode!",
	u"No Auto Mode!",
	u"APs to Bash",
    u"",
	u"|R|e|p|a|i|r |E|a|s|e\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16		gzMiscItemStatsFasthelp[ 35 ] =
{
	u"Item Size Modifier (Lower is better)", // 0
	u"Reliability Modifier",
	u"Loudness Modifier (Lower is better)",
	u"Hides Muzzle Flash",
	u"Bipod Modifier",
	u"Range Modifier", // 5
	u"To-Hit Modifier",
	u"Best Laser Range",
	u"Aiming Bonus Modifier",
	u"Burst Size Modifier",
	u"Burst Penalty Modifier (Higher is better)", // 10
	u"Auto-Fire Penalty Modifier (Higher is better)",
	u"AP Modifier",
	u"AP to Burst Modifier (Lower is better)",
	u"AP to Auto-Fire Modifier (Lower is better)",
	u"AP to Ready Modifier (Lower is better)", // 15
	u"AP to Reload Modifier (Lower is better)",
	u"Magazine Size Modifier",
	u"AP to Attack Modifier (Lower is better)",
	u"Damage Modifier",
	u"Melee Damage Modifier", // 20
	u"Woodland Camo",
	u"Urban Camo",
	u"Desert Camo",
	u"Snow Camo",
	u"Stealth Modifier", // 25
	u"Hearing Range Modifier",
	u"Vision Range Modifier",
	u"Day Vision Range Modifier",
	u"Night Vision Range Modifier",
	u"Bright Light Vision Range Modifier", //30
	u"Cave Vision Range Modifier",
	u"Tunnel Vision Percentage (Lower is better)",
	u"Minimum Range for Aiming Bonus",
	u"Hold |C|t|r|l to compare items", // item compare help text
};

// HEADROCK: End new tooltip text

// HEADROCK HAM 4: New condition-based text similar to JA1.
STR16 gConditionDesc[] =
{
	u"In ",
	u"PERFECT",
	u"EXCELLENT",
	u"GOOD",
	u"FAIR",
	u"POOR",
	u"BAD",
	u"TERRIBLE",
	u" condition."
};

//The headers used for the merc's money.

CHAR16 gMoneyStatsDesc[][ 14 ] =
{
	u"Bedrag",
	u"Restbedrag:", //this is the overall balance
	u"Bedrag",
	u"Splitsen:", // the amount he wants to separate from the overall balance to get two piles of money

	u"Huidig",
	u"Saldo:",
	u"Bedrag",
	u"naar Opnemen:",
};

//The health of various creatures, enemies, characters in the game. The numbers following each are for comment
//only, but represent the precentage of points remaining. 

CHAR16 zHealthStr[][13] =
{
	u"STERVEND",	//	>= 0
	u"KRITIEK", 	//	>= 15
	u"SLECHT",		//	>= 30
	u"GEWOND",    	//	>= 45
	u"GEZOND",    	//	>= 60
	u"STERK",     	// 	>= 75
	u"EXCELLENT",	// 	>= 90
	u"CAPTURED",	// added by Flugente TODO.Translate
};

STR16 gzHiddenHitCountStr[1] =
{
	u"?",	
};

STR16	gzMoneyAmounts[6] = 
{ 
	u"$1000",
	u"$100",
	u"$10",
	u"OK",
	u"Splitsen",
	u"Opnemen",
};

// short words meaning "Advantages" for "Pros" and "Disadvantages" for "Cons." 
CHAR16		gzProsLabel[10] = 
{
	u"Voor:",
};

CHAR16		gzConsLabel[10] = 
{
	u"Tegen:",
};

//Conversation options a player has when encountering an NPC
CHAR16 zTalkMenuStrings[6][ SMALL_STRING_LENGTH ] =
{
	u"Wat?", 		//meaning "Repeat yourself" 
	u"Aardig",		//approach in a friendly
	u"Direct",		//approach directly - let's get down to business
	u"Dreigen",		//approach threateningly - talk now, or I'll blow your face off
	u"Geef",		
	u"Rekruut",		//recruit
};

//Some NPCs buy, sell or repair items. These different options are available for those NPCs as well.
CHAR16 zDealerStrings[4][ SMALL_STRING_LENGTH ]=
{
	u"Koop/Verkoop",	//Buy/Sell
	u"Koop",		//Buy
	u"Verkoop",		//Sell
	u"Repareer",		//Repair
};

CHAR16 zDialogActions[1][ SMALL_STRING_LENGTH ] = 
{
	u"OK",
};


//These are vehicles in the game.

STR16 pVehicleStrings[] =
{
 u"Eldorado",
 u"Hummer",			// a hummer jeep/truck -- military vehicle
 u"Koeltruck",		// Icecream Truck
 u"Jeep",
 u"Tank",
 u"Helikopter",
};

STR16 pShortVehicleStrings[] =
{
	u"Eldor.",
	u"Hummer",			// the HMVV
	u"Truck",
	u"Jeep",
	u"Tank",
	u"Heli", 				// the helicopter
};

STR16	zVehicleName[] =
{
	u"Eldorado",
	u"Hummer",		//a military jeep. This is a brand name.
	u"Truck",			// Ice cream truck
	u"Jeep",
	u"Tank",
	u"Heli", 		//an abbreviation for Helicopter
};

STR16 pVehicleSeatsStrings[] =
{
	 u"You cannot shoot from this seat.",	// TODO.Translate
	 u"You cannot swap those two seats in combat without exiting vehicle first.",	// TODO.Translate
};

//These are messages Used in the Tactical Screen

CHAR16 TacticalStr[][ MED_STRING_LENGTH ] =
{
	u"Luchtaanval",
	u"Automatisch EHBO toepassen?",
	
	// CAMFIELD NUKE THIS and add quote #66.
	
	u"%s ziet dat er items missen van de lading.",
	
	// The %s is a string from pDoorTrapStrings
	
	u"Het slot heeft %s.",
	u"Er is geen slot.",
	u"Gelukt!",
	u"Mislukt.",
	u"Gelukt!",
	u"Mislukt.",
	u"Geen boobytrap op het slot.",
	u"Gelukt!",
	// The %s is a merc name
	u"%s heeft niet de juiste sleutel.",
	u"Val weggehaald van slot.",
	u"Slot heeft geen boobytrap.",
	u"Op slot.",
	u"DEUR",
	u"VAL",
	u"OP SLOT",
	u"OPEN",
	u"KAPOT",
	u"Hier zit een schakelaar. Activeren?",
	u"Boobytrap ontmantelen?",
	u"Vorige...",
	u"Volgende...",
	u"Meer...",

	// In the next 2 strings, %s is an item name

	u"%s is op de grond geplaatst.",
	u"%s is gegeven aan %s.",

	// In the next 2 strings, %s is a name

	u"%s is helemaal betaald.",
	u"%s heeft tegoed nog %d.",
	u"Kies detonatie frequentie:",  	//in this case, frequency refers to a radio signal
	u"Aantal beurten tot ontploffing:",	//how much time, in turns, until the bomb blows
	u"Stel frequentie in van ontsteking:", 	//in this case, frequency refers to a radio signal
	u"Boobytrap ontmantelen?",
	u"Blauwe vlag weghalen?",
	u"Blauwe vlag hier neerzetten?",
	u"Laatste beurt",

	// In the next string, %s is a name. Stance refers to way they are standing.

	u"Zeker weten dat je %s wil aanvallen?",
	u"Ah, voertuigen kunnen plaats niet veranderen.",
	u"De robot kan niet van plaats veranderen.",

	// In the next 3 strings, %s is a name

	u"%s kan niet naar die plaats gaan.",
	u"%s kan hier geen EHBO krijgen.",
	u"%s heeft geen EHBO nodig.",
	u"Kan daar niet heen.",
	u"Je team is vol. Geen ruimte voor rekruut.",	//there's no room for a recruit on the player's team

	// In the next string, %s is a name

	u"%s is gerekruteerd.",

	// Here %s is a name and %d is a number

	u"%s ontvangt $%d.",

	// In the next string, %s is a name

	u"%s begeleiden?",

	// In the next string, the first %s is a name and the second %s is an amount of money (including $ sign)

	u"%s inhuren voor %s per dag?",

	// This line is used repeatedly to ask player if they wish to participate in a boxing match. 

	u"Wil je vechten?",

	// In the next string, the first %s is an item name and the 
	// second %s is an amount of money (including $ sign)

	u"%s kopen voor %s?",

	// In the next string, %s is a name

	u"%s wordt begeleid door team %d.",

	// These messages are displayed during play to alert the player to a particular situation

	u"GEBLOKKEERD",					//weapon is jammed.
	u"Robot heeft %s kal. munitie nodig.",		//Robot is out of ammo
	u"Hier gooien? Kan niet.",		//Merc can't throw to the destination he selected

	// These are different buttons that the player can turn on and off.

	u"Sluipmodus (|Z)",			// L"Stealth Mode (|Z)",
	u"Landkaart (|M)",			// L"|Map Screen",
	u"OK (Ein|de)",				// L"|Done (End Turn)",
	u"Praat",					// L"Talk",
	u"Stil",					// L"Mute",
	u"Omhoog (|P|g|U|p)",			// L"Stance Up (|P|g|U|p)",
	u"Cursor Niveau (|T|a|b)",		// L"Cursor Level (|T|a|b)",
	u"Klim / Spring",				// L"Climb / Jump",
	u"Omlaag (|P|g|D|n)",			// L"Stance Down (|P|g|D|n)",
	u"Bekijk (|C|t|r|l)",			// L"Examine (|C|t|r|l)",
	u"Vorige huurling",			// L"Previous Merc",
	u"Volgende huurling (|S|p|a|c|e)",		// L"Next Merc (|S|p|a|c|e)",
	u"|Opties",					// L"|Options",
	u"Salvo's (|B)",				// L"|Burst Mode",
	u"Kijk/draai (|L)",			// L"|Look/Turn",
	u"Gezond: %d/%d\nKracht: %d/%d\nMoraal: %s",		// L"Health: %d/%d\nEnergy: %d/%d\nMorale: %s",
	u"Hé?",					//this means "what?" 
	u"Door",					//an abbrieviation for "Continued" 
	u"%s is praat weer.",			// L"Mute off for %s.",
	u"%s is stil.",				// L"Mute on for %s.",
	u"Gezond: %d/%d\nBrandst: %d/%d",	// L"Health: %d/%d\nFuel: %d/%d",
	u"Stap uit voertuig",			// L"Exit Vehicle" ,
	u"Wissel Team ( |S|h|i|f|t |S|p|a|c|e )",			// L"Change Squad ( |S|h|i|f|t |S|p|a|c|e )",
	u"Rijden",					// L"Drive",
	u"Nvt",						//this is an acronym for "Not Applicable." 
	u"Actie ( Man-tot-man )",		// L"Use ( Hand To Hand )",
	u"Actie ( Firearm )",			// L"Use ( Firearm )",
	u"Actie ( Mes )",				// L"Use ( Blade )",
	u"Actie ( Explosieven )",		// L"Use ( Explosive )",
	u"Actie ( EHBO )",			// L"Use ( Medkit )",
	u"(Vang)",					// L"(Catch)",
	u"(Herlaad)",				// L"(Reload)",
	u"(Geef)",					// L"(Give)",
	u"%s is afgezet.",			// L"%s has been set off.",
	u"%s is gearriveerd.",			// L"%s has arrived.",
	u"%s heeft geen Actie Punten.",	// L"%s ran out of Action Points.",
	u"%s is niet beschikbaar.",		// L"%s isn't available.",
	u"%s zit onder het verband.",		// L"%s is all bandaged.",
	u"Verband van %s is op.",		// L"%s is out of bandages.",
	u"Vijand in de sector!",		// L"Enemy in sector!",
	u"Geen vijanden in zicht.",		// L"No enemies in sight.",
	u"Niet genoeg Actie Punten.",		// L"Not enough Action Points.",
	u"Niemand gebruikt afstandb.",	// L"Nobody's using the remote.",
	u"Magazijn leeg door salvovuur!",	// L"Burst fire emptied the clip!",
	u"SOLDAAT",					// L"SOLDIER",
	u"CREPITUS",				// L"CREPITUS",
	u"MILITIE",					// L"MILITIA",
	u"BURGER",					// L"CIVILIAN",
	u"ZOMBIE",		// TODO.Translate
	u"PRISONER",// TODO.Translate
	u"Verlaten Sector",			// L"Exiting Sector",
	u"OK",
	u"Stoppen",					// L"Cancel",
	u"Huurling gesel.",			// L"Selected Merc",
	u"Alle huurl. in team",			// L"All Mercs in Squad",
	u"Naar Sector",				// L"Go to Sector",
	u"Naar Landk.",				// L"Go to Map",
	u"Vanaf deze kant kun je de sector niet verlaten.",	// L"You can't leave the sector from this side.",
	u"You can't leave in turn based mode.",		// TODO.Translate
	u"%s is te ver weg.",			// L"%s is too far away.",
	u"Verwijder Boomtoppen",		// L"Removing Treetops",
	u"Tonen Boomtoppen",			// L"Showing Treetops",
	u"KRAAI",				//Crow, as in the large black bird
	u"NEK",
	u"HOOFD",
	u"TORSO",
	u"BENEN",
	u"De Koningin vertellen wat ze wil weten?",		// L"Tell the Queen what she wants to know?",
	u"Vingerafdruk-ID nodig",					// L"Fingerprint ID aquired",
	u"Vingerafdruk-ID ongeldig. Wapen funct. niet",		// L"Invalid fingerprint ID. Weapon non-functional",
	u"Doelwit nodig",					// L"Target aquired",
	u"Pad geblokkeerd",				// L"Path Blocked",
	u"Geld Storten/Opnemen",		//Help text over the $ button on the Single Merc Panel ("Deposit/Withdraw Money")
	u"Niemand heeft EHBO nodig.",			// L"No one needs first aid.",
	u"Vast.",						// Short form of JAMMED, for small inv slots
	u"Kan daar niet heen.",				// used ( now ) for when we click on a cliff
	u"Pad is geblokkeerd. Wil je met deze persoon van plaats wisselen?",
	u"Persoon weigert weg te gaan.",
	// In the following message, '%s' would be replaced with a quantity of money (e.g. $200)
	u"Ben je het eens met %s?",					// L"Do you agree to pay %s?",
	u"Wil je kostenloze medische hulp?",			// L"Accept free medical treatment?",
	u"Wil je trouwen met %s?",					// L"Agree to marry %s?", Daryl
	u"Slot Ring Paneel",						// L"Key Ring Panel",
	u"Dat kan niet met een EPC.",					// L"You cannot do that with an EPC.",
	u"%s sparen?",							// L"Spare Krott?", Krott
	u"Buiten wapenbereik",						// L"Out of weapon range",
	u"Mijnwerker",							// L"Miner",
	u"Voertuig kan alleen tussen sectors reizen",		// L"Vehicle can only travel between sectors",
	u"Nu geen Auto-EHBO mogelijk",				// L"Can't autobandage right now",
	u"Pad Geblokkeerd voor %s",					// L"Path Blocked for %s",
	u"Je huurlingen, gevangen door %s's leger, zitten hier opgesloten!", //Deidranna
	u"Slot geraakt",							// L"Lock hit",
	u"Slot vernielt",							// L"Lock destroyed",
	u"Iemand anders probeert deze deur te gebruiken.",		// L"Somebody else is trying to use this door.",
	u"Gezondheid: %d/%d\nBrandstof: %d/%d",				//L"Health: %d/%d\nFuel: %d/%d",
	u"%s kan %s niet zien.",					// Cannot see person trying to talk to
	u"Attachment removed",
	u"Kan niet een ander voertuig bereiken aangezien u reeds 2 hebt",

	// added by Flugente for defusing/setting up trap networks	// TODO.Translate
	u"Choose detonation frequency (1 - 4) or defuse frequency (A - D):",
	u"Set defusing frequency:",
	u"Set detonation frequency (1 - 4) and defusing frequency (A - D):",
	u"Set detonation time in turns (1 - 4) and defusing frequency (A - D):",
	u"Select tripwire hierarchy (1 - 4) and network (A - D):",

	// added by Flugente to display health and poisoning		// TODO.Translate
	u"Health: %d/%d\nPoison: %d/%d\nEnergy: %d/%d\nMorale: %s",

	// added by Flugente to display food status
	u"Health: %d/%d\nEnergy: %d/%d\nMorale: %s\nWater: %d%s\nFood: %d%s",
	u"Health: %d/%d\nPoison: %d/%d\nEnergy: %d/%d\nMorale: %s\nWater: %d%s\nFood: %d%s",

	// added by Flugente: selection of a function to call in tactical
	u"What do you want to do?",
	u"Fill canteens",
	u"Clean guns (Merc)",
	u"Clean guns (Team)",
	u"Take off clothes",
	u"Lose disguise",
	u"Militia inspection",
	u"Militia restock",
	u"Test disguise",
	u"unused",

	// added by Flugente: decide what to do with the corpses
	u"What do you want to do with the body?",
	u"Decapitate",
	u"Gut",
	u"Take Clothes",
	u"Take Body",

	// Flugente: weapon cleaning
	u"%s cleaned %s",

	// added by Flugente: decide what to do with prisoners
	u"You have no prison for these prisoners, you have to let them go",
	u"Where do you want to send the prisoners?",
	u"Let them go",
	u"What do you want to do?",
	u"Demand surrender",
	u"Offer surrender",
	u"Talk",

	// TODO.Translate
    // added by sevenfm: disarm messagebox options, messages when arming wrong bomb
    u"Disarm trap",
    u"Inspect trap",
    u"Remove blue flag",
    u"Blow up!",
    u"Activate tripwire",
    u"Deactivate tripwire",
    u"Reveal tripwire",
    u"No detonator or remote detonator found!",
    u"This bomb is already armed!",
    u"Safe",
    u"Mostly safe",
    u"Risky",
    u"Dangerous",
    u"High danger!",

	u"Mask",	// TODO.Translate
    u"NVG",
    u"Item",
        
    u"This feature works only with New Inventory System",
    u"No item in your main hand",
    u"Nowhere to place item from main hand",
    u"No defined item for this quick slot",
    u"No free hand for new item",
    u"Item not found",
    u"Cannot take item to main hand",
};

//Varying helptext explains (for the "Go to Sector/Map" checkbox) what will happen given different circumstances in the "exiting sector" interface.
STR16 pExitingSectorHelpText[] =
{
	//Helptext for the "Go to Sector" checkbox button, that explains what will happen when the box is checked.
	u"Als aangekruist, dan wordt de aanliggende sector meteen geladen.",
	u"Als aangekruist, dan worden de huurlingen automatisch op de\nkaart geplaatst rekening houdend met reistijden.",

	//If you attempt to leave a sector when you have multiple squads in a hostile sector.
	u"Deze sector is door de vijand bezet en huurlingen kun je niet achterlaten.\nJe moet deze situatie oplossen voor het laden van andere sectors.",

	//Because you only have one squad in the sector, and the "move all" option is checked, the "go to sector" option is locked to on. 
	//The helptext explains why it is locked.
	u"Als de overgebleven huurlingen uit deze sector trekken,\nwordt de aanliggende sector onmiddellijk geladen.",
	u"Als de overgebleven huurlingen uit deze sector trekken,\nwordt je automatisch in het landkaartscherm geplaatst,\nrekening houdend met de reistijd van je huurlingen.",

	//If an EPC is the selected merc, it won't allow the merc to leave alone as the merc is being escorted.  The "single" button is disabled.
	u"%s moet geëscorteerd worden door jouw huurlingen\nen kan de sector niet alleen verlaten.",

	//If only one conscious merc is left and is selected, and there are EPCs in the squad, the merc will be prohibited from leaving alone.
	//There are several strings depending on the gender of the merc and how many EPCs are in the squad.
	//DO NOT USE THE NEWLINE HERE AS IT IS USED FOR BOTH HELPTEXT AND SCREEN MESSAGES!
	u"%s kan de sector niet alleen verlaten omdat hij %s escorteert.",	//male singular
	u"%s kan de sector niet alleen verlaten omdat zij %s escorteert.",	//female singular
	u"%s kan de sector niet alleen verlaten omdat hij meerdere karakters escorteert.",	//male plural
	u"%s kan de sector niet alleen verlaten omdat zij meerdere karakters escorteert.",	//female plural

	//If one or more of your mercs in the selected squad aren't in range of the traversal area, then the  "move all" option is disabled,
	//and this helptext explains why.
	u"Al je huurlingen moeten in de buurt zijn om het team te laten reizen.",

	u"", //UNUSED

	//Standard helptext for single movement.  Explains what will happen (splitting the squad)
	u"Als aangekruist, dan zal %s alleen verder reizen\nen automatisch bij een uniek team gevoegd worden.",

	//Standard helptext for all movement.  Explains what will happen (moving the squad)
	u"Als aangekruist, dan zal je geselecteerde\nteam verder reizen, de sector verlatend.",

	//This strings is used BEFORE the "exiting sector" interface is created.  If you have an EPC selected and you attempt to tactically
	//traverse the EPC while the escorting mercs aren't near enough (or dead, dying, or unconscious), this message will appear and the
	//"exiting sector" interface will not appear.  This is just like the situation where
	//This string is special, as it is not used as helptext.  Do not use the special newline character (\n) for this string.
	u"%s wordt geëscorteerd door jouw huurlingen en kan de sector niet alleen verlaten. Je huurlingen moeten eerst in de buurt zijn.",
};



STR16 pRepairStrings[] = 
{
	u"Items", 		// tell merc to repair items in inventory
	u"SAM-Stelling", 		// tell merc to repair SAM site - SAM is an acronym for Surface to Air Missile
	u"Stop", 		// cancel this menu
	u"Robot", 		// repair the robot
};


// NOTE: combine prestatbuildstring with statgain to get a line like the example below.
// "John has gained 3 points of marksmanship skill." 

STR16 sPreStatBuildString[] =
{
	u"verliest", 	// the merc has lost a statistic
	u"krijgt", 		// the merc has gained a statistic
	u"punt voor",	// singular
	u"punten voor",	// plural
	u"niveau voor",	// singular
	u"niveaus voor",	// plural
};

STR16 sStatGainStrings[] =
{
	u"gezondheid.",
	u"beweeglijkheid.",
	u"handigheid.",
	u"wijsheid.",
	u"medisch kunnen.",
	u"explosieven.",
	u"technisch kunnen.",
	u"trefzekerheid.",
	u"ervaring.",
	u"kracht.",
	u"leiderschap.",
};


STR16 pHelicopterEtaStrings[] =
{
	u"Totale Afstand: ", 			// total distance for helicopter to travel
	u" Veilig: ", 			// distance to travel to destination
	u" Onveilig:", 			// distance to return from destination to airport
	u"Totale Kosten: ", 		// total cost of trip by helicopter
	u"Aank: ", 				// ETA is an acronym for "estimated time of arrival" 
	u"Helikopter heeft weinig brandstof en moet landen in vijandelijk gebied!",	// warning that the sector the helicopter is going to use for refueling is under enemy control -> 
	u"Passagiers: ",
	u"Selecteer Skyrider of Aanvoer Drop-plaats?",			// L"Select Skyrider or the Arrivals Drop-off?",
	u"Skyrider",
	u"Aanvoer",						// L"Arrivals",
	u"Helicopter is seriously damaged and must land in hostile territory!",	// warning that the sector the helicopter is going to use for refueling is under enemy control ->	// TODO.Translate
	u"Helicopter will now return straight to base, do you want to drop down passengers before?",	// TODO.Translate
	u"Remaining Fuel:",	// TODO.Translate
	u"Dist. To Refuel Site:",	// TODO.Translate
};

STR16 pHelicopterRepairRefuelStrings[]=
{
	// anv: Waldo The Mechanic - prompt and notifications
	u"Do you want %s to start repairs? It will cost $%d, and helicopter will be unavailable for around %d hour(s).",
	u"Helicopter is currently disassembled. Wait until repairs are finished.",
	u"Repairs completed. Helicopter is available again.",
	u"Helicopter is fully refueled.",
};

STR16 sMapLevelString[] =
{
	u"Subniv.:", 			// what level below the ground is the player viewing in mapscreen ("Sublevel:")
};

STR16 gsLoyalString[] =
{
	u"Loyaal", 			// the loyalty rating of a town ie : Loyal 53%
};


// error message for when player is trying to give a merc a travel order while he's underground.

STR16 gsUndergroundString[] =
{
	u"kan geen reisorders ondergronds ontvangen.",				// L"can't get travel orders underground.",
};

STR16 gsTimeStrings[] =
{
	u"u",				// hours abbreviation
	u"m",				// minutes abbreviation
	u"s",				// seconds abbreviation
	u"d",				// days abbreviation
};

// text for the various facilities in the sector

STR16 sFacilitiesStrings[] =
{
	u"Geen",
	u"Ziekenhuis",
	u"Factory",	// TODO.Translate
	u"Gevangenis",
	u"Krijgsmacht",
	u"Vliegveld",
	u"Schietterrein",		// a field for soldiers to practise their shooting skills
};

// text for inventory pop up button

STR16 pMapPopUpInventoryText[] =
{
	u"Inventaris",
	u"OK",
};

// town strings

STR16 pwTownInfoStrings[] =
{
	u"Grootte",					// 0 // size of the town in sectors
	u"", 						// blank line, required
	u"Gezag", 					// how much of town is controlled
	u"Geen", 					// none of this town
	u"Verboden Mijn", 				// mine associated with this town
	u"Loyaliteit",					// 5 // the loyalty level of this town
	u"Getraind", 					// the forces in the town trained by the player
	u"",
	u"Voorzieningen", 				// main facilities in this town
	u"Niveau", 					// the training level of civilians in this town
	u"Training Burgers",				// 10 // state of civilian training in town
	u"Militie", 					// the state of the trained civilians in the town
	u"Mobile Training",			// HEADROCK HAM 3.6: The stat of Mobile militia training in town	// TODO.Translate
	u"Prisoners",				// Flugente: display number of prisoners	// TODO.Translate
};

// Mine strings

STR16 pwMineStrings[] =
{
	u"Mijn",					// 0
	u"Zilver",
	u"Goud",
	u"Dagelijkse prod.",
	u"Mogelijke prod.",
	u"Verlaten",				// 5
	u"Gesloten",
	u"Raakt Op",
	u"Produceert",
	u"Status",
	u"Prod. Tempo",
	u"Resource",				// 10	L"Ertstype",	// TODO.Translate
	u"Gezag Dorp",
	u"Loyaliteit Dorp",
};

// blank sector strings

STR16 pwMiscSectorStrings[] =
{
	u"Vijandelijke troepen",
	u"Sector",
	u"# Items",
	u"Onbekend",
	u"Gecontrolleerd",
	u"Ja",
	u"Nee",
};

// error strings for inventory

STR16 pMapInventoryErrorString[] =
{
	u"%s is niet dichtbij genoeg.",		//Merc is in sector with item but not close enough
	u"Kan huurling niet selecteren.",		//MARK CARTER
	u"%s is niet in de sector om dat item te pakken.",
	u"Tijdens gevechten moet je items handmatig oppakken.",
	u"Tijdens gevechten moet je items handmatig neerleggen.",
	u"%s is niet in de sector om dat item neer te leggen.",
	u"Tijdens gevecht, kunt u met een munitiekrat herladen niet.",
};

STR16 pMapInventoryStrings[] =
{
	u"Locatie", 		// sector these items are in
	u"Aantal Items", 		// total number of items in sector
};


// help text for the user

STR16 pMapScreenFastHelpTextList[] =
{
	u"Om de taken van een huurling te veranderen, zoals team, dokter of repareren, klik dan in de 'Toewijzen'-kolom",
	u"Om een huurling een ander doel te geven, klik dan in de 'Doel'-kolom",
	u"Op het moment dat een huurling een reis-order gekregen heeft, kan deze met de tijd-versneller in beweging worden gezet.",
	u"Links-klikken selecteert de sector. Nogmaals links-klikken geeft de huurling een reisorder. Rechts-klikken geeft sector-informatie.",
	u"Druk op een willekeurig moment op 'h'om deze helptekst te krijgen.",
	u"Test Tekst",
	u"Test Tekst",
	u"Test Tekst",
	u"Test Tekst",
	u"Totdat je arriveert in Arulco is er niet veel te doen bij dit scherm. Als je klaar bent met het samenstellen van je team, klik dan op de Tijd-Versnel-knop rechtsonder. Zo verstrijkt de tijd totdat je team in Arulco aankomt.",
};

// movement menu text

STR16 pMovementMenuStrings[] =
{
	u"Huurlingen in Sector", 	// title for movement box 
	u"Teken Reisroute", 		// done with movement menu, start plotting movement
	u"Stop", 		// cancel this menu
	u"Anders",		// title for group of mercs not on squads nor in vehicles
};


STR16 pUpdateMercStrings[] =
{
	u"Oeps:", 			// an error has occured
	u"Contract Huurling verlopen:", 	// this pop up came up due to a merc contract ending
	u"Huurling Taak Volbracht:", // this pop up....due to more than one merc finishing assignments
	u"Huurling weer aan het Werk:", // this pop up ....due to more than one merc waking up and returing to work
	u"Huurling zegt Zzzzzzz:", // this pop up ....due to more than one merc being tired and going to sleep
	u"Contract Loopt Bijna Af:", 	// this pop up came up due to a merc contract ending
};

// map screen map border buttons help text

STR16 pMapScreenBorderButtonHelpText[] =
{
	u"Toon Dorpen (|W)",
	u"Toon |Mijnen",
	u"Toon |Teams & Vijanden",
	u"Toon Luchtruim (|A)",
	u"Toon |Items",
	u"Toon Milities & Vijanden (|Z)",
	u"Show Mobile Militia |Restrictions", // HEADROCK HAM 4: Mobile Restrictions Button // TODO.Translate
	u"Show Disease Data", // TODO.Translate
};

STR16 pMapScreenInvenButtonHelpText[] =
{
	u"Next (|.)",		// next page // TODO.Translate
	u"Previous (|,)",		// previous page // TODO.Translate
	u"Exit Sector Inventory (|E|s|c)",	// exit sector inventory // TODO.Translate

	// TODO.Translate
	u"Zoom Inventory", // HEAROCK HAM 5: Inventory Zoom Button
	u"Stack and merge items", // HEADROCK HAM 5: Stack and Merge
	u"|L|e|f|t |C|l|i|c|k: Sort ammo into crates\n|R|i|g|h|t |C|l|i|c|k: Sort ammo into boxes", // HEADROCK HAM 5: Sort ammo
	// 6 - 10
	u"Remove all item attachments", // HEADROCK HAM 5: Separate Attachments
	u"Eject ammo from all weapons", //HEADROCK HAM 5: Eject Ammo
	u"|L|e|f|t |C|l|i|c|k: Show all items\n|R|i|g|h|t |C|l|i|c|k: Hide all items", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: Toggle Guns\n|R|i|g|h|t |C|l|i|c|k|: Show only Guns", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: Toggle Ammunition\n|R|i|g|h|t |C|l|i|c|k: Show only Ammunition", // HEADROCK HAM 5: Filter Button
	// 11 - 15
	u"|L|e|f|t |C|l|i|c|k: Toggle Explosives\n|R|i|g|h|t |C|l|i|c|k: Show only Explosives", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: Toggle Melee Weapons\n|R|i|g|h|t |C|l|i|c|k: Show only Melee Weapons", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: Toggle Armor\n|R|i|g|h|t |C|l|i|c|k: Show only Armor", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: Toggle LBEs\n|R|i|g|h|t |C|l|i|c|k: Show only LBEs", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: Toggle Kits\n|R|i|g|h|t |C|l|i|c|k: Show only Kits", // HEADROCK HAM 5: Filter Button
	// 16 - 20
	u"|L|e|f|t |C|l|i|c|k: Toggle Misc. Items\n|R|i|g|h|t |C|l|i|c|k: Show only Misc. Items", // HEADROCK HAM 5: Filter Button
	u"Toggle Get Item Display", // Flugente: move item display	// TODO.Translate
};

STR16 pMapScreenBottomFastHelp[] =
{
	u"|Laptop",
	u"Tactisch (|E|s|c)",
	u"|Opties",
	u"TijdVersneller (|+)", 	// time compress more
	u"TijdVersneller (|-)", 	// time compress less
	u"Vorig Bericht (|U|p)\nVorige Pagina (|P|g|U|p)", 	// previous message in scrollable list
	u"Volgend Bericht (|D|o|w|n)\nVolgende pagina (|P|g|D|n)", 	// next message in the scrollable list
	u"Start/Stop Tijd (|S|p|a|c|e)",	// start/stop time compression
};

STR16 pMapScreenBottomText[] =
{
	u"Huidig Saldo", 		// current balance in player bank account
};

STR16 pMercDeadString[] =
{
	u"%s is dood.",
};


STR16 pDayStrings[] =
{
	u"Dag",
};

// the list of email sender names

CHAR16 pSenderNameList[500][128] =
{
	u"",
};
/*
{
	L"Enrico",
	L"Psych Pro Inc",
	L"Help Desk",
	L"Psych Pro Inc",
	L"Speck",
	L"R.I.S.",		//5
	L"Barry",
	L"Blood",
	L"Lynx",
	L"Grizzly",
	L"Vicki",		//10
	L"Trevor",
	L"Grunty",
	L"Ivan",
	L"Steroid",
	L"Igor",		//15
	L"Shadow",
	L"Red",
	L"Reaper",
	L"Fidel",
	L"Fox",		//20
	L"Sidney",
	L"Gus",
	L"Buns",
	L"Ice",
	L"Spider",		//25
	L"Cliff",
	L"Bull",
	L"Hitman",
	L"Buzz",
	L"Raider",		//30
	L"Raven",
	L"Static",
	L"Len",
	L"Danny",
	L"Magic",
	L"Stephan",
	L"Scully",
	L"Malice",
	L"Dr.Q",
	L"Nails",
	L"Thor",
	L"Scope",
	L"Wolf",
	L"MD",
	L"Meltdown",
	//----------
	L"M.I.S. Verzekeringen",	
	L"Bobby Rays",
	L"Kingpin",
	L"John Kulba",
	L"A.I.M.",
};
*/

// next/prev strings

STR16 pTraverseStrings[] =
{
  u"Vorige",
  u"Volgende",
};

// new mail notify string 

STR16 pNewMailStrings[] =
{
 u"Je hebt nieuwe berichten...",
};


// confirm player's intent to delete messages

STR16 pDeleteMailStrings[] =
{
 u"Bericht verwijderen?",
 u"ONGELEZEN bericht(en) verwijderen?",
};


// the sort header strings

STR16 pEmailHeaders[] =
{
	u"Van:",
	u"Subject:",
	u"Dag:",
};

// email titlebar text

STR16 pEmailTitleText[] =
{
	u"Postvak",
};


// the financial screen strings
STR16 pFinanceTitle[] =
{
	u"Account Plus",		//the name we made up for the financial program in the game
};

STR16 pFinanceSummary[] =
{
	u"Credit:", 				// credit (subtract from) to player's account
	u"Debet:", 				// debit (add to) to player's account
	u"Saldo Gisteren:",
	u"Stortingen Gisteren:",
	u"Uitgaven Gisteren:",
	u"Saldo Eind van de Dag:",
	u"Saldo Vandaag:",
	u"Stortingen Vandaag:",
	u"Uitgaven Vandaag:",
	u"Huidig Saldo:",
	u"Voorspelde Inkomen:",
	u"Geschat Saldo:", 	// projected balance for player for tommorow
};


// headers to each list in financial screen

STR16 pFinanceHeaders[] =
{
	u"Dag", 			// the day column
	u"Credit", 			// the credits column (to ADD money to your account)
	u"Debet",			// the debits column (to SUBTRACT money from your account)
	u"Transactie", 		// transaction type - see TransactionText below
	u"Saldo", 			// balance at this point in time
	u"Pag.", 			// page number
	u"Dag(en)", 		// the day(s) of transactions this page displays 
};


STR16 pTransactionText[] =
{
	u"Toegenomen Interest",			// interest the player has accumulated so far
	u"Anonieme Storting",
	u"Transactiekosten", 
	u"Gehuurd", 					// Merc was hired
	u"Bobby Ray's Wapenhandel", 		// Bobby Ray is the name of an arms dealer
	u"Rekeningen Voldaan bij M.E.R.C.",
	u"Medische Storting voor %s", 		// medical deposit for merc
	u"IMP Profiel Analyse", 		// IMP is the acronym for International Mercenary Profiling
	u"Verzekering Afgesloten voor %s", 
	u"Verzekering Verminderd voor %s",
	u"Verzekering Verlengd voor %s", 				// johnny contract extended
	u"Verzekering Afgebroken voor %s", 
	u"Verzekeringsclaim voor %s", 		// insurance claim for merc
	u"een dag", 				// merc's contract extended for a day
	u"1 week", 					// merc's contract extended for a week
	u"2 weken", 				// ... for 2 weeks
	u"Inkomen Mijn", 
	u"",						 //String nuked
	u"Gekochte Bloemen",
	u"Volledige Medische Vergoeding voor %s",
	u"Gedeeltelijke Medische Vergoeding voor %s",
	u"Geen Medische Vergoeding voor %s",
	u"Betaling aan %s",				// %s is the name of the npc being paid
	u"Maak Geld over aan %s", 		// transfer funds to a merc
	u"Maak Geld over van %s", 		// transfer funds from a merc
	u"Rust militie uit in %s",			// initial cost to equip a town's militia
	u"Items gekocht van %s.",		//is used for the Shop keeper interface.  The dealers name will be appended to the end of the string.
	u"%s heeft geld gestort.",
	u"Items verkocht aan de lokale bevolking",
	u"Facility Use", // HEADROCK HAM 3.6		// TODO.Translate
	u"Militia upkeep", // HEADROCK HAM 3.6		// TODO.Translate
	u"Ransom for released prisoners",	// Flugente: prisoner system TODO.Translate
	u"WHO data subscription",	// Flugente: disease TODO.Translate
	u"Payment to Kerberus",	// Flugente: PMC
};

STR16 pTransactionAlternateText[] =
{
	u"Verzekering voor", 				// insurance for a merc
	u"Contract %s verl. met 1 dag.", 		// entend mercs contract by a day
	u"Contract %s verl. met 1 week.",
	u"Contract %s verl. met 2 weken.",
};

// helicopter pilot payment 

STR16 pSkyriderText[] =
{
	u"Skyrider is $%d betaald.", 			// skyrider was paid an amount of money
	u"Skyrider heeft $%d tegoed.", 		// skyrider is still owed an amount of money
	u"Skyrider is klaar met tanken",	// skyrider has finished refueling
	u"",//unused
	u"",//unused
	u"Skyrider is klaar om weer te vliegen.", // Skyrider was grounded but has been freed
	u"Skyrider heeft geen passagiers. Als je huurlingen in deze sector wil vervoeren, wijs ze dan eerst toe aan Voertuig/Helikopter.",
};


// strings for different levels of merc morale

STR16 pMoralStrings[] =
{
	u"Super", 
	u"Goed",
	u"Stabiel",
	u"Mager",
	u"Paniek",
	u"Slecht",
};

// Mercs equipment has now arrived and is now available in Omerta or Drassen.

STR16 pLeftEquipmentString[] =
{ 
	u"%s's uitrusting is nu beschikbaar in Omerta (A9).", 
	u"%s's uitrusting is nu beschikbaar in Drassen (B13).",
};

// Status that appears on the Map Screen

STR16 pMapScreenStatusStrings[] =
{
	u"Gezondheid",
	u"Energie",
	u"Moraal",
	u"Conditie",	// the condition of the current vehicle (its "health")
	u"Brandstof",	// the fuel level of the current vehicle (its "energy")
	u"Posion",	// TODO.Translate
	u"Water",		// drink level
	u"Food",		// food level
};


STR16 pMapScreenPrevNextCharButtonHelpText[] =
{
	u"Vorige Huurling (|L|e|f|t)", 			// previous merc in the list
	u"Volgende Huurling (|R|i|g|h|t)", 				// next merc in the list
};


STR16 pEtaString[] =
{
	u"aank:", 				// eta is an acronym for Estimated Time of Arrival
};

STR16 pTrashItemText[] =
{
	u"Je bent het voor altijd kwijt. Zeker weten?", 	// do you want to continue and lose the item forever
	u"Dit item ziet er HEEL belangrijk uit. Weet je HEEL, HEEL zeker dat je het wil weggooien?", // does the user REALLY want to trash this item

};


STR16 pMapErrorString[] = 
{
	u"Team kan niet verder reizen met een slapende huurling.",

//1-5
	u"Verplaats het team eerst bovengronds.",
	u"Reisorders? Het is vijandig gebied!",
	u"Om te verplaatsen moeten huurlingen eerst toegewezen worden aan een team of voertuig.",
	u"Je hebt nog geen team-leden.", 			// you have no members, can't do anything
	u"Huurling kan order niet opvolgen.",			 		// merc can't comply with your order
//6-10
	u"heeft een escorte nodig. Plaats hem in een team.", // merc can't move unescorted .. for a male
	u"heeft een escorte nodig. Plaats haar in een team.", // for a female
	u"Huurling is nog niet in %s aangekomen!",
	u"Het lijkt erop dat er eerst nog contractbesprekingen gehouden moeten worden.",
	u"Cannot give a movement order. Air raid is going on.",
//11-15
	u"Reisorders? Er is daar een gevecht gaande!",
	u"Je bent in een hinderlaag gelokt van Bloodcats in sector %s!",
	u"Je bent in sector %s iets binnengelopen dat lijkt op het hol van een bloodcat!",
	u"", 
	u"De SAM-stelling in %s is overgenomen.",
//16-20
	u"De mijn in %s is overgenomen. Je dagelijkse inkomen is gereduceerd tot %s per dag.",
	u"De vijand heeft sector %s onbetwist overgenomen.",
	u"Tenminste een van je huurlingen kan niet meedoen met deze opdracht.",
	u"%s kon niet meedoen met %s omdat het al vol is",
	u"%s kon niet meedoen met %s omdat het te ver weg is.",
//21-25
	u"De mijn in %s is buitgemaakt door Deidranna's troepen!",
	u"Deidranna's troepen zijn net de SAM-stelling in %s binnengevallen",
	u"Deidranna's troepen zijn net %s binnengevallen",
	u"Deidranna's troepen zijn gezien in %s.",
	u"Deidranna's troepen hebben zojuist %s overgenomen.",
//26-30
	u"Tenminste één huurling kon niet tot slapen gebracht worden.",
	u"Tenminste één huurling kon niet wakker gemaakt worden.",
	u"De Militie verschijnt niet totdat hun training voorbij is.",
	u"%s kan geen reisorders gegeven worden op dit moment.",
	u"Milities niet binnen de stadsgrenzen kunnen niet verplaatst worden naar een andere sector.",
//31-35
	u"Je kunt geen militie in %s hebben.",
	u"Een voertuig kan niet leeg rijden!",
	u"%s is te gewond om te reizen!",
	u"Je moet het museum eerst verlaten!",
	u"%s is dood!",
//36-40
	u"%s kan niet wisselen naar %s omdat het onderweg is",
	u"%s kan het voertuig op die manier niet in",
	u"%s kan zich niet aansluiten bij %s",
	u"Totdat je nieuwe huurlingen in dienst neemt, kan de tijd niet versneld worden!",
	u"Dit voertuig kan alleen over wegen rijden!",
//41-45
	u"Je kunt geen reizende huurlingen opnieuw toewijzen",
	u"Voertuig zit zonder brandstof!",
	u"%s is te moe om te reizen.",
	u"Niemand aan boord is in staat om het voertuig te besturen.",
	u"Eén of meer teamleden kunnen zich op dit moment niet verplaatsen.",
//46-50
	u"Eén of meer leden van de ANDERE huurlingen kunnen zich op dit moment niet verplaatsen.",
	u"Voertuig is te beschadigd!",
	u"Let op dat maar twee huurlingen milities in een sector mogen trainen.",
	u"De robot kan zich zonder bediening niet verplaatsen. Plaats ze in hetzelfde team.",
};


// help text used during strategic route plotting
STR16 pMapPlotStrings[] =
{
	u"Klik nogmaals op de bestemming om de route te bevestigen, of klik op een andere sector om meer routepunten te plaatsen.",
	u"Route bevestigd.",
	u"Bestemming onveranderd.",
	u"Reis afgebroken.",
	u"Reis verkort.",
};


// help text used when moving the merc arrival sector
STR16 pBullseyeStrings[] =
{
	u"Klik op de sector waar de huurlingen in plaats daarvan moeten arriveren.",
	u"OK. Arriverende huurlingen worden afgezet in %s",
	u"Huurlingen kunnen hier niet ingevlogen worden, het luchtruim is onveilig!",
	u"Afgebroken. Aankomst-sector onveranderd",
	u"Luchtruim boven %s is niet langer veilig! Aankomst-sector is verplaatst naar %s.",
};


// help text for mouse regions

STR16 pMiscMapScreenMouseRegionHelpText[] =
{
	u"Naar Inventaris (|E|n|t|e|r)",
	u"Gooi Item Weg",
	u"Verlaat Inventaris (|E|n|t|e|r)",
};



// male version of where equipment is left
STR16 pMercHeLeaveString[] =
{
	u"Laat %s zijn uitrusting achterlaten waar hij nu is (%s) of in (%s) bij het nemen van de vlucht?",
	u"%s gaat binnenkort weg en laat zijn uitrusting achter in %s.",
};


// female version
STR16 pMercSheLeaveString[] =
{
	u"Laat %s haar uitrusting achterlaten waar ze nu is (%s) of in (%s) bij het nemen van de vlucht?",
	u"%s gaat binnenkort weg en laat haar uitrusting achter in %s.",
};


STR16 pMercContractOverStrings[] =
{
	u"'s contract is geëindigd, hij is dus naar huis.",	// merc's contract is over and has departed
	u"'s contract is geëindigd, ze is dus naar huis.", 		// merc's contract is over and has departed
	u"'s contract is opgezegd, hij is dus weg.", 		// merc's contract has been terminated
	u"'s contract is opgezegd, ze is dus weg.",		// merc's contract has been terminated
	u"M.E.R.C. krijgt nog teveel geld van je, %s is dus weggegaan.", // Your M.E.R.C. account is invalid so merc left
};

// Text used on IMP Web Pages

STR16 pImpPopUpStrings[] =
{
	u"Ongeldige Autorisatiecode",
	u"Je wil het gehele persoonlijkheidsonderzoek te herstarten. Zeker weten?",
	u"Vul alsjeblieft de volledige naam en geslacht in",
	u"Voortijdig onderzoek van je financiële status wijst uit dat je een persoonlijksheidsonderzoek niet kunt betalen.",
	u"Geen geldige optie op dit moment.",
	u"Om een nauwkeurig profiel te maken, moet je ruimte hebben voor tenminste één teamlid.",
	u"Profiel is al gemaakt.",
	u"Cannot load I.M.P. character from disk.",
	u"You have already reached the maximum number of I.M.P. characters.",
	u"You have already three I.M.P characters with the same gender on your team.",
	u"You cannot afford the I.M.P character.",	// 10
	u"The new I.M.P character has joined your team.",
	u"You have already selected the maximum number of traits.",	// TODO.Translate
};


// button labels used on the IMP site

STR16 pImpButtonText[] =
{
	u"Info", 			// about the IMP site ("About Us")
	u"BEGIN", 			// begin profiling ("BEGIN")
	u"Persoonlijkheid", 		// personality section ("Personality")
	u"Eigenschappen", 		// personal stats/attributes section ("Attributes")
	u"Appearance", 			// changed from portrait
	u"Stem %d", 			// the voice selection ("Voice %d")
	u"OK", 			// done profiling ("Done")
	u"Opnieuw", 		// start over profiling ("Start Over")
	u"Ja, ik kies het geselecteerde antwoord.",		// ("Yes, I choose the highlighted answer.")
	u"Ja", 
	u"Nee",
	u"OK", 			// finished answering questions
	u"Vor.", 			// previous question..abbreviated form
	u"Vol.", 			// next question
	u"JA ZEKER.", 		// yes, I am certain ("YES, I AM.")
	u"NEE, IK WIL OPNIEUW BEGINNEN.",	// no, I want to start over the profiling process ("NO, I WANT TO START OVER.")
	u"JA, ZEKER.",		// ("YES, I DO.")
	u"NEE",
	u"Terug", 					// back one page
	u"Stop", 					// cancel selection
	u"Ja, zeker weten.",			// ("Yes, I am certain.")
	u"Nee, laat me nog eens kijken.",	// ("No, let me have another look.")
	u"Registratie", 			// the IMP site registry..when name and gender is selected
	u"Analyseren", 			// analyzing your profile results
	u"OK",
	u"Character", // Change from "Voice"
	u"None",
};

STR16 pExtraIMPStrings[] =
{
	// These texts have been also slightly changed 
	u"With your character traits chosen, it is time to select your skills.",
	u"To complete the process, select your attributes.",
	u"To commence actual profiling, select portrait, voice and colors.",
	u"Now that you have completed your appearence choice, procced to character analysis.",
};

STR16 pFilesTitle[] =
{
	u"Bestanden Bekijken",		// ("File Viewer")
};

STR16 pFilesSenderList[] =
{
#ifdef JA2UB
	u"Int. Verslag",		// the recon report sent to the player. Recon is an abbreviation for reconissance
#else
	u"Int. Verslag",		// the recon report sent to the player. Recon is an abbreviation for reconissance
#endif
	u"Intercept.#1",		// first intercept file .. Intercept is the title of the organization sending the file...similar in function to INTERPOL/CIA/KGB..refer to fist record in files.txt for the translated title
	u"Intercept.#2",		// second intercept file
	u"Intercept.#3",		// third intercept file
	u"Intercept.#4",		// fourth intercept file ("Intercept #4")
	u"Intercept.#5",		// fifth intercept file
	u"Intercept.#6",		// sixth intercept file
};

// Text having to do with the History Log

STR16 pHistoryTitle[] =
{
	u"Geschiedenis",
};

STR16 pHistoryHeaders[] =
{
	u"Dag", 			// the day the history event occurred
	u"Pag.", 			// the current page in the history report we are in
	u"Dag", 			// the days the history report occurs over
	u"Locatie", 		// location (in sector) the event occurred
	u"Geb.", 			// the event label
};

/*
// Externalized to "TableData\History.xml"
// various history events
// THESE STRINGS ARE "HISTORY LOG" STRINGS AND THEIR LENGTH IS VERY LIMITED.
// PLEASE BE MINDFUL OF THE LENGTH OF THESE STRINGS. ONE WAY TO "TEST" THIS
// IS TO TURN "CHEAT MODE" ON AND USE CONTROL-R IN THE TACTICAL SCREEN, THEN
// GO INTO THE LAPTOP/HISTORY LOG AND CHECK OUT THE STRINGS. CONTROL-R INSERTS
// MANY (NOT ALL) OF THE STRINGS IN THE FOLLOWING LIST INTO THE GAME.
STR16 pHistoryStrings[] =
{
	L"",										// leave this line blank
	//1-5
	L"%s ingehuurd via A.I.M.",						// merc was hired from the aim site
	L"%s ingehuurd via M.E.R.C.",						// merc was hired from the merc site
	L"%s gedood.", 								// merc was killed
	L"Facturen betaald bij M.E.R.C.",					// paid outstanding bills at MERC
	L"Opdracht van Enrico Chivaldori geaccepteerd.",		// ("Accepted Assignment From Enrico Chivaldori")
	//6-10
	L"IMP Profiel Klaar",							// ("IMP Profile Generated")
	L"Verzekeringspolis gekocht voor %s.",				// insurance contract purchased
	L"Verzekeringspolis afgebroken van %s.",				// insurance contract canceled
	L"Uitbetaling Verzekeringspolis %s.",				// insurance claim payout for merc
	L"%s's contract verlengd met 1 dag.",				// Extented "mercs name"'s for a day
	//11-15
	L"%s's contract verlengd met 1 week.",				// Extented "mercs name"'s for a week
	L"%s's contract verlengd met 2 weken.",				// Extented "mercs name"'s 2 weeks
	L"%s is ontslagen.",							// "merc's name" was dismissed.
	L"%s gestopt.",								// "merc's name" quit.
	L"zoektocht gestart.",							// a particular quest started
	//16-20
	L"zoektocht afgesloten.",						// ("quest completed.")
	L"Gepraat met hoofdmijnwerker van %s",				// talked to head miner of town
	L"%s bevrijd",								// ("Liberated %s")
	L"Vals gespeeld",								// ("Cheat Used")
	L"Voedsel zou morgen in Omerta moeten zijn",			// ("Food should be in Omerta by tomorrow")
	//21-25
	L"%s weggegaan, wordt Daryl Hick's vrouw",			// ("%s left team to become Daryl Hick's wife")
	L"%s's contract afgelopen.",						// ("%s's contract expired.")
	L"%s aangenomen.",							// ("%s was recruited.")
	L"Enrico klaagde over de voortgang",				// ("Enrico complained about lack of progress")
	L"Strijd gewonnen",							// ("Battle won")
	//26-30
	L"%s mijn raakt uitgeput",						// ("%s mine started running out of ore")
	L"%s mijn is uitgeput",							// ("%s mine ran out of ore")
	L"%s mijn is gesloten",							// ("%s mine was shut down")
	L"%s mijn heropend",							// ("%s mine was reopened")
	L"Info verkregen over gevangenis Tixa.",				// ("Found out about a prison called Tixa.")
	//31-35
	L"Van geheime wapenfabriek gehoord, Orta genaamd.",		// ("Heard about a secret weapons plant called Orta.")
	L"Onderzoeker in Orta geeft wat raketwerpers.",			// ("Scientist in Orta donated a slew of rocket rifles.")
	L"Koningin Deidranna kickt op lijken.",				// ("Queen Deidranna has a use for dead bodies.")
	L"Frank vertelde over knokwedstrijden in San Mona.",		// ("Frank talked about fighting matches in San Mona.")
	L"Een patiënt dacht dat ie iets in de mijnen zag.",		// ("A patient thinks he saw something in the mines.")
	//36-40
	L"Pers. ontmoet; Devin - verkoopt explosieven.",		// ("Met someone named Devin - he sells explosives.")
	L"Beroemde ex-AIM huurling Mike ontmoet!",			// ("Ran into the famous ex-AIM merc Mike!")
	L"Tony ontmoet - handelt in wapens.",				// ("Met Tony - he deals in arms.")
	L"Raketwerper gekregen van Serg. Krott.",				// ("Got a rocket rifle from Sergeant Krott.")
	L"Kyle akte gegeven van Angel's leerwinkel.",			// ("Gave Kyle the deed to Angel's leather shop.")
	//41-45
	L"Madlab bood aan robot te bouwen.",				// ("Madlab offered to build a robot.")
	L"Gabby maakt superbrouwsel tegen beesten.",			// ("Gabby can make stealth concoction for bugs.")
	L"Keith is er mee opgehouden.",					// ("Keith is out of business.")
	L"Howard geeft Koningin Deidranna cyanide.",			// ("Howard provided cyanide to Queen Deidranna.")
	L"Keith ontmoet - handelaar in Cambria.",				// ("Met Keith - all purpose dealer in Cambria.")
	//46-50
	L"Howard ontmoet - medicijnendealer in Balime",			// ("Met Howard - deals pharmaceuticals in Balime")
	L"Perko ontmoet - heeft reparatiebedrijfje.",			// ("Met Perko - runs a small repair business.")
	L"Sam van Balime ontmoet - verkoopt ijzerwaren.",		// ("Met Sam of Balime - runs a hardware shop.")
	L"Franz verkoopt elektronica en andere dingen.",		// ("Franz deals in electronics and other goods.")
	L"Arnold runt reparatiezaak in Grumm.",				// ("Arnold runs a repair shop in Grumm.")
	//51-55
	L"Fredo repareert elektronica in Grumm.",				// ("Fredo repairs electronics in Grumm.")
	L"Van rijke vent in Balime donatie gekregen.",			// ("Received donation from rich guy in Balime.")
	L"Schroothandelaar Jake ontmoet.",					// ("Met a junkyard dealer named Jake.")
	L"Vaag iemand gaf ons elektronische sleutelkaart.",		// ("Some bum gave us an electronic keycard.")
	L"Walter omgekocht om kelderdeur open te maken.",		// ("Bribed Walter to unlock the door to the basement.")
	//56-60
	L"Als Dave gas heeft, geeft hij deze weg.",			// ("If Dave has gas, he'll provide free fillups.")
	L"Geslijmd met Pablo.",							// ("Greased Pablo's palms.")
	L"Kingpin bewaard geld in San Mona mine.",			// ("Kingpin keeps money in San Mona mine.")
	L"%s heeft Extreme Fighting gewonnen",				// ("%s won Extreme Fighting match")
	L"%s heeft Extreme Fighting verloren",				// ("%s lost Extreme Fighting match")
	//61-65
	L"%s gediskwalificeerd v. Extreme Fighting",			// ("%s was disqualified in Extreme Fighting")
	L"Veel geld gevonden in een verlaten mijn.",			// ("Found a lot of money stashed in the abandoned mine.")
	L"Huurmoordenaar van Kingpin ontdekt.",				// ("Encountered assassin sent by Kingpin.")
	L"Controle over sector verloren",					//ENEMY_INVASION_CODE ("Lost control of sector")
	L"Sector verdedigd",							// ("Defended sector")
	//66-70
	L"Strijd verloren",					//ENEMY_ENCOUNTER_CODE ("Lost battle")
	L"Fatale val",						//ENEMY_AMBUSH_CODE ("Fatal ambush")
	L"Vijandige val weggevaagd",				// ("Wiped out enemy ambush")
	L"Aanval niet gelukt",					//ENTERING_ENEMY_SECTOR_CODE ("Unsuccessful attack")
	L"Aanval gelukt!",					// ("Successful attack!")
	//71-75
	L"Beesten vielen aan",					//CREATURE_ATTACK_CODE ("Creatures attacked")
	L"Gedood door bloodcats",				//BLOODCAT_AMBUSH_CODE ("Killed by bloodcats")
	L"Afgeslacht door bloodcats",				// ("Slaughtered bloodcats")
	L"%s was gedood",						// ("%s was killed")
	L"Carmen kop v.e. terrorist gegeven",		// ("Gave Carmen a terrorist's head")
	//76-80
	L"Slay vertrok",						// ("Slay left")
	L"%s vermoord",						// ("Killed %s")
	L"Met Waldo - aircraft mechanic.",
	L"Helicopter repairs started. Estimated time: %d hour(s).",
};
*/

STR16 pHistoryLocations[] =
{
	u"Nvt",						// N/A is an acronym for Not Applicable
};

// icon text strings that appear on the laptop

STR16 pLaptopIcons[] =
{
	u"E-mail",
	u"Web",
	u"Financieel",
	u"Dossiers",
	u"Historie",
	u"Bestanden",
	u"Afsluiten",
	u"sir-FER 4.0",			// our play on the company name (Sirtech) and web surFER
};

// bookmarks for different websites
// IMPORTANT make sure you move down the Cancel string as bookmarks are being added

STR16 pBookMarkStrings[] =
{
	u"A.I.M.",
	u"Bobby Ray's",
	u"I.M.P",
	u"M.E.R.C.",
	u"Mortuarium",
	u"Bloemist",
	u"Verzekering",
	u"Stop",
	u"Encyclopedia",
	u"Briefing Room",
	u"Campaign History",	// TODO.Translate
	u"MeLoDY",
	u"WHO",
	u"Kerberus",
};

STR16 pBookmarkTitle[] =
{
	u"Bladwijzer",
	u"Rechter muisklik om dit menu op te roepen.",
};

// When loading or download a web page

STR16 pDownloadString[] =
{
	u"Laden",
	u"Herladen",
};

//This is the text used on the bank machines, here called ATMs for Automatic Teller Machine

STR16 gsAtmSideButtonText[] =
{
	u"OK",
	u"Neem", 			// take money from merc
	u"Geef", 			// give money to merc
	u"Stop", 			// cancel transaction
	u"Leeg", 			// clear amount being displayed on the screen
};

STR16 gsAtmStartButtonText[] =
{
	u"Maak over $", 		// transfer money to merc -- short form
	u"Info", 			// view stats of the merc
	u"Inventaris", 			// view the inventory of the merc
	u"Werk",
};

STR16 sATMText[ ]=
{
	u"Overmaken geld?", 		// transfer funds to merc?
	u"Ok?", 			// are we certain?
	u"Geef bedrag", 		// enter the amount you want to transfer to merc
	u"Geef type", 		// select the type of transfer to merc
	u"Onvoldoende saldo", 	// not enough money to transfer to merc
	u"Bedrag moet veelvoud zijn van $10", // transfer amount must be a multiple of $10
};

// Web error messages. Please use foreign language equivilant for these messages. 
// DNS is the acronym for Domain Name Server
// URL is the acronym for Uniform Resource Locator

STR16 pErrorStrings[] =
{
	u"Fout",
	u"Server heeft geen DNS ingang.",	
	u"Controleer URL adres en probeer opnieuw.",
	u"OK",
	u"Periodieke verbinding met host. Houdt rekening met lange wachttijden.",
};


STR16 pPersonnelString[] =
{
	u"Huurlingen:", 			// mercs we have
};


STR16 pWebTitle[ ]=
{
	u"sir-FER 4.0",		// our name for the version of the browser, play on company name
};


// The titles for the web program title bar, for each page loaded

STR16 pWebPagesTitles[] =
{
	u"A.I.M.",
	u"A.I.M. Leden",
	u"A.I.M. Portretten",		// a mug shot is another name for a portrait
	u"A.I.M. Sorteer",
	u"A.I.M.",
	u"A.I.M. Veteranen",
	u"A.I.M. Regelement",
	u"A.I.M. Geschiedenis",
	u"A.I.M. Links",
	u"M.E.R.C.",
	u"M.E.R.C. Rekeningen",
	u"M.E.R.C. Registratie",
	u"M.E.R.C. Index",
	u"Bobby Ray's",
	u"Bobby Ray's - Wapens",
	u"Bobby Ray's - Munitie",
	u"Bobby Ray's - Pantsering",
	u"Bobby Ray's - Diversen",					//misc is an abbreviation for miscellaneous				
	u"Bobby Ray's - Gebruikt",
	u"Bobby Ray's - Mail Order",
	u"I.M.P.",
	u"I.M.P.",
	u"United Floral Service",
	u"United Floral Service - Etalage",
	u"United Floral Service - Bestelformulier",
	u"United Floral Service - Kaart Etalage",
	u"Malleus, Incus & Stapes Verzekeringen",
	u"Informatie",
	u"Contract",
	u"Opmerkingen",
	u"McGillicutty's Mortuarium",
	u"",
	u"URL niet gevonden.",
	u"%s Press Council - Conflict Summary",	// TODO.Translate
	u"%s Press Council - Battle Reports",
	u"%s Press Council - Latest News",
	u"%s Press Council - About us",
	u"Mercs Love or Dislike You - Home",				// TODO.Translate
	u"Mercs Love or Dislike You - Analyze a team",
	u"Mercs Love or Dislike You - Pairwise comparison",
	u"Mercs Love or Dislike You - About us",
	u"WHO - About WHO",
	u"WHO - Disease in Arulco",
	u"WHO - Helpful Tips",
	u"Kerberus - About Us",
	u"Kerberus - Hire a Team",
	u"Kerberus - Individual Contracts",
	u"Bobby Ray's - Recentelijke Zendingen",
	u"Encyclopedia",
	u"Encyclopedia - Data",
	u"Briefing Room",
	u"Briefing Room - Data",
	u"Briefing Room",
	u"A.I.M. Alumni",
};

STR16 pShowBookmarkString[] =
{
	u"Sir-Help",
	u"Klik opnieuw voor Bookmarks.",
};

STR16 pLaptopTitles[] =
{
	u"E-Mail",
	u"Bestanden bekijken",
	u"Persoonlijk",
	u"Boekhouder Plus",
	u"Geschiedenis",
};

STR16 pPersonnelDepartedStateStrings[] =
{
	//reasons why a merc has left.
	u"Omgekomen tijdens gevechten",
	u"Weggestuurd",
	u"Anders",
	u"Getrouwd",
	u"Contract Afgelopen",
	u"Gestopt",
};
// personnel strings appearing in the Personnel Manager on the laptop

STR16 pPersonelTeamStrings[] =
{
	u"Huidig Team",
	u"Vertrekken",
	u"Dag. Kosten:",
	u"Hoogste Kosten:",
	u"Laagste Kosten:",
	u"Omgekomen tijdens gevechten:",
	u"Weggestuurd:",
	u"Anders:",
};


STR16 pPersonnelCurrentTeamStatsStrings[] =
{
	u"Laagste",
	u"Gemiddeld",
	u"Hoogste",
};


STR16 pPersonnelTeamStatsStrings[] =
{
	u"GZND",
	u"BEW",
	u"HAN",
	u"KRA",
	u"LDR",
	u"WIJ",
	u"NIV",
	u"TREF",
	u"MECH",
	u"EXPL",
	u"MED",
};


// horizontal and vertical indices on the map screen

STR16 pMapVertIndex[] =
{
	u"X",
	u"A",
	u"B",
	u"C",
	u"D",
	u"E",
	u"F",
	u"G",
	u"H",
	u"I",
	u"J",
	u"K",
	u"L",
	u"M",
	u"N",
	u"O",
	u"P",
};

STR16 pMapHortIndex[] =
{
	u"X",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"7",
	u"8",
	u"9",
	u"10",
	u"11",
	u"12",
	u"13",
	u"14",
	u"15",
	u"16",
};

STR16 pMapDepthIndex[] =
{
	u"",
	u"-1",
	u"-2",
	u"-3",
};

// text that appears on the contract button

STR16 pContractButtonString[] =
{
	u"Contract",
};

// text that appears on the update panel buttons

STR16 pUpdatePanelButtons[] =
{
	u"Doorgaan",
	u"Stop",
};

// Text which appears when everyone on your team is incapacitated and incapable of battle

CHAR16 LargeTacticalStr[][ LARGE_STRING_LENGTH ] =
{
	u"Je bent verslagen in deze sector!",
	u"De vijand, geen genade kennende, slacht ieder teamlid af!",
	u"Je bewusteloze teamleden zijn gevangen genomen!",
	u"Je teamleden zijn gevangen genomen door de vijand.",
};


//Insurance Contract.c
//The text on the buttons at the bottom of the screen.

STR16			InsContractText[] = 
{ 
	u"Vorige",
	u"Volgende",
	u"OK",
	u"Leeg",
};



//Insurance Info
// Text on the buttons on the bottom of the screen

STR16		InsInfoText[] = 
{ 
	u"Vorige", 
	u"Volgende",
};



//For use at the M.E.R.C. web site. Text relating to the player's account with MERC

STR16			MercAccountText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Autoriseer",
	u"Thuis",
	u"Rekening#:",
	u"Huurl.",
	u"Dagen",
	u"Tarief",	//5
	u"Prijs",
	u"Totaal:",
	u"Weet je zeker de betaling van %s te autoriseren?",		//the %s is a string that contains the dollar amount ( ex. "$150" )
};

// Merc Account Page buttons
STR16			MercAccountPageText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Previous",
  u"Next",
};



//For use at the M.E.R.C. web site. Text relating a MERC mercenary


STR16			MercInfo[] =
{
	u"Gezondheid",
	u"Beweeglijkheid",
	u"Handigheid",
	u"Kracht",
	u"Leiderschap",
	u"Wijsheid",
	u"Ervaringsniveau",
	u"Trefzekerheid",
	u"Technisch",
	u"Explosieven",
	u"Medisch",

	u"Vorige",
	u"Huur",
	u"Volgende",
	u"Extra Info",
	u"Thuis",
	u"Ingehuurd",
	u"Salaris:",
	u"Per Dag",
	u"Gear:", // TODO.Translate
	u"Totaal:",
	u"Overleden",

	u"Je team bestaat al uit huurlingen.",
	u"Koop Uitrusting?",
	u"Niet beschikbaar",
	u"Unsettled Bills", // TODO.Translate
	u"Bio", // TODO.Translate
	u"Inv",							
};



// For use at the M.E.R.C. web site. Text relating to opening an account with MERC

STR16			MercNoAccountText[] =
{
	//Text on the buttons at the bottom of the screen
	u"Open Rekening",
	u"Afbreken",
	u"Je hebt geen rekening. Wil je er één openen?",
};



// For use at the M.E.R.C. web site. MERC Homepage

STR16			MercHomePageText[] =
{
	//Description of various parts on the MERC page
	u"Speck T. Kline, oprichter en bezitter",
	u"Om een rekening te open, klik hier",
	u"Klik hier om rekening te bekijken",
	u"Klik hier om bestanden in te zien",
	// The version number on the video conferencing system that pops up when Speck is talking
	u"Speck Com v3.2",
	u"Transfer failed. No funds available.",	// TODO.Translate
};

// For use at MiGillicutty's Web Page.

STR16			sFuneralString[] =
{
	u"McGillicutty's Mortuarium: Helpt families rouwen sinds 1983.",
	u"Begrafenisondernemer en voormalig A.I.M. huurling Murray \"Pops\" McGillicutty is een kundig en ervaren begrafenisondernemer.",
	u"Pops weet hoe moeilijk de dood kan zijn, in heel zijn leven heeft hij te maken gehad met de dood en sterfgevallen.",
	u"McGillicutty's Mortuarium biedt een breed scala aan stervensbegeleiding, van een schouder om uit te huilen tot recontructie van misvormde overblijfselen.",
	u"Laat McGillicutty's Mortuarium u helpen en laat uw dierbaren zacht rusten.",

	// Text for the various links available at the bottom of the page
	u"STUUR BLOEMEN",
	u"DOODSKIST & URN COLLECTIE",
	u"CREMATIE SERVICE",
	u"SERVICES",
	u"ETIQUETTE",

	// The text that comes up when you click on any of the links ( except for send flowers ).
	u"Helaas is deze pagina nog niet voltooid door een sterfgeval in de familie. Afhankelijk van de laatste wil en uitbetaling van de beschikbare activa wordt de pagina zo snel mogelijk voltooid.",
	u"Ons medeleven gaat uit naar jou, tijdens deze probeerperiode. Kom nog eens langs.",
};

// Text for the florist Home page

STR16			sFloristText[] = 
{
	//Text on the button on the bottom of the page

	u"Etalage",

	//Address of United Florist

	u"\"We brengen overal langs\"",
	u"1-555-SCENT-ME",
	u"333 NoseGay Dr, Seedy City, CA USA 90210",
	u"http://www.scent-me.com",

	// detail of the florist page

	u"We zijn snel en efficiënt!",
	u"Volgende dag gebracht, wereldwijd, gegarandeerd. Enkele beperkingen zijn van toepassing.",
	u"Laagste prijs in de wereld, gegarandeerd!",
	u"Toon ons een lagere geadverteerde prijs voor een regeling en ontvang gratis een dozijn rozen.",
	u"Flora, Fauna & Bloemen sinds 1981.",
	u"Onze onderscheiden ex-bommenwerperpiloten droppen je boeket binnen een tien kilometer radius van de gevraagde locatie. Altijd!",
	u"Laat ons al je bloemenfantasieën waarmaken.",
	u"Laat Bruce, onze wereldberoemde bloemist, de verste bloemen met de hoogste kwaliteit uit onze eigen kassen uitzoeken.",
	u"En onthoudt, als we het niet hebben, kunnen we het kweken - Snel!",
};



//Florist OrderForm

STR16			sOrderFormText[] = 
{
	//Text on the buttons

	u"Terug",
	u"Verstuur",
	u"Leeg",
	u"Etalage",

	u"Naam vh Boeket:",
	u"Prijs:",			//5
	u"Ordernummer:",
	u"Bezorgingsdatum",
	u"volgende dag",
	u"komt wanneer het komt",
	u"Locatie Bezorging",			//10
	u"Extra Service",
	u"Geplet Boeket($10)",
	u"Zwarte Rozen ($20)",
	u"Verlept Boeket($10)",
	u"Fruitcake (indien beschikbaar)($10)",		//15
	u"Persoonlijk Bericht:",
	u"Wegens de grootte kaarten, mogen je berichten niet langer zijn dan 75 karakters.",
	u"...of selecteer er één van de onze",

	u"STANDAARDKAARTEN",
	u"Factuurinformatie",	//20

	//The text that goes beside the area where the user can enter their name

	u"Naam:",
};




//Florist Gallery.c

STR16		sFloristGalleryText[] =
{
	//text on the buttons

	u"Back",	//abbreviation for previous
	u"Next",	//abbreviation for next

	u"Klik op de selectie die je wil bestellen.",	
	u"Let op: er geldt een extra tarief van $10 voor geplette en verlepte boeketten.",

	//text on the button

	u"Home",
};

//Florist Cards

STR16			sFloristCards[] =
{
	u"Klik op je selectie",
	u"Terug",
};



// Text for Bobby Ray's Mail Order Site

STR16			BobbyROrderFormText[] = 
{
	u"Bestelformulier",				//Title of the page
	u"Hvl",					// The number of items ordered
	u"Gewicht(%s)",			// The weight of the item
	u"Itemnaam",				// The name of the item
	u"Prijs unit",				// the item's weight
	u"Totaal",				//5	// The total price of all of items of the same type
	u"Sub-Totaal",				// The sub total of all the item totals added
	u"Porto (Zie Bezorgloc.)",		// S&H is an acronym for Shipping and Handling 
	u"Eindtotaal",			// The grand total of all item totals + the shipping and handling
	u"Bezorglocatie",				
	u"Verzendingssnelheid",			//10	// See below
	u"Kosten (per %s.)",			// The cost to ship the items
	u"Nacht-Express",			// Gets deliverd the next day
	u"2 Werkdagen",			// Gets delivered in 2 days
	u"Standaard Service",			// Gets delivered in 3 days
	u"Order Leegmaken",//15			// Clears the order page
	u"Accept. Order",			// Accept the order
	u"Terug",				// text on the button that returns to the previous page
	u"Home",				// Text on the button that returns to the home page
	u"* Duidt op Gebruikte Items",		// Disclaimer stating that the item is used
	u"Je kunt dit niet betalen.",		//20	// A popup message that to warn of not enough money
	u"<GEEN>",				// Gets displayed when there is no valid city selected
	u"Weet je zeker dat je de bestelling wil sturen naar %s?",		// A popup that asks if the city selected is the correct one
	u"Gewicht Pakket**",			// Displays the weight of the package
	u"** Min. Gew.",				// Disclaimer states that there is a minimum weight for the package
	u"Zendingen",	
};

STR16			BobbyRFilter[] =
{
	// Guns
	u"Pistol",
	u"M. Pistol",
	u"SMG",
	u"Rifle",
	u"SN Rifle",
	u"AS Rifle",
	u"MG",
	u"Shotgun",
	u"Heavy W.",

	// Ammo
	u"Pistol",
	u"M. Pistol",
	u"SMG",
	u"Rifle",
	u"SN Rifle",
	u"AS Rifle",
	u"MG",
	u"Shotgun",

	// Used
	u"Guns",
	u"Armor",
	u"LBE Gear",
	u"Misc",

	// Armour
	u"Helmets",
	u"Vests",
	u"Leggings",
	u"Plates",

	// Misc
	u"Blades",
	u"Th. Knives",
	u"Blunt W.",
	u"Grenades",
	u"Bombs",
	u"Med. Kits",
	u"Kits",
	u"Face Items",
	u"LBE Gear",
	u"Optics", // Madd: new BR filters		// TODO.Translate
	u"Grip/LAM",
	u"Muzzle",
	u"Stock",
	u"Mag/Trig.",
	u"Other Att.",
	u"Misc.",
};


// This text is used when on the various Bobby Ray Web site pages that sell items

STR16			BobbyRText[] = 
{
	u"Bestelling",				// Title
	// instructions on how to order
	u"Klik op de item(s). Voor meer dan één, blijf dan klikken. Rechtsklikken voor minder. Als je alles geselecteerd hebt, dat je wil bestellen, ga dan naar het bestelformulier.",

	//Text on the buttons to go the various links

	u"Vorige Items",		// 
	u"Wapens", 			//3
	u"Munitie",			//4
	u"Pantser",			//5
	u"Diversen",			//6	//misc is an abbreviation for miscellaneous
	u"Gebruikt",			//7
	u"Meer Items",
	u"BESTELFORMULIER",
	u"Home",			//10

	//The following 2 lines are used on the Ammunition page.  
	//They are used for help text to display how many items the player's merc has
	//that can use this type of ammo

	u"Je team heeft", //11
	u"wapen(s) gebruik makende van deze munitie", //12

	//The following lines provide information on the items

	u"Gewicht:",		// Weight of all the items of the same type
	u"Kal:",			// the caliber of the gun
	u"Mag:",			// number of rounds of ammo the Magazine can hold
	u"Afs:",			// The range of the gun
	u"Sch:",			// Damage of the weapon	
	u"ROF:",			// Weapon's Rate Of Fire, acronym ROF
	u"AP:",				// Weapon's Action Points, acronym AP
	u"Stun:",			// Weapon's Stun Damage
	u"Protect:",		// Armour's Protection
	u"Camo:",			// Armour's Camouflage
	u"Kost:",			// Cost of the item
	u"Aanwezig:",			// The number of items still in the store's inventory
	u"# Besteld:",		// The number of items on order
	u"Beschadigd",			// If the item is damaged
	u"Gewicht:",			// the Weight of the item
	u"SubTotaal:",			// The total cost of all items on order
	u"* %% Functioneel",		// if the item is damaged, displays the percent function of the item

	//Popup that tells the player that they can only order 10 items at a time
	
	u"Verdraaid! Dit on-line bestelformulier accepteert maar " ,//First part
	u" items per keer. Als je meer wil bestellen (en dat hopen we), plaats dan afzonderlijke orders en accepteer onze excuses.",

	// A popup that tells the user that they are trying to order more items then the store has in stock

	u"Sorry. We hebben niet meer van die zaken in het magazijn. Probeer het later nog eens.",

	//A popup that tells the user that the store is temporarily sold out

	u"Sorry, alle items van dat type zijn nu uitverkocht.",

};


// Text for Bobby Ray's Home Page

STR16			BobbyRaysFrontText[] =
{
	//Details on the web site

	u"Hier moet je zijn voor de nieuwste en beste wapens en militaire goederen",
	u"We kunnen de perfecte oplossing vinden voor elke explosiebehoefte",
	u"Gebruikte en opgeknapte items",

	//Text for the various links to the sub pages

	u"Diversen",
	u"WAPENS",
	u"MUNITIE",		//5
	u"PANTSER",

	//Details on the web site

	u"Als wij het niet verkopen, dan kun je het nergens krijgen!",
	u"Under construction",
};



// Text for the AIM page.
// This is the text used when the user selects the way to sort the aim mercanaries on the AIM mug shot page

STR16			AimSortText[] =
{
	u"A.I.M. Leden",				// Title
	// Title for the way to sort
	u"Sort. op:",					

	// sort by...

	u"Prijs",
	u"Ervaring",
	u"Trefzekerheid",
	u"Technisch",
	u"Explosieven",
	u"Medisch",
	u"Gezondheid",
	u"Beweeglijkheid",
	u"Handigheid",
	u"Kracht",
	u"Leiderschap",
	u"Wijsheid",
	u"Naam",

	//Text of the links to other AIM pages

	u"Bekijk portretfotoindex van huurlingen",
	u"Bekijk het huurlingendossier",
	u"Bekijk de A.I.M. Veteranen",

	// text to display how the entries will be sorted

	u"Oplopend",
	u"Aflopend",
};


//Aim Policies.c
//The page in which the AIM policies and regulations are displayed

STR16		AimPolicyText[] =
{
	// The text on the buttons at the bottom of the page

	u"Previous",
	u"AIM HomePage", 
	u"Index Regels",
	u"Next",
	u"Oneens",
	u"Mee eens",
};



//Aim Member.c
//The page in which the players hires AIM mercenaries

// Instructions to the user to either start video conferencing with the merc, or to go the mug shot index

STR16			AimMemberText[] =
{
	u"Klik Links",
	u"voor Verbinding met Huurl.",
	u"Klik Rechts",
	u"voor Portretfotoindex.",
};					

//Aim Member.c
//The page in which the players hires AIM mercenaries

STR16			CharacterInfo[] =
{
	// The various attributes of the merc

	u"Gezondheid",										
	u"Beweeglijkheid",										
	u"Handigheid",									
	u"Kracht",
	u"Leiderschap",
	u"Wijsheid",
	u"Ervaringsniveau",
	u"Trefzekerheid",
	u"Technisch",
	u"Explosieven",
	u"Medisch",				//10

	// the contract expenses' area

	u"Tarief",							
	u"Contract",				
	u"een dag",					
	u"een week",
	u"twee weken",

	// text for the buttons that either go to the previous merc, 
	// start talking to the merc, or go to the next merc

	u"Previous",
	u"Contact",
	u"Next",

	u"Extra Info",				// Title for the additional info for the merc's bio
	u"Actieve Leden",		//20		// Title of the page
	u"Aanv. Uitrusting:",				// Displays the optional gear cost
	u"gear",			//"gear",		//tais: Displays the optional gear cost in nsgi, this moved and can have only a small room, so just make it "gear" without extra's // TODO.Translate
	u"MEDISCHE aanbetaling nodig",			// If the merc required a medical deposit, this is displayed
	u"Uitrusting 1",				// Text on Starting Gear Selection Button 1  // TODO.Translate
	u"Uitrusting 2",				// Text on Starting Gear Selection Button 2
	u"Uitrusting 3",				// Text on Starting Gear Selection Button 3
	u"Uitrusting 4",				// Text on Starting Gear Selection Button 4
	u"Uitrusting 5",				// Text on Starting Gear Selection Button 5
};


//Aim Member.c
//The page in which the player's hires AIM mercenaries

//The following text is used with the video conference popup

STR16			VideoConfercingText[] =
{
	u"Contractkosten:",				//Title beside the cost of hiring the merc

	//Text on the buttons to select the length of time the merc can be hired

	u"Een Dag",										
	u"Een Week",
	u"Twee Weken",

	//Text on the buttons to determine if you want the merc to come with the equipment 

	u"Geen Uitrusting",
	u"Koop Uitrusting",

	// Text on the Buttons

	u"HUUR IN",			// to actually hire the merc
	u"STOP",				// go back to the previous menu
	u"VOORWAARDEN",				// go to menu in which you can hire the merc
	u"OPHANGEN",			// stops talking with the merc
	u"OK",									
	u"STUUR BERICHT",			// if the merc is not there, you can leave a message 

	//Text on the top of the video conference popup

	u"Video Conference met",		
	u"Verbinding maken. . .",

	u"+ med. depo",			// Displays if you are hiring the merc with the medical deposit
};



//Aim Member.c
//The page in which the player hires AIM mercenaries

// The text that pops up when you select the TRANSFER FUNDS button

STR16			AimPopUpText[] =
{
	u"BEDRAG OVERGEBOEKT",	// You hired the merc
	u"OVERMAKEN NIET MOGELIJK",			// Player doesn't have enough money, message 1
	u"ONVOLDOENDE GELD",				// Player doesn't have enough money, message 2

	// if the merc is not available, one of the following is displayed over the merc's face

	u"Op missie",											
	u"Laat a.u.b. bericht achter",
	u"Overleden",

	//If you try to hire more mercs than game can support

	u"Je team bestaat al uit huurlingen.",

	u"Opgenomen bericht",
	u"Bericht opgenomen",
};


//AIM Link.c

STR16			AimLinkText[] =
{
	u"A.I.M. Links",	//The title of the AIM links page
};



//Aim History

// This page displays the history of AIM

STR16			AimHistoryText[] =
{
	u"A.I.M. Geschiedenis",					//Title

	// Text on the buttons at the bottom of the page

	u"Previous",
	u"Home", 
	u"A.I.M. Veteranen",
	u"Next",
};


//Aim Mug Shot Index

//The page in which all the AIM members' portraits are displayed in the order selected by the AIM sort page.

STR16			AimFiText[] =
{
	// displays the way in which the mercs were sorted

	u"Prijs",
	u"Ervaring",
	u"Trefzekerheid",
	u"Technisch",
	u"Explosieven",
	u"Medisch",
	u"Gezondheid",
	u"Beweeglijkheid",
	u"Handigheid",
	u"Kracht",
	u"Leiderschap",
	u"Wijsheid",
	u"Naam",

	// The title of the page, the above text gets added at the end of this text

	u"A.I.M. Leden Oplopend Gesorteerd op %s",
	u"A.I.M. Leden Aflopend Gesorteerd op %s",

	// Instructions to the players on what to do

	u"Klik Links",
	u"om Huurling te Selecteren",			//10
	u"Klik Rechts",
	u"voor Sorteeropties",

	// Gets displayed on top of the merc's portrait if they are...

	u"Afwezig",
	u"Overleden",						//14
	u"Op missie",
};



//AimArchives.
// The page that displays information about the older AIM alumni merc... mercs who are no longer with AIM

STR16			AimAlumniText[] =
{
	// Text of the buttons

	u"PAG. 1",
	u"PAG. 2",
	u"PAG. 3",

	u"A.I.M. Veteranen",	// Title of the page

	u"OK",			// Stops displaying information on selected merc
	u"Next page",	// TODO.Translate
};






//AIM Home Page

STR16			AimScreenText[] =
{
	// AIM disclaimers

	u"A.I.M. en A.I.M.-logo zijn geregistreerde handelsmerken in de meeste landen.",
	u"Dus denk er niet aan om ons te kopiëren.",
	u"Copyright 1998-1999 A.I.M., Ltd.  All rights reserved.",

	//Text for an advertisement that gets displayed on the AIM page

	u"United Floral Service",
	u"\"We droppen overal\"",				//10
	u"Doe het goed",
	u"... de eerste keer",
	u"Wapens en zo, als we het niet hebben, dan heb je het ook niet nodig.",
};


//Aim Home Page

STR16			AimBottomMenuText[] =
{
	//Text for the links at the bottom of all AIM pages
	u"Home",
	u"Leden",
	u"Veteranen",
	u"Regels",
	u"Geschiedenis",
	u"Links",
};



//ShopKeeper Interface
// The shopkeeper interface is displayed when the merc wants to interact with 
// the various store clerks scattered through out the game.

STR16 SKI_Text[ ] = 
{
	u"HANDELSWAAR OP VOORRAAD",		//Header for the merchandise available
	u"PAG.",				//The current store inventory page being displayed
	u"TOTALE KOSTEN",				//The total cost of the the items in the Dealer inventory area
	u"TOTALE WAARDE",			//The total value of items player wishes to sell
	u"EVALUEER",				//Button text for dealer to evaluate items the player wants to sell
	u"TRANSACTIE",			//Button text which completes the deal. Makes the transaction.
	u"OK",				//Text for the button which will leave the shopkeeper interface.
	u"REP. KOSTEN",			//The amount the dealer will charge to repair the merc's goods
	u"1 UUR",			// SINGULAR! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"%d UREN",		// PLURAL!   The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"GEREPAREERD",		// Text appearing over an item that has just been repaired by a NPC repairman dealer
	u"Er is geen ruimte meer.",	//Message box that tells the user there is no more room to put there stuff
	u"%d MINUTEN",		// The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"Drop Item op Grond.",
};

//ShopKeeper Interface
//for the bank machine panels. Referenced here is the acronym ATM, which means Automatic Teller Machine

STR16	SkiAtmText[] =
{
	//Text on buttons on the banking machine, displayed at the bottom of the page
	u"0",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"7",
	u"8",
	u"9",
	u"OK",						// Transfer the money
	u"Neem",					// Take money from the player
	u"Geef",					// Give money to the player
	u"Stop",					// Cancel the transfer
	u"Leeg",					// Clear the money display
};


//Shopkeeper Interface
STR16	gzSkiAtmText[] = 
{	

	// Text on the bank machine panel that....
	u"Selecteer Type",			// tells the user to select either to give or take from the merc
	u"Voer Bedrag In",			// Enter the amount to transfer
	u"Maak Geld over naar Huurl.",		// Giving money to the merc
	u"Maak Geld over van Huurl.",		// Taking money from the merc
	u"Onvoldoende geld",			// Not enough money to transfer
	u"Saldo",				// Display the amount of money the player currently has
};


STR16	SkiMessageBoxText[] =
{
	u"Wil je %s aftrekken van je hoofdrekening om het verschil op te vangen?",
	u"Niet genoeg geld. Je komt %s tekort",
	u"Wil je %s aftrekken van je hoofdrekening om de kosten te dekken?",
	u"Vraag de dealer om de transactie te starten",
	u"Vraag de dealer om de gesel. items te repareren",
	u"Einde conversatie",
	u"Huidige Saldo",
};


//OptionScreen.c

STR16	zOptionsText[] = 
{
	//button Text
	u"Spel Bewaren",
	u"Spel Laden",
	u"Stop",
	u"Next",
	u"Prev",
	u"OK",

	//Text above the slider bars
	u"Effecten",
	u"Spraak",
	u"Muziek",

	//Confirmation pop when the user selects..
	u"Spel verlaten en terugkeren naar hoofdmenu?",

	u"Je hebt of de Spraakoptie nodig of de ondertiteling.",
};


//SaveLoadScreen 
STR16			zSaveLoadText[] = 
{
	u"Spel Bewaren",
	u"Spel Laden",
	u"Stop",
	u"Bewaren Gesel.",
	u"Laden Gesel.",

	u"Spel Bewaren voltooid",
	u"FOUT bij bewaren spel!",
	u"Spel laden succesvol",
	u"FOUT bij laden spel!",

	u"De spelversie van het bewaarde spel verschilt van de huidige versie. Waarschijnlijk is het veilig om door te gaan. Doorgaan?",
	u"De bewaarde spelen zijn waarschijnlijk ongeldig. Deze verwijderen?",

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Save version has changed. Please report if there any problems. Continue?",
#else
	u"Attempting to load an older version save. Automatically update and load the save?",
#endif

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Save version and game version have changed. Please report if there are any problems. Continue?",
#else
	u"Attempting to load an older version save. Automatically update and load the save?",
#endif

	u"Weet je zeker dat je het spel in slot #%d wil overschrijven?",
	u"Wil je het spel laden van slot #",


	//The first %d is a number that contains the amount of free space on the users hard drive,
	//the second is the recommended amount of free space.
	u"Er is te weinig ruimte op de harde schijf. Er is maar %d MB vrij en Jagged heeft tenminste %d MB nodig.",

	u"Bewaren",			//When saving a game, a message box with this string appears on the screen

	u"Normale Wapens",
	u"Stapels Wapens",
	u"Realistische stijl",
	u"SF stijl",

	u"Moeilijkheid",
	u"Platinum Mode", //Placeholder English

	u"Bobby Ray Quality",
	u"Good",
	u"Great",
	u"Excellent",
	u"Awesome",

	u"New Inventory does not work in 640x480 screen resolution. Please increase the screen resolution and try again.",
	u"New Inventory does not work from the default 'Data' folder.",

	u"The squad size from the savegame is not supported by the current screen resolution. Please increase the screen resolution and try again.",
	u"Bobby Ray Quantity",// TODO.Translate
};



//MapScreen
STR16		zMarksMapScreenText[] =
{
	u"Kaartniveau",
	u"Je hebt geen militie. Je moet stadsburgers trainen om een stadsmilitie te krijgen.",
	u"Dagelijks Inkomen",
	u"Huurling heeft levensverzekering",
	u"%s is niet moe.",
	u"%s is bezig en kan niet slapen",
	u"%s is te moe, probeer het later nog eens.",
	u"%s is aan het rijden.",
	u"Team kan niet reizen met een slapende huurling.",

	// stuff for contracts	
	u"Je kunt wel het contract betalen, maar je hebt geen geld meer om de levensverzekering van de huurling te betalen.",
	u"%s verzekeringspremie kost %s voor %d extra dag(en). Wil je betalen?",
	u"Inventaris Sector",
	u"Huurling heeft medische kosten.",
	
	// other items	
	u"Medici",		// people acting a field medics and bandaging wounded mercs 
	u"Patiënten", // people who are being bandaged by a medic 
	u"OK", // Continue on with the game after autobandage is complete 
	u"Stop", // Stop autobandaging of patients by medics now 
	u"Sorry. Optie niet mogelijk in deze demo.", // informs player this option/button has been disabled in the demo 
	u"%s heeft geen reparatie-kit.",
	u"%s heeft geen medische kit.",
	u"Er zijn nu niet genoeg mensen die getraind willen worden.",
	u"%s is vol met milities.",
	u"Huurling heeft eindig contract.",
	u"Contract Huurling is niet verzekerd",
	u"Map Overview",		// 24
	// HEADROCK HAM 4: Prompt messages when turning on Mobile Militia Restrictions view.
	u"You currently have no Mobile Militia. Return to this view mode once you've recruited some.",
	u"This view shows where your Mobile Militia can and cannot go. GREY = Mobile Militia refuse to go here. RED = Mobile Militia can go here, but you've told them not to. YELLOW = Mobile Militia can enter this sector, but not leave. GREEN = Mobile Militia can go here freely. Right click a Green/Yellow sector to cycle its behavior.",

	// Flugente: disease texts describing what a map view does TODO.Translate
	u"This view shows in which sectors disease has broken out. The number indicates the mean magnitude of infection per person, the colour indicates how widespread it is. GREY= No disease known of. GREEN to RED = escalating levels of infection.",
};


STR16 pLandMarkInSectorString[] =
{
	u"Team %d is heeft iemand ontdekt in sector %s",
	u"Team %s is heeft iemand ontdekt in sector %s",
};

// confirm the player wants to pay X dollars to build a militia force in town
STR16 pMilitiaConfirmStrings[] =
{
	u"Een stadsmilitie trainen kost $",		// telling player how much it will cost
	u"Uitgave goedkeuren?", // asking player if they wish to pay the amount requested
	u"je kunt dit niet betalen.", // telling the player they can't afford to train this town
	u"Doorgaan met militie trainen %s (%s %d)?", // continue training this town?
	u"Kosten $", // the cost in dollars to train militia
	u"( J/N )",   // abbreviated yes/no
	u"",	// unused
	u"Stadsmilities trainen in %d sectors kost $ %d. %s", // cost to train sveral sectors at once
	u"Je kunt de $%d niet betalen om de stadsmilitie hier te trainen.",
	u"%s heeft een loyaliteit nodig van %d procent om door te gaan met milities trainen.",
	u"Je kunt de militie in %s niet meer trainen.",
	u"You cannot afford the $%d to train mobile militia here.", // HEADROCK HAM 3.6: Mobile Militia		// TODO.Translate
	u"Continue training mobile militia in %s (%s %d)?", // HEADROCK HAM 3.6: Mobile Militia				// TODO.Translate
	u"Training mobile militia in %d sectors will cost $ %d. %s", // HEADROCK HAM 3.6: Mobile Militia	// TODO.Translate
	u"Training a squad of mobile militia will cost $", // HEADROCK HAM 3.6: Mobile Militia				// TODO.Translate
	u"You cannot train more mobile militia because the maximum is reached (%d/%d). You have to %s first in order to train more.", // TODO.Translate
	u"liberate more town sectors", // TODO.Translate
	u"liberate new town sectors", // TODO.Translate
	u"liberate more towns", // TODO.Translate
	u"regain your lost progress", // TODO.Translate
	u"progress further", // TODO.Translate
	u"recruit more rebels", // TODO.Translate
	u"The militia team leader has to inform you that %d fellow have deserted facing enemy in sector %s.", // TODO.Translate
};

//Strings used in the popup box when withdrawing, or depositing money from the $ sign at the bottom of the single merc panel
STR16	gzMoneyWithdrawMessageText[] = 
{
	u"Je kunt maximaal $20.000 in één keer opnemen.",
	u"Weet je zeker dat je %s wil storten op je rekening?",
};

STR16	gzCopyrightText[] = 
{
	u"Copyright (C) 1999 Sir-tech Canada Ltd.  All rights reserved.",
};

//option Text
STR16		zOptionsToggleText[] = 
{
	u"Spraak",
	u"Bevestigingen uit",
	u"Ondertitels",
	u"Wacht bij tekst-dialogen",
	u"Rook Animeren",
	u"Bloedsporen Tonen",
	u"Cursor Niet Bewegen",
	u"Oude Selectiemethode",
	u"Toon reisroute",
	u"Toon Missers",
	u"Bevestiging Real-Time",
	u"Slaap/wakker-berichten",
	u"Metrieke Stelsel",
	u"Huurling Oplichten",
	u"Auto-Cursor naar Huurling",
	u"Auto-Cursor naar Deuren",
	u"Items Oplichten",
	u"Toon Boomtoppen",
	u"Toon Draadmodellen",
	u"Toon 3D Cursor",
	u"Show Chance to Hit on cursor",
	u"GL Burst uses Burst cursor",
	u"Allow Enemy Taunts", // Changed from "Enemies Drop all Items" - SANDRO
	u"High angle Grenade launching",
	u"Allow Real Time Sneaking", // Changed from "Restrict extra Aim Levels" - SANDRO
	u"Space selects next Squad",
	u"Show Item Shadow",
	u"Show Weapon Ranges in Tiles",
	u"Tracer effect for single shot",
	u"Rain noises",
	u"Allow crows",
	u"Show Soldier Tooltips",
	u"Auto save",
	u"Silent Skyrider",
	u"Enhanced Description Box",
	u"Forced Turn Mode",					// add forced turn mode
	u"Stat Progress Bars",					// Show progress towards stat increase		// TODO.Translate
	u"Alternate Strategy-Map Colors",		// Change color scheme of Strategic Map
	u"Alternate bullet graphics",			// Show alternate bullet graphics (tracers) // TODO.Translate
	u"Show Merc Ranks",						// shows mercs ranks		// TODO.Translate
	u"Show Face gear graphics",				// TODO.Translate
	u"Show Face gear icons",
	u"Uit te schakelen Cursor Swap",		// Disable Cursor Swap
	u"Quiet Training",						// Madd: mercs don't say quotes while training // TODO.Translate
	u"Quiet Repairing",						// Madd: mercs don't say quotes while repairing // TODO.Translate
	u"Quiet Doctoring",						// Madd: mercs don't say quotes while doctoring // TODO.Translate
	u"Auto Fast Forward AI Turns",			// Automatic fast forward through AI turns		// TODO.Translate
#ifdef ENABLE_ZOMBIES
	u"Allow Zombies",				// TODO.Translate
#endif
	u"Enable inventory popups",				// the_bob : enable popups for picking items from sector inv	// TODO.Translate
	u"Mark Remaining Hostiles",				// TODO.Translate
	u"Show LBE Content",					// TODO.Translate
	u"Invert mouse wheel",			// TODO.Translate
	u"Formation Movement",					// when multiple mercs are selected, they will try to keep their relative distances	// TODO.Translate
	u"--Cheat Mode Options--",				// TOPTION_CHEAT_MODE_OPTIONS_HEADER,
	u"Force Bobby Ray shipments",			// force all pending Bobby Ray shipments
	u"-----------------",					// TOPTION_CHEAT_MODE_OPTIONS_END
	u"--DEBUG OPTIONS--",					// an example options screen options header (pure text)
	u"Report Miss Offsets",					// Screen messages showing amount and direction of shot deviation.	// TODO.Translate
	u"Reset ALL game options",				// failsafe show/hide option to reset all options
	u"Do you really want to reset?",		// a do once and reset self option (button like effect)
	u"Debug Options in other builds",		// allow debugging in release or mapeditor
	u"DEBUG Render Option group",			// an example option that will show/hide other options
	u"Render Mouse Regions",				// an example of a DEBUG build option
	u"-----------------",					// an example options screen options divider (pure text)

	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"THE_LAST_OPTION",
};

//This is the help text associated with the above toggles.
STR16	zOptionsScreenHelpText[] =
{
	// HEADROCK HAM 4: Added more tooltip text to some toggles, in order to explain them better.

	//speech
	u"Schakel deze optie IN als je de karakter-dialogen wil horen.",

	//Mute Confirmation
	u"Schakelt verbale bevestigingen v.d. karakters in of uit.",

	//Subtitles	
	u"Stelt in of dialoogteksten op het scherm worden getoond.",

	//Key to advance speech
	u"Als ondertitels AANstaan, schakel dit ook in om tijd te hebben de NPC-dialogen te lezen.",

	//Toggle smoke animation
	u"Schakel deze optie uit als rookanimaties het spel vertragen.",

	//Blood n Gore
	u"Schakel deze optie UIT als je bloed aanstootgevend vindt.",

	//Never move my mouse
	u"Schakel deze optie UIT als je wil dat de muis automatisch gepositioneerd wordt bij bevestigingsdialogen.",

	//Old selection method
	u"Schakel deze optie IN als je karakters wil selecteren zoals in de vorige JAGGED ALLIANCE (methode is tegengesteld dus).",

	//Show movement path
	u"Schakel deze optie IN om bewegingspaden te tonen in real-time (schakel het uit en gebruik dan de |S|h|i|f|t-toets om paden te tonen).",

	//show misses
	u"Schakel IN om het spel de plaats van inslag van je kogels te tonen wanneer je \"mist\".",
	
	//Real Time Confirmation
	u"Als INGESCHAKELD, een extra \"veiligheids\"-klik is nodig om in real-time te bewegen.",

	//Sleep/Wake notification
	u"INGESCHAKELD zorgt voor berichten of huurlingen op een \"missie\" slapen of werken.",

	//Use the metric system
	u"Wanneer INGESCHAKELD wordt het metrieke stelsel gebruikt, anders het Imperiale stelsel.",

	//Merc Lighted movement
	u"Wanneer INGESCHAKELD, de huurling verlicht de grond tijdens het lopen. Schakel UIT voor sneller spelen. (|C|t|r|l+|A|l|t+|G)",

	//Smart cursor
	u"Wanneer INGESCHAKELD zullen huurlingen dichtbij de cursor automatisch oplichten.",

	//snap cursor to the door
	u"Wanneer INGESCHAKELD zal de cursor dichtbij een deur automatisch boven de deur gepositioneerd worden.",

	//glow items 
	u"Wanneer INGESCHAKELD lichten items altijd op. (|C|t|r|l+|A|l|t+|I)",

	//toggle tree tops
	u"Wanneer INGESCHAKELD worden Boom|toppen getoond.", 

	//toggle wireframe
	u"Wanneer INGESCHAKELD worden Draadmodellen van niet-zichtbare muren getoond. (|C|t|r|l+|A|l|t+|W)",

	u"Wanneer INGESCHAKELD wordt de cursor in 3D getoond. (|H|o|m|e)",

	// Options for 1.13
	u"When ON, the chance to hit is shown on the cursor.",
	u"When ON, GL burst uses burst cursor.",
	u"When ON, enemies will occasionally comment certain actions.", // Changed from Enemies Drop All Items - SANDRO
	u"When ON, grenade launchers fire grenades at higher angles. (|Q)",
	u"When ON, the turn based mode will not be entered when sneaking unnoticed and seeing an enemy unless pressing |C|t|r|l+|X. (|C|t|r|l+|S|h|i|f|t+|X)", // Changed from Restrict Extra Aim Levels - SANDRO
	u"When ON, |S|p|a|c|e selects next squad automatically.",
	u"When ON, item shadows will be shown.",
	u"When ON, weapon ranges will be shown in tiles.",
	u"When ON, tracer effect will be shown for single shots.",
	u"When ON, you will hear rain noises when it is raining.",
	u"When ON, the crows are present in game.",
	u"When ON, a tooltip window is shown when pressing |A|l|t and hovering cursor over an enemy.",
	u"When ON, game will be saved in 2 alternate save slots after each players turn.",
	u"When ON, Skyrider will not talk anymore.",
	u"When ON, enhanced descriptions will be shown for items and weapons.",
	u"When ON and enemy present, Turn Base mode persists untill sector is free (|C|t|r|l+|T).",	// add forced turn mode
	u"When ON, shows character progress towards gaining levels.",	// TODO.Translate
	u"When ON, the Strategic Map will be colored differently based on exploration.",
	u"When ON, alternate bullet graphics will be shown when you shoot.", // TODO.Translate
	u"When ON, ranks will be displayed before merc names in the strategic view.",		// TODO.Translate
	u"When ON, you will see the equipped face gear on the merc portraits.",	// TODO.Translate
	u"When ON, you will see icons for the equipped face gear on the merc portraits in the lower right corner.",
	u"Wanneer ingeschakeld, zal de cursor niet te schakelen tussen uitwisseling positie en andere acties. Druk op |x om snelle uitwisseling te starten.",
	u"When ON, mercs will not report progress during training.", // TODO.Translate
	u"When ON, mercs will not report progress during repairing.",	// TODO.Translate
	u"When ON, mercs will not report progress during doctoring.",	// TODO.Translate
	u"When ON, AI turns will be much faster.",		// TODO.Translate

#ifdef ENABLE_ZOMBIES
	u"When ON, zombies will spawn. Beware!",							// allow zombies	// TODO.Translate
#endif
	u"When ON, enables popup boxes that appear when you left click on empty merc inventory slots while viewing sector inventory in mapscreen.",	// TODO.Translate
	u"When ON, approximate locations of the last enemies in the sector are highlighted.",  // TODO.Translate
	u"When ON, show the contents of an LBE item, otherwise show the regular NAS interface.", // TODO.Translate
	u"When ON, inverts mouse wheel directions.",		// TODO.Translate
	u"When ON and multiple mercs are selected, they will try to keep their relative distances while moving. (|G)",	// TODO.Translate
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_HEADER",
	u"Force all pending Bobby Ray shipments",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_END",
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_HEADER",			// an example options screen options header (pure text)
	u"|H|A|M |4 |D|e|b|u|g: When ON, will report the distance each bullet deviates from the\ncenter of the target, taking all NCTH factors into account.",
	u"Click me to fix corrupt game settings",							// failsafe show/hide option to reset all options
	u"Click me to fix corrupt game settings",							// a do once and reset self option (button like effect)
	u"Allows debug options in release or mapeditor builds",				// allow debugging in release or mapeditor
	u"Toggle to display debugging render options",						// an example option that will show/hide other options
	u"Attempts to display slash-rects around mouse regions",			// an example of a DEBUG build option
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_END",				// an example options screen options divider (pure text)


	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"TOPTION_LAST_OPTION",
};


STR16	gzGIOScreenText[] =
{
	u"SPEL-INSTELLINGEN",
#ifdef JA2UB
	u"Random Manuel texts ",
	u"Off",
	u"On",
#else
	u"Speelstijl",
	u"Realistisch",
	u"SF",
#endif	
	u"Platinum", //Placeholder English
	u"Wapenopties",
	u"Extra wapens",
	u"Normaal",
	u"Moeilijksheidsgraad",
	u"Beginneling",
	u"Ervaren",
	u"Expert",
	u"INSANE",
	u"Start",	// TODO.Translate
	u"Stop",
	u"Extra Moeilijk",
	u"Save Anytime",
	u"Iron Man",
	u"Niet mogelijk bij Demo",
	u"Bobby Ray Quality",
	u"Good",
	u"Great",
	u"Excellent",
	u"Awesome",
	u"Inventory / Attachments",	// TODO.Translate
	u"NOT USED",
	u"NOT USED",
	u"Load MP Game",
	u"INITIAL GAME SETTINGS (Only the server settings take effect)",
	// Added by SANDRO
	u"Skill Traits",
	u"Old",
	u"New",
	u"Max IMP Characters",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"Enemies Drop All Items",
	u"Off",
	u"On",
#ifdef JA2UB
	u"Tex and John",
	u"Random",
	u"All",
#else
	u"Number of Terrorists",
	u"Random",
	u"All",
#endif	
	u"Secret Weapon Caches",
	u"Random",
	u"All",
	u"Progress Speed of Item Choices",
	u"Very Slow",
	u"Slow",
	u"Normal",
	u"Fast",
	u"Very Fast",

	// TODO.Translate
	u"Old / Old",
	u"New / Old",
	u"New / New",

	// TODO.Translate
	// Squad Size
	u"Max. Squad Size",
	u"6",
	u"8",
	u"10",
	//L"Faster Bobby Ray Shipments",
	u"Inventory Manipulation Costs AP",
	
	u"New Chance to Hit System",
	u"Improved Interrupt System",
	u"Merc Story Backgrounds", // TODO.Translate
	u"Food System",// TODO.Translate
	u"Bobby Ray Quantity",// TODO.Translate

	// anv: extra iron man modes
	u"Soft Iron Man",	// TODO.Translate
	u"Extreme Iron Man",	// TODO.Translate
};

STR16	gzMPJScreenText[] =
{
	u"MULTIPLAYER",
	u"Join",
	u"Host",
	u"Cancel",
	u"Refresh",
	u"Player Name",
	u"Server IP",
	u"Port",
	u"Server Name",
	u"# Plrs",
	u"Version",
	u"Game Type",
	u"Ping",
	u"You must enter a player name.",
	u"You must enter a valid server IP address. For example: 84.114.195.239",
	u"You must enter a valid Server Port between 1 and 65535.",
};

// TODO.Translate
STR16 gzMPJHelpText[] =
{
	u"Visit http://webchat.quakenet.org/?channels=ja2-multiplayer to find other players.",
	u"You can press 'y' to open the ingame chat window, after you have been connected to the server.",	// TODO.Translate

	u"HOST",
	u"Enter '127.0.0.1' for the IP and the Port number should be greater than 60000.",
	u"Be sure that the Port (UDP, TCP) is forwarded on your Router. For more information see: http://portforward.com",
	u"You have to send (via IRC, ICQ, etc) your external IP (http://www.whatismyip.com) and the Port number to the other players.",
	u"Click on 'Host' to host a new Multiplayer Game.",
	
	u"JOIN",
	u"The host has to send (via IRC, ICQ, etc) you the external IP and the Port number.",
	u"Enter the external IP and the Port number from the host.",
	u"Click on 'Join' to join an already hosted Multiplayer Game.",
};

// TODO.Translate
STR16	gzMPHScreenText[] =
{
	u"HOST GAME",
	u"Start",
	u"Cancel",
	u"Server Name",
	u"Game Type",
	u"Deathmatch",
	u"Team-Deathmatch",
	u"Co-Operative",
	u"Maximum Players",
	u"Maximum Mercs",
	u"Merc Selection",
	u"Merc Hiring",
	u"Hired by Player",
	u"Starting Cash",
	u"Allow Hiring Same Merc",
	u"Report Hired Mercs",
	u"Bobby Rays",
	u"Sector Starting Edge",
	u"You must enter a server name",
	u"",
	u"",
	u"Starting Time",
	u"",
	u"",
	u"Weapon Damage",
	u"",
	u"Timed Turns",
	u"",
	u"Enable Civilians in CO-OP",
	u"",
	u"Maximum Enemies in CO-OP",
	u"Synchronize Game Directory",
	u"MP Sync. Directory",
	u"You must enter a file transfer directory.",
	u"(Use '/' instead of '\\' for directory delimiters.)",
	u"The specified synchronisation directory does not exist.",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	// Max. Enemies / Report Hired Merc / Enable Civs in CO-OP
	u"Yes",
	u"No",
	// Starting Time
	u"Morning",
	u"Afternoon",
	u"Night",
	// Starting Cash
	u"Low",
	u"Medium",
	u"Heigh",
	u"Unlimited",
	// Time Turns
	u"Never",
	u"Slow",
	u"Medium",
	u"Fast",
	// Weapon Damage
	u"Very low",
	u"Low",
	u"Normal",
	// Merc Hire
	u"Random",
	u"Normal",
	// Sector Edge
	u"Random",
	u"Selectable",
	// Bobby Ray / Hire same merc
	u"Disable",
	u"Allow",
};

STR16 pDeliveryLocationStrings[] =
{
	u"Austin",			//Austin, Texas, USA	
	u"Baghdad",			//Baghdad, Iraq (Suddam Hussein's home)
	u"Drassen",			//The main place in JA2 that you can receive items.  The other towns are dummy names...
	u"Hong Kong",		//Hong Kong, Hong Kong
	u"Beirut",			//Beirut, Lebanon	(Middle East)
	u"London",			//London, England
	u"Los Angeles",	//Los Angeles, California, USA (SW corner of USA)
	u"Meduna",			//Meduna -- the other airport in JA2 that you can receive items.
	u"Metavira",		//The island of Metavira was the fictional location used by JA1
	u"Miami",				//Miami, Florida, USA (SE corner of USA)
	u"Moscow",			//Moscow, USSR
	u"New York",		//New York, New York, USA
	u"Ottawa",			//Ottawa, Ontario, Canada -- where JA2 was made!
	u"Paris",				//Paris, France
	u"Tripoli",			//Tripoli, Libya (eastern Mediterranean)
	u"Tokyo",				//Tokyo, Japan
	u"Vancouver",		//Vancouver, British Columbia, Canada (west coast near US border)
};

STR16 pSkillAtZeroWarning[] =
{ //This string is used in the IMP character generation.  It is possible to select 0 ability
	//in a skill meaning you can't use it.  This text is confirmation to the player.
	u"Are you sure? A value of zero means NO ability in this skill.",
};

STR16 pIMPBeginScreenStrings[] =
{
	u"( 8 Karakters Max )",
};

STR16 pIMPFinishButtonText[ 1 ]=
{
	u"Analiseren",
};

STR16 pIMPFinishStrings[ ]=
{
	u"Bedankt, %s", //%s is the name of the merc
};

// the strings for imp voices screen
STR16 pIMPVoicesStrings[] =
{
	u"Stem", 
};

STR16 pDepartedMercPortraitStrings[ ]=
{
	u"Gedood tijdens gevecht",
	u"Ontslagen",
	u"Anders",
};

// title for program
STR16 pPersTitleText[] =
{
	u"Personeelsmanager",
};

// paused game strings
STR16 pPausedGameText[] =
{
	u"Spel Gepauzeerd",
	u"Doorgaan (|P|a|u|s|e)",
	u"Pauze Spel (|P|a|u|s|e)",
};


STR16 pMessageStrings[] =
{
	u"Spel verlaten?",
	u"OK",
	u"JA",
	u"NEE",
	u"STOPPEN",
	u"WEER AANNEMEN",
	u"LEUGEN",
	u"Geen beschrijving", //Save slots that don't have a description.
	u"Spel opgeslagen.",
	u"Spel opgeslagen.",
	u"SnelBewaren", //The name of the quicksave file (filename, text reference)
	u"SaveGame",	//The name of the normal savegame file, such as SaveGame01, SaveGame02, etc.
	u"sav",				//The 3 character dos extension (represents sav)
	u"..\\SavedGames", //The name of the directory where games are saved.
	u"Dag",
	u"Huurl",
	u"Leeg Slot",		//An empty save game slot
	u"Demo",			//Demo of JA2
	u"Debug",			//State of development of a project (JA2) that is a debug build
	u"Release",			//Release build for JA2
	u"rpm",				//Abbreviation for Rounds per minute -- the potential # of bullets fired in a minute.
	u"min",				//Abbreviation for minute.
	u"m",					//One character abbreviation for meter (metric distance measurement unit).
	u"rnds",				//Abbreviation for rounds (# of bullets)
	u"kg",					//Abbreviation for kilogram (metric weight measurement unit)
	u"lb",					//Abbreviation for pounds (Imperial weight measurement unit)
	u"Home",				//Home as in homepage on the internet.
	u"USD",					//Abbreviation to US dollars
	u"nvt",					//Lowercase acronym for not applicable.
	u"Intussen",		//Meanwhile
	u"%s is gearriveerd in sector %s%s", //Name/Squad has arrived in sector A9.  Order must not change without notifying
																		//SirTech
	u"Versie",
	u"Leeg SnelBewaarSlot",
	u"Dit slot is gereserveerd voor SnelBewaren tijdens tactische en kaartoverzichten m.b.v. ALT+S.",
	u"Geopend",
	u"Gesloten",
	u"Schijfruimte raakt op. Er is slects %s MB vrij en Jagged Alliance 2 v1.13 heeft %s MB nodig.",
	u"%s ingehuurd van AIM",
	u"%s heeft %s gevangen.",		//'Merc name' has caught 'item' -- let SirTech know if name comes after item.
	u"%s heeft de drug genomen.",		//'Merc name' has taken the drug
	u"%s heeft geen medische kennis",	//'Merc name' has no medical skill.

	//CDRom errors (such as ejecting CD while attempting to read the CD)
	u"De integriteit van het spel is aangetast.",
	u"FOUT: CD-ROM geopend",

	//When firing heavier weapons in close quarters, you may not have enough room to do so.
	u"Er is geen plaats om vanaf hier te schieten.",
	
	//Can't change stance due to objects in the way...
	u"Kan op dit moment geen standpunt wisselen.",

	//Simple text indications that appear in the game, when the merc can do one of these things.
	u"Drop",
	u"Gooi",
	u"Geef",

	u"%s gegeven aan %s.",	//"Item" passed to "merc".  Please try to keep the item %s before the merc %s, otherwise,
											 //must notify SirTech.
	u"Geen plaats om %s aan %s te geven.",	//pass "item" to "merc".  Same instructions as above.

	//A list of attachments appear after the items.  Ex:  Kevlar vest ( Ceramic Plate 'Attached )'
	u" eraan vastgemaakt )",

	//Cheat modes
	u"Vals spel niveau EEN",
	u"Vals spel niveau TWEE",

	//Toggling various stealth modes
	u"Team op sluipmodus.",
	u"Team niet op sluipmodus.",
	u"%s op sluipmodus.",
	u"%s niet op sluipmodus.",

	//Wireframes are shown through buildings to reveal doors and windows that can't otherwise be seen in 
	//an isometric engine.  You can toggle this mode freely in the game.
	u"Extra Draadmodellen Aan",
	u"Extra Draadmodellen Uit",

	//These are used in the cheat modes for changing levels in the game.  Going from a basement level to
	//an upper level, etc.  
	u"Kan niet naar boven vanaf dit niveau...",
	u"Er zijn geen lagere niveaus...",
	u"Betreden basisniveau %d...",
	u"Verlaten basisniveau...",

	u"'s",		// used in the shop keeper inteface to mark the ownership of the item eg Red's gun
	u"Volgmodus UIT.",
	u"Volgmodus AAN.",
	u"3D Cursor UIT.",
	u"3D Cursor AAN.",
	u"Team %d actief.",
	u"Je kunt %s's dagelijkse salaris van %s niet betalen",	//first %s is the mercs name, the seconds is a string containing the salary
	u"Overslaan",
	u"%s kan niet alleen weggaan.",
	u"Een spel is bewaard onder de naam SaveGame249.sav. Indien nodig, hernoem het naar SaveGame10 zodat je het kan aanroepen in het Laden-scherm.",
	u"%s dronk wat %s",
	u"Een pakket is in Drassen gearriveerd.",
	u"%s zou moeten arriveren op het aangewezen punt (sector %s) op dag %d, om ongeveer %s.",
	u"Geschiedenisverslag bijgewerkt.",
	u"Grenade Bursts use Targeting Cursor (Spread fire enabled)",
	u"Grenade Bursts use Trajectory Cursor (Spread fire disabled)",
	u"Enabled Soldier Tooltips", // Changed from Drop All On - SANDRO
	u"Disabled Soldier Tooltips", 	// 80	// Changed from Drop All Off - SANDRO
	u"Granade Launchers fire at standard angles",
	u"Grenade Launchers fire at higher angles",
	// forced turn mode strings
    u"Forced Turn Mode",
	u"Normal turn mode",
	u"Exit combat mode",
	u"Forced Turn Mode Active, Entering Combat",
	u"Spel succesvol bewaard in de Einde Beurt Auto Bewaar Slot.",
	u"..\\SavedGames\\MP_SavedGames", //The name of the directory where games are saved.
	u"Client",

	// TODO.Translate
	u"You cannot use the Old Inventory and the New Attachment System at the same time.",
	
	// TODO.Translate
	u"Auto Save #", //91		// Text des Auto Saves im Load Screen mit ID
	u"This Slot is reserved for Auto Saves, which can be enabled/disabled (AUTO_SAVE_EVERY_N_HOURS) in the ja2_options.ini.", //92	// The text, when the user clicks on the save screen on an auto save
	u"Empty Auto Save Slot #", //93	// The text, when the auto save slot (1 - 5) is empty (not saved yet)
	u"AutoSaveGame",		// 94	// The filename of the auto save, such as AutoSaveGame01 - AutoSaveGame05
	u"End-Turn Save #",	// 95	// The text for the tactical end turn auto save
	u"Saving Auto Save #",	// 96	// The message box, when doing auto save
	u"Saving",	// 97	// The message box, when doing end turn auto save
	u"Empty End-Turn Save Slot #",	// 98	// The message box, when doing auto save
	u"This Slot is reserved for Tactical End-Turn Saves, which can be enabled/disabled in the Option Screen.", //99	// The text, when the user clicks on the save screen on an auto save
	// Mouse tooltips
	u"QuickSave.sav",	// 100
	u"AutoSaveGame%02d.sav",	// 101
	u"Auto%02d.sav",	// 102
	u"SaveGame%02d.sav", //103
	// Lock / release mouse in windowed mode (window boundary)			// TODO.Translate
	u"Lock mouse cursor within game window boundary.",			// 104
	u"Release mouse cursor from game window boundary.",			// 105
	u"Move in Formation ON",	// TODO.Translate
	u"Move in Formation OFF",
	u"Artificial Merc Light ON",	// TODO.Translate
	u"Artificial Merc Light OFF",
};


CHAR16 ItemPickupHelpPopup[][40] =
{
	u"OK",
	u"Scroll Omhoog",
	u"Selecteer Alles",
	u"Scroll Omlaag",
	u"Stop",
};

STR16 pDoctorWarningString[] =
{
	u"%s is niet dichtbij genoeg om te worden genezen.",
	u"Je medici waren niet in staat om iedereen te verbinden.",
};

// TODO.Translate
STR16 pMilitiaButtonsHelpText[] =
{
	u"Unassign (|R|i|g|h|t |C|l|i|c|k)\nAssign (|L|e|f|t |C|l|i|c|k)\nGreen Troops", // button help text informing player they can pick up or drop militia with this button
	u"Unassign (|R|i|g|h|t |C|l|i|c|k)\nAssign (|L|e|f|t |C|l|i|c|k)\nRegular Troops",
	u"Unassign (|R|i|g|h|t |C|l|i|c|k)\nAssign (|L|e|f|t |C|l|i|c|k)\nVeteran Troops",
	u"Distribute available militia equally among all sectors",
};

STR16 pMapScreenJustStartedHelpText[] =
{
	u"Ga naar AIM en huur wat huurlingen in ( *Hint* dat kan bij Laptop )",
#ifdef JA2UB
	u"Als je klaar bent om naar Tracona te gaan, klik dan op TijdVersneller onder rechts op het scherm.",	// to inform the player to hit time compression to get the game underway
#else
	u"Als je klaar bent om naar Arulco te gaan, klik dan op TijdVersneller onder rechts op het scherm.",	// to inform the player to hit time compression to get the game underway
#endif
};

STR16 pAntiHackerString[] = 
{
	u"Fout. Bestanden missen of zijn beschadigd. Spel wordt beëindigd.",
};


STR16 gzLaptopHelpText[] =
{
	//Buttons:
	u"Lees E-mail",
	u"Bekijk web-pagina's",
	u"Bekijk bestanden en e-mail attachments",
	u"Lees verslag van gebeurtenissen",
	u"Bekijk team-info",
	u"Bekijk financieel overzicht",
	u"Sluit laptop",

	//Bottom task bar icons (if they exist):
	u"Je hebt nieuwe berichten",
	u"Je hebt nieuwe bestanden",

	//Bookmarks:
	u"Association of International Mercenaries",
	u"Bobby Ray's online weapon mail order",
	u"Institute of Mercenary Profiling",
	u"More Economic Recruiting Center",
	u"McGillicutty's Mortuarium",
	u"United Floral Service",
	u"Verzekeringsagenten voor A.I.M. contracten",
	//New Bookmarks
	u"",
	u"Encyclopedia",
	u"Briefing Room",
	u"Campaign History",	// TODO.Translate
	u"Mercenaries Love or Dislike You",	// TODO.Translate
	u"World Health Organization",
	u"Kerberus - Excellence In Security",
};


STR16 gzHelpScreenText[] =
{
	u"Verlaat help-scherm",	
};

STR16 gzNonPersistantPBIText[] =
{
	u"Er is een gevecht gaande. Je kan alleen terugtrekken m.b.v. het tactische scherm.",
	u"B|etreedt sector om door te gaan met het huidige gevecht.",
	u"Los huidige gevecht |automatisch op.",
	u"Gevecht kan niet automatisch opgelost worden als je de aanvaller bent.",
	u"Gevecht kan niet automatisch opgelost worden als je in een hinderlaag ligt.",
	u"Gevecht kan niet automatisch opgelost worden als je vecht met beesten in de mijnen.",
	u"Gevecht kan niet automatisch opgelost worden als er vijandige burgers zijn.",
	u"Gevecht kan niet automatisch opgelost worden als er nog bloodcats zijn.",
	u"GEVECHT GAANDE",
	u"je kan je op dit moment niet terugtrekken.",
};

STR16 gzMiscString[] =
{
	u"Je militie vecht door zonder hulp van je huurlingen...",
	u"Het voertuig heeft geen brandstof meer nodig.",
	u"De brandstoftank is voor %d%% gevuld.",
	u"Het leger van Deidranna heeft totale controle verkregen over %s.",
	u"Je hebt een tankplaats verloren.",
};

STR16	gzIntroScreen[] = 
{
	u"Kan intro video niet vinden",
};

// These strings are combined with a merc name, a volume string (from pNoiseVolStr),
// and a direction (either "above", "below", or a string from pDirectionStr) to 
// report a noise.
// e.g. "Sidney hears a loud sound of MOVEMENT coming from the SOUTH." 
STR16 pNewNoiseStr[] =
{
	u"%s hoort een %s geluid uit %s.",
	u"%s hoort een %s geluid van BEWEGING uit %s.",
	u"%s hoort een %s KRAKEND geluid uit %s.",
	u"%s hoort een %s SPETTEREND geluid uit %s.",
	u"%s hoort een %s INSLAG uit %s.",
	u"%s hears a %s GUNFIRE coming from %s.", // anv: without this, all further noise notifications were off by 1!		// TODO.Translate
	u"%s hoort een %s EXPLOSIE naar %s.",
	u"%s hoort een %s SCHREEUW naar %s.",
	u"%s hoort een %s INSLAG naar %s.",
	u"%s hoort een %s INSLAG naar %s.",
	u"%s hoort een %s VERSPLINTEREN uit %s.",
	u"%s hoort een %s KLAP uit %s.",
	u"",											 // anv: placeholder for silent alarm		// TODO.Translate
	u"%s hears someone's %s VOICE coming from %s.", // anv: report enemy taunt to player		// TODO.Translate
};

// TODO.Translate
STR16 pTauntUnknownVoice[] =
{
	u"Unknown Voice",
};

STR16 wMapScreenSortButtonHelpText[] =
{
	u"Sorteer op Naam (|F|1)",
	u"Sorteer op Taak (|F|2)",
	u"Sorteer op Slaapstatus (|F|3)",
	u"Sorteer op locatie (|F|4)",
	u"Sorteer op Bestemming (|F|5)",
	u"Sorteer op Vertrektijd (|F|6)",
};



STR16		BrokenLinkText[] = 
{
	u"Fout 404",
	u"Site niet gevonden.",
};


STR16 gzBobbyRShipmentText[] = 
{
	u"Recentelijke ladingen",
	u"Order #",
	u"Aantal Items",
	u"Besteld op",
};


STR16	gzCreditNames[]=
{
	u"Chris Camfield",
	u"Shaun Lyng",
	u"Kris Märnes",
	u"Ian Currie",
	u"Linda Currie",
	u"Eric \"WTF\" Cheng",
	u"Lynn Holowka",
	u"Norman \"NRG\" Olsen",
	u"George Brooks",
	u"Andrew Stacey",
	u"Scot Loving",
	u"Andrew \"Big Cheese\" Emmons",
	u"Dave \"The Feral\" French",
	u"Alex Meduna",
	u"Joey \"Joeker\" Whelan",
};


STR16	gzCreditNameTitle[]=
{
	u"Spel Programmeur", 					// Chris Camfield "Game Internals Programmer" 
	u"Co-ontwerper/Schrijver",				// Shaun Lyng "Co-designer/Writer" 
	u"Strategische Systemen & Programmeur",		//Kris Marnes "Strategic Systems & Editor Programmer" 
	u"Producer/Co-ontwerper",				// Ian Currie "Producer/Co-designer" 
	u"Co-ontwerper/Kaartontwerp",				// Linda Currie "Co-designer/Map Designer" 
	u"Artiest",							// Eric \"WTF\" Cheng "Artist" 
	u"Beta Coördinator, Ondersteuning",			// Lynn Holowka
	u"Artiest Extraordinaire",				// Norman \"NRG\" Olsen
	u"Geluidsgoeroe",						// George Brooks
	u"Schermontwerp/Artiest",				// Andrew Stacey
	u"Hoofd-Artiest/Animator",				// Scot Loving
	u"Hoofd-Programmeur",					// Andrew \"Big Cheese Doddle\" Emmons
	u"Programmeur",							// Dave French
	u"Strategische Systemen & Spelbalans Programmeur",	// Alex Meduna
	u"Portret-Artiest",						// Joey \"Joeker\" Whelan",
};

STR16	gzCreditNameFunny[]=
{
	u"", 																			// Chris Camfield
	u"(leert nog steeds interpunctie)",			// Shaun Lyng
	u"(\"Het is klaar. Ben er mee bezig\")",		//Kris \"The Cow Rape Man\" Marnes
	u"(wordt veel te oud voor dit)",			// Ian Currie
	u"(en werkt aan Wizardry 8)",				// Linda Currie
	u"(moets onder bedreiging ook QA doen)",		// Eric \"WTF\" Cheng
	u"(Verliet ons voor CFSA - dus...)",		// Lynn Holowka
	u"",								// Norman \"NRG\" Olsen
	u"",								// George Brooks
	u"(Dead Head en jazz liefhebber)",			// Andrew Stacey
	u"(in het echt heet hij Robert)",			// Scot Loving
	u"(de enige verantwoordelijke persoon)",		// Andrew \"Big Cheese Doddle\" Emmons
	u"(kan nu weer motorcrossen)",			// Dave French
	u"(gestolen van Wizardry 8)",				// Alex Meduna
	u"(deed items en schermen-laden ook!)",		// Joey \"Joeker\" Whelan",
};

STR16 sRepairsDoneString[] =
{
	u"%s is klaar met reparatie van eigen items",
	u"%s is klaar met reparatie van ieders wapens en bepantering",
	u"%s is klaar met reparatie van ieders uitrusting",
	u"%s finished repairing everyone's large carried items",
	u"%s finished repairing everyone's medium carried items",
	u"%s finished repairing everyone's small carried items",
	u"%s finished repairing everyone's LBE gear",
};

STR16 zGioDifConfirmText[]=
{
	u"Je hebt de NOVICE-modus geselecteerd. Deze instelling is geschikt voor diegenen die Jagged Alliance voor de eerste keer spelen, voor diegenen die nog niet zo bekend zijn met strategy games, of voor diegenen die kortere gevechten in de game willen hebben.", //Je keuze beïnvloedt dingen in het hele verloop van de game, dus weet wat je doet. Weet je zeker dat je in de Novice-modus wilt spelen?",
	u"Je hebt de EXPERIENCED-modus geselecteerd. Deze instelling is geschikt voor diegenen die al bekend zijn met Jagged Alliance of dergelijke games. Je keuze beïnvloedt dingen in het hele verloop van de game, dus weet wat je doet. Weet je zeker dat je in de Experienced-modus wilt spelen ?",
	u"Je hebt de EXPERT-modus geselecteerd. We hebben je gewaarschuwd. Geef ons niet de schuld als je in een kist terugkomt. Je keuze beïnvloedt dingen in het hele verloop van de game, dus weet wat je doet. Weet je zeker dat je in de Expert-modus wilt spelen?",
	u"You have chosen INSANE mode. WARNING: Don't blame us if you get shipped back in little pieces... Deidranna WILL kick your ass.  Hard.  Your choice will affect things throughout the entire course of the game, so choose wisely. Are you sure you want to play in INSANE mode?",
};

STR16 gzLateLocalizedString[] =
{
	u"%S laadscherm-data niet gevonden...",

	//1-5
	u"De robot kan de sector niet verlaten als niemand de besturing gebruikt.",

	//This message comes up if you have pending bombs waiting to explode in tactical.
	u"Je kan de tijd niet versnellen, Wacht op het vuurwerk!",

	//'Name' refuses to move.
	u"%s weigert zich te verplaatsen.",

	//%s a merc name
	u"%s heeft niet genoeg energie om standpunt te wisselen.",

	//A message that pops up when a vehicle runs out of gas.
	u"%s heeft geen brandstof en is gestrand in %c%d.",

	//6-10

	// the following two strings are combined with the pNewNoise[] strings above to report noises
	// heard above or below the merc
	u"boven",
	u"onder",

	//The following strings are used in autoresolve for autobandaging related feedback.
	u"Niemand van je huurlingen heeft medische kennis.",
	u"Er zijn geen medische hulpmiddelen om mensen te verbinden.",
	u"Er waren niet genoeg medische hulpmiddelen om iedereen te verbinden.",
	u"Geen enkele huurling heeft medische hulp nodig.",
	u"Verbindt huurlingen automatisch.",
	u"Al je huurlingen zijn verbonden.",

	//14
#ifdef JA2UB
	u"Tracona",
#else
	u"Arulco",
#endif
	u"(dak)",

	u"Gezondheid: %d/%d",

	//In autoresolve if there were 5 mercs fighting 8 enemies the text would be "5 vs. 8" 
	//"vs." is the abbreviation of versus.
	u"%d vs. %d",
	
	u"%s is vol!",  //(ex "The ice cream truck is full")

	u"%s heeft geen eerste hulp nodig, maar échte medische hulp of iets dergelijks.",

	//20
	//Happens when you get shot in the legs, and you fall down.
	u"%s is geraakt in het been en valt om!",
	//Name can't speak right now.
	u"%s kan nu niet praten.",

	//22-24 plural versions 
	u"%d groene milities zijn gepromoveerd tot veteranenmilitie.",
	u"%d groene milities zijn gepromoveerd tot reguliere militie.",
	u"%d reguliere milities zijn gepromoveerd tot veteranenmilitie.",

	//25
	u"Schakelaar",

	//26
	//Name has gone psycho -- when the game forces the player into burstmode (certain unstable characters)
	u"%s wordt gek!",

	//27-28
	//Messages why a player can't time compress.
	u"Het is nu onveilig om de tijd te versnellen omdat je huurlingen hebt in sector %s.",
	u"Het is nu onveilig om de tijd te versnellen als er huurlingen zijn in de mijnen met beesten.",

	//29-31 singular versions 
	u"1 groene militie is gepromoveerd tot veteranenmilitie.",
	u"1 groene militie is gepromoveerd tot reguliere militie.",
	u"1 reguliere militie is gepromoveerd tot veteranenmilitie.",

	//32-34
	u"%s zegt helemaal niets.",
	u"Naar oppervlakte reizen?",
	u"(Team %d)",

	//35
	//Ex: "Red has repaired Scope's MP5K".  Careful to maintain the proper order (Red before Scope, Scope before MP5K)
	u"%s heeft %s's %s gerepareerd",

	//36
	u"BLOODCAT",

	//37-38 "Name trips and falls" 
	u"%s ups en downs",
	u"Dit item kan vanaf hier niet opgepakt worden.",

	//39
	u"Geen enkele huurling van je is in staat om te vechten. De militie zal zelf tegen de beesten vechten.",

	//40-43
	//%s is the name of merc.
	u"%s heeft geen medische kits meer!",
	u"%s heeft geen medische kennis om iemand te verzorgen!",
	u"%s heeft geen gereedschapkits meer!",
	u"%s heeft geen technische kennis om iets te repareren!",

	//44-45
	u"Reparatietijd",
	u"%s kan deze persoon niet zien.",

	//46-48
	u"%s's pistoolloopverlenger valt eraf!",
	u"No more than %d militia trainers are permitted in this sector.",		// TODO.Translate
	u"Zeker weten?",

	//49-50
	u"Tijdversneller",
	u"De tank van het voertuig is nu vol.",

	//51-52 Fast help text in mapscreen.
	u"Doorgaan met Tijdversnelling (|S|p|a|c|e)",
	u"Stop Tijdversnelling (|E|s|c)",

	//53-54 "Magic has unjammed the Glock 18" or "Magic has unjammed Raven's H&K G11" 
	u"%s heeft de %s gedeblokkeerd",
	u"%s heeft %s's %s gedeblokkeerd",

	//55 
	u"Kan tijd niet versneller tijdens bekijken van sector inventaris.",

	u"Kan de Jagged Alliance 2 v1.13 SPEL CD niet vinden. Programma wordt afgesloten.",

	u"Items succesvol gecombineerd.",
	
	//58
	//Displayed with the version information when cheats are enabled.
	u"Huidig/Max Voortgang: %d%%/%d%%",

	u"John en Mary escorteren?",

	//60	
	u"Schakelaar geactiveerd.",

	u"%s's armour attachment has been smashed!",
	u"%s fires %d more rounds than intended!",
	u"%s fires one more round than intended!",

	u"You need to close the item description box first!",	// TODO.Translate

	u"Cannot compress time - hostile civilians and/or bloodcats are in this sector.", // 65	// TODO.Translate
};

STR16 gzCWStrings[] = 
{
	u"Call reinforcements to %s from adjacent sectors?",		// TODO.Translate
};

// WANNE: Tooltips
STR16 gzTooltipStrings[] =
{
	// Debug info
	u"%s|Location: %d\n",
	u"%s|Brightness: %d / %d\n",
	u"%s|Range to |Target: %d\n",
	u"%s|I|D: %d\n",
	u"%s|Orders: %d\n",
	u"%s|Attitude: %d\n",
	u"%s|Current |A|Ps: %d\n",
	u"%s|Current |Health: %d\n",
	u"%s|Current |Breath: %d\n",	// TODO.Translate
	u"%s|Current |Morale: %d\n",
	u"%s|Current |S|hock: %d\n",// TODO.Translate
	u"%s|Current |S|uppression Points: %d\n",// TODO.Translate
	// Full info
	u"%s|Helmet: %s\n",
	u"%s|Vest: %s\n",
	u"%s|Leggings: %s\n",
	// Limited, Basic
	u"|Armor: ",
	u"Helmet",
	u"Vest",
	u"Leggings",
	u"worn",
	u"no Armor",
	u"%s|N|V|G: %s\n",
	u"no NVG",
	u"%s|Gas |Mask: %s\n",
	u"no Gas Mask",
	u"%s|Head |Position |1: %s\n",
	u"%s|Head |Position |2: %s\n",
	u"\n(in Backpack) ",
	u"%s|Weapon: %s ",
	u"no Weapon",
	u"Handgun",
	u"SMG",
	u"Rifle",
	u"MG",
	u"Shotgun",
	u"Knife",
	u"Heavy Weapon",
	u"no Helmet",
	u"no Vest",
	u"no Leggings",
	u"|Armor: %s\n", 
	 // Added - SANDRO
	u"%s|Skill 1: %s\n",
	u"%s|Skill 2: %s\n", 
	u"%s|Skill 3: %s\n",
    // Additional suppression effects - sevenfm	//  TODO.Translate
    u"%s|A|Ps lost due to |S|uppression: %d\n",
    u"%s|Suppression |Tolerance: %d\n",
    u"%s|Effective |S|hock |Level: %d\n",
    u"%s|A|I |Morale: %d\n",
};

STR16 New113Message[] =
{
	u"Storm started.",
	u"Storm ended.",
	u"Rain started.",
	u"Rain ended.",
	u"Watch out for snipers...",
	u"Suppression fire!",	
	u"BRST",
	u"AUTO",
	u"GL",
	u"GL BRST",
	u"GL AUTO",
	u"UB",
	u"UBRST",
	u"UAUTO",
	u"BAYONET",
	u"Sniper!",
	u"Unable to split money due to having an item on your cursor.",
	u"Arrival of new recruits is being rerouted to sector %s, as scheduled drop-off point of sector %s is enemy occupied.",
	u"Geschrapt punt",
	u"Schrapte alle punten van dit type",
	u"Verkocht punt",
	u"Verkocht alle punten van dit type",
	u"You should check your goggles",
	// Real Time Mode messages
	u"In combat already",
	u"No enemies in sight",
	u"Real-time sneaking OFF",
	u"Real-time sneaking ON",
	u"Enemy spotted!", // this should be enough - SANDRO
	//////////////////////////////////////////////////////////////////////////////////////
	// These added by SANDRO
	u"%s was successful on stealing!",
	u"%s had not enough action points to steal all selected items.",
	u"Do you want to make surgery on %s before bandaging? (You can heal about %i Health.)",
	u"Do you want to make surgery on %s? (You can heal about %i Health.)",
	u"Do you wish to make necessary surgeries first? (%i patient(s))",
	u"Do you wish to make the surgery on this patient first?",
	u"Apply first aid automatically with necessary surgeries or without them?",
	u"Surgery on %s finished.",
	u"%s is hit in the chest and loses a point of maximum health!",
	u"%s is hit in the chest and loses %d points of maximum health!",
	u"%s is blinded by the blast!",
	u"%s has regained one point of lost %s",
	u"%s has regained %d points of lost %s",
	u"Your scouting skills prevented you to be ambushed by the enemy!",
	u"Thanks to your scouting skills you have successfuly avoided a pack of bloodcats!",
	u"%s is hit to groin and falls down in pain!",
	//////////////////////////////////////////////////////////////////////////////////////
	u"Warning: enemy corpse found!!!",
	u"%s [%d rnds]\n%s %1.1f %s",
	u"Insufficient AP Points! Cost %d, you have %d.",	// TODO.Translate
	u"Hint: %s",	// TODO.Translate
	u"Player strength: %d - Enemy strength: %6.0f",		// TODO.Translate Surrender values to be printed, if DISPLAY_SURRENDER_VALUES = TRUE

	u"Cannot use skill!",				// TODO.Translate
	u"Cannot build while enemies are in this sector!",
	u"Cannot spot that location!",
	u"Incorrect GridNo for firing artillery!",
	u"Radio frequencies are jammed. No communication possible!",
	u"Radio action failed!",
	u"Not enough mortar shells in sector to start a barrage!",
	u"No signal shell item found in Items.xml!",
	u"No mortars found, cannot commence barrage!",
	u"Already jamming signal, no need to do so again!",
	u"Already listening for nearby sounds, no need to do so again!",
	u"Already trying to spot, no need to do so again!",
	u"Already scanning for jam signals, no need to do so again!",
	u"%s could not apply %s to %s.",
	u"%s orders reinforcements from %s.",
	u"%s radio set is out of energy.",
	u"a working radio set",
	u"a binocular",
	u"patience",
};

// TODO.Translate
STR16 New113HAMMessage[] = 
{
	// 0 - 5
	u"%s cowers in fear!",
	u"%s is pinned down!",
	u"%s fires more rounds than intended!",
	u"You cannot train militia in this sector.",
	u"Militia picks up %s.",
	u"Cannot train militia with enemies present!", 
	// 6 - 10
	u"%s lacks sufficient Leadership score to train militia.",
	u"No more than %d Mobile Militia trainers are permitted in this sector.",
	u"No room in %s or around it for new Mobile Militia!",
	u"You need to have %d Town Militia in each of %s's liberated sectors before you can train Mobile Militia here.",
	u"Can't staff a facility while enemies are present!",
	// 11 - 15
	u"%s lacks sufficient Wisdom to staff this facility.",
	u"The %s is already fully-staffed.",
	u"It will cost $%d per hour to staff this facility. Do you wish to continue?",
	u"You have insufficient funds to pay for all Facility work today. $%d have been paid, but you still owe $%d. The locals are not pleased.",
	u"You have insufficient funds to pay for all Facility work today. You owe $%d. The locals are not pleased.",
	// 16 - 20
	u"You have an outstanding debt of $%d for Facility Operation, and no money to pay it off!",
	u"You have an outstanding debt of $%d for Facility Operation. You can't assign this merc to facility duty until you have enough money to pay off the entire debt.",
	u"You have an outstanding debt of $%d for Facility Operation. Would you like to pay it all back?",
	u"N/A in this sector",
	u"Daily Expenses",
	// 21 - 25
	u"Insufficient funds to pay all enlisted militia! %d militia have disbanded and returned home.",
	u"To examine an item's stats during combat, you must pick it up manually first.", // HAM 5
	u"To attach an item to another item during combat, you must pick them both up first.", // HAM 5
	u"To merge two items during combat, you must pick them both up first.", // HAM 5
};

// TODO.Translate
// HEADROCK HAM 5: Text dealing exclusively with Item Transformations.
STR16 gzTransformationMessage[] = 
{
	u"No available adjustments",
	u"%s was split into several parts.",
	u"%s was split into several parts. Check %s's inventory for the resulting items.",
	u"Due to lack of inventory space after transformation, some of %s's items have been dropped to the ground.",
	u"%s was split into several parts. Due to a lack of inventory space, %s has had to drop a few items to the ground.",
	u"Do you wish to adjust all %d items in this stack? (To transform only one item, remove it from the stack first)",
	// 6 - 10
	u"Split Crate into Inventory",
	u"Split into %d-rd Mags",
	u"%s was split into %d Magazines containing %d rounds each.",
	u"%s was split into %s's inventory.",
	u"There is insufficient room in %s's inventory to fit any magazines of this caliber!",
};

// WANNE: This are the email texts, when one of the 4 new 1.13 MERC mercs have levelled up, that Speck sends
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16	New113MERCMercMailTexts[] =
{
	// Gaston: Text from Line 39 in Email.edt
	u"Hereby be informed that due to Gastons's past performance his fees for services rendered have undergone an increase. Personally, I'm not surprised. ± ± Speck T. Kline ± ",
	// Stogie: Text from Line 43 in Email.edt
	u"Please be advised that, as of this moment, Stogies's fees for services rendered have increased to coincide with the increase in his abilities. ± ± Speck T. Kline ± ", 
	// Tex: Text from Line 45 in Email.edt
	u"Please be advised that Tex's experience entitles him to more equitable compensation. He's fees have therefore been increased to more accurately reflect his worth. ± ± Speck T. Kline ± ",
	// Biggens: Text from Line 49 in Email.edt
	u"Please take note. Due to the improved performance of Biggens his fees for services rendered have undergone an increase. ± ± Speck T. Kline ± ",
};

// TODO.Translate
// WANNE: This is email text (each 2 line), when we left a message on AIM and now the merc is back
STR16	New113AIMMercMailTexts[] =
{
	// Monk: Text from Line 58
	u"FW from AIM Server: Message from Victor Kolesnikov",
	u"Hello. Monk here. Message received. I'm back if you want to see me. ± ± Waiting for your call. ±",

	// Brain: Text from Line 60
	u"FW from AIM Server: Message from Janno Allik",
	u"Am now ready to consider tasks. There is a time and place for everything. ± ± Janno Allik ±",

	// Scream: Text from Line 62
	u"FW from AIM Server: Message from Lennart Vilde",
	u"Lennart Vilde now available! ±",

	// Henning: Text from Line 64
	u"FW from AIM Server: Message from Henning von Branitz",
	u"Have received your message, thanks. To discuss employment, contact me  at the AIM Website. ± ± Till then! ± ± Henning von Branitz ±",

	// Luc: Text from Line 66
	u"FW from AIM Server: Message from Luc Fabre",
	u"Mesage received, merci! Am happy to consider your proposals. You know where to find me. ± ± Looking forward to hearing from you. ±",

	// Laura: Text from Line 68
	u"FW from AIM Server: Message from Dr. Laura Colin",
	u"Greetings! Good of you to leave a message  It sounds interesting. ± ± Visit AIM again I would be happy to hear more. ± ± Best regards! ± ± Dr. Laura Colin ±",

	// Grace: Text from Line 70
	u"FW from AIM Server: Message from Graziella Girelli",
	u"You wanted to contact me, but were not successful.± ± A family gathering. I am sure you understand? I've now had enough of family and would be very happy if you would contact me again over the AIM Site. ± ± Ciao! ±",

	// Rudolf: Text from Line 72
	u"FW from AIM Server: Message from Rudolf Steiger",
	u"Do you know how many calls I get every day? Every tosser thinks he can call me.  ± ± But I'm back, if you have something of interest for me. ±",

	// WANNE: Generic mail, for additional merc made by modders, index >= 178
	u"FW from AIM Server: Message about merc availability",
	u"I got your message. Waiting for your call. ±",
};

// WANNE: These are the missing skills from the impass.edt file
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16 MissingIMPSkillsDescriptions[] =
{
	// Sniper
	u"Sniper: De ogen van een havik, u kunnen de vleugels van een vlieg bij honderd werven ontspruiten! ± ",
	// Camouflage
	u"Camouflage: Naast u ringt synthetische zelfs blik! ± ",	
	// SANDRO - new strings for new traits added
	// Ranger
	u"Ranger: You are the one from Texas deserts, aren't you! ± ",	
	// Gunslinger
	u"Gunslinger: With a handgun or two, you can be as lethal as the Billy Kid! ± ",
	// Squadleader
	u"Squadleader: Natural leader and boss, you are the big shot no kidding! ± ",
	// Technician
	u"Technician: Fixing stuff, removing traps, planting bombs, that's your bussiness! ± ",
	// Doctor
	u"Doctor: You can make a quick surgery with pocket-knife and chewing gum anywhere! ± ",
	// Athletics
	u"Athletics: Your speed and vitality is on top of possibilities! ± ",
	// Bodybuilding
	u"Bodybuilding: That big muscular figure which cannot be overlooked is you actually! ± ",
	// Demolitions
	u"Demolitions: You can blow up a whole city just by common home stuff! ± ",
	// Scouting
	u"Scouting: Nothing can escape your notice! ± ",
	// Covert ops
	u"Covert Operations: You make 007 look like an amateur! ± ",		// TODO.Translate
	// Radio Operator
	u"Radio Operator: Your usage of communication devices broaden your team's tactical and strategic skills. ± ",	// TOO.Translate
};

STR16 NewInvMessage[] = 
{
	u"Kan op dit moment niet bestelwagenrugzak",
	u"Geen plaats om rugzak te zetten",
	u"Gevonden niet rugzak",
	u"De ritssluiting werkt slechts in gevecht",
	u"Kan niet me bewegen terwijl actieve rugzakritssluiting",
	u"Bent zeker u u wilt alle sectorpunten verkopen?",
	u"Bent zeker u u wilt alle sectorpunten schr?",
	u"Kan beklimmen niet terwijl het dragen van een rugzak",
	u"All backpacks dropped",	// TODO.Translate
	u"All owned backpacks picked up",
};

// WANNE - MP: Multiplayer messages
STR16 MPServerMessage[] =
{
	// 0
	u"Initiating RakNet server...",
	u"Server started, waiting for connections...",
	u"You must now connect with your client to the server by pressing '2'.",
	u"Server is already running.",
	u"Server failed to start. Terminating.",
	// 5
	u"%d/%d clients are ready for realtime-mode.",
	u"Server disconnected and shutdown.",
	u"Server is not running.",
	u"Clients are still loading, please wait...",
	u"You cannot change dropzone after the server has started.",
	// 10
	u"Sent file '%S' - 100/100",
	u"Finished sending files to '%S'.",
	u"Started sending files to '%S'.",
	u"Use the Airspace view to select a map you wish to play. If you want to change the map you have to do this before clicking the 'Start Game' button.",	// TODO.Translate
};

STR16 MPClientMessage[] =
{
	// 0
	u"Initiating RakNet client...",		
	u"Connecting to IP: %S ...",
	u"Received game settings:",
	u"You are already connected.",
	u"You are already connecting...",
	// 5
	u"Client #%d - '%S' has hired '%s'.",
	u"Client #%d - '%S' has hired another merc.",
	u"You are ready - Total ready = %d/%d.",
	u"You are no longer ready - Total ready = %d/%d.",
	u"Starting battle...",
	// 10
	u"Client #%d - '%S' is ready - Total ready = %d/%d.",
	u"Client #%d - '%S' is no longer ready - Total ready = %d/%d",
	u"You are ready. Awaiting other clients... Press 'OK' if you are not ready anymore.",
	u"Let us the battle begin!",
	u"A client must be running for starting the game.",
	// 15
	u"Game cannot start. No mercs are hired...",
	u"Awaiting 'OK' from server to unlock the laptop...",
	u"Interrupted",
	u"Finish from interrupt",
	u"Mouse Grid Coordinates:",
	// 20
	u"X: %d, Y: %d",
	u"Grid Number: %d",
	u"Server only feature",
	u"Choose server manual override stage:  ('1' - Enable laptop/hiring)  ('2' - Launch/load level)  ('3' - Unlock UI)  ('4' - Finish placement)",	
	u"Sector=%s, Max Clients=%d, Max Mercs=%d, Game_Mode=%d, Same Merc=%d, Damage Multiplier=%f, Timed Turns=%d, Secs/Tic=%d, Dis BobbyRay=%d, Dis Aim/Merc Equip=%d, Dis Morale=%d, Testing=%d",
	// 25
	u"",
	u"New connection: Client #%d - '%S'.",
	u"Team: %d.",//not used any more
	u"'%s' (client %d - '%S') was killed by '%s' (client %d - '%S')",
	u"Kicked client #%d - '%S'",
	// 30
	u"Start a new turn for the selected client. #1: %S, #2: %S, #3: %S, #4: %S",
	u"Starting turn for client #%d",
	u"Requesting for realtime...",
	u"Switched back to realtime.",
	u"Error: Something went wrong switching back.",
	// 35
	u"Unlock laptop for hiring? (Are all clients connected?)",
	u"The server has unlocked the laptop. Begin hiring!",
	u"Interruptor.",
	u"You cannot change dropzone if you are only the client and not the server.",
	u"You declined the offer to surrender, because you are in a multiplayer game.",
	// 40
	u"All your mercs are wiped dead!",
	u"Spectator mode enabled.",
	u"You have been defeated!",
	u"Sorry, climbing is disable in MP",
	u"You Hired '%s'",
	// 45
	u"You cant change the map once purchasing has commenced",
	u"Map changed to '%s'",
	u"Client '%s' disconnected, removing from game",
	u"You were disconnected from the game, returning to the Main Menu",
	u"Connection failed, Retrying in 5 seconds, %i retries left...",
	//50
	u"Connection failed, giving up...",
	u"You cannot start the game until another player has connected",
	u"%s : %s",
	u"Send to All",
	u"Allies only",
	// 55
	u"Cannot join game. This game has already started.",
	u"%s (team): %s",
	u"#%i - '%s'",
	u"%S - 100/100",
	u"%S - %i/100",
	// 60
	u"Received all files from server.",
	u"'%S' finished downloading from server.",
	u"'%S' started downloading from server.",
	u"Cannot start the game until all clients have finished receiving files",
	u"This server requires that you download modified files to play, do you wish to continue?",
	// 65
	u"Press 'Ready' to enter tactical screen.",
	u"Cannot connect because your version %S is different from the server version %S.",
	u"You killed an enemy soldier.",
	u"Cannot start the game, because all teams are the same.",
	u"The server has choosen New Inventory (NIV), but your screen resolution does not support NIV.",
	// 70	// TODO.Translate
	u"Could not save received file '%S'",
	u"%s's bomb was disarmed by %s",
	u"You loose, what a shame",	// All over red rover
	u"Spectator mode disabled",
	u"Choose client to kick from game. #1: <Cancel>, #2: %S, #3: %S, #4: %S",
	// 75
	u"Team %s is wiped out.",
	u"Client failed to start. Terminating.",
	u"Client disconnected and shutdown.",
	u"Client is not running.",
	u"INFO: If the game is stuck (the opponents progress bar is not moving), notify the server to press ALT + E to give the turn back to you!",	// TODO.Translate
	// 80
	u"AI's turn - %d left",		// TODO.Translate
};

STR16 gszMPEdgesText[] =
{
	u"N",
	u"E",
	u"S",
	u"W",
	u"C",	// "C"enter
};

STR16 gszMPTeamNames[] =
{
	u"Foxtrot",
	u"Bravo",
	u"Delta",
	u"Charlie",
	u"Nvt",		// Acronym of Not Applicable
};

STR16 gszMPMapscreenText[] =
{
	u"Game Type: ",
	u"Players: ",
	u"Mercs each: ",
	u"You cannot change starting edge once Laptop is unlocked.",
	u"You cannot change teams once the Laptop is unlocked.",
	u"Random Mercs: ",
	u"Y",
	u"Difficulty:",
	u"Server Version:",
};

STR16 gzMPSScreenText[] =
{
	u"Scoreboard",
	u"Continue",
	u"Cancel",
	u"Player",
	u"Kills",
	u"Deaths",
	u"Queen's Army",
	u"Hits",
	u"Misses",
	u"Accuracy",
	u"Damage Dealt",
	u"Damage Taken",
	u"Please wait for the server to press 'Continue'."
};

STR16 gzMPCScreenText[] =
{
	u"Cancel",
	u"Connecting to Server",
	u"Getting Server Settings",
	u"Downloading custom files",
	u"Press 'ESC' to cancel or 'Y' to chat",
	u"Press 'ESC' to cancel",
	u"Ready"
};

STR16 gzMPChatToggleText[] =
{
	u"Send to All",
	u"Send to Allies only",
};

STR16 gzMPChatboxText[] =
{
	u"Multiplayer Chat",
	u"'ENTER' to send, 'ESC' to cancel",
};

// Following strings added - SANDRO
STR16 pSkillTraitBeginIMPStrings[] =
{
	// For old traits
	u"On the next page, you are going to choose your skill traits according to your proffessional specialization as a mercenary. No more than two different traits or one expert trait can be selected.",
	u"You can also choose only one or even no traits, which will give you a bonus to your attribute points as a compensation. Note that Electronics, Ambidextrous and Camouflage traits cannot be achieved at expert levels.",
	// For new major/minor traits
	u"Next stage is about choosing your skill traits according to your professional specialization as a mercenary. On first page you can select up to %d potential major traits, which mostly represent your main role in a team. While on second page is list of possible minor traits, which represent personal feats.",
	u"No more then %d choices altogether are possible. This means that if you choose no major traits, you can choose %d minor traits. If you choose two major traits (or one enhanced), you can then choose only %d minor trait(s)...",
};

STR16 sgAttributeSelectionText[] = 
{
	u"Please adjust your physical attributes according to your true abilities. You cannot raise any score above",
	u"I.M.P. Attributes and skills review.",
	u"Bonus Pts.:",
	u"Starting Level",
	// New strings for new traits
	u"On the next page you are going to specify your physical attributes and skills. As 'attributes' are called: health, dexterity, agility, strength and wisdom. Attributes cannot go lower than %d.",
	u"The rest are called 'skills' and unlike attributes skills can be set to zero meaning you have absolutely no proficieny in it.",
	u"All scores are set to a minimum at the beginning. Note that certain attributes are set to specific values according to skill traits you have selected. You cannot set those attributes lower than that.",
};

STR16 pCharacterTraitBeginIMPStrings[] =
{
	u"I.M.P. Character Analysis",
	u"The analysis of your character is the next step on your profile creation. On the first page you will be shown a list of attitudes to choose. We imagine you could identify yourself with more of them, but here you will be able to pick only one. Choose the one which you feel aligned with mostly. ",
	u"The second page enlists possible disabilities you might have. If you suffer from any of these disabilities, choose which one (we believe that everyone has only one such disablement). Be honest, as it is important to inform potential employers of your true condition.",
};

STR16 gzIMPAttitudesText[]=
{
	u"Normal",
	u"Friendly",
	u"Loner",
	u"Optimist",
	u"Pessimist",
	u"Aggressive",
	u"Arrogant",
	u"Big Shot",
	u"Asshole",
	u"Coward",
	u"I.M.P. Attitudes",
};

STR16 gzIMPCharacterTraitText[]=
{
	u"Normal",
	u"Sociable",
	u"Loner",
	u"Optimist",
	u"Assertive",
	u"Intellectual",
	u"Primitive",
	u"Aggressive",
	u"Phlegmatic",
	u"Dauntless",
	u"Pacifist",
	u"Malicious",
	u"Show-off",
	u"I.M.P. Character Traits",
};

STR16 gzIMPColorChoosingText[] = 
{
	u"I.M.P. Colors and Body Type",
	u"I.M.P. Colors",
	u"Please select the respective colors of your skin, hair and clothing. And select what body type you have.",
	u"Please select the respective colors of your skin, hair and clothing.",
	u"Toggle this to use alternative rifle holding.",
	u"\n(Caution: you will need a big strength for this.)",
};

STR16 sColorChoiceExplanationTexts[]=
{
	u"Hair Color",
	u"Skin Color",
	u"Shirt Color",
	u"Pants Color",
	u"Normal Body",
	u"Big Body",
};

STR16 gzIMPDisabilityTraitText[]=
{
	u"No Disability",
	u"Heat Intolerant",
	u"Nervous",
	u"Claustrophobic",
	u"Nonswimmer",
	u"Fear of Insects",
	u"Forgetful",
	u"Psychotic",
	u"Deaf",
	u"Shortsighted",
	u"I.M.P. Disabilities",
};

STR16 gzIMPDisabilityTraitEmailTextDeaf[] =// TODO.Translate
{
	u"We bet you're glad this isn't voicemail.",
	u"You've either visited to many discos in your teens, or were to close a massive artillery bombardment. Or just old. Either way, your team better learn sign language.",
};

STR16 gzIMPDisabilityTraitEmailTextShortSighted[] =
{
	u"You'll be screwed if you ever lose your glasses.",
	u"That happens when you spend your days in front of glowing rectangles. You should have eaten more carrots. Ever seen a rabbit with glasses? Figures.",
};

// TODO.Translate
// HEADROCK HAM 3.6: Error strings for assigning a merc to a facility
STR16 gzFacilityErrorMessage[]=
{
	u"%s lacks sufficient Strength to perform this task.",
	u"%s lacks sufficient Dexterity to perform this task.",
	u"%s lacks sufficient Agility to perform this task.",
	u"%s is not Healthy enough to perform this task.",
	u"%s lacks sufficient Wisdom to perform this task.",
	u"%s lacks sufficient Marksmanship to perform this task.",
	// 6 - 10
	u"%s lacks sufficient Medical Skill to perform this task.",
	u"%s lacks sufficient Mechanical Skill to perform this task.",
	u"%s lacks sufficient Leadership to perform this task.",
	u"%s lacks sufficient Explosives Skill to perform this task.",
	u"%s lacks sufficient Experience to perform this task.",
	// 11 - 15
	u"%s lacks sufficient Morale to perform this task.",
	u"%s is too exhausted to perform this task.",
	u"Insufficient loyalty in %s. The locals refuse to allow you to perform this task.",
	u"Too many people are already working at the %s.",
	u"Too many people are already performing this task at the %s.",
	// 16 - 20
	u"%s can find no items to repair.",
	u"%s has lost some %s while working in sector %s!",
	u"%s has lost some %s while working at the %s in %s!",
	u"%s was injured while working in sector %s, and requires immediate medical attention!",
	u"%s was injured while working at the %s in %s, and requires immediate medical attention!",
	// 21 - 25
	u"%s was injured while working in sector %s. It doesn't seem too bad though.",
	u"%s was injured while working at the %s in %s. It doesn't seem too bad though.",
	u"The residents of %s seem upset about %s's presence.",
	u"The residents of %s seem upset about %s's work at the %s.",
	u"%s's actions in sector %s have caused loyalty loss throughout the region!",
	// 26 - 30
	u"%s's actions at the %s in %s have caused loyalty loss throughout the region!",
	u"%s is drunk.", // <--- This is a log message string.
	u"%s has become severely ill in sector %s, and has been taken off duty.",
	u"%s has become severely ill and cannot continue his work at the %s in %s.",
	u"%s was injured in sector %s.", // <--- This is a log message string.
	// 31 - 35
	u"%s was severely injured in sector %s.", //<--- This is a log message string.
	u"There are currently prisoners here who are aware of %s's identity.", // TODO.Translate
	u"%s is currently well known as a mercenary snitch. Wait at least %d more hours.", // TODO.Translate


};

// TODO.Translate
STR16 gzFacilityRiskResultStrings[]=
{
	u"Strength",
	u"Agility",
	u"Dexterity",
	u"Wisdom",
	u"Health",
	u"Marksmanship",
	// 5-10
	u"Leadership",
	u"Mechanical skill",
	u"Medical skill",
	u"Explosives skill",
};

// TODO.Translate
STR16 gzFacilityAssignmentStrings[]=
{
	u"AMBIENT",
	u"Staff",
	u"Eat",// TODO.Translate
	u"Rest",
	u"Repair Items",
	u"Repair %s", // Vehicle name inserted here
	u"Repair Robot",
	// 6-10
	u"Doctor",
	u"Patient",
	u"Practice Strength",
	u"Practice Dexterity",
	u"Practice Agility",
	u"Practice Health",
	// 11-15
	u"Practice Marksmanship",
	u"Practice Medical",
	u"Practice Mechanical",
	u"Practice Leadership",
	u"Practice Explosives",
	// 16-20
	u"Student Strength",
	u"Student Dexterity",
	u"Student Agility",
	u"Student Health",
	u"Student Marksmanship",
	// 21-25
	u"Student Medical",
	u"Student Mechanical",
	u"Student Leadership",
	u"Student Explosives",
	u"Trainer Strength",
	// 26-30
	u"Trainer Dexterity",
	u"Trainer Agility",
	u"Trainer Health",
	u"Trainer Marksmanship",
	u"Trainer Medical",
	// 30-35
	u"Trainer Mechanical",
	u"Trainer Leadership",
	u"Trainer Explosives",
	u"Interrogate Prisoners",	// added by Flugente	TODO.Translate
	u"Undercover Snitch",	// TODO.Translate
	// 36-40
	u"Spread Propaganda",
	u"Spread Propaganda",	// spread propaganda (globally)
	u"Gather Rumours",
	u"Command Militia",	// militia movement orders
};

STR16 Additional113Text[]=
{
	u"Jagged Alliance 2 v1.13 windowed modus vereist een kleurdiepte van 16 bits per pixel.",
	u"Jagged Alliance 2 v1.13 fullscreen mode requires to run at your desktop resolution (%d x %d) or less.",	// TODO.Translate
	u"Internal error in reading %s slots from Savegame: Number of slots in Savegame (%d) differs from defined slots in ja2_options.ini settings (%d)",
	// TODO.Translate
	// WANNE: Savegame slots validation against INI file
	u"Mercenary (MAX_NUMBER_PLAYER_MERCS) / Vehicle (MAX_NUMBER_PLAYER_VEHICLES)", 
	u"Enemy (MAX_NUMBER_ENEMIES_IN_TACTICAL)", 
	u"Creature (MAX_NUMBER_CREATURES_IN_TACTICAL)", 
	u"Militia (MAX_NUMBER_MILITIA_IN_TACTICAL)", 
	u"Civilian (MAX_NUMBER_CIVS_IN_TACTICAL)",
};

// SANDRO - Taunts (here for now, xml for future, I hope)
STR16 sEnemyTauntsFireGun[]=
{
	u"Suck this!",
	u"Touch this!",
	u"Come get some!",
	u"You're mine!",
	u"Die!",
	u"You scared, motherfucker?",
	u"This will hurt!",
	u"Come on you bastard!",
	u"Come on! I don't got all day!",
	u"Come to daddy!",
	u"You'll be six feet under in no time!",
	u"Will send ya home in a pinebox, loser!",
	u"Hey, wanna play?",
	u"You should have stayed home, bitch.",
	u"Sucker!",
};

STR16 sEnemyTauntsFireLauncher[]=
{

	u"We have a barbecue here.",
	u"I got a present for ya.",
	u"Bam!",
	u"Smile!",
};

STR16 sEnemyTauntsThrow[]=
{
	u"Catch!",
	u"Here ya go!",
	u"Pop goes the weasel.",
	u"This one's for you.",
	u"Muhehe.",
	u"Catch this, swine!",
	u"I like this.",
};

STR16 sEnemyTauntsChargeKnife[]=
{
	u"I'll get your scalp.",
	u"Come to papa.",
	u"Show me your guts!",
	u"I'll rip you to pieces!",
	u"Motherfucker!",
};

STR16 sEnemyTauntsRunAway[]=
{
	u"We're in some real shit...",
	u"They said join the army. Not for this shit!",
	u"I have enough.",
	u"Oh my God.",
	u"They ain't paying us enough for this.",
	u"It's just too much for me.",
	u"I'll bring some friends.",

};

STR16 sEnemyTauntsSeekNoise[]=
{
	u"I heard that!",
	u"Who's there?",
	u"What was that?",
	u"Hey! What the...",

};

STR16 sEnemyTauntsAlert[]=
{
	u"They are here!",
	u"Now the fun can start.",
	u"I hoped this will never happen.",

};

STR16 sEnemyTauntsGotHit[]=
{
	u"Ouch!",
	u"Ugh!",
	u"This.. hurts!",
	u"You fuck!",
	u"You will regret.. uhh.. this.",
	u"What the..!",
	u"Now you have.. pissed me off.",

};

// TODO.Translate
STR16 sEnemyTauntsNoticedMerc[]=
{
	u"Da'ffff...!",
	u"Oh my God!",
	u"Holy crap!",
	u"Enemy!!!",
	u"Alert! Alert!",
	u"There is one!",
	u"Attack!",

};

//////////////////////////////////////////////////////
// HEADROCK HAM 4: Begin new UDB texts and tooltips
//////////////////////////////////////////////////////
STR16 gzItemDescTabButtonText[] =
{
	u"Description",
	u"General",
	u"Advanced",
};

STR16 gzItemDescTabButtonShortText[] =
{
	u"Desc",
	u"Gen",
	u"Adv",
};

STR16 gzItemDescGenHeaders[] =
{
	u"Primary",
	u"Secondary",
	u"AP Costs",
	u"Burst / Autofire",
};

STR16 gzItemDescGenIndexes[] =
{
	u"Prop.",
	u"0",
	u"+/-",
	u"=",
};

STR16 gzUDBButtonTooltipText[]=
{
	u"|D|e|s|c|r|i|p|t|i|o|n |P|a|g|e:\n \nShows basic textual information about this item.",
	u"|G|e|n|e|r|a|l |P|r|o|p|e|r|t|i|e|s |P|a|g|e:\n \nShows specific data about this item.\n \nWeapons: Click again to see second page.",
	u"|A|d|v|a|n|c|e|d| |P|r|o|p|e|r|t|i|e|s |P|a|g|e:\n \nShows bonuses given by this item.",
};

STR16 gzUDBHeaderTooltipText[]=
{
	u"|P|r|i|m|a|r|y |P|r|o|p|e|r|t|i|e|s:\n \nProperties and data related to this item's class\n(Weapon / Armor / etcetera).",
	u"|S|e|c|o|n|d|a|r|y |P|r|o|p|e|r|t|i|e|s:\n \nAdditional features of this item,\nand/or possible secondary abilities.",
	u"|A|P |C|o|s|t|s:\n \nVarious Action Point costs to fire\nor manipulate this weapon.",
	u"|B|u|r|s|t |/ |A|u|t|o|f|i|r|e |P|r|o|p|e|r|t|i|e|s:\n \nData related to firing this weapon in\nBurst or Autofire modes.",
};

STR16 gzUDBGenIndexTooltipText[]=
{
	u"|P|r|o|p|e|r|t|y |i|c|o|n\n \nMouse-over to reveal the property's name.",
	u"|B|a|s|i|c |v|a|l|u|e\n \nThe basic value given by this item, excluding any\nbonuses or penalties from attachments or ammo.",
	u"|A|t|t|a|c|h|m|e|n|t |B|o|n|u|s|e|s\n \nBonus or penalty given by ammo, any attachments,\nor low item condition.",
	u"|F|i|n|a|l |V|a|l|u|e\n \nThe final value given by this item, including any\nbonuses/penalties from attachments or ammo.",
};

STR16 gzUDBAdvIndexTooltipText[]=
{
	u"Property icon (mouse-over to reveal name).",
	u"Bonus/penalty given while |s|t|a|n|d|i|n|g.",
	u"Bonus/penalty given while |c|r|o|u|c|h|i|n|g.",
	u"Bonus/penalty given while |p|r|o|n|e.",
	u"Bonus/penalty given",
};

STR16 szUDBGenWeaponsStatsTooltipText[]=
{
	u"|A|c|c|u|r|a|c|y",
	u"|D|a|m|a|g|e",
	u"|R|a|n|g|e",
	u"|H|a|n|d|l|i|n|g |D|i|f|f|i|c|u|l|t|y",	// TODO.Translate
	u"|A|l|l|o|w|e|d |A|i|m|i|n|g |L|e|v|e|l|s",
	u"|S|c|o|p|e |M|a|g|n|i|f|i|c|a|t|i|o|n |F|a|c|t|o|r",
	u"|P|r|o|j|e|c|t|i|o|n |F|a|c|t|o|r",
	u"|H|i|d|d|e|n |M|u|z|z|l|e |F|l|a|s|h",
	u"|L|o|u|d|n|e|s|s",
	u"|R|e|l|i|a|b|i|l|i|t|y",
	u"|R|e|p|a|i|r |E|a|s|e",
	u"|M|i|n|. |R|a|n|g|e |f|o|r |A|i|m|i|n|g |B|o|n|u|s",
	u"|T|o|-|H|i|t |M|o|d|i|f|i|e|r",	
	u"|A|P|s |t|o |R|e|a|d|y",
	u"|A|P|s |t|o |A|t|t|a|c|k",
	u"|A|P|s |t|o |B|u|r|s|t",
	u"|A|P|s |t|o |A|u|t|o|f|i|r|e",
	u"|A|P|s |t|o |R|e|l|o|a|d",
	u"|A|P|s |t|o |R|e|c|h|a|m|b|e|r",
	u"",	// No longer used!
	u"|T|o|t|a|l |R|e|c|o|i|l",		// TODO.Translate
	u"|A|u|t|o|f|i|r|e |B|u|l|l|e|t|s |p|e|r |5 |A|P|s",
	u"",
};

STR16 szUDBGenWeaponsStatsExplanationsTooltipText[]=
{
	u"\n \nDetermines whether bullets fired by\nthis gun will stray far from where\nit is pointed.\n \nScale: 0-100.\nHigher is better.",
	u"\n \nDetermines the average amount of damage done\nby bullets fired from this weapon, before\ntaking into account armor or armor-penetration.\n \nHigher is better.",
	u"\n \nThe maximum distance (in tiles) that\nbullets fired from this gun will travel\nbefore they begin dropping towards the\nground.\n \nHigher is better.",
	u"\n \nDetermines the difficulty of holding and firing\nthis gun.\n \nHigher Handling Difficulty results in lower\nchance-to-hit - when aimed and especially when\nunaimed.\n \nLower is better.",	// TODO.Translate
	u"\n \nThis is the number of Extra Aiming\nLevels you can add when aiming this gun.\n \nThe FEWER aiming levels are allowed, the MORE\nbonus each aiming level gives you. Therefore,\nhaving FEWER levels makes the gun faster to aim,\nwithout making it any less accurate.\n \nLower is better.",
	u"\n \nWhen greater than 1.0, will proportionally reduce\naiming errors at a distance.\n \nRemember that high scope magnification is detrimental\nwhen the target is too close!\n \nA value of 1.0 means no scope is installed.",
	u"\n \nProportionally reduces aiming errors at a distance.\n \nThis effect works up to a given distance,\nthen begins to dissipate and eventually\ndisappears at sufficient range.\n \nHigher is better.",
	u"\n \nWhen this property is in effect, the weapon\nproduces no visible flash when firing.\n \nEnemies will not be able to spot you\njust by your muzzle flash (but they\nmight still HEAR you).",
	u"\n \nWhen firing this weapon, Loudness is the\ndistance (in tiles) that the sound of\ngunfire will travel.\n \nEnemies within this distance will probably\nhear the shot.\n \nLower is better.",
	u"\n \nDetermines how quickly this weapon will degrade\nwith use.\n \nHigher is better.",
	u"\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only Technicians and special\nNPCs can repair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
	u"\n \nThe minimum range at which a scope can provide it's aimBonus.",
	u"\n \nTo hit modifier granted by laser sights.",	
	u"\n \nThe number of APs required to bring this\nweapon up to firing stance.\n \nOnce the weapon is raised, you may fire repeatedly\nwithout paying this cost again.\n \nA weapon is automatically 'Unreadied' if its\nwielder performs any action other than\nfiring or turning.\n \nLower is better.",
	u"\n \nThe number of APs required to perform\na single attack with this weapon.\n \nFor guns, this is the cost of firing\na single shot without extra aiming.\n \nIf this icon is greyed-out, single-shots\n are not possible with this weapon.\n \nLower is better.",
	u"\n \nThe number of APs required to fire\na burst.\n \nThe number of bullets fired in each burst is\ndetermined by the weapon itself, and indicated\nby the number of bullets shown on this icon.\n \nIf this icon is greyed-out, burst fire\nis not possible with this weapon.\n \nLower is better.",
	u"\n \nThe number of APs required to fire\nan Autofire Volley of three bullets.\n \nIf you wish to fire more than 3 bullets,\nyou will need to pay extra APs.\n \nIf this icon is greyed-out, autofire\nis not possible with this weapon.\n \nLower is better.",
	u"\n \nThe number of APs required to reload\nthis weapon.\n \nLower is better.",
	u"\n \nThe number of APs required to rechamber this weapon\nbetween each and every shot fired.\n \nLower is better.",
	u"",	// No longer used!
	u"\n \nThe total distance this weapon's muzzle will shift\nbetween each and every bullet in a burst or\nautofire volley, if no Counter Force is applied.\n \nLower is better.", // HEADROCK HAM 5: Altered to reflect unified number.	// TODO.Translate
	u"\n \nIndicates the number of bullets that will be added\nto an autofire volley for every extra 5 APs\nyou spend.\n \nHigher is better.",
	u"\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenArmorStatsTooltipText[]=
{
	u"|P|r|o|t|e|c|t|i|o|n |V|a|l|u|e",
	u"|C|o|v|e|r|a|g|e",
	u"|D|e|g|r|a|d|e |R|a|t|e",
	u"|R|e|p|a|i|r |E|a|s|e",
};

STR16 szUDBGenArmorStatsExplanationsTooltipText[]=
{
	u"\n \nThis primary armor property defines how much\ndamage the armor will absorb from any attack.\n \nRemember that armor-piercing attacks and\nvarious randomal factors may alter the\nfinal damage reduction.\n \nHigher is better.",
	u"\n \nDetermines how much of the protected\nbodypart is covered by the armor.\n \nIf coverage is below 100%, attacks have\na certain chance of bypassing the armor\ncompletely, causing maximum damage\nto the protected bodypart.\n \nHigher is better.",
	u"\n \nIndicates how quickly this armor's condition\ndrops when it is struck, proportional to\nthe damage caused by the attack.\n \nLower is better.",
	u"\n \nDetermines how difficult it is to repair\nthis armor and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only Technicians and special\nNPCs can repair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
	u"\n \nDetermines how difficult it is to repair\nthis armor and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenAmmoStatsTooltipText[]=
{
	u"|A|r|m|o|r |P|i|e|r|c|i|n|g",
	u"|B|u|l|l|e|t |T|u|m|b|l|e",
	u"|P|r|e|-|I|m|p|a|c|t |E|x|p|l|o|s|i|o|n",
	u"|T|e|m|p|e|r|a|t|u|r|e |M|o|d|i|f|i|c|a|t|i|o|n",		// TODO.Translate
	u"|P|o|i|s|o|n |P|e|r|c|e|n|t|a|g|e",	// TODO.Translate
	u"|D|i|r|t |M|o|d|i|f|i|c|a|t|i|o|n",	// TODO.Translate
};

STR16 szUDBGenAmmoStatsExplanationsTooltipText[]=
{
	u"\n \nThis is the bullet's ability to penetrate\na target's armor.\n \nWhen below 1.0, the bullet proportionally\nreduces the Protection value of any\narmor it hits.\n \nWhen above 1.0, the bullet increases the\nprotection value of the armor instead.\n \nLower is better.",	// TODO.Translate
	u"\n \nDetermines a proportional increase of damage\npotential once the bullet gets through the\ntarget's armor and hits the bodypart behind it.\n \nWhen above 1.0, the bullet's damage\nincreases after penetrating the armor.\n \nWhen below 1.0, the bullet's damage\npotential decreases after passing through armor.\n \nHigher is better.",
	u"\n \nA multiplier to the bullet's damage potential\nthat is applied immediately before hitting the\ntarget.\n \nValues above 1.0 indicate an increase in damage,\nvalues below 1.0 indicate a decrease.\n \nHigher is better.",
	u"\n \nAdditional heat generated by this ammunition.\n \nLower is better.",		// TODO.Translate
	u"\n \nDetermines what percentage of a\nbullet's damage will be poisonous.",	// TODO.Translate
	u"\n \nAdditional dirt generated by this ammunition.\n \nLower is better.",		// TODO.Translate
};

STR16 szUDBGenExplosiveStatsTooltipText[]=
{
	u"|D|a|m|a|g|e",
	u"|S|t|u|n |D|a|m|a|g|e",
	u"|E|x|p|l|o|d|e|s |o|n| |I|m|p|a|c|t",		// HEADROCK HAM 5	// TODO.Translate
	u"|B|l|a|s|t |R|a|d|i|u|s",
	u"|S|t|u|n |B|l|a|s|t |R|a|d|i|u|s",
	u"|N|o|i|s|e |B|l|a|s|t |R|a|d|i|u|s",
	u"|T|e|a|r|g|a|s |S|t|a|r|t |R|a|d|i|u|s",
	u"|M|u|s|t|a|r|d |G|a|s |S|t|a|r|t |R|a|d|i|u|s",
	u"|L|i|g|h|t |S|t|a|r|t |R|a|d|i|u|s",
	u"|S|m|o|k|e |S|t|a|r|t |R|a|d|i|u|s",
	u"|I|n|c|e|n|d|i|a|r|y |S|t|a|r|t |R|a|d|i|u|s",
	u"|T|e|a|r|g|a|s |E|n|d |R|a|d|i|u|s",
	u"|M|u|s|t|a|r|d |G|a|s |E|n|d |R|a|d|i|u|s",
	u"|L|i|g|h|t |E|n|d |R|a|d|i|u|s",
	u"|S|m|o|k|e |E|n|d |R|a|d|i|u|s",
	u"|I|n|c|e|n|d|i|a|r|y |E|n|d |R|a|d|i|u|s",
	u"|E|f|f|e|c|t |D|u|r|a|t|i|o|n",
	// HEADROCK HAM 5: Fragmentation		// TODO.Translate
	u"|N|u|m|b|e|r |o|f |F|r|a|g|m|e|n|t|s",
	u"|D|a|m|a|g|e |p|e|r |F|r|a|g|m|e|n|t",
	u"|F|r|a|g|m|e|n|t |R|a|n|g|e",
	// HEADROCK HAM 5: End Fragmentations
	u"|L|o|u|d|n|e|s|s",
	u"|V|o|l|a|t|i|l|i|t|y",
	u"|R|e|p|a|i|r |E|a|s|e",
};

STR16 szUDBGenExplosiveStatsExplanationsTooltipText[]=
{
	u"\n \nThe amount of damage caused by this explosive.\n \nNote that blast-type explosives deliver this damage\nonly once (when they go off), while prolonged effect\nexplosives deliver this amount of damage every turn until the\neffect dissipates.\n \nHigher is better.",
	u"\n \nThe amount of non-lethal (stun) damage caused\nby this explosive.\n \nNote that blast-type explosives deliver their damage\nonly once (when they go off), while prolonged effect\nexplosives deliver this amount of stun damage every\nturn until the effect dissipates.\n \nHigher is better.",
	u"\n \nThis explosive will not bounce around -\nit will explode as soon as it hits any obstacle.",	// HEADROCK HAM 5	// TODO.Translate
	u"\n \nThis is the radius of the explosive blast caused by\nthis explosive item.\n \nTargets will suffer less damage the further they are\nfrom the center of the explosion.\n \nHigher is better.",
	u"\n \nThis is the radius of the stun-blast caused by\nthis explosive item.\n \nTargets will suffer less damage the further they are\nfrom the center of the blast.\n \nHigher is better.",
	u"\n \nThis is the distance that the noise from this\ntrap will travel. Soldiers within this distance\nare likely to hear the noise and be alerted.\n \nHigher is better.",
	u"\n \nThis is the starting radius of the tear-gas\nreleased by this explosive item.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn,\nunless wearing a gas mask.\n \nAlso note the end radius and duration\nof the effect (displayed below).\n \nHigher is better.",
	u"\n \nThis is the starting radius of the mustard-gas\nreleased by this explosive item.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn,\nunless wearing a gas mask.\n \nAlso note the end radius and duration\nof the effect (displayed below).\n \nHigher is better.",
	u"\n \nThis is the starting radius of the light\nemitted by this explosive item.\n \nTiles close to the center of the effect will become\nvery bright, while tiles nearer the edge\nwill only be a little brighter than normal.\n \nAlso note the end radius and duration\nof the effect (displayed below).\n \nAlso remember that unlike other explosives with\ntimed effects, the light effect gets SMALLER\nover time, until it disappears.\n \nHigher is better.",
	u"\n \nThis is the starting radius of the smoke\nreleased by this explosive item.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn\n(if any), unless wearing a gas mask. More importantly,\nanyone inside the cloud becomes extremely difficult to spot,\nand also loses a large chunk of sight-range themselves.\n \nAlso note the end radius and duration\nof the effect (displayed below).\n \nHigher is better.",
	u"\n \nThis is the starting radius of the flames\ncaused by this explosive item.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn.\n \nAlso note the end radius and duration of the effect\n(displayed below).\n \nHigher is better.",
	u"\n \nThis is the final radius of the tear-gas released\nby this explosive item before it dissipates.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn,\nunless wearing a gas mask.\n \nAlso note the start radius and duration\nof the effect.\n \nHigher is better.",
	u"\n \nThis is the final radius of the mustard-gas released\nby this explosive item before it dissipates.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn,\nunless wearing a gas mask.\n \nAlso note the start radius and duration\nof the effect.\n \nHigher is better.",
	u"\n \nThis is the final radius of the light emitted\nby this explosive item before it dissipates.\n \nTiles close to the center of the effect will become\nvery bright, while tiles nearer the edge\nwill only be a little brighter than normal.\n \nAlso note the start radius and duration\nof the effect.\n \nAlso remember that unlike other explosives with\ntimed effects, the light effect gets SMALLER\nover time, until it disappears.\n \nHigher is better.",
	u"\n \nThis is the final radius of the smoke released\nby this explosive item before it dissipates.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn\n(if any), unless wearing a gas mask. More importantly,\nanyone inside the cloud becomes extremely difficult to spot,\nand also loses a large chunk of sight-range themselves.\n \nAlso note the start radius and duration\nof the effect.\n \nHigher is better.",
	u"\n \nThis is the final radius of the flames caused\nby this explosive item before they dissipate.\n \nEnemies caught within the radius will suffer\nthe listed damage and stun-damage each turn.\n \nAlso note the start radius and duration of the effect.\n \nHigher is better.",
	u"\n \nThis is the duration of the explosive effect.\n \nEach turn, the radius of the effect will grow by\none tile in every direction, until reaching\nthe listed End Radius.\n \nOnce the duration has been reached, the effect\ndissipates completely.\n \nNote that light-type explosives become SMALLER\nover time, unlike other effects.\n \nHigher is better.",
	// HEADROCK HAM 5: Fragmentation		// TODO.Translate
	u"\n \nThis is the number of fragments that will\nbe ejected from the explosion.\n \nFragments are similar to bullets, and may hit\nanyone who's close enough to the explosion.\n \nHigher is better.",
	u"\n \nThe potential amount of damage caused by each\nfragment ejected from the explosion.\n \nHigher is better.",
	u"\n \nThis is the average range to which fragments\nfrom this explosion will fly.\n \nSome fragments may end up further away, or fail\nto cover the distance altogether.\n \nHigher is better.",
	// HEADROCK HAM 5: End Fragmentations
	u"\n \nThis is the distance (in Tiles) within which\nsoldiers and mercs will hear the explosion when\nit goes off.\n \nEnemies hearing the explosion will be alerted to your\npresence.\n \nLower is better.",
	u"\n \nThis value represents a chance (out of 100) for this\nexplosive to spontaneously explode whenever it is damaged\n(for instance, when other explosions go off nearby).\n \nCarrying highly-volatile explosives into combat\nis therefore extremely risky and should be avoided.\n \nScale: 0-100.\nLower is better.",
	u"\n \nDetermines how difficult it is to repair these explosives.\n \ngreen = Anybody can repair them.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenCommonStatsTooltipText[]=
{
	u"|R|e|p|a|i|r |E|a|s|e",
};

STR16 szUDBGenCommonStatsExplanationsTooltipText[]=
{
	u"\n \nDetermines how difficult it is to repair this item.\n \ngreen = Anybody can repair it.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenSecondaryStatsTooltipText[]=
{
	u"|T|r|a|c|e|r |A|m|m|o",
	u"|A|n|t|i|-|T|a|n|k |A|m|m|o",
	u"|I|g|n|o|r|e|s |A|r|m|o|r",
	u"|A|c|i|d|i|c |A|m|m|o",
	u"|L|o|c|k|-|B|u|s|t|i|n|g |A|m|m|o",
	u"|R|e|s|i|s|t|a|n|t |t|o |E|x|p|l|o|s|i|v|e|s",
	u"|W|a|t|e|r|p|r|o|o|f",
	u"|E|l|e|c|t|r|o|n|i|c",
	u"|G|a|s |M|a|s|k",
	u"|N|e|e|d|s |B|a|t|t|e|r|i|e|s",
	u"|C|a|n |P|i|c|k |L|o|c|k|s",
	u"|C|a|n |C|u|t |W|i|r|e|s",
	u"|C|a|n |S|m|a|s|h |L|o|c|k|s",
	u"|M|e|t|a|l |D|e|t|e|c|t|o|r",
	u"|R|e|m|o|t|e |T|r|i|g|g|e|r",
	u"|R|e|m|o|t|e |D|e|t|o|n|a|t|o|r",
	u"|T|i|m|e|r |D|e|t|o|n|a|t|o|r",
	u"|C|o|n|t|a|i|n|s |G|a|s|o|l|i|n|e",
	u"|T|o|o|l |K|i|t",
	u"|T|h|e|r|m|a|l |O|p|t|i|c|s",
	u"|X|-|R|a|y |D|e|v|i|c|e",
	u"|C|o|n|t|a|i|n|s |D|r|i|n|k|i|n|g |W|a|t|e|r",
	u"|C|o|n|t|a|i|n|s |A|l|c|o|h|o|l",
	u"|F|i|r|s|t |A|i|d |K|i|t",
	u"|M|e|d|i|c|a|l |K|i|t",
	u"|L|o|c|k |B|o|m|b",
	u"|D|r|i|n|k",// TODO.Translate
	u"|M|e|a|l",
	u"|A|m|m|o |B|e|l|t",
	u"|A|m|m|o |V|e|s|t",
	u"|D|e|f|u|s|a|l |K|i|t", // TODO.Translate
	u"|C|o|v|e|r|t |I|t|e|m",	// TODO.Translate
	u"|C|a|n|n|o|t |b|e |d|a|m|a|g|e|d",
	u"|M|a|d|e |o|f |M|e|t|a|l",
	u"|S|i|n|k|s",
	u"|T|w|o|-|H|a|n|d|e|d",
	u"|B|l|o|c|k|s |I|r|o|n |S|i|g|h|t|s",
	u"|A|n|t|i|-|M|a|t|e|r|i|a|l |A|m|m|o",	// TODO.Translate
	u"|F|a|c|e |P|r|o|t|e|c|t|i|o|n",
	u"|I|n|f|e|c|t|i|o|n |P|r|o|t|e|c|t|i|o|n",	// 39
};

STR16 szUDBGenSecondaryStatsExplanationsTooltipText[]=
{
	u"\n \nThis ammo creates a tracer effect when fired in\nfull-auto or burst mode.\n \nTracer fire helps keep the volley accurate\nand thus deadly despite the gun's recoil.\n \nAlso, tracer bullets create paths of light that\ncan reveal a target in darkness. However, they\nalso reveal the shooter to the enemy!\n \nTracer Bullets automatically disable any\nMuzzle Flash Suppression items installed on the\nsame weapon.",
	u"\n \nThis ammo can damage the armor on a tank.\n \nAmmo WITHOUT this property will do no damage\nat all to tanks.\n \nEven with this property, remember that most guns\ndon't cause enough damage anyway, so don't\nexpect too much.",
	u"\n \nThis ammo ignores armor completely.\n \nWhen fired at an armored target, it will behave\nas though the target is completely unarmored,\nand thus transfer all its damage potential to the target!",
	u"\n \nWhen this ammo strikes the armor on a target,\nit will cause that armor to degrade rapidly.\n \nThis can potentially strip a target of its\narmor!",
	u"\n \nThis type of ammo is exceptional at breaking locks.\n \nFire it directly at a locked door or container\nto cause massive damage to the lock.",
	u"\n \nThis armor is three times more resistant\nagainst explosives than it should be, given\nits Protection value.\n \nWhen an explosion hits the armor, its Protection\nvalue is considered three times higher than\nthe listed value.",
	u"\n \nThis item is impervious to water. It does not\nreceive damage from being submerged.\n \nItems WITHOUT this property will gradually deteriorate\nif the person carrying them goes for a swim.",
	u"\n \nThis item is electronic in nature, and contains\ncomplex circuitry.\n \nElectronic items are inherently more difficult\nto repair, at least without the ELECTRONICS skill.",
	u"\n \nWhen this item is worn on a character's face,\nit will protect them from all sorts of noxious gasses.\n \nNote that some gases are corrosive, and might eat\nright through the mask...",
	u"\n \nThis item requires batteries. Without batteries,\nyou cannot activate its primary abilities.\n \nTo use a set of batteries, attach them to\nthis item as you would a scope to a rifle.",
	u"\n \nThis item can be used to pick open locked\ndoors or containers.\n \nLockpicking is silent, although it requires\nsubstantial mechanical skill to pick anything\nbut the simplest locks. This item modifies\nthe lockpicking chance by ", //JMich_SkillsModifiers: needs to be followed by a number",		// TODO.Translate
	u"\n \nThis item can be used to cut through wire fences.\n \nThis allows a character to rapidly move through\nfenced areas, possibly outflanking the enemy!",
	u"\n \nThis item can be used to smash open locked\ndoors or containers.\n \nLock-smashing requires substantial strength,\ngenerates a lot of noise, and can easily\ntire a character out. However, it is a good\nway to get through locks without superior skills or\ncomplicated tools. This item improves \nyour chance by ", //JMich_SkillsModifiers: needs to be followed by a number		// TODO.Translate
	u"\n \nThis item can be used to detect metallic objects\nunder the ground.\n \nNaturally, its primary function is to detect\nmines without the necessary skills to spot them\nwith the naked eye.\n \nMaybe you'll find some buried treasure too.",
	u"\n \nThis item can be used to detonate a bomb\nwhich has been set with a remote detonator.\n \nPlant the bomb first, then use the\nRemote Trigger item to set it off when the\ntime is right.",
	u"\n \nWhen attached to an explosive device and set up\nin the right position, this detonator can be triggered\nby a (separate) remote device.\n \nRemote Detonators are great for setting traps,\nbecause they only go off when you tell them to.\n \nAlso, you have plenty of time to get away!",
	u"\n \nWhen attached to an explosive device and set up\nin the right position, this detonator will count down\nfrom the set amount of time, and explode once the\ntimer expires.\n \nTimer Detonators are cheap and easy to install,\nbut you'll need to time them just right to give\nyourself enough chance to get away!",
	u"\n \nThis item contains gasoline (fuel).\n \nIt might come in handy if you ever\nneed to fill up a gas tank...",
	u"\n \nThis item contains various tools that can\nbe used to repair other items.\n \nA toolkit item is always required when setting\na character to repair duty. This item modifies\nthe effectiveness of repair by ", //JMich_SkillsModifiers: need to be followed by a number		// TODO.Translate
	u"\n \nWhen worn in a face-slot, this item provides\nthe ability to spot enemies through walls,\nthanks to their heat signature.",
	u"\n \nThis powerful device can be used to scan\nfor enemies using X-rays.\n \nIt will reveal all enemies within a certain radius\nfor a short period of time.\n \nKeep away from reproductive organs!",
	u"\n \nThis item contains fresh drinking water.\nUse when thirsty.",
	u"\n \nThis item contains liquor, alcohol, booze,\nwhatever you fancy calling it.\n \nUse with caution. Do not drink and drive.\nMay cause cirrhosis of the liver.",
	u"\n \nThis is a basic field medical kit, containing\nitems required to provide basic medical aid.\n \nIt can be used to bandage wounded characters\nand prevent bleeding.\n \nFor actual healing, use a proper Medical Kit\nand/or plenty of rest.",
	u"\n \nThis is a proper medical kit, which can\nbe used in surgery and other serious medicinal\npurposes.\n \nMedical Kits are always required when setting\na character to Doctoring duty.",
	u"\n \nThis item can be used to blast open locked\ndoors and containers.\n \nExplosives skill is required to avoid\npremature detonation.\n \nBlowing locks is a relatively easy way of quickly\ngetting through locked doors. However,\nit is very loud, and dangerous to most characters.",
	u"\n \nThis item will still your thirst\nif you drink it.",// TODO.Translate
	u"\n \nThis item will still your hunger\nif you eat it.",
	u"\n \nWith this ammo belt you can\nfeed someone else's MG.",
	u"\n \nYou can feed an MG with ammo\nbelts stored in this vest.",
	u"\n \nThis item improves your trap disarm chance by ",		// TODO.Translate
	u"\n \nThis item and everything attached/inside\nit is hidden from curious eyes.",	// TODO.Translate
	u"\n \nThis item cannot be damaged.",
	u"\n \nThis item is made of metal.\nIt takes less damage than other items.",
	u"\n \nThis item sinks when put in water.",
	u"\n \nThis item requires both hands to be used.",
	u"\n \nThis item will block your iron sights\nso you cannot use them.",
	u"\n \nThis ammo can destroy light walls\nand various other objects.",	// TODO.Translate
	u"\n \nIf worn on your face, this will lower\nthe chance to be infected by other people.",
	u"\n \nIf kept in your inventory, this will\nlower\nthe chance to be infected by other people.",
};

STR16 szUDBAdvStatsTooltipText[]=
{
	u"|A|c|c|u|r|a|c|y |M|o|d|i|f|i|e|r",
	u"|F|l|a|t |S|n|a|p|s|h|o|t |M|o|d|i|f|i|e|r",
	u"|P|e|r|c|e|n|t |S|n|a|p|s|h|o|t |M|o|d|i|f|i|e|r",
	u"|F|l|a|t |A|i|m|i|n|g |M|o|d|i|f|i|e|r",
	u"|P|e|r|c|e|n|t |A|i|m|i|n|g |M|o|d|i|f|i|e|r",
	u"|A|l|l|o|w|e|d |A|i|m|i|n|g |L|e|v|e|l|s |M|o|d|i|f|i|e|r",
	u"|A|i|m|i|n|g |C|a|p |M|o|d|i|f|i|e|r",
	u"|G|u|n |H|a|n|d|l|i|n|g |M|o|d|i|f|i|e|r",
	u"|D|r|o|p |C|o|m|p|e|n|s|a|t|i|o|n |M|o|d|i|f|i|e|r",
	u"|T|a|r|g|e|t |T|r|a|c|k|i|n|g |M|o|d|i|f|i|e|r",
	u"|D|a|m|a|g|e |M|o|d|i|f|i|e|r",
	u"|M|e|l|e|e |D|a|m|a|g|e |M|o|d|i|f|i|e|r",
	u"|R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|S|c|o|p|e |M|a|g|n|i|f|i|c|a|t|i|o|n |F|a|c|t|o|r",
	u"|P|r|o|j|e|c|t|i|o|n |F|a|c|t|o|r",
	u"|L|a|t|e|r|a|l |R|e|c|o|i|l |M|o|d|i|f|i|e|r",
	u"|V|e|r|t|i|c|a|l |R|e|c|o|i|l |M|o|d|i|f|i|e|r",
	u"|M|a|x|i|m|u|m |C|o|u|n|t|e|r|-|F|o|r|c|e |M|o|d|i|f|i|e|r",
	u"|C|o|u|n|t|e|r|-|F|o|r|c|e |A|c|c|u|r|a|c|y |M|o|d|i|f|i|e|r",
	u"|C|o|u|n|t|e|r|-|F|o|r|c|e |F|r|e|q|u|e|n|c|y |M|o|d|i|f|i|e|r",
	u"|T|o|t|a|l |A|P |M|o|d|i|f|i|e|r",
	u"|A|P|-|t|o|-|R|e|a|d|y |M|o|d|i|f|i|e|r",
	u"|S|i|n|g|l|e|-|a|t|t|a|c|k |A|P |M|o|d|i|f|i|e|r",
	u"|B|u|r|s|t |A|P |M|o|d|i|f|i|e|r",
	u"|A|u|t|o|f|i|r|e |A|P |M|o|d|i|f|i|e|r",
	u"|R|e|l|o|a|d |A|P |M|o|d|i|f|i|e|r",
	u"|M|a|g|a|z|i|n|e |S|i|z|e |M|o|d|i|f|i|e|r",
	u"|B|u|r|s|t |S|i|z|e |M|o|d|i|f|i|e|r",
	u"|H|i|d|d|e|n |M|u|z|z|l|e |F|l|a|s|h",
	u"|L|o|u|d|n|e|s|s |M|o|d|i|f|i|e|r",
	u"|I|t|e|m |S|i|z|e |M|o|d|i|f|i|e|r",
	u"|R|e|l|i|a|b|i|l|i|t|y |M|o|d|i|f|i|e|r",
	u"|W|o|o|d|l|a|n|d |C|a|m|o|u|f|l|a|g|e",
	u"|U|r|b|a|n |C|a|m|o|u|f|l|a|g|e",
	u"|D|e|s|e|r|t |C|a|m|o|u|f|l|a|g|e",
	u"|S|n|o|w |C|a|m|o|u|f|l|a|g|e",
	u"|S|t|e|a|l|t|h |M|o|d|i|f|i|e|r",
	u"|H|e|a|r|i|n|g |R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|G|e|n|e|r|a|l |V|i|s|i|o|n |R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|N|i|g|h|t|-|t|i|m|e |V|i|s|i|o|n |R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|D|a|y|-|t|i|m|e |V|i|s|i|o|n |R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|B|r|i|g|h|t|-|L|i|g|h|t |V|i|s|i|o|n |R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|C|a|v|e |V|i|s|i|o|n |R|a|n|g|e |M|o|d|i|f|i|e|r",
	u"|T|u|n|n|e|l |V|i|s|i|o|n",
	u"|M|a|x|i|m|u|m |C|o|u|n|t|e|r|-|F|o|r|c|e",
	u"|C|o|u|n|t|e|r|-|F|o|r|c|e |F|r|e|q|u|e|n|c|y",
	u"|T|o|-|H|i|t |B|o|n|u|s",
	u"|A|i|m |B|o|n|u|s",
	u"|S|i|n|g|l|e |S|h|o|t |T|e|m|p|e|r|a|t|u|r|e",		// TODO.Translate
	u"|C|o|o|l|d|o|w|n |F|a|c|t|o|r",
	u"|J|a|m |T|h|r|e|s|h|o|l|d",
	u"|D|a|m|a|g|e |T|h|r|e|s|h|o|l|d",
	u"|T|e|m|p|e|r|a|t|u|r|e |M|o|d|i|f|i|e|r",
	u"|C|o|o|l|d|o|w|n |M|o|d|i|f|i|e|r",
	u"|J|a|m |T|h|r|e|s|h|o|l|d |M|o|d|i|f|i|e|r",
	u"|D|a|m|a|g|e |T|h|r|e|s|h|o|l|d |M|o|d|i|f|i|e|r",
	u"|P|o|i|s|o|n |P|e|r|c|e|n|t|a|g|e",	// TODO.Translate
	u"|D|i|r|t |M|o|d|i|f|i|e|r",			// TODO.Translate
	u"|P|o|i|s|o|n |M|o|d|i|f|i|e|r",// TODO.Translate
	u"|F|o|o|d| |P|o|i|n|t|s",// TODO.Translate
	u"|D|r|i|n|k |P|o|i|n|t|s",// TODO.Translate
	u"|P|o|r|t|i|o|n |S|i|z|e",// TODO.Translate
	u"|M|o|r|a|l|e |M|o|d|i|f|i|e|r",// TODO.Translate
	u"|D|e|c|a|y |M|o|d|i|f|i|e|r",// TODO.Translate
	u"|B|e|s|t |L|a|s|e|r |R|a|n|g|e",// TODO.Translate
	u"|P|e|r|c|e|n|t |R|e|c|o|i|l |M|o|d|i|f|i|e|r",	// 65
};

// Alternate tooltip text for weapon Advanced Stats. Just different wording, nothing spectacular.
STR16 szUDBAdvStatsExplanationsTooltipText[]=
{
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies the weapon's Accuracy value.\n \nIncreased accuracy allows the gun to hit targets\nat longer ranges more often, assuming it is\nalso well-aimed.\n \nScale: -100 to +100.\nHigher is better.",
	u"\n \nThis item modifies the shooter's accuracy\nfor ANY shot with a ranged weapon by the\nlisted amount.\n \nScale: -100 to +100.\nHigher is better.",
	u"\n \nThis item modifies the shooter's accuracy\nfor ANY shot with a ranged weapon by the\nlisted percentage, based on their original accuracy.\n \nHigher is better.",
	u"\n \nThis item modifies the accuracy gained from each\nextra aiming level you pay for, when aiming\na ranged weapon, by the\nlisted amount.\n \nScale: -100 to +100.\nHigher is better.",
	u"\n \nThis item modifies the accuracy gained from each\nextra aiming level you pay for, when aiming\na ranged weapon, by the\nlisted percentage based on the original value.\n \nHigher is better.",
	u"\n \nThis item modifies the number of extra aiming\nlevels this gun can take.\n \nReducing the number of allowed aiming levels\nmeans that each level adds proportionally\nmore accuracy to the shot.\nTherefore, the FEWER aiming levels are allowed,\nthe faster you can aim this gun, without losing\naccuracy!\n \nLower is better.",
	u"\n \nThis item modifies the shooter's maximum accuracy\nwhen using ranged weapons, as a percentage\nof their original maximum accuracy.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies the weapon's Handling difficulty.\n \nBetter handling makes the gun more accurate to fire,\nwith or without extra aiming.\n \nNote that this is based on the gun's original\nGun Handling factor, which is higher for rifles and\nheavy weapons, and lower for pistols and small\nweapons.\n \nLower is better.",
	u"\n \nThis item modifies the difficulty of\ncompensating for shots beyond a weapon's range.\n \nA high bonus here can increase a weapon's\nnatural Maximum Range by at least a few tiles.\n \nHigher is better.",
	u"\n \nThis item modifies the difficulty of hitting\na moving target with a ranged weapon.\n \nA high bonus here can help hitting\nfast-moving targets, even at a distance.\n \nHigher is better.",
	u"\n \nThis item modifies the damage output of\nyour weapon, by the listed amount.\n \nHigher is better.",
	u"\n \nThis item modifies the damage output of\nyour melee weapon, by the listed amount.\n \nThis applies only to melee weapons, both sharp\nand blunt.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies its maximum effective range.\n \nMaximum Range mainly dictates how far a bullet\nfired from the weapon can fly before it begins\ndropping sharply towards the ground.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nprovides extra magnification, making shots at a distance\ncomparatively easier to make.\n \nNote that a high Magnification Factor is detrimental\nwhen used at targets CLOSER than the\noptimal distance.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nprojects a dot on the target, making it easier to hit.\n \nThe projection effect is only useful up to a given\ndistance, beyond which it begins to diminish and\neventually disappears.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon capable\nof Burst or Autofire modes, this item modifies\nthe weapon's Horizontal Recoil\nby the listed value.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
	u"\n \nWhen attached to a ranged weapon capable\nof Burst or Autofire modes, this item modifies\nthe weapon's Vertical Recoil\nby the listed value.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
	u"\n \nThis item modifies the shooter's ability to\ncope with recoil during Burst or Autofire volleys.\n \nWhen high, this can help a shooter to control\nguns with powerful recoil, even if the shooter\nhas low Strength.\n \nHigher is better.",
	u"\n \nThis item modifies the shooter's ability to\naccurately apply counter-force against a gun's\nrecoil, during Burst or Autofire volleys.\n \nA high bonus helps the shooter bring the gun's muzzle\nprecisely towards the target, even at longer ranges,\nmaking volleys more accurate as a result.\n \nHigher is better.",
	u"\n \nThis item modifies the shooter's ability to\nfrequently reasses how much counter-force they\nneed to apply against a gun's recoil, during Burst\nor Autofire volleys.\n \nHigher frequency makes volleys more accurate on the whole,\nand also makes longer volleys more accurate assuming\nthe shooter can overcome recoil correctly.\n \nHigher is better.",
	u"\n \nThis item directly modifies the amount of\nAPs the character gets at the start of each turn.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifiest the AP cost to bring the weapon to\n'Ready' mode.\n \nLower is better.",
	u"\n \nWhen attached to any weapon, this item\nmodifies the AP cost to make a single attack with\nthat weapon.\n \nNote that for Burst/Auto-capable weapons, the\ncost of using these modes is directly influenced\nby this modifier as well!\n \nLower is better.",
	u"\n \nWhen attached to a ranged weapon capable of\nBurst-fire mode, this item modifies the AP cost\nof firing a Burst.\n \nLower is better.",
	u"\n \nWhen attached to a ranged weapon capable of\nAuto-fire mode, this item modifies the AP cost\nof firing an Autofire Volley.\n \nNote that it does NOT modify the extra AP\ncost for adding bullets to the volley, only\nthe initial cost for starting the volley.\n \nLower is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies the AP cost of reloading the weapon.\n \nLower is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nchanges the size of magazines that can be loaded\ninto the weapon.\n \nThat weapon will now accept larger or smaller\nmagazines of the same caliber.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies the amount of bullets fired\nby the weapon in Burst mode.\n \nIf the weapon was not initially Burst-Capable, and the\nmodifier is positive, attaching it to the weapon\nwill enable burst-fire mode.\n \nConversely, if the weapon is initially Burst-Capable,\na high-enough negative modifier here can disable\nburst mode completely.\n \nHigher is USUALLY better. Of course, part of the\npoint in Burst Mode is to conserve bullets...",
	u"\n \nWhen attached to a ranged weapon, this item\nwill hide the weapon's muzzle flash.\n \nThis makes sure that enemies cannot spot the shooter\nif he is firing while hidden, and is especially\nimportant at night.",
	u"\n \nWhen attached to a weapon, this item modifies\nthe range at which firing the weapon can be\nheard by both enemies and mercs.\n \nIf this modifier drops the weapon's Loudness value\nto 0, the weapon becomes completely silent.\n \nLower is better.",
	u"\n \nThis item modifies the size of any item it\nis attached to.\n \nSize is important when using the New Inventory system,\nwhere pockets only accept items of specific sizes and shapes.\n \nIncreasing an item's size makes it too big for some pockets\nit used to fit into.\n \nConversely, making an item smaller means it will fit into\nmore pockets, and pockets will be able to contain\nmore of it.\n \nLower is generall better.",
	u"\n \nWhen attached to any weapon, this item modifies\nthat weapon's Reliability value.\n \nIf positive, the weapon's condition will deteriorate\nslower when used in combat. Otherwise, the\nweapon deteriorates faster.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's camouflage in\nwoodland backgrounds.\n \nTo make good on a positive Woodland Camo modifier, the\nwearer needs to stay close to trees or tall grass.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's camouflage in\nurban backgrounds.\n \nTo make good on a positive Urban Camo modifier, the\nwearer needs to stay close to asphalt or concrete.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's camouflage in\ndesert backgrounds.\n \nTo make good on a positive Desert Camo modifier, the\nwearer needs to stay close to sand, gravel, or\ndesert vegetation.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's camouflage in\nsnowy backgrounds.\n \nTo make good on a positive Snow Camo modifier, the\nwearer needs to stay close to snowy tiles.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's stealth ability by\nmaking it more difficult to HEAR the character moving\nwhile in Sneaking mode.\n \nNote that this does NOT change a character's visibility,\nonly the amount of noise they make while sneaking.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's Hearing Range by the\nlisted percent.\n \nA positive bonus makes it possible to hear noises\nfrom a greater distance.\n \nConversely, a negative modifier impairs the wearer's hearing.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's Vision Range by the\nlisted percent.\n \nThis General modifier works in all conditions.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's Vision Range by the\nlisted percent.\n \nThis Night-Vision modifier works only when light\nlevels are sufficiently low.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's Vision Range by the\nlisted percent.\n \nThis Day-Vision modifier works only when light\nlevels are average or higher.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's Vision Range by the\nlisted percent.\n \nThis Bright-Vision modifier works only when light\nlevels are very high, for example when looking\ninto tiles lit by Break-Lights or at high noon.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it modifies the wearer's Vision Range by the\nlisted percent.\n \nThis Cave-Vision modifier works only in the dark\nand only underground.\n \nHigher is better.",
	u"\n \nWhen this item is worn, or attached to a worn\nitem, it changes the wearer's field-of-view.\n \nNarrowing the field of view shortens sightrange to\neither side.\n \nLower is better.",
	u"\n \nThis is the shooter's ability to\ncope with recoil during Burst or Autofire volleys.\n \n\n \nHigher is better.",
	u"\n \nThis is the shooter's ability to\nfrequently reasses how much counter-force they\nneed to apply against a gun's recoil, during Burst\nor Autofire volleys.\n \nLower frequency makes volleys more accurate on the whole,\nand also makes longer volleys more accurate assuming\nthe shooter can overcome recoil correctly.\n \nLower is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies the weapon's CTH value.\n \nIncreased CTH allows the gun to hit targets\nmore often, assuming it is also well-aimed.\n \nHigher is better.",
	u"\n \nWhen attached to a ranged weapon, this item\nmodifies the weapon's Aim Bonus.\n \nIncreased Aim Bonus allows the gun to hit\ntargets at longer ranges more often, assuming\nit is also well-aimed.\n \nHigher is better.",
	u"\n \nA single shot causes this much heat.\nAmmunition types and attachments can\naffect this value.\n \nLower is better.",					// TODO.Translate
	u"\n \nEvery turn, the temperature is lowered\nby this amount.\n \nHigher is better.",
	u"\n \nIf an item's temperature is above this,\nit will jam more frequently.\n \nHigher is better.",
	u"\n \nIf an item's temperature is above this,\nit will be damaged more easily.\n \nHigher is better.",
	u"\n \nA gun's single shot temperature is\nincreased by this percentage.\n \nLower is better.",
	u"\n \nA gun's cooldown factor is\nincreased by this percentage.\n \nHigher is better.",
	u"\n \nA gun's jam threshold is\nincreased by this percentage.\n \nHigher is better.",
	u"\n \nA gun's damage threshold is\nincreased by this percentage.\n \nHigher is better.",
	u"\n \nThis is the percentage of damage dealt\nby this item that will be poisonous.\n\nUsefulness depends on wether enemy\nhas poison resistance or absorption.",	// TODO.Translate
	u"\n \nA single shot causes this much dirt.\nAmmunition types and attachments can\naffect this value.\n \nLower is better.",	// TODO.Translate
	u"\n \nWhen this item is eaten\nit causes that much poison.\n \nLower is better.",	// TODO.Translate
	u"\n \nAmount of energy in kcal.\n \nHigher is better.",	// TODO.Translate
	u"\n \nAmount of water in liter.\n \nHigher is better.",	// TODO.Translate
	u"\n \nThe percentage of the item\nthat will be eaten at once.\n \nLower is better.",	// TODO.Translate
	u"\n \nMorale is adjusted by this amount.\n \nHigher is better.",	// TODO.Translate
	u"\n \nThis item becomes stale over time.\nIf more then 50% is molded it becomes poisoneous.\nThis is the rate at which mold is generated.\nLower is better.",	// TODO.Translate
	u"\n \nWhen attached to a ranged weapon capable\nof Burst or Autofire modes, this item modifies\nthe weapon's Recoil by the listed percentage.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
};

STR16 szUDBAdvStatsExplanationsTooltipTextForWeapons[]=
{
	u"\n \nThis weapon's accuracy is being modified by\nan ammo, attachment, or built-in attributes.\n \nIncreased accuracy allows the gun to hit targets\nat longer ranges more often, assuming it is\nalso well-aimed.\n \nScale: -100 to +100.\nHigher is better.",
	u"\n \nThis weapon modifies its shooter's accuracy\nwith ANY shot by the listed amount.\n \nScale: -100 to +100.\nHigher is better.",
	u"\n \nThis weapon modifies its shooter's accuracy\nwith ANY shot by the listed percentage\nbased on the shooter's original accuracy.\n \nHigher is better.",
	u"\n \nThis weapon modifies the amount of accuracy\ngained from each extra aiming level you\npay for by the listed amount.\n \nScale: -100 to +100.\nHigher is better.",
	u"\n \nThis weapon modifies the amount of accuracy\ngained from each extra aiming level you\npay for by the listed percentage, based\non the shooter's original accuracy.\n \nHigher is better.",
	u"\n \nThe number of Extra Aiming Levels allowed\nfor this gun has been modified by its ammo,\nattachments, or built-in attributes.\nIf the number of levels is being reduced, the gun is\nfaster to aim without being any less accurate.\n \nConversely, if the number of levels is increased,\nthe gun becomes slower to aim without being\nmore accurate.\n \nLower is better.",
	u"\n \nThis weapon modifies the shooter's maximum\naccuracy, as a percentage of the shooter's original\nmaximum accuracy.\n \nHigher is better.",
	u"\n \nThis weapon's attachments or inherent abilities\nmodify the weapon's Handling difficulty.\n \nBetter handling makes the gun more accurate to fire,\nwith or without extra aiming.\n \nNote that this is based on the gun's original\nGun Handling factor, which is higher for rifles and\nheavy weapons, and lower for pistols and small\nweapons.\n \nLower is better.",
	u"\n \nThis weapon's ability to compensate for shots\nbeyond its maximum range is being modified by\nattachments or the weapon's inherent abilities.\n \nA high bonus here can increase a weapon's\nnatural Maximum Range by at least a few tiles.\n \nHigher is better.",
	u"\n \nThis weapon's ability to hit moving targets\nat a distance is being modified by attachments\nor the weapon's inherent abilities.\n \nA high bonus here can help hitting\nfast-moving targets, even at a distance.\n \nHigher is better.",
	u"\n \nThis weapon's damage output is being modified\nby its ammo, attachments, or inherent abilities.\n \nHigher is better.",
	u"\n \nThis weapon's melee-combat damage output is being\nmodified by its ammo, attachments, or inherent abilities.\n \nThis applies only to melee weapons, both sharp\nand blunt.\n \nHigher is better.",
	u"\n \nThis weapon's maximum range has been increased\nor decreased thanks to its ammo, attachments,\nor inherent abilities.\n \nMaximum Range mainly dictates how far a bullet\nfired from the weapon can fly before it begins\ndropping sharply towards the ground.\n \nHigher is better.",
	u"\n \nThis weapon is equipped with optical magnification,\nmaking shots at a distance comparatively easier to make.\n \nNote that a high Magnification Factor is detrimental\nwhen used at targets CLOSER than the\noptimal distance.\n \nHigher is better.",
	u"\n \nThis weapon is equipped with a projection device\n(possibly a laser), which projects a dot on\nthe target, making it easier to hit.\n \nThe projection effect is only useful up to a given\ndistance, beyond which it begins to diminish and\neventually disappears.\n \nHigher is better.",
	u"\n \nThis weapon's horizontal recoil strength is being\nmodified by its ammo, attachments, or inherent\nabilities.\n \nThis has no effect if the weapon lacks both\nBurst and Auto-Fire modes.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
	u"\n \nThis weapon's vertical recoil strength is being\nmodified by its ammo, attachments, or inherent\nabilities.\n \nThis has no effect if the weapon lacks both\nBurst and Auto-Fire modes.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
	u"\n \nThis weapon modifies the shooter's ability to\ncope with recoil during Burst or Autofire volleys,\ndue to its attachments, ammo, or inherent abilities.\n \nWhen high, this can help a shooter to control\nguns with powerful recoil, even if the shooter\nhas low Strength.\n \nHigher is better.",
	u"\n \nThis weapon modifies the shooter's ability to\naccurately apply counter-force against its\nrecoil, due to its attachments, ammo, or inherent abilities.\n \nNaturally, this has no effect if the weapon lacks\nboth Burst and Auto-Fire modes.\n \nA high bonus helps the shooter bring the gun's muzzle\nprecisely towards the target, even at longer ranges,\nmaking volleys more accurate as a result.\n \nHigher is better.",
	u"\n \nThis weapon modifies the shooter's ability to\nfrequently reasses how much counter-force they\nneed to apply against a gun's recoil, due to its\nattachments, ammo, or inherent abilities.\n \nNaturally, this has no effect if the weapon lacks\nboth Burst and Auto-Fire modes.\n \nHigher frequency makes volleys more accurate on the whole,\nand also makes longer volleys more accurate assuming\nthe shooter can overcome recoil correctly.\n \nHigher is better.",
	u"\n \nWhen held in hand, this weapon modifies the amount of\nAPs its user gets at the start of each turn.\n \nHigher is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe AP cost to bring this weapon to 'Ready' mode has\nbeen modified.\n \nLower is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe AP cost to make a single attack with this\nweapon has been modified.\n \nNote that for Burst/Auto-capable weapons, the\ncost of using these modes is directly influenced\nby this modifier as well!\n \nLower is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe AP cost to fire a Burst with this weapon has\nbeen modified.\n \nNaturally, this has no effect if the weapon is not\ncapable of Burst fire.\n \nLower is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe AP cost to fire an Autofire Volley with this weapon\nhas been modified.\n \nNaturally, this has no effect if the weapon is not\ncapable of Auto Fire.\n \nNote that it does NOT modify the extra AP\ncost for adding bullets to the volley, only\nthe initial cost for starting the volley.\n \nLower is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe AP cost of reloading this weapon has been modified.\n \nLower is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe size of magazines that can be loaded into this\nweapon has been modified.\n \nThe weapon will now accept larger or smaller\nmagazines of the same caliber.\n \nHigher is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthe amount of bullets fired by this weapon in Burst mode\nhas been modified.\n \nIf the weapon was not initially Burst-Capable, and the\nmodifier is positive, then this is what\ngives the weapon its burst-fire capability.\n \nConversely, if the weapon was initially Burst-Capable,\na high-enough negative modifier here may have\ndisabled burst mode entirely for this weapon.\n \nHigher is USUALLY better. Of course, part of the\npoint in Burst Mode is to conserve bullets...",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthis weapon produces no muzzle flash.\n \nThis makes sure that enemies cannot spot the shooter\nif he is firing while hidden, and is especially\nimportant at night.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthis weapon's loudness has been modified. The distance\nat which enemies and mercs can hear the weapon being\nused has subsequently changed.\n \nIf this modifier drops the weapon's Loudness value\nto 0, the weapon becomes completely silent.\n \nLower is better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthis weapon's size category has changed.\n \nSize is important when using the New Inventory system,\nwhere pockets only accept items of specific sizes and shapes.\n \nIncreasing an item's size makes it too big for some pockets\nit used to fit into.\n \nConversely, making an item smaller means it will fit into\nmore pockets, and pockets will be able to contain\nmore of it.\n \nLower is generall better.",
	u"\n \nDue to its attachments, ammo or inherent abilities,\nthis weapon's reliability has been modified.\n \nIf positive, the weapon's condition will deteriorate\nslower when used in combat. Otherwise, the\nweapon deteriorates faster.\n \nHigher is better.",
	u"\n \nWhen this weapon is held in hand, it modifies the\nsoldier's camouflage in woodland backgrounds.\n \nTo make good on a positive Woodland Camo modifier, the\nwearer needs to stay close to trees or tall grass.\n \nHigher is better.",
	u"\n \nWhen this weapon is held in hand, it modifies the\nsoldier's camouflage in urban backgrounds.\n \nTo make good on a positive Urban Camo modifier, the\nwearer needs to stay close to asphalt or concrete.\n \nHigher is better.",
	u"\n \nWhen this weapon is held in hand, it modifies the\nsoldier's camouflage in desert backgrounds.\n \nTo make good on a positive Desert Camo modifier, the\nwearer needs to stay close to sand, gravel, or\ndesert vegetation.\n \nHigher is better.",
	u"\n \nWhen this weapon is held in hand, it modifies the\nsoldier's camouflage in snowy backgrounds.\n \nTo make good on a positive Snow Camo modifier, the\nwearer needs to stay close to snowy tiles.\n \nHigher is better.",
	u"\n \nWhen this weapon is held in hand, it modifies the\nsoldier's stealth ability by making it\nmore or less difficult to HEAR the character moving\nwhile in Sneaking mode.\n \nNote that this does NOT change a character's visibility,\nonly the amount of noise they make while sneaking.\n \nHigher is better.",
	u"\n \nWhen this weapon is held in hand, it modifies the\nsoldier's Hearing Range by the listed percent.\n \nA positive bonus makes it possible to hear noises\nfrom a greater distance.\n \nConversely, a negative modifier impairs the wearer's hearing.\n \nHigher is better.",
	u"\n \nWhen this weapon is raised to the shooting position,\nit modifies the wearer's Vision Range by the\nlisted percent, thanks to attachments or\ninherent properties of the weapon.\n \nThis General modifier works in all conditions.\n \nHigher is better.",
	u"\n \nWhen this weapon is raised to the shooting position,\nit modifies the wearer's Vision Range by the\nlisted percent, thanks to attachments or\ninherent properties of the weapon.\n \nThis Night-Vision modifier works only when light\nlevels are sufficiently low.\n \nHigher is better.",
	u"\n \nWhen this weapon is raised to the shooting position,\nit modifies the wearer's Vision Range by the\nlisted percent, thanks to attachments or\ninherent properties of the weapon.\n \nThis Day-Vision modifier works only when light\nlevels are average or higher.\n \nHigher is better.",
	u"\n \nWhen this weapon is raised to the shooting position,\nit modifies the wearer's Vision Range by the\nlisted percent, thanks to attachments or\ninherent properties of the weapon.\n \nThis Bright-Vision modifier works only when light\nlevels are very high, for example when looking\ninto tiles lit by Break-Lights or at high noon.\n \nHigher is better.",
	u"\n \nWhen this weapon is raised to the shooting position,\nit modifies the wearer's Vision Range by the\nlisted percent, thanks to attachments or\ninherent properties of the weapon.\n \nThis Cave-Vision modifier works only in the dark\nand only underground.\n \nHigher is better.",
	u"\n \nWhen this weapon is raised to the shooting position,\nit changes the wearer's field-of-view.\n \nNarrowing the field of view shortens sightrange to\neither side.\n \nHigher is better.",
	u"\n \nThis is the shooter's ability to\ncope with recoil during Burst or Autofire volleys.\n \nHigher is better.",
	u"\n \nThis is the shooter's ability to\nfrequently reasses how much counter-force they\nneed to apply against a gun's recoil.\n \nNaturally, this has no effect if the weapon lacks\nboth Burst and Auto-Fire modes.\n \nLower frequency makes volleys more accurate on the whole,\nand also makes longer volleys more accurate assuming\nthe shooter can overcome recoil correctly.\n \nLower is better.",
	u"\n \nThis weapon's to-hit is being modified by\nan ammo, attachment, or built-in attributes.\n \nIncreased To-Hit allows the gun to hit targets\nmore often, assuming it is also well-aimed.\n \nHigher is better.",
	u"\n \nThis weapon's Aim Bonus is being modified by\nan ammo, attachment, or built-in attributes.\n \nIncreased Aim Bonus allows the gun to hit\ntargets at longer ranges more often, assuming\nit is also well-aimed.\n \nHigher is better.",
	u"\n \nA single shot causes this much heat.\nThe type of ammunition can affect this value.\n \nLower is better.",					// TODO.Translate
	u"\n \nEvery turn, the temperature is lowered\nby this amount.\nWeapon attachments can affect this.\n \nHigher is better.",
	u"\n \nIf a gun's temperature is above this,\nit will jam more frequently.",
	u"\n \nIf a gun's temperature is above this,\nit will be damaged more easily.",
	u"\n \nThis weapon's recoil strength is being\nmodified by this percentage value by its ammo,\nattachments, or inherent abilities.\n \nThis has no effect if the weapon lacks both\nBurst and Auto-Fire modes.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
};

// HEADROCK HAM 4: Text for the new CTH indicator.
STR16 gzNCTHlabels[]=
{
	u"SINGLE",
	u"AP",
};
//////////////////////////////////////////////////////
// HEADROCK HAM 4: End new UDB texts and tooltips
//////////////////////////////////////////////////////

// TODO.Translate
// HEADROCK HAM 5: Screen messages for sector inventory sorting reports.
STR16 gzMapInventorySortingMessage[] =
{
	u"Finished sorting ammo into crates in sector %c%d.",
	u"Finished removing attachments from items in sector %c%d.",
	u"Finished ejecting ammo from weapons in sector %c%d.",
	u"Finished stacking and merging all items in sector %c%d.",
};

STR16 gzMapInventoryFilterOptions[] =
{
	u"Show all",
	u"Guns",
	u"Ammo",
	u"Explosives",
	u"Melee Weapons",
	u"Armor",
	u"LBE",
	u"Kits",
	u"Misc. Items",
	u"Hide all",
};

// Flugente: Temperature-based text similar to HAM 4's condition-based text.
STR16 gTemperatureDesc[] =			// TODO.Translate
{
	u"Temperature is ",
	u"very low",
	u"low",
	u"medium",
	u"high",
	u"very high",
	u"dangerous",
	u"CRITICAL",
	u"DRAMATIC",
	u"unknown",
	u"."
};

// TODO.Translate
// Flugente: food condition texts
STR16 gFoodDesc[] =
{
	u"Food is ",
	u"fresh",
	u"good",
	u"ok",
	u"stale",
	u"shabby",
	u"rotting",
	u"."
};

// TODO.Translate
CHAR16* ranks[] = 
{	u"",			//ExpLevel 0
	u"Pvt. ",		//ExpLevel 1
	u"Pfc. ",		//ExpLevel 2
	u"Cpl. ",		//ExpLevel 3
	u"Sgt. ",		//ExpLevel 4
	u"Lt. ",		//ExpLevel 5
	u"Cpt. ",		//ExpLevel 6
	u"Maj. ",		//ExpLevel 7
	u"Lt.Col. ",	//ExpLevel 8
	u"Col. ",		//ExpLevel 9
	u"Gen. "		//ExpLevel 10
};

STR16	gzNewLaptopMessages[]=
{
	u"Ask about our special offer!",
	u"Temporarily Unavailable",
	u"This special press preview of Jagged Alliance 2: Unfinished Business contains the only first 6 sector maps. The final version of the game will feature many more - please see the included readme file for details.",
};

STR16	zNewTacticalMessages[]=
{
	//L"Range to target: %d tiles, Brightness: %d/%d",
	u"Attaching the transmitter to your laptop computer.",
	u"You cannot afford to hire %s",
	u"For a limited time, the above fee covers the cost of the entire mission and includes the equipment listed below.",
	u"Hire %s now and take advantage of our unprecedented 'one fee covers all' pricing.  Also included in this unbelievable offer is the mercenary's personal equipment at no charge.",
	u"Fee",
	u"There is someone else in the sector...",
	//L"Gun Range: %d tiles, Chance to hit: %d percent",
	u"Display Cover",
	u"Line of Sight",
	u"New Recruits cannot arrive there.",
	u"Since your laptop has no transmitter, you won't be able to hire new team members.  Perhaps this would be a good time to load a saved game or start over!",
	u"%s hears the sound of crumpling metal coming from underneath Jerry's body.  It sounds disturbingly like your laptop antenna being crushed.",  //the %s is the name of a merc.  @@@  Modified
	u"After scanning the note left behind by Deputy Commander Morris, %s senses an oppurtinity.  The note contains the coordinates for launching missiles against different towns in Arulco.  It also gives the coodinates of the origin - the missile facility.",
	u"Noticing the control panel, %s figures the numbers can be reversed, so that the missile might destroy this very facility.  %s needs to find an escape route.  The elevator appears to offer the fastest solution...",
	u"This is an IRON MAN game and you cannot save when enemies are around.",	//	@@@  new text
	u"(Cannot save during combat)", //@@@@ new text
	u"The current campaign name is greater than 30 characters.",							// @@@ new text
	u"The current campaign cannot be found.",																	// @@@ new text
	u"Campaign: Default ( %S )",																							// @@@ new text
	u"Campaign: %S",																													// @@@ new text
	u"You have selected the campaign %S. This campaign is a player-modified version of the original Unfinished Business campaign. Are you sure you wish to play the %S campaign?",			// @@@ new text
	u"In order to use the editor, please select a campaign other than the default.",		///@@new
	// anv: extra iron man modes
	u"This is a SOFT IRON MAN game and you cannot save during turn-based combat.",	// TODO.Translate	
	u"This is an EXTREME IRON MAN game and you can only save once per day, at %02d:00.",	// TODO.Translate
};

// The_bob : pocket popup text defs	// TODO.Translate
STR16	gszPocketPopupText[]=
{
	u"Grenade launchers",	// POCKET_POPUP_GRENADE_LAUNCHERS,
	u"Rocket launchers",	// POCKET_POPUP_ROCKET_LAUNCHERS
	u"Melee & thrown weapons",	// POCKET_POPUP_MEELE_AND_THROWN
	u"- no matching ammo -",	//POCKET_POPUP_NO_AMMO
	u"- no guns in inventory -",	//POCKET_POPUP_NO_GUNS
	u"more...",		//POCKET_POPUP_MOAR
};

// Flugente: externalised texts for some features	// TODO.Translate
STR16	szCovertTextStr[]=
{
	u"%s has camo!",
	u"%s has a backpack!",
	u"%s is seen carrying a corpse!",
	u"%s's %s is suspicious!",
	u"%s's %s is considered military hardware!",
	u"%s carries too many guns!",
	u"%s's %s is too advanced for an %s soldier!",
	u"%s's %s has too many attachments!",
	u"%s was seen performing suspicious activities!",
	u"%s does not look like a civilian!",
	u"%s bleeding was discovered!",
	u"%s is drunk and doesn't behave like a soldier!",
	u"On closer inspection, %s's disguise does not hold!",
	u"%s isn't supposed to be here!",
	u"%s isn't supposed to be here at this time!",
	u"%s was seen near a fresh corpse!",
	u"%s equipment raises a few eyebrows!",
	u"%s is seen targetting %s!",
	u"%s has seen through %s's disguise!",
	u"No clothes item found in Items.xml!",
	u"This does not work with the old trait system!",
	u"Not enough APs!",
	u"Bad palette found!",
	u"You need the covert skill to do this!",
	u"No uniform found!",
	u"%s is now disguised as a civilian.",
	u"%s is now disguised as a soldier.",
	u"%s wears a disorderly uniform!",
	u"In retrospect, asking for surrender in disguise wasn't the best idea...",
	u"%s was uncovered!",
	u"%s's disguise seems to be ok...",
	u"%s's disguise will not hold.",
	u"%s was caught stealing!",
	u"%s tried to manipulate %s's inventory.",
	u"An elite soldier did not recognize %s!",	// TODO.Translate
	u"A officer knew %s was unfamiliar!",
};

STR16	szCorpseTextStr[]=
{
	u"No head item found in Items.xml!",
	u"Corpse cannot be decapitated!",
	u"No meat item found in Items.xml!",
	u"Not possible, you sick, twisted individual!",
	u"No clothes to take!",
	u"%s cannot take clothes off of this corpse!",
	u"This corpse cannot be taken!",
	u"No free hand to carry corpse!",
	u"No corpse item found in Items.xml!",
	u"Invalid corpse ID!",
};

STR16	szFoodTextStr[]=
{
	u"%s does not want to eat %s",
	u"%s does not want to drink %s",
	u"%s ate %s",
	u"%s drank %s",
	u"%s's strength was damaged due to being overfed!",
	u"%s's strength was damaged due to lack of nutrition!",
	u"%s's health was damaged due to being overfed!",
	u"%s's health was damaged due to lack of nutrition!",
	u"%s's strength was damaged due to excessive drinking!",
	u"%s's strength was damaged due to lack of water!",
	u"%s's health was damaged due to excessive drinking!",
	u"%s's health was damaged due to lack of water!",
	u"Sectorwide canteen filling not possible, Food System is off!"
};

// TODO.Translate
STR16	szPrisonerTextStr[]=
{
	u"%d officers, %d elites, %d regulars and %d admins were interrogated.",
	u"%d prisoners paid ransom money.",
	u"%d prisoners revealed enemy positions.",
	u"%d officers, %d elites, %d regulars and %d admins joined our cause.",
	u"Prisoners start a massive riot in %s!",
	u"%d prisoners were sent to %s!",
	u"Prisoners have been released!",
	u"The army now occupies the prison in %s, the prisoners were freed!",
	u"The enemy refuses to surrender!",
	u"The enemy refuses to take you as prisoners - they prefer you dead!",
	u"This behaviour is set OFF in your ini settings.",
	u"%s has freed %s!",
	u"A prisoner revealed the location of a high-ranking army officer in %s!",	// TODO.Translate
};

STR16	szMTATextStr[]=	// TODO.Translate
{
	u"nothing",
	u"building a fortification",
	u"removing a fortification",
	u"filling sandbags",
	u"%s had to stop %s.",
	u"The selected barricade cannot be built in this sector",	// TODO.Translate
};

STR16	szInventoryArmTextStr[]= // TODO.Translate
{
	u"Blow up (%d AP)",
	u"Blow up",
	u"Arm (%d AP)",
	u"Arm",
	u"Disarm (%d AP)",
	u"Disarm",
};

// TODO.Translate
STR16		szBackgroundText_Flags[]=
{
	u" might consume drugs in inventory\n",
	u" disregard for all other backgrounds\n",
	u" +1 level in  underground sectors\n",
	u" might steal items\n",

	u" +1 traplevel to planted bombs\n",
	u" spreads corruption to nearby mercs\n",
	u" female only",							// won't show up, text exists for compatibility reasons
	u" male only",								// won't show up, text exists for compatibility reasons

	u" huge loyality penalty in all towns if we die\n",		// TODO.Translate
};

// TODO.Translate
STR16	szBackgroundText_Value[]=
{
	u" %s%d%% APs in polar sectors\n",
	u" %s%d%% APs in desert sectors\n",	
	u" %s%d%% APs in swamp sectors\n",
	u" %s%d%% APs in urban sectors\n",
	u" %s%d%% APs in river sectors\n",
	u" %s%d%% APs in tropical sectors\n",
	u" %s%d%% APs in coastal sectors\n",
	u" %s%d%% APs in mountainous sectors\n",

	u" %s%d%% agility stat\n",
	u" %s%d%% dexterity stat\n",
	u" %s%d%% strength stat\n",
	u" %s%d%% leadership stat\n",
	u" %s%d%% marksmanship stat\n",
	u" %s%d%% mechanical stat\n",	
	u" %s%d%% explosives stat\n",
	u" %s%d%% medical stat\n",
	u" %s%d%% wisdom stat\n",

	u" %s%d%% APs on rooftops\n",
	u" %s%d%% APs needed to swim\n",
	u" %s%d%% APs needed for fortification actions\n",
	u" %s%d%% APs needed for mortars\n",
	u" %s%d%% APs needed to access inventory\n",
	u" looks in other direction on airdrops\n %s%d%% APs after airdrop\n",
	u" %s%d%% APs on first turn when assaulting a sector\n",
		
	u" %s%d%% travel speed on foot\n",
	u" %s%d%% travel speed on land vehicles\n",
	u" %s%d%% travel speed on air vehicles\n",
	u" %s%d%% travel speed on water vehicles\n",

	u" %s%d%% poison resistance\n",
	u" %s%d%% fear resistance\n",
	u" %s%d%% suppression resistance\n",
	u" %s%d%% physical resistance\n",
	u" %s%d%% alcohol resistance\n",
	u" %s%d%% disease resistance\n",	// TODO.Translate

	u" %s%d%% interrogation effectiveness\n",
	u" %s%d%% prison guard strength\n",
	u" %s%d%% better prices when trading guns and ammo\n",
	u" %s%d%% better prices when trading armour, lbe, blades, kits etc.\n",
	u" %s%d%% team capitulation strength if we lead negotiations\n",
	u" %s%d%% faster running\n",
	u" %s%d%% bandaging speed\n",
	u" drinking restores %s%d%% energy\n",
	u" %s%d%% strength to carry items\n",
	u" %s%d%% food consumption\n",
	u" %s%d%% water consumption\n",
	u" %s%d need for sleep\n",
	u" %s%d%% melee damage\n",	
	u" %s%d%% cth with blades\n",
	u" %s%d%% camo effectiveness\n",
	u" %s%d%% stealth\n",
	u" %s%d%% max CTH\n",
	u" %s%d hearing range during the night\n",
	u" %s%d hearing range during the day\n",
	u" %s%d effectivity at disarming traps\n",	// TODO.Translate

	u" %s%d%% effectiveness to friendly approach\n",
	u" %s%d%% effectiveness to direct approach\n",
	u" %s%d%% effectiveness to threaten approach\n",
	u" %s%d%% effectiveness to recruit approach\n",

	u" %s%d%% chance of success with door breaching charges\n",
	u" %s%d%% cth with firearms against creatures\n",
	u" %s%d%% insurance cost\n",
	u" %s%d%% effectiveness as spotter for fellow snipers\n",	// TODO.Translate
	u" %s%d%% effectiveness at diagnosing diseases\n",	// TODO.Translate
	u" %s%d%% effectiveness at treating population against diseases\n",

	u" dislikes some other backgrounds",	// TODO.Translate
};

STR16		szBackgroundTitleText[] =	// TODO.Translate
{
	u"I.M.P. Background",
};

// Flugente: personality
STR16		szPersonalityTitleText[] =	// TODO.Translate
{
	u"I.M.P. Prejudices",
};

STR16		szPersonalityDisplayText[]=	// TODO.Translate
{
	u"You look",
	u"and appearance is",
	u"important to you.",
	u"You have",
	u"and care",
	u"about that.",
	u"You are",
	u"and hate everyone",
	u".",
	u"racist against non-",
	u"people.",
};

// texts showing up when hovering over the box, used to explain what a selection does. Do not use more than 200 characters!
STR16		szPersonalityHelpText[]=
{
	u"How do you look?",
	u"How important are the looks of others to you?",
	u"What are your manners?",
	u"How important are the manners of other people to you?",
	u"What is your nationality?",
	u"What nation o you dislike?",
	u"How much do you dislike that nation?",
	u"How racist are you?",
	u"What is your race? You will be\nracist against all other races.",
	u"How sexist are you against the other gender?",
};

STR16		szRaceText[]=
{
	u"white",
	u"black",
	u"asian",
	u"eskimo",
	u"hispanic",
};

STR16		szAppearanceText[]=
{
	u"average",
	u"ugly",
	u"homely",
	u"attractive",
	u"like a babe",
};

STR16		szRefinementText[]=
{
	u"average manners",
	u"manners of a slob",
	u"manners of a snob",
};

STR16		szRefinementTextTypes[] =	// TODO.Translate
{
	u"normal people",
	u"slobs",
	u"snobs",
};

STR16		szNationalityText[]=
{
	u"American",		// 0
	u"Arab",
	u"Australian",
	u"British",
	u"Canadian",
	u"Cuban",			// 5
	u"Danish",
	u"French",
	u"Russian",
	u"Nigerian",
	u"Swiss",			// 10
	u"Jamaican",
	u"Polish",
	u"Chinese",
	u"Irish",
	u"South African",	// 15
	u"Hungarian",
	u"Scottish",
	u"Arulcan",
	u"German",
	u"African",			// 20
	u"Italian",
	u"Dutch",
	u"Romanian",
	u"Metaviran",

	// newly added from here on
	u"Greek",			// 25
	u"Estonian",
	u"Venezuelan",
	u"Japanese",
	u"Turkish",
	u"Indian",			// 30
	u"Mexican",
	u"Norwegian",
	u"Spanish",
	u"Brasilian",
	u"Finnish",			// 35
	u"Iranian",
	u"Israeli",
	u"Bulgarian",
	u"Swedish",
	u"Iraqi",			// 40
	u"Syrian",
	u"Belgian",
	u"Portoguese",
};

STR16		szNationalityTextAdjective[] = // TODO.Translate
{
	u"americans",		// 0
	u"arabs",
	u"australians",
	u"britains",
	u"canadians",
	u"cubans",			// 5
	u"danes",
	u"frenchmen",
	u"russians",
	u"nigerians",
	u"swiss",			// 10
	u"jamaicans",
	u"poles",
	u"chinese",
	u"irishmen",
	u"south africans",	// 15
	u"hungarians",
	u"scotsmen",
	u"arulcans",
	u"germans",
	u"africans",			// 20
	u"italians",
	u"dutchmen",
	u"romanians",
	u"metavirans",

	// newly added from here on
	u"greek",			// 25
	u"estonians",
	u"venezuelans",
	u"japanese",
	u"turks",
	u"indians",			// 30
	u"mexicans",
	u"norwegians",
	u"spaniards",
	u"brasilians",
	u"finns",			// 35
	u"iranians",
	u"israelis",
	u"bulgarians",
	u"swedes",
	u"iraqis",			// 40
	u"syrians",
	u"belgians",
	u"portoguese",
};

// special text used if we do not hate any nation (value of -1)
STR16		szNationalityText_Special[]=
{
	u"and do not hate any other nationality.",		// used in personnel.cpp
	u"of no origin",		// used in IMP generation
};

STR16		szCareLevelText[]=
{
	u"not",
	u"somewhat",
	u"extremely",
};

STR16		szRacistText[]=
{
	u"not",
	u"somewhat",
	u"very",
};

STR16		szSexistText[]=
{
	u"no sexist",
	u"somewhat sexist",
	u"very sexist",
	u"a Gentleman",
};

// Flugente: power pack texts
STR16 gPowerPackDesc[] =
{
	u"Batteries are ",
	u"full",
	u"good",
	u"at half",
	u"low",
	u"depleted",
	u"."
};

// WANNE: Special characters like % or someting else should go here
// We can't put them directly in the CPP code files, because they need special encoding (UTF8) for some languages (e.g: Chinese)
STR16 sSpecialCharacters[] =
{
	u"%",		// Percentage character
};

STR16	szSoldierClassName[]=	// TODO.Translate
{
	u"Mercenary",
	u"Green militia",
	u"Regular militia",
	u"Elite militia",

	u"Civilian",

	u"Administrator",
	u"Army Soldier",
	u"Elite Soldier",
	u"Tank",

	u"Creature",
	u"Zombie",
};

STR16	szCampaignHistoryWebSite[]=
{
	u"%s Press Council",
	u"Ministry for %s Information Distribution",
	u"%s Revolutionary Movement",
	u"The Times International",
	u"International Times",
	u"R.I.S. (Recon Intelligence Service)",

	u"A collection of press sources from %s",
	u"We are a neutral source of information. We collect different news articles from %s. We do not judge these sources - we merely publish them, so you can judge yourself. We post articles from various sources, among them",
	
	u"Conflict Summary",
	u"Battle reports",
	u"News",
	u"About us",
};

STR16	szCampaignHistoryDetail[]=
{
	u"%s, %s %s %s in %s.",

	u"rebel forces",
	u"the army",

	u"attacked",
	u"ambushed",
	u"airdropped",

	u"The attack came from %s.",
	u"%s were reinforced from %s.",
	u"The attack came from %s, %s were reinforced from %s.",
	u"north",
	u"east",
	u"south",
	u"west",
	u"and",
	u"an unknown location",	// TODO.Translate

	u"Buildings in the sector were damaged.",	// TODO.Translate
	u"In the fighting, buildings in the sector were damaged, and %d civilians were killed and %d wounded.",
	u"During the attack, %s and %s called reinforcements.",
	u"During the attack, %s called reinforcements.",
	u"Eyewitnesses report the use of chemical weapons from both sides.",
	u"Chemical weapons were used by %s.",
	u"In a serious escalation of the conflict, both sides deployed tanks.",
	u"%d tanks were used by %s, %d of them were destroyed in the fierce fighting.",
	u"Both sides are said to have used snipers.",
	u"Unverified reports indicate %s snipers were involved in the firefight.",
	u"This sector is of huge strategic importance, as it houses one of the handful of anti-air missile batteries the %s army posesses. Aerial photographs show extensive damage to the command center. This will leave the airspace above %s undefended for the time being.",
	u"The situation on the ground has gotten even more confusing, as it seems rebel infighting has reached a new level. We now have confirmation that rebel militia engaed in active combat with foreign mercenaries.",
	u"The royalists position seems more precarious than previously thought. Reports of a split surfaced, with amry personnel opening fire on each other.",
};

STR16	szCampaignHistoryTimeString[]=
{
	u"Deep in the night",		// 23 - 3
	u"At dawn",					// 3 - 6
	u"Early in the morning",	// 6 - 8
	u"In the morning hours",	// 8 - 11
	u"At noon",					// 11 - 14
	u"On the afternoon",		// 14 - 18
	u"On the evening",			// 18 - 21
	u"During the night",		// 21 - 23
};

STR16	szCampaignHistoryMoneyTypeString[]=
{
	u"Initial funding",
	u"Mine income",
	u"Trade",
	u"Other sources",
};

STR16	szCampaignHistoryConsumptionTypeString[]=
{
	u"Ammunition",
	u"Explosives",
	u"Food",
	u"Medical gear",
	u"Item maintenance",
};

STR16	szCampaignHistoryResultString[]=
{
	u"In an extremely one-sided battle, the army force was wiped out without much resistance.",

	u"The rebels easily defeated the army, inflicting heavy losses.",
	u"Without much effort, the rebels inflicted heavy losses upon the army and took several prisoners.",

	u"In a bloody fight, the rebels finally overcame the opposition. The army had severe losses.",
	u"The rebels had losses but defeated the royalists. Unverified information says several soldiers might have been taken prisoner.",

	u"In a phyrric victory, the rebels defeated the royalists but had severe casualties of their own. Wether they will be able to hold this position against continued attacks is doubtful.",
	
	u"The army's superiority in numbers came into full play. The rebels never had a chance and had to either retreat or be killed or captured.",
	u"Despite the high number of rebels in this sector, the army easily dispatched them.",

	u"The rebels were clearly unprepared against the army's superiority in numbers an equipment. They were easily defeated.",
	u"Even though the rebels had more boots on the ground, the army was better equipped. The rebels clearly lost.",

	u"Fierce fighting saw significant losses on both sides, but in the end, the army's higher number of bodies decided the battle. The rebel force was destroyed. There might have been survivors, but we cannot verify this at this point.",
	u"In an intense firefight, the superior training of the armed forces tipped the scales. The rebels had to retreat.",
	
	u"Neither side was willing to yield. While the army ultimately removed the rebel threat in the area, the staggering losses have resulted in the army unit continuing to exist in name only. But it is clear the rebels will soon be out of men and women if the army can keep on this rate of attrition.",
};

STR16	szCampaignHistoryImportanceString[]=
{
	u"Irrelevant",
	u"Insignificant",
	u"Notable",
	u"Noteworthy",
	u"Significant",
	u"Interesting",
	u"Important",
	u"Very important",
	u"Grave",
	u"Major",
	u"Momentous",
};

STR16	szCampaignHistoryWebpageString[]=
{
	u"Killed",
	u"Wounded",
	u"Prisoners",
	u"Shots fired",

	u"Money earned",
	u"Consumption",
	u"Losses",
	u"Participants",

	u"Promotions",
	u"Summary",
	u"Detail",
	u"Previous",

	u"Next",
	u"Incident",
	u"Day",
};

STR16	szCampaignStatsOperationPrefix[] =	// TODO.Translate
{
	u"Glorious %s",
	u"Mighty %s",
	u"Awesome %s",
	u"Intimidating %s",

	u"Powerful %s",
	u"Earth-Shattering %s",
	u"Insidious %s",
	u"Swift %s",

	u"Violent %s",
	u"Brutal %s",
	u"Relentless %s",
	u"Merciless %s",

	u"Cannibalistic %s",
	u"Gorgeous %s",
	u"Rogue %s",
	u"Dubious %s",

	u"Sexually Ambigious %s",
	u"Burning %s",
	u"Enraged %s",
	u"Visonary %s",

	// 20
	u"Gruseome %s",
	u"International-law-ignoring %s",
	u"Provoked %s",
	u"Ceaseless %s",

	u"Inflexible %s",
	u"Unyielding %s",
	u"Regretless %s",
	u"Remorseless %s",

	u"Choleric %s",
	u"Unexpected %s",
	u"Democratic %s",
	u"Bursting %s",

	u"Bipartisan %s",
	u"Bloodstained %s",
	u"Rouge-wearing %s",
	u"Innocent %s",

	u"Hateful %s",
	u"Underwear-staining %s",
	u"Civilian-devouring %s",
	u"Unflinching %s",

	// 40
	u"Expect No Mercy From Our %s",
	u"Very Mad %s",
	u"Ultimate %s",
	u"Furious %s",

	u"Its best to Avoid Our %s",
	u"Fear the %s",
	u"All Hail the %s!",
	u"Protect the %s",

	u"Beware the %s",
	u"Crush the %s",
	u"Backstabbing %s",
	u"Vicious %s",

	u"Sadistic %s",
	u"Burning %s",
	u"Wrathful %s",
	u"Invincible %s",

	u"Guilt-ridden %s",
	u"Rotting %s",
	u"Sanitized %s",
	u"Self-doubting %s",

	// 60
	u"Ancient %s",
	u"Very Hungry %s",
	u"Sleepy %s",
	u"Demotivated %s",

	u"Cruel %s",
	u"Annoying %s",
	u"Huffy %s",
	u"Bisexual %s",

	u"Screaming %s",
	u"Hideous %s",
	u"Praying %s",
	u"Stalking %s",

	u"Cold-blooded %s",
	u"Fearsome %s",
	u"Trippin' %s",
	u"Damned %s",

	u"Vegetarian %s",
	u"Grotesque %s",
	u"Backward %s",
	u"Superior %s",

	// 80
	u"Inferior %s",
	u"Okay-ish %s",
	u"Porn-consuming %s",
	u"Poisoned %s",

	u"Spontaneous %s",
	u"Lethargic %s",
	u"Tickled %s",
	u"The %s is a dupe!",

	u"%s on Steroids",
	u"%s vs. Predator",
	u"A %s with a twist",
	u"Self-Pleasuring %s",

	u"Man-%s hybrid",
	u"Inane %s",
	u"Overpriced %s",
	u"Midnight %s",

	u"Capitalist %s",
	u"Communist %s",
	u"Intense %s",
	u"Steadfast %s",

	// 100
};

STR16	szCampaignStatsOperationSuffix[] =
{
	u"Dragon",
	u"Mountain Lion",
	u"Copperhead Snake",
	u"Jack Russell Terrier",

	u"Arch-Nemesis",
	u"Basilisk",
	u"Blade",
	u"Shield",

	u"Hammer",
	u"Spectre",
	u"Congress",
	u"Oilfield",

	u"Boyfriend",
	u"Girlfriend",
	u"Husband",
	u"Stepmother",

	u"Sand Lizard",
	u"Bankers",
	u"Anaconda",
	u"Kitten",

	// 20
	u"Congress",
	u"Senate",
	u"Cleric",
	u"Badass",

	u"Bayonet",
	u"Wolverine",
	u"Soldier",
	u"Tree Frog",

	u"Weasel",
	u"Shrubbery",
	u"Tar pit",
	u"Sunset",

	u"Hurricane",
	u"Ocelot",
	u"Tiger",
	u"Defense Industry",

	u"Snow Leopard",
	u"Megademon",
	u"Dragonfly",
	u"Rottweiler",

	// 40
	u"Cousin",
	u"Grandma",
	u"Newborn",
	u"Cultist",

	u"Disinfectant",
	u"Democracy",
	u"Warlord",
	u"Doomsday Device",

	u"Minister",
	u"Beaver",
	u"Assassin",
	u"Rain of Burning Death",

	u"Prophet",
	u"Interloper",
	u"Crusader",
	u"Administration",

	u"Supernova",
	u"Liberty",
	u"Explosion",
	u"Bird of Prey",

	// 60
	u"Manticore",
	u"Frost Giant",
	u"Celebrity",
	u"Middle Class",

	u"Loudmouth",
	u"Scape Goat",
	u"Warhound",
	u"Vengeance",

	u"Fortress",
	u"Mime",
	u"Conductor",
	u"Job-Creator",

	u"Frenchman",
	u"Superglue",
	u"Newt",
	u"Incompetency",

	u"Steppenwolf",
	u"Iron Anvil",
	u"Grand Lord",
	u"Supreme Ruler",

	// 80
	u"Dictator",
	u"Old Man Death",
	u"Shredder",
	u"Vacuum Cleaner",

	u"Hamster",
	u"Hypno-Toad",
	u"Discjockey",
	u"Undertaker",

	u"Gorgon",
	u"Child",
	u"Mob",
	u"Raptor",

	u"Goddess",
	u"Gender Inequality",
	u"Mole",
	u"Baby Jesus",

	u"Gunship",
	u"Citizen",
	u"Lover",
	u"Mutual Fund",

	// 100
};

STR16	szMercCompareWebSite[] =	// TODO.Translate
{
	// main page
	u"Mercs Love or Dislike You",
	u"Your #1 teambuilding experts on the web",

	u"About us",
	u"Analyse a team",
	u"Pairwise comparison",
	u"Customer voices",

	u"If your business provides innovative solutions for critical applications with realtime demands, perhaps some of these observations sound familiar to you:",
	u"Your team struggles with itself.",
	u"Your employees waste time working against each other.",
	u"Your workforce experiences a high fluctuation rate.",
	u"You constantly receive low marks on workplace satisfaction ratings.",	
	u"If you can say 'yes' to one or more of these statements, then you might have a problem in your business. Your employees likely won't work at peak perfection. Thanks to our patented, easy-to-understand MeLoDY system, you can bring productivity back up in no time, and a happy smile on the faces all your staff!",

	// customer quotes
	u"A few citations from our satisfied customers:",
	u"My last relationship was terrible. I blamed myself... but now I know better. All men deserve a violent death! Thanks, MeLoDY, for enlightening me!",
	u"-Louisa G., Novelist-",
	u"I never got along with my brothers to start with, and recently its gotten worse. You've shown me that our trust problem with father is to blame. Thank you for that! I have to make a bold statement to open his eyes to the facts.",
	u"-Konrad C., Corrective law enforcement-",
	u"I've always been a loner, so joining a team was hard for me. Your insight showed me how to become part of a team. You've been a big help!",
	u"-Grant W., Snake charmer-",
	u"In my line of work, you need to trust every member of your team 100%. That's why we went to the experts - we went to MeLoDY.",
	u"-Halle L., SPK-",
	u"I'll be the first to admit our crew was a rather illustrious assortion of characters, and we ran into some scuffles. But we learned to respect each other, and now complement each other perfectly.",
	u"-Michael C., NASA-",
	u"I fully recommend this site!",
	u"-Kasper H., H&C logistic Inc-",
	u"Our training process has to be very quick, so we need to know whom we're dealing with. MeLoDY were the logical choice for this.",
	u"-Stan Duke, Kerberus Inc-",

	// analyze
	u"Choose your employee",
	u"Choose your squad",

	// error messages
	u"You currently have no employees at their workplace. Sub-par morale often results in a high rate of absent staff.",
};

STR16	szMercCompareEventText[]=
{
	u"%s shot at me!",
	u"%s is scheming behind my back",
	u"%s interfered in my business",
	u"%s is friends with my enemy",

	u"%s got a contract before I did",
	u"%s ordered a shameful retreat",
	u"%s massacred the innocent",
	u"%s slows us down",

	u"%s doesn't share food",
	u"%s jeopardizes the mission",
	u"%s is a drug addict",
	u"%s is thieving scum",

	u"%s is an incompetent commander",
	u"%s is overpaid",
	u"%s gets all the good stuff",
	u"%s mounted a gun on me",

	u"%s treated my wounds",
	u"Had a good drink with %s",
	u"%s is fun to get wasted with",
	u"%s is annoying when drunk",

	u"%s is an idiot when drunk",
	u"%s opposed our view in an argument",
	u"%s supported our position",
	u"%s agrees to our reasoning",

	u"%s's beliefs are contrary to ours",
	u"%s knows how to calm down people",
	u"%s is insensitive",
	u"%s puts people in their places",

	u"%s is way too impulsive",
	u"%s is disease-ridden",
	u"%s treated my diseases",
	u"%s does not hold back in combat",

	u"%s enjoys combat a bit too much",
	u"%s is a good teacher",
};

STR16	szWHOWebSite[] =
{
	// main page
	u"World Health Organization",
	u"Bringing health to life",

	// links to other pages
	u"About WHO",
	u"Disease in Arulco",
	u"About diseases",

	// text on the main page
	u"WHO is the directing and coordinating authority for health within the United Nations system.",
	u"It is responsible for providing leadership on global health matters, shaping the health research agenda, setting norms and standards, articulating evidence-based policy options, providing technical support to countries and monitoring and assessing health trends.",
	u"In the 21st century, health is a shared responsibility, involving equitable access to essential care and collective defence against transnational threats.",

	// contract page
	u"The small country of Arulco is currently experiencing an outbreak of the deadly arulcan plague.",
	u"Due to the catastrophic state of the state's health system, only the armies' medical corps is there to combat the deadly disease.",
	u"With the country being of limits to UN affiliates, all we can currently do is provide detailed maps on the current status of infection in Arulco. Due to the difficulty in dealing with Arulco, we regret to have to ask for a daily fee of %d$ for anyone wishing to obtain these maps.",
	u"Do you wish to acquire detailed data on the current status of diease in Arulco? You can access this data on the strategic map once aquired.",
	u"You currently do not have access to WHO data on the arulcan plague.",
	u"You have acquired detailed maps on the status of the disease.",
	u"Subscribe to map updates",
	u"Unsubscribe map updates",

	// helpful tips page
	u"The arulcan plague is a deadly strain of the plague unique to the small country of Arulco. In a typical outbreak, the first victims get infected by a mosquito in a swamp or tropical sector. These first victims then inadvertently infect the population of nearby cities.",
	u"You won't immediately notice when you are infected - it might take days for the symptoms to show.",
	u"You can see the current effects of known diseases your mercs suffer from by hovering over their portrait in the strategic map.",
	u"Most diseases get worse over time, be sure to assign a doctor as soon as possible.",
	u"Some diseases can be treated with special medicine. You might find some in a well-equipped drugstore.",
	u"Doctors can be ordered to check on all local teammates for diseases. You can find out about a disease before it breaks out!",
	u"Doctors have a much higher chance to be infected when treating infected patients. Protective gear is very useful.",
	u"If a blade weapon hits an infected person, the blade becomes infected, and can be used to spread the infection further.",
};

STR16	szPMCWebSite[] =
{
	// main page
	u"Kerberus",
	u"Experience In Security",

	// links to other pages
	u"What is Kerberus?",
	u"Team Contracts",
	u"Individual Contracts",

	// text on the main page
	u"Kerberus is a well known international private military contractor. Founded in 1983, we provide security and armed forces training around the world.",
	u"Our extensively trained personnel provides security for over 30 governments areound the world. This includes several conflict zones.",
	u"We have several training centres around the globe, including in Indonesia, Colombia, Katar, South Africa and Romania. As a result, we can usually fulfil your contract requirements within 24 hours.",
	u"Under 'Individual Contracts', we offer individual contracts with experienced veterans in the field of security.",
	u"You can also hire an entire security team. In the 'Team Contracts' page, you can select how many of our personnel you want to hire, and where you require their services. Due to regrettable incidents in the past, we have to insist that the landing zone be under your control prior to debarkation.",
	u"Our team can deploy by air, in which case, of course, an airport is required. Depending on the country our services are required in, insetion via harbours or border posts is also possible.",
	u"An advance payment is required. After that, the daily fee for our personnel will be deducted from your account.",

	// militia contract page
	u"You can select the type and number of personnel you want to hire here:",
	u"Initial deployment",
	u"Regular personnel",
	u"Veteran personnel",

	u"%d available, %d$ each",
	u"Hire: %d",
	u"Cost: %d$",

	u"Select the initial operational area:",
	u"Total Cost: %d$",
	u"ETA: %02d:%02d",
	u"Close Contract",

	u"Thank you! Our personnel will be on site on %02d:%02d tomorrow.",
	u"Kerberus reinforcements have arrived in %s.",
	u"Next deployment: %d regulars and %d veterans at %s on %02d:%02d, day %d.",
	u"You do not control any location through which we could insert troops!",

	// individual contract page
};

STR16   szTacticalInventoryDialogString[]=
{
        u"Inventory Manipulations",

        u"NVG",
        u"Reload All",
        u"Move",		// TODO.Translate
        u"",

        u"Sort",
        u"Merge",
        u"Separate",
        u"Organize",

        u"Crates",
        u"Boxes",
        u"Drop B/P",
        u"Pickup B/P",

        u"",
        u"",
        u"",
        u"",
};

STR16   szTacticalCoverDialogString[]=
{
        u"Cover Display Mode",

        u"Off",
        u"Enemy",
        u"Merc",
        u"",

        u"Roles",	// TODO.Translate
        u"",
        u"",
        u"",

        u"Traps",
        u"Network",
        u"Detector",
        u"",

        u"Net A",
        u"Net B",
        u"Net C",
        u"Net D",
};

STR16   szTacticalCoverDialogPrintString[]=
{
        
        u"Turning off cover/traps display",
        u"Showing danger zones",
        u"Showing merc view",
        u"",

        u"",
        u"",
        u"",
        u"",

        u"Display trap network",
        u"Display trap network colouring",
        u"Display nearby traps",
        u"",

        u"Display trap network A",
        u"Display trap network B",
        u"Display trap network C",
        u"Display trap network D",
};

// TODO.Translate
STR16	szDynamicDialogueText[34][17] =	// TODO.Translate
{
	// OPINIONEVENT_FRIENDLYFIRE
	u"What the hell! $CAUSE$ shot me!",
	u"",
	u"",
	u"What? Me? No way, I'm shooting at the enemy!",
	u"Oops.",
	u"",
	u"",
	u"$CAUSE$ has shot $VICTIM$. What do you do?",
	u"Nah, that must have been enemy fire!",
	u"Yeah, I saw it too!",
	u"Don't play stupid, $CAUSE$. You had a clear line of sight! What side are you on?",
	u"I saw it, it was clearly enemy fire!",
	u"In the heat of battle, this can happen. Just be more careful next time, $CAUSE$.",
	u"This is war! People get shot all the time! Speaking of... shoot more people, people!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SNITCHSOLDMEOUT
	u"Hey! Keep your mouth shut, $CAUSE$! Freakin' snitch!",
	u"",
	u"",
	u"I would if you weren't such a wussy!",
	u"You heard that? Dammit.",
	u"",
	u"",
	u"$VICTIM$ is angry with $CAUSE$ because $CAUSE_GENDER$ spoke to you. What do you do?",
	u"Nono, $CAUSE$, speak up... What did $VICTIM$ do?",
	u"Yeah, mind your own business, $CAUSE$!",
	u"This isn't girls college, keep your snickerin to yourself, &CAUSE$.",
	u"Yeah. Man up!",
	u"I'm not sure wether it was the correct way, but $CAUSE_GENDER$ does have a point...",
	u"This again? Keep your bickering to yourself, we have no time for this!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SNITCHINTERFERENCE
	u"$CAUSE$ is bullying me again!",
	u"",
	u"",
	u"You're jeopardising the entire mission, and I won't let that stand any longer!",
	u"Hey, it's for your own good. You'll thank me later.",
	u"",
	u"",
	u"$CAUSE$ has stopped $VICTIM$ from misbehaving, and $VICTIM_GENDER$ is out for revenge. What do you do?",
	u"Then stop giving reasons for that!",
	u"Drop it, $CAUSE$, who are you to tell us hat to do?!",
	u"You won't let that stand? Cute. Who ever made you the boss?",
	u"Agreed. We can't let our guard down for a single moment!",
	u"Can't you two sort this out?",
	u"Meh meh meh. Have any of you losers lost their bib? You're pathetic. ",
	u"",
	u"",
	u"",

	// OPINIONEVENT_FRIENDSWITHHATED
	u"Hmpf. Typical $CAUSE$, figured $CAUSE_GENDER$ would hang out with the wrong crowd!",
	u"",
	u"",
	u"My friends are none of your business!",
	u"Can't you two all get along, $VICTIM$?",
	u"",
	u"",
	u"$VICTIM$ doesn't like $CAUSE$'s friend. What do you do?",
	u"Everybody can hang out with whom $CAUSE_GENDER$ wants!",
	u"Yeah, you guys are ugly!",
	u"Then you should change your business. 'Cause its bad.",
	u"What's that to you, $VICTIM$?",
	u"Yeah yeah, terrible business, that. Are you sure that is the MOST PRESSING issue right now?",
	u"Nobody wants to hear all this crap...",
	u"",
	u"",
	u"",

	// OPINIONEVENT_CONTRACTEXTENSION
	u"Yeah, sure. My contract's about to end, but no, gotta take care of $CAUSE$ first.",
	u"",
	u"",
	u"Oh yeah? I'm actually useful. Perhaps that's why you didn't get an extension.",
	u"I'm sure you'll get your extension soon. You know how odd online banking can be.",
	u"",
	u"",
	u"$VICTIM$ is jealous as we extended $CAUSE$'s contract early. What do you do?",
	u"You are still getting paid, no? What does it matter as long as you get the money?",
	u"And your contract ends so soon, $CAUSE$... I hope you get an extension.",
	u"Yeah. All that worth hasn't shown yet though.",
	u"Aww, that burns, doesn't it, $VICTIM$?",
	u"We have limited funds. Someone needs to get paid first, right?",
	u"You'll all get paid in time. Unless you continue like this. I'm sure there are less annoying mercs out there.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_ORDEREDRETREAT
	u"Nice command, $CAUSE$! Why would you order retreat?",
	u"",
	u"",
	u"I just got us out of that hellhole, you should thank me for saving your life.",
	u"They were flanking us, there was no other way!",
	u"",
	u"",
	u"$VICTIM$ dislikes the retreat command $CAUSE$ gave. What do you do?",
	u"You know you can go back if you want... nobody's stopping you.",
	u"We were rockin' it until that point.",
	u"Oh, now YOU got us out? By being the first to leave? How noble of you.",
	u"I sure did, $CAUSE$. Man, I don't want to go back THERE again.",
	u"We're still alive, this is what counts.",
	u"The more pressing issue is when will we go back, and finish the job?",
	u"",
	u"",
	u"",

	// OPINIONEVENT_CIVKILLER
	u"What the hell is wrong with you, $CAUSE$? You just killed an innocent!",
	u"",
	u"",
	u"He had a gun, I saw it!",
	u"Oh god. No! What have I done?",
	u"",
	u"",
	u"$VICTIM$ is furious: $CAUSE$ killed a civilian. What do you do?",
	u"Better safe than sorry I say...",
	u"Yeah. The poor sod never had a chance. Damn.",
	u"Don't talk crap. That was an unarmed civilian. We are here to protect these people!",
	u"And you took him down nice and clean, good job!",
	u"This is war. People die all the time... though I'd prefer it if it were less obvious that we are so, ehm, proactive.",
	u"Who cares? Can't make a cake without breaking a few eggs.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SLOWSUSDOWN
	u"Can we get rid of $CAUSE$, please? That slowpoke is holding us back.",
	u"",
	u"",
	u"I wouldn't if you would carry your fair share of the gear, $VICTIM$!",
	u"It's all this stuff, it's so heavy!",
	u"",
	u"",
	u"$VICTIM$ feels $CAUSE$ slows down the team. What do you do?",
	u"We leave nobody behind, not even $CAUSE$!",
	u"We have to move fast, the enemy isn't far behind!",
	u"Everybody carries his gear. How do you expect to fight if you can't even carry your gun?",
	u"Aye, stop complaining. We go through this together or we don't do it at all.",
	u"If you are so annoyed that $CAUSE$ is slow, $VICTIM$, maybe you could lend a hand.",
	u"If you still have enough breath left to complain, $VICTIM$, you should lend $CAUSE_GENDER$ a hand.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_NOSHARINGFOOD
	u"Damn $CAUSE$, $CAUSE_GENDER$ is keeping all that tasty food to $CAUSE_PRONOUN$self...",
	u"",
	u"",
	u"Not my problem if you already ate all your rations.",
	u"Oh $VICTIM$, why didn't you say something then?",
	u"",
	u"",
	u"$VICTIM$ wants $CAUSE$'s food. What do you do?",
	u"We all get the same. If you used up yours already that's your problem.",
	u"If $CAUSE$ shares, I want some too!",
	u"Why do you have so much food anyway? Do I smell extra rations there?.",
	u"Right, everyone got enough back at the base...",
	u"There's enough food left at the base, so no need to fight, ok?",
	u"I wouldn't call that stuff 'tasty', but if you ladies wanna fight about it, fine by me.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_ANNOYINGDISABILITY
	u"Oh, come on, $CAUSE$. It's not a good moment!",
	u"",
	u"",
	u"Just what I need. Good advice. Thanks, $VICTIM$, you are a big help.",
	u"It's my only weakness, I can't help it!",
	u"",
	u"",
	u"$CAUSE$' tick is getting on $VICTIM$'s nerves. What do you do?",
	u"What does it even matter to you? Don't you have something to do?",
	u"Really $CAUSE$. This is a military organization and not a ward.",
	u"Well, we are pros, an you're not, $CAUSE$.",
	u"Don't be such a snob, $VICTIM$.",
	u"Uhm. Is $CAUSE_GENDER$ okay?",
	u"Bla bla blah. Another notable moment of the crazies squad.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_ADDICT
	u"$CAUSE$ is high like a zeppelin! How am I supposed to work with that junkie?",
	u"",
	u"",
	u"Taking the stick out of your butt would be a starter, jeez...",
	u"I've seen things man. And some... stuff!",
	u"",
	u"",
	u"$CAUSE$ took drugs and $VICTIM$ saw it. What do you do?",
	u"Hey, $CAUSE$ needs to ease the stress, ok?",
	u"How unprofessional.",
	u"This is war and not a stoner party. Cut it out, $CAUSE$!",
	u"Hehe. So true.",
	u"I am sure there is a good explanation for this. Am I right, $CAUSE$?",
	u"You can inject yourself with whatever you like, but only after the battle is over.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_THIEF
	u"What the... Hey! $CAUSE$! Give it back, you damn thief!",
	u"",
	u"",
	u"Have you been drinking? What the hell is your problem?",
	u"You noticed? Dammit... 50/50?",
	u"",
	u"",
	u"$VICTIM$ saw $CAUSE$ steal an item. What do you do?",
	u"If you don't have any proof, don't throw around accusations, $VICTIM$.",
	u"So that's the kind of people were stuck with, $VICIM$? I better watch my wallet then.",
	u"HEY! You put that back right now!",
	u"No idea. All of a sudden $VICTIM$ is all drama.",
	u"Perhaps we could get a raise to resolve this... issue?",
	u"Shut up! There is more than enough loot for all of us!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_WORSTCOMMANDEREVER
	u"What a disaster. That was worst command ever, $CAUSE$!",
	u"",
	u"",
	u"I don't have to take that from a grunt like you!",
	u"Dream on, $VICTIM$. I'm worth every penny, and you know it!",
	u"",
	u"",
	u"$CAUSE$ does not trust $VICTIM$'s orders. What do you do?",
	u"Someone had take the lead and $CAUSE$ did it. Did you have a better plan?",
	u"Well, we sure aren't going to win the war at this rate...",
	u"Then take it from me... that wasn't 'commanding' as much as 'handwaving'.",
	u"We have a clear chain of command, and you sure as hell aren't on top, $VICTIM$!",
	u"We will not forget their sacrifice. They died so we could fight on.",
	u"What? This is the business. Screw up and you're dead. They knew the risks. Move on.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_RICHGUY
	u"How can $CAUSE$ earn this much? It's not fair!",
	u"",
	u"",
	u"Dream on, $VICTIM$. I'm worth every penny, and you know it!",
	u"You don't expect me to complain, do you?",
	u"",
	u"",
	u"$CAUSE$ is jealous of $VICTIM$'s paycheck. What do you do?",
	u"Quit whining about the money, you get more than enough yourself!",
	u"In all honesty, $VICTIM$, I think you should adjust your rate!",
	u"Worth it? All you do is pose!",
	u"Relax. At least some of us appreciate your service, $CAUSE$.",
	u"Perhaps $CAUSE_GENDER$ is just good at salary negotiations?",
	u"Everybody gets what the deserve. If you complain, you deserve less.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BETTERGEAR
	u"$CAUSE$ is stocking the good gear for $CAUSE_PRONOUN$self. Not fair!",
	u"",
	u"",
	u"Contrary to you, I actually know how to use them.",
	u"Well, someone has to use it, right? Better luck next time!",
	u"",
	u"",
	u"$CAUSE$ is jealous of $VICTIM$'s equipment. What do you do?",
	u"You're just making up an excuse for your poor marksmanship.",
	u"Yeah, this smells of cronyism to me.",
	u"If by 'use' you mean 'waste a lot bullets', then yeah, you are a pro.",
	u"I'll second that!",
	u"Is that so? Well, I expect superior marksmanship from $CAUSE_GENDER$ from now on.",
	u"Did it ever occur to you that our supplies are limited? We can't ALL get the one good gun.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_YOUMOUNTEDAGUNONMYBREASTS
	u"Do I look like a bipod? Get that thing off me, $CAUSE$!",
	u"",
	u"",
	u"Don't be such a wuss. This is war!",
	u"Oh. Didn't see you for a minute there.",
	u"",
	u"",
	u"$CAUSE$ used $VICTIM$'s chest as a gun rack. How odd. What do you do?",
	u"Don't be such a wuss. This is war!",
	u"Wow. Are you trying to be a jerk, $CAUSE$, or is this normal for you?",
	u"You are and always will be an insensitive jerk, $CAUSE$.",
	u"Sometimes you just have to use your surroundings!",
	u"Ehm... what are you two DOING?",
	u"This is hardly the time to fondle each other, dammit.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BANDAGED
	u"Thanks, $CAUSE$. I thought I was gonna bleed out.",
	u"",
	u"",
	u"I'm doing my job. Get back to yours!",
	u"Hey, we have to look after each other. You'd do the same, $VICTIM$.",
	u"",
	u"",
	u"$CAUSE$ has bandaged $VICTIM$. What do you do?",
	u"Patched together again? Good, now move!",
	u"You're welcome.",
	u"Jeez. Woken up on the wrong foot today?",
	u"Talk about a no-nonsense approach...",
	u"How did you even get wounded? Where did the attack come from?",
	u"You need to be more careful. Now, where did the attack come from?",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_GOOD
	u"Yeah, $CAUSE$! You get it! How 'bout next round?",
	u"",
	u"",
	u"Pah. I think you've had enough.",
	u"Sure. Bring it on!",
	u"",
	u"",
	u"Drunk $VICTIM$ likes $CAUSE$. What do you do?",
	u"Yeah, enough booze for you today.",
	u"Hoho, party!",
	u"Party pooper!",
	u"You sure like to keep a cool head, $CAUSE$.",
	u"Alright, ladies, party's over, move on!",
	u"Who told you to slack off? You have a job to do!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_SUPER
	u"$CAUSE$... you're... you are... hic... you're the best!",
	u"",
	u"",
	u"Tehehe. $VICTIM$, you are soooo wasted. You.. hic. You need to restrain yourself. Discipline, you know? Like me!",
	u"Hic... yeah. You too, $VICTIM$. You. hic.. too!",
	u"",
	u"",
	u"Drunk $VICTIM$ dislikes $CAUSE$. What do you do?",
	u"Whatever. We still have a job to do, so this party is over for you, $VICTIM$.",
	u"Heeeey... this is actually kinda nice for a change.",
	u"'I know discipline', said the clueless drunk...",
	u"Yeargh. Dis... gulp! Disciplined like... ehm... us!",
	u"Drink one for me too! But not now, because war.",
	u"You celebrate already ? This in't over yet. Not by a longshot!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_BAD
	u"Damn, $CAUSE$! You... you got enough... Learn to keep your liquor...",
	u"",
	u"",
	u"Cut it out, $VICTIM$! You clearly don't know when to stop!",
	u"Tehehe. You are RIGHT. Hehe. Always right. Hic!",
	u"",
	u"",
	u"$VICTIM$ is wasted and wants to be $VICTIM$'s buddy. What do you do?",
	u"Relax, it's just a bit of booze.",
	u"Hey keep it down over there, okay?",
	u"You're just as drunk. Beat it, &CAUSE$!",
	u"Leave alcohol to the big ones, okay?",
	u"Later, ok?",
	u"We might've won this battle, but not this godamn war. So move it, soldier!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_WORSE
	u"What the hell, $CAUSE$! Ugh... I'm never drinking with you again, you sicko.",
	u"",
	u"",
	u"Oh SHUT UP $VICTIM$! You don't know how to beh.. beha... beha? Ehm... You make no sense. At all. Yeah. You're no fun.",
	u"Well you're no fu... fu... fu? Fun! You are not. Hic!. No.",
	u"",
	u"",
	u"$VICTIM$ is wasted and wants to tear $VICTIM$ a new one. What do you do?",
	u"Jeez $VICTIM$, why so uptight all of a sudden? Anything happened?",
	u"This party was cool until $CAUSE$ ruined it!",
	u"$CAUSE$! Shut it! You are a disgrace for this unit. Get out and sober up!",
	u"Word!",
	u"Why don't you two sober up? You're pretty wasted...",
	u"Both of you, shut up! You are a disgrace to this unit!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_AGAINST_US
	u"I knew I couldn't depend on you, $CAUSE$!",
	u"",
	u"",
	u"Depend? It was all your fault!",
	u"Touched a nerve there, didn't I?",
	u"",
	u"",
	u"$VICTIM$ does not like was $CAUSE$ has to say. What do you do?",
	u"So you depend on others to do your job? Then what good are you?!",
	u"Indeed. Way to let $VICTIM$ hang!",
	u"This isn't some schoolyard sympathy crap. It WAS your fault!",
	u"Yeah, what's with the attitude?",
	u"Zip it, both of you!",
	u"Silence, now!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_FOR_US
	u"Ha! See? Even $CAUSE$ agrees with me.",
	u"",
	u"",
	u"'Even'? What does that mean?",
	u"Yeah. I'm 100%% with $VICTIM$ on this.",
	u"",
	u"",
	u"$VICTIM$ likes what $CAUSE$ has to say about $VICTIM_GENDER$. What do you do?",
	u"Don't let it go to your head.",
	u"Hey, don't forget about me!",
	u"Apparently, sometimes even $CAUSE$ is deemed important...",
	u"Do I smell trouble here??",
	u"This is pointless! Discuss that in private, but not now.",
	u"$VICTIM$! $CAUSE$! Less talk, more action, please!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_AGAINST_ENEMY
	u"Yeah, $CAUSE$ saw you do it!",
	u"",
	u"",
	u"No I did not!",
	u"And we won't be quiet about it, no sir!",
	u"",
	u"",
	u"$VICTIM$ likes what $CAUSE$ said about the others. What do you do?",
	u"I don't think so...",
	u"Yeah, totally!",
	u"Hu? You said you did.",
	u"Yeah, don't twist what happened!",
	u"Who cares? We have a job to do.",
	u"If you ladies keep this on, we're going to have a real problem soon.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_FOR_ENEMY
	u"I can't believe you wouldn't agree with me on this, $CAUSE$.",
	u"",
	u"",
	u"It's because you're wrong, that's why.",
	u"I'm surprised too, but that's how it is.",
	u"",
	u"",
	u"$VICTIM$ does not like $CAUSE$ siding with the others. What do you do?",
	u"Ugh. What now...",
	u"Hum. Never saw that coming.",
	u"Oh come down from your high horse, $CAUSE$.",
	u"Yeah, you are wrong, $VICTIM$!",
	u"Can I shut down squad radio, so I don't have to listen to you?",
	u"Yes, very melodramatic. How is any of this relevant?",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_REASON_GOOD
	u"Yeah... you're right, $CAUSE$. Peace?",
	u"",
	u"",
	u"No. I won't let this go.",
	u"Hmm... ok!",
	u"",
	u"",
	u"$VICTIM$ appreciates $CAUSE$'s conflict resolution. What do you do?",
	u"You're not getting away this easy.",
	u"Glad you guys are not angry anymore.",
	u"Oh come on. $VICTIM$ is letting it go, what's your issue now?",
	u"You tell 'em, $CAUSE$!",
	u"*Sigh* Shake hands or whatever you people do, and then back to business.",
	u"Yes, please. Discuss your petty grievings in full detail, we are all DYING to hear it.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_REASON_BAD
	u"No. This is a matter of principle.",
	u"",
	u"",
	u"As if you had any to start with.",
	u"Suit yourself then..",
	u"",
	u"",
	u"$VICTIM$ does not like $CAUSE$'s appeal. What do you do?",
	u"You're just asking for trouble, right?",
	u"Guess you're not getting away that easy, $CAUSE$.",
	u"Don't be so flippant.",
	u"Who needs principles anyway?",
	u"Now that this is out of the way, perhaps we could continue?",
	u"Shut up, both of you!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_AGGRESSIVE_GOOD
	u"Alright alright. Jeez. I'm over it, okay?",
	u"",
	u"",
	u"Cut it, drama queen.",
	u"As long as it does not happen again.",
	u"",
	u"",
	u"$VICTIM$ was reined in by $CAUSE$. What do you do?",
	u"No reason to be so stiff about it.",
	u"Yeah, keep it down, will ya?",
	u"Pah. You're the one making all the fuss about it...",
	u"Yeah, drop that attitude, $VICTIM$.",
	u"*Sigh* More of this?",
	u"Why am I even listening to you people...",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_AGGRESSIVE_BAD
	u"Who do you think you are, $CAUSE$? No, I won't be quiet about this!",
	u"",
	u"",
	u"I'm the one who tells you to shut up! I'm your superior, $VICTIM$!",
	u"The two of us are going to have real problem soon, $VICTIM$.",
	u"",
	u"",
	u"$VICTIM$ did not take $CAUSE$'s words of action well. What do you do?",
	u"Pfft. Don't make a fuss out of it.",
	u"Yeah, you won't boss us around anymore!",
	u"You are certainly nobodies superior!",
	u"Not sure about that, but yep!",
	u"Hey. Hey! Both of you, cut it out! What are you doing?",
	u"If anybody is superior here, then that's me... and I'm ordering you to stand down!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DISEASE_DISGUSTING
	u"Ewww! $CAUSE$ is sick! Get away from me, that looks disgusting!",
	u"",
	u"",
	u"Oh yeah? Back off, before I cough on you!",
	u"It really is. I... *cough* don't feel so well...",
	u"",
	u"",
	u"$VICTIM$ is offended by $CAUSE$ diseases. What do you do?",
	u"Stop behaving like a first grader. We need to get $CAUSE$ to a doctor!",
	u"This does look unhealthy. That better not be contagious!",
	u"Stop it!  We don't need more of whatever it is you have!",
	u"Yeah, there's nothing you can do against this stuff, right?",
	u"The important thing is to get $CAUSE$ to a doctor, and to make sure $CAUSE_GENDER$ doesn't infect anybody else.",
	u"Stop whining! $CAUSE$, get that treated, and the rest of you, back to business!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DISEASE_TREATMENT
	u"Thanks, $CAUSE$. I'm already feeling better.",
	u"",
	u"",
	u"How did you get that in the first place? Did you forget to wash your hands again?",
	u"No problem, we can't have you running around coughing blood, right? Riiight?",
	u"",
	u"",
	u"$VICTIM$ has treated $CAUSE$'s diseases. What do you do?",
	u"Where did you get that stuff from in the first place?",
	u"Great. Are you sure it's fully treated now?",
	u"The important thing is that it's gone now... It is, right?",
	u"I told you people before... this country a dirty place, so beware of what you touch.",
	u"We have to be careful. The army isn't the only thing that wants us dead.",
	u"Great. Everything done? Then let's get back to shooting stuff!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BRUTAL_GOOD
	u"Nice one, $CAUSE$!",
	u"",
	u"",
	u"Whoa. Are you really getting off on that?",
	u"Now THIS is action!",
	u"",
	u"",
	u"$VICTIM$ applauds $CAUSE$'s excessive violence. Does that seem good to you?",
	u"This isn't a video game, kid...",
	u"That was so wicked!",
	u"What are you apologizing for? That was awesome!",
	u"You are sick, $VICTIM$.",
	u"Killing them is enough. No need to make a show out of it.",
	u"Cross us, and this is what you get. Waste the rest of these guys.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BRUTAL_BAD
	u"Dammit, $CAUSE$, your supposed to kill them, not evaporate them!",
	u"",
	u"",
	u"Is there a difference?",
	u"Oops. This thing is powerful!",
	u"",
	u"",
	u"$VICTIM$ is appalled by $CAUSE$'s excessive violence. What do you think?",
	u"Don't tell me you've never seen blood before...",
	u"That was a bit excessive...",
	u"Does that mean you aren't even remotely familiar with your gun?",
	u"On the plus side, I doubt this guy is going to complain.",
	u"Don't waste ammunition, $CAUSE$.",
	u"They put up a fight, we put them in a bag. End of story.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_TEACHER
	u"Thanks for giving me a few pointers, $CAUSE$. I've learned a lot from you.",
	u"",
	u"",
	u"About that... you still have a lot to learn, $VICTIM$.",
	u"You're welcome!",
	u"",
	u"",
	u"$CAUSE$ is unimpressed by $VICTIM$'s progress. what do you think?",
	u"At some point you'll have to do on your own though.",
	u"Yeah, you better stick to $CAUSE$.",
	u"Nah, $VICTIM_GENDER$ is doing fine.",
	u"Yes, $VICTIM_GENDER$ still needs training.",
	u"This training is a good preparation, keep up the good work.",
	u"We need everybody at full capacity if we're going to win this campaign, so keep it up.",
	u"",
	u"",
	u"",
};


STR16	szDynamicDialogueText_DOST_VICTIM_TO_INTERJECTOR_DENY[] =
{
	u"What?!",
	u"No!",
	u"That is false!",
	u"That is not true!",

	u"Lies, lies, lies. Nothing but lies!",
	u"Liar!",
	u"Traitor!",
	u"You watch your mouth!",

	u"This is none of your business.",
	u"Who ever invited you?",
	u"Nobody asked for your opinion, $INTERJECTOR$.",
	u"You stay away from me.",

	u"Why are you all against me?",
	u"Why are you against me, $INTERJECTOR$?",
	u"I knew it! $VICTIM$ and $INTERJECTOR$ are in cahoots!",
	u"Not listening...!",

	u"I hate this psycho circus.",
	u"I hate this freak show.",
	u"Back off!",
	u"Lies, lies, lies...",

	u"No way!",
	u"So not true.",
	u"That is so not true.",
	u"I know what I saw.",

	u"I don't know what $INTERJECTOR_GENDER$ is talking off.",
	u"Don't listen to $INTERJECTOR_PRONOUN$!",
	u"Nope.",
	u"You are mistaken.",
};

STR16	szDynamicDialogueText_DOST_VICTIM_TO_INTERJECTOR_AGREE[] =
{
	u"I knew you'd back me, $INTERJECTOR$",
	u"I knew $INTERJECTOR$ would back me.",
	u"What $INTERJECTOR$ said.",
	u"What $INTERJECTOR_GENDER$ said.",

	u"Thanks, $INTERJECTOR$!",
	u"Once again I'm right!",
	u"See, $CAUSE$? I am right!",
	u"Once again $SPEAKER$ is right!",

	u"Aye.",
	u"Yup.",
	u"Yep",
	u"Yes.",

	u"Indeed.",
	u"True.",
	u"Ha!",
	u"See?",

	u"Exactly!",
};

STR16	szDynamicDialogueText_DOST_SIDEWITH_VICTIM[] =
{
	u"That's right!",
	u"Indeed!",
	u"Exactly that.",
	u"$CAUSE$ does that all the time.",

	u"$VICTIM$ is right!",
	u"I was gonna' point that out, too!",
	u"Glad to see I'm not the only one spooked by $CAUSE$.",
	u"Ha! So it WAS you, $CAUSE$.",

	u"You're not exactly a teamplayer, huh, $CAUSE$?",
	u"Now THIS is goin to be interesting...",
	u"You tell'em, $VICTIM$!",
	u"Agreeing with $VICTIM$ here...",

	u"Once again, $CAUSE$ is to blame.",
	u"I couldn't have said it better myself.",
	u"That is exactly what happened.",
	u"Agreed!",

	u"Yup.",
	u"True.",
	u"Bingo.",
};

STR16	szDynamicDialogueText_DOST_SIDEWITH_CAUSE[] =
{
	u"Now wait a minute...",
	u"Wait a sec, that's not what right...",
	u"What? No.",
	u"That is not what happened.",

	u"Hey, stop blaming $CAUSE$!",
	u"Oh shut up, $VICTIM$!",
	u"Nonono, you got that wrong.",
	u"Whoa. Why so stiff all of a sudden, $VICTIM$?",

	u"And I suppose you never did, $VICTIM$?",
	u"Hmmmm... no.",
	u"Great. Let's have an argument. It's not like we have other things to do...",
	u"You are mistaken!",

	u"You are wrong!",
	u"Me and $CAUSE$ would never do such a thing.",
	u"Nah, can't be.",
	u"I don't think so.",

	u"Why bring that up now?",
	u"Really, $VICTIM$? Is this necessary?",
};

STR16	szDynamicDialogueText_DOST_INTERJECTOR_DIALOGUESELECTION_SHORTTEXT[] =
{
	u"Keep silent",
	u"Support $VICTIM$",
	u"Support $CAUSE$",
	u"Appeal to reason",
	u"Shut them up",
};

STR16	szDynamicDialogueText_GenderText[] =
{
	u"he",
	u"she",
	u"him",
	u"her",
};

STR16	szDiseaseText[] =
{
	u" %s%d%% agility stat\n",
	u" %s%d%% dexterity stat\n",
	u" %s%d%% strength stat\n",
	u" %s%d%% wisdom stat\n",
	u" %s%d%% effective level\n",

	u" %s%d%% APs\n",
	u" %s%d maximum breath\n",
	u" %s%d%% strength to carry items\n",
	u" %s%2.2f life regeneration/hour\n",
	u" %s%d need for sleep\n",
	u" %s%d%% water consumption\n",
	u" %s%d%% food consumption\n",

	u"%s was diagnosed with %s!",
	u"%s is cured of %s!",

	u"Diagnosis",
	u"Treatment",
	u"Cancel",
};

STR16 szIMPGearWebSiteText[] =	// TODO.Translate
{
	// IMP Gear Entrance
	u"How should gear be selected?",
	u"Old method: Random gear according to your choices",
	u"New method: Free selection of gear",
	u"Old method",
	u"New method",

	// IMP Gear Entrance
	u"I.M.P. Equipment",
	u"Equipment cost: %d$",
};

STR16 szIMPGearDropDownText[] =
{
	u"Select LBE vest",
	u"Select LBE combat pack",
	u"Select LBE backpack",
	u"Select LBE holster",
	u"Select LBE holster",

	u"Select main gun",
	u"Select ammo",
	u"Select sidearm",
	u"Select additional ammo",
	u"Select melee weapon",

	u"Select helmet",
	u"Select vest",
	u"Select pants",
	u"Select face gear",
	u"Select face gear",

	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
};

STR16 szIMPGearDropDownNoneText[] =
{
	u"No LBE vest",
	u"No LBE combat pack",
	u"No LBE backpack",
	u"No LBE holster",
	u"No LBE holster",

	u"No gun",
	u"No ammo",
	u"No gun",
	u"No ammo",
	u"No weapon",

	u"No helmet",
	u"No vest",
	u"No pants",
	u"No face gear",
	u"No face gear",

	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
};

#endif //DUTCH
