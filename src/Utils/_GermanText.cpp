// Modified 2026-12-16 by the JA2 Native Port contributors: restore the item sale label and complete weapon and vehicle tooltips.
// Modified 2026-12-15 by the JA2 Native Port contributors: add missing web titles and separate facility error messages.
// Modified 2026-10-30 by the JA2 Native Port contributors: encyclopedia filter text sizes, wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("GERMAN")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
#else
	#include "Language Defines.h"
	#ifdef GERMAN
		#include "Text.h"
		#include "FileMan.h"
		#include "Scheduling.h"
		#include "EditorMercs.h"
		#include "Item Statistics.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_GermanText_public_symbol(void){;}

#ifdef GERMAN


/*
******************************************************************************************************
**																	IMPORTANT TRANSLATION NOTES																			**
******************************************************************************************************

GENERAL TOPWARE INSTRUCTIONS
- Always be aware that German strings should be of equal or shorter length than the English equivalent. 
	I know that this is difficult to do on many occasions due to the nature of the German language when 
	compared to English. By doing so, this will greatly reduce the amount of work on both sides. In 
	most cases (but not all), JA2 interfaces were designed with just enough space to fit the English word. 
	The general rule is if the string is very short (less than 10 characters), then it's short because of 
	interface limitations. On the other hand, full sentences commonly have little limitations for length. 
	Strings in between are a little dicey.
- Never translate a string to appear on multiple lines. All strings L"This is a really long string...", 
	must fit on a single line no matter how long the string is. All strings start with L" and end with ", 
- Never remove any extra spaces in strings. In addition, all strings containing multiple sentences only 
	have one space after a period, which is different than standard typing convention. Never modify sections 
	of strings contain combinations of % characters. These are special format characters and are always 
	used in conjunction with other characters. For example, %s means string, and is commonly used for names,
	locations, items, etc. %d is used for numbers. %c%d is a character and a number (such as A9). 
	%% is how a single % character is built. There are countless types, but strings containing these 
	special characters are usually commented to explain what they mean. If it isn't commented, then 
	if you can't figure out the context, then feel free to ask SirTech.
- Comments are always started with // Anything following these two characters on the same line are 
	considered to be comments. Do not translate comments. Comments are always applied to the following 
	string(s) on the next line(s), unless the comment is on the same line as a string. 
- All new comments made by SirTech will use "//@@@ comment" (without the quotes) notation. By searching 
	for @@@ everytime you recieve a new version, it will simplify your task and identify special instructions.
	Commonly, these types of comments will be used to ask you to abbreviate a string. Please leave the 
	comments intact, and SirTech will remove them once the translation for that particular area is resolved.
- If you have a problem or question with translating certain strings, please use "//!!! comment" 
	(without the quotes). The syntax is important, and should be identical to the comments used with @@@ 
	symbols. SirTech will search for !!! to look for Topware problems and questions. This is a more 
	efficient method than detailing questions in email, so try to do this whenever possible.


	
FAST HELP TEXT -- Explains how the syntax of fast help text works.
**************

1) BOLDED LETTERS
	The popup help text system supports special characters to specify the hot key(s) for a button. 
	Anytime you see a '|' symbol within the help text string, that means the following key is assigned
	to activate the action which is usually a button. 

	EX: L"|Map Screen" 

	This means the 'M' is the hotkey. In the game, when somebody hits the 'M' key, it activates that
	button. When translating the text to another language, it is best to attempt to choose a word that
	uses 'M'. If you can't always find a match, then the best thing to do is append the 'M' at the end
	of the string in this format:

	EX: L"Ecran De Carte (|M)" (this is the French translation)

	Other examples are used multiple times, like the Esc key or "|E|s|c" or Space -> (|S|p|a|c|e)

2) NEWLINE
	Any place you see a \n within the string, you are looking at another string that is part of the fast help
	text system. \n notation doesn't need to be precisely placed within that string, but whereever you wish 
	to start a new line. 

	EX: L"Clears all the mercs' positions,\nand allows you to re-enter them manually." 

	Would appear as:

				Clears all the mercs' positions,
				and allows you to re-enter them manually.

	NOTE: It is important that you don't pad the characters adjacent to the \n with spaces. If we did this
				in the above example, we would see

	WRONG WAY -- spaces before and after the \n
	EX: L"Clears all the mercs' positions, \n and allows you to re-enter them manually." 

	Would appear as: (the second line is moved in a character)
		
				Clears all the mercs' positions,
 				 and allows you to re-enter them manually.


@@@ NOTATION
************

	Throughout the text files, you'll find an assortment of comments. Comments are used to describe the
	text to make translation easier, but comments don't need to be translated. A good thing is to search for
	"@@@" after receiving new version of the text file, and address the special notes in this manner. 

!!! NOTATION
************

	As described above, the "!!!" notation should be used by Topware to ask questions and address problems as
	SirTech uses the "@@@" notation.

*/

/*
LOOTF - Foot note. I've rewritten a whole lot of stuff and only marked specific lines and blocks.
	That's where I'm either

		- not sure about the character limit (might not be mentioned but causes trouble when displaying texts?)
		- not sure about the meaning
		- not sure if people will like it (this concerns German speakers)
		- not as creative as to find a perfect replacement

I have also changed stuff people might have found okay, which only troubled me.
This includes
<GERMAN> "Zurückziehen". Klingt einfach nicht. Hört sich an wie sich zur Nachtruhe begeben.
"Zurückgezogen" ist ein Waldschrat. Geändert auf "ausgewichen".
Ich hoffe nur, dass nicht irgendjemand dumm rumschwätzt wegen Kugeln ausweichen oder so.</GERMAN>

Anything else is a-ok and can be filtered out by comparing this cpp with the old version.
I have also added tabs and removed some where I thought it was appropriate (format-wise).
My comments are marked using LOOTF.
Comments for SANDRO are marked using LOOTF - SANDRO.
Remove any LOOTF comment that has been checked, except maybe for "alt." (alternative) stuff or stuff of that sort.

07/2010 LootFragg
*/

CHAR16	XMLTacticalMessages[1000][MAX_MESSAGE_NAMES_CHARS] = 
{
	u"",
};

//Encyclopedia

STR16 pMenuStrings[] =
{
	//Encyclopedia
	u"Orte", // 0
	u"Personen",
	u"Gegenstände",
	u"Aufträge",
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
	u"Eintreten",
};

STR16	pOtherButtonsText[] =
{
	u"Auftrag", 
	u"Akzep.",
};

STR16	pOtherButtonsHelpText[] =
{
	u"Einsatzbesprechung",
	u"Auftrag annehmen",
};


STR16	pLocationPageText[] =
{
	u"Vorherige Seite",
	u"Foto", 
	u"Nächste Seite",
};

STR16	pSectorPageText[] =
{
	u"<<",
	u"Hauptseite",
	u">>",
	u"Typ: ",
	u"Keine Daten",
	u"Es gibt keine Missionen. Fügen Sie Missionen zu der Datei TableData\\BriefingRoom\\BriefingRoom.xml hinzu. Die erste Mission muss SICHTBAR sein. Setzen Sie den Wert Hidden = 0.",
	u"Besprechungszimmer. Bitte drücken sie auf 'Eintreten'.",
};

STR16	pEncyclopediaTypeText[] = 
{
	u"Unbekannt",// 0 - unknown
	u"Stadt", //1 - cities
	u"Luftwaffen Stützpunkt", //2 - SAM Site
	u"Andere Örtlichkeiten", //3 - other location
	u"Minen", //4 - mines 
	u"Militärstützpunkt", //5 - military complex 
	u"Labor",  //6 - laboratory complex 
	u"Fabrik", //7 - factory complex 
	u"Spital", //8 - hospital 
	u"Gefängnis", //9 - prison
    u"Flughafen", //10 - air port 
};

STR16	pEncyclopediaHelpCharacterText[] = 
{
	u"Alle anzeigen",
	u"AIM anzeigen",
	u"MERC anzeigen",
	u"RPC anzeigen",
	u"NPC anzeigen",
	u"Fahrzeuge anzeigen",
	u"BSE anzeigen",
	u"EPC anzeigen",
	u"Filter",
};

STR16	pEncyclopediaShortCharacterText[] = 
{
	u"Alle",
	u"AIM",
	u"MERC",
	u"RPC",
	u"NPC",
	u"Veh.",
	u"BSE",
	u"EPC",
	u"Filter",
};

STR16	pEncyclopediaHelpText[] = 
{
	u"Alles anzeigen",
	u"Städte anzeigen",
	u"Luftwaffenstützpunkte anzeigen",
	u"Andere Örtlichkeiten anzeigen",
	u"Minen anzeigen",
	u"Militärstützpunkte anzeigen",
	u"Labor-Komplexe anzeigen",
	u"Fabriken anzeigen",
	u"Spitäler anzeigen",
	u"Gefängnisse anzeigen",
	u"Flughäfen anzeigen",
};

STR16	pEncyclopediaSkrotyText[] = 
{
	u"Alle",
	u"Stadt",
	u"SAM",
	u"Andere",
	u"Mine",
	u"Mil.",
	u"Lab.",
	u"Fabr.",
	u"Spit.",
	u"Gefän.",
	u"Flugh.",
};

STR16	pEncyclopediaFilterLocationText[] =
{//major location filter button text max 7 chars
//..L"------v"
	u"Alle",//0
	u"Stadt",
	u"SAM",
	u"Mine",
	u"Flugh.",
	u"Wildn.",
	u"Unterg.",
	u"Gebäude",
	u"andere",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Zeige Alle",//facility index + 1
	u"Zeige Stadtsektoren",
	u"Zeige SAM's ",
	u"Zeige Mine",
	u"Zeige Flughäfen",
	u"Zeige Sektoren in der Wildniss",
	u"Zeige Untergrund",
	u"Zeige wichtige Gebäude\n[|L|MT] ändere Filter\n[|R|MT] F. zurücksetzen",
	u"Zeige andere Sektoren",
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

STR16	pEncyclopediaFilterCharText[] =
{//major char filter button text
//..L"------v"
	u"Alle",//0
	u"A.I.M.",
	u"MERC",
	u"RPC",
	u"NPC",
	u"IMP",
	u"Andere",//add new filter buttons before other
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Zeige Alle",//Other index + 1
	u"Zeige A.I.M. Mitarbeiter",
	u"Zeige M.E.R.C Mitarbeiter",
	u"Zeige Rebellen",
	u"Zeige Nichtspieler Charaktere",
	u"Zeige Spieler Charaktere",
	u"Zeige Andere\n[|L|MT] ändere Filter\n[|R|MT] F. zurücksetzen",
};

STR16	pEncyclopediaSubFilterCharText[] =
{//item subfilter button text
//..L"------v"
	u"",//reserved. Insert new AIM filters above!
	u"",//reserved. Insert new MERC filters above!
	u"",//reserved. Insert new RPC filters above!
	u"",//reserved. Insert new NPC filters above!
	u"",//reserved. Insert new IMP filters above!
//Other-----v"
	u"Fahrz.",
	u"EPC",
	u"",//reserved. Insert new Other filters above!
};

STR16	pEncyclopediaFilterItemText[] = 
{//major item filter button text max 7 chars
//..L"------v"
	u"Alle",//0
	u"Hand.W.",
	u"Muni.",
	u"Rüstung",
	u"LBE",
	u"Zubeh.",
	u"Versch.",//add new filter buttons before misc
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Zeige Alle",//misc index + 1
	u"Zeige Handfeuer Waffen\n[|L|MT] ändere Filter\n[|R|MT] F. zurücksetzen",
	u"Zeige Munition\n[|L|MT] ändere Filter\n[|R|MT] Filter zurücksetzen",
	u"Zeige Rüstung\n[|L|MT] ändere Filter\n[|R|MT] Filter zurücksetzen",
	u"Zeige LBE-Gepäck\n[|L|MT] ändere Filter\n[|R|MT] Filter zurücksetzen",
	u"Zeige Zubehör\n[|L|MT] ändere Filter\n[|R|MT] Filter zurücksetzen",
	u"Zeige Verschiedenes\n[|L|MT] ändere Filter\n[|R|MT] F. zurücksetzen",
};

STR16 pEncyclopediaSubFilterItemText[] =
{//item subfilter button text max 7 chars
//..L"------v"
//Guns......v"
	u"Pistole",
	u"M.Pist.",
	u"lei. MG",
	u"Gewehr",
	u"Scharfs",
	u"Sturm G",
	u"MG",
	u"Schrot.",
	u"Schwere",
	u"",//reserved. insert new gun filters above!
//Amunition.v"
	u"Pistole",
	u"M.Pist.",
	u"lei. MG",
	u"Gewehr",
	u"Scharfs",
	u"Sturm G",
	u"MG",
	u"Schrot.",
	u"Schwere",
	u"",//reserved. insert new ammo filters above!
//Armor.....v"
	u"Helm",
	u"Weste",
	u"Hose",
	u"Platte",
	u"",//reserved. insert new armor filters above!
//LBE.......v"
	u"Gürtel",
	u"Weste",
	u"Kampfg.",
	u"Marsch.",
	u"Tasche",
	u"Andere",
	u"",//reserved. insert new LBE filters above!
//Attachments"
	u"Optik",
	u"Seite",
	u"Lauf",
	u"Extern",
	u"Intern",
	u"Andere",
	u"",//reserved. insert new attachment filters above!
//Misc......v"
	u"Messer",
	u"Wurf M.",
	u"Schlag",
	u"Kranate",
	u"Sprengs",
	u"Medikit",
	u"Kit",
	u"Kopf",
	u"Andere",
	u"",//reserved. insert new misc filters above!
//add filters for a new button here
};

STR16 pEncyclopediaFilterQuestText[] =
{//major quest filter button text max 7 chars
//..L"------v"
	u"Alle",
	u"Aktiv",
	u"Abges.",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Zeige Alle",//misc index + 1
	u"Zeige Aktive Quests",
	u"Zeige Abgeschlossene Quests",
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
	u"Alle", //0
	u"Waffen",
	u"Mun.",
	u"LBE",
	u"Sonst.",
	
	u"Alle", //5
	u"Waffen",
	u"Munition",
	u"LBE Gegenstände",
	u"Sonstige",
};

STR16			BoxFilter[] =
{
	// Guns
	u"Schwer",
	u"Pistole",
	u"M. Pist.",
	u"SMG",
	u"Gewehr",
	u"S.Gew.",
	u"A.Gew.",
	u"MG",
	u"Schrot.",

	// Ammo
	u"Pistol",
	u"M. Pist.", //10
	u"SMG",
	u"Gewehr",
	u"S.Gew",
	u"A.Gew.",
	u"MG",
	u"Schrot.",

	// Used
	u"Waffen",
	u"Panz.",
	u"LBE Ausr.",
	u"Sonst.", //20

	// Armour
	u"Helme",
	u"Westen",
	u"Hosen",
	u"Platten",

	// Misc
	u"Klingen",
	u"Wurfm.",
	u"Nah.",
	u"Gran.",
	u"Bomb.",
	u"Med.", //30
	u"Kits",
	u"Gesicht",
	u"LBE",
	u"Sonst.", //34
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
/*CHAR16 gszActionItemDesc[ 34 ][ 30 ] =	// NUM_ACTIONITEMS = 34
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

CHAR16  gszAimPages[ 6 ][ 20 ] =
{
	u"Seite 1/2", //0
	u"Seite 2/2",
	
	u"Seite 1/3",
	u"Seite 2/3",
	u"Seite 3/3",
	
	u"Seite 1/1", //5
};

// by Jazz
CHAR16 zGrod[][500] =
{
	u"Roboter", //0    // Robot
};

STR16 pCreditsJA2113[] =
{
	u"@T,{;JA2 v1.13 Entwicklungsteam",
	u"@T,C144,R134,{;Programmierung",
	u"@T,C144,R134,{;Grafiken und Sounds",
	u"@};(Verschiedene weitere Mods!)",
	u"@T,C144,R134,{;Gegenstände",
	u"@T,C144,R134,{;Weitere Mitwirkende",
	u"@};(Alle weiteren Community-Mitglieder die Ideen und Feedback eingebracht haben!)",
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
//	L".38 Kal",
//	L"9mm",
//	L".45 Kal",
//	L".357 Kal",
//	L"12 Kal",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm NATO",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monster",
//	L"Rakete",
//	L"",
//	L"",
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
//	L".38 Kal",
//	L"9mm",
//	L".45 Kal",
//	L".357 Kal",
//	L"12 Kal",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm N.",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monster",
//	L"Rakete",
//	L"", // dart
//};

CHAR16 WeaponType[][30] =
{
	u"Andere",
	u"Pistole",
	u"MP",
	u"Schwere MP",
	u"Gewehr",
	u"SSG",
	u"SG",
	u"LMG",
	u"Schrotflinte",
};

CHAR16 TeamTurnString[][STRING_LENGTH] =
{
	u"Spielzug Spieler",
	u"Spielzug Gegner",
	u"Spielzug Monster",
	u"Spielzug Miliz",
	u"Spielzug Zivilisten",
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

	u"%s am Kopf getroffen, verliert einen Weisheitspunkt!",
	u"%s an der Schulter getroffen, verliert Geschicklichkeitspunkt!",
	u"%s an der Brust getroffen, verliert einen Kraftpunkt!",
	u"%s an den Beinen getroffen, verliert einen Beweglichkeitspunkt!",
	u"%s am Kopf getroffen, verliert %d Weisheitspunkte!",
	u"%s an der Schulter getroffen, verliert %d Geschicklichkeitspunkte!",
	u"%s an der Brust getroffen, verliert %d Kraftpunkte!",
	u"%s an den Beinen getroffen, verliert %d Beweglichkeitspunkte!",
	u"Unterbrechung!",

	// The first %s is a merc's name, the second is a string from pNoiseVolStr,
	// the third is a string from pNoiseTypeStr, and the last is a string from pDirectionStr

	u"", //obsolete
	u"Verstärkung ist angekommen!",

	// In the following four lines, all %s's are merc names

	u"%s lädt nach.",
	u"%s hat nicht genug Action-Punkte!",
	u"%s leistet Erste Hilfe. (Rückgängig mit beliebiger Taste.)",
	u"%s und %s leisten Erste Hilfe. (Rückgängig mit beliebiger Taste.)",
	// the following 17 strings are used to create lists of gun advantages and disadvantages
	// (separated by commas)
	u"zuverlässig",
	u"unzuverlässig",
	u"Reparatur leicht",
	u"Reparatur schwer",
	u"große Durchschlagskraft",
	u"kleine Durchschlagskraft",
	u"feuert schnell",
	u"feuert langsam",
	u"große Reichweite",
	u"kurze Reichweite",
	u"leicht",
	u"schwer",
	u"klein",
	u"schneller Feuerstoß",
	u"kein Feuerstoß",
	u"großes Magazin",
	u"kleines Magazin",

	// In the following two lines, all %s's are merc names

	u"%ss Tarnung hat sich abgenutzt.",
	u"%ss Tarnung ist weggewaschen.",

	// The first %s is a merc name and the second %s is an item name

	u"Zweite Waffe hat keine Munition!",
	u"%s hat %s gestohlen.",

	// The %s is a merc name

	u"%ss Waffe kann keinen Feuerstoß abgeben.",

	u"Sie haben schon eines davon angebracht.", 
	u"Gegenstände zusammenfügen?",

	// Both %s's are item names

	u"Sie können %s mit %s nicht kombinieren",

	u"Keine",
	u"Waffen entladen",		// = Removing ammo from weapons on the ground on pressing Shift + F if set in options.
	u"Modifikationen",

	//You cannot use "item(s)" and your "other item" at the same time.
	//Ex: You cannot use sun goggles and your gas mask at the same time.
	u"Sie können %s nicht zusammen mit %s benutzen.",	//

	u"Der Gegenstand in Ihrem Cursor kann mit anderen Gegenständen verbunden werden, indem Sie ihn in einer der vier Einbaustellen platzieren.",
	u"Der Gegenstand in Ihrem Cursor kann mit anderen Gegenständen verbunden werden, indem Sie ihn in einer der vier Einbaustellen platzieren. (Aber in diesem Fall sind die Gegenstände nicht kompatibel.)",
	u"Es sind noch Feinde im Sektor!",
	u"Geben Sie %s %s", 
	u"%s am Kopf getroffen!",
	u"Kampf abbrechen?",
	u"Die Modifikation ist permanent. Weitermachen?",
	u"%s fühlt sich frischer!",
	u"%s ist auf Murmeln ausgerutscht!",
	u"%s konnte %s nicht aus der Hand des Feindes stehlen!",
	u"%s hat %s repariert",
	u"Unterbrechung für ",
	u"Ergeben?",
	u"Diese Person will keine Hilfe.", 
	u"Lieber NICHT!",
	u"Wenn Sie zu Skyriders Heli wollen, müssen Sie Söldner einem FAHRZEUG/HELIKOPTER ZUWEISEN.",
	u"%s hat nur Zeit, EINE Waffe zu laden",
	u"Spielzug Bloodcats", 
	u"Dauerfeuer",
	u"kein Dauerfeuer",
	u"genau",
	u"ungenau",
	u"kein Einzelschuss",
	u"Der Feind besitzt keine Gegenstände mehr zum Stehlen!",
	u"Der Feind hat keinen Gegenstand in seiner Hand!",

	u"%s's Wüstentarnung ist nicht mehr effektiv.",
	u"%s's Wüstentarnung wurde herunter gewaschen.",
	
	u"%s's Waldtarnung ist nicht mehr effektiv.",
	u"%s's Waldtarnung wurde herunter gewaschen.",
	
	u"%s's Stadttarnung ist nicht mehr effektiv.",
	u"%s's Stadttarnung wurde herunter gewaschen.",
	
	u"%s's Schneetarnung ist nicht mehr effektiv.",
	u"%s's Schneetarnung wurde herunter gewaschen.",
	u"Sie können %s nicht an dieser Einbaustelle anbringen.",
	u"%s passt in keine freie Einbaustelle.",
	u"Für diese Tasche ist nicht mehr genug Platz.",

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
	u"5 Min",
	u"30 Min",
	u"60 Min",
	u"6 Std", 
};

// Assignment Strings: what assignment does the merc have right now? For example, are they on a squad, training, 
// administering medical aid (doctor) or training a town. All are abbreviated. 8 letters is the longest it can be.
STR16 pAssignmentStrings[] =
{
	u"Trupp 1",
	u"Trupp 2",
	u"Trupp 3",
	u"Trupp 4",
	u"Trupp 5",
	u"Trupp 6",
	u"Trupp 7",
	u"Trupp 8",
	u"Trupp 9",
	u"Trupp 10",
	u"Trupp 11",
	u"Trupp 12",
	u"Trupp 13",
	u"Trupp 14",
	u"Trupp 15",
	u"Trupp 16",
	u"Trupp 17",
	u"Trupp 18",
	u"Trupp 19",
	u"Trupp 20",
	u"Dienst", // on active duty
	u"Doktor", // administering medical aid	
	u"Patient", // getting medical aid
	u"Fahrzeug", // in a vehicle
	u"Transit", // in transit - abbreviated form
	u"Repar.", // repairing
	u"Radio Scan",	// scanning for nearby patrols
	u"Üben", // training themselves
	u"Miliz", // training a town to revolt 
	u"M.Miliz", //training moving militia units		
	u"Trainer", // training a teammate
	u"Rekrut", // being trained by someone else 
	u"Umzug",	// move items
	u"Betrieb", // operating a strategic facility
	u"Essen",		// eating at a facility (cantina etc.)
	u"Pause", // Resting at a facility
	u"Verhör",		// Flugente: interrogate prisoners
	u"Tot", // dead
	u"Koma", // abbreviation for incapacitated	//LOOTF - "Unfähig" klingt schlimm. Geändert auf Koma. Vorschläge?
	u"Gefangen", // Prisoner of war - captured
	u"Hospital", // patient in a hospital		
	u"Leer",	//Vehicle is empty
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
	u"Miliz", // the title of the militia box
	u"Ohne Aufgabe", //the number of unassigned militia troops
	u"Mit Feinden im Sektor können Sie keine Miliz einsetzen!",
	u"Einige Milizen wurden keinem Sektor zugewiesen. Möchten Sie diese Einheiten auflösen?",
};

STR16 pMilitiaButtonString[] = 
{
	u"Autom.", // auto place the militia troops for the player
	u"Fertig", // done placing militia troops
	u"Auflösen", // HEADROCK HAM 3.6: Disband militia
	u"Zuordnungen aufh.", // move all milita troops to unassigned pool
};

STR16 pConditionStrings[] = 
{
	u"Sehr gut", //the state of a soldier .. excellent health
	u"Gut", // good health
	u"Mittel", // fair health
	u"Verwundet", // wounded health
	u"Erschöpft", // tired
	u"Verblutend", // bleeding to death
	u"Bewusstlos", // knocked out 
	u"Stirbt", // near death
	u"Tot", // dead
};

STR16 pEpcMenuStrings[] = 
{
	u"Dienst", // set merc on active duty
	u"Patient", // set as a patient to receive medical aid
	u"Fahrzeug", // tell merc to enter vehicle
	u"Unbewacht", // let the escorted character go off on their own
	u"Abbrechen", // close this menu
};

// look at pAssignmentString above for comments
STR16 pPersonnelAssignmentStrings[] =
{
	u"Trupp 1",
	u"Trupp 2",
	u"Trupp 3",
	u"Trupp 4",
	u"Trupp 5",
	u"Trupp 6",
	u"Trupp 7",
	u"Trupp 8",
	u"Trupp 9",
	u"Trupp 10",
	u"Trupp 11",
	u"Trupp 12",
	u"Trupp 13",
	u"Trupp 14",
	u"Trupp 15",
	u"Trupp 16",
	u"Trupp 17",
	u"Trupp 18",
	u"Trupp 19",
	u"Trupp 20",
	u"Dienst",
	u"Doktor",
	u"Patient",
	u"Fahrzeug",
	u"Transit",
	u"Reparieren",
	u"Radio Scan",	// radio scan
	u"Üben", 
	u"Miliz",
	u"Trainiere Mobile Miliz",
	u"Trainer",
	u"Rekrut",
	u"Gegenstand verschieben",
	u"Betriebspersonal",
	u"Essen",		// eating at a facility (cantina etc.)
	u"Betriebspause",
	u"Gefangene verhören",		// Flugente: interrogate prisoners
	u"Tot",
	u"Koma",			//LOOTF - s.o.
	u"Gefangen",
	u"Hospital", 
	u"Leer",			// Vehicle is empty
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
	u"Trupp 1",
	u"Trupp 2",
	u"Trupp 3",
	u"Trupp 4",
	u"Trupp 5",
	u"Trupp 6",
	u"Trupp 7",
	u"Trupp 8",
	u"Trupp 9",
	u"Trupp 10",
	u"Trupp 11",
	u"Trupp 12",
	u"Trupp 13",
	u"Trupp 14",
	u"Trupp 15",
	u"Trupp 16",
	u"Trupp 17",
	u"Trupp 18",
	u"Trupp 19",
	u"Trupp 20",
	u"Dienst",
	u"Doktor",
	u"Patient",
	u"Fahrzeug",
	u"Transit",
	u"Reparieren",
	u"Radio Scan",	// radio scan
	u"Üben", 
	u"Miliz",
	u"Trainiere Mobile",
	u"Trainer",
	u"Rekrut",
	u"Umzug",	// move items
	u"Betriebspersonal",
	u"Betriebspause",
	u"Gefangene verhören",		// Flugente: interrogate prisoners
	u"Tot",
	u"Unfähig",
	u"Gefangen",
	u"Hospital", // patient in a hospital 
	u"Leer",	// Vehicle is empty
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
	u"Vertragsoptionen:", 
	u"", // a blank line, required
	u"Einen Tag anbieten", // offer merc a one day contract extension
	u"Eine Woche anbieten", // 1 week
	u"Zwei Wochen anbieten", // 2 week
	u"Entlassen", //end merc's contract (used to be "Terminate")
	u"Abbrechen", // stop showing this menu
};

STR16 pPOWStrings[] = 
{
	u"gefangen", //an acronym for Prisoner of War 
	u"??",
};

STR16 pLongAttributeStrings[] =
{
	u"KRAFT", //The merc's strength attribute. Others below represent the other attributes.
	u"GESCHICKLICHKEIT",
	u"BEWEGLICHKEIT", 
	u"WEISHEIT", 
	u"TREFFSICHERHEIT",
	u"MEDIZIN",
	u"TECHNIK",
	u"FÜHRUNGSQUALITÄT",
	u"SPRENGSTOFFE",
	u"ERFAHRUNGSSTUFE",
};

STR16 pInvPanelTitleStrings[] = 
{
	u"Rüstung", // the armor rating of the merc
	u"Gew.", // the weight the merc is carrying
	u"Tarn.", // the merc's camouflage rating
	u"Tarnung:",
	u"Rüstung:",
};

STR16 pShortAttributeStrings[] =
{
	u"Bew", // the abbreviated version of : agility
	u"Ges", // dexterity
	u"Krf", // strength
	u"Fhr", // leadership
	u"Wsh", // wisdom
	u"Erf", // experience level
	u"Trf", // marksmanship skill
	u"Tec", // mechanical skill
	u"Spr", // explosive skill
	u"Med", // medical skill
};

STR16 pUpperLeftMapScreenStrings[] =
{
	u"Aufgabe", // the mercs current assignment 
	u"Vertrag", // the contract info about the merc
	u"Gesundh.", // the health level of the current merc 
	u"Moral", // the morale of the current merc
	u"Zustand",	// the condition of the current vehicle
	u"Tank",	// the fuel level of the current vehicle
};

STR16 pTrainingStrings[] =
{
	u"Üben", // tell merc to train self 
	u"Miliz", // tell merc to train town // 
	u"Trainer", // tell merc to act as trainer
	u"Rekrut", // tell merc to be train by other 
};

STR16 pGuardMenuStrings[] = 
{
	u"Schussrate:", // the allowable rate of fire for a merc who is guarding
	u" Aggressiv feuern", // the merc can be aggressive in their choice of fire rates
	u" Munition sparen", // conserve ammo 
	u" Nur bei Bedarf feuern", // fire only when the merc needs to 
	u"Andere Optionen:", // other options available to merc
	u" Rückzug möglich", // merc can retreat
	u" Deckung möglich", // merc is allowed to seek cover
	u" Kann Kameraden helfen", // merc can assist teammates
	u"Fertig", // done with this menu
	u"Abbruch", // cancel this menu
};

// This string has the same comments as above, however the * denotes the option has been selected by the player
STR16 pOtherGuardMenuStrings[] = 
{
	u"Schussrate:",
	u" *Aggressiv feuern*",
	u" *Munition sparen*",
	u" *Nur bei Bedarf feuern*",
	u"Andere Optionen:",
	u" *Rückzug möglich*",
	u" *Deckung möglich*",
	u" *Kann Kameraden helfen*",
	u"Fertig",
	u"Abbruch",
};

STR16 pAssignMenuStrings[] =
{
	u"Dienst", // merc is on active duty
	u"Doktor", // the merc is acting as a doctor
	u"Disease", // merc is a doctor doing diagnosis TODO.Translate
	u"Patient", // the merc is receiving medical attention
	u"Fahrzeug", // the merc is in a vehicle
	u"Repar.", // the merc is repairing items 
	u"Radio Scan", // Flugente: the merc is scanning for patrols in neighbouring sectors
	u"Snitch", // TODO.Translate // anv: snitch actions
	u"Training", // the merc is training
	u"Umzug",	// move items
	u"Betrieb", // the merc is using/staffing a facility
	u"Abbrechen", // cancel this menu
};

//lal
STR16 pMilitiaControlMenuStrings[] =
{
	u"Angreifen",		// set militia to aggresive
	u"Position halten",	// set militia to stationary
	u"Rückzug",		// retreat militia
	u"An meine Position",	// retreat militia
	u"Auf den Boden",	// retreat militia	
	u"Ducken",
	u"In Deckung gehen",
	u"Alle: Angreifen", 
	u"Alle: Position halten",
	u"Alle: Rückzug",
	u"Alle: An meine Position",
	u"Alle: Ausschwärmen",
	u"Alle: Auf den Boden",
	u"Alle: Ducken",
	u"Alle: In Deckung gehen",
	//L"All: Find items",
	u"Abbrechen",		// cancel this menu
};

//Flugente
STR16 pTraitSkillsMenuStrings[] =
{
	// radio operator
	u"Artillerie befehligen",
	u"Kommunikation stören",
	u"Frequenzen scannen",
	u"Abhöraktion starten",
	u"Verstärkung rufen",
	u"Radiogerät ausschalten",

	// various
	u"Spotter",
};

//Flugente: short description of the above skills for the skill selection menu
STR16 pTraitSkillsMenuDescStrings[] =
{
	// radio operator
	u"Artillerieanschlag befehligen von einem Sektor...",
	u"Alle Funkfrequenzen mit weißem Rauschen füllen, sodass eine Kommunikation nicht mehr möglich ist.",
	u"Nach Störsignalen scannen.",
	u"Das Radiogerät verwenden, um feindliche Bewegungen zu orten.",
	u"Verstärkung aus dem Nachbarsektor anfordern.",
	u"Radiogerät ausschalten, um Batterien zu sparen.",

	// various
	u"Bestimmtes Gebiet beobachten, damit Scharfschützen einen Bonus auf deren Treffsicherheit erhalten.",
};

STR16 pTraitSkillsDenialStrings[] =
{
	u"Benötigt:\n",
	u" - %d AP\n",
	u" - %s\n",
	u" - %s oder höher\n",
	u" - %s oder höher oder\n",
	u" - %d Minuten um fertig zu sein\n",
	u" - Mörser Positionen in Nachbarsektoren\n",
	u" - %s |o|d|e|r %s |u|n|d %s oder %s oder höher\n"
	u" - besessen von einem Dämon",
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

STR16 pRemoveMercStrings[] ={
	u"Söldner entfernen", // remove dead merc from current team
	u"Abbrechen",
};

STR16 pAttributeMenuStrings[] =
{
	u"Gesundheit",
	u"Beweglichkeit",
	u"Geschicklichkeit",
	u"Kraft",
	u"Führungsqualität",
	u"Treffsicherheit",
	u"Technik",
	u"Sprengstoffe",
	u"Medizin",
	u"Abbrechen",
};

STR16 pTrainingMenuStrings[] =
{
 u"Üben", // train yourself 
 u"Miliz", // train the town 
 u"Mobile Miliz",
 u"Trainer", // train your teammates 
 u"Rekrut", // be trained by an instructor 
 u"Abbrechen", // cancel this menu
};

STR16 pSquadMenuStrings[] =
{
	u"Trupp  1",
	u"Trupp  2",
	u"Trupp  3",
	u"Trupp  4",
	u"Trupp  5",
	u"Trupp  6",
	u"Trupp  7",
	u"Trupp  8",
	u"Trupp  9",
	u"Trupp 10",
	u"Trupp 11",
	u"Trupp 12",
	u"Trupp 13",
	u"Trupp 14",
	u"Trupp 15",
	u"Trupp 16",
	u"Trupp 17",
	u"Trupp 18",
	u"Trupp 19",
	u"Trupp 20",
	u"Abbrechen",
};

STR16 pPersonnelTitle[] =
{
	u"Personal", // the title for the personnel screen/program application
};

STR16 pPersonnelScreenStrings[] =
{
	u"Gesundheit: ",	// Stat: Health of merc
	u"Beweglichkeit: ",	// Stat: Agility
	u"Geschicklichkeit: ",	// Stat: Dexterity
	u"Kraft: ",		// Stat: Strength
	u"Führungsqualität: ",	// Stat: Leadership
	u"Weisheit: ",		// Stat: Wisdom
	u"Erfahrungsstufe: ",	// Stat: Experience level
	u"Treffsicherheit: ", 	// Stat: Marksmanship
	u"Technik: ",		// Stat: Mechanical
	u"Sprengstoffe: ",	// Stat: Explosives
	u"Medizin: ",		// Stat: Medical
	u"Med. Vorsorge: ",	// amount of medical deposit put down on the merc
	u"Laufzeit: ",		// time remaining on current contract
	u"Getötet: ",		// number of kills by merc
	u"Mithilfe: ",		// number of assists on kills by merc
	u"Tgl. Kosten:",	// daily cost of merc
	u"Gesamtkosten:",	// total cost of merc
	u"Vertrag:",		// cost of current contract
	u"Diensttage:",		// total service rendered by merc
	u"Schulden:",		// amount left on MERC merc to be paid
	u"Trefferquote:",	// percentage of shots that hit target
	u"Einsätze:",		// number of battles fought
	u"Verwundungen:",	// number of times merc has been wounded
	u"Fähigkeiten:", 	// Traits
	u"Keine Fähigkeiten:",	// No traits
	u"Aktivitäten:", // added by SANDRO
};

// SANDRO - helptexts for merc records
STR16 pPersonnelRecordsHelpTexts[] =
{
	// GETÖTET
	// 0
	u"Elite Soldaten: %d\n",
	u"Reguläre Soldaten: %d\n",
	u"Admin Soldaten: %d\n",
	u"Feindliche Gruppen: %d\n",
	u"Monster: %d\n",	
	u"Panzer: %d\n", 
	u"Andere: %d\n",

	// MITHILFE
	// 7
	u"Söldner: %d\n",
	u"Miliz: %d\n",
	u"Andere: %d\n",

	// TREFFERQUOTE
	// 10
	u"Schüsse gefeuert: %d\n",
	u"Raketen gefeuert: %d\n",
	u"Granaten geworfen: %d\n",
	u"Messer geworfen: %d\n",
	u"Klinge attakiert: %d\n",
	u"Nahkampf attakiert: %d\n",
	u"Gelandete Treffer: %d\n",

	// AKTIVITÄTEN
	// 17
	u"Schlösser geknackt: %d\n",
	u"Schlösser gebrochen: %d\n",
	u"Fallen entschärft: %d\n",
	u"Sprenstoffe entzündet: %d\n",
	u"Gegenstände repariert: %d\n",
	u"Gegenstände kombiniert: %d\n",
	u"Gegenstände gestohlen: %d\n",
	u"Miliz trainiert: %d\n",
	u"Soldaten verbunden: %d\n",
	u"Operation gemacht: %d\n",
	u"Personen bekanntgemacht: %d\n",
	u"Sektoren erkundet: %d\n",
	u"Hinterhalte vermieden: %d\n",
	u"Aufträge erledigt: %d\n",

	// EINSÄTZE
	// 31
	u"Taktische Kämpfe: %d\n",
	u"Automatische Kämpfe: %d\n",
	u"Fluchtversuche: %d\n",
	u"Erfolgreiche Hinterhalte: %d\n",
	u"Schwerster Kampf: %d Feinde\n",

	// VERWUNDUNGEN
	// 36
	u"Angeschossen: %d\n",
	u"Angestochen: %d\n",
	u"Geschlagen: %d\n",
	u"Explosionsverletzungen: %d\n",
	u"Schaden erlitten in Anlagen: %d\n",
	u"Operationen ertragen: %d\n",
	u"Unfälle in Anlagen: %d\n",

	// 43
	u"Charakter:",
	u"Schwächen:",

	u"Persönlichkeit:",

	u"Zombies: %d\n",

	u"Werdegang:",
	u"Personalität:",
};


//These string correspond to enums used in by the SkillTrait enums in SoldierProfileType.h
STR16 gzMercSkillText[] = 
{
	u"Keine Fähigkeiten",
	u"Schlösser knacken",
	u"Nahkampf",
	u"Elektronik",
	u"Nachteinsatz",
	u"Werfen",
	u"Lehren",
	u"Schwere Waffen",
	u"Autom. Waffen",
	u"Schleichen",
	u"Geschickt",
	u"Dieb",
	u"Kampfsport",
	u"Messer",
	u"Scharfschütze",
	u"Getarnt",
	u"(Experte)",
};

//////////////////////////////////////////////////////////
// SANDRO - added this
STR16 gzMercSkillTextNew[] = 
{
	// Major traits
	u"Keine Fertigkeit",

	u"MG-Schütze",
	u"Grenadier",
	u"Präzisionsschütze",
	u"Pfadfinder",
	u"Pistolenschütze",
	u"Faustkämpfer",
	u"Gruppenführer",
	u"Mechaniker",
	u"Sanitäter",	
	// Minor traits
	u"Beidhänder",
	u"Messerkämpfer",
	u"Messerwerfer",
	u"Nachtmensch",
	u"Schleicher",
	u"Läufer",
	u"Kraftsportler",
	u"Sprengmeister",
	u"Ausbilder",
	u"Aufklärer",
	// covert ops is a major trait that was added later
	u"Geheimagent",
	// new minor traits
	u"Funker",	// 21
	u"Snitch",	// 22	// TODO.Translate

	// second names for major skills
	u"MG-Veteran",
	u"Artillerist",
	u"Scharfschütze",
	u"Jäger",
	u"Revolverheld",
	u"Kampfsportler",
	u"Zugführer",
	u"Ingenieur",
	u"Arzt",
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
	u"Spion",			// 42
	u"Placeholder",		// for radio operator (minor trait)
	u"Placeholder",		// for snitch(minor trait)
	u"Mehr...",
	u"diverse",			// for VARIOUSSKILLS
};

// This is pop up help text for the options that are available to the merc
STR16 pTacticalPopupButtonStrings[] =
{
	u"|Stehen/Gehen",
	u"Kauern/Kauernd bewegen (|C)",
	u"Stehen/|Rennen",
	u"Hinlegen/Kriechen (|P)",
	u"B|licken",
	u"Aktion",
	u"Reden",
	u"Untersuchen (|C|t|r|l)",

	//Pop up door menu
	u"Manuell öffnen",
	u"Auf Fallen untersuchen",
	u"Dietrich",
	u"Mit Gewalt öffnen",
	u"Falle entschärfen",
	u"Abschließen",
	u"Aufschließen",
	u"Schloss aufsprengen",
	u"Brecheisen benutzen",
	u"Rückgängig (|E|s|c)",
	u"Schließen",
};

// Door Traps. When we examine a door, it could have a particular trap on it. These are the traps.
STR16 pDoorTrapStrings[] =
{
	u"keine Falle",
	u"eine Sprengstofffalle",
	u"eine elektrische Falle",
	u"eine Falle mit Sirene",
	u"eine Falle mit stummem Alarm",
};

// Contract Extension. These are used for the contract extension with AIM mercenaries.
STR16 pContractExtendStrings[] =
{
	u"1 Tag",
	u"1 Woche",
	u"2 Wochen",
};

// On the map screen, there are four columns. This text is popup help text that identifies the individual columns.
STR16 pMapScreenMouseRegionHelpText[] =
{
	u"Charakter auswählen",
	u"Söldner einteilen",
	u"Marschroute",

	//The new 'c' key activates this option. Either reword this string to include a 'c' in it, or leave as is.
	u"Vertrag für Söldner (|c)",

	u"Söldner entfernen",
	u"Schlafen", 
};

// volumes of noises 
STR16 pNoiseVolStr[] =
{
	u"LEISE",
	u"DEUTLICH",
	u"LAUT",
	u"SEHR LAUT",
};

// types of noises 
STR16 pNoiseTypeStr[] =
{
	u"EIN UNBEKANNTES GERÄUSCH",
	u"EINE BEWEGUNG",
	u"EIN KNARREN",
	u"EIN KLATSCHEN",
	u"EINEN AUFSCHLAG",
	u"EINEN SCHUSS",
	u"EINE EXPLOSION",
	u"EINEN SCHREI",
	u"EINEN AUFSCHLAG",
	u"EINEN AUFSCHLAG",
	u"EIN ZERBRECHEN",
	u"EIN ZERSCHMETTERN",
};

// Directions that are used throughout the code for identification.
STR16 pDirectionStr[] = 
{
	u"NORDOSTEN",
	u"OSTEN",
	u"SÜDOSTEN",
	u"SÜDEN",
	u"SÜDWESTEN",
	u"WESTEN",
	u"NORDWESTEN",
	u"NORDEN",
};

// These are the different terrain types. 
STR16 pLandTypeStrings[] =
{
	u"Stadt",
	u"Straße",
	u"Ebene",
	u"Wüste",
	u"Lichter Wald",
	u"Dichter Wald",	 
	u"Sumpf",
	u"See/Ozean",	
	u"Hügel",
	u"Unpassierbar",
	u"Fluss",		//river from north to south
	u"Fluss",		//river from east to west
	u"Fremdes Land",
	//NONE of the following are used for directional travel, just for the sector description.
	u"Tropen",
	u"Farmland",
	u"Ebene, Straße",
	u"Wald, Straße", 
	u"Farm, Straße",
	u"Tropen, Straße",
	u"Wald, Straße", 
	u"Küste",
	u"Berge, Straße",
	u"Küste, Straße",
	u"Wüste, Straße",
	u"Sumpf, Straße",
	u"Wald, Raketen",
	u"Wüste, Raketen",
	u"Tropen, Raketen",
	u"Meduna, Raketen",

	//These are descriptions for special sectors
	u"Cambria Hospital",
	u"Drassen Flugplatz", 
	u"Meduna Flugplatz",
	u"Raketen",
	u"Tankstelle",	// refuel site
	u"Rebellenlager", //The rebel base underground in sector A10
	u"Tixa, Keller",	//The basement of the Tixa Prison (J9)
	u"Monsterhöhle",	//Any mine sector with creatures in it
	u"Orta, Keller",	//The basement of Orta (K4)
	u"Tunnel",				//The tunnel access from the maze garden in Meduna 
										//leading to the secret shelter underneath the palace
	u"Bunker",				//The shelter underneath the queen's palace
	u"",							//Unused
};

STR16 gpStrategicString[] =
{
	//     The first %s can either be bloodcats or enemies.
	u"",	//Unused
	u"%s wurden entdeckt in Sektor %c%d und ein weiterer Trupp wird gleich ankommen.",	//STR_DETECTED_SINGULAR
	u"%s wurden entdeckt in Sektor %c%d und weitere Trupps werden gleich ankommen.",	//STR_DETECTED_PLURAL
	u"Gleichzeitige Ankunft koordinieren?",							//STR_COORDINATE

	//Dialog strings for enemies.

	u"Feind bietet die Chance zum Aufgeben an.",						//STR_ENEMY_SURRENDER_OFFER
	u"Feind hat restliche bewusstlose Söldner gefangen genommen.",				//STR_ENEMY_CAPTURED

	//The text that goes on the autoresolve buttons							

	u"Rückzug", 		//The retreat button						//STR_AR_RETREAT_BUTTON
	u"Fertig",		//The done button						//STR_AR_DONE_BUTTON

	//The headers are for the autoresolve type (MUST BE UPPERCASE)

	u"VERTEIDIGUNG",									//STR_AR_DEFEND_HEADER
	u"ANGRIFF",										//STR_AR_ATTACK_HEADER
	u"BEGEGNUNG",										//STR_AR_ENCOUNTER_HEADER
	u"Sektor",		//The Sector A9 part of the header				//STR_AR_SECTOR_HEADER

	//The battle ending conditions						

	u"SIEG!",										//STR_AR_OVER_VICTORY
	u"NIEDERLAGE!",										//STR_AR_OVER_DEFEAT
	u"AUFGEGEBEN!",										//STR_AR_OVER_SURRENDERED
	u"GEFANGENGENOMMEN!",									//STR_AR_OVER_CAPTURED
	u"AUSGEWICHEN!",									//STR_AR_OVER_RETREATED

	//These are the labels for the different types of enemies we fight in autoresolve.

	u"Miliz",									//STR_AR_MILITIA_NAME,
	u"Elite",									//STR_AR_ELITE_NAME,
	u"Soldat",									//STR_AR_TROOP_NAME,
	u"Admin.",									//STR_AR_ADMINISTRATOR_NAME,
	u"Monster",									//STR_AR_CREATURE_NAME,

	//Label for the length of time the battle took

	u"Zeit verstrichen",								//STR_AR_TIME_ELAPSED,

	//Labels for status of merc if retreating. (UPPERCASE)			

	u"IST AUSGEWICHEN",								//STR_AR_MERC_RETREATED,
	u"WEICHT AUS",									//STR_AR_MERC_RETREATING,
	u"RÜCKZUG",									//STR_AR_MERC_RETREAT,

	//PRE BATTLE INTERFACE STRINGS
	//Goes on the three buttons in the prebattle interface. The Auto resolve button represents
	//a system that automatically resolves the combat for the player without having to do anything.
	//These strings must be short (two lines -- 6-8 chars per line)

	u"Autom. Kampf",									//STR_PB_AUTORESOLVE_BTN,
	u"Gehe zu Sektor",								//STR_PB_GOTOSECTOR_BTN,
	u"Rückzug",									//STR_PB_RETREATMERCS_BTN,

	//The different headers(titles) for the prebattle interface.
	u"FEINDBEGEGNUNG",							
	u"FEINDLICHE INVASION",					
	u"FEINDLICHER HINTERHALT",
	u"FEINDLICHEN SEKTOR BETRETEN",				
	u"MONSTERANGRIFF",
	u"BLOODCAT-HINTERHALT",							
	u"BLOODCAT-HÖHLE BETRETEN",			

	//Various single words for direct translation. The Civilians represent the civilian
	//militia occupying the sector being attacked. Limited to 9-10 chars

	u"Ort",
	u"Feinde",
	u"Söldner",
	u"Miliz",
	u"Monster",
	u"Bloodcats",
	u"Sektor",
	u"Keine",			//If there are no uninvolved mercs in this fight.
	u"n.a.",			//Acronym of Not Applicable
	u"T",				//One letter abbreviation of day
	u"h",				//One letter abbreviation of hour

	//TACTICAL PLACEMENT USER INTERFACE STRINGS
	//The four buttons 

	u"Räumen",
	u"Verteilen",
	u"Gruppieren",
	u"Fertig",

	//The help text for the four buttons. Use \n to denote new line (just like enter).

	u"Söldner räumen ihre Positionen\n und können manuell neu platziert werden. (|C)", 
	u"Söldner |schwärmen in alle Richtungen aus\n wenn der Button gedrückt wird.",
	u"Mit diesem Button können Sie wählen, wo die Söldner |gruppiert werden sollen.",
	u"Klicken Sie auf diesen Button, wenn Sie die\n Positionen der Söldner gewählt haben. (|E|n|t|e|r)",
	u"Sie müssen alle Söldner positionieren\n bevor die Schlacht beginnt.",

	//Various strings (translate word for word)

	u"Sektor",
	u"Eintrittspunkte wählen",

	//Strings used for various popup message boxes. Can be as long as desired.

	u"Das sieht nicht gut aus. Gelände ist unzugänglich. Versuchen Sie es an einer anderen Stelle.",
	u"Platzieren Sie Ihre Söldner in den markierten Sektor auf der Karte.",

	//This message is for mercs arriving in sectors. Ex: Red has arrived in sector A9.
	//Don't uppercase first character, or add spaces on either end.

	u"ist angekommen im Sektor", 

	//These entries are for button popup help text for the prebattle interface. All popup help
	//text supports the use of \n to denote new line. Do not use spaces before or after the \n.
	u"Entscheidet Schlacht |automatisch für Sie\nohne Karte zu laden.",
	u"Sie können den PC-Kampf-Modus nicht benutzen, während Sie\neinen vom Feind verteidigten Ort angreifen.",
	u"Sektor b|etreten und Feind in Kampf verwickeln.",
	u"Gruppe zum vorigen Sektor zu|rückziehen.",				//singular version
	u"Alle Gruppen zum vorigen Sektor zu|rückziehen.", //multiple groups with same previous sector

	//various popup messages for battle conditions. 

	//%c%d is the sector -- ex: A9
	u"Feinde attackieren Ihre Miliz im Sektor %c%d.",
	//%c%d is the sector -- ex: A9
	u"Monster attackieren Ihre Miliz im Sektor %c%d.",
	//1st %d refers to the number of civilians eaten by monsters, %c%d is the sector -- ex: A9
	//Note: the minimum number of civilians eaten will be two.
	u"Monster attackieren und töten %d Zivilisten im Sektor %s.",
	//%s is the sector -- ex: A9
	u"Feinde attackieren Ihre Söldner im Sektor %s. Alle Söldner sind bewusstlos!",
	//%s is the sector -- ex: A9
	u"Monster attackieren Ihre Söldner im Sektor %s. Alle Söldner sind bewusstlos!",

	// Flugente: militia movement forbidden due to limited roaming	// TODO.Translate
	u"Militia cannot move here (RESTRICT_ROAMING = TRUE).",
	u"War room isn't staffed - militia move aborted!",
};

STR16 gpGameClockString[] = 
{
	//This is the day represented in the game clock. Must be very short, 4 characters max.
	u"Tag",	
};

//When the merc finds a key, they can get a description of it which 
//tells them where and when they found it.
STR16 sKeyDescriptionStrings[2]=
{
	u"gefunden im Sektor:",
	u"gefunden am:",
};

//The headers used to describe various weapon statistics.
CHAR16		gWeaponStatsDesc[][ 19 ] =
{
	// HEADROCK: Changed this for Extended Description project
	u"Status:",
	u"Gew.:", //weight
	u"AP Kosten",	
	u"Reichw.:",		// Range
	u"Schaden:",		
	u"Anzahl:", 		// Number of bullets left in a magazine
	u"AP:",			// abbreviation for Action Points
	u"=",
	u"=",
						//Lal: additional strings for tooltips
	u"Genauigkeit:",	//9
	u"Reichweite:",		//10	
	u"Schaden:", 		//11
	u"Gewicht:",		//12
	u"Bet. Schaden:",	//13
	// HEADROCK: Added new strings for extended description ** REDUNDANT **
	u"Zubehör:",	//14	// Attachments
	u"AUTO/5:",		//15
	u"Verf. Munition:",		//16

	u"Standard:",	//17 //WarmSteel - So we can also display default attachments
	u"Schmutz:",	// 18	//added by Flugente
	u"Platz:", // 19 //space left on Molle items

};

// HEADROCK: Several arrays of tooltip text for new Extended Description Box

STR16		gzWeaponStatsFasthelpTactical[ 33 ] =
{	
	u"|R|e|i|c|h|w|e|i|t|e\n \nDie effektive Reichweite dieser Waffe\nAngriffe jenseits dieser Reichweite führt zu drastischen Genauigkeitseinbußen.\n \nHöher ist besser.",
	u"|S|c|h|a|d|e|n\n \nDas Schadenspotential der Waffe.\nDie Waffe wird in der Regel diesen \n(oder ähnlichen) Schaden an ungeschützten Zielen verursachen.\n \nHöher ist besser.",
	u"|G|e|n|a|u|i|g|k|e|i|t\n \nDieser Wert gibt die Exaktheit der Waffe\n(Trefferwahrscheinlichkeit) an, je nachdem,\nwie gut oder schlecht das Design der Waffe ist.\n \nHöher ist besser.",
	u"|Z|i|e|l|g|e|n|a|u|i|g|k|e|i|t\n \nThis is the maximum number of aiming clicks allowed\nwhen using this gun.\n \nEach aiming-click will make an attack more\naccurate.\n \nHöher ist besser.",
	u"|Z|i|e|l|e|n|-|M|o|d|i|f|i|k|a|t|o|r\n \nEin Modifikator, welcher die Wirksamkeit\nder Waffe bei jedem Zielgenauigkeits-Klick verändert\n \nHöher ist besser.",
	u"|M|i|n|. |R|e|i|c|h|w|e|i|t|e |f|ü|r |Z|i|e|l|e|n|-|B|o|n|u|s\n \nDer minimale Bereich zum Ziel welcher erforderlich ist,\num den Zielen-Modifikator verwenden zu können.\n \nNiedriger ist besser.",
	u"|T|r|e|f|f|e|r|-|M|o|d|i|f|i|k|a|t|o|r\n \nEin Modifikator zur Trefferwahrscheinlichkeit\nbei jedem Schuss der mit dieser Waffe abgefeuert wird.\n \nHöher ist besser.",
	u"|O|p|t|i|m|a|l|e |L|a|s|e|r |R|e|i|c|h|w|e|i|t|e\n \nDie Entfernung (in Felder) bei der die angebrachte Lasermarkierung\nauf der Waffe die beste Effektivität erreicht.\n \nHöher ist besser.",
	u"|M|ü|n|d|u|n|g|s|f|e|u|e|r |U|n|t|e|r|d|r|ü|c|k|u|n|g\n \nWenn dieses Symbol erscheint, bedeutet dies, dass die Waffe\nkein Mündungsfeuer verursacht, wenn geschossen wird.",
	u"|L|a|u|t|s|t|ä|r|k|e\n \nAngriffe mit dieser Waffe können bis zu der\nangezeigten Distanz (in Felder) gehört werden.\n \nNiedriger ist besser.",
	u"|Z|u|v|e|r|l|ä|s|s|i|g|k|e|i|t\n \nDieser Wert zeigt an, wie schnell die Waffe\nim Kampf bei Benützung schadhaft werden kann.\n \nHöher ist besser.",
	u"|R|e|p|a|r|a|t|u|r|l|e|i|c|h|t|i|g|k|e|i|t\n \nBestimmt, wie schwierig es ist, die Waffe\nzu reparieren und wer sie vollständig reparieren kann.\n \ngrün = Jeder kann sie reparieren.\n \ngelb = Nur Techniker und spezielle NPCs können\nsie über die Reparaturschwelle hinaus reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
	u"",	//12
	u"APs zum Anlegen",
	u"APs für Einzelschuss",
	u"APs für Feuerstoß",
	u"APs für Autofeuer",
	u"APs zum Nachladen",
	u"APs zum manuellen Nachladen",
	u"Feuerstoß-Streuung (Niedriger ist besser)",	//19
	u"Zweibein-Modifikator",
	u"Autofeuer: Schüsse je 5 AP",
	u"Autofeuer-Streuung (Niedriger ist besser)",
	u"Burst/Auto-Streuung (Niedriger ist besser)",	//23
	u"APs zum Werfen",
	u"APs zum Abschießen",
	u"APs zum Stechen",
	u"Kein Einzelschuss!",
	u"Kein Feuerstoß!",
	u"Kein Autofeuer!",
	u"APs zum Schlagen",
	u"",
	u"|R|e|p|a|r|a|t|u|r|l|e|i|c|h|t|i|g|k|e|i|t\n \nBestimmt, wie schwierig es ist, die Waffe\nzu reparieren und wer sie vollständig reparieren kann.\n \ngrün = Jeder kann sie reparieren.\n \ngelb = Nur spezielle NPCs können\nsie über die Reparaturschwelle hinaus reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
};

STR16		gzMiscItemStatsFasthelp[ 35 ] =
{
	u"Gegenstandsgrößen-Modifikator (Niedriger ist besser)",
	u"Zuverlässigkeits-Modifikator",
	u"Schalldämpfung (Niedriger ist besser)",
	u"Mündungsfeuerdämpfung",
	u"Zweibein-Modifikator",
	u"Reichweiten-Modifikator",
	u"Treffer-Modifikator",
	u"Beste Laser-Reichweite",
	u"Zielen-Bonus-Modifikator",
	u"Schusszahlmodifikator Feuerstoß",			//LOOTF - geändert von "Feuerstoßgrößen-Modifikator"
	u"Feuerstoßstreuungs-Modifikator",
	u"Dauerfeuerstreuungs-Modifikator",
	u"AP-Modifikator",
	u"AP-Modifikator Feuerstoß (Niedriger ist besser)",	//LOOTF - geändert von "AP für Feuerstoß Modifikator.."
	u"AP-Modifikator Dauerfeuer (Niedriger ist besser)",	//LOOTF - geändert von "AP für Autofeuer Modifikator.."
	u"AP-Modifikator Waffenvorhalt",				//LOOTF - geändert von "AP für Anlegen Modifikator"
	u"AP-Modifikator Nachladen",				//LOOTF - geändert von "AP für Nachladen Mofifikator"
	u"Magazingrößen-Modifikator",
	u"AP-Modifikator für Angriff",				//LOOTF - geändert von "AP für Angriff Modifikator"
	u"Schaden-Modifikator",
	u"Nahkampf-Modifikator",
	u"Waldtarnung",
	u"Stadt-Tarnung",
	u"Wüstentarnung",
	u"Schneetarnung",
	u"Anschleichen-Modifikator",
	u"Hörweiten-Modifikator",
	u"Sichtweiten-Modifikator",
	u"Tagsichtweiten-Modifikator",
	u"Nachtsichtweiten-Modifikator",
	u"Grelles-Licht-Modifikator",
	u"Höhlensicht-Modifikator",
	u"Tunnelblick-Modifikator (Niedriger ist besser)",
	u"Minimale Reichweite für Zielbonus",
	u"Hold |C|t|r|l to compare items", // item compare help text // TODO.Translate
};

// HEADROCK: End new tooltip text

// HEADROCK HAM 4: New condition-based text similar to JA1.
STR16 gConditionDesc[] =
{
	u"In ",
	u"PERFEKTEM",
	u"EXZELLENTEM",
	u"GUTEM",
	u"NORMALEM",
	u"NICHT GUTEM",
	u"SCHLECHTEM",
	u"SCHRECKLICHEM",
	u" Zustand."
};

//The headers used for the merc's money.
CHAR16 gMoneyStatsDesc[][ 14 ] =
{
	u"Betrag",
	u"verbleibend:", //this is the overall balance
	u"Betrag",
	u"teilen:",	// the amount he wants to separate from the overall balance to get two piles of money

	u"Konto",	
	u"Saldo:",		
	u"Betrag",	
	u"abheben:",	
};

//The health of various creatures, enemies, characters in the game. The numbers following each are for comment
//only, but represent the precentage of points remaining. 
CHAR16 zHealthStr[][13] =	//used to be 10
{
	u"STIRBT",	//	>= 0
	u"KRITISCH", 	//	>= 15
	u"SCHLECHT",	//	>= 30
	u"VERWUNDET",	//	>= 45
	u"GESUND",	//	>= 60
	u"STARK",	// 	>= 75
	u"SEHR GUT",	// 	>= 90
	u"GEFANGEN",	// added by Flugente
};

STR16 gzHiddenHitCountStr[1] =
{
	u"?",	
};

STR16 gzMoneyAmounts[6] = 
{ 
	u"$1000",
	u"$100",
	u"$10",
	u"OK", 
	u"Abheben", 	// Money from pile
	u"Abheben",	// Money from account
};

// short words meaning "Advantages" for "Pros" and "Disadvantages" for "Cons." 
CHAR16 gzProsLabel[10] = 
{
	u"Pro:",
};

CHAR16 gzConsLabel[10] = 
{
	u"Kont:",
};

//Conversation options a player has when encountering an NPC
CHAR16 zTalkMenuStrings[6][ SMALL_STRING_LENGTH ] =
{
	u"Wie bitte?", 		//meaning "Repeat yourself" 
	u"Freundlich",		//approach in a friendly
	u"Direkt",		//approach directly - let's get down to business
	u"Drohen",		//approach threateningly - talk now, or I'll blow your face off
	u"Geben",		
	u"Rekrutieren",
};

//Some NPCs buy, sell or repair items. These different options are available for those NPCs as well.
CHAR16 zDealerStrings[4][ SMALL_STRING_LENGTH ]=
{
	u"Handeln",	
	u"Kaufen",
	u"Verkaufen",
	u"Reparieren",
};

CHAR16 zDialogActions[1][ SMALL_STRING_LENGTH ] = 
{
	u"Fertig",
};

STR16 pVehicleStrings[] =
{
	u"Eldorado",
	u"Hummer",		// a hummer jeep/truck -- military vehicle
	u"Eisverkaufswagen",
	u"Jeep",
	u"Panzer",
	u"Helikopter",
};

STR16 pShortVehicleStrings[] =
{
	u"Eldor.",
	u"Hummer",			// the HMVV
	u"Laster",
	u"Jeep",
	u"Tank",
	u"Heli", 			// the helicopter
};

STR16 zVehicleName[] =
{
	u"Eldorado",
	u"Hummer",		//a military jeep. This is a brand name.
	u"Laster",		// Ice cream truck
	u"Jeep",
	u"Panzer",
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
	u"Luftangriff",
	u"Automatisch Erste Hilfe leisten?",
	
	// CAMFIELD NUKE THIS and add quote #66.
	
	u"%s bemerkt, dass Teile aus der Lieferung fehlen.",
	
	// The %s is a string from pDoorTrapStrings
	
	u"Das Schloss hat %s.", 
	u"Es gibt kein Schloss.",
	u"Erfolg!",
	u"Fehlschlag.",
	u"Erfolg!",
	u"Fehlschlag.",
	u"Das Schloss hat keine Falle.",
	u"Erfolg!",
	// The %s is a merc name
	u"%s hat nicht den richtigen Schlüssel.",
	u"Die Falle am Schloss ist entschärft.",
	u"Das Schloss hat keine Falle.",
	u"Geschl.",
	u"TÜR",
	u"FALLE AN",
	u"Geschl.",
	u"GEÖFFNET",
	u"EINGETRETEN",
	u"Hier ist ein Schalter. Betätigen?",
	u"Falle entschärfen?",
	u"Zurück...",
	u"Weiter...",
	u"Mehr...",

	// In the next 2 strings, %s is an item name

	u"%s liegt jetzt auf dem Boden.",
	u"%s ist jetzt bei %s.",

	// In the next 2 strings, %s is a name

	u"%s hat den vollen Betrag erhalten.",
	u"%s bekommt noch %d.",
	u"Detonationsfrequenz auswählen:",		//in this case, frequency refers to a radio signal
	u"Wie viele Züge bis zur Explosion:",		//how much time, in turns, until the bomb blows
	u"Ferngesteuerte Zündung einstellen:",		//in this case, frequency refers to a radio signal
	u"Falle entschärfen?",
	u"Blaue Flagge wegnehmen?",
	u"Blaue Flagge hier aufstellen?",
	u"Zug beenden",

	// In the next string, %s is a name. Stance refers to way they are standing.

	u"Wollen Sie %s wirklich angreifen?",
	u"Fahrzeuge können ihre Haltung nicht ändern.",
	u"Der Roboter kann seine Haltung nicht ändern.",

	// In the next 3 strings, %s is a name

	//%s can't change to that stance here
	u"%s kann die Haltung hier nicht ändern.",

	u"%s kann hier nicht versorgt werden.",	
	u"%s braucht keine Erste Hilfe.",
	u"Kann nicht dorthin gehen.",
	u"Ihr Team ist komplett. Kein Platz mehr für Rekruten.",	//there's no room for a recruit on the player's team

	// In the next string, %s is a name

	u"%s wird rekrutiert.",

	// Here %s is a name and %d is a number

	u"%s bekommt noch %d $.",

	// In the next string, %s is a name

	u"%s eskortieren?",

	// In the next string, the first %s is a name and the second %s is an amount of money (including $ sign)

	u"%s für %s pro Tag anheuern?",

	// This line is used repeatedly to ask player if they wish to participate in a boxing match. 

	u"Kämpfen?",

	// In the next string, the first %s is an item name and the 
	// second %s is an amount of money (including $ sign)

	u"%s für %s kaufen?",

	// In the next string, %s is a name

	u"%s wird von Trupp %d eskortiert.",

	// These messages are displayed during play to alert the player to a particular situation

	u"KLEMMT",						//weapon is jammed.
	u"Roboter braucht Munition vom Kaliber %s.",		//Robot is out of ammo
	u"Dorthin werfen? Unmöglich.",				//Merc can't throw to the destination he selected

	// These are different buttons that the player can turn on and off.

	u"Schleichen (|Z)",
	u"Kartenbildschir|m",
	u"Spielzug been|den",
	u"Sprechen",
	u"Stumm",
	u"Aufrichten (|P|g|U|p)",
	u"Ebene wechseln (|T|a|b)",
	u"Klettern / Springen (|J)",
	u"Ducken (|P|g|D|n)",
	u"Untersuchen (|C|t|r|l)",
	u"Voriger Söldner",
	u"Nächster Söldner (|S|p|a|c|e)",
	u"|Optionen",
	u"Feuermodus (|B)",
	u"B|lickrichtung",
	u"Gesundheit: %d/%d\nEnergie: %d/%d\nMoral: %s",
	u"Was?",					//this means "what?" 
	u"Weiter",					//an abbrieviation for "Continued" (displayed on merc portrait)
	u"Schleichen aus für %s.",
	u"Schleichen an für %s.",
	u"Zustand: %d/%d\nTreibstoff: %d/%d",
	u"Fahrzeug verlassen",
	u"Trupp wechseln",
	u"Fahren",
	u"n.a.",					//this is an acronym for "Not Applicable." 
	u"Benutzen ( Faustkampf )",
	u"Benutzen ( Feuerwaffe )",
	u"Benutzen ( Hieb-/Stichwaffe )",
	u"Benutzen ( Sprengstoff )",
	u"Benutzen ( Verbandskasten )",
	u"(Fangen)",
	u"(Nachladen)",
	u"(Geben)",
	u"%s Falle wurde ausgelöst.", 
	u"%s ist angekommen.",
	u"%s hat keine Action-Punkte mehr.",
	u"%s ist nicht verfügbar.",
	u"%s ist fertig verbunden.",
	u"%s sind die Verbände ausgegangen.",
	u"Feind im Sektor!",
	u"Keine Feinde in Sicht.",
	u"Nicht genug Action-Punkte.",
	u"Niemand bedient die Fernbedienung.",
	u"Feuerstoß hat Magazin geleert!",
	u"SOLDAT",
	u"MONSTER", 
	u"MILIZ",
	u"ZIVILIST",
	u"ZOMBIE",
	u"PRISONER",
	u"Sektor verlassen",
	u"OK",
	u"Abbruch",
	u"Gewählter Söldner",
	u"Ganzer Trupp",
	u"Gehe zu Sektor",

	u"Gehe zu Karte", 
	
	u"Sie können den Sektor von dieser Seite aus nicht verlassen.",
	u"Sie können den Sektor nicht verlassen im Rundenmodus.",
	u"%s ist zu weit weg.",
	u"Baumkronen entfernen",
	u"Baumkronen zeigen",
	u"KRÄHE",				//Crow, as in the large black bird
	u"NACKEN",
	u"KOPF",
	u"TORSO",
	u"BEINE",
	u"Der Herrin sagen, was sie wissen will?",
	u"Fingerabdruck-ID gespeichert",
	u"Falsche Fingerabdruck-ID. Waffe außer Betrieb",
	u"Ziel erfasst",
	u"Weg blockiert",
	u"Geld einzahlen/abheben",		//Help text over the $ button on the Single Merc Panel 
	u"Niemand braucht Erste Hilfe.",
	u"Klemmt.",				//Short form of JAMMED, for small inv slots
	u"Kann da nicht hin.",			// used ( now ) for when we click on a cliff
	u"Weg ist blockiert. Mit dieser Person den Platz tauschen?",
	u"Person will sich nicht bewegen",
	// In the following message, '%s' would be replaced with a quantity of money (e.g. $200)
	u"Mit der Zahlung von %s einverstanden?",
	u"Gratisbehandlung akzeptieren?",
	u"%s heiraten?", //Daryl
	u"Schlüsselring",
	u"Das ist mit einem EPC nicht möglich.",
	u"%s verschonen?", //Krott
	u"Außer Reichweite",
	u"Arbeiter",	//People that work in mines to extract precious metals
	u"Fahrzeug kann nur zwischen Sektoren fahren",
	u"Automatische Erste Hilfe nicht möglich",
	u"Weg blockiert für %s",
	u"Ihre von %s Truppe gefangenen Soldaten sind hier inhaftiert", //Deidrannas
	u"Schloss getroffen",
	u"Schloss zerstört",
	u"Noch jemand an der Tür.",
	u"Gesundh.: %d/%d\nTank: %d/%d",
	u"%s kann %s nicht sehen.",		// Cannot see person trying to talk to
	u"Anbringung entfernt",
	u"Sie können kein weiteres Fahrzeug mehr verwenden, da Sie bereits 2 haben",

	// added by Flugente for defusing/setting up trap networks
	u"Detonations-Frequenz (1 - 4) oder Entschärfungs-Frequenz (A - D):",
	u"Entschärfungs-Frequenz:",
	u"Detonations-Frequenz (1 - 4) und die Entschärfungs-Frequenz (A - D):",
	u"Detonations-Zeit (in Züge) (1 - 4) und die Entschärfungs-Frequenz (A - D):",
	u"Stolperdraht-Hierarchie (1 - 4) und das Netzwerk (A - D):",

	// added by Flugente to display health and poisoning
	u"Gesundheit: %d/%d\nGift: %d/%d\nAusdauer: %d/%d\nMoral: %s",

	// added by Flugente to display food status
	u"Gesundheit: %d/%d\nAusdauer: %d/%d\nMoral: %s\nWasser: %d%s\nEssen: %d%s",
	u"Ges.: %d/%d\nGift: %d/%d\nAusd.: %d/%d\nMoral: %s\nWasser: %d%s\nEssen: %d%s",

	// added by Flugente: selection of a function to call in tactical
	u"Was möchten Sie tun?",
	u"Feldflasche auffüllen",
	u"Waffen reinigen (Merc)",
	u"Waffen reinigen (Team)",
	u"Kleidung ausziehen",
	u"Verkleidung loswerden",
	u"Miliz inspizieren",
	u"Miliz ausrüsten",
	u"Verkleidung testen",
	u"unused",

	// added by Flugente: decide what to do with the corpses
	u"Was möchten Sie mit der Leiche tun?",
	u"Enthaupten",
	u"Ausweiden",
	u"Kleidung nehmen",
	u"Leiche nehmen",

	// Flugente: weapon cleaning
	u"%s reinigte %s",

	// added by Flugente: decide what to do with prisoners
	u"Sie haben kein Gefängnis für die Gefangenen und müssen diese nun laufen lassen",
	u"Wohin mit den Gefangenen?",
	u"Entlassen",
	u"Was möchten Sie tun?",
	u"Kapitulation fordern",
	u"Kapitulation anbieten",
	u"Sprechen",

    // added by sevenfm: disarm messagebox options, messages when arming wrong bomb
    u"Falle entschärfen",
    u"Falle untersuchen",
    u"Blaue Flagge entfernen",
    u"Sprengen!",
    u"Stolperdraht aktivieren",
    u"Stolperdraht deaktivieren",
    u"Stolperdraht freilegen",
    u"Kein Zünder/Fernzünder gefunden!",
    u"Diese Bombe ist bereis scharf!",
    u"Sicher",
    u"Fast sicher",
    u"Riskant",
    u"Gefährlich",
    u"Hohe Gefahr!",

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
	u"Der nächste Sektor wird sofort geladen, wenn Sie das Kästchen aktivieren.",
	u"Sie kommen sofort zum Kartenbildschirm, wenn Sie das Kästchen aktivieren\nweil die Reise Zeit braucht.",

	//If you attempt to leave a sector when you have multiple squads in a hostile sector.
	u"Der Sektor ist von Feinden besetzt. Sie können keine Söldner hier lassen.\nRegeln Sie das, bevor Sie neue Sektoren laden.",

	//Because you only have one squad in the sector, and the "move all" option is checked, the "go to sector" option is locked to on. 
	//The helptext explains why it is locked.
	u"Wenn die restlichen Söldner den Sektor verlassen,\nwird sofort der nächste Sektor geladen.",
	u"Wenn die restlichen Söldner den Sektor verlassen,\nkommen Sie sofort zum Kartenbildschirm\nweil die Reise Zeit braucht.",

	//If an EPC is the selected merc, it won't allow the merc to leave alone as the merc is being escorted. The "single" button is disabled.
	u"%s kann den Sektor nicht ohne Eskorte verlassen.",

	//If only one conscious merc is left and is selected, and there are EPCs in the squad, the merc will be prohibited from leaving alone.
	//There are several strings depending on the gender of the merc and how many EPCs are in the squad.
	//DO NOT USE THE NEWLINE HERE AS IT IS USED FOR BOTH HELPTEXT AND SCREEN MESSAGES!
	u"%s kann den Sektor nicht verlassen, weil er %s eskortiert.", //male singular
	u"%s kann den Sektor nicht verlassen, weil sie %s eskortiert.", //female singular
	u"%s kann den Sektor nicht verlassen, weil er mehrere Personen eskortiert.", //male plural
	u"%s kann den Sektor nicht verlassen, weil sie mehrere Personen eskortiert.", //female plural

	//If one or more of your mercs in the selected squad aren't in range of the traversal area, then the "move all" option is disabled,
	//and this helptext explains why.
	u"Alle Söldner müssen in der Nähe sein,\ndamit der Trupp weiterreisen kann.",

	u"", //UNUSED

	//Standard helptext for single movement. Explains what will happen (splitting the squad)
	u"Bei aktiviertem Kästchen reist %s alleine und\nbildet automatisch wieder einen Trupp.",

	//Standard helptext for all movement. Explains what will happen (moving the squad)
	u"Bei aktiviertem Kästchen reist der ausgewählte Trupp\nweiter und verlässt den Sektor.",

	//This strings is used BEFORE the "exiting sector" interface is created. If you have an EPC selected and you attempt to tactically
	//traverse the EPC while the escorting mercs aren't near enough (or dead, dying, or unconscious), this message will appear and the
	//"exiting sector" interface will not appear. This is just like the situation where
	//This string is special, as it is not used as helptext. Do not use the special newline character (\n) for this string.
	u"%s wird von Söldnern eskortiert und kann den Sektor nicht alleine verlassen. Die anderen Söldner müssen in der Nähe sein.",
};

STR16 pRepairStrings[] =
{
	u"Gegenstände", 		// tell merc to repair items in inventory
	u"Raketenstützpunkt", 		// tell merc to repair SAM site - SAM is an acronym for Surface to Air Missile
	u"Abbruch", 			// cancel this menu
	u"Roboter", 			// repair the robot
};

// NOTE: combine prestatbuildstring with statgain to get a line like the example below.
// "John has gained 3 points of marksmanship skill." 
STR16 sPreStatBuildString[] =
{
	u"verliert", 		// the merc has lost a statistic
	u"gewinnt", 		// the merc has gained a statistic
	u"Punkt",	// singular
	u"Punkte",	// plural
	u"Level",	// singular
	u"Level",	// plural
};

STR16 sStatGainStrings[] =
{
	u"Gesundheit.",
	u"Beweglichkeit",
	u"Geschicklichkeit",
	u"Weisheit.",
	u"an Medizinkenntnis.",
	u"an Sprengstoffkenntnis.",
	u"an Technikfähigkeit.",
	u"an Treffsicherheit.",
	u"Erfahrungsstufe(n).",
	u"an Kraft.",
	u"an Führungsqualität.",
};

STR16 pHelicopterEtaStrings[] =
{
	u"Gesamt: ", 			// total distance for helicopter to travel
	u" Sicher: ", 			// Number of safe sectors
	u" Unsicher:", 			// Number of unsafe sectors
	u"Gesamtkosten: ",		// total cost of trip by helicopter
	u"Ank.: ", 			// ETA is an acronym for "estimated time of arrival" 
	
	// warning that the sector the helicopter is going to use for refueling is under enemy control
	u"Helikopter hat fast keinen Sprit mehr und muss im feindlichen Gebiet landen.",	
	u"Passagiere: ",
	u"Skyrider oder Absprungsort auswählen?",
	u"Skyrider",
	u"Absprung",	//make sure length doesn't exceed 8 characters (used to be "Absprungsort")
	u"Helicopter is seriously damaged and must land in hostile territory!",	// warning that the sector the helicopter is going to use for refueling is under enemy control ->	// TODO.Translate
	u"Helicopter will now return straight to base, do you want to drop down passengers before?",			// TODO.Translate
	u"Remaining Fuel:",			// TODO.Translate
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
	u"Ebene:", 			// what level below the ground is the player viewing in mapscreen
};

STR16 gsLoyalString[] =
{
	u"Loyalität ", 			// the loyalty rating of a town ie : Loyal 53%
};

// error message for when player is trying to give a merc a travel order while he's underground.
STR16 gsUndergroundString[] =
{
	u"Ich kann unter der Erde keinen Marschbefehl empfangen.", 
};

STR16 gsTimeStrings[] =
{
	u"h",				// hours abbreviation
	u"m",				// minutes abbreviation
	u"s",				// seconds abbreviation
	u"T",				// days abbreviation
};

// text for the various facilities in the sector
STR16 sFacilitiesStrings[] =
{
	u"Keine",
	u"Krankenhaus",
	u"Fabrik",		// Factory
	u"Gefängnis",
	u"Militär",
	u"Flughafen",
	u"Schießanlage",	// a field for soldiers to practise their shooting skills
};

// text for inventory pop up button
STR16 pMapPopUpInventoryText[] =
{
	u"Inventar",
	u"Exit",
};

// town strings
STR16 pwTownInfoStrings[] =
{
	u"Größe",					// 0 // size of the town in sectors
	u"", 						// blank line, required
	u"unter Kontrolle", 				// how much of town is controlled
	u"Keine", 					// none of this town
	u"Mine", 					// mine associated with this town
	u"Loyalität",					// 5 // the loyalty level of this town
	u"Trainiert", 					// the forces in the town trained by the player
	u"",
	u"Wichtigste Gebäude", 				// main facilities in this town
	u"Level", 					// the training level of civilians in this town
	u"Zivilistentraining",				// 10 // state of civilian training in town
	u"Miliz", 					// the state of the trained civilians in the town
	u"Mobile M. Training",				// HEADROCK HAM 3.6: The stat of Mobile militia training in town
	u"Prisoners",				// Flugente: display number of prisoners	// TODO.Translate
};

// Mine strings
STR16 pwMineStrings[] =
{
	u"Mine",						// 0
	u"Silber",
	u"Gold",
	u"Tagesproduktion",
	u"Maximale Produktion",
	u"Aufgegeben",				// 5
	u"Geschlossen",
	u"Fast erschöpft",
	u"Produziert",
	u"Status",
	u"Produktionsrate",
	u"Rohstoff",				// 10	L"Erzart",
	u"Kontrolle über Stadt",
	u"Loyalität der Stadt",
};

// blank sector strings
STR16 pwMiscSectorStrings[] =
{
	u"Feindliche Verbände",
	u"Sektor",
	u"# der Gegenstände",
	u"Unbekannt",
	u"Kontrolliert",
	u"Ja",
	u"Nein",
};

// error strings for inventory
STR16 pMapInventoryErrorString[] =
{
	u"%s ist nicht nah genug.",	//Merc is in sector with item but not close enough
	u"Diesen Söldner können Sie nicht auswählen.", 
	u"%s ist nicht im Sektor.",
	u"Während einer Schlacht müssen Sie Gegenstände manuell nehmen.",
	u"Während einer Schlacht müssen Sie Gegenstände manuell fallenlassen.",
	u"%s ist nicht im Sektor und kann Gegenstand nicht fallen lassen.",
	u"Während des Kampfes können Sie die Munitionskiste nicht zum Nachladen verwenden.",
};

STR16 pMapInventoryStrings[] =
{
	u"Ort", 				// sector these items are in
	u"Zahl der Gegenstände", 		// total number of items in sector
};

// help text for the user
STR16 pMapScreenFastHelpTextList[] =
{
	u"Um die Aufgabe eines Söldners zu ändern und ihn einem anderen Trupp, einem Reparatur- oder Ärzteteam zuzuweisen, klicken Sie in die 'Aufträge'-Spalte.",
	u"Um einen Söldner an einen anderen Bestimmungsort zu versetzen, klicken Sie in die 'Aufträge'-Spalte.",
	u"Wenn ein Söldner seinen Marschbefehl erhalten hat, kann er sich mit dem Zeitraffer schneller bewegen.",
	u"Die linke Maustaste wählt den Sektor aus. Zweiter Klick auf die linke Maustaste erteilt Marschbefehl an Söldner. Mit der rechten Maustaste erhalten Sie Kurzinfos über den Sektor.",
	u"Hilfe aufrufen mit Taste 'h'.",
	u"Test-Text",
	u"Test-Text",
	u"Test-Text",
	u"Test-Text",
	u"In diesem Bildschirm können Sie nicht viel machen, bevor Sie in Arulco ankommen. Wenn Sie Ihr Team zusammengestellt haben, klicken Sie auf den Zeitraffer-Button unten rechts. Dadurch vergeht die Zeit schneller, bis Ihr Team in Arulco ankommt.",
};

// movement menu text
STR16 pMovementMenuStrings[] =
{
	u"Söldner in Sektor bewegen", 	// title for movement box 
	u"Route planen", 		// done with movement menu, start plotting movement
	u"Abbruch",			// cancel this menu
	u"Andere",			// title for group of mercs not on squads nor in vehicles
};

STR16 pUpdateMercStrings[] =
{
	u"Ups:", 			// an error has occured
	u"Vertrag ist abgelaufen:", 	// this pop up came up due to a merc contract ending
	u"Auftrag wurde ausgeführt:",	// this pop up....due to more than one merc finishing assignments
	u"Diese Söldner arbeiten wieder:", // this pop up ....due to more than one merc waking up and returing to work
	u"Diese Söldner schlafen:",	// this pop up ....due to more than one merc being tired and going to sleep
	u"Vertrag bald abgelaufen:", 	//this pop up came up due to a merc contract ending
};

// map screen map border buttons help text
STR16 pMapScreenBorderButtonHelpText[] =
{
	u"Städte zeigen (|W)",
	u"|Minen zeigen",
	u"|Teams & Feinde zeigen",
	u"Luftr|aum zeigen",
	u"Gegenstände zeigen (|I)",
	u"Mili|z & Feinde zeigen",
	u"Zeige Mobile Miliz Begrenzungen (|R)", // HEADROCK HAM 4: Mobile Restrictions Button
	u"Show Disease Data", // TODO.Translate
};

STR16 pMapScreenInvenButtonHelpText[] =
{
	u"Nächste (|.)",		// next page
	u"Vorherige (|,)",		// previous page
	u"Sektor Inventar schließen (|E|s|c)",	// exit sector inventory
	
	u"Inventar zoomen", // HEAROCK HAM 5: Inventory Zoom Button
	u"Gegenstände stapeln und verbinden", // HEADROCK HAM 5: Stack and Merge
	u"|L|i|n|k|e|r |K|l|i|c|k: Munition in Kisten sortieren\n|R|e|c|h|t|e|r |K|l|i|c|k: Munition in Boxen sortieren", // HEADROCK HAM 5: Sort ammo
	// 6 - 10
	u"Alle Gegenstandsanbauten entfernen", // HEADROCK HAM 5: Separate Attachments
	u"Munition aus allen Waffen entfernen", //HEADROCK HAM 5: Eject Ammo
	u"|L|i|n|k|e|r |K|l|i|c|k: Alle Gegenstände anzeigen\n|R|e|c|h|t|e|r |K|l|i|c|k: Alle Gegenstände ausblenden", // HEADROCK HAM 5: Filter Button
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von Waffen\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur Waffen anzeigen", // HEADROCK HAM 5: Filter Button
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von Munition\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur Munition anzeigen", // HEADROCK HAM 5: Filter Button
	// 11 - 15
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von Sprengstoffe\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur Sprengstoffe anzeigen", // HEADROCK HAM 5: Filter Button
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von Nahkampfwaffen\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur Nahkampfwaffen anzeigen", // HEADROCK HAM 5: Filter Button
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von Körperpanzerungen\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur Körperpanzerungen anzeigen", // HEADROCK HAM 5: Filter Button
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von LBEs\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur LBEs anzeigen", // HEADROCK HAM 5: Filter Button
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von Ausrüstung\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur Ausrüstung anzeigen", // HEADROCK HAM 5: Filter Button
	// 16 - 20
	u"|L|i|n|k|e|r |K|l|i|c|k: Ein-/Ausblenden von anderen Gegenständen\n|R|e|c|h|t|e|r |K|l|i|c|k: Nur andere Gegenstände anzeigen", // HEADROCK HAM 5: Filter Button
	u"Ein-/Ausblenden von zu bewegenden Gegenständen", // Flugente: move item display
};

STR16 pMapScreenBottomFastHelp[] =
{
	u"|Laptop",
	u"Taktik (|E|s|c)",
	u"|Optionen",
	u"Zeitraffer (|+)", 	// time compress more
	u"Zeitraffer (|-)", 	// time compress less
	u"Vorige Nachricht (|U|p)\nSeite zurück (|P|g|U|p)",		// previous message in scrollable list
	u"Nächste Nachricht (|D|o|w|n)\nNächste Seite (|P|g|D|n)", 	// next message in the scrollable list
	u"Zeit Start/Stop (|S|p|a|c|e)",	// start/stop time compression
};

STR16 pMapScreenBottomText[] =
{
	u"Kontostand", 	// current balance in player bank account
};

STR16 pMercDeadString[] =
{
	u"%s ist tot.",
};

STR16 pDayStrings[] =
{
	u"Tag",
};

// the list of email sender names
CHAR16 pSenderNameList[500][128] =
{
	u"",
};
/*
{
	L"Enrico",
	L"Psych Pro Inc.",
	L"Online-Hilfe",
	L"Psych Pro Inc.",
	L"Speck",
	L"R.I.S.",
	L"Barry",
	L"Blood",
	L"Lynx",
	L"Grizzly",
	L"Vicki",
	L"Trevor",
	L"Grunty",
	L"Ivan",
	L"Steroid",
	L"Igor",
	L"Shadow",
	L"Red",
	L"Reaper",
	L"Fidel",
	L"Fox",
	L"Sidney",
	L"Gus",
	L"Buns",
	L"Ice",
	L"Spider",
	L"Cliff",
	L"Bull",
	L"Hitman",
	L"Buzz",
	L"Raider",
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
	L"H, A & S Versicherung",	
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
	u"Nächste",
};

// new mail notify string 
STR16 pNewMailStrings[] =
{
	u"Sie haben neue Mails...",
};

// confirm player's intent to delete messages
STR16 pDeleteMailStrings[] =
{
	u"Mail löschen?",
	u"UNGELESENE Mail löschen?",
};

// the sort header strings
STR16 pEmailHeaders[] =
{
	u"Absender:",
	u"Betreff:",
	u"Datum:",
};

// email titlebar text
STR16 pEmailTitleText[] =
{
	u"Mailbox",		
};

// the financial screen strings
STR16 pFinanceTitle[] =
{
	u"Buchhalter Plus",		//the name we made up for the financial program in the game
};

STR16 pFinanceSummary[] =
{
	u"Haben:", 				//the credits column (to ADD money to your account)
	u"Soll:", 				//the debits column (to SUBTRACT money from your account)
	u"Einkünfte vom Vortag:",
	u"Sonstige Einzahlungen vom Vortag:",
	u"Haben vom Vortag:",
	u"Kontostand Ende des Tages:",
	u"Tagessatz:",
	u"Sonstige Einzahlungen von heute:",
	u"Haben von heute:",
	u"Kontostand:",
	u"Voraussichtliche Einkünfte:",
	u"Prognostizierter Kontostand:", 		// projected balance for player for tommorow
};

// headers to each list in financial screen
STR16 pFinanceHeaders[] =
{
	u"Tag", 					// the day column
	u"Haben", 				//the credits column (to ADD money to your account)
	u"Soll", 					//the debits column (to SUBTRACT money from your account)
	u"Kontobewegungen", 			// transaction type - see TransactionText below
	u"Kontostand", 				// balance at this point in time
	u"Seite", 				// page number
	u"Tag(e)", 				// the day(s) of transactions this page displays 
};

STR16 pTransactionText[] =
{
	u"Aufgelaufene Zinsen",			// interest the player has accumulated so far
	u"Anonyme Einzahlung",
	u"Bearbeitungsgebühr", 
	u"Angeheuert", 				// Merc was hired
	u"Kauf bei Bobby Rays",	 		// Bobby Ray is the name of an arms dealer
	u"Ausgeglichene Konten bei M.E.R.C.",
	u"Krankenversicherung für %s", 		// medical deposit for merc 
	u"B.S.E.-Profilanalyse", 		// IMP is the acronym for International Mercenary Profiling
	u"Versicherung für %s abgeschlossen", 
	u"Versicherung für %s verringert",
	u"Versicherung für %s verlängert", 	// johnny contract extended
	u"Versicherung für %s gekündigt", 
	u"Versicherungsanspruch für %s", 	// insurance claim for merc
	u"1 Tag", 				// merc's contract extended for a day
	u"1 Woche", 				// merc's contract extended for a week
	u"2 Wochen", 				// ... for 2 weeks
	u"Minenertrag", 
	u"", 
	u"Blumen kaufen",
	u"Volle Rückzahlung für %s",
	u"Teilw. Rückzahlung für %s",
	u"Keine Rückzahlung für %s",
	u"Zahlung an %s",			// %s is the name of the npc being paid
	u"Überweisen an %s", 			// transfer funds to a merc
	u"Überweisen von %s", 			// transfer funds from a merc
	u"Miliz in %s ausbilden",		// initial cost to equip a town's militia
	u"Gegenstände von %s gekauft.",	//is used for the Shop keeper interface. The dealers name will be appended to the end of the string.
	u"%s hat Geld angelegt.",
	u"Gegenstände an Einheimische verkauft",
	u"Betriebskosten",			// HEADROCK HAM 3.6
	u"Unterhaltskosten für Miliz",		// HEADROCK HAM 3.6
	u"Lösegeld erpresst",	// Flugente: prisoner system
	u"WHO data subscription",	// Flugente: disease TODO.Translate
	u"Payment to Kerberus",	// Flugente: PMC
};

STR16 pTransactionAlternateText[] =
{
	u"Versicherung für", 				// insurance for a merc
	u"%ss Vertrag verl. um 1 Tag", 				// entend mercs contract by a day
	u"%ss Vertrag verl. um 1 Woche",
	u"%ss Vertrag verl. um 2 Wochen",
};

// helicopter pilot payment 
STR16 pSkyriderText[] =
{
	u"Skyrider wurden $%d gezahlt", 	// skyrider was paid an amount of money
	u"Skyrider bekommt noch $%d", 		// skyrider is still owed an amount of money
	u"Skyrider hat aufgetankt",		// skyrider has finished refueling
	u"",//unused
	u"",//unused
	u"Skyrider ist bereit für weiteren Flug.",	// Skyrider was grounded but has been freed
	u"Skyrider hat keine Passagiere. Wenn Sie Söldner in den Sektor transportieren wollen, weisen Sie sie einem Fahrzeug/Helikopter zu.",
};

// strings for different levels of merc morale
STR16 pMoralStrings[] =
{
	u"Super", 
	u"Gut",
	u"Stabil",
	u"Schlecht",
	u"Panik",
	u"Mies",
};

// Mercs equipment has now arrived and is now available in Omerta or Drassen.
STR16 pLeftEquipmentString[] =
{ 
	u"%ss Ausrüstung ist in Omerta angekommen (A9).", 
	u"%ss Ausrüstung ist in Drassen angekommen (B13).",
};

// Status that appears on the Map Screen
STR16 pMapScreenStatusStrings[] =
{
	u"Gesundheit",
	u"Energie",
	u"Moral",
	u"Zustand",	// the condition of the current vehicle (its "health")
	u"Tank",	// the fuel level of the current vehicle (its "energy")
	u"Gift",
	u"Wasser",		// drink level
	u"Essen",		// food level
};

STR16 pMapScreenPrevNextCharButtonHelpText[] =
{ 
	u"Voriger Söldner (|L|e|f|t)", 		// previous merc in the list
	u"Nächster Söldner (|R|i|g|h|t)", 	// next merc in the list
};

STR16 pEtaString[] =
{
	u"Ank.:", 				// eta is an acronym for Estimated Time of Arrival
};

STR16 pTrashItemText[] =
{
	u"Sie werden das Ding nie wiedersehen. Trotzdem wegwerfen?", 	// do you want to continue and lose the item forever
	u"Dieser Gegenstand sieht SEHR wichtig aus. Sind Sie GANZ SICHER, dass Sie ihn wegwerfen wollen?", // does the user REALLY want to trash this item
};

STR16 pMapErrorString[] =
{
	u"Trupp kann nicht reisen, wenn einer schläft.",

//1-5
	u"Wir müssen erst an die Oberfläche.",
	u"Marschbefehl? Wir sind in einem feindlichen Sektor!",
	u"Wenn Söldner reisen sollen, müssen sie einem Trupp oder Fahrzeug zugewiesen werden.",
	u"Sie haben noch keine Teammitglieder.", 		// you have no members, can't do anything 
	u"Söldner kann Befehl nicht ausführen.",		// merc can't comply with your order
//6-10
	u"braucht eine Eskorte. Platzieren Sie ihn in einem Trupp mit Eskorte.", // merc can't move unescorted .. for a male
	u"braucht eine Eskorte. Platzieren Sie sie in einem Trupp mit Eskorte.", // for a female
	u"Söldner ist noch nicht in %s!",
	u"Erst mal Vertrag aushandeln!",
	u"Marschbefehl ist nicht möglich. Luftangriffe finden statt.",
//11-15
	u"Marschbefehl? Hier tobt ein Kampf!",
	u"Sie sind von Bloodcats umstellt in Sektor %s!",
	u"Sie haben gerade eine Bloodcat-Höhle betreten in Sektor %s!", 
	u"", 
	u"Raketenstützpunkt in %s wurde erobert.",
//16-20
	u"Mine in %s wurde erobert. Ihre Tageseinnahmen wurden reduziert auf %s.",
	u"Feind hat Sektor %s ohne Gegenwehr erobert.",
	u"Mindestens ein Söldner konnte nicht eingeteilt werden.",
	u"%s konnte sich nicht anschließen, weil %s voll ist", 
	u"%s konnte sich %s nicht anschließen, weil er zu weit weg ist.", 
//21-25
	u"Die Mine in %s ist von Deidrannas Truppen erobert worden!",
	u"Deidrannas Truppen sind gerade in den Raketenstützpunkt in %s eingedrungen",
	u"Deidrannas Truppen sind gerade in %s eingedrungen",
	u"Deidrannas Truppen wurden gerade in %s gesichtet.",
	u"Deidrannas Truppen haben gerade %s erobert.",
//26-30
	u"Mindestens ein Söldner kann nicht schlafen.",
	u"Mindestens ein Söldner ist noch nicht wach.",
	u"Die Miliz kommt erst, wenn das Training beendet ist.",
	u"%s kann im Moment keine Marschbefehle erhalten.",
	u"Milizen außerhalb der Stadtgrenzen können nicht in andere Sektoren reisen.",
//31-35
	u"Sie können keine Milizen in %s haben.",
	u"Leere Fahrzeuge fahren nicht!",
	u"%s ist nicht transportfähig!",
	u"Sie müssen erst das Museum verlassen!",
	u"%s ist tot!",
//36-40
	u"%s kann nicht zu %s wechseln, weil der sich bewegt", 
	u"%s kann so nicht einsteigen",
	u"%s kann sich %s nicht anschließen", 
	u"Sie können den Zeitraffer erst mit neuen Söldnern benutzen!",
	u"Dieses Fahrzeug kann nur auf Straßen fahren!",
//41-45
	u"Reisenden Söldnern können Sie keine Aufträge erteilen.",
	u"Kein Benzin mehr!",
	u"%s ist zu müde.",
	u"Keiner kann das Fahrzeug steuern.",
	u"Ein oder mehrere Söldner dieses Trupps können sich jetzt nicht bewegen.",
//46-50
	u"Ein oder mehrere Söldner des ANDEREN Trupps können sich gerade nicht bewegen.",
	u"Fahrzeug zu stark beschädigt!",
	u"Nur zwei Söldner pro Sektor können Milizen trainieren.",
	u"Roboter muss von jemandem bedient werden. Beide im selben Trupp platzieren.",

};

// help text used during strategic route plotting
STR16 pMapPlotStrings[] =
{
	u"Klicken Sie noch einmal auf das Ziel, um die Route zu bestätigen. Klicken Sie auf andere Sektoren, um die Route zu ändern.",
	u"Route bestätigt.",
	u"Ziel unverändert.",
	u"Route geändert.",
	u"Route verkürzt.",
};

// help text used when moving the merc arrival sector
STR16 pBullseyeStrings[] =
{
	u"Klicken Sie auf den Sektor, in dem die Söldner stattdessen ankommen sollen.",
	u"OK. Söldner werden in %s abgesetzt.",
	u"Söldner können nicht dorthin fliegen. Luftraum nicht gesichert!",
	u"Abbruch. Ankunftssektor unverändert,",
	u"Luftraum über %s ist nicht mehr sicher! Ankunftssektor jetzt in %s.",
};

// help text for mouse regions
STR16 pMiscMapScreenMouseRegionHelpText[] =
{
	u"Ins Inventar gehen (|E|n|t|e|r)",
	u"Gegenstand wegwerfen",
	u"Inventar verlassen (|E|n|t|e|r)",
};

// male version of where equipment is left
STR16 pMercHeLeaveString[] = 
{
	u"Soll %s seine Ausrüstung hier lassen (%s) oder in (%s), wenn er verlässt?",
	u"%s geht bald und lässt seine Ausrüstung in %s.",
};

// female version
STR16 pMercSheLeaveString[] =
{
	u"Soll %s ihre Ausrüstung hier lassen (%s) oder in (%s), bevor sie verlässt?",
	u"%s geht bald und lässt ihre Ausrüstung in %s.",
};

STR16 pMercContractOverStrings[] =
{
	u"s Vertrag war abgelaufen, und er ist nach Hause gegangen.", 		// merc's contract is over and has departed
	u"s Vertrag war abgelaufen, und sie ist nach Hause gegangen.", 		// merc's contract is over and has departed
	u"s Vertrag wurde gekündigt, und er ist weggegangen.", 			// merc's contract has been terminated
	u"s Vertrag wurde gekündigt, und sie ist weggegangen.",			// merc's contract has been terminated
	u"Sie schulden M.E.R.C. zu viel, also ist %s gegangen.", 		// Your M.E.R.C. account is invalid so merc left
};

// Text used on IMP Web Pages
STR16 pImpPopUpStrings[] =
{
	u"Ungültiger Code",
	u"Sie wollen gerade den ganzen Evaluierungsprozess von vorn beginnen. Sind Sie sicher?",
	u"Bitte Ihren vollen Namen und Ihr Geschlecht eingeben",
	u"Die Überprüfung Ihrer finanziellen Mittel hat ergeben, dass Sie sich keine Evaluierung leisten können.",
	u"Option zur Zeit nicht gültig.",
	u"Um eine genaue Evaluierung durchzuführen, müssen Sie mindestens noch ein Teammitglied aufnehmen können.",
	u"Evaluierung bereits durchgeführt.",
	u"Fehler beim Laden des B.S.E.-Charakters.",
	u"Sie haben bereits die maximale Anzahl an B.S.E.-Charakteren.",
	u"Sie haben bereits drei B.S.E.-Charaktere mit dem gleichen Geschlecht.",
	u"Sie können sich den B.S.E.-Charakter nicht leisten.",	// 10
	u"Der neue B.S.E.-Charakter ist nun in ihrem Team.",
	u"You have already selected the maximum number of traits.",	// TODO.Translate
};

// button labels used on the IMP site
STR16 pImpButtonText[] =
{
	u"Wir über uns", 		// about the IMP site
	u"BEGINNEN", 			// begin profiling
	u"Persönlichkeiten", 		// personality section
	u"Eigenschaften", 		// personal stats/attributes section
	u"Aussehen", 			// changed from portrait
	u"Stimme %d", 			// the voice selection
	u"Fertig", 			// done profiling
	u"Von vorne anfangen",	 	// start over profiling
	u"Ja, die Antwort passt!", 
	u"Ja", 
	u"Nein",
	u"Fertig", 			// finished answering questions
	u"Zurück", 			// previous question..abbreviated form
	u"Weiter", 			// next question
	u"JA",		 		// yes, I am certain 
	u"NEIN, ICH MÖCHTE VON VORNE ANFANGEN.", // no, I want to start over the profiling process
	u"JA",
	u"NEIN",
	u"Zurück", 			// back one page
	u"Abbruch", 			// cancel selection
	u"Ja",
	u"Nein, ich möchte es mir nochmal ansehen.",
	u"Registrieren", 			// the IMP site registry..when name and gender is selected
	u"Analyse wird durchgeführt",	// analyzing your profile results
	u"OK",
	u"Charakter", // Change from "Voice"
	u"Keine",
};

STR16 pExtraIMPStrings[] =
{
	// These texts have been also slightly changed
	u"Nach Festlegung Ihres Charakters können Sie Ihre Fertigkeit(en) auswählen.",
	u"Um die Evaluierung erfolgreich abzuschließen, bestimmen Sie Ihre Eigenschaften.",
	u"Um Ihr Profil zu erstellen, wählen Sie ein Portrait und eine Stimme aus und definieren Ihre äußere Erscheinung.",
	u"Jetzt, da Sie Ihr Aussehen bestimmt haben, fahren wir mit der Charakter-Analyse fort.",
};

STR16 pFilesTitle[] =
{
	u"Akten einsehen",
};

STR16 pFilesSenderList[] =
{
	u"Aufklärungsbericht", 		// the recon report sent to the player. Recon is an abbreviation for reconissance
	u"Abschnitt #1", 		// first intercept file .. Intercept is the title of the organization sending the file...similar in function to INTERPOL/CIA/KGB..refer to fist record in files.txt for the translated title
	u"Abschnitt #2",		// second intercept file
	u"Abschnitt #3",		// third intercept file
	u"Abschnitt #4",		// fourth intercept file
	u"Abschnitt #5",		// fifth intercept file
	u"Abschnitt #6",		// sixth intercept file
};

// Text having to do with the History Log
STR16 pHistoryTitle[] =
{
	u"Logbuch",
};

STR16 pHistoryHeaders[] =
{
	u"Tag",	 			// the day the history event occurred
	u"Seite", 			// the current page in the history report we are in
	u"Tag", 			// the days the history report occurs over
	u"Ort",	 			// location (in sector) the event occurred
	u"Ereignis", 			// the event label
};

// Externalized to "TableData\History.xml"
/*
// various history events
// THESE STRINGS ARE "HISTORY LOG" STRINGS AND THEIR LENGTH IS VERY LIMITED.
// PLEASE BE MINDFUL OF THE LENGTH OF THESE STRINGS. ONE WAY TO "TEST" THIS
// IS TO TURN "CHEAT MODE" ON AND USE CONTROL-R IN THE TACTICAL SCREEN, THEN
// GO INTO THE LAPTOP/HISTORY LOG AND CHECK OUT THE STRINGS. CONTROL-R INSERTS
// MANY (NOT ALL) OF THE STRINGS IN THE FOLLOWING LIST INTO THE GAME.
STR16 pHistoryStrings[] =
{
	L"",																						// leave this line blank
	//1-5
	L"%s von A.I.M. angeheuert.",				// merc was hired from the aim site
	L"%s von M.E.R.C. angeheuert.", 			// merc was hired from the aim site
	L"%s ist tot.", 					// merc was killed
	L"Rechnung an M.E.R.C. bezahlt",			// paid outstanding bills at MERC
	L"Enrico Chivaldoris Auftrag akzeptiert",	
	//6-10
	L"B.S.E.-Profil erstellt",
	L"Versicherung abgeschlossen für %s.", 			// insurance contract purchased
	L"Versicherung gekündigt für %s.", 			// insurance contract canceled
	L"Versicherung ausgezahlt für %s.", 			// insurance claim payout for merc
	L"%ss Vertrag um 1 Tag verlängert.",			// Extented "mercs name"'s for a day
	//11-15
	L"%ss Vertrag um 1 Woche verlängert.", 			// Extented "mercs name"'s for a week
	L"%ss Vertrag um 2 Wochen verlängert.", 		// Extented "mercs name"'s 2 weeks
	L"%s entlassen.", 					// "merc's name" was dismissed.
	L"%s geht.", 						// "merc's name" quit.
	L"Quest begonnen.", 					// a particular quest started
	//16-20
	L"Quest gelöst.",
	L"Mit Vorarbeiter in %s geredet",			// talked to head miner of town
	L"%s befreit",
	L"Cheat benutzt",
	L"Essen ist morgen in Omerta",
	//21-25
	L"%s heiratet Daryl Hick",
	L"%ss Vertrag abgelaufen.",
	L"%s rekrutiert.",
	L"Enrico sieht kaum Fortschritte",
	L"Schlacht gewonnen",
	//26-30
	L"Mine in %s produziert weniger",
	L"Mine in %s leer",
	L"Mine in %s geschlossen",
	L"Mine in %s wieder offen",
	L"Etwas über Gefängnis in Tixa erfahren.",
	//31-35
	L"Von Waffenfabrik in Orta gehört.",
	L"Forscher in Orta gab uns viele Raketengewehre.", 
	L"Deidranna verfüttert Leichen.",
	L"Frank erzählte von Kämpfen in San Mona.",
	L"Patient denkt, er hat in den Minen etwas gesehen.",
	//36-40
	L"Devin getroffen - verkauft Sprengstoff",
	L"Berühmten Ex-AIM-Mann Mike getroffen!",
	L"Tony getroffen - verkauft Waffen.",
	L"Sergeant Krott gab mir Raketengewehr.",
	L"Kyle die Urkunde für Angels Laden gegeben.",
	//41-45
	L"Madlab will Roboter bauen.",
	L"Gabby kann Tinktur gegen Käfer machen.",
	L"Keith nicht mehr im Geschäft.",
	L"Howard lieferte Gift an Deidranna.",
	L"Keith getroffen - verkauft alles in Cambria.",
	//46-50
	L"Howard getroffen - Apotheker in Balime",
	L"Perko getroffen - hat kleinen Reparaturladen.",
	L"Sam aus Balime getroffen - hat Computerladen.",
	L"Franz hat Elektronik und andere Sachen.",
	L"Arnold repariert Sachen in Grumm.",
	//51-55
	L"Fredo repariert Elektronik in Grumm.",
	L"Spende von Reichem aus Balime bekommen.",
	L"Schrotthändler Jake getroffen.",
	L"Ein Depp hat uns eine Codekarte gegeben.",
	L"Walter bestochen, damit er Keller öffnet.",
	//56-60
	L"Wenn Dave Sprit hat, bekommen wir's gratis.",
	L"Pablo bestochen.",
	L"Kingpin hat Geld in San Mona-Mine.",
	L"%s gewinnt Extremkampf",
	L"%s verliert Extremkampf",
	//61-65
	L"%s beim Extremkampf disqualifiziert",
	L"Viel Geld in verlassener Mine gefunden.",
	L"Von Kingpin geschickten Mörder getroffen", 
	L"Kontrolle über Sektor verloren",				
	L"Sektor verteidigt",		
	//66-70
	L"Schlacht verloren",						//ENEMY_ENCOUNTER_CODE
	L"Tödlicher Hinterhalt",					//ENEMY_AMBUSH_CODE
	L"Hinterhalt ausgehoben",
	L"Angriff fehlgeschlagen",					//ENTERING_ENEMY_SECTOR_CODE
	L"Angriff erfolgreich",
	//71-75
	L"Monster angegriffen",						//CREATURE_ATTACK_CODE
	L"Von Bloodcats getötet",					//BLOODCAT_AMBUSH_CODE
	L"Bloodcats getötet",
	L"%s wurde getötet",	
	L"Carmen den Kopf eines Terroristen gegeben",
	//76-80
	L"Slay ist gegangen",						//Slay is a merc and has left the team
	L"%s getötet",							//History log for when a merc kills an NPC or PC
	L"Met Waldo - aircraft mechanic.",
	L"Helicopter repairs started. Estimated time: %d hour(s).",
};
*/

STR16 pHistoryLocations[] =
{
	u"n.a.",							// N/A is an acronym for Not Applicable
};

// icon text strings that appear on the laptop
STR16 pLaptopIcons[] =
{
	u"E-mail",
	u"Web",
	u"Finanzen",
	u"Personal",
	u"Logbuch",	
	u"Dateien",
	u"Schließen",
	u"sir-FER 4.0",		// our play on the company name (Sirtech) and web surFER
};

// bookmarks for different websites
// IMPORTANT make sure you move down the Cancel string as bookmarks are being added
STR16 pBookMarkStrings[] =
{
	u"A.I.M.",
	u"Bobby Rays",
	u"B.S.E.",
	u"M.E.R.C.",
	u"Bestatter",
	u"Florist",
	u"Versicherung",
	u"Abbruch",
	u"Enzyklopädie",
	u"Besprechung",
	u"Geschichte",
	u"MeLoDY",
	u"WHO",
	u"Kerberus",
};

STR16 pBookmarkTitle[] =
{
	 u"Lesezeichen",
	 u"Rechts klicken, um in Zukunft in dieses Menü zu gelangen.",
};

// When loading or download a web page
STR16 pDownloadString[] = {
	u"Download läuft",
	u"Neuladen läuft",
};

//This is the text used on the bank machines, here called ATMs for Automatic Teller Machine
STR16 gsAtmSideButtonText[] = 
{
	u"OK",
	u"Nehmen", 		// take money from merc
	u"Geben", 		// give money to merc
	u"Rückgängig", 		// cancel transaction
	u"Löschen", 		// clear amount being displayed on the screen
};

STR16 gsAtmStartButtonText[] = 
{
	u"Überw $", 		// transfer money to merc -- short form
	u"Statistik", 		// view stats of the merc
	u"Inventar", 		// view the inventory of the merc
	u"Anstellung",
};

STR16 sATMText[] = 
{
	u"Geld überw.?", 	// transfer funds to merc?
	u"Ok?", 		// are we certain?
	u"Betrag eingeben", 	// enter the amount you want to transfer to merc
	u"Art auswählen", 	// select the type of transfer to merc
	u"Nicht genug Geld", 	// not enough money to transfer to merc
	u"Betrag muss durch $10 teilbar sein", // transfer amount must be a multiple of $10
};

// Web error messages. Please use German equivilant for these messages. 
// DNS is the acronym for Domain Name Server
// URL is the acronym for Uniform Resource Locator
STR16 pErrorStrings[] = 
{
	u"Fehler",
	u"Server hat keinen DNS-Eintrag.",	
	u"URL-Adresse überprüfen und nochmal versuchen.",
	u"OK",
	u"Verbindung zum Host wird dauernd unterbrochen. Mit längeren Übertragungszeiten ist zu rechnen.",
};

STR16 pPersonnelString[] = 
{
	u"Söldner:", 		// mercs we have
};

STR16 pWebTitle[ ] = 
{
	u"sir-FER 4.0",		// our name for the version of the browser, play on company name
};

// The titles for the web program title bar, for each page loaded
STR16 pWebPagesTitles[] =
{
	u"A.I.M.",
	u"A.I.M. Mitglieder",
	u"A.I.M. Bilder",		// a mug shot is another name for a portrait
	u"A.I.M. Sortierfunktion",
	u"A.I.M.",
	u"A.I.M. Veteranen",
	u"A.I.M. Politik",
	u"A.I.M. Geschichte",
	u"A.I.M. Links",
	u"M.E.R.C.",
	u"M.E.R.C. Konten",
	u"M.E.R.C. Registrierung",
	u"M.E.R.C. Index",
	u"Bobby Rays",
	u"Bobby Rays - Waffen",
	u"Bobby Rays - Munition",
	u"Bobby Rays - Rüstungen",
	u"Bobby Rays - Sonstige",	//misc is an abbreviation for miscellaneous				
	u"Bobby Rays - Gebraucht",
	u"Bobby Rays - Versandauftrag",
	u"B.S.E.",
	u"B.S.E.",
	u"Fleuropa",
	u"Fleuropa - Gestecke",
	u"Fleuropa - Bestellformular",
	u"Fleuropa - Karten",
	u"Hammer, Amboss & Steigbügel Versicherungsmakler",
	u"Information",
	u"Vertrag",
	u"Bemerkungen",
	u"McGillicuttys Bestattungen",
	u"",
	u"URL nicht gefunden.",
	u"%s Presse Rat - Konflikt-Zusammenfassungen",
	u"%s Presse Rat - Kampfberichte",
	u"%s Presse Rat - Aktuellste Neuigkeiten",
	u"%s Presse Rat - Über uns",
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
	u"Bobby Rays - Letzte Lieferungen",
	u"Enzyklopädie",
	u"Enzyklopädie - Daten",
	u"Einsatzbesprechung",
	u"Einsatzbesprechung - Daten",
	u"Einsatzbesprechung",
	u"A.I.M. Veteranen",
};

STR16 pShowBookmarkString[] = 
{
	u"Sir-Help",
	u"Erneut auf Web klicken für Lesezeichen.",
};

STR16 pLaptopTitles[] = 
{
	u"E-Mail",
	u"Dateien",
	u"Söldner-Manager",
	u"Buchhalter Plus",
	u"Logbuch",
};

STR16 pPersonnelDepartedStateStrings[] =
{ //(careful not to exceed 18 characters total including spaces)
	//reasons why a merc has left.
	u"Getötet",
	u"Entlassen",
	u"Sonstiges",
	u"Heirat",
	u"Vertrag zu Ende",
	u"Aufgehört",			//LOOTF - Englisch "quit", welcher Kontext? = Slay Ruttwen?
};

// personnel strings appearing in the Personnel Manager on the laptop
STR16 pPersonelTeamStrings[] = 
{
	u"Aktuelles Team",
	u"Ausgeschieden",
	u"Tgl. Kosten:",
	u"Höchste Kosten:",
	u"Niedrigste Kosten:",
	u"Im Kampf getötet:",
	u"Entlassen:",
	u"Sonstiges:",
};

STR16 pPersonnelCurrentTeamStatsStrings[] = 
{
	u"Schlechteste",
	u"Durchsch.",	
	u"Beste",
};

STR16 pPersonnelTeamStatsStrings[] = 
{
	u"GSND",
	u"BEW",
	u"GES",
	u"KRF",
	u"FHR",
	u"WSH",
	u"ERF",
	u"TRF",
	u"TEC",
	u"SPR",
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
	u"Vertrag",
};

// text that appears on the update panel buttons
STR16 pUpdatePanelButtons[] = 
{
	u"Weiter",
	u"Stop",
};

// Text which appears when everyone on your team is incapacitated and incapable of battle
CHAR16 LargeTacticalStr[][ LARGE_STRING_LENGTH ] =
{
	u"Sie sind in diesem Sektor geschlagen worden!",
	u"Der Feind hat kein Erbarmen mit den Seelen Ihrer Teammitglieder und verschlingt jeden einzelnen.",	//LOOTF - Auch im Englischen Kannibalismus. Was zum Henker?
	u"Ihre bewusstlosen Teammitglieder wurden gefangen genommen!",
	u"Ihre Teammitglieder wurden vom Feind gefangen genommen.",
};

//Insurance Contract.c
//The text on the buttons at the bottom of the screen.
STR16 InsContractText[] = 
{ 
	u"Zurück",
	u"Vor",
	u"OK",
	u"Löschen",
};

//Insurance Info
// Text on the buttons on the bottom of the screen
STR16 InsInfoText[] = 
{ 
	u"Zurück", 
	u"Vor",
};

//For use at the M.E.R.C. web site. Text relating to the player's account with MERC
STR16 MercAccountText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Befugnis ert.",
	u"Startseite",
	u"Konto #:",
	u"Söldner",
	u"Tage",
	u"Tagessatz",		//5			//LOOTF - "Rate" geändert auf "Tagessatz", ändern wenn Probleme, alt. "Sold"
	u"Belasten",
	u"Gesamt:",
	u"Zahlung von %s wirklich genehmigen?",		//the %s is a string that contains the dollar amount ( ex. "$150" )
};

// Merc Account Page buttons
STR16 MercAccountPageText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Zurück",
	u"Weiter",
};

//For use at the M.E.R.C. web site. Text relating a MERC mercenary
STR16 MercInfo[] =
{
	u"Gesundheit",
	u"Beweglichkeit",
	u"Geschicklichkeit",
	u"Kraft",
	u"Führungsqualität",
	u"Weisheit",
	u"Erfahrungsstufe",
	u"Treffsicherheit",
	u"Technik",
	u"Sprengstoffe",
	u"Medizin",

	u"Zurück",
	u"Anheuern",
	u"Weiter",
	u"Zusatzinfo",
	u"Startseite",
	u"Angestellt",	
	u"Sold:",
	u"Pro Tag",
	u"Ausr.:",
	u"Gesamt:",
	u"Verstorben",	

	u"Sie haben bereits ein vollständiges Team.",
	u"Ausrüstung kaufen?",
	u"nicht da",
	u"Offene Beträge",
	u"Bio",
	u"Inv",								
};

// For use at the M.E.R.C. web site. Text relating to opening an account with MERC
STR16 MercNoAccountText[] =
{
	//Text on the buttons at the bottom of the screen
	u"Konto eröffnen",
	u"Rückgängig",
	u"Sie haben kein Konto. Möchten Sie eins eröffnen?",
};

// For use at the M.E.R.C. web site. MERC Homepage
STR16 MercHomePageText[] =
{
	//Description of various parts on the MERC page
	u"Speck T. Kline, Gründer und Besitzer",
	u"Hier klicken, um ein Konto zu eröffnen",
	u"Hier klicken, um das Konto einzusehen",
	u"Hier klicken, um Dateien einzusehen.",
	// The version number on the video conferencing system that pops up when Speck is talking
	u"Speck Com v3.2",
	u"Transfer fehlgeschlagen. Kein Geld vorhanden.",
};

// For use at MiGillicutty's Web Page.
STR16 sFuneralString[] =
{
	u"McGillicuttys Bestattungen: Wir trösten trauernde Familien seit 1983.",
	u"Der Bestattungsunternehmer und frühere A.I.M.-Söldner Murray \"Pops\" McGillicutty ist ein ebenso versierter wie erfahrener Bestatter.",
	u"Pops hat sein ganzes Leben mit Todes- und Trauerfällen verbracht. Deshalb weiß er aus erster Hand, wie schwierig das sein kann.",
	u"Das Bestattungsunternehmen McGillicutty bietet Ihnen einen umfassenden Service, angefangen bei der Schulter zum Ausweinen bis hin zur kosmetischen Aufbereitung entstellter Körperteile.",
	u"McGillicuttys Bestattungen - und Ihre Lieben ruhen in Frieden.",

	// Text for the various links available at the bottom of the page
	u"BLUMEN",
	u"SÄRGE UND URNEN",
	u"FEUERBEST.",	
	u"GRÄBER", 
	u"PIETÄT",	

	// The text that comes up when you click on any of the links ( except for send flowers ).
	u"Leider ist diese Site aufgrund eines Todesfalles in der Familie noch nicht fertiggestellt. Sobald das Testament eröffnet worden und die Verteilung des Erbes geklärt ist, wird diese Site fertiggestellt.",
	u"Unser Mitgefühl gilt trotzdem all jenen, die es diesmal versucht haben. Bis später.",
};

// Text for the florist Home page
STR16 sFloristText[] = 
{
	//Text on the button on the bottom of the page

	u"Galerie",

	//Address of United Florist

	u"\"Wir werfen überall per Fallschirm ab\"",
	u"1-555-SCHNUPPER-MAL",
	u"333 Duftmarke Dr, Aroma City, CA USA 90210",
	u"http://www.schnupper-mal.com",

	// detail of the florist page

	u"Wir arbeiten schnell und effizient",
	u"Lieferung am darauf folgenden Tag, in fast jedes Land der Welt. Ausnahmen sind möglich. ",
	u"Wir haben die garantiert niedrigsten Preise weltweit!",
	u"Wenn Sie anderswo einen niedrigeren Preis für irgend ein Arrangement sehen, bekommen Sie von uns ein Dutzend Rosen umsonst!",
	u"Fliegende Flora, Fauna & Blumen seit 1981.",
	u"Unsere hochdekorierten Ex-Bomber-Piloten werfen das Bouquet in einem Radius von zehn Meilen rund um den Bestimmungsort ab. Jederzeit!",
	u"Mit uns werden Ihre blumigsten Fantasien wahr",
	u"Bruce, unser weltberühmter Designer-Florist, verwendet nur die frischesten handverlesenen Blumen aus unserem eigenen Gewächshaus.",
	u"Und denken Sie daran: Was wir nicht haben, pflanzen wir für Sie - und zwar schnell!",
};

//Florist OrderForm
STR16 sOrderFormText[] = 
{

	//Text on the buttons

	u"Zurück",
	u"Senden",
	u"Löschen",
	u"Galerie",

	u"Name des Gestecks:",
	u"Preis:",			//5
	u"Bestellnr.:",
	u"Liefertermin",
	u"Morgen",
	u"Egal",
	u"Bestimmungsort",			//10
	u"Extraservice",
	u"Kaputtes Gesteck($10)",
	u"Schwarze Rosen($20)",
	u"Welkes Gesteck($10)",
	u"Früchtekuchen (falls vorrätig)($10)",		//15
	u"Persönliche Worte:",
	u"Aufgrund der Kartengröße darf Ihre Botschaft nicht länger sein als 75 Zeichen.",
	u"...oder wählen Sie eine unserer",

	u"STANDARD-KARTEN",	
	u"Rechnung für",//20

	//The text that goes beside the area where the user can enter their name

	u"Name:",
};

//Florist Gallery.c
STR16 sFloristGalleryText[] =
{
	//text on the buttons
	u"Zurück",	//abbreviation for previous
	u"Weiter",	//abbreviation for next
	u"Klicken Sie auf das Gesteck Ihrer Wahl",
	u"Bitte beachten Sie, dass wir für jedes kaputte oder verwelkte Gesteck einen Aufpreis von $10 berechnen.",
	u"Home",
};

STR16 sFloristCards[] = 
{
	u"Klicken Sie auf das Gesteck Ihrer Wahl",
	u"Zurück",
};

// Text for Bobby Ray's Mail Order Site
STR16 BobbyROrderFormText[] = 
{
	u"Bestellformular",			//Title of the page
	u"St.",					// The number of items ordered
	u"Gew. (%s)",				// The weight of the item
	u"Artikel",				// The name of the item
	u"Preis",				// the item's weight
	u"Summe",			//5	// The total price of all of items of the same type
	u"Zwischensumme",			// The sub total of all the item totals added
	u"Versandkosten (vgl. Bestimmungsort)",	// S&H is an acronym for Shipping and Handling 
	u"Endbetrag",				// The grand total of all item totals + the shipping and handling
	u"Bestimmungsort",			
	u"Liefergeschwindigkeit",	//10	// See below
	u"$ (pro %s)",				// The cost to ship the items
	u"Übernacht-Express",			// Gets deliverd the next day
	u"2 Arbeitstage",			// Gets delivered in 2 days
	u"Standard-Service",			// Gets delivered in 3 days
	u"Löschen",			//15	// Clears the order page
	u"Bestellen",				// Accept the order
	u"Zurück",				// text on the button that returns to the previous page
	u"Home",				// Text on the button that returns to the home page
	u"* Gebrauchter Gegenstand",		// Disclaimer stating that the item is used
	u"Sie haben nicht genug Geld.",	//20	// A popup message that to warn of not enough money
	u"<KEINER>",				// Gets displayed when there is no valid city selected
	u"Wollen Sie Ihre Bestellung wirklich nach %s schicken?",		// A popup that asks if the city selected is the correct one
	u"Packungsgewicht**",			// Displays the weight of the package
	u"** Mindestgewicht",			// Disclaimer states that there is a minimum weight for the package
	u"Lieferungen",	
};

STR16			BobbyRFilter[] =
{
	// Guns
	u"Pistolen",
	u"MPs",
	u"SMGs",
	u"Gewehre",
	u"SSGs",
	u"Sturmgew.",
	u"MGs",
	u"Schrotfl.",
	u"Schwere W.",

	// Ammo
	u"Pistole",
	u"M.-Pistole",
	u"SMG",
	u"Gewehr",
	u"SS-Gewehr",
	u"Sturmgew.",
	u"MG",
	u"Schrotfl.",

	// Used
	u"Feuerwfn.",
	u"Rüstungen",
	u"Trageausr.",
	u"Sonstiges",

	// Armour
	u"Helme",
	u"Westen",
	u"Hosen",
	u"Platten",

	// Misc
	u"Klingen",
	u"Wurfmesser",
	u"Schlagwaf.",
	u"Granaten",
	u"Bomben",
	u"Verbandsk.",
	u"Taschen",
	u"Kopfausr.",
	u"Trageausr.",
	u"Optik", // Madd: new BR filters
	u"Gri/Las",
	u"Mündung",
	u"Schaft",
	u"Mag/Abz.",
	u"Andere An.",
	u"Sonstiges",
};

// This text is used when on the various Bobby Ray Web site pages that sell items
STR16 BobbyRText[] = 
{
	u"Bestellen",				// Title
	u"Klicken Sie auf den gewünschten Gegenstand. Weiteres Klicken erhöht die Stückzahl. Rechte Maustaste verringert Stückzahl. Wenn Sie fertig sind, weiter mit dem Bestellformular.",			// instructions on how to order

	//Text on the buttons to go the various links

	u"Zurück",		// 
	u"Feuerwfn.", 			//3
	u"Munition",			//4
	u"Rüstung",			//5
	u"Sonstiges",			//6	//misc is an abbreviation for miscellaneous
	u"Gebraucht",			//7
	u"Vor",
	u"BESTELLEN",
	u"Startseite",			//10

	//The following 2 lines are used on the Ammunition page. 
	//They are used for help text to display how many items the player's merc has
	//that can use this type of ammo

	u"Ihr Team hat",				//11
	u"Waffe(n), die diese Munition verschießen",	//12

	//The following lines provide information on the items

	u"Gewicht:",			// Weight of all the items of the same type
	u"Kal:",			// the caliber of the gun
	u"Mag:",			// number of rounds of ammo the Magazine can hold
	u"Reichw.:",			// The range of the gun
	u"Schaden:",			// Damage of the weapon	
	u"Kadenz:",			// Weapon's Rate Of Fire, acroymn ROF
	u"AP:",				// Weapon's Action Points, acronym AP
	u"Bet.:",			// Weapon's Stun Damage
	u"Rüstung:",		// Armour's Protection
	u"Tarn.:",			// Armour's Camouflage
	u"Preis:",			// Cost of the item
	u"Vorrätig:",			// The number of items still in the store's inventory
	u"Bestellt:",			// The number of items on order
	u"Beschädigt",			// If the item is damaged
	u"Gew.:",			// the Weight of the item
	u"Summe:",			// The total cost of all items on order
	u"* %% funktionstüchtig",	// if the item is damaged, displays the percent function of the item

	//Popup that tells the player that they can only order 10 items at a time
	u"Mist! Mit diesem Formular können Sie nur " ,//First part
	u" Sachen bestellen. Wenn Sie mehr wollen (was wir sehr hoffen), füllen Sie bitte noch ein Formular aus.",

	// A popup that tells the user that they are trying to order more items then the store has in stock

	u"Sorry. Davon haben wir leider im Moment nichts mehr auf Lager. Versuchen Sie es später noch einmal.",

	//A popup that tells the user that the store is temporarily sold out

	u"Es tut uns sehr leid, aber im Moment sind diese Sachen total ausverkauft.",

};

// Text for Bobby Ray's Home Page
STR16 BobbyRaysFrontText[] =
{
	//Details on the web site

	u"Dies ist die heißeste Seite für Waffen und militärische Ausrüstung aller Art",
	u"Welchen Sprengstoff Sie auch immer brauchen - wir haben ihn.",
	u"SECOND HAND",

	//Text for the various links to the sub pages

	u"SONSTIGES",
	u"FEUERWAFFEN",
	u"MUNITION",		//5
	u"RÜSTUNG",

	//Details on the web site

	u"Was wir nicht haben, das hat auch kein anderer",
	u"In Arbeit",
};

// Text for the AIM page.
// This is the text used when the user selects the way to sort the aim mercanaries on the AIM mug shot page
STR16 AimSortText[] =
{
	u"A.I.M. Mitglieder",				// Title
	u"Sortieren:",					// Title for the way to sort

	// sort by...

	u"Preis",
	u"Erfahrung",
	u"Treffsicherheit",
	u"Technik",
	u"Sprengstoff",
	u"Medizin",
	u"Gesundheit",
	u"Beweglichkeit",
	u"Geschicklichkeit",
	u"Kraft",
	u"Führungsqualität",
	u"Weisheit",
	u"Name",

	//Text of the links to other AIM pages

	u"Den Söldner-Kurzindex ansehen",
	u"Personalakte der Söldner ansehen",
	u"Die AIM-Veteranengalerie ansehen",

	// text to display how the entries will be sorted

	u"Aufsteigend",
	u"Absteigend",
};

//Aim Policies.c
//The page in which the AIM policies and regulations are displayed
STR16 AimPolicyText[] =
{
	// The text on the buttons at the bottom of the page

	u"Zurück",
	u"AIM HomePage", 
	u"Regel-Index",
	u"Nächste Seite",
	u"Ablehnen",	
	u"Zustimmen",
};

//Aim Member.c
//The page in which the players hires AIM mercenaries
// Instructions to the user to either start video conferencing with the merc, or to go the mug shot index
STR16 AimMemberText[] =
{
	u"Linksklick",
	u"zum Kontaktieren.",
	u"Rechtsklick",
	u"zum Foto-Index.",
//	L"Linksklick zum Kontaktieren. \nRechtsklick zum Foto-Index.",
};					

//Aim Member.c
//The page in which the players hires AIM mercenaries
STR16 CharacterInfo[] =
{
	// The various attributes of the merc

	u"Gesundheit",
	u"Beweglichkeit",
	u"Geschicklichkeit",
	u"Kraft",
	u"Führungsqualität",
	u"Weisheit",
	u"Erfahrungsstufe",
	u"Treffsicherheit",
	u"Technik",
	u"Sprengstoff",
	u"Medizin",				//10

	
	// the contract expenses' area

	u"Preis",							
	u"Vertrag",				
	u"1 Tag",					
	u"1 Woche",
	u"2 Wochen",

	// text for the buttons that either go to the previous merc, 
	// start talking to the merc, or go to the next merc

	u"Zurück",
	u"Kontakt",
	u"Weiter",
	u"Zusatzinfo",				// Title for the additional info for the merc's bio
	u"Aktive Mitglieder",		//20	// Title of the page
	u"Zusätzl. Ausrüst:",			// Displays the optional gear cost
	u"Ausr.",			//"gear",	//tais: Displays the optional gear cost in nsgi, this moved and can have only a small room, so just make it "gear" without extra's
	u"VERSICHERUNG erforderlich",			// If the merc required a medical deposit, this is displayed
	u"Kit 1",				// Text on Starting Gear Selection Button 1
	u"Kit 2",				// Text on Starting Gear Selection Button 2
	u"Kit 3",				// Text on Starting Gear Selection Button 3
	u"Kit 4",				// Text on Starting Gear Selection Button 4
	u"Kit 5",				// Text on Starting Gear Selection Button 5
};

//Aim Member.c
//The page in which the player's hires AIM mercenaries
//The following text is used with the video conference popup
STR16 VideoConfercingText[] =
{
	u"Vertragskosten:",				//Title beside the cost of hiring the merc

	//Text on the buttons to select the length of time the merc can be hired

	u"1 Tag",										
	u"1 Woche",
	u"2 Wochen",

	//Text on the buttons to determine if you want the merc to come with the equipment 

	u"Keine Ausrüstung",
	u"Ausrüstung kaufen",

	// Text on the Buttons

	u"GELD ÜBERWEISEN",			// to actually hire the merc
	u"ABBRECHEN",				// go back to the previous menu
	u"ANHEUERN",				// go to menu in which you can hire the merc
	u"AUFLEGEN",				// stops talking with the merc
	u"OK",									
	u"NACHRICHT",				// if the merc is not there, you can leave a message 

	//Text on the top of the video conference popup

	u"Videokonferenz mit",		
	u"Verbinde. . .",

	u"versichert",				// Displays if you are hiring the merc with the medical deposit
												
};

//Aim Member.c
//The page in which the player hires AIM mercenaries
// The text that pops up when you select the TRANSFER FUNDS button
STR16 AimPopUpText[] =
{
	u"ELEKTRONISCHE ÜBERWEISUNG AUSGEFÜHRT",	// You hired the merc
	u"ÜBERWEISUNG KANN NICHT BEARBEITET WERDEN",		// Player doesn't have enough money, message 1
	u"NICHT GENUG GELD",				// Player doesn't have enough money, message 2

	// if the merc is not available, one of the following is displayed over the merc's face

	u"Im Einsatz",											
	u"Bitte Nachricht hinterlassen",
	u"Verstorben",

	//If you try to hire more mercs than game can support

	u"Sie haben bereits ein vollständiges Team.",

	u"Mailbox",
	u"Nachricht aufgenommen",
};

//AIM Link.c
STR16 AimLinkText[] =
{
	u"A.I.M. Links",	//The title of the AIM links page
};

//Aim History
// This page displays the history of AIM
STR16 AimHistoryText[] =
{
	u"Die Geschichte von A.I.M.",					//Title

	// Text on the buttons at the bottom of the page

	u"Zurück",
	u"Startseite", 
	u"Veteranen",
	u"Weiter",
};

//Aim Mug Shot Index
//The page in which all the AIM members' portraits are displayed in the order selected by the AIM sort page.
STR16 AimFiText[] =
{
	// displays the way in which the mercs were sorted

	u"Preis",
	u"Erfahrung",
	u"Treffsicherheit",
	u"Technik",
	u"Sprengstoff",
	u"Medizin",
	u"Gesundheit",
	u"Beweglichkeit",
	u"Geschicklichkeit",
	u"Kraft",
	u"Führungsqualität",
	u"Weisheit",
	u"Name",

	// The title of the page, the above text gets added at the end of this text
	u"A.I.M.-Mitglieder ansteigend sortiert nach %s",
	u"A.I.M.-Mitglieder absteigend sortiert nach %s",

	// Instructions to the players on what to do

	u"Linke Maustaste",
	u"um Söldner auszuwählen",			//10
	u"Rechte Maustaste",
	u"um Optionen einzustellen",

	// Gets displayed on top of the merc's portrait if they are...

	//Please be careful not to increase the size of strings for following three
	u"Abwesend",
	u"Verstorben",						//14
	u"Im Dienst",
};

//AimArchives.
// The page that displays information about the older AIM alumni merc... mercs who are no longer with AIM
STR16 AimAlumniText[] =
{
	// Text of the buttons
	u"SEITE 1",
	u"SEITE 2",
	u"SEITE 3",
	u"A.I.M.-Veteranen",	// Title of the page
	u"ENDE",		// Stops displaying information on selected merc
	u"Nächste",	
};

//AIM Home Page
STR16 AimScreenText[] =
{
	// AIM disclaimers

	u"A.I.M. und das A.I.M.-Logo sind in den meisten Ländern eingetragene Warenzeichen.",
	u"Also denken Sie nicht mal daran, uns nachzumachen.",
	u"Copyright 1998-1999 A.I.M., Ltd. Alle Rechte vorbehalten.", 

	//Text for an advertisement that gets displayed on the AIM page

	u"Fleuropa",
	u"\"Wir werfen überall per Fallschirm ab\"",				//10
	u"Treffen Sie gleich zu Anfang",
	u"... die richtige Wahl.",
	u"Was wir nicht haben, das brauchen Sie auch nicht.",
};

//Aim Home Page
STR16 AimBottomMenuText[] =
{
	//Text for the links at the bottom of all AIM pages

	u"Home",
	u"Mitglieder",
	u"Veteranen",
	u"Regeln",
	u"Geschichte",
	u"Links",
};

//ShopKeeper Interface
// The shopkeeper interface is displayed when the merc wants to interact with 
// the various store clerks scattered through out the game.
STR16 SKI_Text[] = 
{
	u"WAREN VORRÄTIG",	//Header for the merchandise available
	u"SEITE",		//The current store inventory page being displayed
	u"KOSTEN",		//The total cost of the the items in the Dealer inventory area
	u"WERT",		//The total value of items player wishes to sell
	u"SCHÄTZUNG",		//Button text for dealer to evaluate items the player wants to sell
	u"TRANSAKTION",		//Button text which completes the deal. Makes the transaction.
	u"FERTIG",		//Text for the button which will leave the shopkeeper interface.
	u"KOSTEN",		//The amount the dealer will charge to repair the merc's goods
	u"1 STUNDE",		// SINGULAR! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"%d STUNDEN",		// PLURAL! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"REPARIERT",		// Text appearing over an item that has just been repaired by a NPC repairman dealer
	u"Es ist kein Platz mehr, um Sachen anzubieten.",	//Message box that tells the user there is no more room to put there stuff
	u"%d MINUTEN",		// The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"Gegenstand fallenlassen.",
};

//ShopKeeper Interface
//for the bank machine panels. Referenced here is the acronym ATM, which means Automatic Teller Machine
STR16 SkiAtmText[] =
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
	u"Nehmen",					// Take money from the player
	u"Geben",					// Give money to the player
	u"Abbruch",					// Cancel the transfer
	u"Löschen",					// Clear the money display
};

//Shopkeeper Interface
STR16 gzSkiAtmText[] = 
{	
	// Text on the bank machine panel that....
	u"Vorgang auswählen",			// tells the user to select either to give or take from the merc
	u"Betrag eingeben",			// Enter the amount to transfer
	u"Geld an Söldner überweisen",		// Giving money to the merc
	u"Geld von Söldner überweisen",		// Taking money from the merc
	u"Nicht genug Geld",			// Not enough money to transfer
	u"Kontostand",				// Display the amount of money the player currently has
};

STR16 SkiMessageBoxText[] =
{
	u"Möchten Sie %s von Ihrem Konto abbuchen, um die Differenz zu begleichen?",
	u"Nicht genug Geld. Ihnen fehlen %s.",
	u"Möchten Sie %s von Ihrem Konto abbuchen, um die Kosten zu decken?",
	u"Händler bitten, mit der Überweisung zu beginnen.",
	u"Händler bitten, Gegenstände zu reparieren",
	u"Unterhaltung beenden",
	u"Kontostand",
};

//OptionScreen.c
STR16 zOptionsText[] = 
{
	//button Text
	u"Spiel sichern",
	u"Spiel laden",
	u"Beenden",
	u"Nächste",
	u"Vorherige",
	u"Fertig",
	//Text above the slider bars
	u"Effekte",
	u"Sprache",
	u"Musik",
	//Confirmation pop when the user selects..
	u"Spiel verlassen und zurück zum Hauptmenü?",
	u"Sprachoption oder Untertitel müssen aktiviert sein.",
};

//SaveLoadScreen 
STR16 zSaveLoadText[] = 
{
	u"Spiel sichern",
	u"Spiel laden",
	u"Abbrechen",
	u"Auswahl speichern",
	u"Auswahl laden",

	u"Spiel erfolgreich gespeichert",
	u"FEHLER beim Speichern des Spiels!",
	u"Spiel erfolgreich geladen",
	u"FEHLER beim Laden des Spiels!",


	u"Der gespeicherte Spielstand unterscheidet sich vom aktuellen Spielstand. Es kann wahrscheinlich nichts passieren. Weiter?",
	u"Die gespeicherten Spielstände sind evtl. beschädigt. Wollen Sie sie alle löschen?", 

	
	//Translators, the next two strings are for the same thing. The first one is for beta version releases and the second one
	//is used for the final version. Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed. It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Gespeicherte Version wurde geändert. Bitte melden Sie etwaige Probleme. Weiter?",
#else
	u"Versuche, älteren Spielstand zu laden. Laden und automatisch aktualisieren?",
#endif


	//Translators, the next two strings are for the same thing. The first one is for beta version releases and the second one
	//is used for the final version. Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed. It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Spielstand und Spieleversion wurden geändert. Bitte melden Sie etwaige Probleme. Weiter?",
#else
	u"Versuche, älteren Spielstand zu laden. Laden und automatisch aktualisieren?",
#endif
	
	u"Gespeichertes Spiel in Position #%d wirklich überschreiben?",
	u"Wollen Sie das Spiel aus Position # speichern?",

	//The first %d is a number that contains the amount of free space on the users hard drive,
	//the second is the recommended amount of free space.
	//
	u"Sie haben zu wenig Festplattenspeicher. Sie haben nur %d MB frei und JA2 benötigt mindestens %d MB.",
	
										
	u"Speichere",	//While the game is saving this message appears.
	
	u"Normale Waffen",
	u"Zusatzwaffen",
	u"Real-Stil",
	u"SciFi-Stil",
	u"Schwierigkeit",
	u"Platinum Mode",	//Placeholder English
	u"Bobby Ray Qualität",
	u"Normale Auswahl",
	u"Große Auswahl",
	u"Ausgezeichnete Auswahl",
	u"Fantastische Auswahl",

	u"Neues Inventar funktioniert nicht in 640x480 Bildschirmauflösung. Wählen Sie eine höhere Bildschirmauflösung und versuchen Sie es erneut.",
	u"Neues Inventar funktioniert nicht mit dem ausgewählten 'Data' Ordner.",	

	u"Die gespeicherte Truppengröße im Spielstand wird nicht unterstützt bei der aktullen Bildschirmauflösung. Wählen Sie eine höhere Bildschirmauflösung und versuchen Sie es erneut.",
	u"Bobby Ray Auswahl",
};

//MapScreen
STR16 zMarksMapScreenText[] =
{
	u"Map-Level",
	u"Sie haben gar keine Miliz. Sie müssen Bewohner der Stadt trainieren, wenn Sie dort eine Miliz aufstellen wollen.",
	u"Tägl. Einkommen", 
	u"Söldner hat Lebensversicherung", 
	u"%s ist nicht müde.", 
	u"%s ist unterwegs und kann nicht schlafen.", 
	u"%s ist zu müde. Versuchen Sie es ein bisschen später noch mal.",
	u"%s fährt.", 
	u"Der Trupp kann nicht weiter, wenn einer der Söldner pennt.",


	// stuff for contracts
	u"Sie können zwar den Vertrag bezahlen, haben aber kein Geld für die Lebensversicherung.", 
	u"%s Lebensversicherungsprämien kosten %s pro %d Zusatztag(en). Wollen Sie das bezahlen?",
	u"Gegenstände im Sektor", 

	u"Söldner hat Krankenversicherung.", 
	
	
	// other items
	u"Sanitäter", // people acting a field medics and bandaging wounded mercs 
	u"Patienten", // people who are being bandaged by a medic 
	u"Fertig", // Continue on with the game after autobandage is complete 
	u"Stop", // Stop autobandaging of patients by medics now 
	u"Sorry. Diese Option gibt es in der Demo nicht.", // informs player this option/button has been disabled in the demo 
	
	u"%s hat kein Werkzeug.",
	u"%s hat kein Verbandszeug.",
	u"Es sind nicht genug Leute zum Training bereit.",
	u"%s ist voller Milizen.",
	u"Söldner hat begrenzten Vertrag.", 
	u"Vertrag des Söldners beinhaltet keine Versicherung.",
	u"Kartenübersicht",		// 24
	// HEADROCK HAM 4: Prompt messages when turning on Mobile Militia Restrictions view.
	u"Sie haben derzeit keine Mobile Miliz. Rekrutieren Sie einige Milizen und kehren Sie zurück zu dieser Ansicht.",
	u"Diese Ansicht zeigt Ihnen, wo Ihre Mobile Miliz ins feindliche Gebiet vorrücken kann. GRAU = Mobile Miliz verweigern hier vorzurücken. ROT = Mobile Miliz kann hier vorrücken, aber Sie haben den Befehl nicht gegeben. GELB = Mobile Miliz kann in den Sektor vorrücken, aber nicht verlassen. GRÜN = Mobile Miliz kann sich hier frei bewegen. Rechtsklick auf einen GRÜNEN / GELBEN Bereich um das Verhalten der Miliz zu ändern.",

	// Flugente: disease texts describing what a map view does TODO.Translate
	u"This view shows in which sectors disease has broken out. The number indicates the mean magnitude of infection per person, the colour indicates how widespread it is. GREY= No disease known of. GREEN to RED = escalating levels of infection.",
};

STR16 pLandMarkInSectorString[] =
{
	u"Trupp %d hat in Sektor %s jemanden bemerkt.",
	u"Trupp %s hat in Sektor %s jemanden bemerkt.",
};

// confirm the player wants to pay X dollars to build a militia force in town
STR16 pMilitiaConfirmStrings[] = 
{
	u"Eine Milizeinheit für diese Stadt zu trainieren kostet $", // telling player how much it will cost
	u"Ausgabe genehmigen?", // asking player if they wish to pay the amount requested
	u"Sie haben nicht genug Geld.", // telling the player they can't afford to train this town
	u"Miliz in %s (%s %d) weitertrainieren?", // continue training this town?
	u"Preis $", // the cost in dollars to train militia
	u"( J/N )", // abbreviated yes/no
	u"Miliz auf dem Raketenstützpunkt im Sektor %s (%s %d) weitertrainieren?", // continue trainign militia in SAM site sector
	u"Milizen in %d Sektoren zu trainieren kostet $ %d. %s", // cost to train sveral sectors at once
	u"Sie können sich keine $%d für die Miliz hier leisten.",
	u"%s benötigt eine Loyalität von %d Prozent, um mit dem Milizen-Training fortzufahren.",
	u"Sie können die Miliz in %s nicht mehr trainieren.", 
	u"Sie können sich keine $%d für mobile Miliz hier leisten.", // HEADROCK HAM 3.6: Mobile Militia
	u"Mobile Milizen in %s (%s %d) weitertrainieren?", // HEADROCK HAM 3.6: Mobile Militia
	u"Mobile Milizen in %d Sektoren zu trainieren kostet $ %d. %s", // HEADROCK HAM 3.6: Mobile Militia
	u"Eine mobile Milizeinheit für diese Stadt zu trainieren kostet $", // HEADROCK HAM 3.6: Mobile Militia
	u"Sie können keine weiteren mobilen Milizen ausbilden, da das Maximum erreicht wurde (%d/%d). Sie müssen zunächst %s um weitere zu trainieren.",
	u"weitere Stadtteile befreien",
	u"neue Stadtteile befreien",
	u"mehr Städte erobern",
	u"den verlorenen Fortschritt wieder aufholen",
	u"weiter fortschreiten",
	u"mehr Rebellen rekrutieren",
	u"Der Miliztruppführer muss Sie leider darüber informieren, dass %d Mitstreiter im Angesicht des Feindes desertierten im Sektor %s.",
};

//Strings used in the popup box when withdrawing, or depositing money from the $ sign at the bottom of the single merc panel
STR16 gzMoneyWithdrawMessageText[] = 
{
	u"Sie können nur max. 20.000$ abheben.",
	u"Wollen Sie wirklich %s auf Ihr Konto einzahlen?",
};

STR16 gzCopyrightText[] = 
{
	u"Copyright (C) 1999 Sir-tech Canada Ltd. Alle Rechte vorbehalten.", //
};

//option Text
STR16 zOptionsToggleText[] = 
{
	u"Sprache",
	u"Stumme Bestätigungen",
	u"Untertitel",
	u"Dialoge Pause",
	u"Rauch animieren", 
	u"Blut zeigen",
	u"Cursor nicht bewegen",
	u"Alte Auswahlmethode",
	u"Weg vorzeichnen",
	u"Fehlschüsse anzeigen",
	u"Bestätigung bei Echtzeit",
	u"Schlaf-/Wachmeldung anzeigen", 
	u"Metrisches System benutzen",
	u"Boden beleuchten",
	u"Cursor autom. auf Söldner",
	u"Cursor autom. auf Türen",
	u"Gegenstände leuchten",
	u"Baumkronen zeigen",
	u"Drahtgitter zeigen",
	u"3D Cursor zeigen",
	u"Trefferchance anzeigen",
	u"GL Burst mit Burst Cursor",
	u"Gegner-Spott aktiveren",		// Changed from "Enemies Drop all Items" - SANDRO
	u"Hohe Granatwerfer-Flugbahn",
	u"Echtzeit-Schleichen aktivieren",	// Changed from "Restrict extra Aim Levels" - SANDRO
	u"Nächste Gruppe selektieren",
	u"Gegenstände mit Schatten",
	u"Waffenreichweite in Felder",
	u"Leuchtspur für Einzelschüsse",
	u"Regengeräusche",
	u"Krähen erlauben",
	u"Tooltips über Gegner",
	u"Automatisch speichern",
	u"Stummer Skyrider",
	u"Erw. Gegenstandsinfo",
	u"Erzwungener Runden-Modus",			// add forced turn mode
	u"Status Trainingsfortschritt",			// Show progress towards stat increase
	u"Alternatives Kartenfarbschema",		// Change color scheme of Strategic Map
	u"Alternative Projektil-Grafik",			// Show alternate bullet graphics (tracers)
	u"Söldnerrang anzeigen.",					// shows mercs ranks
	u"Gesichtsequipment-Grafiken",			
	u"Gesichtsequipment-Icons",
	u"Cursor-Wechsel deaktivieren",		    // Disable Cursor Swap
	u"Stummes Trainieren",					// Madd: mercs don't say quotes while training
	u"Stummes Reparieren",					// Madd: mercs don't say quotes while repairing
	u"Stumme Behandlung",					// Madd: mercs don't say quotes while doctoring
	u"Autom. schnelle Gegner-Züge",			// Automatic fast forward through AI turns
#ifdef ENABLE_ZOMBIES
	u"Zombies erlauben",						// Flugente Zombies 1.0
#endif
	u"Inventar Popup-Menüs",				// the_bob : enable popups for picking items from sector inv
	u"Übrige Feinde markieren",				
	u"Tascheninhalt anzeigen",			
	u"Mausradrichtung umkehren",
	u"Bewegung in Formation",				// when multiple mercs are selected, they will try to keep their relative distances
	u"--Cheat Mode Options--",				// TOPTION_CHEAT_MODE_OPTIONS_HEADER,
	u"Erzwinge BR Lieferung",				// force all pending Bobby Ray shipments
	u"-----------------",					// TOPTION_CHEAT_MODE_OPTIONS_END
	u"--DEBUG OPTIONS--",					// an example options screen options header (pure text)
	u"Report Miss Offsets",					// Screen messages showing amount and direction of shot deviation.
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
	u"Wenn diese Funktion aktiviert ist, werden in Dialogen Stimmen wiedergegeben. Anderenfalls wird nur der Text angezeigt.",

	//Mute Confirmation
	u"Schalten Sie mit dieser Funktion die gesprochenen Bestätigungen (wie \"Okay\" oder \"Bin dran\") aus, wenn sie stören.",

	//Subtitles
	u"Wenn diese Funktion aktiviert ist, wird in Dialogen der entsprechende Text angezeigt.",

	//Key to advance speech
	u"Schalten Sie diese Funktion AN, wenn Sie Dialoge von NPCs ganz in Ruhe lesen wollen. Untertitel müssen dazu AN sein.",

	//Toggle smoke animation
	u"Schalten Sie diese Option ab, wenn animierter Rauch Ihre Bildwiederholrate verlangsamt.",

	//Blood n Gore
	u"Diese Option abschalten, wenn Sie kein Blut sehen können.",

	//Never move my mouse
	u"Schalten Sie diese Option ab, wenn Sie nicht möchten, dass Ihr Mauszeiger automatisch auf Pop-Up-Fenster springt.",

	//Old selection method
	u"Mit dieser Option funktioniert die Auswahl der Söldner so wie in früheren JAGGED ALLIANCE-Spielen (also genau andersherum als jetzt).",

	//Show movement path
	u"Diese Funktion anschalten, um die geplanten Wege der Söldner zum Cursor anzuzeigen\n(oder abgeschaltet lassen und bei gewünschter Anzeige die |S|h|i|f|t-Taste drücken).",

	//show misses
	u"Wenn diese Funktion aktiviert ist, folgt die Spielkamera im Rundenmodus der Geschossflugbahn bis zu ihrem Ende. Ausschalten um das Spiel zu beschleunigen.",

	//Real Time Confirmation
	u"Wenn diese Funktion aktiviert ist, wird für jede Aktion im Echtzeit-Modus ein zusätzlicher \"Sicherheits\"-Klick verlangt um versehentliche Befehle zu vermeiden.",

	//Sleep/Wake notification
	u"Schalten Sie diese Option aus, wenn Sie kein Popup erhalten wollen, sobald zu einem Dienst eingeteilte Söldner schlafen gehen oder die Arbeit wieder aufnehmen.",

	//Use the metric system
	u"Mit dieser Option wird im Spiel das metrische anstelle des imperialen Maßsystems verwendet (z.B. Meter und Kilogramm).",

	//Merc Lighted movement
	u"Diese Funktion beleuchtet für den Spieler die Umgebung des Söldners - auch beim Bewegen (|C|t|r|l+|A|l|t+|G). AUSgeschaltet erhöht sich die Bildwiederholrate.",

	//Smart cursor
	u"Wenn diese Funktion aktiviert ist, springt der Cursor immer automatisch auf Söldner in seiner direkten Nähe.",

	//snap cursor to the door
	u"Wenn diese Funktion aktiviert ist, springt der Cursor automatisch auf Türen in direkter Nähe des Mauszeigers.",

	//glow items
	u"Wenn diese Funktion aktiviert ist, haben Gegenstände am Boden zur besseren Sichtbarkeit einen pulsierenden Rahmen (|C|t|r|l+|A|l|t+|I).",

	//toggle tree tops
	u"Mit der Deaktivierung dieser Funktion lassen sich Baumkronen ausblenden um bessere Sicht auf das Geschehen zu ermöglichen (|T).",

	//toggle wireframe
	u"Wenn diese Funktion aktiviert ist, werden Drahtgitter verborgener Wände gezeigt um z.B. perspektivisch verdeckte Fenster zu erkennen (|C|t|r|l+|A|l|t+|W).",

	u"Wenn diese Funktion aktiviert ist, wird der Bewegungs-Cursor in 3D angezeigt (|H|o|m|e).",
	
	// Options for 1.13
	u"Wenn diese Funktion aktiviert ist, wird die Trefferwahrscheinlichkeit am Cursor angezeigt.",
	u"Mit dieser Funktion lässt sich der Zielcursor für Granatwerfer-Feuerstöße umschalten. Der Burst-Cursor (wenn AN) ermöglicht den Beschuss einer größeren Fläche.",
	u"Wenn diese Funktion aktiviert ist, beschimpfen Gegner den Spieler oder kommentieren ihre Situation mittels kleiner Pop-Ups.", // Changed from Enemies Drop All Items - SANDRO
	u"Wenn diese Funktion aktiviert ist, können Granatwerfer Granaten in höherem Winkel abfeuern und so ihre volle Reichweite ausnutzen (|Q).",
	u"Wenn diese Funktion aktiviert ist, schaltet das Spiel für unbemerkt schleichende Söldner nicht automatisch in den Rundenmodus sobald Gegner in Sicht geraten, außer Sie drücken |C|t|r|l+|X. (|C|t|r|l+|S|h|i|f|t+|X)", // Changed from Restrict Extra Aim Levels - SANDRO
	u"Wenn diese Funktion aktiviert ist, selektiert |S|p|a|c|e automatisch die nächste Gruppe statt den nächsten Söldner der Gruppe.",
	u"Wenn diese Funktion aktiviert ist, werfen Gegenstände einen Schatten.",
	u"Wenn diese Funktion aktiviert ist, werden Waffenreichweiten in Feldern angezeigt statt in z.B. Metern.",
	u"Wenn diese Funktion aktiviert ist, wird auch für Einzelschüsse mit Leuchtspurmunition der grafische Effekt dazu angezeigt.",
	u"Wenn diese Funktion aktiviert ist, werden Regengeräusche hörbar, sobald es regnet.",
	u"Wenn diese Funktion aktiviert ist, sind Krähen im Spiel vorhanden und hacken lautstark an manchen Leichen herum, haben aber sonst keine großen Auswirkungen auf das Spiel.",
	u"Wenn diese Funktion aktiviert ist, werden mit Druck auf |A|l|t Informationen über den Gegner eingeblendet, auf dem sich der Maus-Cursor befindet.",
	u"Wenn diese Funktion aktiviert ist, wird nach jeder Runde automatisch abwechselnd in zwei speziellen Autosave-Spielständen gespeichert.",
	u"Wenn diese Funktion aktiviert ist, wird Skyrider nichts mehr sagen. Verwenden Sie diese Option, wenn er Ihnen auf die Nüsse geht.",
	u"Wenn diese Funktion aktiviert ist, werden erweiterte Beschreibungen und Werte zu den Waffen und Gegenständen angezeigt.",
	u"Wenn diese Funktion aktiviert ist und noch Gegner im Sektor sind, bleibt das Spiel im Runden-Modus, bis alle Feinde tot sind (|C|t|r|l+|T).",
	u"Wenn diese Funktion aktiviert ist, werden die Söldnerwerte visuell mit ihrem Trainingsfortschritt unterlegt.",
	u"Wenn diese Funktion aktiviert ist, wird die Strategische Karte entsprechend Ihres Erkundungsfortschrittes unterschiedlich eingefärbt.",
	u"Wenn diese Funktion aktiviert ist, werden geschossene Projektile visuell mit Tracer-Effekten dargestellt.",
	u"Wenn diese Funktion aktiviert ist, werden die Ränge der Söldner in der Strategischen Karte vor dem Namen angezeigt.",
	u"Wenn diese Funktion aktiviert ist, sehen sie das Gesichtsequipment Ihrer Söldner direkt auf dem Portrait.",
	u"Wenn diese Funktion aktiviert ist, sehen sie Icons für das Gesichtsequipment in der rechten unteren Ecke des Portraits.",
	u"Wenn diese Funktion aktiviert ist, wird der Mauscursor nicht automatisch wechseln zwischen Personen-Positionswechsel und weiteren Aktionen.\nFür manuellen Positionswechsel drücken Sie |x.",
	u"Wenn diese Funktion aktiviert ist, werden die Söldner über ihren Fortschritt während des Trainings nicht mehr berichten.",
	u"Wenn diese Funktion aktiviert ist, werden die Söldner über ihren Reperaturfortschritt nicht mehr berichten.",
	u"Wenn diese Funktion aktiviert ist, werden die Söldner über den ärztlichen Fortschritt nicht mehr berichten.",
	u"Wenn diese Funktion aktiviert ist, werden gegnerische Züge schneller durchgeführt.",

#ifdef ENABLE_ZOMBIES
	u"Wenn diese Funktion aktiviert ist, können Tote als Zombies wieder auferstehen. Seien Sie auf der Hut!",
#endif
	u"Wenn diese Funktion aktiviert ist, und Sie mit der linken Maustaste auf einen freien Söldner-Inventarplatz klicken (während das Sektor-Inventar angezeigt wird), wird ein hilfreiches Popup-Menü eingeblendet.",
	u"Wenn diese Funktion aktiviert ist, wird die ungefähre Postion der verbleibenden Feinde auf der Übersichtskarte schraffiert",
	u"Wenn diese Funktion aktiviert ist, wird in der erweiterten Beschreibung von Tashen statt den Anbauteilen deren Inhalt angezeigt.",
	u"Wenn diese Funktion aktiviert ist, wird die Mausradrichtung umgekehrt",
	u"Wenn diese Funktion aktiviert ist und mehrere Sölnder ausgewählt sind, werden sich diese in Formation (in relativen Abständen zueinander) bewegen. (|G)",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_HEADER",
	u"Force all pending Bobby Ray shipments",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_END",
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_HEADER",			// an example options screen options header (pure text)
	u"|H|A|M |4 |D|e|b|u|g: Wenn diese Funktion aktiviert ist, wird der Abstand den jede die Kugel vom Zielmittelpunkt abweicht, unter Berücksichtigung aller CTH-Faktoren, ausgegeben.",
	u"Hier klicken, um fehlerhafte Optionseinstellungen zu beheben.",	// failsafe show/hide option to reset all options
	u"Hier klicken, um fehlerhafte Optionseinstellungen zu beheben.",	// a do once and reset self option (button like effect)
	u"Allows debug options in release or mapeditor builds",				// allow debugging in release or mapeditor
	u"Toggle to display debugging render options",						// an example option that will show/hide other options
	u"Attempts to display slash-rects around mouse regions",			// an example of a DEBUG build option
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_END",				// an example options screen options divider (pure text)


	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"TOPTION_LAST_OPTION",
};

STR16 gzGIOScreenText[] =
{
	u"GRUNDEINSTELLUNGEN",
#ifdef JA2UB
	u"Random Manuel texts",
	u"Off",
	u"On",
#else
	u"Spielmodus",
	u"Realistisch",
	u"SciFi",
#endif	
	u"Platinum", //Placeholder English
	u"Waffen",													
	u"Zus. Waffen",
	u"Normal",
	u"Schwierigkeitsgrad",
	u"Einsteiger",				
	u"Profi",
	u"Alter Hase",
	u"WAHNSINNIG",
	u"Starten",
	u"Abbrechen",
	u"Extraschwer (Speichern erlauben)",
	u"Jederzeit",
	u"Nicht im Kampf",
	u"Option nicht verfügbar", 
	u"Bobby Ray Qualität",
	u"Normal",
	u"Groß",
	u"Ausgezeichnet",
	u"Fantastisch",
	u"Inventar / Attachments",
	u"NOT USED",			// Alt (Original)
	u"NOT USED",	// Neu - mit Trageausr.
	u"Lade MP Spiel",
	u"GRUNDEINSTELLUNGEN (Nur Servereinstellungen werden verwendet)",
	// Added by SANDRO
	u"Fertigkeiten",
	u"Alte",
	u"Neue",
	u"Max. BSE-Charaktere",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"Tote Gegner lassen alles fallen",
	u"Aus",
	u"An",
#ifdef JA2UB
	u"Tex and John",
	u"Zufällig",
	u"Alle vorhanden",
#else
	u"Anzahl der Terroristen",
	u"Zufällig",
	u"Alle vorhanden",
#endif	
	u"Geheime Waffenlager",
	u"Zufällig",
	u"Alle vorhanden",
	u"Fortschritt Waffenwahl",
	u"Sehr langsam",
	u"Langsam",
	u"Normal",
	u"Schnell",
	u"Sehr schnell",
	u"Alt / Alt",
	u"Neu / Alt",
	u"Neu / Neu",

	// Squad Size
	u"Max. Truppengröße",
	u"6",
	u"8",
	u"10",
	//L"Schneller Bobby Ray Lieferungen",
	u"Inventarzugriff kostet APs",	
	u"Neues Zielsystem",
	u"Verbesserte Unterbrechungen",
	u"Söldner-Hintergrundgeschichten",
	u"Nahrungssystem",
	u"Bobby Ray Auswahl",

	// anv: extra iron man modes
	u"Soft Iron Man",	// TODO.Translate
	u"Extreme Iron Man",	// TODO.Translate
};

STR16	gzMPJScreenText[] =
{
	u"MEHRSPIELER",
	u"Teilnehmen",
	u"Eröffnen",
	u"Abbrechen",
	u"Aktualisieren",
	u"Spielername",
	u"Server-IP",
	u"Port",
	u"Servername",
	u"# Spieler",
	u"Version",
	u"Spieltyp",
	u"Ping",
	u"Sie müssen einen Spielernamen eingeben.",
	u"Sie müssen eine gültie Server-IP-Adresse eingeben. Zum Beispiel: 84.114.195.239",
	u"Sie müssen eine gültige Server-Portnummer zwischen 1 und 65535 eingeben.",
};

STR16 gzMPJHelpText[] =
{
	u"Besuchen Sie http://webchat.quakenet.org/?channels=ja2-multiplayer um sich mit anderen Spielern zu treffen.",
	u"Drücken Sie 'y' um das Chat-Fenster im Spiel zu öffnen, nachdem Sie mit dem Server verbunden sind.",

	u"ERÖFFNEN",
	u"Geben Sie '127.0.0.1' für die IP Adresse ein. Die Port Nummer sollte größer als 60000 sein.",
	u"Vergewissern Sie sich, dass das Port (UDP, TCP) auf dem Router weitergeleitet wird. Siehe: http://portforward.com",
	u"Sie müssen Ihre externe IP (http://www.whatismyip.com) und die Port Nummer an die anderen Spieler schicken (via IRC, ICQ, etc.).",
	u"Klicken Sie auf 'Eröffnen', um ein neues Spiel zu eröffnen.",
	
	u"TEILNEHMEN",
	u"Der Host muss Ihnen die externe IP Adresse und die Port Nummer schicken (via IRC, ICQ, etc.).",
	u"Geben Sie die externe IP und die Port Nummer des Hosts ein.",
	u"Klicken Sie auf 'Teilnehmen', um an einem bereits eröffneten Spiel teilzunehmen.",
};

STR16	gzMPHScreenText[] =
{
	u"ERÖFFNE SPIEL",
	u"Starten",
	u"Abbrechen",
	u"Servername",
	u"Spieltyp",
	u"Deathmatch",
	u"Team-Deathmatch",
	u"Kooperativ",
	u"Maximale Spieler",
	u"Maximale Söldner",
	u"Söldnerauswahl",
	u"Söldnerrekrutierung",
	u"Söldner selbst wählen",
	u"Startkapital",
	u"Gleiche Söldner erlaubt",
	u"Angeheuerte Söldner anzeigen",
	u"Bobby Ray",
	u"Sektor Startzone",
	u"Sie müssen einen Servernamen eingeben.",
	u"",
	u"",
	u"Tageszeit",
	u"",
	u"" ,
	u"Waffenschaden",
	u"",
	u"Rundenzeitbegrenzung",
	u"",
	u"Erlaube Zivilisten in CO-OP",
	u"",
	u"Maximale KI-Gegner in CO-OP",
	u"Synchronisiere Verzeichnisse",
	u"Synchronisationsverzeichnis",
	u"Sie müssen ein gültiges MP-Synchronisationsverzeichnis eingeben.",
	u"(Benutzen Sie '/' anstelle von '\\' als Verzeichnistrennzeichen.)",
	u"Das angegebene MP-Synch.-Verzeichnis existiert nicht.",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	// Max. Enemies / Report Hired Merc / Enable Civs in CO-OP
	u"Ja",
	u"Nein",
	// Starting Time
	u"Morgen",
	u"Nachmittag",
	u"Nacht",
	// Starting Cash
	u"Wenig",
	u"Mittel",
	u"Viel",
	u"Unendlich",
	// Time Turns
	u"Niemals",
	u"Langsam",
	u"Mittel",
	u"Schnell",
	// Weapon Damage
	u"Sehr gering",
	u"Gering",
	u"Normal",
	// Merc Hire
	u"Zufällig",
	u"Normal",
	// Sector Edge
	u"Zufällig",
	u"Wählbar",
	// Bobby Ray / Hire same merc
	u"Verbieten",
	u"Erlauben",
};

STR16 pDeliveryLocationStrings[] =
{
	u"Austin",			//Austin, Texas, USA	
	u"Bagdad",			//Baghdad, Iraq (Suddam Hussein's home)
	u"Drassen",			//The main place in JA2 that you can receive items. The other towns except Meduna are dummy names...
	u"Hong Kong",			//Hong Kong, Hong Kong
	u"Beirut",			//Beirut, Lebanon	(Middle East)
	u"London",			//London, England
	u"Los Angeles",			//Los Angeles, California, USA (SW corner of USA)
	u"Meduna",			//Meduna -- the other airport in JA2 that you can receive items.
	u"Metavira",			//The island of Metavira was the fictional location used by JA1
	u"Miami",			//Miami, Florida, USA (SE corner of USA)
	u"Moskau",			//Moscow, USSR
	u"New York",			//New York, New York, USA
	u"Ottawa",			//Ottawa, Ontario, Canada -- where JA2 was made!
	u"Paris",			//Paris, France
	u"Tripolis",			//Tripoli, Libya (eastern Mediterranean)
	u"Tokio",			//Tokyo, Japan
	u"Vancouver",			//Vancouver, British Columbia, Canada (west coast near US border)
};

STR16 pSkillAtZeroWarning[] =
{ //This string is used in the IMP character generation. It is possible to select 0 ability
	//in a skill meaning you can't use it. This text is confirmation to the player.
	u"Sind Sie sicher? Ein Wert von 0 bedeutet, dass der Charakter diese Fähigkeit nicht nutzen kann.",
};

STR16 pIMPBeginScreenStrings[] =
{
	u"(max. 8 Buchstaben)",
};

STR16 pIMPFinishButtonText[] =
{
	u"Analyse wird durchgeführt",
};

STR16 pIMPFinishStrings[] =
{
	u"Danke, %s",	//%s is the name of the merc
};

// the strings for imp voices screen
STR16 pIMPVoicesStrings[] = 
{
	u"Stimme", 
};

STR16 pDepartedMercPortraitStrings[] = 
{
	u"Im Einsatz getötet",
	u"Entlassen",
	u"Sonstiges",
};

// title for program
STR16 pPersTitleText[] =
{
	u"Söldner-Manager",
};

// paused game strings
STR16 pPausedGameText[] =
{
	u"Pause",
	u"Zurück zum Spiel (|P|a|u|s|e)",
	u"Pause (|P|a|u|s|e)",
};

STR16 pMessageStrings[] =
{
	u"Spiel beenden?",
	u"OK",
	u"JA",
	u"NEIN",
	u"ABBRECHEN",
	u"ZURÜCK",
	u"LÜGEN",
	u"Keine Beschreibung",			//Save slots that don't have a description.
	u"Spiel gespeichert",	
	u"Spiel gespeichert",	
	u"QuickSave",		//10		//The name of the quicksave file (filename, text reference)
	u"SaveGame",				//The name of the normal savegame file, such as SaveGame01, SaveGame02, etc.
	u"sav",					//The 3 character dos extension (represents sav)
	u"..\\SavedGames",			//The name of the directory where games are saved.
	u"Tag",
	u"Söldner",
	u"Leere Spiel Position",				//An empty save game slot
	u"Demo",				//Demo of JA2
	u"Debug",				//State of development of a project (JA2) that is a debug build
	u"Veröffentlichung",			//Release build for JA2
	u"RpM",			//20		//Abbreviation for Rounds per minute -- the potential # of bullets fired in a minute.	//LOOTF - KpM macht Augenkrebs, KpM gibt es einfach nicht.
	u"min",					//Abbreviation for minute.
	u"m",					//One character abbreviation for meter (metric distance measurement unit).
	u"Kgln",				//Abbreviation for rounds (# of bullets)		//LOOTF - character limit? Kugeln = kacke, will ändern!
	u"kg",					//Abbreviation for kilogram (metric weight measurement unit)
	u"Pfd",					//Abbreviation for pounds (Imperial weight measurement unit)
	u"Home",				//Home as in homepage on the internet.
	u"US$",					//Abbreviation for US Dollars
	u"n.a.",				//Lowercase acronym for not applicable.
	u"Inzwischen",				//Meanwhile
	u"%s ist im Sektor %s%s angekommen", //30 //Name/Squad has arrived in sector A9. Order must not change without notifying SirTech
	u"Version", 
	u"Leere Quick-Save Position",
	u"Diese Position ist für Quick-Saves aus dem Karten- oder Taktik-Bildschirm reserviert. Speichern mit ALT+S.",
	u"offen",
	u"zu",
	u"Ihr Festplattenspeicher ist knapp. Sie haben lediglich %sMB frei und Jagged Alliance 2 v1.13 benötigt %sMB.",
	u"%s von AIM angeheuert", 
	u"%s hat %s gefangen.",			//'Merc name' has caught 'item' -- let SirTech know if name comes after item.

	u"%s hat die Droge genommen.",			//'Merc name' has taken the drug
	u"%s hat keine medizinischen Fähigkeiten",//40	//'Merc name' has no medical skill.

	//CDRom errors (such as ejecting CD while attempting to read the CD)
	u"Die Integrität des Spieles wurde beschädigt.", //The integrity of the game has been compromised
	u"FEHLER: CD-ROM-Laufwerk schließen",

	//When firing heavier weapons in close quarters, you may not have enough room to do so.
	u"Kein Platz, um von hier aus zu feuern.",
	
	//Can't change stance due to objects in the way...
	u"Kann seine Position hier nicht ändern.",

	//Simple text indications that appear in the game, when the merc can do one of these things.
	u"Ablegen",
	u"Werfen",
	u"Weitergeben",

	u"%s weitergegeben an %s.", //"Item" passed to "merc". Please try to keep the item %s before the merc %s, otherwise you must notify SirTech.
	u"Kein Platz, um %s an %s weiterzugeben.", //pass "item" to "merc". Same instructions as above.

	//A list of attachments appear after the items. Ex: Kevlar vest ( Ceramic Plate 'Attached )'
	u" angebracht )",			// 50

	//Cheat modes
	u"Cheat-Level EINS erreicht",
	u"Cheat-Level ZWEI erreicht",

	//Toggling various stealth modes
	u"Schleichbewegung für Trupp ein.",
	u"Schleichbewegung für Trupp aus.",
	u"Schleichbewegung für %s ein.",
	u"Schleichbewegung für %s aus.",

	//Wireframes are shown through buildings to reveal doors and windows that can't otherwise be seen in 
	//an isometric engine. You can toggle this mode freely in the game.
	u"Drahtgitter ein",
	u"Drahtgitter aus",

	//These are used in the cheat modes for changing levels in the game. Going from a basement level to
	//an upper level, etc. 
	u"Von dieser Ebene geht es nicht nach oben...",
	u"Noch tiefere Ebenen gibt es nicht...",		// 60
	u"Gewölbeebene %d betreten...",
	u"Gewölbe verlassen...",

	u"s",		// used in the shop keeper inteface to mark the ownership of the item eg Red's gun
	u"Autoscrolling AUS.",
	u"Autoscrolling AN.",
	u"3D-Cursor AUS.",
	u"3D-Cursor AN.",
	u"Trupp %d aktiv.",
	u"Sie können %ss Tagessold von %s nicht zahlen",	//first %s is the mercs name, the second is a string containing the salary
	u"Abbruch",			// 70
	u"%s kann alleine nicht gehen.",
	u"Spielstand namens SaveGame249.sav kreiert. Wenn nötig, in SaveGame01 - SaveGame10 umbennen und über die Option 'Laden' aufrufen.",
	u"%s hat %s getrunken.",
	u"Paket in Drassen angekommen.",
	u"%s kommt am %d. um ca. %s am Zielort an (Sektor %s).", //first %s is mercs name(OK), next is the sector location and name where they will be arriving in, lastely is the day an the time of arrival       !!!7 It should be like this: first one is merc (OK), next is day of arrival (OK) , next is time of the day for ex. 07:00 (not OK, now it is still sector), next should be sector (not OK, now it is still time of the day)	//LOOTF - is this still valid? I assume it's not.
	u"Logbuch aktualisiert.",
	u"Granatenwerfer-Feuerstöße verwenden Ziel-Cursor (Sperrfeuer aktiviert).",
	u"Granatenwerfer-Feuerstöße verwenden Flugbahn-Cursor (Sperrfeuer deaktiviert).",
	u"Soldaten-Kurzinfo (\"Tooltips\") aktiviert",		// Changed from Drop All On - SANDRO
	u"Soldaten-Kurzinfo (\"Tooltips\") deaktiviert", 	// 80	// Changed from Drop All Off - SANDRO
	u"Granatwerfer schießen in flachem Winkel.",
	u"Granatwerfer schießen in steilem Winkel.",
	// forced turn mode strings
	u"Erzwungener Rundenmodus",
	u"Normaler Rundenmodus",
	u"Verlasse Kampfmodus",
	u"Erzwungener Rundenmodus ist aktiv, gehe in Kampfmodus",
	u"Spiel erfolgreich in Position End Turn Auto Save gespeichert.",
	u"..\\SavedGames\\MP_SavedGames",			//The name of the directory where games are saved.
	u"Client",
	
	u"Sie können nicht altes Inventar und neues Attachment System gleichzeitig verwenden.",
	u"Automatischer Spielstandspeicherung #", //91		// Text des Auto Saves im Load Screen mit ID
	u"Dieser Platz ist reserviert für Spielstände die automatisch gespeichert werden. Dies kann ein/ausgeschaltet werden in der Datei ja2_options.ini (AUTO_SAVE_EVERY_N_HOURS).", //92	// The text, when the user clicks on the save screen on an auto save
	u"Leerer Platz für automatische Spielstandspeicherung #", //93	// The text, when the auto save slot (1 - 5) is empty (not saved yet)
	u"AutoSpielstand",		// 94	// The filename of the auto save, such as AutoSaveGame01 - AutoSaveGame05
	u"Zugende Spielstand #",	// 95	// The text for the tactical end turn auto save
	u"Speichere Automatischen Spielstand #",	// 96	// The message box, when doing auto save
	u"Speichere",	// 97	// The message box, when doing end turn auto save
	u"Leere Platz für Spieler-Zugende Spielstandspeicherung #",	// 98	// The message box, when doing auto save
	u"Dieser Platz ist reserviert für Spielstände am Ende eines Spieler Zuges. Dies kann ein/ausgeschaltet werden in den Spieleinstellungen.", //99	// The text, when the user clicks on the save screen on an auto save
	// Mouse tooltips
	u"QuickSave.sav",	// 100
	u"AutoSaveGame%02d.sav",	// 101
	u"Auto%02d.sav",	// 102
	u"SaveGame%02d.sav", //103
	// Lock / release mouse in windowed mode (window boundary)
	u"Mausberech begrenzen, damit Mauscursor innerhalb des Spielfensters bleibt.",	// 104
	u"Mausbereich wieder freigeben, um uneingeschränkte Mausbewebung zu erhalten.",	// 105
	u"In Formation bewegen - EINGESCHALTET",
	u"In Formation bewegen - AUSGESCHALTET",
	u"Artificial Merc Light ON",	// TODO.Translate
	u"Artificial Merc Light OFF",
};

CHAR16 ItemPickupHelpPopup[][40] =
{
	u"OK",
	u"Hochscrollen",
	u"Alle auswählen",
	u"Runterscrollen",
	u"Abbrechen",
};

STR16 pDoctorWarningString[] =
{
	u"%s ist nicht nahe genug, um geheilt zu werden",
	u"Ihre Mediziner haben noch nicht alle verbinden können.",
};

STR16 pMilitiaButtonsHelpText[] =
{
	u"Zuordnung auflösen (|R|e|c|h|t|s |K|l|i|c|k)\Zuordnen (|L|i|n|k|s |K|l|i|c|k)\nGrüne Miliz", // button help text informing player they can pick up or drop militia with this button
	u"Zuordnung auflösen (|R|e|c|h|t|s |K|l|i|c|k)\Zuordnen (|L|i|n|k|s |K|l|i|c|k)\nReguläre Miliz",
	u"Zuordnung auflösen (|R|e|c|h|t|s |K|l|i|c|k)\Zuordnen (|L|i|n|k|s |K|l|i|c|k)\nElite Miliz",
	u"Verteile Miliz gleichwertig über alle Sektoren",
};

STR16 pMapScreenJustStartedHelpText[] = 
{
	u"Zu AIM gehen und Söldner anheuern ( *Tip*: Befindet sich im Laptop )", // to inform the player to hire some mercs to get things going
#ifdef JA2UB
	u"Sobald Sie für die Reise nach Tracona bereit sind, klicken Sie auf den Zeitraffer-Button unten rechts auf dem Bildschirm.", // to inform the player to hit time compression to get the game underway
#else
	u"Sobald Sie für die Reise nach Arulco bereit sind, klicken Sie auf den Zeitraffer-Button unten rechts auf dem Bildschirm.", // to inform the player to hit time compression to get the game underway
#endif
};

STR16 pAntiHackerString[] = 
{
	u"Fehler. Fehlende oder fehlerhafte Datei(en). Spiel wird beendet.",
};

STR16 gzLaptopHelpText[] =
{
	//Buttons:
	u"E-Mail einsehen",
	u"Websites durchblättern",
	u"Dateien und Anlagen einsehen",
	u"Logbuch lesen",
	u"Team-Info einsehen",
	u"Finanzen und Notizen einsehen", 

	u"Laptop schließen",

	//Bottom task bar icons (if they exist):
	u"Sie haben neue Mail",
	u"Sie haben neue Dateien",

	//Bookmarks:
	u"Association of International Mercenaries",
	u"Bobby Rays Online-Waffenversand",
	u"Bundesinstitut für Söldnerevaluierung",
	u"More Economic Recruiting Center",
	u"McGillicuttys Bestattungen",
	u"Fleuropa",
	u"Versicherungsmakler für A.I.M.-Verträge",
	//New Bookmarks
	u"",
	u"Enzyklopädie",
	u"Einsatzbesprechung",
	u"Geschichte",
	u"Mercenaries Love or Dislike You",	// TODO.Translate
	u"World Health Organization",
	u"Kerberus - Excellence In Security",
};

STR16 gzHelpScreenText[] =
{
	u"Helpscreen verlassen",	
};

STR16 gzNonPersistantPBIText[] =
{
	u"Es tobt eine Schlacht. Sie können sich nur im Taktik-Bildschirm zurückziehen.",
	u"Sektor betreten und Kampf fortsetzen (|E).",
	u"Kampf durch PC entscheiden (|A).",
	u"Sie können den Kampf nicht vom PC entscheiden lassen, wenn Sie angreifen.",
	u"Sie können den Kampf nicht vom PC entscheiden lassen, wenn Sie in einem Hinterhalt sind.",
	u"Sie können den Kampf nicht vom PC entscheiden lassen, wenn Sie gegen Monster kämpfen.",
	u"Sie können den Kampf nicht vom PC entscheiden lassen, wenn feindliche Zivilisten da sind.",
	u"Sie können einen Kampf nicht vom PC entscheiden lassen, wenn Bloodcats da sind.",
	u"KAMPF IN GANGE",
	u"Sie können sich nicht zurückziehen, wenn Sie in einem Hinterhalt sind.",
};

STR16 gzMiscString[] =
{
	u"Ihre Milizen kämpfen ohne die Hilfe der Söldner weiter...",
	u"Das Fahrzeug muss nicht mehr aufgetankt werden.",
	u"Der Tank ist %d%% voll.",
	u"Deidrannas Armee hat wieder volle Kontrolle über %s.",
	u"Sie haben ein Tanklager verloren.",
};


STR16 gzIntroScreen[] = 
{
	u"Kann Introvideo nicht finden",
};

// These strings are combined with a merc name, a volume string (from pNoiseVolStr),
// and a direction (either "above", "below", or a string from pDirectionStr) to 
// report a noise.
// e.g. "Sidney hears a loud sound of MOVEMENT coming from the SOUTH." 
STR16 pNewNoiseStr[] =
{ 
	//There really isn't any difference between using "coming from" or "to".
	//For the explosion case the string in English could be either:
	//	L"Gus hears a loud EXPLOSION 'to' the north.",
	//	L"Gus hears a loud EXPLOSION 'coming from' the north.",
	//For certain idioms, it sounds better to use one over the other. It is a matter of preference.
	u"%s hört %s aus dem %s.",
	u"%s hört eine BEWEGUNG (%s) von %s.", 
	u"%s hört ein KNARREN (%s) von %s.",
	u"%s hört ein KLATSCHEN (%s) von %s.",
	u"%s hört einen AUFSCHLAG (%s) von %s.",
	u"%s hört ein %s GESCHÜTZFEUER von %s.", // anv: without this, all further noise notifications were off by 1!
	u"%s hört eine EXPLOSION (%s) von %s.", 
	u"%s hört einen SCHREI (%s) von %s.",
	u"%s hört einen AUFSCHLAG (%s) von %s.",
	u"%s hört einen AUFSCHLAG (%s) von %s.",
	u"%s hört ein ZERBRECHEN (%s) von %s.",
	u"%s hört ein ZERSCHMETTERN (%s) von %s.",
	u"",											// anv: placeholder for silent alarm
	u"%s hört irgendeine %s STIMME von %s.",		// anv: report enemy taunt to player
};

STR16 pTauntUnknownVoice[] =
{
	u"Unbekannte Stimme",
};

STR16 wMapScreenSortButtonHelpText[] =
{
	u"Sort. nach Name (|F|1)",
	u"Sort. nach Auftrag (|F|2)",
	u"Sort. nach wach/schlafend (|F|3)",
	u"Sort. nach Ort (|F|4)",
	u"Sort. nach Ziel (|F|5)",
	u"Sort. nach Vertragsende (|F|6)",
};

STR16		BrokenLinkText[] = 
{
	u"Error 404",
	u"Seite nicht gefunden.",
};

STR16 gzBobbyRShipmentText[] = 
{
	u"Letzte Lieferungen",
	u"Bestellung #",
	u"Artikelanzahl",
	u"Bestellt am",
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
	u"Game Internals Programmer", 			// Chris Camfield
	u"Co-designer/Writer",				// Shaun Lyng
	u"Strategic Systems & Editor Programmer",	// Kris \"The Cow Rape Man\" Marnes
	u"Producer/Co-designer",			// Ian Currie
	u"Co-designer/Map Designer",			// Linda Currie
	u"Artist",					// Eric \"WTF\" Cheng
	u"Beta Coordinator, Support",			// Lynn Holowka
	u"Artist Extraordinaire",			// Norman \"NRG\" Olsen
	u"Sound Guru",					// George Brooks
	u"Screen Designer/Artist",			// Andrew Stacey
	u"Lead Artist/Animator",			// Scot Loving
	u"Lead Programmer",				// Andrew \"Big Cheese Doddle\" Emmons
	u"Programmer",					// Dave French
	u"Strategic Systems & Game Balance Programmer",	// Alex Meduna
	u"Portraits Artist",				// Joey \"Joeker\" Whelan",
};

STR16	gzCreditNameFunny[]=
{
	u"", 						// Chris Camfield
	u"(still learning punctuation)",		// Shaun Lyng
	u"(\"It's done. I'm just fixing it\")",		//Kris \"The Cow Rape Man\" Marnes
	u"(getting much too old for this)",		// Ian Currie
	u"(and working on Wizardry 8)",			// Linda Currie
	u"(forced at gunpoint to also do QA)",		// Eric \"WTF\" Cheng
	u"(Left us for the CFSA - go figure...)",	// Lynn Holowka
	u"",						// Norman \"NRG\" Olsen
	u"",						// George Brooks
	u"(Dead Head and jazz lover)",			// Andrew Stacey
	u"(his real name is Robert)",			// Scot Loving
	u"(the only responsible person)",		// Andrew \"Big Cheese Doddle\" Emmons
	u"(can now get back to motocrossing)",		// Dave French
	u"(stolen from Wizardry 8)",			// Alex Meduna
	u"(did items and loading screens too!)",	// Joey \"Joeker\" Whelan",
};

STR16 sRepairsDoneString[] =
{
	u"%s hat seine eigenen Gegenstände repariert",
	u"%s hat die Waffen und Rüstungen aller Teammitglieder repariert",
	u"%s hat die aktivierten Gegenstände aller Teammitglieder repariert",
	u"%s hat die großen mitgeführten Gegenstände aller Teammitglieder repariert",
	u"%s hat die mittelgroßen mitgeführten Gegenstände aller Teammitglieder repariert",
	u"%s hat die kleinen mitgeführten Gegenstände aller Teammitglieder repariert",
	u"%s hat die Trageausrüstung aller Teammitglieder repariert",
};

STR16 zGioDifConfirmText[]=
{
	u"Sie haben sich für den Einsteiger-Modus entschieden. Dies ist die passende Einstellung für Spieler, die noch nie zuvor Jagged Alliance oder ähnliche Spiele gespielt haben oder für Spieler, die sich ganz einfach kürzere Schlachten wünschen. Ihre Wahl wird den Verlauf des ganzen Spiels beeinflussen. Treffen Sie also eine sorgfältige Wahl. Sind Sie ganz sicher, dass Sie im Einsteiger-Modus spielen wollen?",
	u"Sie haben sich für den Profi-Modus entschieden. Dies ist die passende Einstellung für Spieler, die bereits Erfahrung mit Jagged Alliance oder ähnlichen Spielen haben. Ihre Wahl wird den Verlauf des ganzen Spiels beeinflussen. Treffen Sie also eine sorgfältige Wahl. Sind Sie ganz sicher, dass Sie im Profi-Modus spielen wollen?",
	u"Sie haben sich für den Alter Hase-Modus entschieden. Na gut, wir haben Sie gewarnt. Machen Sie hinterher bloß nicht uns dafür verantwortlich, wenn Sie im Sarg nach Hause kommen. Ihre Wahl wird den Verlauf des ganzen Spiels beeinflussen. Treffen Sie also eine sorgfältige Wahl. Sind Sie ganz sicher, dass Sie im Alter Hase-Modus spielen wollen?",
	u"Sie haben sich für den WAHNSINNIG-Modus entschieden. WARNUNG: Beschweren Sie sich nicht, wenn Sie in kleinen Stücken zurückkommen ... Deidranna wird Sie in den Allerwertesten treten und das schmerzhaft. Ihre Wahl wird den Verlauf des ganzen Spiels beeinflussen. Treffen Sie also eine sorgfältige Wahl. Sind Sie ganz sicher, dass Sie im WAHNSINNIG-Modus spielen wollen?",
};

STR16 gzLateLocalizedString[] =
{
	u"%S Loadscreen-Daten nicht gefunden...",

	//1-5
	u"Der Roboter kann diesen Sektor nicht verlassen, wenn niemand die Fernbedienung benutzt.",

	u"Sie können den Zeitraffer jetzt nicht benutzen. Warten Sie das Feuerwerk ab!",
	u"%s will sich nicht bewegen.",
	u"%s hat nicht genug Energie, um die Position zu ändern.",
	u"%s hat kein Benzin mehr und steckt in %c%d fest.",

	//6-10 

	// the following two strings are combined with the strings below to report noises
	// heard above or below the merc
	u"oben",
	u"unten",

	//The following strings are used in autoresolve for autobandaging related feedback.
	u"Keiner der Söldner hat medizinische Fähigkeiten.",
	u"Sie haben kein Verbandszeug.",
	u"Sie haben nicht genug Verbandszeug, um alle zu verarzten.",
	u"Keiner der Söldner muss verbunden werden.",
	u"Söldner automatisch verbinden.",
	u"Alle Söldner verarztet.",

	//14-16
#ifdef JA2UB
	u"Tracona",
#else
	u"Arulco",
#endif
	u"(Dach)",
	u"Gesundheit: %d/%d",

	//17
	//In autoresolve if there were 5 mercs fighting 8 enemies the text would be "5 vs. 8" 
	//"vs." is the abbreviation of versus.
	u"%d gegen %d",

	//18-19
	u"%s ist voll!", //(ex "The ice cream truck is full")
	u"%s braucht nicht eine schnelle Erste Hilfe, sondern eine richtige medizinische Betreuung und/oder Erholung.",

	//20
	//Happens when you get shot in the legs, and you fall down.
	u"%s ist am Bein getroffen und hingefallen!",
	//Name can't speak right now.
	u"%s kann gerade nicht sprechen.",

	//22-24 plural versions
	u"%d grüne Milizen wurden zu Elitemilizen befördert.",
	u"%d grüne Milizen wurden zu regulären Milizen befördert.",
	u"%d reguläre Milizen wurden zu Elitemilizen befördert.",

	//25 
	u"Schalter",

	//26
	//Name has gone psycho -- when the game forces the player into burstmode (certain unstable characters)
	u"%s dreht durch!",

	//27-28
	//Messages why a player can't time compress.
	u"Es ist momentan gefährlich den Zeitraffer zu betätigen, da Sie noch Söldner in Sektor %s haben.",
	u"Es ist gefährlich den Zeitraffer zu betätigen, wenn Sie noch Söldner in den von Monstern verseuchten Minen haben.",

	//29-31 singular versions
	u"1 grüne Miliz wurde zur Elitemiliz befördert.",
	u"1 grüne Miliz wurde zur regulären Miliz befördert.",
	u"1 reguläre Miliz wurde zur Elitemiliz befördert.",

	//32-34
	u"%s sagt überhaupt nichts.",
	u"Zur Oberfläche gehen?",
	u"(Trupp %d)",

	//35
	u"%s reparierte %ss %s", 

	//36
	u"BLOODCAT", 

	//37-38 "Name trips and falls" 
	u"%s stolpert und stürzt",
	u"Dieser Gegenstand kann von hier aus nicht aufgehoben werden.",

	//39 
	u"Keiner Ihrer übrigen Söldner ist in der Lage zu kämpfen. Die Miliz wird die Monster alleine bekämpfen",

	//40-43
	//%s is the name of merc.
	u"%s hat keinen Erste-Hilfe-Kasten mehr!",
	u"%s hat nicht das geringste Talent, jemanden zu verarzten!",
	u"%s hat keinen Werkzeugkasten mehr!",
	u"%s ist absolut unfähig dazu, irgendetwas zu reparieren!",

	//44
	u"Repar. Zeit",
	u"%s kann diese Person nicht sehen.", 

	//46-48
	u"%ss Gewehrlauf-Verlängerung fällt ab!",
	u"Es sind nicht mehr als %d Miliz-Ausbilder in diesem Sektor erlaubt.",
	u"Sind Sie sicher?", // 

	//49-50
	u"Zeitraffer", //time compression
	u"Der Fahrzeugtank ist jetzt voll.",

	//51-52 Fast help text in mapscreen.
	u"Zeitraffer fortsetzen (|S|p|a|c|e)",
	u"Zeitraffer anhalten (|E|s|c)",

	//53-54 "Magic has unjammed the Glock 18" or "Magic has unjammed Raven's H&K G11" 
	u"%s hat die Ladehemmung der %s behoben",
	u"%s hat die Ladehemmung von %ss %s behoben",

	//55
	u"Die Zeit kann nicht komprimiert werden, während das Sektorinventar eingesehen wird.",

	u"Die Jagged Alliance 2 v1.13 PLAY CD wurde nicht gefunden. Das Programm wird jetzt beendet.",

	//L"Im Sektor sind Feinde entdeckt worden",		//STR_DETECTED_SIMULTANEOUS_ARRIVAL

	u"Die Gegenstände wurden erfolgreich miteinander kombiniert.",

	//58
	//Displayed with the version information when cheats are enabled.
	u"Aktueller/Max. Fortschritt: %d%%/%d%%",

	//59
	u"John und Mary eskortieren?",

	u"Schalter aktiviert.",

	u"%s's Rüstungsverstärkung wurde zertrümmert!",
	u"%s feuert %d Schüsse mehr als beabsichtigt!",
	u"%s feuert einen Schuss mehr als beabsichtigt!",

	u"Sie müssen zuerst das Gegenstandsbeschreibungsfenster schließen!",

	u"Zeitraffer kann nicht betätigt werden - Feindliche Zivilisten/Bloodcats sind im Sektor.", // 65
};

STR16 gzCWStrings[] = 
{
	u"Verstärkung aus benachbarten Sektoren nach %s rufen?",
};

// WANNE: Tooltips
STR16 gzTooltipStrings[] =
{
	// Debug info
	u"%s|Ort: %d\n",
	u"%s|Helligkeit: %d / %d\n",
	u"%s|Entfernung zum |Ziel: %d\n",
	u"%s|I|D: %d\n",
	u"%s|Befehle: %d\n",
	u"%s|Gesinnung: %d\n",
	u"%s|Aktuelle |A|Ps: %d\n",
	u"%s|Aktuelle |Gesundheit: %d\n",
	u"%s|Aktueller |Atem: %d\n",
	u"%s|Aktuelle |Moral: %d\n",
	u"%s|Aktueller |Schock: %d\n",
	u"%s|Aktuelle |S|perrfeuer P.: %d\n",
	// Full info
	u"%s|Helm: %s\n",
	u"%s|Weste: %s\n",
	u"%s|Hose: %s\n",
	// Limited, Basic
	u"|Rüstung: ",
	u"Helm",
	u"Weste",
	u"Hose",
	u"getragen",
	u"keine Rüstung",
	u"%s|N|V|G: %s\n",
	u"kein NVG",
	u"%s|Gasmaske: %s\n",
	u"keine Gasmaske",
	u"%s|Kopf |Position |1: %s\n",
	u"%s|Kopf |Position |2: %s\n",
	u"\n(im Rucksack) ",
	u"%s|Waffe: %s ",
	u"keine Waffe",
	u"Pistole",
	u"SMG",
	u"Gewehr",
	u"MG",
	u"Schrotflinte",
	u"Messer",
	u"Schwere Waffe",
	u"kein Helm",
	u"keine Weste",
	u"keine Hose",
	u"|Rüstung: %s\n", 
	 // Added - SANDRO
	u"%s|Fertigkeit 1: %s\n",
	u"%s|Fertigkeit 2: %s\n", 
	u"%s|Fertigkeit 3: %s\n",
    // Additional suppression effects - sevenfm
    u"%s|A|Ps verloren aufgrund von |U|nterdrückung: %d\n",
    u"%s|Unterdrückungs-|Toleranz: %d\n",
    u"%s|Effektive |S|chock |Stufe: %d\n",
    u"%s|K|I |Moral: %d\n",
};

STR16 New113Message[] =
{
	u"Sturm startet.",
	u"Sturm endet.",
	u"Regen startet.",
	u"Regen endet.",
	u"Vorsicht vor Scharfschützen...",
	u"Unterdrückungsfeuer!",	
	u"BRST",
	u"AUTO",
	u"GL",
	u"GL BRST",
	u"GL AUTO",
	u"UB",
	u"UBRST",
	u"UAUTO",
	u"BAYONET",
	u"Scharfschütze!",
	u"Geld kann nicht aufgeteilt werden, weil ein Gegenstand am Cursor ist.",
	u"Ankunft der neuen Söldner wurde in den Sektor %s verlegt, weil der geplante Sektor %s von Feinden belagert ist.",
	u"Gegenstand gelöscht.",
	u"Alle Gegenstände dieses Typs gelöscht.",
	u"Gegenstand verkauft.",
	u"Alle Gegenstände dieses Typs verkauft.",
	u"Überprüfen Sie die Sichtgeräte Ihrer Söldner!",
	// Real Time Mode messages
	u"Sie sind bereits im Kampfmodus",
	u"Keine Gegner in Sicht",
	u"Echtzeit-Schleichmodus AUS",
	u"Echtzeit-Schleichmodus AN",
	//L"Gegner gesichtet! (Ctrl + x für Rundenmodus)",
	u"Gegner gesichtet!",	// this should be enough - SANDRO
	//////////////////////////////////////////////////////////////////////////////////////
	// These added by SANDRO 
	u"%s hatte Erfolg beim Stehlen!",
	u"%s hatte nicht genug Aktionspunkte um alles zu stehlen.",
	u"Möchten Sie %s vor dem Bandagieren operativ behandeln? (Sie können etwa %i Lebenspunkte wiederherstellen.)",
	u"Möchten Sie %s operativ behandeln? (Sie können etwa %i Lebenspunkte wiederherstellen.)",
	u"Möchten Sie zuerst Operationen durchführen? (%i Patient(en))",
	u"Möchten Sie an diesem Patienten zuerst eine Operation durchführen?",
	u"Erste Hilfe automatisch mit entsprechender operativer Behandlung durchführen oder ohne?",
	u"%s wurde erfolgreich operiert.",
	u"%s ist am Torso getroffen und verliert einen Punkt maximaler Gesundheit!",
	u"%s ist am Torso getroffen und verliert %d Punkte maximaler Gesundheit!",
	u"%s is blinded by the blast!",	// TODO.Translate
	u"%s hat einen Punkt an %s wiedergewonnen.",
	u"%s hat %d Punkte an %s wiedergewonnen.",
	u"Ihre Späher-Fertigkeit hat Sie davor bewahrt, vom Gegner in einen Hinterhalt gelockt zu werden.",
	u"Dank Ihrer Späher-Fertigkeit haben Sie erfolgreich ein Rudel Bloodcats umgangen.",
	u"%s wurde in die Leiste getroffen und windet sich in Schmerzen!",
	//////////////////////////////////////////////////////////////////////////////////////
	u"Warning: enemy corpse found!!!",
	u"%s [%d rnds]\n%s %1.1f %s",
	u"Zu wenig APs! Es werden %d APs benötigt, Sie haben aber nur %d APs.",
	u"Tipp: %s",
	u"Spieler Stärke: %d - Gegner Stärke: %6.0f",		// Surrender values to be printed, if DISPLAY_SURRENDER_VALUES = TRUE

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

STR16 New113HAMMessage[] = 
{
	// 0 - 5
	u"%s zittert vor Angst!",
	u"%s ist festgenagelt!",
	u"%s feuert mehr Schüsse als beabsichtigt!",
	u"Sie können keine Miliz in diesem Sektor ausbilden.",
	u"Miliz hebt %s auf.",
	u"Wenn Feinde im Sektor sind können Sie keine Miliz ausbilden!",
	// 6 - 10
	u"%s hat nicht genug Führungsqualität um Milizen auszubilden.",	
	u"Pro Sektor sind nicht mehr als %d Milizausbilder erlaubt.",	
	u"Kein Platz für mobile Milizen in oder rund um %s!",
	u"Sie benötigen %d Stadtmilizen in jedem von %ss befreiten Sektoren bevor Sie hier mobile Milizen ausbilden können.",
	u"Anlage nicht nutzbar wenn Feinde in der Gegend sind!",
	// 11 - 15
	u"%s hat nicht genügend Weisheit um diese Anlage betreiben zu können.",
	u"%s ist schon voll besetzt.",
	u"Diese Anlage zu betreiben kostet $%d pro Stunde. Weitermachen?",
	u"Sie haben nicht genug Geld um alle heutigen Betriebskosten zu zahlen. $%d wurden bezahlt, $%d fehlen noch. Die Einwohner sind nicht erfreut.",
	u"Sie haben nicht genug Geld um alle heutigen Betriebskosten zu zahlen. Es stehen $%d aus. Die Einwohner sind nicht erfreut.",
	// 16 - 20
	u"Sie haben eine ausstehende Forderung von $%d für Betriebskosen und kein Geld um zu bezahlen!",
	u"Sie haben eine ausstehende Forderung von $%d für Betriebskosen. Dieser Anlage können Sie keinen Söldner zuweisen bis Sie Ihre gesamten Schulden beglichen haben.",
	u"Sie haben eine ausstehende Forderung von $%d für Betriebskosen. Möchten Sie diese Schuld begleichen?",
	u"Nicht möglich in diesem Sektor",
	u"Tagesausgaben",
	// 21 - 25
	u"Nicht genug Geld für alle angeworbenen Milzen! %d Milzen wurden entlassen und sind heimgekehrt.",
	u"Um sich den Status eines Gegenstandes während des Kampfes anzuschauen, müssen Sie den Gegenstand vorher aufheben.", // HAM 5
	u"Um einen Gegenstand an einen anderen anbringen zu können, müssen Sie beide Gegenstände vorher aufheben.", // HAM 5
	u"Um zwei Gegenstände miteinander zu verbinden, müssen Sie beide Gegenstände vorher aufheben.", // HAM 5
};

// HEADROCK HAM 5: Text dealing exclusively with Item Transformations.
STR16 gzTransformationMessage[] = 
{
	u"Keine Umgestaltungsmöglichkeit vorhanden",
	u"%s wurde in mehrere Teile umgewandelt.",
	u"%s wurde in mehrere Teile umgewandelt. Prüfen Sie %s's Inventar für die daraus entstandenen Teile.",
	u"Aufgrund des fehlendes Platzes im Inventar nach der Umgestaltung wurden einige von %s's Gegenstände auf den Boden abgelegt.",
	u"%s wurde in mehrere Teile umgewandelt. Durch den Platzmangel im Inventar hat %s ein paar Gegenstände auf den Boden abgelegt.",
	u"Möchsten Sie alle %d Gegenstände im Stapel umwandeln? (Um nur einen Gegenstand umzuwandeln, entferenen Sie diesen zuerst vom Stapel)",
	// 6 - 10
	u"Aufteilen des Kisteninhaltes ins Inventar",
	u"Aufteilen in %d-Schuss Magazine",
	u"%s wurde aufgeteilt in %d Magazine, wobei jedes davon %d Schuss enthält.",
	u"%s wurde aufgeteilt in %s's Inventar.",
	u"Es ist nicht genügend Platz in %s's Inventar um die Magazine dieses Kalibers abzulegen!",
};

// WANNE: These are the email texts Speck sends when one of the 4 new 1.13 MERC mercs have levelled up
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16	New113MERCMercMailTexts[] =
{
	// Gaston: Text from Line 39 in Email.edt
	u"Hiermit geben wir zur Kenntnis, dass aufgrund von Gastons guten Leistungen in der Vergangenheit sein Sold erhöht wurde. Ich persönlich bin darüber nicht überrascht. ± ± Speck T. Kline ± ",
	// Stogie: Text from Line 43 in Email.edt
	u"Bitte nehmen Sie zur Kenntnis, dass Stogies Bezüge für seine geleisteten Dienste mit sofortiger Wirkung erhöht werden in Anpassung an seine verbesserten Fähigkeiten. ± ± Speck T. Kline ± ", 
	// Tex: Text from Line 45 in Email.edt
	u"Bitte nehmen Sie zur Kenntnis, dass Tex aufgrund seiner Erfahrung Anspruch auf eine angemessenere Entlohnung hat. Seine Bezüge werden daher ab sofort seinem Wert entsprechend erhöht. ± ± Speck T. Kline ± ",
	// Biggins: Text from Line 49 in Email.edt
	u"Zur Kenntnisnahme. Aufgrund seiner verbesserten Leistungen wurden Colonel Biggins' Dienstbezüge erhöht. ± ± Speck T. Kline ± ",
};

// WANNE: This is email text (each 2 line), when we left a message on AIM and now the merc is back
STR16	New113AIMMercMailTexts[] =
{
	// Monk
	u"Weitergeleitet von AIM-Server: Nachricht von Victor Kolesnikov",
	u"Vielen Dank für Nachricht auf Anrufbeantworter. Nun stehe ich zur Verfügung. ± ± Allerdings bin ich wählerisch mit meine Komamandanten. Ich werde mich noch über Sie erkundigen.± ± V.K. ±",

	// Brain
	u"Weitergeleitet von AIM-Server: Nachricht von Janno Allik",
	u"Jetzt wäre ich bereit für einen Auftrag. Sie wissen schon, alles zu seiner Zeit. ± ± Janno Allik ±",

	// Scream
	u"Weitergeleitet von AIM-Server: Nachricht von Lennart Vilde",
	u"Vielen Dank für Ihre Kontaktaufnahme. Sagen Sie mir Bescheid, wenn die nächste Party steigen kann. Ab sofort erreichen Sie mich über die AIM page. ± ± Lennart Vilde.",

	// Henning
	u"Weitergeleitet von AIM-Server: Nachricht von Henning von Branitz",
	u"Ihre Nachricht hat mich erreicht, vielen Dank. Falls Sie mich engagieren möchten, kontaktieren Sie mich über die AIM Website. ± ± Bis die Tage! ± ± Henning von Branitz ±",

	// Luc
	u"Weitergeleitet von AIM-Server: Nachricht von Luc Fabre",
	u"Ich habe Ihre Nachricht erhalten, merci. Zur Zeit könnte ich gerne einen Auftrag annehmen. Sie wissen ja, wo Sie mich erreichen. ± ± Sicher hören wir bald von einander. ±",

	// Laura
	u"Weitergeleitet von AIM-Server: Nachricht von Dr. Laura Colin",
	u"Ich grüße Sie! Schön, dass Sie mir eine Nachricht hinterlassen haben. Es hörte sich interessant an. ± ± Wenn Sie wieder bei AIM vorbeischauen, würde ich mich freuen, von Ihnen zu hören. ± ± Noch viel Erfolg! ± ± Dr. Laura Colin ±",

	// Grace
	u"Weitergeleitet von AIM-Server: Nachricht von Graziella Girelli",
	u"Sie wollten mich kontaktieren, aber ich war leider nicht zu erreichen.± ± Ein Familientreffen. Sie kennen das ja sicher... Jetzt hab' ich erst mal wieder genug von Familie.± ± Jedenfalls freue ich mich, wenn Sie sich auf der AIM Site mit mir in Verbindung setzen. Ciao! ±",

	// Rudolf
	u"Weitergeleitet von AIM-Server: Nachricht von Rudolf Steiger",
	u"Wissen Sie eigentlich, wieviel Anrufe ich jeden Tag kriege? Jeder Pisser meint, er müsste hier anrufen.  ± ± Aber gut, ich bin jetzt wieder da. Falls Sie einen interessanten Auftrag haben. ±",

	// WANNE: Generic mail, for additional merc made by modders, index >= 178
	u"Weitergeleitet von AIM-Server: Nachricht über Söldner Verfügbarkeit",
	u"Ich habe Ihre Nachricht erhalten und warte auf Ihren Rückruf. ±",
};

// WANNE: These are the missing skills from the impass.edt file
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16 MissingIMPSkillsDescriptions[] =
{
	// Sniper	
	u"Scharfschütze: Sie haben Augen wie ein Falke. Dadurch können sie sogar auf die Flügel einer Fliege aus hunderten von Metern schießen! ± ",
	// Camouflage	
	u"Tarnung: Neben Ihnen schauen sogar Büsche synthetisch aus. ± ",	
	// Ranger
	u"Jäger: Sie haben eine bemerkenswerte Affinität zu schwer passierbarem Gelände und Ihre unermüdlichen Beine tragen Sie im Handumdrehen über Stock und Stein. ± ",	
	// Gunslinger
	u"Revolverheld: Sie beweisen enormes Talent im Umgang mit Pistolen und Revolvern aller Art. John Wayne lässt grüßen. ± ",
	// Squadleader
	u"Zugführer: Ihre Rhetorik hat uns ganz schön beeindruckt und Ihre generelle Erscheinung motiviert einfach. In Ihrer Nähe kann eigentlich nichts schiefgehen. ± ",
	// Technician
	u"Ingenieur: Sie können mit Hufeisen und altem Garn so gut wie alles reparieren, MacGyver würde vor Neid erblassen. ± ",
	// Doctor
	u"Arzt: Ärzte wie Sie braucht das Land! Sie können Kranke heilen wie ein junger Jesus. ± ",
	// Athletics
	u"Läufer: So schnell und ausdauernd wie Sie rennen, möchte ich annehmen, Sie sind mit dem Wort Marathon vertraut. Einholen wird Sie bestimmt keiner. ± ",
	// Bodybuilding
	u"Kraftsportler: Arnie? Was für ein Weichei! Sie könnten ihn selbst mit einer gebrochenen Hand zu Boden befördern. ± ",
	// Demolitions
	u"Sprengmeister: Nutzen Sie Ihre Begeisterung für alles, was mit mehrfacher Schallgeschwindigkeit expandiert um sich im Training mit Granaten und Sprengstoffen hervorzutun. ± ",
	// Scouting
	u"Aufklärer: Sie sind über die Maßen aufmerksam, haben ein sehr reges Auge und einen nimmermüden Geist. ± ",
	// Covert ops
	u"Geheimagent: Neben Ihnen schaut 007 wie der reinste Amateur aus! ± ",
	// Radio Operator
	u"Radio Operator: Your usage of communication devices broaden your team's tactical and strategic skills. ± ",	// TOO.Translate
};

STR16 NewInvMessage[] = 
{
	u"Rucksack kann zur Zeit nicht aufgehoben werden",
	u"Kein Platz zum Ablegen des Rucksacks",
	u"Rucksack nicht gefunden",
	u"Reißverschluss funktioniert nur im Kampf",
	u"Bewegung nicht möglich, während Reißverschluss des Rucksacks offen ist",
	u"Sind Sie sicher, dass Sie alle Gegenstände im Sektor verkaufen wollen?",
	u"Sind Sie sicher, dass Sie alle Gegenstände im Sektor löschen wollen?",
	u"Kann nicht beim Tragen eines Rucksacks klettern",
	u"All backpacks dropped",	// TODO.Translate
	u"All owned backpacks picked up",
};

// WANNE - MP: Multiplayer messages
STR16 MPServerMessage[] =
{
	// 0
	u"Initialisiere RakNet Server...",
	u"Server gestartet, warte auf Client-Verbindungen...",
	u"Sie müssen sich nun als Client durch drücken von '2' mit dem Server verbinden.",
	u"Server läuft bereits.",
	u"Starten des Servers ist fehlgeschlagen. Abbruch.",
	// 5	
	u"%d/%d Clients sind bereit für Echtzeitmodus.",
	u"Verbindung zum Server ist unterbrochen, wird heruntergefahren.",
	u"Server läuft nicht.",
	u"Clients sind noch am laden, bitte warten...",
	u"Sie können die Absprungzone nicht ändern, wenn der Server bereits gestartet wurde.",
	// 10
	u"Datei '%S' gesendet - 100/100",
	u"Alle Dateien wurden an '%S' gesendet.",
	u"Starte mit dem versenden der Dateien an '%S'.",
	u"Verwenden Sie die Anzeige für die Absprungzone wenn Sie den Startsektor ändern möchten. Änderungen sind nur möglich, bevor Sie auf 'Starte Spiel' geklickt haben.",
};

STR16 MPClientMessage[] =
{
	// 0
	u"Initialisiere RakNet Client...",
	u"Verbinde zur ausgewählten Server-IP...",
	u"Erhalte Spieleinstellungen:",
	u"Sie sind bereits verbunden.",
	u"Sie verbinden sich bereits...",
	// 5
	u"Client #%d - '%S' hat '%s' angeheuert.",
	u"Client #%d - '%S' hat einen weiteren Söldner angeheuert.",
	u"Sie sind bereit - Gesamt bereit = %d/%d",
	u"Sie sind nicht mehr bereit - Gesamt bereit = %d/%d",
	u"Starte Gefecht...",
	// 10
	u"Client #%d - '%S' ist bereit - Gesamt bereit = %d/%d",
	u"Client #%d - '%S' ist nicht mehr bereit - Gesamt bereit = %d/%d",
	u"Sie sind bereit. Warte auf die anderen Clients... Drücken Sie 'OK' wenn Sie doch noch nicht bereit sind.",
	u"Lass uns das Gefecht beginnen!",
	u"Ein Client muss laufen, um das Spiel beginnen zu können.",		//LOOTF - Hintergrund? Wenn kein Client aktiv ist, gibt es doch auch niemanden, der eine Aufforderung zum Spielstart setzt? oO
	// 15
	u"Spiel kann nicht gestartet werden. Es sind noch keine Söldner angeheuert.",
	u"Erwarte Freigabe vom Server für den Laptop...",
	u"Unterbrochen",
	u"Unterbrechung beendet",
	u"Maus-Raster-Koordinaten:",
	// 20
	u"X: %d, Y: %d",
	u"Raster-Nummer: %d",
	u"Aktion kann nur der Server durchführen.",
	u"Wähle exklusive Server-Aktion:  ('1' - Laptop freischalten/anheuern)  ('2' - Gefecht starten/Sektor laden)  ('3' - Interface freischalten )  ('4' - Söldner Platzierung abschließen) ",
	u"Sektor=%s, Max. Clients=%d, Teamgröße=%d, Spieltyp=%d, Gleiche Söldner=%d, Schaden-Mult.=%f, Rundenzeitbeschr.=%d, Seks/Tik=%d, Kein Bobby Ray=%d, Keine Aim/Merc-Ausrüstung=%d, Keine Moral=%d, Testen=%d",		//LOOTF - Was ist Seks/Tik? Lol. Sextick. Finde gut. Englisch = Secs/Tic, aber das sagt mir auch nix.
	// 25
	u"Testmodus und Cheat-Funktion mit '9' ist freigeschaltet.",
	u"Neue Verbindung: Client #%d - '%S'.",
	u"Team: %d.",
	u"'%s' (Client #%d - '%S') wurde getötet von '%s' (Client #%d - '%S')",
	u"Werfe Client #%d - '%S' aus dem Spiel.",
	// 30
	u"Starte neuen Spielzug für gewählten Client. #1: %S, #2: %S, #3: %S, #4: %S",
	u"Starte Spielzug für Client #%d",
	u"Anfrage auf Echtzeit-Modus...",
	u"In Echtzeit-Modus gewechselt.",
	u"Fehler: Es ist ein Fehler beim Zurückwechseln in den Echtzeit-Modus aufgetreten",
	// 35
	u"Laptop freischalten um Söldner anzuheuern? (Sind alle Clients bereits verbunden?)",
	u"Server hat den Laptop freigeschaltet. Söldner anheuern!",
	u"Unterbrechung.",
	u"Sie können die Absprungzone nicht ändern, wenn Sie nur der Client und nicht zusätzlich der Server sind.",
	u"Sie haben das Angebot zur Kampfaufgabe abgelehnt.",
	// 40
	u"Alle Ihre Söldner wurden getötet!",
	u"Überwachungsmodus wurde eingeschaltet.",
	u"Sie wurden besiegt!",
	u"Auf Dächer klettern ist in einem Mehrspieler-Spiel nicht erlaubt.",
	u"Sie haben '%s' angeheuert.",
	// 45
	u"Sie können den Sektor nicht ändern, wenn bereits Einkäufe begonnen haben",
	u"Sektor gewechselt zu '%s'",
	u"Verbindung zu Client '%s' abgebrochen, entferne Client vom Spiel.",
	u"Ihre Verbindung zum Spiel wurde unterbrochen, gehe zurück zum Hauptmenü.",
	u"Verbindung fehlgeschlagen. Wiederholung des Verbindungsaufbaus in 5 Sekunden. %i Versuche übrig...",
	//50
	u"Verbindung fehlgeschlagen, Abbruch...",
	u"Sie können das Spiel nicht beginnen, solange sich noch kein weiterer Spieler verbunden hat.",
	u"%s : %s",
	u"Sende an alle",
	u"Nur Verbündete",
	// 55
	u"Spielbeitritt nicht möglich. Das Spiel ist bereits gestartet.",
	u"%s (Team): %s",
	u"#%i - '%s'",
	u"%S - 100/100",
	u"%S - %i/100",
	// 60
	u"Alle Dateien vom Server erhalten.",
	u"'%S' hat alle Dateien vom Server heruntergeladen.",
	u"'%S' startet mit dem Download der Dateien.",
	u"Starten des Spiels ist nicht möglich solange die Clients noch nicht alle Dateien erhalten haben.",
	u"Dieser Server erfordert, dass sie modifizierte Dateien für das Spiel herunterladen. Möchten Sie fortfahren?",
	// 65
	u"Drücken Sie 'Bereit' um in den taktischen Bildschirm zu gelangen.",
	u"Kann keine Verbindung herstellen, weil Ihre Version %S unterschiedlich zur Server Version %S ist.",
	u"Sie haben einen gegnerischen Soldaten getötet.",
	u"Spiel kann nicht gestartet werden, weil es keine unterschiedlichen Teams gibt.",
	u"Die Spieleinstellungen erfordern Neues Inventar (NIV), aber NIV ist aufgrund der Spielauflösung nicht verwendbar.",
	// 70
	u"Kann erhaltene Datei '%S' nicht speichern",
	u"%s's Sprengstoff wurde von %s entschärft",
	u"Sie haben verloren. Was für eine Schande",	// All over red rover
	u"Überwachungsmodus wurde ausgeschaltet",
	u"Wählen Sie den Client, der gekickt werden soll. #1: <Abbruch>, #2: %S, #3: %S, #4: %S",
	// 75
	u"Team %s wurde vernichtet",
	u"Client konnte nicht gestartet werden. Beendigung.",
	u"Client Verbindung aufgelöst und heruntergefahren.",
	u"Client läuft nicht.",
	u"INFO: Falls das Spiel hängen bleibt (die Statusanzeige beim Gegnerischen Zug bewegt sich nicht), informieren Sie den Server, dass dieser ALT + E drücken soll, um Ihnen den Spielzug wieder zu geben!",
	// 80
	u"Gegnerischer Spielzug - %d übrig",
};

STR16 gszMPEdgesText[] =
{
	u"N",
	u"O",
	u"S",
	u"W",
	u"M",	// "C"enter
};

STR16 gszMPTeamNames[] =
{
	u"Foxtrot",
	u"Bravo",
	u"Delta",
	u"Charlie",
	u"n.a.",		// Acronym of Not Applicable
};

STR16 gszMPMapscreenText[] =
{
	u"Spieltyp: ",
	u"Spieler: ",
	u"Teamgröße: ",
	u"Sie können die Startpositionen nicht mehr ändern, sobald der Laptop freigeschaltet ist.",
	u"Sie können die Teams nicht mehr ändern, sobald der Laptop freigeschaltet ist.",
	u"Zuf. Söldner: ",
	u"J",
	u"Schwierigkeit:",
	u"Server Version:",
};

STR16 gzMPSScreenText[] =
{
	u"Kampfstatistik",
	u"Weiter",
	u"Abbrechen",
	u"Spieler",
	u"Tötungen",
	u"Tote",
	u"Gegnerische Armee",
	u"Treffer",
	u"Fehlschüsse",
	u"Treffgenauigkeit",
	u"Schaden verursacht",
	u"Schaden erhalten",
	u"Bitte warten Sie bis der Server auf 'Weiter' geklickt hat."
};

STR16 gzMPCScreenText[] =
{
	u"Abbrechen",
	u"Verbindungsaufbau zum Server",
	u"Erhalte Server Einstellungen",
	u"Herunterladen von Dateien",
	u"Drücke 'ESC' zum Verlassen oder 'Y' zum Chatten",
	u"Drücke 'ESC' zum Verlassen",
	u"Fertig"
};

STR16 gzMPChatToggleText[] =
{
	u"Sende an alle",
	u"Sende nur an Verbündete",
};

STR16 gzMPChatboxText[] =
{
	u"Mehrspieler Chat",
	u"Senden mit 'ENTER', Abbrechen mit 'ESC'",
};

// Following strings added - SANDRO
// Translated by Scheinworld
STR16 pSkillTraitBeginIMPStrings[] =
{
	// For old traits
	u"Auf der nächsten Seite können Sie Ihre Fertigkeiten entsprechend Ihrer Spezialisierung als Söldner festlegen. Es können nicht mehr als zwei verschiedene Fertigkeiten oder eine Expertenfertigkeit gewählt werden.",
	u"Sie können auch nur eine oder gar keine Fertigkeit auswählen. Sie erhalten dafür einen Bonus zu Ihren Attributpunkten als Gegenleistung. Beachten Sie, dass die Fertigkeiten 'Elektronik', 'Beidhändig geschickt' und 'Getarnt' keine Experten-Spezialisierung erhalten.",
	// For new major/minor traits
	u"Auf der nächsten Seite können Sie Ihre Fertigkeiten entsprechend Ihrer Spezialisierung festlegen. Auf der ersten Seite können Sie bis zu %d Hauptfertigkeiten auswählen, die Ihre Rolle in einem Team repräsentieren, während Sie auf der zweiten Seite eine Liste der möglichen Nebenfertigkeiten finden.",
	u"Es können nicht mehr als insgesamt %d Fertigkeiten gewählt werden. Wenn Sie keine Hauptfertigkeiten nutzen wollen, können Sie dafür %d Nebenfertigkeiten wählen. Selektieren Sie zwei Hauptfertigkeiten (oder eine Spezialisierung), ist/sind noch %d Nebenfertigkeit(en) wählbar.",
};

STR16 sgAttributeSelectionText[] =
{
	u"Bitte verteilen Sie nun Ihre Bonuspunkte auf die gewünschten Attribute. Der Wert kann dabei nicht höher sein als",
	u"B.S.E. Eigenschaften und Fähigkeiten.",
	u"Bonus Pkt.:",
	u"Anfangs-Level",
	// New strings for new traits - SANDRO
	u"Im nächsten Schritt können Sie Ihre Attribute und Fähigkeiten festlegen. Attribute sind Gesundheit, Geschicklichkeit, Beweglichkeit, Stärke und Weisheit. Sie können nicht weniger als %d Punkte verteilen.",
	u"Der Rest sind Ihre Fähigkeiten, die Sie auch auf 0 setzen können.",
	u"Beachten Sie, dass bestimmte Attribute auf spezifische Minimalwerte gesetzt werden, die den Voraussetzungen der Fertigkeiten entsprechen. Sie können diese Werte nicht weiter senken.",	
};

STR16 pCharacterTraitBeginIMPStrings[] =
{
	u"B.S.E. Charakter-Analyse",
	u"Die Charakter-Analyse ist der nächste Schritt bei der Erstellung Ihres Profils. Auf der nun folgenden Seite steht eine Vielzahl von Charaktereigenschaften zur Auswahl. Wir können uns vorstellen, dass Sie sich mit mehreren verbunden fühlen, entscheiden Sie sich daher bitte für die zutreffendste. ",
	u"Die zweite Seite dient der Erfassung Ihrer Unzulänglichkeiten, die Sie möglicherweise haben (wir glauben, dass jeder Mensch nur eine große Schwäche hat). Bitte seien Sie dabei ehrlich, damit potentielle Arbeitgeber über Ihr zukünftiges Einsatzfeld informiert werden können.",
};

STR16 gzIMPAttitudesText[]=
{
	u"Neutral",
	u"Freundlich",
	u"Einzelgänger",
	u"Optimist",
	u"Pessimist",
	u"Aggressiv",
	u"Arrogant",
	u"Bonze",
	u"Arschloch",
	u"Feigling",
	u"B.S.E. - Persönlichkeit",
};

STR16 gzIMPCharacterTraitText[]=
{
	u"Neutral",
	u"Umgänglich",		//LOOTF - alt. "Extrovertiert"
	u"Einzelgängerisch",
	u"Optimistisch",
	u"Selbstsicher",
	u"Lernbegeistert",
	u"Primitiv",
	u"Aggressiv",
	u"Phlegmatisch",
	u"Tollkühn",
	u"Pazifistisch",
	u"Sadistisch",
	u"Machohaft",		//LOOTF - alt. "Angeberisch"
	u"B.S.E. - Charakterzüge",
};

STR16 gzIMPColorChoosingText[] =
{
	u"Erscheinung und Äußeres",
	u"Hautfarbe",
	u"Bitte geben Sie Ihre Haar- und Hautfarbe, Ihre Statur, sowie Ihre bevorzugten Kleidungsfarben an.",
	u"Bitte geben Sie Ihre Haar- und Hautfarbe, sowie Ihre bevorzugten Kleidungsfarben an.",
	u"Eingeschaltet, wird ein Gewehr einhändig abgefeuert.",
	u"\n(Warnung: Sie werden eine Menge Stärke dafür benötigen.)",
};

STR16 sColorChoiceExplanationTexts[]=
{
	u"Haarfarbe",
	u"Hautfarbe",
	u"Hemdfarbe",
	u"Hosenfarbe",
	u"Normale Statur",
	u"Kräftige Statur",
};

STR16 gzIMPDisabilityTraitText[]=
{
	u"Keine Schwäche",
	u"Hitzeempfindlichkeit",
	u"Nervosität",
	u"Klaustrophobie",
	u"Nichtschwimmer",
	u"Angst vor Insekten",
	u"Vergesslichkeit",
	u"Psychopath",
	u"Schwerhörigkeit",
	u"Kurzsichtigkeit",
	u"Ihre größte Schwäche",
};

STR16 gzIMPDisabilityTraitEmailTextDeaf[] =
{
	u"Sie sind bestimmt froh, dass wir ihnen das hier nicht auf die Mailbox sprechen.",
	u"Sie haben entweder in ihrer Jugend zuviele Diskos besucht, oder zu viele Bombardierungen von nahem erlebt. Oder sie sind einfach alt. Ihr Team sollte jedenfalls Gebärdensprache lernen.",
};

STR16 gzIMPDisabilityTraitEmailTextShortSighted[] =
{
	u"Ohne ihre Brille sind sie aufgeschmissen.",
	u"Das passiert wenn man dauernd nur vor der Glotze rumhängt. Sie hätten mehr Karotten essen sollen. Schon mal einen Hasen mit Brille gesehen? Aha.",
};

// HEADROCK HAM 3.6: Error strings for assigning a merc to a facility
STR16 gzFacilityErrorMessage[]=
{
	u"%s hat nicht genug Kraft um diese Aufgabe zu erledigen.",
	u"%s ist nicht geschickt genug um diese Aufgabe zu erledigen.",
	u"%s ist nicht beweglich genug um diese Aufgabe zu erledigen.",
	u"%s hat keine ausreichende Gesundheit um diese Aufgabe zu erledigen.",
	u"%s mangelt es an ausreichender Weisheit um diese Aufgabe zu erledigen.",
	u"%s mangelt es an ausreichender Treffsicherheit um diese Aufgabe zu erledigen.",
	// 6 - 10
	u"%s hat nicht genug Medizinkenntnis um diese Aufgabe zu erledigen.",
	u"%s hat zu wenig technisches Verständnis um diese Aufgabe zu erledigen.",
	u"%s mangelt es an ausreichender Führungsqualität um diese Aufgabe zu erledigen.",
	u"%s hat nicht genug Sprengstoffkenntnis um diese Aufgabe zu erledigen.",
	u"%s mangelt es an ausreichender Erfahrung um diese Aufgabe zu erledigen.",
	// 11 - 15
	u"%s hat nicht genug Moral um diese Aufgabe zu erledigen.",
	u"%s ist zu erschöpft um diese Aufgabe zu erledigen.",
	u"Zu wenig Loyalität in %s. Die Einwohner lassen Sie diese Aufgabe nicht verrichten.",
	u"Es arbeiten bereits zu viele Personen in %s.",
	u"Zu viele Personen verrichten diese Aufgabe schon in %s.",
	// 16 - 20
	u"%s findet nichts mehr zum Reparieren.",
	u"%s verliert %s beim Arbeiten in %s.",
	u"%s hat ein paar %s verloren beim Arbeiten in der %s in %s !",
	u"%s wurde verletzt beim Arbeiten in Sektor %s und benötigt dringend medizinische Versorgung!",
	u"%s wurde verletzt beim Arbeiten in der %s in %s und benötigt dringend medizinische Versorgung!",
	// 21 - 25
	u"%s wurde verletzt beim Arbeiten in Sektor %s. Es scheint aber nichts Ernstes zu sein.",
	u"%s wurde verletzt beim Arbeiten in der %s in %s. Es scheint aber nichts Ernstes zu sein.",
	u"Die Einwohner von %s scheinen sich über die Anwesenheit von %s aufzuregen.",
	u"Die Einwohner von %s scheinen sich über die Arbeit von %s in der %s aufzuregen.",
	u"%ss Handeln im Sektor %s hat einen Loyalitätsverlust in der gesamten Region bewirkt!",
	// 26 - 30
	u"%ss Handeln in der %s in %s hat einen Loyalitätsverlust in der gesamten Region bewirkt!",
	u"%s ist betrunken.", // <--- This is a log message string.
	u"%s ist ernsthaft krank geworden in Sektor %s und wurde vom Dienst freigestellt.",
	u"%s ist ernsthaft krank geworden und kann keine seine Arbeiten in der %s in %s fortsetzen.",
	u"%s wurde verletzt in Sektor %s.", // <--- This is a log message string.
	// 31 - 35
	u"%s wurde ernsthaft im Sektor %s verletzt.", //<--- This is a log message string.
	u"There are currently prisoners here who are aware of %s's identity.", // TODO.Translate
	u"%s is currently well known as a mercenary snitch. Wait at least %d more hours.", // TODO.Translate


};

STR16 gzFacilityRiskResultStrings[]=
{
	u"Kraft",
	u"Beweglichkeit", 
	u"Geschicklichkeit",
	u"Weisheit", 
	u"Gesundheit",
	u"Treffsicherheit",
	// 5-10
	u"Führungsqualität",
	u"Technik",
	u"Medizin",
	u"Sprengstoffe",
};

STR16 gzFacilityAssignmentStrings[]=
{

	u"UMGEBUNG",
	u"Betrieb",
	u"Essen",
	u"Pause",
	u"Repariere Gegenstände",
	u"Repariere %s",
	u"Repariere Roboter",
	// 6-10
	u"Arzt",
	u"Patient",
	u"Üben Kraft",
	u"Üben Geschicklichkeit",
	u"Üben Beweglichkeit",
	u"Üben Gesundheit",
	// 11-15
	u"Üben Treffsicherheit",
	u"Üben Medizin",
	u"Üben Technik",
	u"Üben Führungsqualität",
	u"Üben Sprengstoff",
	// 16-20
	u"Rekrut Kraft",
	u"Rekrut Geschicklichkeit",
	u"Rekrut Beweglichkeit",
	u"Rekrut Gesundheit",
	u"Rekrut Treffsicherheit",
	// 21-25
	u"Rekrut Medizin",
	u"Rekrut Technik",
	u"Rekrut Führungsqualität.",
	u"Rekrut Sprengstoff",
	u"Trainer Kraft",
	// 26-30
	u"Trainer Geschicklichkeit",
	u"Trainer Beweglichkeit",
	u"Trainer Gesundheit",
	u"Trainer Treffsicherheit",
	u"Trainer Medizin",
	// 30-35
	u"Trainer Technik",
	u"Trainer Führungsqualität",
	u"Trainer Sprengstoff",
	u"Gefangene verhören",	// added by Flugente
	u"Undercover Snitch",	// TODO.Translate
	// 36-40
	u"Spread Propaganda",
	u"Spread Propaganda",	// spread propaganda (globally)
	u"Gather Rumours",
	u"Command Militia",	// militia movement orders
};

STR16 Additional113Text[]=
{
	u"Für die korrekte Arbeit im Fenster-Modus benötigt Jagged Alliance 2 v1.13 16-bit Farbmodus.", //Jagged Alliance 2 v1.13 windowed mode requires a color depth of 16bpp or less.
	u"Jagged Alliance 2 v1.13 Vollbildmodus kann nur in Desktop Auflösung (%d x %d) oder niedriger laufen.",
	u"Interner Fehler beim Auslesen der %s Slots des zu ladenden Spielstandes: Die Anzahl der Slots im Spielstand (%d) unterscheidet sich mit den definierten Slots in der Datei ja2_options.ini (%d)",
	// WANNE: Savegame slots validation against INI file
	u"Söldner (MAX_NUMBER_PLAYER_MERCS) / Fahrzeuge (MAX_NUMBER_PLAYER_VEHICLES)", 
	u"Gegner (MAX_NUMBER_ENEMIES_IN_TACTICAL)", 
	u"Monster (MAX_NUMBER_CREATURES_IN_TACTICAL)", 
	u"Miliz (MAX_NUMBER_MILITIA_IN_TACTICAL)", 
	u"Zivilisten (MAX_NUMBER_CIVS_IN_TACTICAL)",
};

// SANDRO - Taunts (here for now, xml for future, I hope)
STR16 sEnemyTauntsFireGun[]=
{
	u"Friss Blei!",
	u"Duck dich!",
	u"Komm und hol mich!",
	u"Du gehörst mir!",
	u"Stirb!",
	u"Zeit zu sterben.",
	u"Vorsicht, Kugel!",
	u"Komm her, du Mistkerl!",
	u"Rrraaaaaah!",
	u"Komm zu Papa.",
	u"Du kommst unter die Erde.",
	u"Du kommst hier nicht lebend raus!",
	u"Aufs Maul!",
	u"Du hättest daheim bleiben sollen!",
	u"Stirb doch!",
};

STR16 sEnemyTauntsFireLauncher[]=
{

	u"Wird Zeit den Ballermann aus dem Sack zu holen.",
	u"Überraschung.",
	u"Beenden wir das schmerzhaft.",
	u"Bitte lächeln!",
};

STR16 sEnemyTauntsThrow[]=
{
	u"Hier, fang!",
	u"Die ist für dich.",
	u"Spiel doch damit!",
	u"Hab da was fallen gelassen.",
	u"Hahaha.",
	u"Viel Spaß damit!",
	u"Hrrmmgh... uff!",
};

STR16 sEnemyTauntsChargeKnife[]=
{
	u"Ich hol mir deinen Skalp.",
	u"Komma her, du.",
	u"Zeig mir dein Innerstes.",
	u"Ich schneid dich in Streifen.",
	u"Hjaaaaah!",
};

STR16 sEnemyTauntsRunAway[]=
{
	u"Wir sitzen in der Scheiße! Raus hier!",
	u"Komm zur Armee, haben sie gesagt... Tze!",
	u"Aufklärung erfolgreich, Feind überlegen, weg hier!",
	u"Ohmeingottohmeingottohmeingott.",
	u"Ganze Kampfgruppe - Rückzug!",
	u"Rückzug! Alle Mann Rückzug!",
	u"Weg von hier, die machen uns platt!",

};

STR16 sEnemyTauntsSeekNoise[]=
{
	u"Ich hab da was gehört.",
	u"Wer ist da? Ist da einer?",
	u"Was war das eben?",
	u"Paul, bist du das? Alles in Ordnung?",

};

STR16 sEnemyTauntsAlert[]=
{
	u"Alarm! Feindkontakt!",
	u"Es geht los! Da sind sie!",
	u"Ich seh einen von ihnen hier drüben!",

};

STR16 sEnemyTauntsGotHit[]=
{
	u"Argh!",
	u"Hnngh!",
	u"Der saß...",
	u"Au! Du Penner!",
	u"Das wirst du bereuen!",
	u"Sanitäter!",
	u"Ich hab doch gar nichts gemacht!",
};

STR16 sEnemyTauntsNoticedMerc[]=
{
	u"Da'ffff...!",
	u"Oh mein Gott!",
	u"Heilige Scheiße!",
	u"Gegner!!!",
	u"Alarm! Alarm!",
	u"Hier ist einer!",
	u"Angriff!",
};


//////////////////////////////////////////////////////
// HEADROCK HAM 4: Begin new UDB texts and tooltips
//////////////////////////////////////////////////////
STR16 gzItemDescTabButtonText[] =
{
	u"Beschreibung",
	u"Allgemein",
	u"Erweitert",
};

STR16 gzItemDescTabButtonShortText[] =
{
	u"Bes.",
	u"Allg.",
	u"Erw.",
};

STR16 gzItemDescGenHeaders[] =
{
	u"Primär",
	u"Sekundär",
	u"AP Kosten",
	u"Feuerstoß/Autofeuer",
};

STR16 gzItemDescGenIndexes[] =
{
	u"Eigensch.",
	u"0",
	u"+/-",
	u"=",
};

STR16 gzUDBButtonTooltipText[]=
{
	u"|B|e|s|c|h|r|e|i|b|u|n|g:\n \nZeigt allgemeine Informationen über den Gegenstand.",
	u"|A|l|l|g|e|m|e|i|n|e |E|i|g|e|n|s|c|h|a|f|t|e|n:\n \nZeigt typische Daten über den Gegenstand.\n \nWaffen: Nochmals klicken um zweite Seite anzuzeigen.",
	u"|E|r|w|e|i|t|e|r|t|e |E|i|g|e|n|s|c|h|a|f|t|e|n:\n \nZeigt Vor-/Nachteile des Gegenstandes.",
};

STR16 gzUDBHeaderTooltipText[]=
{
	u"|P|r|i|m|ä|r|e |E|i|g|e|n|s|c|h|a|f|t|e|n:\n \nEigenschaften und Daten in Bezug auf die Gegenstandsklasse\n(Waffen / Rüstungen / usw.).",
	u"|S|e|k|u|n|d|ä|r|e |E|i|g|e|n|s|c|h|a|f|t|e|n:\n \nZusätzliche Eigenschaften des Gegenstands,\nund/oder mögliche sekundäre Fähigkeiten.",
	u"|A|P |K|o|s|t|e|n:\n \nDiverse AP Kosten in Bezug auf Abfeuern\noder Handhabung der Waffe.",
	u"|F|e|u|e|r|s|t|o|ß|/|A|u|t|o|f|e|u|e|r |E|i|g|e|n|s|c|h|a|f|t|e|n:\n \nMit dem Abfeuern dieser Waffe verbundene Daten für\nFeuerstoß-/Autofeuermodus.",
};

STR16 gzUDBGenIndexTooltipText[]=
{
	u"|E|i|g|e|n|s|c|h|a|f|t |S|y|m|b|o|l\n \nMaus-darüber um den Namen der Eigenschaft zu erfahren.",
	u"|G|r|u|n|d|w|e|r|t\n \nDer normale Wert des Gegenstandes ausschließlich aller\nVor-/Nachteile von Erweiterungen oder Munition.",
	u"|E|r|w|e|i|t|e|r|u|n|g|s|b|o|n|u|s\n \nVor-/Nachteile von Munition, Erweiterungen, \noder schlechtem Zustand des Gegenstandes.",
	u"|E|n|d|w|e|r|t\n \nDer endgültige Wert des Gegenstandes, einschließlich aller \nVor-/Nachteile von Erweiterungen oder Munition.",
};

STR16 gzUDBAdvIndexTooltipText[]=
{
	u"Eigenschaft Symbol (Maus-darüber zeigt den Namen).",
	u"Vor-/Nachteil wenn |s|t|e|h|e|n|d.",
	u"Vor-/Nachteil wenn |h|o|c|k|e|n|d.",
	u"Vor-/Nachteil wenn |l|i|e|g|e|n|d.",
	u"Gegebener Vor-/Nachteil",
};

STR16 szUDBGenWeaponsStatsTooltipText[]=
{
	u"|G|e|n|a|u|i|g|k|e|i|t",
	u"|S|c|h|a|d|e|n",
	u"|R|e|i|c|h|w|e|i|t|e",
	u"|H|a|n|d|h|a|b|u|n|g|s|p|r|o|b|l|e|m|a|t|i|k",
	u"|E|r|l|a|u|b|t|e |Z|i|e|l|s|t|u|f|e|n",
	u"|V|e|r|g|r|ö|ß|e|r|u|n|g|s|f|a|k|t|o|r",
	u"|P|r|o|j|e|k|t|i|o|n|s|f|a|k|t|o|r",
	u"|U|n|t|e|r|b|u|n|d|e|n|e|s M|ü|n|d|u|n|g|s|f|e|u|e|r",
	u"|L|a|u|t|s|t|ä|r|k|e",
	u"|Z|u|v|e|r|l|ä|s|s|i|g|k|e|i|t",
	u"|R|e|p|a|r|i|e|r|f|ä|h|i|g|k|e|i|t",
	u"|M|i|n|d|e|s|t |R|e|i|c|h|w|e|i|t|e |f|ü|r |Z|i|e|l|v|o|r|t|e|i|l",
	u"|T|r|e|f|f|e|r |M|o|d|i|f|i|k|a|t|o|r",	
	u"|A|P|s |f|ü|r |A|n|l|e|g|e|n",
	u"|A|P|s |f|ü|r |S|c|h|u|s|s",
	u"|A|P|s |f|ü|r |Fe|u|e|r|s|t|o|ß ",
	u"|A|P|s |f|ü|r |A|u|t|o|f|e|u|e|r",
	u"|A|P|s |f|ü|r |N|a|c|h|l|a|d|e|n",
	u"|A|P|s |f|ü|r |R|e|p|e|t|i|e|r|e|n",
	u"",	// No longer used!
	u"|G|e|s|a|m|t|e|r| |R|ü|c|k|s|t|o|ß",
	u"|A|u|t|o|f|e|u|e|r |p|r|o |5 |A|P|s",
	u"",
};

STR16 szUDBGenWeaponsStatsExplanationsTooltipText[]=
{
	u"\n \nBestimmt ob Kugeln, welche von dieser Waffe gefeuert werden, vom\nZiel abweichen.\n \nMaßstab: 0-100.\nHöher ist besser.",
	u"\n \nBestimmt den durchschnittlichen Schaden den von dieser Waffe gefeuerte Kugeln machen,\nbevor Berücksichtigung von Rüstung oder Rüstungsdurchdringen.\n \nHöher ist besser.",
	u"\n \nDie gößte Entfernung (in Felder) die von dieser Waffe gefeuerte Kugel\nzurücklegen, bevor sie zu Boden fallen.\n \nHöher ist besser.",
	u"\n \nBestimmt die Schwierigkeit für das Halten und Feuern der Waffe.\nEin höhere Wert resultiert in einer niedrigeren Trefferwahrscheinlichkeit.\n \nNiedriger ist besser.",
	u"\n \nDas ist die Anzahl von extra Ziellevel welche Sie erhalten,\nwenn Sie mit der Waffe zielen.\n \nJe weniger Ziellevel erlaubt sind desto mehr\nLevel erhalten Sie. Deshalb, weniger Level zu haben,\nmacht die Waffe schneller ohne an Genauigkeit\nzu verlieren.\n \nNiedriger ist besser.",
	u"\n \nWenn größer als 1.0, werden Zielfehler\nproportional zur Entfernung reduziert.\n \nZur Erinnernung hohe Zielfernrohrvergrößerungen sind schädlich wenn das Ziel zu nahe ist!\n \n Der Wert von 1.0 bedeutet kein Zielfernrohr wird benutzt.",
	u"\n \nReduziert Zielfehler proportional zur Entfernung.\n \nDieser Effekt wirkt bis zu einer gegebenen Entfernung,\ndann löst er sich langsam auf und verschwindet evtl. bei ausreichender Entfernung.\n \nHöher ist besser.",
	u"\n \nWenn diese Eigenschaft in Kraft ist, dann produziert die Waffe kein sichtbares Mündungsfeuer\nwenn abgefeuert.\n \nFeinde werden Sie nicht bloß beim Mündungsfeuer ausfindig machen können\n(aber Sie können Sie dennoch hören).",
	u"\n \nBestimmt die Entfernung (in Felder) der erzeugten Lautstärke,\nwenn die Waffe geschossen wird.\n \nFeinde innerhalb dieser Entfernung hören den Schuss, Feinde außerhalb nicht.\n \nNiedriger ist besser.",
	u"\n \nBestimmt, wie schnell sich diese Waffe bei Gebrauch abnutzt.\n \nHöher ist besser.",
	u"\n \nBestimmt, wie schwierig es ist, die Waffe\nzu reparieren und wer sie vollständig reparieren kann.\n \ngrün = Jeder kann sie reparieren.\n \ngelb = Nur Techniker und spezielle NPCs können\nsie über die Reparaturschwelle hinaus reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
	u"\n \nDie minimale Entfernung um einen Zielvorteil zu erhalten.",
	u"\n \nTreffermodifikator den eine Laservorrichtung gewährleistet.",	
	u"\n \nDie Anzahl von APs nötig um die Waffe anzulegen.\n \nSobald die Waffe angelegt ist, können Sie wiederholt feuern ohne diese Kosten erneut zu bezahlen.\n \nEine Waffe ist automatisch abgelegt wenn der Anwender irgendeine andere Aktivität ausübt,\nmit der Ausnahme von schießen oder ausrichten.\n \nNiedriger ist besser.",
	u"\n \nDie Anzahl von APs nötig um einen einzelnen Angriff mit dieser Waffe durchzuführen.\n \nFür Schusswaffen ist dies der Aufwand für einen Einzelschuss ohne extra Zielen.\n \nWenn das Symbol 'grau' erscheint sind Einzelschüsse nicht möglich.\n \nNiedriger ist besser.",
	u"\n \nDie Anzahl von APs die für einen Feuerstoß benötigt werden.\n \nDie Anzahl der Geschosse welche mit jedem Feuerstoß abgefeuert werden hängt von der Waffe selbst ab,\nund ist angedeutet bei der Anzahl der Kugeln neben dem Symbol.\n \nWenn das Symbol 'grau' erscheint ist ein Feuerstoss nicht möglich.\n \nNiedriger ist besser.",
	u"\n \nDie Anzahl von APs die für eine Autofeuer Salve von genau 3 Kugeln benötigt werden.\nWenn das Symbol 'grau' erscheint ist Autofeuer nicht möglich.\n \nNiedriger ist besser.",
	u"\n \nDie Anzahl von APs die für das Nachladen benötigt werden.\n \nNiedriger ist besser.",
	u"\n \nDie Anzahl von APs die für das repetieren der Waffe benötigt werden.\n \nNiedriger ist besser.",
	u"",	// No longer used!
	u"\n \nDie absolute Reichweite mit der sich das Mündungsfeuer\nausbreitet für jede Kugel die geschossen wird,\nwenn keine Gegenmaßnahme angewendet wird.\n \nNiedriger ist besser.", // HEADROCK HAM 5: Altered to reflect unified number.
	u"\n \nZeigt die Anzahl der Kugeln an, welche zu einer Autofeuer Salve für jeweils 5 investierte AP addiert werden.\n \nHöher ist besser.",
	u"\n \nBestimmt, wie schwierig es ist, die Waffe\nzu reparieren und wer sie vollständig reparieren kann.\n \ngrün = Jeder kann sie reparieren.\n \ngelb = Nur spezielle NPCs können\nsie über die Reparaturschwelle hinaus reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
};

STR16 szUDBGenArmorStatsTooltipText[]=
{
	u"|S|c|h|u|t|z |W|e|r|t",
	u"|F|l|ä|c|h|e|n|d|e|c|k|u|n|g",
	u"|Z|e|r|f|a|l|l |R|a|t|e",
	u"|R|e|p|a|r|i|e|r|f|ä|h|i|g|k|e|i|t",
};

STR16 szUDBGenArmorStatsExplanationsTooltipText[]=
{
	u"\n \nDiese grundlegende Rüstungseigenschaft bestimmt wie viel\nSchaden abgefangen wird.\nZur Erinnerung: Schutzdurchschlagende Angriffe und einige\nzufällige Faktoren können die Schadensreduzierung verändern.\n \nHöher ist besser.",
	u"\n \nBestimmt wie viel des geschützten\nKörperteils durch die Rüstung abgedeckt wird.\n \nWenn weniger als 100% verdeckt wird, haben Angriffe\neine gewisse Chance die Rüstung schlichtweg\nzu umgehen, und höchsten Schaden\nauf das verdeckte Körperteil auszuüben.\n \nHöher ist besser.",
	u"\n \nBestimmt wie schnell der Zustand der Rüstung abfällt,\nwenn sie getroffen wird, im Verhältnis zum\nSchaden durch einen Angriff.\n \nNiedriger ist besser.",
	u"\n \nBestimmt, wie schwierig es ist, die Rüstung\nzu reparieren und wer sie vollständig reparieren kann.\n \ngrün = Jeder kann sie reparieren.\n \ngelb = Nur Techniker und spezielle NPCs können\nsie über die Reparaturschwelle hinaus reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
	u"\n \nBestimmt, wie schwierig es ist, die Rüstung\nzu reparieren und wer sie vollständig reparieren kann.\n \ngrün = Jeder kann sie reparieren.\n \ngelb = Nur spezielle NPCs können\nsie über die Reparaturschwelle hinaus reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
};

STR16 szUDBGenAmmoStatsTooltipText[]=
{
	u"|R|ü|s|t|u|n|g|s|d|u|r|c|h|s|c|h|l|a|g",
	u"|K|u|g|e|l|s|t|u|r|z",
	u"|E|x|p|l|o|s|i|o|n |v|o|r |E|i|n|s|c|h|l|a|g",
	u"|T|e|m|p|e|r|a|t|u|r |M|o|d|i|f|i|k|a|t|o|r",
	u"|G|i|f|t|-|I|n|d|i|k|a|t|o|r",
	u"|S|c|h|m|u|t|z |M|o|d|i|f|i|k|a|t|o|r",
};

STR16 szUDBGenAmmoStatsExplanationsTooltipText[]=
{
	u"\n \nDas ist die Fähigkeit der Kugel, in die Rüstung\neines Ziels einzudringen.\n \nWenn der Wert kleiner als 1.0 ist, reduziert die Kugel \nverhältnismäßig den Schutz jeglicher Rüstung auf die sie eintrifft.\n \nIst der Wert grösser als 1.0, tritt die Kugel weniger tief in die Rüstung des Ziels ein.\n \nKleiner ist besser.",
	u"\n \nBestimmt eine verhältnismäßige Zunahme des Schadenspotentials,\nsobald die Kugel die Rüstung des Ziels\ndurchbricht und den Körper dahinter trifft.\n \nWerte über 1.0 erhöhen, Werte unter 1.0 reduzieren das Schadenspotential\nder durchbrochenen Kugel.\n \nHöher ist besser.",
	u"\n \nEin Multiplikator zum Schadenspotential der Kugel,\nder vor dem Treffen des Zieles angewandt wird.\n \nWerte über 1.0 erhöhen, Werte unter 1.0 reduzieren den Schaden.\n \nHöher ist besser.",
	u"\n \nProzentuale zusätzliche Hitze\ndurch diese Munitionsart.\n \nNiedriger ist besser.",
	u"\n \nGibt die Anzahl in Prozent an,\nob der eingetretene Schaden einer Kugel auch eine Vergiftung verursacht.",
	u"\n \nZusätzlicher Schmutz der entsteht durch diese Munition.\n \nNiedriger ist besser.",
};

STR16 szUDBGenExplosiveStatsTooltipText[]=
{
	u"|S|c|h|a|d|e|n",
	u"|B|e|t|ä|u|b|u|n|g|s|s|c|h|a|d|e|n",
	u"|E|x|p|l|o|d|i|e|r|t |b|e|i|m |A|u|f|p|r|a|l|l",		// HEADROCK HAM 5
	u"|R|a|d|i|u|s|-|D|r|u|c|k|w|e|l|l|e",
	u"|R|a|d|i|u|s|-|B|e|t|ä|u|b|u|n|g|s|s|c|h|a|d|e|n",
	u"|R|a|d|i|u|s|-|G|e|r|ä|u|s|c|h",
	u"|S|t|a|r|t|r|a|d|i|u|s|-|T|r|ä|n|e|n|g|a|s",
	u"|S|t|a|r|t|r|a|d|i|u|s|-|S|e|n|f|g|a|s",
	u"|S|t|a|r|t|r|a|d|i|u|s|-|L|i|c|h|t",
	u"|S|t|a|r|t|r|a|d|i|u|s|-|R|a|u|c|h",
	u"|S|t|a|r|t|r|a|d|i|u|s|-|F|e|u|e|r",
	u"|E|n|d|r|a|d|i|u|s|-|T|r|ä|n|e|n|g|a|s",
	u"|E|n|d|r|a|d|i|u|s|-|S|e|n|f|g|a|s",
	u"|E|n|d|r|a|d|i|u|s|-|L|i|c|h|t",
	u"|E|n|d|r|a|d|i|u|s|-|R|a|u|c|h",
	u"|E|n|d|r|a|d|i|u|s|-|F|e|u|e|r ",
	u"|Z|e|i|t|d|a|u|e|r",
	// HEADROCK HAM 5: Fragmentation
	u"|A|n|z|a|h|l |a|n |F|r|a|g|m|e|n|t|e|n",
	u"|S|c|h|a|d|e|n |p|r|o |F|r|a|g|m|e|n|t",
	u"|F|r|a|g|m|e|n|t |R|e|i|c|h|w|e|i|t|e",
	// HEADROCK HAM 5: End Fragmentations
	u"|L|a|u|t|s|t|ä|r|k|e",
	u"|U|n|b|e|s|t|ä|n|d|i|g|k|e|i|t",
	u"|R|e|p|a|r|i|e|r|f|ä|h|i|g|k|e|i|t",
};

STR16 szUDBGenExplosiveStatsExplanationsTooltipText[]=
{
	u"\n \nDer Schaden der durch diesen Sprengstoff\nverursacht wird.\n \nAnmerkung: Sprengstoffe die in einer Druckwelle explodieren liefern\nnur einmal Schaden (dann wenn Sie explodieren), während anhaltend wirkende\nSprengstoffe rundenübergreifend Schaden bis die Wirkung nachlässt.\n \nHöher ist besser.",
	u"\n \nDer Betäubungschaden (nicht tödlich) der durch diesen\nSprengstoff verursacht wird.\n \nAnmerkung: Sprengstoffe die in einer Druckwelle explodieren liefern\nnur einmal Schaden (dann wenn Sie explodieren), während anhaltend wirkende\nSprengstoffe rundenübergreifend Schaden bis die Wirkung nachlässt.\n \nHöher ist besser.",
	u"\n \nDieser Sprengstoff wird sobald er ein Hindernis\ntrifft explodieren (und nicht vorher noch abprallen).",	// HEADROCK HAM 5
	u"\n \nDas ist der Radius der Explosionswelle den dieser\nSprengstoff hervorruft.\n \nZiele werden weniger Schaden erleiden desto weiter entfernt\nsie von der Mitte der Explosion sind.\n \nHöher ist besser.",
	u"\n \nDas ist der Radius des Betäubungsschlags den dieser\nSprengstoff hervorruft.\n \nZiele werden weniger Schaden erleiden desto weiter entfernt\nsie von der Mitte der Explosion sind.\n \nHöher ist besser.",
	u"\n \nDie Entfernung die das Geräusch der Explosion\nzurücklegen wird. Soldaten innerhalb der Entfernung \nsind fähig das Geräusch zu hören und werden gewarnt.\n \nHöher ist besser.",
	u"\n \nDas ist der Startradius des Tränengas\nder durch diesen Sprengstoff freigesetzt wird.\n \nFeinde die innerhalb des Radius erfasst werden erleiden\nden angegebenen Betäubungsschaden jeden Zug,\nbis Sie Gasmasken tragen.\n \nAchte auf Endradius und Dauer der Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Startradius des Senfgas\nder durch diesen Sprengstoff freigesetzt wird.\n \nFeinde die innerhalb des Radius erfasst werden erleiden\nden angegebenen Schaden jeden Zug,\nbis Sie Gasmasken tragen.\n \nAchte auf Endradius und Dauer der Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Startradius des Lichts\nder durch den Sprengstoff freigesetzt wird.\n \nFelder in der Nähe der Wirkung leuchten \nsehr hell, Felder nahe zum Rand\nsind nur ein weniger heller als normal.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nZur Erinnerung: Im Unterschied zu anderen Sprengstoffen mit\nzietlich festgelegter Wirkung, wird die Wirkung des Lichts nach einiger\nZeit weniger, bis es verschwindet.\n \nHöher ist besser.",
	u"\n \nDas ist der Startradius des Rauchs\nder durch diesen Sprengstoff freigesetzt wird.\n \nJeder innerhalb der Rauchwolke wird sehr schwer zu erkennen,\nund verliert ein ganzes Stück Sichtweite.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Startradius der Flammen\ndie durch den Sprengstoff freigesetzt werden.\n \nFeinde die innerhalb des Radius erfasst werden erleiden\nden angegebenen Schaden jeden Zug.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Endradius den das Tränengas durch den\nSprengstoff vor dem Verschwinden freisetzt.\n \nFeinde die innerhalb des Radius erfasst werden erleiden\nden angegebenen Betäubungsschaden jeden Zug,\nbis Sie Gasmasken tragen.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Endradius den das Senfgas durch den\nSprengstoff vor dem Verschwinden freisetzt.\n \nFeinde die innerhalb des Radius erfasst werden erleiden\nden angegebenen Schaden jeden Zug,\nbis Sie Gasmasken tragen.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Endradius des Lichts der durch\nden Sprengstoff freigesetzt wird bevor er verschwindet.\n \nFelder in der Nähe der Wirkung leuchten \nsehr hell, Felder nah zum Rand\nsind nur ein weniger heller als normal.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nZur Erinnerung: Im Unterschied zu anderen Sprengstoffen mit\nzietlich festgelegter Wirkung, wird die Wirkung des Lichts nach einiger\nZeit weniger, bis es verschwindet.\n \nHöher ist besser.",
	u"\n \nDas ist der Endradius den das Rauchs durch den\nSprengstoff vor dem Verschwinden freisetzt.\n \nJeder innerhalb der Rauchwolke ist sehr schwer zu erkennen,\nund verliert ein ganzes Stück Sichtweite.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist der Endradius den die Flammen dieses\nSprengstoffs einnehmen, bevor sie verschwinden.\n \nFeinde, die innerhalb des Radius erfasst werden erleiden\nden angegebenen Schaden jede Runde.\n \nAchte auf Endradius und Dauer\nder Wirkung.\n \nHöher ist besser.",
	u"\n \nDas ist die Wirkungsdauer des Sprengstoffs.\n \nJeden Zug wird der Wirkungsradius wachsen, \nein Feld in jede Richtung, bis\nder angegebene Endradius erreicht ist.\n \nWird die maximale Dauer erreicht, verschwindet\ndie Wirkung vollständig.\n \nLicht freigesetzt durch Sprengstoffe\nnimmt ab, im Unterschied zu anderen Wirkungen.\n \nHöher ist besser.",
	// HEADROCK HAM 5: Fragmentation
	u"\n \nDies ist die Anzahl an Fragementen die von der\nExplosion ausgestoßen werden.\n \nDie Fragmente verhalten sich ähnlich wie Kugeln und können jeden treffen\nder sich nahe genug an der Explosion aufhält.\n \nHöher ist besser.",
	u"\n \nDer potenzielle Schaden welcher durch die\nExplosion der ausgestoßenen Fragemente verursacht wird.\n \nHöher ist besser.",
	u"\n \nDas ist die durchschnittliche Reichweite welche\ndie Fragmente einer Explosion fliegen können.\n \nEinige dieser Fragmente können jedoch weiter oder weniger weit fliegen.\n \nHöher ist besser.",
	// HEADROCK HAM 5: End Fragmentations
	u"\n \nDie Reichweite in Feldern\nin der Feinde und Söldner die Explosion wahrnehmen.\n \nFeinde die die Explosion hören werden alarmiert.\n \nNiedriger ist besser.",
	u"\n \nDieser Wert (außerhalb von 100) stellt eine Möglichkeit für den\nSprengstoff dar, spontan zu explodieren wenn er Schaden nimmt\n(z.B. durch Explosionen in der Nähe).\n \nDas Mitführen empfindlicher Sprengstoffe innerhalb des Kampfs\nist deshalb extrem riskant und sollte vermieden werden.\n \nSkala: 0-100.\nNiedriger ist besser.",
	u"\n \nBestimmt, wie schwierig es ist, diesen Sprengsatz zu reparieren.\n \ngrün = Jeder kann ihn reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
};

STR16 szUDBGenCommonStatsTooltipText[]=
{
	u"|R|e|p|a|r|i|e|r|f|ä|h|i|g|k|e|i|t",
};

STR16 szUDBGenCommonStatsExplanationsTooltipText[]=
{
	u"\n \nBestimmt, wie schwierig es ist, diesen Gegenstand zu reparieren.\n \ngrün = Jeder kann ihn reparieren.\n \nrot = Dieser Gegenstand kann nicht repariert werden.\n \nHöher ist besser.",
};

STR16 szUDBGenSecondaryStatsTooltipText[]=
{
	u"|L|e|u|c|h|t|s|p|u|r|m|u|n|i|t|i|o|n",
	u"|A|n|t|i|-|P|a|n|z|e|r M|u|n|i|t|i|o|n",
	u"|I|g|n|o|r|i|e|r|t |S|c|h|u|t|z",
	u"|S|ä|u|r|e|h|a|l|t|i|g|e |M|u|n|i|t|i|o|n",
	u"|T|ü|r|z|e|r|s|c|h|l|a|g|e|n|d|e |M|u|n|i|t|i|o|n",
	u"|W|i|d|e|r|s|t|a|n|d|s|f|ä|h|i|g|k|e|i|t |g|e|g|e|n |S|p|r|e|n|g|s|t|o|f|f|e",
	u"|W|a|s|s|e|r|s|i|c|h|e|r",
	u"|E|le|k|t|r|o|n|i|k",
	u"|G|a|s|m|a|s|k|e",
	u"|B|e|n|ö|t|i|g|t |B|a|t|t|e|r|i|e|n",
	u"|K|a|n|n |S|c|h|l|ö|s|s|e|r |K|n|a|c|k|e|n",
	u"|K|a|n|n |D|r|a|h|t |d|u|r|c|h|t|r|e|n|n|e|n",
	u"|K|a|n|n |S|c|h|l|ö|s|s|e|r |z|e|r|b|r|e|c|h|e|n",
	u"|M|e|t|a|l|l|d|e|t|e|k|t|o|r",
	u"|F|e|r|n|a|u|s|l|ö|s|e|r",
	u"|F|e|r|n|z|ü|n|d|e|r",
	u"|Z|e|i|t|z|ü|n|d|e|r",
	u"|E|n|t|h|ä|l|t |B|e|n|z|i|n",
	u"|W|e|r|k|z|e|u|g|k|a|s|t|e|n",
	u"|W|ä|r|m|e|s|i|c|h|t",
	u"|R|ö|n|t|g|e|n|g|e|r|ä|t",
	u"|E|n|t|h|ä|l|t |D|r|i|n|k|w|a|s|s|e|r",
	u"|E|n|t|h|ä|l|t |A|l|k|o|h|o|l",
	u"|E|r|s|t|e|-|H|i|l|f|e|-|K|a|s|t|e|n",
	u"|A|r|z|t|t|a|s|c|h|e",
	u"|T|ü|r|s|p|r|e|n|g|s|a|t|z",
	u"|W|a|s|s|e|r",
	u"|N|a|h|r|u|n|g",
	u"|M|u|n|i|t|i|o|n|s|g|u|r|t",
	u"|M|u|n|i|t|i|o|n|s|w|e|s|t|e",
	u"|E|n|t|s|c|h|ä|r|f|u|n|g|s|a|u|s|r|ü|s|t|u|n|g",
	u"|V|e|r|d|e|c|k|t|e |G|e|g|e|n|s|t|a|n|d",
	u"|K|a|n|n |n|i|c|h|t |b|e|s|c|h|ä|d|i|g|t |w|e|r|d|e|n",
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
	u"\n \nDiese Munition lässt eine Leuchtwirkung entstehen wenn sie abgefeuert wird.\n \nLeuchtfeuer hilft Salven genauer zu kontrollieren.\n \nLeuchtpatronen geben die Position bei Tag/Nacht preis\n \nund deaktivieren Gegenstände\ndie Mündungsfeuer unterdrücken.",
	u"\n \nDiese Munition kann einen Panzer beschädigen.\n \nMunition ohne diese Eigenschaft bewirkt keinen Schaden\nan Panzern.",
	u"\n \nDiese Munition ignoriert die Rüstung vollständig.\n \nDas bewirkt das eine geschützte Person\nbehandelt wird als hätte sie keine Rüstung!",
	u"\n \nWenn diese Munition auf ein Ziel trifft,\nwird dessen Schutz dadurch schnell verschlechtert.\n \nMöglicherweise wird ein Ziel dadurch durch seinen eigenen Schutz getrennt!",
	u"\n \nDiese Munitionstyp ist ausnahmslos im zerstören von Schlössern.\n \nDirekt auf eine verschlossene Tür oder einen Behälter\ngefeuert richtet er enormen Schaden an.",
	u"\n \nDieser Schutz ist dreifach resistent\ngegen Sprengstoffe als es durch seinen gegebenen\nSchutzwert ersichtlich ist.\n \nWenn ein Sprengstoff den Schutz trifft, wird sein Schutzwert verdreifach.",
	u"\n \nDieser Gegenstand ist gegen Wasser immun. Nicht aber,\nwenn er Schaden nimmt und untertaucht.\n \nGegenstände ohne diese Eigenschaft verschlechtern sich allmählich,\nwenn die Person sie zum Schwimmen mitnimmt.",
	u"\n \nDieser Gegenstand ist Elektronik pur und beinhaltet\nkomplexe Schaltungen.\n \nElektronische Gegenstände sind von Natur aus schwer\nzu reparieren noch schwieriger ohne elektronische Fähigkeiten.",
	u"\n \nWenn dieser Gegenstand am Gesicht der Person getragen wird,\nwird Sie von allen schädlichen Gasen beschützt.\n \nEinige Gase sind ätzend und können sich\ndurch die Gasmaske fressen!",
	u"\n \nDieser Gegenstand benötigt Batterien. Ohne Batterien,\nkönnen seine primären Fähigkeiten nicht aktiviert werden.\n \nUm seine Fähigkeiten zu aktivieren\nbefestige Batterien an ihm.",
	u"\n \nDieser Gegenstand kann kann dazu benutzt werden verschlossene\nTüren oder Behälter zu öffnen.\n \nSchlösser knacken ist leise, doch es benötigt\nreichlich technische Fähigkeiten \nauch für die einfachsten Schlösser. Dieser Gegenstand ändert\ndie Fähigkeit Schlösser zu knacken um ", //JMich_SkillsModifiers: needs to be followed by a number
	u"\n \nDieser Gegenstand kann dazu benutzt werden Zäune zu zertrennen.\n \nDas ermöglicht einer Person schnell in abgezäuntes Gebiet\neinzudringen und den Feind möglicherweise zu überraschen!",
	u"\n \nDieser Gegenstand kann kann zum zerschlagen von verschlossenen\nTüren oder Behälter benutzt werden.\n \nDas Zerschlagen von Schlössern benötigt reichlich Stärke,\nerzeugt eine Menge Lärm und bringt\neine Person schnell zur Ermüdung. Jedoch ist eine guter\nWeg hinter verschlossenes zu gelagen ohne\nhöhere Fertigkeiten oder\nkomplizierte Werkzeuge zu besitzen. Dieser Gegenstand steigert \ndie Wahrscheinlichkeit um ", //JMich_SkillsModifiers: needs to be followed by a number
	u"\n \nDieser Gegenstand kann metallische Objekte\nim Boden aufspüren.\n \nSeine Funktion ist das aufspüren\nvon Minen ohne die nötigen Fähigkeiten zu besitzen diese\nmit blosen Auge zu erkennen.\n \nVielleicht finden Sie aber auch vergrabene Schätze.",
	u"\n \nDieser Gegenstand kann dazu benutzt werden eine Bombe\nwelche mit einem Fernzünder versehen wurde zu zünden.\n \nZu erst setzt die Bombe, dann benutze den\nFernauslöer um sie zu zünden wenn\ndie richtige Zeit ist.",
	u"\n \nWenn an einer Sprengstoffeinheit angebracht und eingestellt\n kann der Zünder durch eine\n separate Fernsteuerung ausgelöst werden.\n \nFernzünder sind bestens geeignet um Fallen zu stellen,\nweil Sie erst dann explodieren wenn sie es sollen.\n \nDarüber hinaus hat man genüge Zeit in Deckung zu gehen!",
	u"\n \nWenn an einer Sprengstoffeinheit angebracht und eingestellt\n zählt der Zünder von der eingegeben\nMenge an Zeit nach unten und explodiert \nwenn die Zeit abgelaufen ist.\n \nZeitzünder sind billig und einfach zu Installieren,\naber sie müssen so eingestellt werden umd\nsich selbst rechtzeitig in Deckung zu bringen!",
	u"\n \nDieser Gegenstand enthält Benzin.\n \nEs könnte praktisch sein\nwenn man einen Benzintank findet.",
	u"\n \nDieser Gegenstand enthält verschiedene Gerätschaften die dazu\nbenutzt werden können andere Gegenstände zu reparieren.\n \nEin Werkzeugkasten wird dafür benötigt, wenn \neinem Söldner die Aufgabe Reparieren zugewiesen wird. Dieser Gegenstand ändert\ndie Effektivität der Reperatur um ", //JMich_SkillsModifiers: need to be followed by a number
	u"\n \nWenn ans Gesicht angebracht, bietet der Gegenstand die Möglichkeit\nPersonen durch Wände zu sehen,\ndank ihrer Wärmestrahlung.",
	u"\n \nDieses mächtige Gerät kann dazu benutzt werden\nnach Personen zu suchen.\n \nEs zeigt alle Personen innerhalb eines bestimmten Radius\nfür einen kurzen Zeitraum.\n \nVon Geschlechtsorganen fernhalten!",
	u"\n \nDieser Gegenstand enthält frisches Wasser.\nGebrauchen Sie es wenn Sie durstig sind.",
	u"\n \nDieser Gegenstand enthält Spirituosen, Alkohol, Schnaps\noder was immer Sie sich einbilden.\n \nMit Vorsicht zu genießen! Kein Alkohol am Steuer!\nKann ihrer Leber schaden!",
	u"\n \nDas ist ein Erste-Hilfe-Kasten der\nGegenstände enthält die einfache medizinische Hilfe bieten.\n \nEr kann dazu benutzt werden verwundetet Personen zu bandagieren\nund Blutungen zu stoppen.\n \nFür richtige Heilung, benutze eine Arzttasche\nund/oder reichlich Ruhe.",
	u"\n \nDas ist eine Arzttasche, die für\nOperationen und andere gravierende medizinische\nZwecke genutzt werden kann.\n \nEine Arzttasche wird dazu benötigt\neinem Söldner die Aufgabe Doktor zu geben.",
	u"\n \nDieser Gegenstand kann dazu benutzt werden verschlossene\nTüren/Behälter zu sprengen.\n \nExplosionsfertigkeit ist erforderlich um\nvorzeitige Detonationen zu vermeiden.\n \nSchlösser zu sprengen ist der einfache Weg um schnell\ndurch verschlossene Türen/Behälter zu kommen. Wie auch immer,\nes ist laut und für die meisten Personen gefährlich.",
	u"\n \nMan kann das trinken.",
	u"\n \nMan kann das essen.",
	u"\n \nEin externer Munitionsgurt für MGs.",
	u"\n \nIn diese Weste passen auch Munitionsgurte.",
	u"\n \nDieser Gegenstand verbessert die Chance Fallen zu entschärfen um ",
	u"\n \nDieser Gegenstand und alles was daran angebracht/enthalten ist\nwird von neugierigen Augen verborgen bleiben.",
	u"\n \nDieser Gegenstand kann nicht beschädigt werden.",
	u"\n \nDieser Gegenstand ist aus Metall.\nEr nimmt weniger Schaden als andere Gegenstände.",
	u"\n \nDieser Gegenstand versinkt in Wasser.",
	u"\n \nDieser Gegenstand muß mit beiden Händen benutzt werden.",
	u"\n \nDieser Gegenstand verhindert die Verwendung von Kimme und Korn.",
	u"\n \nThis ammo can destroy light walls\nand various other objects.",	// TODO.Translate
	u"\n \nIf worn on your face, this will lower\nthe chance to be infected by other people.",
	u"\n \nIf kept in your inventory, this will\nlower\nthe chance to be infected by other people.",
};

STR16 szUDBAdvStatsTooltipText[]=
{
	u"|M|o|d|i|f|i|k|a|t|o|r|-|G|e|n|a|u|i|g|k|e|i|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|M|o|m|e|n|t|a|u|f|n|a|h|m|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|M|o|m|e|n|t|a|u|f|n|a|h|m|e|-|P|r|o|z|e|n|t|u|e|l|l",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|Z|i|e|l|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|Z|i|e|l|e|n|-|P|r|o|z|e|n|t|u|e|l|l",
	u"|M|o|d|i|f|i|k|a|t|o|r |- |E|r|l|a|u|b|t|e |Z|i|e|l|g|e|n|a|u|i|g|k|e|i|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|Z|i|e|l|k|a|p|a|z|i|t|ä|t",
	u"|M|o|d|i|f|i|k|a|t|o|r |- |W|a|f|f|e|n|h|a|n|d|h|a|b|u|n|g",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|b|s|e|n|k|u|n|g|s|k|o|m|p|e|n|s|i|e|r|u|n|g",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|Z|i|e|l|a|u|f|s|p|ü|r|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|c|h|a|d|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|M|e|s|s|e|r|s|c|h|a|d|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|E|n|t|f|e|r|nu|n|g",
	u"|F|a|k|t|o|r|-|V|e|r|g|ö|ß|e|r|u|n|g",
	u"|F|a|k|t|o|r|-|V|e|r|b|r|e|i|t|e|r|u|n|g",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|R|ü|c|k|s|t|o|ß|-|H|o|r|i|z|o|n|t|a|l",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|R|ü|c|k|s|t|o|ß |- |V|e|r|t|i|k|a|l",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|G|e|g|e|n|w|i|r|k|e|n|-|M|a|x|i|m|u|m",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|G|e|g|e|n|w|i|r|k|e|n|-|G|e|n|a|u|i|g|k|e|i|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|G|e|g|e|n|w|i|r|k|e|n|-|H|ä|u|f|i|g|k|e|i|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|P|-|T|o|t|a|l",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|P|-|A|n|l|e|g|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|P|-|E|i|n|z|e|l|s|c|h|u|s|s",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|P|-|F|e|u|e|r|s|t|o|ß",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|P|-|A|u|t|o|f|e|u|e|r",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|P|-|N|a|c|h|l|a|d|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|M|a|g|a|z|i|n|g|r|ö|ß|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|F|e|u|e|r|s|t|o|ß|g|r|ö|ß|e",
	u"|U|n|t|e|r|d|r|ü|c|k|t|e|s |M|ü|n|d|u|n|g|s|f|e|u|e|r",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|L|a|u|t|s|t|ä|r|k|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|G|e|g|e|n|s|t|a|n|d|g|r|ö|ß|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|Z|u|v|e|r|l|ä|s|s|i|g|k|e|i|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|T|a|r|n|u|n|g|-|W|a|l|d",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|T|a|r|n|u|n|g|-|S|t|a|d|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|T|a|r|n|u|n|g|-|W|ü|s|t|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|T|a|r|n|u|n|g|-|S|c|h|n|e|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|c|h|l|e|i|c|h|e|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|H|ö|r|w|e|i|t|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|i|c|h|t|w|e|i|t|e|-|A|l|l|g|e|m|e|i|n",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|i|c|h|t|w|e|i|t|e|-|N|a|c|h|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|i|c|h|t|w|e|i|t|e|-|T|a|g",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|i|c|h|t|w|e|i|t|e|-|H|e|l|l|e|s |L|i|c|h|t",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|S|i|c|h|t|w|e|i|t|e|-|U|n|t|e|r|g|r|u|n|d",
	u"|T|u|n|n|e|l|s|i|c|h|t",
	u"|G|e|g|e|n|w|i|r|k|e|n|-|M|a|x|i|m|u|m",
	u"|G|e|g|e|n|w|i|r|k|e|n|-|H|ä|u|f|i|g|k|e|i|t",
	u"|T|r|e|f|f|e|r|b|o|n|u|s",
	u"|Z|i|e|l|b|o|n|u|s",
	u"|E|r|z|e|u|g|t|e |H|i|t|z|e",
	u"|A|b|k|ü|h|l|f|a|k|t|o|r",
	u"|L|a|d|e|h|e|m|m|u|n|g|s|s|c|h|r|a|n|k|e",
	u"|H|i|t|z|e|s|c|h|a|d|e|n|s|s|c|h|r|a|n|k|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|E|r|z|e|u|g|t|e |H|i|t|z|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|A|b|k|ü|h|l|f|a|k|t|o|r",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|L|a|d|e|h|e|m|m|u|n|g|s|s|c|h|r|a|n|k|e",
	u"|M|o|d|i|f|i|k|a|t|o|r|-|H|i|t|z|e|s|c|h|a|d|e|n|s|s|c|h|r|a|n|k|e",
	u"|G|i|f|t|-|I|n|d|i|k|a|t|o|r",
	u"|S|c|h|m|u|t|z |M|o|d|i|f|i|k|a|t|o|r",
	u"|G|i|f|t|i|g|k|e|i|t",
	u"|N|a|h|r|u|n|g|s |P|u|n|k|t|e",
	u"|T|r|i|n|k |P|u|n|k|t|e",
	u"|P|o|r|t|i|o|n|s |G|r|ö|s|s|e",
	u"|M|o|r|a|l |M|o|d|i|f|i|k|a|t|o|r",
	u"|S|c|h|i|m|m|e|l |R|a|t|e",
	u"|B|e|s|t|e |L|a|s|e|r |R|e|i|c|h|w|e|i|t|e",
	u"|P|r|o|z|e|n|t|u|a|l|e|r |R|ü|c|k|s|t|o|ß |M|o|d|i|f|i|k|a|t|o|r",	// 65
};

// Alternate tooltip text for weapon Advanced Stats. Just different wording, nothing spectacular. 
STR16 szUDBAdvStatsExplanationsTooltipText[]=
{
	u"\n \nWenn befestigt an einer Fernwaffe dieser Gegenstand verändert den Genauigkeitswert.\n \nEine erhöhte Genauigkeit lässt die Schusswaffe Ziele auf eine größere Entfernung öfter treffen,\nangenommen es wird auch gut gezielt.\n \nMaßstab: -100 bis +100.\nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Genauigkeit\nfür jede Art von Feuermodus für diese Fernwaffe um den angegebenen Wert.\n \nMaßstab: -100 bis +100.\nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Genauigkeit\nfür jede Art von Feuermodus für diese Fernwaffe um den angegebenen Prozentsatz mit Bezug auf die ursprünglichen Genauigkeit.\n \nMaßstab: -100 bis +100.\nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Genauigkeit,\nwelche die Waffe mit jedem zusätzlichen Punkt durch genaueres Zielen erhält um den genannten Wert.\n \nMaßstab: -100 bis +100.\nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Genauigkeit,\ndie die Waffe mit jedem zusätzlichen Punkt durch genaueres Zielen erhält um den genannten Prozentsatz der ursprünglichen Genauigkeit.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Anzahl der möglichen zusätzlichen Zielpunkte dieser Waffe. \n \nEine niedrigere Anzahl von möglichen zusätzlichen Zielpunkten bedeutet,\n daß jeder Zielpunkt proportional mehr Genauigkeit zum Schuss beiträgt.\n\nDies bedeutet, das weniger mögliche zusätzliche Zielpunkte ein schnelleres Zielen mit dieser Waffen erlauben, ohne die Genauigkeit zu reduzieren!\n \nNiedriger ist besser.",
	u"\n \nDieser Gengenstand verändert den Höchstwert für Genauigkeit des Schützen mit Fernwaffen\num den angegebenen Prozentsatz seiner ursprünglichen maximalen Genauigkeit.\n \nHöher ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe verändert dieser Gegenstand die Schwierigkeit der Handhabung der Waffe.\nEine bessere Handhabung macht die Waffe genauer zu feuern; mit oder ohne zusätzliches Zielen.\n Der Wert bezieht sich dabei auf den ursprüngliche Handhabungs-Wert der Waffe,\nwelcher höher ist für Gewehre und schwere Waffen,\nund niedriger bei Pistolen und leichten Waffen.\n \nNiedriger ist besser",
	u"\n \nDieser Gegenstand verändert die Schwierigkeit,\nmit einer Waffe auch jenseits ihrer effektiven Reichweite zu treffen.\n \nEin hoher Wert kann durchaus\ndie tatsächliche effektive Reichweite dieser Waffe\num einige Felder verlängern.\nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Schwierigkeit,\nein sich bewegendes Ziel zu treffen.\nEin hoher Wert kann es einfacher machen,\nsich bewegende Ziele auch in großer Entfernung zu treffen.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert den Schaden,\nwelchen diese Waffe anrichtet.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert den Schaden,\nden eine Handwaffe anrichtet, um den angegebenen Wert.\n \n Dies bezieht sich sowohl auf Klingen als auch auf Schlagwaffen.\n \nHöher ist besser",
	u"\n \nWenn befestigt an einer Fernwaffe verändert\ndieser Gegenstand die größte effektive Reichweite.\n \nDie größte effektive Reichweite bestimmt,\nwie weit eine Kugel fliegt, bevor sie schnell in Richtung Boden fällt.\n \nHöher ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe bietet\ndieser Gegenstand eine zusätzlich Zielvergrößerung an,\nwas Schüsse auf große Entfernung vergleichsweise einfacher macht.\n \nEin hoher Vergrößerungsfaktor wirkt sich allerdings nachteilig aus\nbei Zielen, die näher als die optimale Entfernung sind.\n\nHöher ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe blendet\ndieser Gegenstand einen Punkt über das Ziel ein,\nwas das Treffen deutlich vereinfacht.\n\nDieser Effekt ist nur bis zu einer bestimmten Entfernung nützlich, darüber hinaus vermindert und schließlich verschwindet der Effekt.\n \nHöher ist besser.",
	u"\n \nWenn befestigt an Feuerstoß oder Dauerfeuer fähigen Fernwaffen\nverändert dieser Gegenstand den horizontalen Rückstoß um den genannten Wert.\n\n Ein geringerer Rückstoß macht es einfacher, die Waffe im Dauerfeuer auf das Ziel gerichtet zu halten.\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an Feuerstoß oder Dauerfeuer fähigen Fernwaffen\nverändert dieser Gegenstand den vertikalen Rückstoß um den genannten Wert.\n\n Ein geringerer Rückstoß macht es einfacher, die Waffe im Dauerfeuer auf das Ziel gerichtet zu halten.\n \nNiedriger ist besser.",
	u"\n \nDieser Gegenstand verändert die Fähigkeit des Schützen,\nseine Waffe im Feuerstoß oder Dauerfeuer unter Kontrolle zu behalten.\n\n Ein hoher Wert kann auch körperlich schwachen Schützen helfen, Waffen mit starkem Rückstoß zu kontrollieren. \n \nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Fähigkeit des Schützen,\ndem Rückstoß der Waffe im Feuerstoß oder Dauerfeuer wirksam entgegenzuwirken.\n\n Ein hoher Wert erlaubt dem Schützen,\n die Waffe besser auf das Ziel auszurichten,\n was im Ergebnis die Genauigkeit von Feuerstößen erhöht. \n \nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Fähigkeit des Schützen,\ndie Kraft, welche er benötigt, um dem Rückstoß im Feuerstoß oder Dauerfeuer entgegenzuwirken, öfter anzupassen.\n\n Ein höherer Wert macht Feuerstöße generell genauer,\n insbesondere lange Feuerstöße,\nvorausgesetzt, der Schütze kann dem Rückstoß wirksam entgegenwirken. \n \nHöher ist besser.",
	u"\n \nDieser Gegenstand verändert die Anzahl der Aktionspunkte,\nwelche der Charakter zu Beginn jeder Runde bekommt. \n \nHöher ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe verändert dieser Gegenstand die Anzahl der Aktionspunkte,\ndie benötigt werden,\num die Waffe in Anschlag zu bringen.\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an irgendeiner Waffe verändert dieser Gegenstand die Anzahl der Aktionspunkte,\ndie für einen Angriff mit der Waffe benötigt werden.\n\n Dies bezieht sich auch auf Feuerstoß oder Dauerfeuer fähige Waffen.\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an Feuerstoß oder Dauerfeuer fähigen Fernwaffen\nverändert dieser Gegenstand die Anzahl der Aktionspunkte,\ndie für die Abgabe eines Feuerstoßes benötigt werden.\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an Feuerstoß oder Dauerfeuer fähigen Fernwaffen\nverändert dieser Gegenstand die Anzahl der Aktionspunkte,\ndie für das Schießen im Dauerfeuer Modus benötigt werden.\n\n Dies bezieht sich allerdings nicht auf die AP, die benötigt werden,\num zusätzliche Schüsse im Feuerstoß abzugeben. .\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe verändert dieser Gegenstand die Anzahl der Aktionspunkte,\ndie benötigt werden, um die Waffe zu laden.\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe verändert dieser Gegenstand\ndie Magazinkapazität von Magazinen welche in die Waffe geladen werden können. \n \nHöher ist besser.",
	u"\n \nWenn befestigt an einer Fernwaffe verändert dieser Gegenstand die Anzahl der Kugeln,\ndie pro Feuerstoß abgegeben werden.\n\n Wenn die Waffe ursprünglich nicht für Feuerstöße angelegt war,\nkann ein positiver Faktor die Abgabe von Feuerstößen ermöglichen.\n\nIm Gegensatz kann eine Waffe mit einer solchen Funktion diese bei einem entsprechend negativem Faktor verlieren. \n \nHöher ist - gewöhnlich – besser. Allerdings ist Munitionssparen ein Grund für kontrollierte Feuerstöße.",
	u"\n \nAn die Waffe angebracht beeinflusst der Gegenstand\nein Verbergen des Mündungsfeuers.\n \nDadruch wird es schwieriger den Schützen zu entdecken.",
	u"\n \nAn die Waffe angebracht beeinflusst der Gegenstand\ndie Lautstärke der Waffe.\n \nNiedriger ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Größe des Gegenstands\nan den er angebracht ist.\n \nDie Größe des Gegenstands bestimmt wie oft und worin er\nbefördert werden kann.\n \nNiedriger ist besser.",
	u"\n \nAn die Waffe angebracht beeinflusst der Gegenstand\nden Zuverlässigkeitswert.\n \nEin positiver Wert bewirkt ein verlangsamte,\nein negativer Wert eine verschnellert Verschlechterung.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Tarnung\nin Waldgebieten, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Tarnung\nin Stadtgebieten, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Tarnung\nin Wüstenebieten, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Tarnung\nin Schneegebieten, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst das Schleichen\n, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nWenn dieser Gegenstand getragen, oder an einem getragenen\nGegenstand angebracht, verändert dies die Hörweite\num die angegebenen Prozent.\n \nEin positiver Bonus ermöglicht das Hören von Geräuschen\nauf größere Distanzen.\n \nHöher ist besser.",
    u"\n \nWenn dieser Gegenstand getragen, oder an einem getragenen\nGegenstand angebracht, verändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser generelle Sichtweitenmodifikator funktioniert bei allen Lichtverhältnissen.\nHöher ist besser.",
    u"\n \nWenn dieser Gegenstand getragen, oder an einem getragenen\nGegenstand angebracht, verändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Nacht-Sichtweitenmodifikator funktioniert nur\nwenn die Umgebungsbeleuchtung niedrig ist.\n \nHöher ist besser.",
    u"\n \nWenn dieser Gegenstand getragen, oder an einem getragenen\nGegenstand angebracht, verändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Tag-Sichtweitenmodifikator funktioniert nur\nwenn die Umgebungsbeleuchtung überdurchschnittlich hoch ist.\n \nHöher ist besser.",
    u"\n \nWenn dieser Gegenstand getragen, oder an einem getragenen\nGegenstand angebracht, verändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Helligkeits-Sichtweitenmodifikator funktioniert nur\nwenn die Umgebungsbeleuchtung extrem hoch und grell ist.\n \nHöher ist besser.",
    u"\n \nWenn dieser Gegenstand getragen, oder an einem getragenen\nGegenstand angebracht, verändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Höhlen-Sichtweitenmodifikator funktioniert nur\nim Dunkeln und auch nur unter Tage.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Sichtbreite,\nwenn er getragen oder\nan einen getragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nDie Fähigkeit des Schützen Rückstoß\nwährend Feuerstoß-/Autofeuersalven zu bewältigen.\n \nHöher ist besser.",
	u"\n \nDie Fähigkeit des Schützen einzuschätzen\nwieviel Kraft er während Feuerstoß-/Autofeuersalven\nbenötigt um den Rückstoß auszugleichen.\n \nNiedriger ist besser.",
	u"\n \nDieser Gegenstand beeinflusst die Trefferchance\n, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nDieser Gegenstand beeinflusst den Zielbonus\n, wenn er getragen oder an einen\ngetragenen Gegenstand angebracht wird.\n \nHöher ist besser.",
	u"\n \nEin Schuss erzeugt soviel Hitze. Munitionstypen und Anbauten können diesen Wert verändern.\n \nNiedriger ist besser.",
	u"\n \nIn jedem Zug wird die Temperatur um diesen Wert gesenkt.\n \nHöher ist besser.",
	u"\n \nWenn die Temperatur diesen Wert überschreitet, kommt es leichter zu Ladehemmungen.\n \nHöher ist besser.",
	u"\n \nWenn die Temperatur diesen Wert überschreitet, wird der Gegenstand leichter beschädigt.\n \nHöher ist besser.",
	u"\n \nErzeugte Hitze wird um diesen Prozentsatz erhöht.\n \nNiedriger ist besser.",
	u"\n \nAbkühlung wird um diesen Prozentsatz erhöht.\n \nHöher ist besser.",
	u"\n \nLadehemmungsschranke wird um diesen Prozentsatz erhöht.\n \nHöher ist besser.",
	u"\n \nHitzeschadensschranke wird um diesen Prozentsatz erhöht.\n \nHöher is besser.",
	u"\n \nDies ist der prozentuelle Schaden der durch\nden vergifteten Gegenstand verursacht wird.\n\nDieser Schaden hängt natürlich davon ab,\noder der Feind eine Gift-Resistenz hat oder nicht.",
	u"\n \nEin einziger Schuss verursacht diesen Schmutz.\nUnterschiedliche Munition und Waffen-Anbauten\nkönnen diesen Wert verändern.\n \nNiedriger ist besser.",
	u"\n \nDies zu Essen verursacht soviel Vergiftung.\n \nNiedriger ist besser.",
	u"\n \nMenge an Energy in kcal.\n \nHöher ist besser.",
	u"\n \nWasseranteil in Litern.\n \nHöher ist besser.",
	u"\n \nProzentsatz des Gegenstandes der mit einem\n Bissen aufgebraucht wird.\n \nWeniger ist besser.",
	u"\n \nDie Moral wird um diese Zahl modifiziert.\n \nHöher ist besser.",
	u"\n \nDer Gegenstand wird mit der Zeit schlecht.\nIst mehr als 50% verschimmelt wird er giftig.\nDies ist die Rate in der Schimmel entsteht.\n \nNiedriger ist besser.",
	u"\n \nWenn befestigt an Feuerstoß oder Dauerfeuer fähigen Fernwaffen\nverändert dieser Gegenstand den Rückstoß um den genannten Prozentwert.\n\n Ein geringerer Rückstoß macht es einfacher, die Waffe im Dauerfeuer auf das Ziel gerichtet zu halten.\n \nNiedriger ist besser.",
};

STR16 szUDBAdvStatsExplanationsTooltipTextForWeapons[]=
{
	u"\n \nDie Genauigkeit wurde verändert durch\nMunition, Erweiterungen oder inhärenter Fähigkeiten.\n \nErhöhte Genauigkeit erlaubt es Ziele die weiter entfernt sind\nöfter zu treffen, sofern \ngut gezielt wird.\n \nSkala: -100 bis +100.\nHöher ist besser.",
	u"\n \nDie Waffe verändert die Genauigkeit des Schützen\nmit jedem Schuss durch den angegebenen Wert.\n \nSkala: -100 bis +100.\nHöher ist besser.",
	u"\n \nDie Waffe verändert die Genauigkeit des Schützen\nmit jedem Schuss prozentual zur \nursprünglichen Genauigkeit des Schützen.\n \nHöher ist besser.",
	u"\n \nDie Waffe verändert den Betrag an Genauigkeit\ndurch jedes zusätzlich investierte Ziellevel.\n \nSkala: -100 bis +100.\nHöher ist besser.",
	u"\n \nDie Waffe verändert den Betrag an Genauigkeit\ndurch jedes zusätzlich investierte Ziellevel\nprozentual zur\nursprünglichen Genauigkeit des Schützen.\n \nHöher ist besser.",
	u"\n \nDie Anzahl an zusätzlich erlaubter Ziellevel\nfür diese Waffe wurden geändert durch Munition,\nErweiterungen oder inhärenter Fähigkeiten.\nWird die Anzahl an Ziellevel reduziert, is das Zielen mit\nder Waffe schneller bei gleicher Genauigkeit.\n \nGleiches gilt für die Erhöhung der Anzahl an Ziellevel.\n \nNiedriger ist besser.",
	u"\n \nDie Waffe ändert die maximale Genauigkeit des Schützen\nprozentual zu der ursprünglichen Genauigkeit des Schützen.\n \nHöher ist besser.",
	u"\n \nErweiterungen oder inhärente Fähigkeiten der Waffe\nverändern ihr Handhabung.\n \nLeichtere Handhabung lässt die Waffe genauer werden.\n \nNiedriger ist besser.",
	u"\n \nDie Fähigkeit Schüsse außerhalb\nder maximalen Reichweite zu gewährleisten wurde durch Erweiterungen\n oder inhärenter Fähigkeiten geändert.\n \nHöher ist besser.",
	u"\n \nDie Fähigkeit entfernte, bewegende Ziele zu treffen\nwurde durch Erweiterungen\noder inhärenter Fähigkeiten geändert.\n \nHöher ist besser.",
	u"\n \nDas Schadensergebnis wurde durch\nMunition oder Erweiterungen geändert.\n \nHöher ist besser.",
	u"\n \nDer Messerschaden wurde durch\nErweiterungen oder inhärente Fähigkeiten geändert.\n \nHöher ist besser.",
	u"\n \nDie maximale Reichweite wurde verbessert/verschlechtert durch Munition,\nErweiterungen oder inhärenter Fähigkeiten.\n \nHöher ist besser.",
	u"\n \nWurde durch optische Vergrößerungen ausgerüstet,\num entfernte Ziele leichter zu treffen.\n \nZielen mit hoher Vergrößerungen außerhalb der optimalen Entfernung ist schädlich.\n \nHöher ist besser.",
	u"\n \nMit einem Projektionsgerät ausgestattet\ndas einen Punkt (innerhalb der Reichweite) auf das Ziel projiziert\nund somit das Treffen erleichtert.\n \nHöher ist besser.",
	u"\n \nDer horizontale Rückstoß wurde geändert\ndurch Munition, Erweiterungen oder inhärenter\nFähigkeiten.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nEin reduzierter Rückstoß erleichtert es bei einer Salve die\nMündung auf das Ziel zu richten!\n \nNiedriger ist besser.",
	u"\n \nDer vertikale Rückstoß wurde geändert\ndurch Munition, Erweiterungen oder inhärenter\nFähigkeiten.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nEin reduzierter Rückstoß erleichtert es bei einer Salve die\nMündung auf das Ziel zu richten!.\n \nNiedriger ist besser.",
	u"\n \nÄndert die Fertigkeit des Schützen, Rückstoß bei\nFeuerstoß-/Autofeuer zu bewältigen.\n \nEin hoher Wert hilft dem Schützen seine Waffe bei starkem Rückstoß\nzu kontrollieren selbst dann, wenn er wenig Kraft besitzt.\n \nHöher ist besser.",
	u"\n \nÄndert die Fertigkeit des Schützen\nRückstöße genauer auszugleichen.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nEin hoher Wert hilft dem Schützen die Mündung der Waffe\nbei Salven genauer auf das Ziel zu richten.\n \nHöher ist besser.",
	u"\n \nÄndert die Fertigkeit des Schützen\neinzuschätzen wie viel Kraft zum ausgleichen des Rückstoßes benötigt wird.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nHöhere Frequenzen machen Salven im ganzen genauer,\nlängere Salven werden genauer sofern\nder Schütze den Rückstoß bewältigen kann.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, ändert die Waffe die Menge an AP\ndie der Soldat zu Anfang einer Runde bekommt.\n \nHöher ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurden die AP-Kosten zum Anlegen der Waffe\ngeändert.\n \nNiedriger ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurden die AP-Kosten für einen Einzelangriff\ngeändert.\n \nNiedriger ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurden die AP-Kosten für einen Feuerstoß\ngeändert.\n \nDies hat keine Wirkung bei Einzelschüssen!.\n \nNiedriger ist besser.",
	u"\n \nDurch Munition, Erweiterung oder inhärenter Fähigkeiten,\nwurden die AP-Kosten für eine Salve geändert.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nNiedriger ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurden die AP-Kosten für Nachladen geändert.\n \nNiedriger ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurde die größe der fassbaren Magazine geändert.\n \nHöher ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurde die Anzahl der Patronen die abgefeuert werden\nkönnen geändert.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nentsteht kein Mündungsfeuer.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurde die Lautstärke geändert. \n \nNiedriger ist besser.",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurde die Waffengröße geändert. Die größe des Gegenstands bestimmt wie oft und worin er\nbefördert werden kann",
	u"\n \nDurch Munition, Erweiterungen oder inhärenter Fähigkeiten,\nwurde die Zuverlässigkeit geändert.\n \nEin positiver Wert bewirkt ein verlangsamte,\nein negativer Wert eine vergröbert Verschlechterung.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, verändert sich\ndie Tarnung des Soldaten in Waldgebieten.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, verändert sich\ndie Tarnung des Soldaten in Stadtgebieten.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, verändert sich\ndie Tarnung des Soldaten in Wüstengebieten.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, verändert sich\ndie Tarnung des Soldaten in Schneegebieten.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, verändert sich\ndie Fähigkeit des Soldaten sich leise zu bewegen.\n \nHöher ist besser.",
	u"\n \nWenn in der Hand gehalten, verändert sich\ndie Hörfähigkeit (in Felder) des Soldaten.\n \nHöher ist besser.",
	u"\n \nWenn diese Waffe zum Schießen angelegt wird,\nverändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser allgemeine Modifikator wirkt unter allen Bedingungen.\n \nHöher ist besser.",
	u"\n \nWenn diese Waffe zum Schießen angelegt wird,\nverändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Nachsicht-Modifikator wirk nur, wenn die Beleuchtung sehr niedrig ist.\n \nHigher is better.",
	u"\n \nWenn diese Waffe zum Schießen angelegt wird,\nverändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Tagsicht-Modifikator wird nur, wenn die Beleuchtung durchchnittlich öder höher ist.\n \nHöher ist besser.",
	u"\n \nWenn diese Waffe zum Schießen angelegt wird,\nverändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Hellighekits-Modifikator funktioniert nur, wenn die Beleuchtung extrem hell ist wie zum Beispiel bei Leuchtstäben.\n \nHöher ist besser.",
	u"\n \nWenn diese Waffe zum Schießen angelegt wird,\nverändert dies die Sichtweite\num die angegebenen Prozent.\n \nDieser Höhlen-Modifikator wirkt nur im Dunkeln und unterirdisch.\n \nHöher ist besser.",
	u"\n \nWenn diese Waffe zum Schießen angelegt wird,\nverändert dies die Sichtweite.\n \nDie Seitensicht wird durch eine Art Tunnelblick eingegrenzt.\n \nHöher ist besser.",
	u"\n \nDas ist die Fähigkeit des Schützen Rückstoß\nwährend der Feuerstoß-/Autofeuersalven zu bewältigen.\n \nHöher ist besser.",
	u"\n \nDas ist die Fähigkeit des Schützen Rückstöße\ngenauer auszugleichen.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nEin hoher Wert hilft dem Schützen die Mündung der Waffe\nbei Salven genauer auf das Ziel zu richten.\n \nNiedriger ist besser.",
	u"\n \nDer Treffer Modifikator wird verändert durch\nMunition, Erweiterungen oder eingebauter Attribute.\n \nEin erhöhter Treffer Modifikator erlaubt es entfernte Ziele\n öfter zu treffen sofern\nanständig gezielt wird.\n \nHöher ist besser.",
	u"\n \nDer Zielbonus wird verändert durch\nMunition, Erweiterungen oder eingebauter Attribute.\n \nEin erhöhter Zielbonus erlaubt es entfernte Ziele\n öfter zu treffen sofern\nanständig gezielt wird.\n \nHöher ist besser.",
	u"\n \nEin einziger Schuss dieser Waffe\nkann diese Hitze erzeugen.\nUnterschiedliche Munition kann diesen Wert beeinflussen.\n \nNiedriger ist besser.",
	u"\n \nIn jeder Runde kühlt die Temperatur um diesen Wert ab.\nAnbauten an der Waffe können diesen Wert beinflussen.\n \nHöher ist besser.",
	u"\n \nWenn die Temperatur der Waffe über diese Wert steigt,\nkann die Waffe leicht blockieren.",
	u"\n \nWenn die Temperatur der Waffe über diesen Wert steigt,\nkann die Waffe Schaden davon tragen.",
	u"\n \nDer horizontale Rückstoß wurde prozentual geändert\ndurch Munition, Erweiterungen oder inhärenter\nFähigkeiten.\n \nDies hat keine Wirkung bei Einzelschüssen!\n \nEin reduzierter Rückstoß erleichtert es bei einer Salve die\nMündung auf das Ziel zu richten!\n \nNiedriger ist besser.",
};

// HEADROCK HAM 4: Text for the new CTH indicator.
STR16 gzNCTHlabels[]=
{
	u"EINZEL",
	u"AP",
};
//////////////////////////////////////////////////////
// HEADROCK HAM 4: End new UDB texts and tooltips
//////////////////////////////////////////////////////

// HEADROCK HAM 5: Screen messages for sector inventory sorting reports.
STR16 gzMapInventorySortingMessage[] =
{
	u"Das Sortieren der Munition in Kisten im Sektor %c%d wurde fertiggestellt.",
	u"Das Entfernen von Gegenstandsanbauten im Sektor %c%d wurde fertiggestellt.",
	u"Das Entfernen von Munition der Waffen im Sektor %c%d wurde fertiggestellt.",
	u"Das Stapeln und Zusammenführen von Gegenständen im Sektor %c%d wurde fertiggestellt.",
};

STR16 gzMapInventoryFilterOptions[] =
{
	u"Alle anzeigen",
	u"Waffen",
	u"Munition",
	u"Sprengstoffe",
	u"Nahkampfwaffen",
	u"Rüstung",
	u"LBE",
	u"Ausrüstung",
	u"Andere Gegenstände",
	u"Alle ausblenden",
};

// Flugente: Temperature-based text similar to HAM 4's condition-based text.
STR16 gTemperatureDesc[] =
{
	u"Temperatur ist ",
	u"sehr niedrig",
	u"niedrig",
	u"mittel",
	u"hoch",
	u"sehr hoch",
	u"gefährlich",
	u"KRITISCH",
	u"DRAMATISCH",
	u"unbekannt",
	u"."
};

// Flugente: food condition texts
STR16 gFoodDesc[] =
{
	u"Nahrung ist ",
	u"frisch",
	u"gut",
	u"in Ordnung",
	u"alt",
	u"ranzig",
	u"verdorben",
	u"."
};

CHAR16* ranks[] = 
{	u"",			//ExpLevel 0
	u"Rekr. ",		//ExpLevel 1
	u"Gfr. ",		//ExpLevel 2
	u"Kpl. ",		//ExpLevel 3
	u"Zgf. ",		//ExpLevel 4
	u"Lt. ",		//ExpLevel 5
	u"Hptm. ",		//ExpLevel 6
	u"Mjr. ",		//ExpLevel 7
	u"Bgdr. ",		//ExpLevel 8
	u"GenLt. ",		//ExpLevel 9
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
	//L"Entfernung zum Ziel: %d Felder, Helligkeit: %d/%d",
	u"Verbinden Sie den Transmitter mit Ihrem Laptop-Computer.",
	u"Sie haben nicht genug Geld, um %s anzuheuern",
	u"Das obenstehende Honorar deckt für einen begrenzten Zeitraum die Kosten der Gesamtmission, und schließt untenstehendes Equipment mit ein.",
	u"Engagieren Sie %s jetzt und nutzen Sie den Vorteil unseres beispiellosen 'Ein Betrag für alles'-Honorars. Das persönliche Equipment des Söldners ist gratis in diesem Preis mit inbegriffen.",
	u"Honorar",
	u"Da ist noch jemand im Sektor...",
	//L"Waffen-Rchwt.: %d Felder, Trefferwahrsch.: %d Prozent",
	u"Deckung anzeigen",
	u"Sichtfeld",
	u"Neue Rekruten können dort nicht hinkommen.",
	u"Da Ihr Laptop keinen Transmitter besitzt, können Sie keine neuen Teammitglieder anheuern. Vielleicht ist dies eine guter Zeitpunkt, ein gespeichertes  Spiel zu laden oder ein neues zu starten!",
	u"%s hört das Geräusch knirschenden Metalls unter Jerry hervordringen. Es klingt grässlich - die Antenne ihres Laptop-Computers ist  zerstört.",  //the %s is the name of a merc.  @@@  Modified
	u"Nach Ansehen des Hinweises, den Commander Morris hinterließ, erkennt %s eine einmalige Gelegenheit. Der Hinweis enthält Koordinaten für den Start von Raketen gegen verschiedene Städte in Arulco. Aber er enthält auch die Koordinaten des Startpunktes - der Raketenanlage.",
	u"Das Kontroll-Board studierend, entdeckt %s, dass die Zahlen umgedreht werden könnten, so dass die Raketen diese Anlage selbst zerstören. %s muss nun einen Fluchtweg finden. Der Aufzug scheint die schnellstmögliche Route zu bieten...",         //!!! The original reads:	L"Noticing the control panel %s, figures the numbers can be reversed..." That sounds odd for me, but I think the comma is placed one word too late... (correct?)
	u"Dies ist ein IRON MAN-Spiel, und es kann nicht gespeichert werden, wenn sich Gegner in der Nähe befinden.",		
	u"(Kann während Kampf nicht speichern)", 
	u"Der Name der aktuellen Kampagne enthält mehr als 30 Buchstaben.",						
	u"Die aktuelle Kampagne kann nicht gefunden werden.",																	
	u"Kampagne: Standard ( %S )",																							
	u"Kampagne: %S",																													
	u"Sie haben die Kampagne %S gewählt. Diese ist eine vom Spieler modifizierte Version der Originalkampagne von JA2UB. Möchten Sie die Kampagne %S spielen?",			
	u"Um den Editor zu benutzen, müssen Sie eine andere als die Standardkampgane auswählen.",		
	// anv: extra iron man modes
	u"This is a SOFT IRON MAN game and you cannot save during turn-based combat.",	// TODO.Translate	
	u"This is an EXTREME IRON MAN game and you can only save once per day, at %02d:00.",	// TODO.Translate
};

// The_bob : pocket popup text defs
STR16	gszPocketPopupText[]=
{
	u"Granatwerfer",	// POCKET_POPUP_GRENADE_LAUNCHERS,
	u"Raketenwerfer",	// POCKET_POPUP_ROCKET_LAUNCHERS
	u"Hand- & Wurfwaffen",	// POCKET_POPUP_MEELE_AND_THROWN
	u"- keine passende Munition -",	//POCKET_POPUP_NO_AMMO
	u"- keine Waffen im Inventar -",	//POCKET_POPUP_NO_GUNS
	u"weitere...",		//POCKET_POPUP_MOAR
};

// Flugente: externalised texts for some features
STR16	szCovertTextStr[]=
{
	u"%s hat Feldtarnung!",
	u"%s hat einen Rucksack!",
	u"%s wurde gesichtet beim Tragen einer Leiche!",
	u"%s's %s ist verdächtig!",
	u"%s's %s ist eine militärische Ausrüstung!",
	u"%s trägt zu viele Waffen!",
	u"%s's %s ist zu fortgeschritten für einen %s Soldat!",
	u"%s's %s hat zu viele Anbauten!",
	u"%s wurde gesichtet bei verdächtigen Handlungen!",
	u"%s schaut nicht wie ein Zivilist aus!",
	u"%s Blutung wurde entdeckt!",
	u"%s ist betrunken und verhält sich deshalb nicht wie ein Soldat!",
	u"Bei genauerer Betrachtungweise ist %s's Verkleidung nicht wirksam!",
	u"%s sollte nicht hier sein!",
	u"%s sollte um diese Uhrzeit nicht hier sein!",
	u"%s wurde in der Nähe einer frischen Leiche gesichtet!",
	u"%s Ausrüstung sorgt für Erstaunen!",
	u"%s visiert %s an!",
	u"%s hat durch %s's Verkleidung gesehen!",
	u"In der Items.xml wurde keine Kleidung gefunden!",
	u"Dies funktioniert nicht mit dem alten Fertigkeitensystem!",
	u"Zu wenig Bewegungspunkte!",
	u"Fehlerhafte Farbpalette!",
	u"Sie brauchen die Geheimagent-Fertigkeit um dies zu tun!",
	u"Keine Uniform gefunden!",
	u"%s ist jetzt verkleidet als ein Zivilist.",
	u"%s ist jetzt verkleidet als ein Soldat.",
	u"%s trägt keine korrekte Uniform!",
	u"Verkleidet zur Kapitulation aufzufordern, war im Nachhinein nicht ganz so klug ...",
	u"%s wurde enttarnt!",
	u"%s's Verkleidung sollte überzeugen",
	u"%s's Verkleidung wird auffliegen!",
	u"%s wurde beim Stehlen erwischt!",
	u"%s hat versucht, %s's Azsrüstung zu verändern.",
	u"Einem Elitesoldat schien %s verdächtig!",
	u"Ein Offizier hat %s erkannt!",
};

STR16	szCorpseTextStr[]=
{
	u"Kein Kopf-Gegenstand in der Datei Items.xml!",
	u"Leiche kann nicht enthauptet werden!",
	u"Kein Fleisch-Gegenstand in der Datei Items.xml!",
	u"Nicht möglich, sie krankes Individuum!",
	u"Keine Kleidung vorhanden zum Nehmen!",
	u"%s kann der Leiche nicht die Kleidung entwenden!",
	u"Diese Leiche kann nicht genommen werden!",
	u"Keine freie Hand vorhanden um die Leiche zu nehmen!",
	u"Kein Leiche-Gegenstand vorhanden in der Datei Items.xml!",
	u"Ungültige Leiche-ID!",
};

STR16	szFoodTextStr[]=
{
	u"%s möchte nicht %s essen",
	u"%s möchte nicht %s trinken",
	u"%s hat %s gegessen",
	u"%s hat %s getrunken",
	u"%s's Kraft wurde weniger, weil überfüttert!",
	u"%s's Kraft wurde weniger, wegen Nahrungsmangel!",
	u"%s's Gesundheit wurde angegriffen, weil überfüttert!",
	u"%s's Gesundheit wurde angegriffen, wegen Nahrungsmangel!",
	u"%s's Kraft wurde weniger, durch exzessives Trinken!",
	u"%s's Kraft wurde weniger, durch Mangel an Wasser!",
	u"%s's Gesundeheit wurde angegriffen, durch exzessives Trinken!",
	u"%s's Gesundeheit wurde angegriffen, durch Mangel an Wasser!",
	u"Sektorübergreifendes Befüllen der Feldflaschen ist nicht möglich, weil Nahrungssystem nicht aktiv ist!"
};

STR16	szPrisonerTextStr[]=
{
	u"%d Offiziere, %d Elite-, %d Reguläre und %d Hilfssoldaten wurden verhört.",
	u"%d Gefangene wurden gegen Lösegeld freigelassen.",
	u"%d Gefangene haben uns Truppenstandorte verraten.",
	u"%d Offiziere, %d Elite-, %d Reguläre und %d Hilfssoldaten laufen zu uns über.",
	u"Gefangenenaufstand in %s!",
	u"%d Gefangene wurden nach %s geschickt!",
	u"Gefangene freigelassen!",
	u"Die Armee hat das Gefängnis in %s besetzt, die Gefangenen wurden befreit!",
	u"Der Gegner weigert sich aufzugeben!",
	u"Der Feind weigert sich, Sie als Gefangenen zu nehmen - Er möchte Sie tod sehen!",
	u"Dieses Verhalten ist ausgeschaltet in der ja2_options.ini Datei.",
	u"%s hat %s befreit!",
	u"A prisoner revealed the location of a high-ranking army officer in %s!",	// TODO.Translate
};

STR16	szMTATextStr[]=
{
	u"nichts",
	u"baue eine Befestigung",
	u"entferne eine Befestigung",
	u"Sandsäcke befüllen",
	u"%s musste %s stoppen.",
	u"The selected barricade cannot be built in this sector",	// TODO.Translate
};

STR16	szInventoryArmTextStr[]=
{
	u"Sprengen (%d AP)",
	u"Sprengen",
	u"Scharf machen (%d AP)",
	u"Scharf machen",
	u"Entschärfen (%d AP)",
	u"Entschärfen",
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

#endif //GERMAN
