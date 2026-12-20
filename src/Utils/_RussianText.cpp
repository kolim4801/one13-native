// Modified 2026-12-16 by the JA2 Native Port contributors: align Russian tooltip indices and use campaign country placeholders.
// Modified 2026-12-15 by the JA2 Native Port contributors: add missing laptop titles and restore the helicopter ETA comma.
// Modified 2026-10-30 by the JA2 Native Port contributors: encyclopedia filter text sizes, wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("RUSSIAN")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
#else
	#include "Language Defines.h"
	#if defined( RUSSIAN )
		#include "Text.h"
		#include "FileMan.h"
		#include "Scheduling.h"
		#include "EditorMercs.h"
		#include "Item Statistics.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_RussianText_public_symbol(void){;}

#ifdef RUSSIAN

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
	u"Места", // 0
	u"Персоналии",
	u"Предметы",
	u"Квесты",
	u"Меню 5",
	u"Меню 6", //5
	u"Меню 7", 
	u"Меню 8",
	u"Меню 9",
	u"Меню 10",
	u"Меню 11", //10
	u"Меню 12",
	u"Меню 13",
	u"Меню 14",
	u"Меню 15",
	u"Меню 15", // 15
	
	//Briefing Room
	u"Войти",
};

STR16	pOtherButtonsText[] =
{
	u"Брифинг", 
	u"Принять",
};

STR16	pOtherButtonsHelpText[] =
{
	u"Брифинг",
	u"Принять миссии",
};


STR16	pLocationPageText[] =
{
	u"Пред.",
	u"Фото", 
	u"След.",
};

STR16	pSectorPageText[] =
{
	u"<<",
	u"Гл. стран.",
	u">>",
	u"Тип: ",
	u"Нет данных",
	u"Missing of defined missions. Add missions to the file TableData\\BriefingRoom\\BriefingRoom.xml. First mission has to be visible. Put value Hidden = 0.",
	u"Брифинг-зал. Пожалуйста, нажмите кнопку 'Войти'.",
};

STR16	pEncyclopediaTypeText[] = 
{
	u"Неизвестно",// 0 - unknown
	u"Город", //1 - cities
	u"База ПВО", //2 - SAM Site
	u"Другое", //3 - other location
	u"Шахты", //4 - mines 
	u"Военный комплекс", //5 - military complex 
	u"Лаборатория",  //6 - laboratory complex 
	u"Фабрика", //7 - factory complex 
	u"Госпиталь", //8 - hospital 
	u"Тюрьма", //9 - prison
    	u"Аэропорт", //10 - air port 
};

STR16	pEncyclopediaHelpCharacterText[] = 
{
	u"Показ. всех",
	u"Показ. AIM",
	u"Показ. MERC",
	u"Показ. RPC",
	u"Показ. NPC",
	u"Показ. транс.",
	u"Показ. IMP",
	u"Показ. EPC",
	u"Фильтр",
};

STR16	pEncyclopediaShortCharacterText[] = 
{
	u"Все",
	u"AIM",
	u"MERC",
	u"RPC",
	u"NPC",
	u"Транс.",
	u"IMP",
	u"EPC",
	u"Фильтр",
};

STR16	pEncyclopediaHelpText[] = 
{
	u"Показать все",
	u"Показать города",
	u"Показать базы ПВО",
	u"Показать другие места",
	u"Показать шахты",
	u"Показать военный комплекс",
	u"Показать лабораторию",
	u"Показать фабрику",
	u"Показать госпиталь",
	u"Показать тюрьму",
	u"Показать аэропорт",
};

STR16	pEncyclopediaSkrotyText[] = 
{
	u"Все",
	u"Город",
	u"ПВО",
	u"Друг.",
	u"Шахт.",
	u"Воен.",
	u"Лаб.",
	u"Фабр.",
	u"Госп.",
	u"Тюрьм.",
	u"Аэроп.",
};

STR16	pEncyclopediaFilterLocationText[] =
{//major location filter button text max 7 chars
//..L"------v"
	u"Все",//0
	u"Города",
	u"ПВО",
	u"Шахты",
	u"Аэроп.",
	u"Дик.мес",
	u"Подзем.",
	u"Завед.",
	u"Другое",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Показать все",//facility index + 1
	u"Показать города",
	u"Показать базы ПВО",
	u"Показать шахты",
	u"Показать аэропорты",
	u"Показать дикую местность",
	u"Показать подземные секторы",
	u"Показать секторы с заведениями\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
	u"Показать другие секторы",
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
	u"Все",//0
	u"A.I.M.",
	u"MERC",
	u"RPC",
	u"NPC",
	u"IMP",
	u"Другое",//add new filter buttons before other
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Показать всех",//Other index + 1
	u"Показать наёмников из A.I.M.",
	u"Показать наёмников из M.E.R.C",
	u"Показать повстанцев",
	u"Показать ненанимаемых персонажей",
	u"Показать созданных игроком персонажей",
	u"Показать другое\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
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
	u"Транс.",
	u"EPC",
	u"",//reserved. Insert new Other filters above!
};

STR16	pEncyclopediaFilterItemText[] = 
{//major item filter button text max 7 chars
//..L"------v"
	u"Все",//0
	u"Оружие",
	u"Патроны",
	u"Броня",
	u"Разгр.",
	u"Навеска",
	u"Разное",//add new filter buttons before misc
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Показать все",//misc index + 1
	u"Показать оружие\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
	u"Показать боеприпасы\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
	u"Показать броню\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
	u"Показать разрузочные комплекты\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
	u"Показать навеску\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
	u"Показать разное\n[|Л|К|М] переключить фильтр\n[|П|К|М] сбросить фильтр",
};

STR16 pEncyclopediaSubFilterItemText[] =
{//item subfilter button text max 7 chars
//..L"------v"
//Guns......v"
	u"Пистол.",
	u"А.пист.",
	u"ПП",
	u"Винтов.",
	u"Сн.винт",
	u"Шт.винт",
	u"Пулем.",
	u"Дробов.",
	u"Тяжел.",
	u"",//reserved. insert new gun filters above!
//Amunition.v"
	u"Пистол.",
	u"А.пист.",
	u"ПП",
	u"Винтов.",
	u"Сн.винт",
	u"Шт.винт",
	u"Пулем.",
	u"Дробов.",
	u"Тяжел.",
	u"",//reserved. insert new ammo filters above!
//Armor.....v"
	u"Шлем",
	u"Жилет",
	u"Штаны",
	u"Пласт.",
	u"",//reserved. insert new armor filters above!
//LBE.......v"
	u"Кобуры",
	u"Жилеты",
	u"Ранцы",
	u"Рюкзаки",
	u"Карманы",
	u"Другое",
	u"",//reserved. insert new LBE filters above!
//Attachments"
	u"Оптика",
	u"Доп.",
	u"Дуло",
	u"Внешн.",
	u"Внутр.",
	u"Другое",
	u"",//reserved. insert new attachment filters above!
//Misc......v"
	u"Ножи",
	u"Мет.нож",
	u"Удар.",
	u"Гранаты",
	u"Бомбы",
	u"Мед.наб",
	u"Наборы",
	u"Лицо",
	u"Другое",
	u"",//reserved. insert new misc filters above!
//add filters for a new button here
};

STR16 pEncyclopediaFilterQuestText[] =
{//major quest filter button text max 7 chars
//..L"------v"
	u"Все",
	u"Активн.",
	u"Заверш.",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Показать все",//misc index + 1
	u"Показать активные квесты",
	u"Показать завершенные квесты",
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
	u"Все", //0
	u"Оружие",
	u"Патроны",
	u"Разгр.",
	u"Другое",
	
	u"Все", //5
	u"Оружие",
	u"Патроны",
	u"Разгр.",
	u"Другое",
};

STR16			BoxFilter[] =
{
	// Guns
	u"Тяжел.",
	u"Пистол.",
	u"А.пист.",
	u"ПП",
	u"Винтов.",
	u"С.винт.",
	u"Ш.винт.",
	u"Пулем.",
	u"Дробов.",

	// Ammo
	u"Пистол.",
	u"А.пист.", //10
	u"ПП",
	u"Винтов.",
	u"С.винт.",
	u"Ш.винт.",
	u"Пулем.",
	u"Дробов.",

	// Used
	u"Оружие",
	u"Броня",
	u"Разгр.",
	u"Другое", //20

	// Armour
	u"Шлемы",
	u"Жилеты",
	u"Штаны",
	u"Пласт.",

	// Misc
	u"Ножи",
	u"Мет.нож",
	u"Бл.бой",
	u"Гранаты",
	u"Бомбы",
	u"Мед.", //30
	u"Наборы",
	u"Лицо",
	u"Разгр.",
	u"Разное", //34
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
	u"When checked, the map will be saved in original JA2 map format.\nThis option is only valid on 'normal' size maps that do not reference grid numbers (e.g: exit grids) > 25600.",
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
	u"|S|p|a|c|e: Select next item\n \n|C|t|r|l+|/: Place new item under mouse cursor\n|/: Place same item under mouse cursor", //Items fasthelp text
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
	u"Cтp. 1/2", //0
	u"Cтp. 2/2",
	
	u"Cтp. 1/3",
	u"Cтp. 2/3",
	u"Cтp. 3/3",
	
	u"Cтp. 1/1", //5
};

// by Jazz
CHAR16 zGrod[][500] =
{
	u"Робот", //0    // Robot
};

STR16 pCreditsJA2113[] =
{
	u"@T,{;Разработчики JA2 v1.13",
	u"@T,C144,R134,{;Программирование",
	u"@T,C144,R134,{;Графика и звук",
	u"@};(Многое взято из других модов)",
	u"@T,C144,R134,{;Предметы",
	u"@T,C144,R134,{;Также помогали",
	u"@};(И многие другие, предложившие хорошие идеи и высказавшие важные замечания!)",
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
//	L".38 кал",
//	L"9 мм",
//	L".45 кал",
//	L".357 кал",
//	L"12 кал",
//	L"ОББ",
//	L"5,45 мм",
//	L"5,56 мм",
//	L"7,62 мм НАТО",
//	L"7,62 мм ВД",
//	L"4,7 мм",
//	L"5,7 мм",
//	L"Монстр",
//	L"Ракета",
//	L"", // дротик
//	L"", // пламя
////	L".50 кал", // barrett
////	L"9 мм тяж", // Val silent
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
//	L".38 кал",
//	L"9 мм",
//	L".45 кал",
//	L".357 кал",
//	L"12 кал",
//	L"ОББ",
//	L"5,45 мм",
//	L"5,56 мм",
//	L"7,62 мм Н.",
//	L"7,62 мм ВД",
//	L"4,7 мм",
//	L"5,7 мм",
//	L"Монстр",
//	L"Ракета",
//	L"", // дротик
////	L"", // flamethrower
////	L".50 кал", // barrett
////	L"9 мм тяж", // Val silent
//};


CHAR16 WeaponType[MAXITEMS][30] =
{
	u"",			//Other
	u"Пистолет",		//Pistol
	u"Авт.пистолет",	//MP 'Автоматический пистолет'
	u"ПП",			//SMG 'Пистолет-пулемет'
	u"Винтовка",		//Rifle
	u"Сн.винтовка",		//Sniper rifle
	u"Шт.винтовка",		//Assault rifle
	u"Ручной пулемёт",	//LMG
	u"Дробовик",		//Shotgun
};

CHAR16 TeamTurnString[][STRING_LENGTH] =
{
	u"Ход Игрока", // player's turn
	u"Ход Противника",
	u"Ход Тварей",
	u"Ход Ополчения",
	u"Ход Гражданских",
	u"Player_Plan",// planning turn
	u"Client №1",//hayden
	u"Client №2",//hayden
	u"Client №3",//hayden
	u"Client №4",//hayden
};

CHAR16 Message[][STRING_LENGTH] =
{
	u"",

	// In the following 8 strings, the %s is the merc's name, and the %d (if any) is a number.

	u"%s получает ранение в голову и теряет в интеллекте!",
	u"%s получает ранение в плечо и теряет в ловкости!",
	u"%s получает ранение в грудь и теряет в силе!",
	u"%s получает ранение в ногу и теряет в проворности!",
	u"%s получает ранение в голову и теряет %d единиц интеллекта!",
	u"%s получает ранение в плечо и теряет %d единиц ловкости!",
	u"%s получает ранение в грудь и теряет %d единиц силы!",
	u"%s получает ранение в ногу и теряет %d единиц проворности!",
	u"Перехват!",

	// The first %s is a merc's name, the second is a string from pNoiseVolStr,
	// the third is a string from pNoiseTypeStr, and the last is a string from pDirectionStr

	u"", //OBSOLETE
	u"К вам на помощь прибыло подкрепление!",

	// In the following four lines, all %s's are merc names

	u"%s перезаряжает оружие.",
	u"%s недостаточно очков действия!",
	u"%s оказывает первую помощь (любая клавиша - отмена).",
	u"%s и %s оказывают первую помощь (любая клавиша - отмена).",
	// the following 17 strings are used to create lists of gun advantages and disadvantages
	// (separated by commas)
	u"надёжно",
	u"ненадёжно",
	u"простой ремонт",
	u"сложный ремонт",
	u"большой урон",
	u"малый урон",
	u"скорострельное",
	u"нескорострельное",
	u"дальний бой",
	u"ближний бой",
	u"лёгкое",
	u"тяжёлое",
	u"компактное",
	u"очередями",	//fast burst fire
	u"нет отсечки очереди",
	u"бол.магазин",
	u"мал.магазин",

	// In the following two lines, all %s's are merc names

	u"%s: камуфляжная краска стёрлась.",
	u"%s: камуфляжная краска смылась.",

	// The first %s is a merc name and the second %s is an item name

	u"Второе оружие: закончились патроны!",
	u"%s крадёт %s.",

	// The %s is a merc name

	u"%s: оружие не стреляет очередями.",

	u"Уже установлено!",
	u"Объединить?",

	// Both %s's are item names

	u"Нельзя присоединить %s к %s.",

	u"Ничего",
	u"Разрядить", 
	u"Навеска",
	
	//You cannot use "item(s)" and your "other item" at the same time.
	//Ex:  You cannot use sun goggles and you gas mask at the same time.
	u"Нельзя использовать %s и %s одновременно.",

	u"Этот предмет можно присоединить к другим, поместив его в одно из четырех мест для навески.",
	u"Этот предмет можно присоединить к другим, поместив его в одно из четырех мест для навески. (Однако эти предметы несовместимы)",
	u"В секторе еще остались враги!",
	u"%s требует полную оплату, нужно заплатить ещё %s", 
	u"%s: попадание в голову!",
	u"Покинуть битву?",
	u"Это несъёмное приспособление. Установить его?",
	u"%s чувствует прилив энергии!",
	u"%s поскальзывается на стеклянных шариках!",
	u"%s не удалось отобрать %s у врага!",
	u"%s чинит %s",
	u"Перехватили ход: ",
	u"Сдаться?",
	u"Человек отверг вашу помощь.",
	u"Вам это надо?",
	u"Чтобы воспользоваться вертолётом Небесного Всадника - выберите \"Транспорт/Вертолёт\".",
	u"%s успевает зарядить только одно оружие.",
	u"Ход кошек-убийц", //Bloodcats' turn
	u"автоматический", //full auto
	u"неавтоматический", //no full auto
	u"точный", //accurate
	u"неточный", //inaccurate
	u"нет одиночных", //no semi auto
	u"Враг обобран до нитки!",
	u"У врага в руках ничего нет!",

	u"%s: песчаный камуфляж нанесён.",
	u"%s: песчаный камуфляж смыт.",
	
	u"%s: растительный камуфляж нанесён.",
	u"%s: растительный камуфляж смыт.",
	
	u"%s: городской камуфляж нанесён.",
	u"%s: городской камуфляж смыт.",
	
	u"%s: зимний камуфляж нанесён.",
	u"%s: зимний камуфляж смыт.",

	u"Нельзя установить навеску %s на это место.",
	u"%s не поместится ни в один слот.",
	u"недостаточно места для этого кармана.",

	u"%s отремонтировал(а) %s, насколько это было возможно.",
	u"%s отремонтировал(а) у наемника %s предмет %s, насколько это было возможно.",
};

// the country and its noun in the game
CHAR16 pCountryNames[][MAX_TOWN_NAME_LENGHT] =
{
#ifdef JA2UB
	u"Тракону",
	u"Траконец",
#else
	u"Арулько",
	u"Арулькиец",
#endif
};

// the names of the towns in the game
CHAR16 pTownNames[MAX_TOWNS][MAX_TOWN_NAME_LENGHT] =
{
	u"",
	u"Омерта",
	u"Драссен",
	u"Альма",
	u"Грам",
	u"Тикса",
	u"Камбрия",
	u"Сан-Мона",
	u"Эстони",
	u"Орта",
	u"Балайм",
	u"Медуна",
	u"Читзена",
};

// the types of time compression. For example: is the timer paused? at normal speed, 5 minutes per second, etc.
// min is an abbreviation for minutes

STR16 sTimeStrings[] =
{
	u"Пауза",
	u"Норма",
	u"5 мин",
	u"30 мин",
	u"60 мин",
	u"6 часов",
};


// Assignment Strings: what assignment does the merc  have right now? For example, are they on a squad, training, 
// administering medical aid (doctor) or training a town. All are abbreviated. 8 letters is the longest it can be.

STR16 pAssignmentStrings[] =
{
	u"Отряд 1",
	u"Отряд 2",
	u"Отряд 3",
	u"Отряд 4",
	u"Отряд 5",
	u"Отряд 6",
	u"Отряд 7",
	u"Отряд 8",
	u"Отряд 9",
	u"Отряд 10",
	u"Отряд 11",
	u"Отряд 12",
	u"Отряд 13",
	u"Отряд 14",
	u"Отряд 15",
	u"Отряд 16",
	u"Отряд 17",
	u"Отряд 18",
	u"Отряд 19",
	u"Отряд 20",
	u"На службе",	// on active duty
	u"Медик",	// administering medical aid
	u"Пациент",	// getting medical aid
	u"Транспорт",	// in a vehicle
	u"В пути",	// in transit - abbreviated form
	u"Ремонт",	// repairing
	u"Сканировать частоты",	// scanning for nearby patrols
	u"Практика",	// training themselves  
	u"Ополчение",		// training a town to revolt 
	u"Мобил.гр.", //training moving militia units		//M.Militia
	u"Тренер",	// training a teammate
	u"Ученик",	// being trained by someone else
	u"Носильщик",	// move items 
	u"Штат", // operating a strategic facility			//Staff
	u"Питаться",		// eating at a facility (cantina etc.) 
	u"Отдых", // Resting at a facility					//Rest
	u"Допрос",		// Flugente: interrogate prisoners
	u"Мёртв",	// dead
	u"Недеесп.",	// abbreviation for incapacitated
	u"В плену",	// Prisoner of war - captured
	u"Госпиталь",	// patient in a hospital 
	u"Пуст",	// Vehicle is empty
	u"Осведомитель",// facility: undercover prisoner (snitch)
	u"Пропаганда",	// facility: spread propaganda
	u"Пропаганда",	// facility: spread propaganda (globally)
	u"Слухи",	// facility: gather information
	u"Пропаганда",	// spread propaganda
	u"Слухи",	// gather information
	u"Command",	// militia movement orders							//TODO.Translate
	u"Diagnose", // disease diagnosis	
	u"Treat D.", // treat disease among the population
};


STR16 pMilitiaString[] =
{
	u"Ополчение", // the title of the militia box
	u"Запас", //the number of unassigned militia troops
	u"Нельзя перераспределять ополчение во время боя!",
	u"Здесь присутствуют ополченцы из других секторов. Распустить их по своим прежним позициям?", //Some militia were not assigned to a sector. Would you like to disband them?
};


STR16 pMilitiaButtonString[] =
{
	u"Авто", // auto place the militia troops for the player
	u"Готово", // done placing militia troops
	u"Распустить", // HEADROCK HAM 3.6: Disband militia	//Disband
	u"Распустить всех", // move all milita troops to unassigned pool
};

STR16 pConditionStrings[] = 
{
	u"Отличное",	//the state of a soldier .. excellent health
	u"Хорошее",	//good health
	u"Сносное",	//fair health
	u"Ранен",	//wounded health
	u"Устал",	//tired
	u"Кровоточит", //bleeding to death
	u"Без сознания", //knocked out 
	u"Умирает",	//near death
	u"Мертв",	//dead
};

STR16 pEpcMenuStrings[] =
{
	u"На службе", // set merc on active duty
	u"Пациент", // set as a patient to receive medical aid
	u"Транспорт", // tell merc to enter vehicle
	u"Без эскорта", // let the escorted character go off on their own
	u"Отмена", // close this menu
};


// look at pAssignmentString above for comments

STR16 pPersonnelAssignmentStrings[] =
{
	u"Отряд 1",
	u"Отряд 2",
	u"Отряд 3",
	u"Отряд 4",
	u"Отряд 5",
	u"Отряд 6",
	u"Отряд 7",
	u"Отряд 8",
	u"Отряд 9",
	u"Отряд 10",
	u"Отряд 11",
	u"Отряд 12",
	u"Отряд 13",
	u"Отряд 14",
	u"Отряд 15",
	u"Отряд 16",
	u"Отряд 17",
	u"Отряд 18",
	u"Отряд 19",
	u"Отряд 20",
	u"На службе",
	u"Медик",
	u"Пациент",
	u"Транспорт",
	u"В пути",
	u"Ремонт",
	u"Сканирует радиочастоты",	// radio scan
	u"Практика", 
	u"Ополчение",
	u"Тренирует мобильную группу",	//Training Mobile Militia
	u"Тренер",
	u"Ученик",
	u"Носильщик",	// move items
	u"Работает с населением",			//Facility Staff
	u"Питается",		// eating at a facility (cantina etc.) 
	u"Отдыхает",		//Resting at Facility
	u"Допрашивает пленных",		// Flugente: interrogate prisoners
	u"Мёртв",
	u"Недеесп.",
	u"В плену",
	u"Госпиталь", 
	u"Пуст",	// Vehicle is empty
	u"Осведомитель",	 // facility: undercover prisoner (snitch)
	u"Ведет пропаганду", // facility: spread propaganda
	u"Ведет пропаганду", // facility: spread propaganda (globally)
	u"Собирает слухи", 	 // facility: gather rumours	
	u"Ведет пропаганду", // spread propaganda
	u"Собирает слухи",   // gather information
	u"Commanding Militia",	// militia movement orders			// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// refer to above for comments

STR16 pLongAssignmentStrings[] =
{
	u"Отряд 1",
	u"Отряд 2",
	u"Отряд 3",
	u"Отряд 4",
	u"Отряд 5",
	u"Отряд 6",
	u"Отряд 7",
	u"Отряд 8",
	u"Отряд 9",
	u"Отряд 10",
	u"Отряд 11",
	u"Отряд 12",
	u"Отряд 13",
	u"Отряд 14",
	u"Отряд 15",
	u"Отряд 16",
	u"Отряд 17",
	u"Отряд 18",
	u"Отряд 19",
	u"Отряд 20",
	u"На службе",
	u"Медик",
	u"Пациент",
	u"В транспорте",
	u"В пути",
	u"Ремонтирует",
	u"Сканирует радиочастоты",	// radio scan
	u"Практикуется", 
	u"Тренирует ополчение",
	u"Тренирует мобильную группу",	//Train Mobiles
	u"Тренирует",
	u"Обучается",
	u"Носильщик",	// move items
	u"Работает с населением",		//Staff Facility
	u"Отдыхает в заведении",		//Resting at Facility
	u"Допрашивает пленных",		// Flugente: interrogate prisoners
	u"Мёртв",
	u"Недееспособен",
	u"В плену",
	u"В госпитале", // patient in a hospital 
	u"Без пассажиров",	// Vehicle is empty
	u"Осведомитель",			// facility: undercover prisoner (snitch)
	u"Ведет пропаганду",		// facility: spread propaganda
	u"Ведет пропаганду",		// facility: spread propaganda (globally)
	u"Собирает слухи",			// facility: gather rumours	
	u"Ведет пропаганду",		// spread propaganda
	u"Собирает слухи",			// gather information
	u"Commanding Militia",	// militia movement orders			// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// the contract options

STR16 pContractStrings[] =
{
	u"Изменение контракта:", 
	u"", // a blank line, required
	u"Продлить на 1 день", // offer merc a one day contract extension
	u"Продлить на 7 дней", // 1 week
	u"Продлить на 14 дней", // 2 week
	u"Уволить", // end merc's contract
	u"Отмена", // stop showing this menu
};

STR16 pPOWStrings[] =
{
	u"В плену",  //an acronym for Prisoner of War
	u"??",
};

STR16 pLongAttributeStrings[] =
{
    	u"СИЛА", 
	u"ЛОВКОСТЬ",  
	u"ПРОВОРНОСТЬ", 
	u"ИНТЕЛЛЕКТ", 
	u"МЕТКОСТЬ",
	u"МЕДИЦИНА",
	u"МЕХАНИКА",
	u"ЛИДЕРСТВО",
	u"ВЗРЫВЧАТКА",
	u"УРОВЕНЬ",
};

STR16 pInvPanelTitleStrings[] =
{
	u"Броня", // the armor rating of the merc
	u"Вес", // the weight the merc is carrying
	u"Камуф.", // the merc's camouflage rating
	u"Камуфляж:",
	u"Броня:",
};

STR16 pShortAttributeStrings[] =
{
	u"Прв", // the abbreviated version of : agility
	u"Лов", // dexterity
	u"Сил", // strength
	u"Лид", // leadership
	u"Инт", // wisdom
	u"Опт", // experience level
	u"Мет", // marksmanship skill
	u"Мех", // mechanical skill
	u"Взр", // explosive skill
	u"Мед", // medical skill
};


STR16 pUpperLeftMapScreenStrings[] =
{
	u"Занятие", // the mercs current assignment 
	u"Контракт", // the contract info about the merc
	u"Здоровье", // the health level of the current merc
	u"Боев.дух", // the morale of the current merc
	u"Сост.",	// the condition of the current vehicle
	u"Топливо",	// the fuel level of the current vehicle
};

STR16 pTrainingStrings[] =
{
	u"Тренинг", // tell merc to train self 
    	u"Ополчение", // tell merc to train town 
	u"Тренер", // tell merc to act as trainer
	u"Ученик", // tell merc to be train by other 
};

STR16 pGuardMenuStrings[] =
{
	u"Ведение огня:", // the allowable rate of fire for a merc who is guarding
	u" Агрессивная атака", // the merc can be aggressive in their choice of fire rates
	u" Беречь патроны", // conserve ammo 
	u" Воздержаться от стрельбы", // fire only when the merc needs to 
	u"Другие параметры:", // other options available to merc
	u" Может отступить", // merc can retreat
	u" Может искать укрытие",  // merc is allowed to seek cover
	u" Может помочь команде", // merc can assist teammates
	u"Готово", // done with this menu
	u"Отмена", // cancel this menu
};

// This string has the same comments as above, however the * denotes the option has been selected by the player

STR16 pOtherGuardMenuStrings[] =
{
	u"Ведение огня:",
	u" *Агрессивная атака*",
	u" *Беречь патроны*",
	u" *Воздержаться от стрельбы*",
	u"Другие параметры:",
	u" *Может отступить*",
	u" *Может искать укрытие*",
	u" *Может помочь команде*",
	u"Готово",
	u"Отмена",
};

STR16 pAssignMenuStrings[] =
{
	u"На службе", // merc is on active duty
	u"Медик", // the merc is acting as a doctor
	u"Disease", // merc is a doctor doing diagnosis				// TODO.Translate
	u"Пациент", // the merc is receiving medical attention
	u"Машина", // the merc is in a vehicle
	u"Ремонт", // the merc is repairing items 
	u"Радио", // Flugente: the merc is scanning for patrols in neighbouring sectors
	u"Осведомитель", // anv: snitch actions
	u"Обучение", // the merc is training
	u"Носильщик",	// move items
	u"Занятия", // the merc is using/staffing a facility	//Facility
	u"Отмена", // cancel this menu
};

//lal
STR16 pMilitiaControlMenuStrings[] =
{
	u"В атаку", // set militia to aggresive
	u"Держать оборону", // set militia to stationary
	u"Отступать", // retreat militia
	u"За мной", // retreat militia
	u"Ложись", // retreat militia	
	u"Присесть",
	u"В укрытие",
	u"Все в атаку", 
	u"Всем держать оборону",
	u"Всем отступать",
	u"Все за мной",
	u"Всем рассеяться",
	u"Всем залечь",
	u"Всем присесть",
	u"Всем в укрытие",
	//L"Всем искать предметы",
	u"Отмена", // cancel this menu
};

//Flugente
STR16 pTraitSkillsMenuStrings[] =
{
	// radio operator
	u"Артналет",
	u"Постановка помех",
	u"Сканировать радиочастоты",
	u"Прослушивать",
	u"Вызвать подкрепления",
	u"Выключить радиостанцию",

	// various
	u"Наблюдатель",
};

//Flugente: short description of the above skills for the skill selection menu
STR16 pTraitSkillsMenuDescStrings[] =
{
	// radio operator
	u"Вызвать артиллерийский удар из сектора...",
	u"Заполнить эфир помехами, чтобы сделать невозможным использование средств связи.",
	u"Искать источник помех.",
	u"Использовать радиопрослушку для обнаружения противника.",
	u"Вызвать подкрепления из соседних секторов.",
	u"Выключить радиостанцию для экономии батарей.",

	// various
	u"Наблюдать за местностью, чтобы обеспечить более меткую стрельбу своим снайперам.",
};

STR16 pTraitSkillsDenialStrings[] =
{
	u"Требуется:\n",
	u" - %d AP\n",
	u" - %s\n",
	u" - %s или выше\n",
	u" - %s или выше или\n",
	u" - %d минут на подготовку\n",
	u" - позиции минометов в соседних секторах\n",
	u" - %s |и|л|и %s |и %s или %s или выше\n"
	u" - одержимость бесами",
};

STR16 pSkillMenuStrings[] =	// TODO.Translate
{
	u"Militia",
	u"Other Squads",
	u"Cancel",
	u"%d Militia",

	u"All Militia",
};

STR16 pSnitchMenuStrings[] =
{
	// snitch
	u"Осведомитель в отряде",
	u"Городское назначение",	
	u"Отмена",
};

STR16 pSnitchMenuDescStrings[] =
{
	// snitch
	u"Обсудить поведение осведомителя по отношению к его команде.",
	u"Взять задание в этом секторе.",
	u"Отмена",
};

STR16 pSnitchToggleMenuStrings[] =
{
	// toggle snitching
	u"Сообщать о недовольстве",
	u"Не сообщать",
	u"Предотвращать нарушения",
	u"Игнорировать нарушения",
	u"Отмена",
};

STR16 pSnitchToggleMenuDescStrings[] =
{
	u"Сообщать командиру обо всех недовольных.",
	u"Ничего не сообщать.",
	u"Предотвращать попытки воровства и наркомании.",
	u"Не обращать внимания на нарушения.",
	u"Отмена",
};

STR16 pSnitchSectorMenuStrings[] =
{
	// sector assignments
	u"Вести пропаганду",
	u"Собирать слухи",
	u"Отмена",
};

STR16 pSnitchSectorMenuDescStrings[] =
{
	u"Прославлять действия наемников для повышения лояльности. ",
	u"Тщательно собирать любые слухи о действиях противника.",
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

STR16 pPrisonerMenuDescStrings[] =	// TODO.Translate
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
	u"%s был уличен как осведомитель, но вовремя сумел заметить это и выбраться живым.",
	u"%s был уличен как осведомитель, но сумел разрядить обстановку и выбраться живым.",
	u"%s был уличен как осведомитель, но сумел избежать покушения.",
	u"%s был уличен как осведомитель, но охрана сумела предотвратить насилие.",

	u"%s был уличен как осведомитель и почти утоплен другими заключенными, но охрана успела вмешаться.",
	u"%s был уличен как осведомитель и чуть не забит до смерти, прежде чем охрана вмешалась.",
	u"%s был уличен как осведомитель и едва не заколот, но охрана успела вмешаться.",
	u"%s был уличен как осведомитель и чуть не задушен, но охрана успела вмешаться.",

	u"%s был уличен как осведомитель и утоплен в сортире другими заключенными.",
	u"%s был уличен как осведомитель и забит до смерти другими заключенными.",
	u"%s был уличен как осведомитель и заколот насмерть другими заключенными.",
	u"%s был уличен как осведомитель и задушен другими заключенными.",
};

STR16 pSnitchGatheringRumoursResultStrings[] =
{
	u"%s собрал(а) слухи об активности противника в %d секторах.",

};

STR16 pRemoveMercStrings[] =
{
	u"Убрать бойца", // remove dead merc from current team
	u"Отмена",
};

STR16 pAttributeMenuStrings[] =
{
	u"Здоровье",
	u"Проворность",
	u"Ловкость",
	u"Сила",
	u"Лидерство",
	u"Меткость",
	u"Механика",
	u"Взрывчатка",
	u"Медицина",
	u"Отмена",
};

STR16 pTrainingMenuStrings[] =
{
 u"Практика", // train yourself 
 u"Ополчение", // train the town 
 u"Мобил. группа",		//Mobile Militia
 u"Тренер", // train your teammates 
 u"Ученик",  // be trained by an instructor 
 u"Отмена", // cancel this menu
};


STR16 pSquadMenuStrings[] =
{
	u"Отряд  1",
	u"Отряд  2",
	u"Отряд  3",
	u"Отряд  4",
	u"Отряд  5",
	u"Отряд  6",
	u"Отряд  7",
	u"Отряд  8",
	u"Отряд  9",
	u"Отряд 10",
	u"Отряд 11",
	u"Отряд 12",
	u"Отряд 13",
	u"Отряд 14",
	u"Отряд 15",
	u"Отряд 16",
	u"Отряд 17",
	u"Отряд 18",
	u"Отряд 19",
	u"Отряд 20",
	u"Отмена",
};

STR16 pPersonnelTitle[] =
{
	u"Команда", // the title for the personnel screen/program application
};

STR16 pPersonnelScreenStrings[] =
{
	u"Здоровье:",		// health of merc
	u"Проворность:", 
	u"Ловкость:",
	u"Сила:",
	u"Лидерство:",
	u"Интеллект:",
	u"Опыт:",		// experience level
	u"Меткость:", 
	u"Механика:",
	u"Взрывчатка:",
	u"Медицина:",
	u"Мед. депозит:",	// amount of medical deposit put down on the merc
	u"До конца контракта:",	// cost of current contract
	u"Убил врагов:",	// number of kills by merc
	u"Помог убить:",	// number of assists on kills by merc
	u"Гонорар за день:",	// daily cost of merc
	u"Общая цена услуг:",	// total cost of merc
	u"Контракт:",		// cost of current contract
	u"У вас на службе:",	// total service rendered by merc
	u"Задолж. жалования:",	// amount left on MERC merc to be paid
	u"Процент попаданий:",	// percentage of shots that hit target
	u"Боёв:", 		// number of battles fought
	u"Ранений:",		// number of times merc has been wounded
	u"Навыки:",
	u"Нет навыков",
	u"Достижения:", //Achievements
};

// SANDRO - helptexts for merc records
STR16 pPersonnelRecordsHelpTexts[] =
{
	u"Элиты: %d\n",
	u"Солдат: %d\n",
	u"Полиции: %d\n",
	u"Враждебных граждан: %d\n",
	u"Животных: %d\n",
	u"Танков: %d\n", 
	u"Других объектов: %d\n",

	u"Своим: %d\n",
	u"Ополчению: %d\n",
	u"Другим: %d\n",

	u"Выпущено пуль: %d\n",
	u"Выпущено ракет: %d\n",
	u"Брошено гранат: %d\n",
	u"Брошено ножей: %d\n",
	u"Ударов ножом: %d\n",
	u"Ударов кулаками: %d\n",
	u"Удачных попаданий: %d\n",

	u"Замков взломано: %d\n",
	u"Замков сорвано: %d\n",
	u"Ловушек обезврежено: %d\n",
	u"Взрывчатки взорвано: %d\n",
	u"Предметов отремонтированно: %d\n",
	u"Предметов собрано: %d\n",
	u"Вещей украдено: %d\n",
	u"Ополченцев натренировано: %d\n",
	u"Бойцов перевязано: %d\n",
	u"Заданий: %d\n",
	u"Встречено информаторов: %d\n",
	u"Секторов разведано: %d\n",
	u"Предотвращено засад: %d\n",	//Ambushes Prevented
	u"Заданий жителей выполнено: %d\n",

	u"Тактических сражений: %d\n",
	u"Автобитв: %d\n",
	u"Количество отступлений: %d\n",
	u"Попаданий в засады: %d\n",
	u"Крупнейшая битва: %d врагов\n",

	u"Огнестрельных ран: %d\n",
	u"Ножевых ран: %d\n",
	u"Пропущенных ударов: %d\n",
	u"Подорвался: %d\n",
	u"Ухудшений параметров: %d\n",
	u"Перенёс хир. операций: %d\n",	//Surgeries undergone
	u"Травм на производстве: %d\n",	//Facility Accidents

	u"Характер:",
	u"Недостаток:",

	u"По жизни:",	//Attitudes For old traits display instead of "Character:"!

	u"Зомби: %d\n",

	u"Биография:",
	u"Характер:", 
};


//These string correspond to enums used in by the SkillTrait enums in SoldierProfileType.h
STR16 gzMercSkillText[] = 
{
	u"Нет навыка",
	u"Взлом замков",
	u"Рукопашный бой",
	u"Электроника",
	u"Ночные операции", 
	u"Метание",
	u"Инструктор",
	u"Тяжелое оружие",
	u"Автоматическое оружие",
	u"Скрытность",
	u"Ловкач",
	u"Воровство",
	u"Боевые искусства",
	u"Холодное оружие",
	u"Снайпер", 
	u"Камуфляж",
	u"(Эксперт)",
};

//////////////////////////////////////////////////////////
// SANDRO - added this
STR16 gzMercSkillTextNew[] = 
{
	// Major traits
	u"Нет навыка",	//No Skill
	u"Автоматчик",	//Auto Weapons
	u"Гренадёр",	//Heavy Weapons
	u"Стрелок",	//Marksman
	u"Охотник",	//Hunter
	u"Ковбой",	//Gunslinger
	u"Боксёр",	//Hand to Hand
	u"Старшина",	//Deputy
	u"Механик-электронщик",	//Technician
	u"Санитар",	//Paramedic
	// Minor traits
	u"Ловкач",	//Ambidextrous
	u"Мастер клинка",	//Melee
	u"Мастер по метанию",	//Throwing
	u"Ночник",	//Night Ops
	u"Бесшумный убийца",	//Stealthy
	u"Спортсмен",	//Athletics
	u"Культурист",	//Bodybuilding
	u"Подрывник",	//Demolitions
	u"Инструктор",	//Teaching
	u"Разведчик",	//Scouting
	// covert ops is a major trait that was added later
	u"Лазутчик",		// 20
	// new minor traits
	u"Радист",	// 21
	u"Осведомитель",	// 22

	// second names for major skills
	u"Пулемётчик",	//Machinegunner
	u"Артиллерист",	//Bombardier
	u"Снайпер",	//Sniper
	u"Рейнджер",	//Ranger
	u"Пистолетчик",	//Gunfighter
	u"Боевые искусства",	//Martial Arts
	u"Командир",	//Squadleader
	u"Инженер",	//Engineer
	u"Доктор",	//Doctor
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
	u"Шпион",			// 42
	u"Placeholder",		// for radio operator (minor trait)
	u"Placeholder",		// for snitch(minor trait)
	u"Ещё...",
	u"различные",		// for VARIOUSSKILLS	
};
//////////////////////////////////////////////////////////

// This is pop up help text for the options that are available to the merc

STR16 pTacticalPopupButtonStrings[] =
{
	u"Встать/Идти (|S)", 
	u"Присесть/Гусиный шаг (|C)",
	u"Стоять/Бежать (|R)",
	u"Лечь/Ползти (|P)",
	u"Поворот (|L)",
	u"Действие",
	u"Поговорить",
	u"Осмотреть (|C|t|r|l)",

	// Pop up door menu
	u"Открыть",
	u"Искать ловушки", 
	u"Вскрыть отмычками", 
	u"Открыть cилой",
	u"Обезвредить",
	u"Запереть",
	u"Отпереть",
	u"Использовать заряд взрывчатки", 
	u"Взломать ломом",
	u"Отмена (|E|s|c)",
	u"Закрыть",
};

// Door Traps. When we examine a door, it could have a particular trap on it. These are the traps.

STR16 pDoorTrapStrings[] =
{
	u"нет ловушки",
	u"бомба-ловушка",
	u"электроловушка",
	u"сирена",
	u"сигнализация",
};

// Contract Extension. These are used for the contract extension with AIM mercenaries.

STR16 pContractExtendStrings[] =
{
	u"1 день",
	u"7 дней",
	u"14 дней",
};

// On the map screen, there are four columns. This text is popup help text that identifies the individual columns.

STR16 pMapScreenMouseRegionHelpText[] =
{
	u"Выбрать наемника",
	u"Отдать приказ",
	u"Проложить путь движения",
	u"Контракт наемника (|C)",
	u"Местонахождение бойца",
	u"Спать", 
};

// volumes of noises 

STR16 pNoiseVolStr[] =
{
	u"ТИХИЙ",
	u"ЧЕТКИЙ",
	u"ГРОМКИЙ",
	u"ОЧЕНЬ ГРОМКИЙ",
};

// types of noises 

STR16 pNoiseTypeStr[] = // OBSOLETE
{
	u"НЕЗНАКОМЫЙ",
	u"ЗВУК ШАГОВ",
	u"СКРИП",
	u"ВСПЛЕСК",
	u"УДАР",
	u"ВЫСТРЕЛ",
	u"ВЗРЫВ",
	u"КРИК",
	u"УДАР",
	u"УДАР",
	u"ЗВОН",
	u"ГРОХОТ",
};

// Directions that are used to report noises

STR16 pDirectionStr[] = 
{
	u"c СЕВЕРО-ВОСТОКА",
	u"c ВОСТОКА",
	u"c ЮГО-ВОСТОКА",
	u"c ЮГА",
	u"c ЮГО-ЗАПАДА",
	u"c ЗАПАДА",
	u"c СЕВЕРО-ЗАПАДА",
	u"c СЕВЕРА",
};

// These are the different terrain types. 

STR16 pLandTypeStrings[] =
{
	u"Город",
	u"Дорога",
	u"Равнина",
	u"Пустыня",
	u"Прерия",
	u"Лес",	 
	u"Болото",
	u"Вода",	
	u"Холмы",
	u"Непроходимо",
	u"Река",	//river from north to south
	u"Река",	//river from east to west
	u"Чужая страна",
	//NONE of the following are used for directional travel, just for the sector description.
	u"Тропики",
	u"Ферма",
	u"Поля, дорога",
	u"Леса, дорога",
	u"Ферма, дорога",
	u"Тропики, дорога",
	u"Леса, дорога",
	u"Побережье",
	u"Горы, дорога",
	u"Берег, дорога",
	u"Пустыня, дорога",
	u"Болота, дорога",
	u"Прерия, ПВО", 
	u"Пустыня, ПВО",
	u"Тропики, ПВО",
	u"Медуна, ПВО",
	
	//These are descriptions for special sectors
	u"Госпиталь Камбрии",
	u"Аэропорт Драссена",
	u"Аэропорт Медуны",
	u"База ПВО",
	u"Место заправки",
	u"Убежище повстанцев",	//The rebel base underground in sector A10
	u"Подвалы Тиксы",	//The basement of the Tixa Prison (J9)
	u"Логово тварей",	//Any mine sector with creatures in it
	u"Подвалы Орты",	//The basement of Orta (K4)
	u"Туннель",		//The tunnel access from the maze garden in Meduna 
	//leading to the secret shelter underneath the palace
	u"Убежище",		//The shelter underneath the queen's palace
	u"",			//Unused
};

STR16 gpStrategicString[] =
{
	u"",	//Unused
	u"%s замечен в секторе %c%d, и другой отряд уже на подходе.",	//STR_DETECTED_SINGULAR
	u"%s замечен в секторе %c%d, и остальные отряды уже на подходе.",	//STR_DETECTED_PLURAL
	u"Желаете дождаться прибытия остальных?",													//STR_COORDINATE

	//Dialog strings for enemies.

	u"Враг предлагает вам сдаться.",			//STR_ENEMY_SURRENDER_OFFER
	u"Оставшиеся без сознания бойцы попали в плен.",	//STR_ENEMY_CAPTURED

	//The text that goes on the autoresolve buttons							

	u"Отступить", 		//The retreat button		//STR_AR_RETREAT_BUTTON
	u"OK",		//The done button			//STR_AR_DONE_BUTTON

	//The headers are for the autoresolve type (MUST BE UPPERCASE)

	u"ОБОРОНА",								//STR_AR_DEFEND_HEADER
	u"АТАКА",								//STR_AR_ATTACK_HEADER
	u"ВСТРЕЧА",								//STR_AR_ENCOUNTER_HEADER
	u"Сектор",		//The Sector A9 part of the header		//STR_AR_SECTOR_HEADER

	//The battle ending conditions						

	u"ПОБЕДА!",					//STR_AR_OVER_VICTORY
	u"ПОРАЖЕНИЕ!",					//STR_AR_OVER_DEFEAT
	u"СДАЛСЯ!",					//STR_AR_OVER_SURRENDERED
	u"ПЛЕНЁН!",					//STR_AR_OVER_CAPTURED
	u"ОТСТУПИЛ!",					//STR_AR_OVER_RETREATED

	//These are the labels for the different types of enemies we fight in autoresolve.

	u"Ополченец",					//STR_AR_MILITIA_NAME,
	u"Элита",					//STR_AR_ELITE_NAME,
	u"Солдат",					//STR_AR_TROOP_NAME,
	u"Полиция",					//STR_AR_ADMINISTRATOR_NAME,
	u"Рептион",					//STR_AR_CREATURE_NAME,

	//Label for the length of time the battle took

	u"Прошло времени",				//STR_AR_TIME_ELAPSED,

	//Labels for status of merc if retreating.  (UPPERCASE)			

	u"ОТСТУПИЛ",					//STR_AR_MERC_RETREATED,
	u"ОТСТУПАЕТ",					//STR_AR_MERC_RETREATING,
	u"ОТСТУПИТЬ",					//STR_AR_MERC_RETREAT,

	//PRE BATTLE INTERFACE STRINGS 
	//Goes on the three buttons in the prebattle interface.  The Auto resolve button represents
	//a system that automatically resolves the combat for the player without having to do anything.
	//These strings must be short (two lines -- 6-8 chars per line)

	u"Авто битва",					//STR_PB_AUTORESOLVE_BTN,
	u"Перейти в сектор",				//STR_PB_GOTOSECTOR_BTN,
	u"Уйти из сектора",				//STR_PB_RETREATMERCS_BTN,

	//The different headers(titles) for the prebattle interface.
	u"ВСТРЕЧА С ВРАГОМ",				//STR_PB_ENEMYENCOUNTER_HEADER,
	u"НАСТУПЛЕНИЕ ВРАГА",				//STR_PB_ENEMYINVASION_HEADER, // 30
	u"ВРАЖЕСКАЯ ЗАСАДА",				//STR_PB_ENEMYAMBUSH_HEADER
	u"ВРАЖЕСКИЙ СЕКТОР",				//STR_PB_ENTERINGENEMYSECTOR_HEADER
	u"АТАКА ТВАРЕЙ",				//STR_PB_CREATUREATTACK_HEADER
	u"ЗАСАДА КОШЕК-УБИЙЦ",				//STR_PB_BLOODCATAMBUSH_HEADER
	u"ВХОД В ЛОГОВИЩЕ КОШЕК-УБИЙЦ",			//STR_PB_ENTERINGBLOODCATLAIR_HEADER

	//Various single words for direct translation.  The Civilians represent the civilian
	//militia occupying the sector being attacked.  Limited to 9-10 chars

	u"Локация",
	u"Враг",
	u"Наемники",
	u"Ополчение",
	u"Рептионы",
	u"Кошки-убийцы",
	u"Сектор",
	u"Нет",			//If there are no uninvolved mercs in this fight.
	u"Н/Д",			//Acronym of Not Applicable
	u"д",			//One letter abbreviation of day
	u"ч",			//One letter abbreviation of hour

	//TACTICAL PLACEMENT USER INTERFACE STRINGS
	//The four buttons 

	u"Отмена",
	u"Случайно",
	u"Группой",
	u"B aтaку!",

	//The help text for the four buttons.  Use \n to denote new line (just like enter).

	u"Убирает все позиции бойцов \nи позволяет заново расставить их. (|C)", 
	u"При каждом нажатии распределяет \nбойцов случайным образом. (|S)",
	u"Позволяет выбрать место, \nгде сгруппировать ваших бойцов. (|G)",
	u"Нажмите эту кнопку, когда завершите \nвыбор позиций для бойцов. (|В|в|о|д)",
	u"Вы должны разместить всех своих бойцов \nперед тем, как начать бой.",

	//Various strings (translate word for word)

	u"Сектор",
	u"Выбор точек входа",

	//Strings used for various popup message boxes.  Can be as long as desired.

	u"Препятствие. Место недоступно. Попробуйте пройти другим путем.",
	u"Поместите бойцов в незатененную часть карты.",

	//This message is for mercs arriving in sectors.  Ex:  Red has arrived in sector A9.
	//Don't uppercase first character, or add spaces on either end.

	u"прибыл(а) в сектор", 

	//These entries are for button popup help text for the prebattle interface.  All popup help
	//text supports the use of \n to denote new line.  Do not use spaces before or after the \n.
	u"Автоматически просчитывает бой\nбез загрузки карты. (|A)",
	u"Нельзя включить автобой\nво время нападения.",
	u"Войти в сектор, чтобы атаковать врага. (|E)",
	u"Отступить отрядом в предыдущий сектор. (|R)",				//singular version
	u"Всем отрядам отступить в предыдущий сектор. (|R)", //multiple groups with same previous sector

	//various popup messages for battle conditions.  

	//%c%d is the sector -- ex:  A9
	u"Враги атаковали ваших ополченцев в секторе %c%d.",
	//%c%d сектор -- напр:  A9
	u"Твари атаковали ваших ополченцев в секторе %c%d.",
	//1st %d refers to the number of civilians eaten by monsters,  %c%d is the sector -- ex:  A9
	//Note:  the minimum number of civilians eaten will be two.
	u"Твари убили %d гражданских во время атаки сектора %s.",
	//%s is the sector location -- ex:  A9: Omerta
	u"Враги атаковали ваших наемников в секторе %s. Ни один из ваших бойцов не в состоянии сражаться!",
	//%s is the sector location -- ex:  A9: Omerta
	u"Твари атаковали ваших наемников в секторе %s. Ни один из ваших бойцов не в состоянии сражаться!",

	// Flugente: militia movement forbidden due to limited roaming	// TODO.Translate
	u"Militia cannot move here (RESTRICT_ROAMING = TRUE).",
	u"War room isn't staffed - militia move aborted!",
};

STR16 gpGameClockString[] = 
{
	//This is the day represented in the game clock.  Must be very short, 4 characters max.
	u"День",	
};

//When the merc finds a key, they can get a description of it which 
//tells them where and when they found it.
STR16 sKeyDescriptionStrings[2] =
{
	u"Найдено в секторе:",
	u"Найдено за день:",
};

//The headers used to describe various weapon statistics.

CHAR16		gWeaponStatsDesc[][ 19 ] =
{
	// HEADROCK: Changed this for Extended Description project
	u"Состояние:",
	u"Вес:", 
	u"Нужно ОД",	
	u"Дист:",		// Range
	u"Урон:",		// Damage
	u"Всего:", 		// Number of bullets left in a magazine
	u"ОД:",			// abbreviation for Action Points
	u"=",
	u"=",
						//Lal: additional strings for tooltips
	u"Точность:",	//9
	u"Дист:",		//10	
	u"Урон:", 	//11
	u"Вес:",		//12
	u"Оглушение:",//13
	// HEADROCK: Added new strings for extended description ** REDUNDANT **
	u"Навеска:",	//14	//Attachments
	u"AUTO/5:",		//15
	u"Осталось патрон:",		//16	//Remaining ammo

	u"Предустановка:",	//17 //WarmSteel - So we can also display default attachments
	u"Нагар:",	// 18
	u"Место:", // 19 //space left on Molle items

};

// HEADROCK: Several arrays of tooltip text for new Extended Description Box
STR16		gzWeaponStatsFasthelpTactical[ 33 ] =
{
	u"|Д|а|л|ь|н|о|с|т|ь\n \nФактическая дальность стрельбы из этого оружия.\nСтрельба с расстояний, превышающих данный показатель,\nбудет осуществляться со значительными штрафами\nна точность.\n \nБольше - лучше.",
	u"|У|р|о|н\n \nПоказатель потенциального урона оружия.\nПопадание в незащищенную цель нанесет ей\nпримерно столько единиц урона.\n \nБольше - лучше.",
	u"|Т|о|ч|н|о|с|т|ь\n \nПоказатель исходного бонуса (или штрафа!)\nк точности, присущего этому оружию благодаря\nего удачному (или неудачному) дизайну.\n \nБольше - лучше.",
	u"|У|р|о|в|н|и |п|р|и|ц|е|л|и|в|а|н|и|я\n \nМаксимальное число кликов прицеливания,\nвозможных при использовании этого оружия.\n \nС каждым кликом прицеливания атака\nстановится более точной.\n \nБольше - лучше.",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|р|и|ц|е|л|и|в|а|н|и|я\n \nФиксированный модификатор, меняющий\nэффективность каждого клика прицеливания\nпри использовании этого оружия.\n \nБольше - лучше.",
	u"|М|и|н|. |р|а|с|с|т|о|я|н|и|е |д|л|я |б|о|н|у|с|а |п|р|и |п|р|и|ц|е|л|и|в|а|н|и|и\n \nМинимальное расстояние до цели, при котором\nк этому оружию может применяться\nмодификатор прицеливания.\n \nЕсли цель находится ближе, чем\nэтот показатель, то эффективность каждого\nклика прицеливания будет неизменной.\n \nМеньше - лучше.",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|о|п|а|д|а|н|и|я\n \nФиксированный модификатор шанса попадания\nпри любой атаке из этого оружия.\n \nБольше - лучше.",
	u"|О|п|т|и|м|а|л|ь|н|а|я |д|а|л|ь|н|о|с|т|ь |л|а|з|е|р|а\n \nДальность (в тайлах), в пределах которой\nлазерный целеуказатель, установленный на оружии,\nбудет работать с максимальной эффективностью.\n \nПри стрельбе с расстояний, превышающих данный показатель,\nцелеуказатель будет давать меньший бонус или\nне будет давать его вовсе.\n \nБольше - лучше.",
	u"|С|к|р|ы|т|а|я |в|с|п|ы|ш|к|а |в|ы|с|т|р|е|л|а\n \nПоявление этой иконки означает, что\nоружие не производит вспышки при выстреле.\nЭто позволяет стрелку оставаться незамеченным.",
	u"|Г|р|о|м|к|о|с|т|ь\n \nЭто расстояние в тайлах, на которое распространяется\nзвук стрельбы. В пределах этого расстояния\nвраги смогут услышать звук вашего выстрела.\n \nМеньше - лучше.",
	u"|Н|а|д|ё|ж|н|о|с|т|ь\n \nОпределяет, как быстро состояние этого\nоружия ухудшается при использовании.\n \nБольше - лучше.",
	u"|Л|ё|г|к|о|с|т|ь |п|о|ч|и|н|к|и\n \nОпределяет сложность починки этого оружия,\nа также то, кто сможет полностью починить его.\nЗеленый - может починить кто угодно.\n \nЖелтый - только техники и некоторые NPC\nмогут починить его свыше порога ремонта.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
	u"",	//12
	u"ОД на вскидывание",						//APs to ready
	u"ОД на 1 выстрел",							//APs to fire Single
	u"ОД на огонь с отсечкой",					//APs to fire Burst
	u"ОД на огонь очередью",					//APs to fire Auto
	u"ОД на замену магазина",					//APs to Reload
	u"ОД на досылку патрона",					//APs to Reload Manually
	u"Штраф за отдачу при\nстрельбе очередью c отсечкой\n(меньше - лучше)",	//19		//Burst Penalty (Lower is better)
	u"Бонус от сошек\n(при стрельбе лёжа)",				//Bipod Modifier
	u"Выстрелов в автоматическом\nрежиме за 5 ОД",			//Autofire shots per 5 AP
	u"Штраф за отдачу при \nстрельбе очередью \n(меньше - лучше)",	//Autofire Penalty (Lower is better)
	u"Штраф за отдачу при\nстрельбе очередью\n(c отсечкой/без) (меньше - лучше)",	//Burst/Auto Penalty	//23
	u"ОД на бросок",						//APs to Throw
	u"ОД на выстрел",						//APs to Launch
	u"ОД на удар ножом",						//APs to Stab
	u"Не стреляет одиночными!",					//No Single Shot!
	u"Нет отсечки патрона!",					//No Burst Mode!
	u"Нет автоматического режима!",					//No Auto Mode!
	u"ОД на удар",							//APs to Bash
    	u"",
	u"|Л|ё|г|к|о|с|т|ь |п|о|ч|и|н|к|и\n \nОпределяет сложность починки этого оружия,\nа также то, кто сможет полностью починить его.\nЗеленый - может починить кто угодно.\n \nЖелтый - только некоторые NPC\nмогут починить его свыше порога ремонта.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
};

STR16		gzMiscItemStatsFasthelp[ 35 ] =
{
	u"Модификатор размера предмета\n(меньше - лучше)",							//Item Size Modifier (Lower is better)
	u"Модификатор надёжности",												//Reliability Modifier
	u"Модификатор шумности\n(меньше - лучше)",									//Loudness Modifier (Lower is better)
	u"Скрывает вспышку",														//Hides Muzzle Flash
	u"Модификатор сошек",														//Bipod Modifier
	u"Модификатор дальности",													//Range Modifier
	u"Модификатор точности",													//To-Hit Modifier
	u"Оптимальная дальность лазера",											//Best Laser Range
	u"Модификатор бонусов оптики",												//Aiming Bonus Modifier
	u"Модификатор очереди с отсечкой",											//Burst Size Modifier
	u"Модификатор штрафа за отдачу\nпри стрельбе c отсечкой\n(больше - лучше)",	//Burst Penalty Modifier (Higher is better)
	u"Модификатор штрафа за отдачу\nпри стрельбе очередью\n(больше - лучше)",	//Auto-Fire Penalty Modifier (Higher is better)
	u"Модификатор ОД",														//AP Modifier
	u"Модификатор ОД\nна очередь с отсечкой\n(меньше - лучше)",					//AP to Burst Modifier (Lower is better)
	u"Модификатор ОД\nна очередь без отсечки\n(меньше - лучше)",					//AP to Auto-Fire Modifier (Lower is better)
	u"Модификатор ОД на вскидывание\n(меньше - лучше)",						//AP to Ready Modifier (Lower is better)
	u"Модификатор ОД\nна замену магазина\n(меньше - лучше)",					//AP to Reload Modifier (Lower is better)
	u"Модификатор размера магазина",											//Magazine Size Modifier
	u"Модификатор ОД на выстрел\n(меньше - лучше)",							//AP to Attack Modifier (Lower is better)
	u"Модификатор урона",														//Damage Modifier
	u"Модификатор урона\nв ближнем бою", 										//Melee Damage Modifier
	u"Камуфляж 'Лес'",
	u"Камуфляж 'Город'",
	u"Камуфляж 'Пустыня'",
	u"Камуфляж 'Снег'",
	u"Модификатор скрытности", // 25
	u"Модификатор диапазона\nслышимости",
	u"Модификатор диапазона\nвидимости",
	u"Модификатор диапазона\nвидимости днём",
	u"Модификатор диапазона\nвидимости ночью",
	u"Модификатор диапазона\nвидимости при ярком освещении", //30
	u"Модификатор диапазона\nвидимости в пещере",
	u"Туннельное зрение\n(меньше - лучше)",										//Tunnel Vision Percentage (Lower is better)
	u"Минимальное расстояние\nдля бонуса при прицеливании",					//Minimum Range for Aiming Bonus
	u"Зажмите |C|t|r|l для сравнения предметов",									// item compare help text 
};

// HEADROCK: End new tooltip text

// HEADROCK HAM 4: New condition-based text similar to JA1.
STR16 gConditionDesc[] =
{
	u"В ",	//In 
	u"ИДЕАЛЬНОМ",
	u"ОТЛИЧНОМ",
	u"ХОРОШЕМ",	//GOOD
	u"НОРМАЛЬНОМ",	//FAIR
	u"ПЛОХОМ",	//POOR
	u"УЖАСНОМ",	//BAD
	u"НЕРАБОЧЕМ",
	u" состоянии."
};

//The headers used for the merc's money.

CHAR16 gMoneyStatsDesc[][ 14 ] =
{
	u"Кол-во",
	u"Осталось:", //this is the overall balance
	u"Кол-во",
	u"Отделить:", //the amount he wants to separate from the overall balance to get two piles of money

	u"Текущий",
	u"Баланс:",
	u"Снимаемая",
	u"Сумма:",
};

//The health of various creatures, enemies, characters in the game. The numbers following each are for comment
//only, but represent the precentage of points remaining. 

CHAR16 zHealthStr[][13] =
{
	u"УМИРАЕТ",		//	>= 0
	u"КРИТИЧЕН", 		//	>= 15
	u"ПЛОХ",		//	>= 30
	u"РАНЕН",    	//	>= 45
	u"ЗДОРОВ",    	//	>= 60
	u"СИЛЕН",     	// 	>= 75
	u"ОТЛИЧНО",		// 	>= 90
	u"ЗАХВАЧЕН",
};

STR16 gzHiddenHitCountStr[1] =
{
	u"?",	
};

STR16	gzMoneyAmounts[6] = 
{ 
	u"1000$",
	u"100$",
	u"10$",
	u"Снять",
	u"Разделить",
	u"Взять",
};

// short words meaning "Advantages" for "Pros" and "Disadvantages" for "Cons."
CHAR16		gzProsLabel[10] = 
{
	u"+",
};

CHAR16		gzConsLabel[10] = 
{
	u"-",
};

//Conversation options a player has when encountering an NPC
CHAR16 zTalkMenuStrings[6][ SMALL_STRING_LENGTH ] =
{
	u"Повторить", 	//meaning "Repeat yourself"
	u"Дружественно",		//approach in a friendly
	u"Напрямую",		//approach directly - let's get down to business
	u"Угрожать",		//approach threateningly - talk now, or I'll blow your face off
	u"Дать",		
	u"Нанять",
};

//Some NPCs buy, sell or repair items. These different options are available for those NPCs as well.
CHAR16 zDealerStrings[4][ SMALL_STRING_LENGTH ]=
{
	u"Купить/Продать",
	u"Купить",
	u"Продать",
	u"Ремонтировать",
};

CHAR16 zDialogActions[1][ SMALL_STRING_LENGTH ] = 
{
	u"До встречи",
};


//These are vehicles in the game.

STR16 pVehicleStrings[] =
{
 u"Эльдорадо",
 u"Хаммер", // a hummer jeep/truck -- military vehicle
 u"Фургон",
 u"Джип",
 u"Танк",
 u"Вертолёт",
};

STR16 pShortVehicleStrings[] =
{
	u"Эльдор",
	u"Хаммер",			// the HMVV
	u"Фургон",
	u"Джип",
	u"Танк",
	u"Верт.", 				// the helicopter
};

STR16	zVehicleName[] =
{
	u"Эльдорадо",
	u"Хаммер",		//a military jeep. This is a brand name.
	u"Фургон",			// Ice cream truck
	u"Джип",
	u"Танк",
	u"Вертолёт", 		//an abbreviation for Helicopter
};

STR16 pVehicleSeatsStrings[] =
{
	 u"You cannot shoot from this seat.",	// TODO.Translate
	 u"You cannot swap those two seats in combat without exiting vehicle first.",	// TODO.Translate
};

//These are messages Used in the Tactical Screen

CHAR16 TacticalStr[][ MED_STRING_LENGTH ] =
{
	u"Воздушный Рейд",
	u"Оказать первую помощь?",
	
	// CAMFIELD NUKE THIS and add quote #66.
	
	u"%s замечает, что некоторые вещи отсутствуют в посылке.",
	
	// The %s is a string from pDoorTrapStrings
	
	u"Замок (%s).",
	u"Тут нет замка.",
	u"Успех!",
	u"Провал.",
	u"Успех!",
	u"Провал",
	u"На замке нет ловушки.",
	u"Успех!",
	// The %s is a merc name
	u"У %s нет подходящего ключа",
	u"Ловушка обезврежена",
	u"На замке не найдено ловушки.",
	u"Заперто",
	u"ДВЕРЬ",
	u"С ЛОВУШКОЙ",
	u"ЗАПЕРТАЯ",
	u"НЕЗАПЕРТАЯ",
	u"СЛОМАНАЯ",
	u"Тут есть кнопка. Нажать?",
	u"Разрядить ловушку?",
	u"Пред...",
	u"След...",
	u"Еще...",

	// In the next 2 strings, %s is an item name
	
	u"%s помещен(а) на землю.",
	u"%s отдан(а) %s.",

	// In the next 2 strings, %s is a name

	u"%s: Оплачено сполна.",
	u"%s: Еще должен %d.",
	u"Установить частоту радиодетонатора:",  	//in this case, frequency refers to a radio signal
	u"Количество ходов до взрыва:",	//how much time, in turns, until the bomb blows
	u"Выберите частоту радиодетонатора на пульте:", 	//in this case, frequency refers to a radio signal
	u"Обезвредить ловушку?",
	u"Убрать синий флаг?",
	u"Поставить здесь синий флаг?",
	u"Завершающий ход",

	// In the next string, %s is a name. Stance refers to way they are standing.

	u"Вы действительно хотите атаковать %s?",
	u"Увы, в машине боец не может изменить положение.",
	u"Робот не может менять положение.",

	// In the next 3 strings, %s is a name

	u"%s не может поменять положение здесь.",
	u"%s не может получить первую помощь.",
	u"%s не нуждается в медицинской помощи.",
	u"Туда идти нельзя.",
	u"У вас уже полная команда, мест нет.",	//there's no room for a recruit on the player's team

	// In the next string, %s is a name

	u"%s нанят(а).",

	// Here %s is a name and %d is a number

	u"%s должен получить $%d.",

	// In the next string, %s is a name

	u"Сопроводить %s?",

	// In the next string, the first %s is a name and the second %s is an amount of money (including $ sign)

	u"Нанять %s за %s в день?",

	// This line is used repeatedly to ask player if they wish to participate in a boxing match. 

	u"Хотите участвовать в поединке?",

	// In the next string, the first %s is an item name and the 
	// second %s is an amount of money (including $ sign)

	u"Купить %s за %s?",

	// In the next string, %s is a name

	u"%s сопровождается отрядом %d.",

	// These messages are displayed during play to alert the player to a particular situation

	u"ОТКАЗ",					//weapon is jammed.
	u"Роботу нужны патроны %s калибра.",		//Robot is out of ammo
	u"Бросить туда не получится.",		//Merc can't throw to the destination he selected

	// These are different buttons that the player can turn on and off.

	u"Режим скрытности (|Z)",
	u"Карта (|M)",
	u"Завершить ход (|D)",
	u"Говорить",
	u"Молчать",
	u"Подняться (|P|g|U|p)",
	u"Смена уровня (|T|a|b)",
	u"Забраться/Спрыгнуть (|J)",
	u"Присесть/Лечь (|P|g|D|n)",
	u"Осмотреть (|C|t|r|l)",
	u"Предыдущий боец",
	u"Следующий боец (|П|p|o|б|e|л)",
	u"Настройки (|O)",
	u"Режим очереди (|B)",
	u"Смотреть/Повернуться (|L)",
	u"Здоровье: %d/%d\nЭнергия: %d/%d\nБоевой дух: %s",
	u"Ну и?",					//this means "what?"
	u"Продолж.",					// an abbrieviation for "Continued"
	u"%s будет говорить.",
	u"%s будет молчать.",
	u"Состояние: %d/%d\nТопливо: %d/%d",
	u"Выйти из машины",
	u"Сменить отряд (|S|h|i|f|t |П|p|о|б|e|л)",
	u"Ехать",
	u"Н/Д",						//this is an acronym for "Not Applicable."
	u"Рукопашный бой",
	u"Применить оружие",
	u"Воспользоваться ножом",
	u"Использовать взрывчатку",
	u"Воспользоваться аптечкой",
	u"(Ловит)",
	u"(Перезарядка)",
	u"(Дать)",
	u"Сработала %s.",	// The %s here is a string from pDoorTrapStrings  ASSUME all traps are female gender
	u"%s прибыл(а).",
	u"%s: истратил(а) все очки действия.",
	u"%s сейчас не может действовать.",
	u"%s перевязан(а).",
	u"%s: закончились бинты.",
	u"Враг в секторе!",
	u"Врагов в поле зрения нет.",
	u"Недостаточно очков действия.",
	u"Наденьте на голову одного из наемников пульт управления роботом.",
	u"Последняя очередь опустошила магазин!",
	u"СОЛДАТ",
	u"РЕПТИОН",
	u"ОПОЛЧЕНЕЦ",
	u"ЖИТЕЛЬ",
	u"ЗОМБИ",
	u"Пленный",
	u"Выход из сектора",
	u"ДА",
	u"ОТМЕНА",
	u"Выбранный боец",
	u"Все бойцы отряда",
	u"Идти в сектор",
	u"Идти на карту",
	u"Этот сектор отсюда покинуть нельзя.",
	u"Вы не можете покинуть сектор в походовом режиме.",
	u"%s слишком далеко.",
	u"Скрыть кроны деревьев",
	u"Показать кроны деревьев",
	u"ВОРОНА",				//Crow, as in the large black bird
	u"ШЕЯ",
	u"ГОЛОВА",
	u"ТОРС",
	u"НОГИ",
	u"Рассказать королеве то, что она хочет знать?",
	u"Регистрация отпечатков пальцев пройдена.",
	u"Неопознанные отпечатки пальцев. Оружие заблокировано.",
	u"Цель захвачена",
	u"Путь заблокирован",
	u"Положить/Снять деньги",		// Help text over the $ button on the Single Merc Panel 
	u"Никто не нуждается в медицинской помощи.",
	u"отказ",								// Short form of JAMMED, for small inv slots
	u"Туда вскарабкаться невозможно.",					// used ( now ) for when we click on a cliff
	u"Путь блокирован. Хотите поменяться местами с этим человеком?",
	u"Человек отказывается двигаться.",
	// In the following message, '%s' would be replaced with a quantity of money (e.g. $200)
	u"Вы согласны заплатить %s?",
	u"Принять бесплатное лечение?",
	u"Согласиться выйти замуж за %s?", //Дэррела
	u"Связка ключей",
	u"С эскортируемыми этого сделать нельзя.",
	u"Пощадить %s?", //сержанта
	u"За пределами прицельной дальности.",
	u"Шахтер",
	u"Машина может ездить только между секторами.",
	u"Ни у кого из наемников нет аптечки",
	u"Путь для %s заблокирован",
	u"Ваши бойцы, захваченные армией %s, томятся здесь в плену!", //Дейдраны
	u"Замок поврежден.",
	u"Замок разрушен.",
	u"Кто-то с другой стороны пытается открыть эту дверь.",
	u"Состояние: %d/%d\nТопливо: %d/%d",
	u"%s не видит %s.",  // Cannot see person trying to talk to
	u"Навеска снята",
	u"Вы не можете содержать еще одну машину, довольствуйтесь уже имеющимися двумя.",

	// added by Flugente for defusing/setting up trap networks	
	u"Выберите частоту активации (1 - 4) или частоту деактивации (A - D):",
	u"Установите частоту деактивации:",
	u"Установите частоту активации (1 - 4) и частоту деактивации (A - D):",
	u"Установите время до активации в ходах (1 - 4) и частоту деактивации (A - D):",
	u"Выберите уровень (1 - 4) и сеть (A - D):",

	// added by Flugente to display health and poisoning		
	u"Здоровье: %d/%d\nЯд: %d/%d\nЭнергия: %d/%d\nБоевой дух: %s",

	// added by Flugente to display food status
	u"Здоровье: %d/%d\nЭнергия: %d/%d\nБоевой дух: %s\nВода: %d%s\nПища: %d%s",
	u"Здоровье: %d/%d\nЯд: %d/%d\nЭнергия: %d/%d\nБоевой дух: %s\nВода: %d%s\nПища: %d%s",

	// added by Flugente: selection of a function to call in tactical	
	u"Что будем делать?",
	u"Наполнить фляги",
	u"Чистить (один)",
	u"Чистить (все)",
	u"Убрать одежду",
	u"Убрать маскировку",
	u"Ополчение: бросить оружие",
	u"Ополчение: взять оружие",
	u"Проверить маскировку",
	u"",

	// added by Flugente: decide what to do with the corpses
	u"Что будем делать с телом?",
	u"Отсечь голову",
	u"Потрошить",
	u"Забрать одежду",
	u"Забрать тело",

	// Flugente: weapon cleaning
	u"%s чистит %s",

	// added by Flugente: decide what to do with prisoners
	u"У вас нет тюрьмы для содержания заключённых, придётся отпустить их",
	u"В какую тюрьму отправить пленных?",
	u"Отпустить",
	u"Что вы хотите сделать?",
	u"Требовать сдаться",
	u"Предложить сдаться",
	u"Переговоры",

    // added by sevenfm: disarm messagebox options, messages when arming wrong bomb
    u"Обезвредить",
    u"Исследовать",
    u"Убрать флаг",
    u"Взорвать!",
    u"Активировать сеть",
    u"Деактивировать сеть",
    u"Показать сеть",
    u"Нет детонатора!",
    u"Эта бомба уже взведена!",
    u"Безопасно",
    u"Относительно безопасно",
    u"Рискованно",
    u"Опасно",
    u"Очень опасно!",
        
    u"Маска",
    u"ПНВ",
    u"Предмет",
        
    u"Эта функция работает только с новой системой инвентаря (NIV)",
    u"Нет предметов в главной руке",
    u"Некуда поместить предмет",
    u"Для этого быстрого слота не определены предметы",
    u"Нет свободной руки для предмета",
    u"Предмет не обнаружен",
    u"Невозможно взять предмет в руку",
};

//Varying helptext explains (for the "Go to Sector/Map" checkbox) what will happen given different circumstances in the "exiting sector" interface.
STR16 pExitingSectorHelpText[] =
{
	//Helptext for the "Go to Sector" checkbox button, that explains what will happen when the box is checked.
	u"Если выбрано, то карта соседнего сектора будет сразу же загружена.",
	u"Если выбрано, то вы автоматически попадете на экран карты,\nтак как путешествие займет некоторое время.",

	//If you attempt to leave a sector when you have multiple squads in a hostile sector.
	u"Этот сектор оккупирован врагом, и вы не можете выйти отсюда.\nВы должны разобраться с этим, прежде чем перейти в любой другой сектор.",

	//Because you only have one squad in the sector, and the "move all" option is checked, the "go to sector" option is locked to on. 
	//The helptext explains why it is locked.
	u"Как только оставшиеся наемники покинут этот сектор,\nсразу будет загружен соседний сектор.",
	u"Выведя оставшихся наемников из этого сектора,\nвы автоматически попадете на экран карты,\nтак как на путешествие потребуется некоторое время.",

	//If an EPC is the selected merc, it won't allow the merc to leave alone as the merc is being escorted.  The "single" button is disabled.
	u"%s нуждается в сопровождении ваших наёмников и не может самостоятельно покинуть сектор.",

	//If only one conscious merc is left and is selected, and there are EPCs in the squad, the merc will be prohibited from leaving alone.
	//There are several strings depending on the gender of the merc and how many EPCs are in the squad.
	//DO NOT USE THE NEWLINE HERE AS IT IS USED FOR BOTH HELPTEXT AND SCREEN MESSAGES!
	u"%s не может покинуть сектор один, так как он сопровождает %s.", //male singular
	u"%s не может покинуть сектор одна, так как она сопровождает %s.", //female singular
	u"%s не может покинуть сектор один, так как он сопровождает группу из нескольких человек.", //male plural
	u"%s не может покинуть сектор одна, так как она сопровождает группу из нескольких человек.", //female plural

	//If one or more of your mercs in the selected squad aren't in range of the traversal area, then the  "move all" option is disabled,
	//and this helptext explains why.
	u"Все ваши наёмники должны быть в машине,\nчтобы отряд смог отправиться в место назначения.",

	u"", //UNUSED

	//Standard helptext for single movement.  Explains what will happen (splitting the squad)
	u"Если выбрать, то %s отправится в одиночку\nи автоматически будет переведен в отдельный отряд.",

	//Standard helptext for all movement.  Explains what will happen (moving the squad)
	u"Если выбрать, данный отряд отправится\nв место назначения, покинув этот сектор.",

	//This strings is used BEFORE the "exiting sector" interface is created.  If you have an EPC selected and you attempt to tactically
	//traverse the EPC while the escorting mercs aren't near enough (or dead, dying, or unconscious), this message will appear and the
	//"exiting sector" interface will not appear.  This is just like the situation where
	//This string is special, as it is not used as helptext.  Do not use the special newline character (\n) for this string.
	u"%s сопровождается вашими наемниками и не может покинуть этот сектор в одиночку. Остальные наемники должны быть рядом, прежде чем вы сможете покинуть сектор.",
};



STR16 pRepairStrings[] = 
{
	u"Предметы", 		// tell merc to repair items in inventory
	u"База ПВО", 		// tell merc to repair SAM site - SAM is an acronym for Surface to Air Missile
	u"Отмена", 		// cancel this menu
	u"Робот", 		// repair the robot
};


// NOTE: combine prestatbuildstring with statgain to get a line like the example below.
// "John has gained 3 points of marksmanship skill."

STR16 sPreStatBuildString[] =
{
	u"теряет", 			// the merc has lost a statistic
	u"получает", 		// the merc has gained a statistic
	u"единицу",	// singular
	u"единиц",	// plural
	u"уровень",	// singular
	u"уровня",	// plural
};

STR16 sStatGainStrings[] =
{
	u"здоровья.",
	u"проворности.",
	u"ловкости.",
	u"интеллекта.",
	u"медицины.",
	u"взрывного дела.",
	u"механики.",
	u"меткости.",
	u"опыта.",
	u"силы.",
	u"лидерства.",
};


STR16 pHelicopterEtaStrings[] =
{
	u"Общая дистанция:", 			// total distance for helicopter to travel
	u"Безопасно:  ", 			// distance to travel to destination
	u"Опасно:", 			// distance to return from destination to airport
	u"Итого:", 		// total cost of trip by helicopter
	u"ОВП:", 			// ETA is an acronym for "estimated time of arrival" 
	u"У вертолета закончилось топливо. Придется совершить посадку на вражеской территории!",	// warning that the sector the helicopter is going to use for refueling is under enemy control -> 
	u"Пассажиры:",
	u"Выбрать вертолет или точку высадки?",
	u"Вертолёт",
	u"Высадка",
	u"Вертолет серьезно поврежден и идет на вынужденную посадку во вражеской территории!",	// warning that the sector the helicopter is going to use for refueling is under enemy control ->
	u"Вертолет возвращается на базу, высадить сначала пассажиров?",
	u"Остаток топлива:",
	u"Расстояние до места дозаправки:",
};

STR16 pHelicopterRepairRefuelStrings[]=
{
	// anv: Waldo The Mechanic - prompt and notifications
	u"Хотите, чтобы %s начал ремонт? Это будет стоить $%d, вертолет не будет доступен в течение %d часов.",
	u"Вертолет разобран. Подождите, пока не закончится его ремонт.",
	u"Ремонт закончен. Вертолет снова доступен.",
	u"Вертолет полностью заправлен.",
};

STR16 sMapLevelString[] =
{
	u"Подуровень:", 			// what level below the ground is the player viewing in mapscreen
};

STR16 gsLoyalString[] =
{
	u"Лояльность",	// the loyalty rating of a town ie : Loyal 53%
};


// error message for when player is trying to give a merc a travel order while he's underground.

STR16 gsUndergroundString[] =
{
	u"не может выйти на марш в подземельях.", 
};

STR16 gsTimeStrings[] =
{
	u"ч",				// hours abbreviation
	u"м",				// minutes abbreviation
	u"с",				// seconds abbreviation
	u"д",				// days abbreviation
};

// text for the various facilities in the sector

STR16 sFacilitiesStrings[] =
{
	u"Нет",	//важные объекты сектора
	u"Госпиталь",
	u"Завод",	//Factory
	u"Тюрьма",
	u"Военная база",
	u"Аэропорт",
	u"Стрельбище",		// a field for soldiers to practise their shooting skills
};

// text for inventory pop up button

STR16 pMapPopUpInventoryText[] =
{
	u"Инвентарь",
	u"Выйти",
};

// town strings

STR16 pwTownInfoStrings[] =
{
	u"Размер",						// 0 // size of the town in sectors
	u"", 							// blank line, required
	u"Контроль", 					// how much of town is controlled
	u"Нет", 						// none of this town
	u"Шахта города", 				// mine associated with this town
	u"Лояльность",					// 5 // the loyalty level of this town
	u"Готовы", 						// the forces in the town trained by the player
	u"",
	u"Важные объекты", 				// main facilities in this town
	u"Уровень", 					// the training level of civilians in this town
	u"Тренировка ополчения",		// 10 // state of civilian training in town
	u"Ополчение", 					// the state of the trained civilians in the town
	u"Тренинг мобильных групп",		// HEADROCK HAM 3.6: The stat of Mobile militia training in town	//Mobile Training
	u"Заключенные",					// Flugente: display number of prisoners
};

// Mine strings

STR16 pwMineStrings[] =
{
	u"Шахта",						// 0
	u"Серебро",
	u"Золото",
	u"Дневная выработка",
	u"Производственные возможности",
	u"Заброшена",				// 5
	u"Закрыта",
	u"Истощается",
	u"Идет добыча",
	u"Статус",
	u"Уровень добычи",
	u"Ресурс",					// 10	L"Тип руды",
	u"Принадлежность",
	u"Лояльность",
};

// blank sector strings

STR16 pwMiscSectorStrings[] =
{
	u"Силы врага",
	u"Сектор",
	u"Количество предметов",
	u"Неизвестно",
	u"Под контролем",
	u"Да",
	u"Нет",
};

// error strings for inventory

STR16 pMapInventoryErrorString[] =
{
	u"%s слишком далеко.",	//Merc is in sector with item but not close enough
	u"Нельзя выбрать этого бойца.",  //MARK CARTER
	u"%s вне этого сектора, и не может подобрать предмет.",
	u"Во время боя вам придется подбирать вещи с земли.",
	u"Во время боя вам придется выкладывать вещи на землю на тактической карте.",
	u"%s вне этого сектора и не может оставить предмет.",
	u"Во время битвы вы не можете заряжать оружие патронами из короба.",
};

STR16 pMapInventoryStrings[] =
{
	u"Локация", 			// sector these items are in
	u"Всего предметов", 		// total number of items in sector
};


// help text for the user

STR16 pMapScreenFastHelpTextList[] =
{
	u"Чтобы перевести наемника в другой отряд, назначить его врачом или отдать приказ ремонтировать вещи, щелкните по колонке 'ЗАНЯТИЕ'.",
	u"Чтобы приказать наемнику перейти в другой сектор, щелкните в колонке 'КУДА'.",
	u"Как только наемник получит приказ на передвижение, включится сжатие времени.",
	u"Нажатием левой кнопки мыши выбирается сектор. Еще одно нажатие нужно, чтобы отдать наемникам приказы на передвижение. Нажатие правой кнопки мыши на секторе откроет экран дополнительной информации.",
	u"Чтобы вызвать экран помощи, в любой момент времени нажмите 'h'.",
	u"Тестовый текст",
	u"Тестовый текст",
	u"Тестовый текст",
	u"Тестовый текст",
	u"Вы практически ничего не сможете сделать на этом экране, пока не прибудете в Арулько. Когда познакомитесь со своей командой, включите сжатие времени (кнопки в правом нижнем углу). Это ускорит течение времени, пока ваша команда не прибудет в Арулько.",
};

// movement menu text

STR16 pMovementMenuStrings[] =
{
	u"Отправить наемников в сектор", 	// title for movement box 
	u"Путь", 		// done with movement menu, start plotting movement
	u"Отмена", 		// cancel this menu
	u"Другое",		// title for group of mercs not on squads nor in vehicles
};


STR16 pUpdateMercStrings[] =
{
	u"Ой!:", 			// an error has occured
	u"Срок контракта истек:", 	// this pop up came up due to a merc contract ending
	u"Задание выполнили:", // this pop up....due to more than one merc finishing assignments
	u"Бойцы вернулись к своим обязанностям:", // this pop up ....due to more than one merc waking up and returing to work
	u"Бойцы ложатся спать:", // this pop up ....due to more than one merc being tired and going to sleep
	u"Скоро закончатся контракты у:", // this pop up came up due to a merc contract ending
};

// map screen map border buttons help text

STR16 pMapScreenBorderButtonHelpText[] =
{
	u"Населенные пункты (|W)",
	u"Шахты (|M)",
	u"Отряды и враги (|T)",
	u"Карта воздушного пространства (|A)",
	u"Вещи (|I)",
	u"Ополчение и враги (|Z)",
	u"Мобильные группы ополченцев (|R)", //HAM 4: Show Mobile Militia Restrictions
	u"Show Disease Data", // TODO.Translate
};

STR16 pMapScreenInvenButtonHelpText[] =
{
	u"Следующая \nстраница (|.)",		// next page
	u"Предыдущая \nстраница (|,)",		// previous page
	u"Закрыть инвентарь сектора (|E|s|c)",	// exit sector inventory
	u"Увеличить предметы", // HEAROCK HAM 5: Inventory Zoom Button
	u"Сложить и объединить предметы", // HEADROCK HAM 5: Stack and Merge
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Собрать патроны в ящики\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Собрать патроны в коробки", // HEADROCK HAM 5: Sort ammo
	// 6 - 10
	u"Снять всю навеску \nс предметов", // HEADROCK HAM 5: Separate Attachments
	u"Разрядить всё оружие", //HEADROCK HAM 5: Eject Ammo
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Показать все предметы\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Скрыть все предметы", // HEADROCK HAM 5: Filter Button
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть оружие\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать оружие", // HEADROCK HAM 5: Filter Button
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть аммуницию\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать аммуницию", // HEADROCK HAM 5: Filter Button
	// 11 - 15
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть взрывчатку\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать взрывчатку", // HEADROCK HAM 5: Filter Button
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть холодное оружие\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать холодное оружие", // HEADROCK HAM 5: Filter Button
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть броню\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать броню", // HEADROCK HAM 5: Filter Button
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть разгрузочные системы\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать разгрузочные системы", // HEADROCK HAM 5: Filter Button
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть наборы\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать наборы", // HEADROCK HAM 5: Filter Button
	// 16 - 20
	u"|Л|е|в|ы|й| |щ|е|л|ч|о|к|: Скрыть прочие предметы\n|П|р|а|в|ы|й| |щ|е|л|ч|о|к|: Показать прочие предметы",	// HEADROCK HAM 5: Filter Button
	u"Переключить отображение перемещения предметов",											// Flugente: move item display
};

STR16 pMapScreenBottomFastHelp[] =
{
	u"Лэптоп (|L)",
	u"Тактический экран (|E|s|c)",
	u"Настройки (|O)", 
	u"Сжатие времени (|+)", 	// time compress more 
	u"Сжатие времени (|-)", 	// time compress less
	u"Предыдущее сообщение (|С|т|р|е|л|к|а |в|в|е|р|х)\nПредыдущая страница (|P|g|U|p)", 	// previous message in scrollable list
	u"Следующее сообщение (|С|т|р|е|л|к|а |в|н|и|з)\nСледующая страница (|P|g|D|n)", 	// next message in the scrollable list
	u"Включить / выключить\nсжатие времени (|П|р|о|б|е|л)",	// start/stop time compression
};

STR16 pMapScreenBottomText[] =
{
	u"Текущий баланс", 	// current balance in player bank account
};

STR16 pMercDeadString[] =
{
	u"%s мертв(а)",
};


STR16 pDayStrings[] =
{
	u"День",
};

// the list of email sender names

CHAR16 pSenderNameList[500][128] =
{
	u"",
};
/*
{
	L"Энрико",
	L"Psych Pro Inc.",
	L"Помощь",
	L"Psych Pro Inc.",
	L"Спек",
	L"R.I.S.",		//5
	L"Барри",
	L"Блад",
	L"Рысь",
	L"Гризли",
	L"Вики",			//10
	L"Тревор",
	L"Грунти (Хряп)",
	L"Иван",
	L"Анаболик",
	L"Игорь",			//15
	L"Тень",
	L"Рыжий",
	L"Жнец (Потрошитель)",
	L"Фидель",
	L"Лиска",				//20
	L"Сидней",
	L"Гас",
	L"Сдоба",
	L"Айс",
	L"Паук",		//25
	L"Скала (Клифф)",
	L"Бык",
	L"Стрелок",
	L"Тоска",
	L"Рейдер",		//30
	L"Сова",
	L"Статик",
	L"Лен",
	L"Дэнни",
	L"Маг",
	L"Стефан",
	L"Лысый",
	L"Злобный",
	L"Доктор Кью",
	L"Гвоздь",
	L"Тор",
	L"Стрелка",
	L"Волк",
	L"ЭмДи",
	L"Лава",
	//----------
	L"M.I.S. Страховка",	
	L"Бобби Рэй",
	L"Босс",
	L"Джон Кульба",
	L"А.I.М.",
};
*/

// next/prev strings

STR16 pTraverseStrings[] =
{
  u"<<",
  u">>",
};

// new mail notify string 

STR16 pNewMailStrings[] =
{
 u"Получена новая почта...",
};


// confirm player's intent to delete messages

STR16 pDeleteMailStrings[] =
{
 u"Удалить письмо?",
 u"Удалить, НЕ ПРОЧИТАВ?",
};


// the sort header strings

STR16 pEmailHeaders[] =
{
	u"От:",
	u"Тема:",
	u"День:",
};

// email titlebar text

STR16 pEmailTitleText[] =
{
	u"Почтовый ящик",
};


// the financial screen strings
STR16 pFinanceTitle[] =
{
	u"Финансовый отчет",		//the name we made up for the financial program in the game
};

STR16 pFinanceSummary[] =
{
	u"Доход:", 				// credit (subtract from) to player's account
	u"Расход:", 				// debit (add to) to player's account
	u"Вчерашний чистый доход:",
	u"Вчерашние другие поступления:",
	u"Вчерашний расход:",
	u"Баланс на конец дня:",
	u"Чистый доход сегодня:",
	u"Другие поступления за сегодня:",
	u"Расход за сегодня:",
	u"Текущий баланс:",
	u"Ожидаемый доход:",
	u"Ожидаемый баланс:", 		// projected balance for player for tommorow
};


// headers to each list in financial screen

STR16 pFinanceHeaders[] =
{
	u"День", 			// the day column
	u"Доход", 			// the credits column
	u"Расход",			// the debits column
	u"Операции", 		// transaction type - see TransactionText below
	u"Баланс", 			// balance at this point in time
	u"Стр.", 			// page number
	u"Дней", 			// the day(s) of transactions this page displays 
};


STR16 pTransactionText[] =
{
	u"Начисленный процент",			// interest the player has accumulated so far
	u"Анонимный взнос",
	u"Перевод средств", 
	u"Нанят", 				// Merc was hired
	u"Покупки у Бобби Рэя", 		// Bobby Ray is the name of an arms dealer
	u"Оплата счета M.E.R.C.",
	u"%s: страховка.", 		// medical deposit for merc
	u"I.M.P.: Анализ профиля", 		// IMP is the acronym for International Mercenary Profiling
	u"%s: куплена страховка", 
	u"%s: Страховка уменьшена",
	u"%s: Продление страховки", 				// johnny contract extended
	u"для %s: Страховка аннулирована", 
	u"%s: Требуется страховка", 		// insurance claim for merc
	u"1 день", 				// merc's contract extended for a day
	u"7 дней", 				// merc's contract extended for a week
	u"14 дней", 				// ... for 2 weeks
	u"Доход шахты", 
	u"", //String nuked
	u"Куплены цветы",
	u"%s: Возврат мед. депозита",
	u"%s: Остаток мед. депозита",
	u"%s: Мед. депозит удержан",
	u"%s: оплата услуг.",		// %s is the name of the npc being paid
	u"%s берет наличные.", 			// transfer funds to a merc
	u"%s: переводит деньги.", 		// transfer funds from a merc
	u"%s: оружие ополчению.", // initial cost to equip a town's militia
	u"%s продал вам вещи.",	//is used for the Shop keeper interface.  The dealers name will be appended to the end of the string.
	u"%s кладет наличные на счет.",
	u"Снаряжение продано населению",
	u"Оснащение персонала", // HEADROCK HAM 3.6		//Facility Use
	u"Содержание ополчения", // HEADROCK HAM 3.6		//Militia upkeep
	u"Выкуп за освобожденных заключенных",	// Ransom for released prisoners
	u"WHO data subscription",	// Flugente: disease	// TODO.Translate
	u"Payment to Kerberus",	// Flugente: PMC
};

STR16 pTransactionAlternateText[] =
{
	u"Страховка для", 				// insurance for a merc
	u"%s: контракт продлен на 1 день.", 				// entend mercs contract by a day
	u"%s: контракт продлен на 7 дней.",
	u"%s: контракт продлен на 14 дней.",
};

// helicopter pilot payment 

STR16 pSkyriderText[] =
{
	u"Небесному Всаднику заплачено $%d", 			// skyrider was paid an amount of money
	u"Вы все еще должны Небесному Всаднику $%d.", 		// skyrider is still owed an amount of money
	u"Небесный Всадник завершил заправку.",	// skyrider has finished refueling
	u"",//unused
	u"",//unused
	u"Небесный Всадник готов к полету.", // Skyrider was grounded but has been freed
	u"У Небесного Всадника нет пассажиров. Если вы хотите переправить бойцов в этот сектор, посадите их в вертолет (приказ \"Транспорт/Вертолёт\")."
};


// strings for different levels of merc morale

STR16 pMoralStrings[] =
{
	u"Отлично", 
	u"Хорошо",
	u"Норма",
	u"Низкая",
	u"Паника",
	u"Ужас",
};

// Mercs equipment has now arrived and is now available in Omerta or Drassen.

STR16 pLeftEquipmentString[] =
{ 
	u"%s оставляет свою экипировку в Омерте (A9).", 	//%s может взять заказанную экипировку в Омерте (A9).
	u"%s оставляет свою экипировку в Драссене (B13).",	//%s может взять заказанную экипировку в Драссене (B13).
};

// Status that appears on the Map Screen

STR16 pMapScreenStatusStrings[] =
{
	u"Здоровье",
	u"Энергия",
	u"Боевой дух",
	u"Состояние",	// the condition of the current vehicle (its "health")
	u"Бензин",	// the fuel level of the current vehicle (its "energy")
	u"Яд",	// Poison
	u"Вода",		// drink level 	//Water
	u"Пища",		// food level		//Food
};


STR16 pMapScreenPrevNextCharButtonHelpText[] =
{
	u"Предыдущий боец\n(|С|т|р|е|л|к|а |В|л|е|в|о)", 			// previous merc in the list
	u"Следующий боец\n(|С|т|р|е|л|к|а |В|п|р|а|в|о)", 			// next merc in the list
};


STR16 pEtaString[] =
{
	u"РВП:", 				// eta is an acronym for Estimated Time of Arrival
};

STR16 pTrashItemText[] =
{
	u"Вы больше никогда не увидите этот предмет. Уверены?", 	// do you want to continue and lose the item forever
	u"Этот предмет кажется ОЧЕНЬ важным. Вы ДЕЙСТВИТЕЛЬНО хотите выбросить его?", // does the user REALLY want to trash this item
};


STR16 pMapErrorString[] = 
{
	u"Отряд не может выйти на марш, когда один из наемников спит.",

//1-5
	u"Сначала выведите отряд на поверхность.",
	u"Выйти на марш? Да тут же враги повсюду!",
	u"Чтобы выйти на марш, наемники должны быть назначены в отряд или посажены в машину.",
	u"У вас еще нет ни одного бойца.",	// you have no members, can't do anything 
	u"Наемник не может выполнить.",		// merc can't comply with your order
//6-10
	u"нуждается в сопровождении, чтобы идти. Назначьте его с кем-нибудь в отряд.", // merc can't move unescorted .. for a male
	u"нуждается в сопровождении, чтобы идти. Назначьте ее с кем-нибудь в отряд.", // for a female
	u"Наёмник ещё не прибыл в %s!",
	u"Кажется, сначала надо уладить проблемы с контрактом.",
	u"Бежать от самолета? Только после вас!",	// Cannot give a movement order. Air raid is going on.
//11-15
	u"Выступить на марш? Да у нас тут бой идет!",
	u"Вы попали в засаду кошек-убийц в секторе %s!",
	u"Вы только что вошли в сектор %s... И наткнулись на логово кошек-убийц!", 
	u"", 
	u"База ПВО в %s была захвачена.",
//16-20
	u"Шахта в %s была захвачена врагом. Ваш дневной доход сократился до %s в день.",
	u"Враг занял без сопротивления сектор %s.",
	u"Как минимум один из ваших бойцов не может выполнить этот приказ.",
	u"%s не может присоединиться к %s - нет места.",
	u"%s не может присоединиться к %s - слишком большое расстояние.",
//21-25
	u"Шахта в %s была захвачена войсками Дейдраны!",
	u"Войска Дейдраны только что вторглись на базу ПВО в %s.",
	u"Войска Дейдраны только что вторглись в %s.",
	u"Войска Дейдраны были замечены в %s.",
	u"Войска Дейдраны только что захватили %s.",
//26-30
	u"Как минимум один из ваших бойцов не хочет спать.",
	u"Как минимум один из ваших бойцов не может проснуться.",
	u"Ополченцы не появятся, пока не завершат тренировку.",
	u"%s сейчас не в состоянии принять приказ о перемещении.",
	u"Ополченцы вне границ города не могут перейти в другой сектор.",
//31-35
	u"Вы не можете держать ополченцев в %s.",
	u"Пустая машина не может двигаться!",
	u"%s из-за тяжелых ранений не может идти!",
	u"Сначала вам нужно покинуть музей!",
	u"%s мертв(а)!",
//36-40
	u"%s не может переключиться на %s, так как находится в движении.",
	u"%s не может сесть в машину с этой стороны.",
	u"%s не может вступить в %s",
	u"Вы не можете включить сжатие времени, пока не наймете новых бойцов!",
	u"Эта машина может двигаться только по дорогам!",
//41-45
	u"Вы не можете переназначить наемников на марше.",
	u"У машины закончился бензин!",
	u"%s еле волочит ноги и идти не может.",
	u"Ни один из пассажиров не в состоянии вести машину.",
	u"Один или несколько наемников из этого отряда не могут сейчас двигаться.",
//46-50
	u"Один или несколько наемников не могут сейчас двигаться.",
	u"Машина сильно повреждена!",
	u"Внимание! Тренировать ополченцев в одном секторе могут не более двух наемников.",
	u"Роботом обязательно нужно управлять. Назначьте наемника с пультом и робота в один отряд.",
};


// help text used during strategic route plotting
STR16 pMapPlotStrings[] =
{
	u"Ещё раз щелкните по точке назначения, чтобы подтвердить путь, или щелкните по другому сектору, чтобы установить больше путевых точек.",
	u"Путь движения подтверждён.",
	u"Точка назначения не изменена.",
	u"Путь движения отменён.",
	u"Путь сокращен.",
};


// help text used when moving the merc arrival sector
STR16 pBullseyeStrings[] =
{
	u"Выберите сектор, в который прибудут наемники.",
	u"Вновь прибывшие наемники высадятся в %s.",
	u"Высадить здесь наемников нельзя. Воздушное пространство небезопасно!",
	u"Отменено. Сектор прибытия не изменился.",
	u"Небо над %s более не безопасно! Место высадки было перемещено в %s.",
};


// help text for mouse regions

STR16 pMiscMapScreenMouseRegionHelpText[] =
{
	u"Показать снаряжение (|В|в|о|д)",
	u"Выкинуть предмет",
	u"Скрыть снаряжение (|В|в|о|д)",
};



// male version of where equipment is left
STR16 pMercHeLeaveString[] =
{
	u"Должен ли %s оставить свою амуницию здесь (в %s) или позже (в %s) перед отлетом?",
	u"%s скоро уходит и оставит свою амуницию в %s.",
};


// female version
STR16 pMercSheLeaveString[] =
{
	u"Должна ли %s оставить свою амуницию здесь (в %s) или позже (в %s) перед отлетом?",
	u"%s скоро уходит и оставит свою амуницию в %s.",
};


STR16 pMercContractOverStrings[] =
{
	u"отправляется домой, так как время его контракта истекло.", 		// merc's contract is over and has departed
	u"отправляется домой, так как время её контракта истекло.", 		// merc's contract is over and has departed
	u"уходит, так как его контракт был прерван.", 		// merc's contract has been terminated
	u"уходит, так как ее контракт был прерван.",		// merc's contract has been terminated
	u"Вы должны M.E.R.C. слишком много денег, так что %s уходит.", // Your M.E.R.C. account is invalid so merc left
};

// Text used on IMP Web Pages

// WDS: Allow flexible numbers of IMPs of each sex
//    note: I only updated the English text to remove "three" below
STR16 pImpPopUpStrings[] =
{
	u"Неверный код доступа.",
	u"Это приведет к потере уже полученных результатов тестирования. Вы уверены?",
	u"Введите правильное имя и укажите пол.",
	u"Предварительный анализ вашего счета показывает, что вы не можете позволить себе пройти тестирование.",
	u"Сейчас вы не можете выбрать этот пункт.",
	u"Чтобы закончить анализ, нужно иметь место еще хотя бы для одного члена команды.",
	u"Профиль уже создан.",
	u"Не могу загрузить I.M.P.-персонаж с диска.",
	u"Вы достигли максимального количества I.M.P.-персонажей.",
	u"У вас в команде уже есть три I.M.P.-персонажа того же пола.",
	u"Вы не можете позволить себе такой I.M.P.-персонаж.",	// 10
	u"Новый I.M.P.-персонаж присоединился к команде.",
	u"Вы уже выбрали максимальное количество навыков.",
};


// button labels used on the IMP site

STR16 pImpButtonText[] =
{
	u"Информация о нас", 		// about the IMP site
	u"НАЧАТЬ", 			// begin profiling
	u"Способности", 		//Skills
	u"Характеристики", 		// personal stats/attributes section
	u"Внешность", 			// Appearance
	u"Голос: %d", 			// the voice selection
	u"Готово", 			// done profiling
	u"Начать сначала", 		// start over profiling
	u"Да, я выбираю отмеченный ответ.",
	u"Да", 
	u"Нет",
	u"Готово", 			// finished answering questions
	u"Назад", 			// previous question..abbreviated form
	u"Дальше", 			// next question
	u"ДА.", 			// yes, I am certain 
	u"НЕТ, Я ХОЧУ НАЧАТЬ СНОВА.",	// no, I want to start over the profiling process
	u"ДА",
	u"НЕТ",
	u"Назад", 			// back one page
	u"Отменить", 			// cancel selection
	u"Да, всё верно.",
	u"Нет, ещё раз взгляну.",
	u"Регистрация", 		// the IMP site registry..when name and gender is selected
	u"Анализ данных", 		// analyzing your profile results
	u"Готово",
	u"Личные качества", 			// Character
	u"Нет",
};

STR16 pExtraIMPStrings[] =
{
	// These texts have been also slightly changed
	u"Теперь, когда формирование внешности и личных качеств завершено, укажите ваши способности.",	//With your character traits chosen, it is time to select your skills.
	u"Для завершения выберите свои характеристики.",	//To complete the process, select your attributes.
	u"Для начала подберите наиболее подходящее вам лицо, голос, телосложение и соответствующую расцветку.",	//To commence actual profiling, select portrait, voice and colors.
	u"Теперь, когда вы завершили формирование своей внешности, перейдём к анализу ваших личных качеств.",	//Now that you have completed your appearence choice, procced to character analysis.
};

STR16 pFilesTitle[] =
{
  u"Просмотр данных",
};

STR16 pFilesSenderList[] =
{
  u"Отчет разведки", 		// the recon report sent to the player. Recon is an abbreviation for reconissance
	u"В розыске №1", 		// first intercept file .. Intercept is the title of the organization sending the file...similar in function to INTERPOL/CIA/KGB..refer to fist record in files.txt for the translated title
	u"В розыске №2",	   // second intercept file
	u"В розыске №3",			 // third intercept file
	u"В розыске №4", // fourth intercept file
	u"В розыске №5", // fifth intercept file
	u"В розыске №6", // sixth intercept file
};

// Text having to do with the History Log

STR16 pHistoryTitle[] =
{
	u"Журнал событий", 
};

STR16 pHistoryHeaders[] =
{
	u"День", 			// the day the history event occurred
	u"Стр.", 			// the current page in the history report we are in
	u"День", 			// the days the history report occurs over
	u"Локация", 			// location (in sector) the event occurred
	u"Событие", 			// the event label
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
	L"Нанят(а) %s из A.I.M.", 										// merc was hired from the aim site
	L"Нанят(а) %s из M.E.R.C.", 									// merc was hired from the aim site
	L"%s мертв(а).", 															// merc was killed
	L"Оплачены услуги M.E.R.C.",				// paid outstanding bills at MERC
	L"Принято задание от Энрико Чивалдори",	
	//6-10
	L"Воспользовались услугами I.M.P.",
	L"Оформлена страховка для %s.", 				// insurance contract purchased
	L"%s: cтраховой контракт аннулирован.", 				// insurance contract canceled
	L"Выплата страховки %s.", 							// insurance claim payout for merc
	L"%s: контракт продлен на 1 день.", 						// Extented "mercs name"'s for a day
	//11-15
	L"%s: контракт продлен на 7 дней.", 					// Extented "mercs name"'s for a week
	L"%s: контракт продлен на 14 дней.", 					// Extented "mercs name"'s 2 weeks
	L"Вы уволили %s.", 													// "merc's name" was dismissed.
	L"%s уходит от вас.", 																		// "merc's name" quit.
	L"получено задание.", 															// a particular quest started
	//16-20
	L"задание выполнено.",
	L"Поговорили со старшим горняком города %s",									// talked to head miner of town
	L"%s освобожден(а).",
	L"Включен режим чит-кодов",
	L"Провизия будет доставлена в Омерту завтра.",
	//21-25
	L"%s ушла, чтобы выйти замуж за Дерила Хика.",
	L"Истек контракт у %s.",
	L"Нанят(а) %s.",
	L"Энрико сетует на отсутствие успехов в кампании.",
	L"Победа в сражении!",
	//26-30
	L"В шахте %s иссякает запас руды.",
	L"Шахта %s истощилась.",
	L"Шахта %s закрыта.",
	L"Шахта %s снова работает.",
	L"Получена информация о тюрьме Тикса.",
	//31-35
	L"Узнали об Орте - секретном военном заводе.",
	L"Ученый из Орты подарил вам ракетные винтовки.",
	L"Королева Дейдрана нашла применение трупам.",
	L"Фрэнк говорил что-то о боях в Сан-Моне.",
	L"Пациенту кажется, что он что-то видел в шахтах.",
	//36-40
	L"Встретили Дэвина - торговца взрывчаткой.",
	L"Пересеклись с бывшим наемником A.I.M., Майком!", 
	L"Встретили Тони, торговца оружием.",
	L"Получена ракетная винтовка от сержанта Кротта.",
	L"Документы на магазин Энджела переданы Кайлу.",
	//41-45
	L"Шиз предлагает построить робота.",	//может, собрать робота?
	L"Болтун может сделать варево, обманывающее жуков.",
	L"Кит отошел от дел.",
	L"Говард поставлял цианиды Дейдране.",
	L"Встретили торговца Кита из Камбрии.",
	//46-50
	L"Встретили Говарда, фармацевта из Балайма.",
	L"Встретили Перко. Он держит небольшую мастерскую.",
	L"Встретили Сэма из Балайма. Он торгует железками.",
	L"Франц разбирается в электронике и других вещах.",
	L"Арнольд держит мастерскую в Граме.",
	//51-55
	L"Фредо из Грама чинит электронику.",
	L"Один богатей из Балайма дал вам денег.",
	L"Встретили старьевщика Джейка.",
	L"Один бродяга дал нам электронную карточку.",
	L"Вальтер подкуплен, он откроет дверь в подвал.",
	//56-60
	L"Дэйв заправит машину бесплатно, если будет бензин.",
	L"Дали взятку Пабло.",
	L"Босс держит деньги в шахте Сан-Моны.",
	L"%s: победа в бое без правил.",
	L"%s: проигрыш в бое без правил.",
	//61-65
	L"%s: дисквалификация в бое без правил.",
	L"В заброшенной шахте найдена куча денег.",
	L"Встречен убийца, посланный Боссом.",
	L"Потерян контроль над сектором",				//ENEMY_INVASION_CODE
	L"Отбита атака врага",
	//66-70
	L"Сражение проиграно",							//ENEMY_ENCOUNTER_CODE
	L"Смертельная засада",						//ENEMY_AMBUSH_CODE
	L"Вырвались из засады",
	L"Атака провалилась!",			//ENTERING_ENEMY_SECTOR_CODE
	L"Успешная атака!",
	//71-75
	L"Атака тварей",			//CREATURE_ATTACK_CODE
	L"Кошки-убийцы уничтожили ваш отряд.",			//BLOODCAT_AMBUSH_CODE
	L"Все кошки-убийцы убиты",
	L"%s был убит(а).",
	L"Отдали Кармену голову террориста.",
	//76-80
	L"Убийца ушёл.",
	L"%s убит(а) вашим отрядом.",
	L"Встретили Вальдо, авиатехника.",
	L"Начат ремонт вертолета. Будет закончен через %d часов.",
};
*/

STR16 pHistoryLocations[] =
{
	u"Н/Д",						// N/A is an acronym for Not Applicable
};

// icon text strings that appear on the laptop

STR16 pLaptopIcons[] =
{
	u"Почта",
	u"Сайты",
	u"Финансы",
	u"Команда",
	u"Журнал",
	u"Данные",
	u"Выключить",
	u"sir-FER 4.0",			// our play on the company name (Sirtech) and web surFER
};

// bookmarks for different websites
// IMPORTANT make sure you move down the Cancel string as bookmarks are being added

STR16 pBookMarkStrings[] =
{
	u"A.I.M.",
	u"Бобби Рэй",
	u"I.M.P.",
	u"M.E.R.C.",
	u"Похороны",
	u"Цветы",
	u"Страховка",
	u"Отмена",
	u"Энциклопедия",
	u"Брифинг-зал",
	u"Журнал",
	u"MeLoDY",	// TODO.Translate
	u"WHO",
	u"Kerberus",
};

STR16 pBookmarkTitle[] =
{
	u"Закладки",
	u"Позже это меню можно вызвать правым щелчком мыши.",
};

// When loading or download a web page

STR16 pDownloadString[] =
{
	u"Загрузка",
	u"Обновление",
};

//This is the text used on the bank machines, here called ATMs for Automatic Teller Machine

STR16 gsAtmSideButtonText[] =
{
	u"OK",
	u"Взять", 			// take money from merc
	u"Дать", 			// give money to merc
	u"Отмена", 			// cancel transaction
	u"Очист.", 			// clear amount being displayed on the screen
};

STR16 gsAtmStartButtonText[] =
{
	u"Перевести $", 		// transfer money to merc -- short form
	u"Параметры", 			// view stats of the merc
	u"Снаряжение", 			// view the inventory of the merc
	u"Контракт",
};

STR16 sATMText[ ]=
{
	u"Перевести средства?", 		// transfer funds to merc?
	u"Уверены?", 			// are we certain?
	u"Ввести сумму", 		// enter the amount you want to transfer to merc
	u"Выбрать тип", 		// select the type of transfer to merc
	u"Не хватает денег", 	// not enough money to transfer to merc
	u"Сумма должна быть кратна $10", // transfer amount must be a multiple of $10
};

// Web error messages. Please use foreign language equivilant for these messages. 
// DNS is the acronym for Domain Name Server
// URL is the acronym for Uniform Resource Locator

STR16 pErrorStrings[] =
{
	u"Ошибка",
	u"Сервер не имеет записи DNS.",	
	u"Проверьте адрес и попробуйте ещё раз.",
	u"OK", //Превышено время ожидания ответа сервера.
	u"Обрыв соединения с сервером.",
};


STR16 pPersonnelString[] =
{
	u"Бойцов:", 			// mercs we have
};


STR16 pWebTitle[ ]=
{
	u"sir-FER 4.0",		// our name for the version of the browser, play on company name
};


// The titles for the web program title bar, for each page loaded

STR16 pWebPagesTitles[] =
{
	u"A.I.M.",
	u"A.I.M. Состав",
	u"A.I.M. Портреты",		// a mug shot is another name for a portrait
	u"A.I.M. Сортировка",
	u"A.I.M.",
	u"A.I.M. Галерея",
	u"A.I.M. Правила",
	u"A.I.M. История",
	u"A.I.M. Ссылки",
	u"M.E.R.C.",
	u"M.E.R.C. Счета",
	u"M.E.R.C. Регистрация",
	u"M.E.R.C. Оглавление",
	u"Бобби Рэй",
	u"Бобби Рэй - оружие",
	u"Бобби Рэй - боеприпасы",
	u"Бобби Рэй - броня",
	u"Бобби Рэй - разное",					//misc is an abbreviation for miscellaneous
	u"Бобби Рэй - вещи б/у.",
	u"Бобби Рэй - почтовый заказ",
	u"I.M.P.",
	u"I.M.P.",
	u"\"Цветы по всему миру\"",
	u"\"Цветы по всему миру\" - галерея",
	u"\"Цветы по всему миру\" - бланк заказа",
	u"\"Цветы по всему миру\" - открытки",
	u"Страховые агенты: Малеус, Инкус и Стэйпс",
	u"Информация",
	u"Контракт",
	u"Комментарии",
	u"Похоронная служба Макгилликатти",
	u"",
	u"Адрес не найден.",
	u"%s Пресс-служба - Сводка по конфликту",
	u"%s Пресс-служба - Боевые отчеты",
	u"%s Пресс-служба - Последние новости",
	u"%s Пресс-служба - О нас",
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
	u"Бобби Рэй - последние поступления",
	u"Энциклопедия",
	u"Энциклопедия - данные",
	u"Брифинг-зал",
	u"Брифинг-зал - данные",
	u"Брифинг-зал",
	u"A.I.M. Галерея",
};

STR16 pShowBookmarkString[] =
{
	u"Подсказка",
	u"Щелкните ещё раз по кнопке \"Сайты\" для открытия списка.",
};

STR16 pLaptopTitles[] =
{
	u"Почтовый ящик",
	u"Просмотр данных",
	u"Персонал",
	u"Финансовый отчет",
	u"Журнал",
};

STR16 pPersonnelDepartedStateStrings[] =
{
	//reasons why a merc has left.
	u"Погиб в бою",
	u"Уволен",
	u"Другое",
	u"Вышла замуж",
	u"Контракт истёк",
	u"Выход",
};
// personnel strings appearing in the Personnel Manager on the laptop

STR16 pPersonelTeamStrings[] =
{
	u"В команде",
	u"Выбывшие",
	u"Гонорар за день:",
	u"Наибольший гонорар:",
	u"Наименьший гонорар:",
	u"Погибло в боях:",
	u"Уволено:",
	u"Другое:",
};


STR16 pPersonnelCurrentTeamStatsStrings[] =
{
	u"Худший",
	u"Среднее",
	u"Лучший",
};


STR16 pPersonnelTeamStatsStrings[] =
{
	u"ЗДР",
	u"ПРВ",
	u"ЛОВ",
	u"СИЛ",
	u"ЛИД",
	u"ИНТ",
	u"ОПТ",
	u"МЕТ",
	u"МЕХ",
	u"ВЗР",
	u"МЕД",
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
	u"Контракт",
};

// text that appears on the update panel buttons

STR16 pUpdatePanelButtons[] =
{
	u"Далее",
	u"Стоп",
};

// Text which appears when everyone on your team is incapacitated and incapable of battle

CHAR16 LargeTacticalStr[][ LARGE_STRING_LENGTH ] =
{
	u"Вы потерпели поражение в этом секторе!",
	u"Рептионы, не испытывая угрызений совести, пожрут всех до единого!",
	u"Ваши бойцы захвачены в плен (некоторые без сознания)!",
	u"Ваши бойцы захвачены в плен.",
};


//Insurance Contract.c
//The text on the buttons at the bottom of the screen.

STR16			InsContractText[] = 
{ 
	u"Назад",
	u"Дальше",
	u"Да",
	u"Очистить",
};



//Insurance Info
// Text on the buttons on the bottom of the screen

STR16		InsInfoText[] = 
{ 
	u"Назад", 
	u"Дальше",
};



//For use at the M.E.R.C. web site. Text relating to the player's account with MERC

STR16			MercAccountText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Внести сумму",
	u"В начало", 
	u"Номер счета:",
	u"Наемник",
	u"Дней",
	u"Ставка",
	u"Стоимость",
	u"Всего:",
	u"Вы подтверждаете платеж в размере %s?",		//the %s is a string that contains the dollar amount ( ex. "$150" )
};

// Merc Account Page buttons
STR16			MercAccountPageText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Назад",
	u"Дальше",
};


//For use at the M.E.R.C. web site. Text relating a MERC mercenary


STR16			MercInfo[] =
{
	u"Здоровье",
	u"Проворность",
	u"Ловкость",
	u"Сила",
	u"Лидерство",
	u"Интеллект",
	u"Уровень опыта",
	u"Меткость",
	u"Механика",
	u"Взрывчатка",
	u"Медицина",

	u"Назад",
	u"Нанять",
	u"Дальше",
	u"Дополнительная информация",
	u"В начало",
	u"Нанят",
	u"Оплата",
	u"в день",
	u"Снаряж.:",
	u"Всего:",
	u"Погиб",

	u"У вас уже полная команда из наемников.",
	u"Со снаряжением?",
	u"Недоступно",
	u"Неоплаченные счета",
	u"Информация",
	u"Снаряжение",
};



// For use at the M.E.R.C. web site. Text relating to opening an account with MERC

STR16			MercNoAccountText[] =
{
	//Text on the buttons at the bottom of the screen
	u"Открыть счет",
	u"Отмена",
	u"Вы ещё не зарегистрировались. Желаете открыть счёт?",
};



// For use at the M.E.R.C. web site. MERC Homepage

STR16			MercHomePageText[] =
{
	//Description of various parts on the MERC page
	u"Спек Т. Кляйн, основатель и хозяин",
	u"Открыть счёт",
	u"Просмотр счёта",
	u"Просмотр файлов",
	// The version number on the video conferencing system that pops up when Speck is talking
	u"Speck Com v3.2",
	u"Денежный перевод не состоялся. Недостаточно средств на счету.",
};

// For use at MiGillicutty's Web Page.

STR16	sFuneralString[] =
{
	u"Похоронное агентство Макгилликатти: скорбим вместе с семьями усопших с 1983 г.",
	u"Директор по похоронам и бывший наемник А.I.М. - Мюррэй Макгилликатти \"Папаша\", специалист по части похорон.",
	u"Всю жизнь Папашу сопровождали смерть и утраты, поэтому он, как никто, познал их тяжесть.",
	u"Похоронное агентство Макгилликатти предлагает широкий спектр ритуальных услуг - от жилетки, в которую можно поплакать, до восстановления сильно поврежденных останков.",
	u"Похоронное агентство Макгилликатти поможет вам и вашим родственникам покоиться с миром.",

	// Text for the various links available at the bottom of the page
	u"ДОСТАВКА ЦВЕТОВ",
	u"КОЛЛЕКЦИЯ УРН И ГРОБОВ",
	u"УСЛУГИ ПО КРЕМАЦИИ",
	u"ПОМОЩЬ В ПРОВЕДЕНИИ ПОХОРОН",
	u"ПОХОРОННЫЕ РИТУАЛЫ",

	// The text that comes up when you click on any of the links ( except for send flowers ).
	u"К сожалению, наш сайт не закончен, в связи с утратой в семье. Мы постараемся продолжить работу после прочтения завещания и выплат долгов умершего. Сайт вскоре откроется.",
	u"Мы искренне сочувствуем вам в это трудное время. Заходите ещё.",
};

// Text for the florist Home page

STR16			sFloristText[] = 
{
	//Text on the button on the bottom of the page

	u"Галерея",

	//Address of United Florist

	u"\"Мы сбросим ваш букет где угодно!\"",
	u"1-555-SCENT-ME",
	u"333 NoseGay Dr,Seedy City, CA USA 90210",
	u"http://www.scent-me.com",

	// detail of the florist page

	u"Мы работаем быстро и эффективно!",
	u"Гарантируем доставку на следующий день практически в любой уголок мира. Есть некоторые ограничения.",
	u"Гарантируем самые низкие цены в мире!",
	u"Покажите нам рекламу более дешевого сервиса и получите 10 бесплатных роз.",
	u"\"Крылатая Флора\", занимаемся фауной и цветами с 1981 г.",
	u"Наши летчики, бывшие пилоты бомбардировщиков, сбросят ваш букет в радиусе 10 миль от заданного района. Когда угодно и сколько угодно!",
	u"Позвольте нам удовлетворить ваши цветочные фантазии.",
	u"Пусть Брюс, известный во всем мире садовник, сам соберет вам отличный букет в нашем саду.",
	u"И запомните, если у нас нет таких цветов, мы быстро вырастим то, что вам надо!",
};



//Florist OrderForm

STR16			sOrderFormText[] = 
{
	//Text on the buttons

	u"Назад",
	u"Послать",
	u"Отмена",
	u"Галерея",

	u"Название букета:",
	u"Цена:",
	u"Номер заказа:",
	u"Доставить",
	u"Завтра",
	u"Как будете в тех краях",
	u"Место доставки",
	u"Дополнительно",
	u"Сломать цветы ($10)",
	u"Черные розы ($20)",
	u"Увядший букет ($10)",
	u"Фруктовый пирог (если есть) ($10)",
	u"Текст поздравления:",
	u"Ввиду небольшого размера открытки, постарайтесь уложиться в 75 символов.",
	u"...или выберите одну из",

	u"СТАНДАРТНЫХ ОТКРЫТОК",
	u"Информация о счете",

	//The text that goes beside the area where the user can enter their name

	u"Название:",
};




//Florist Gallery.c

STR16		sFloristGalleryText[] =
{
	//text on the buttons

	u"Назад",	//abbreviation for previous
	u"Дальше",	//abbreviation for next

	u"Выберите букет, которые хотите послать.",
	u"Примечание: Если Вам нужно послать увядший или сломанный букет - заплатите еще $10.",

	//text on the button

	u"В начало",
};

//Florist Cards

STR16			sFloristCards[] =
{
	u"Выберите текст, который будет напечатан на открытке.",
	u"Назад",
};



// Text for Bobby Ray's Mail Order Site

STR16			BobbyROrderFormText[] = 
{
	u"Бланк заказа",		//Title of the page
	u"Штк",					// The number of items ordered
	u"Вес (%s)",			// The weight of the item
	u"Название",			// The name of the item
	u"цена 1 вещи",			// the item's weight
	u"Итого",				// The total price of all of items of the same type
	u"Стоимость",			// The sub total of all the item totals added
	u"ДиУ (см. Место Доставки)",		// S&H is an acronym for Shipping and Handling 
	u"Всего",				// The grand total of all item totals + the shipping and handling
	u"Место доставки",
	u"Скорость доставки",	// See below
	u"Цена (за %s.)",		// The cost to ship the items
	u"Экспресс-доставка",	// Gets deliverd the next day
	u"2 рабочих дня",		// Gets delivered in 2 days
	u"Обычная доставка",	// Gets delivered in 3 days
	u"ОЧИСТИТЬ",//15			// Clears the order page
	u"ЗАКАЗАТЬ",			// Accept the order
	u"Назад",				// text on the button that returns to the previous page
	u"В начало",			// Text on the button that returns to the home page
	u"* - вещи, бывшие в употреблении",		// Disclaimer stating that the item is used
	u"Вы не можете это оплатить.",		//20	// A popup message that to warn of not enough money
	u"<НЕ ВЫБРАНО>",					// Gets displayed when there is no valid city selected
	u"Вы действительно хотите отправить груз в %s?",		// A popup that asks if the city selected is the correct one
	u"Вес груза**",			// Displays the weight of the package
	u"** Мин. вес",			// Disclaimer states that there is a minimum weight for the package
	u"Заказы",
};

STR16			BobbyRFilter[] =
{
	// Guns
	u"Пистолеты",
	u"Авт.пистол.",
	u"ПП",
	u"Винтовки",
	u"Сн.винтовки",
	u"Шт.винтовки",
	u"Пулеметы",
	u"Дробовики",
	u"Тяжелое",

	// Ammo
	u"Пистолеты",
	u"Авт.пистол.",
	u"ПП",
	u"Винтовки",
	u"Сн.винтовки",
	u"Шт.винтовки",
	u"Пулеметы",
	u"Дробовики",

	// Used
	u"Оружие",
	u"Броня",
	u"Разгр.с-мы",
	u"Разное",

	// Armour
	u"Каски",
	u"Жилеты",
	u"Брюки",
	u"Пластины",

	// Misc
	u"Режущие",
	u"Метательн.",
	u"Дробящие",
	u"Гранаты",
	u"Бомбы",
	u"Аптечки",
	u"Наборы",
	u"Головные",
	u"Разгр.с-мы",
	u"Прицелы", // Madd: new BR filters
	u"Рукоят./ЛЦУ",
	u"Дул.насад.",
	u"Приклады",
	u"Маг./спуск.",
	u"Др. навеска",
	u"Разное",
};


// This text is used when on the various Bobby Ray Web site pages that sell items

STR16			BobbyRText[] = 
{
	u"Заказать",		// Title
	// instructions on how to order
	u"Нажмите на товар. Левая кнопка - добавить, правая кнопка - уменьшить. После того как выберете товар, оформите заказ.",

	//Text on the buttons to go the various links

	u"Назад",
	u"Оружие",
	u"Патроны",
	u"Броня",
	u"Разное",		//misc is an abbreviation for miscellaneous
	u"Б/У",
	u"Далее",
	u"БЛАНК ЗАКАЗА",
	u"В начало",

	//The following 2 lines are used on the Ammunition page.  
	//They are used for help text to display how many items the player's merc has
	//that can use this type of ammo

	u"У вашей команды есть",
	u"оружее, использующее этот тип боеприпасов",

	//The following lines provide information on the items

	u"Вес:",			// Weight of all the items of the same type
	u"Кал.:",			// the caliber of the gun
	u"Маг:",			// number of rounds of ammo the Magazine can hold
	u"Дист:",			// The range of the gun
	u"Урон:",			// Damage of the weapon
	u"Скор:",			// Weapon's Rate Of Fire, acronym ROF
	u"ОД:",				// Weapon's Action Points, acronym AP
	u"Оглушение:",		// Weapon's Stun Damage
	u"Броня:",			// Armour's Protection
	u"Камуф.:",			// Armour's Camouflage
	u"Цена:",			// Cost of the item
	u"Склад:",			// The number of items still in the store's inventory
	u"Штук в заказе:",	// The number of items on order
	u"Урон:",			// If the item is damaged
	u"Вес:",			// the Weight of the item
	u"Итого:",			// The total cost of all items on order
	u"* %% до износа",	// if the item is damaged, displays the percent function of the item

	//Popup that tells the player that they can only order 10 items at a time
	
	u"Чёрт! В эту форму можно внести не более " ,//First part
	u" позиций для одного заказа. Если хотите заказать больше (а мы надеемся, вы хотите), то заполните еще один заказ и примите наши извинения за неудобства.", 

	// A popup that tells the user that they are trying to order more items then the store has in stock

	u"Извините, но данного товара нет на складе. Попробуйте заглянуть позже.",

	//A popup that tells the user that the store is temporarily sold out

	u"Извините, но данного товара пока нет на складе.",

};


// Text for Bobby Ray's Home Page

STR16			BobbyRaysFrontText[] =
{
	//Details on the web site

	u"Здесь вы найдете лучшие и новейшие образцы оружия",
	u"Мы снабдим вас всем, что нужно для победы над противником",
	u"ВЕЩИ Б/У",

	//Text for the various links to the sub pages

	u"РАЗНОЕ",
	u"ОРУЖИЕ",
	u"БОЕПРИПАСЫ",
	u"БРОНЯ",

	//Details on the web site

	u"Если у нас чего-то нет, то этого нет нигде!",
	u"В разработке",
};



// Text for the AIM page.
// This is the text used when the user selects the way to sort the aim mercanaries on the AIM mug shot page

STR16			AimSortText[] =
{
	u"А.I.M. Состав",		// Title
	// Title for the way to sort
	u"Сортировка:",

	// sort by...

	u"Цена",
	u"Опыт",
	u"Меткость",
	u"Механика",
	u"Взрывчатка",
	u"Медицина",
	u"Здоровье",
	u"Проворность",
	u"Ловкость",
	u"Сила",
	u"Лидерство",
	u"Мудрость",
	u"Имя",

	//Text of the links to other AIM pages

	u"Фотографии наёмников",
	u"Информация о наёмниках",
	u"Архив A.I.M.", 

	// text to display how the entries will be sorted

	u"По возрастанию",
	u"По убыванию",
};


//Aim Policies.c
//The page in which the AIM policies and regulations are displayed

STR16		AimPolicyText[] =
{
	// The text on the buttons at the bottom of the page

	u"Назад",
	u"В начало", 
	u"Оглавление",
	u"Дальше",
	u"Не согласен",
	u"Согласен",
};



//Aim Member.c
//The page in which the players hires AIM mercenaries

// Instructions to the user to either start video conferencing with the merc, or to go the mug shot index

STR16			AimMemberText[] =
{
	u"Левый щелчок",
	u"связаться с бойцом.",
	u"Правый щелчок - ",
	u"фотографии бойцов.",
};

//Aim Member.c
//The page in which the players hires AIM mercenaries

STR16			CharacterInfo[] =
{
	// The various attributes of the merc

	u"Здоровье",
	u"Проворность",
	u"Ловкость",
	u"Сила",
	u"Лидерство",
	u"Интеллект",
	u"Уровень опыта",
	u"Меткость",
	u"Механика",
	u"Взрывчатка",
	u"Медицина",

	// the contract expenses' area

	u"Гонорар",
	u"Срок",
	u"1 день",
	u"7 дней",
	u"14 дней",

	// text for the buttons that either go to the previous merc, 
	// start talking to the merc, or go to the next merc

	u"<<",
	u"Связаться",
	u">>",

	u"Дополнительная информация",		// Title for the additional info for the merc's bio
	u"Действующий состав",				// Title of the page
	u"Снаряжение:",						// Displays the optional gear cost
	u"Снаряж.",				//"gear",	//tais: Displays the optional gear cost in nsgi, this moved and can have only a small room, so just make it "gear" without extra's
	u"Стоимость мед. депозита",			// If the merc required a medical deposit, this is displayed
	u"Набор 1",				// Text on Starting Gear Selection Button 1
	u"Набор 2",				// Text on Starting Gear Selection Button 2
	u"Набор 3",				// Text on Starting Gear Selection Button 3
	u"Набор 4",				// Text on Starting Gear Selection Button 4
	u"Набор 5",				// Text on Starting Gear Selection Button 5
};


//Aim Member.c
//The page in which the player's hires AIM mercenaries

//The following text is used with the video conference popup

STR16			VideoConfercingText[] =
{
	u"Сумма контракта:",				//Title beside the cost of hiring the merc

	//Text on the buttons to select the length of time the merc can be hired

	u"1 день",
	u"7 дней",
	u"14 дней",

	//Text on the buttons to determine if you want the merc to come with the equipment 

	u"Без снаряжения",
	u"Со снаряжением",

	// Text on the Buttons

	u"ОПЛАТИТЬ",			// to actually hire the merc
	u"ОТМЕНА",				// go back to the previous menu
	u"НАНЯТЬ",				// go to menu in which you can hire the merc
	u"ОТБОЙ",				// stops talking with the merc
	u"ЗАКРЫТЬ",
	u"СООБЩЕНИЕ",			// if the merc is not there, you can leave a message 

	//Text on the top of the video conference popup

	u"Видеоконференция с",
	u"Подключение. . .",

	u"+ страховка"			// Displays if you are hiring the merc with the medical deposit
};



//Aim Member.c
//The page in which the player hires AIM mercenaries

// The text that pops up when you select the TRANSFER FUNDS button

STR16			AimPopUpText[] =
{
	u"ПРОИЗВЕДЕН ЭЛЕКТРОННЫЙ ПЛАТЕЖ",	// You hired the merc
	u"НЕЛЬЗЯ ПЕРЕВЕСТИ СРЕДСТВА",		// Player doesn't have enough money, message 1
	u"НЕ ХВАТАЕТ СРЕДСТВ",				// Player doesn't have enough money, message 2

	// if the merc is not available, one of the following is displayed over the merc's face

	u"На задании",
	u"Пожалуйста, оставьте сообщение",
	u"Скончался",

	//If you try to hire more mercs than game can support

	u"У вас уже полная команда из наемников.",

	u"Автоответчик",
	u"Сообщение оставлено на автоответчике",
};


//AIM Link.c

STR16			AimLinkText[] =
{
	u"A.I.M. Ссылки",	//The title of the AIM links page
};



//Aim History

// This page displays the history of AIM

STR16			AimHistoryText[] =
{
	u"A.I.M. История",			//Title

	// Text on the buttons at the bottom of the page

	u"Назад",
	u"В начало", 
	u"A.I.M. Галерея",
	u"Дальше",
};


//Aim Mug Shot Index

//The page in which all the AIM members' portraits are displayed in the order selected by the AIM sort page.

STR16			AimFiText[] =
{
	// displays the way in which the mercs were sorted

	u"Цена",
	u"Опыт",
	u"Меткость",
	u"Механика",
	u"Взрывчатка",
	u"Медицина",
	u"Здоровье",
	u"Проворность",
	u"Ловкость",
	u"Сила",
	u"Лидерство",
	u"Мудрость",
	u"Имя",

	// The title of the page, the above text gets added at the end of this text

	u"Состав A.I.M. По возрастанию, критерий - %s",
	u"Состав A.I.M. По убыванию, критерий - %s",

	// Instructions to the players on what to do

	u"Левый щелчок",
	u"Выбрать наёмника",
	u"Правый щелчок",
	u"Критерий сортировки",

	// Gets displayed on top of the merc's portrait if they are...

	u"Выбыл",
	u"Скончался",
	u"На задании",
};



//AimArchives.
// The page that displays information about the older AIM alumni merc... mercs who are no longer with AIM

STR16			AimAlumniText[] =
{
	// Text of the buttons

	u"СТР. 1",
	u"СТР. 2",
	u"СТР. 3",

	u"A.I.M. Галерея",	// Title of the page

	u"ОК",			// Stops displaying information on selected merc
	u"След. стр.",
};






//AIM Home Page

STR16			AimScreenText[] =
{
	// AIM disclaimers
	
	u"A.I.M. и логотип A.I.M. - зарегистрированные во многих странах торговые марки.",
	u"Так что и не думай подражать нам.",
	u"(с) 1998-1999 A.I.M., Ltd. Все права защищены.",

	//Text for an advertisement that gets displayed on the AIM page

	u"\"Цветы по всему миру\"",
	u"\"Мы сбросим ваш букет где угодно!\"",
	u"Сделай как надо",
	u"...в первый раз",
	u"Если у нас нет такого ствола, то он вам и не нужен.",
};


//Aim Home Page

STR16			AimBottomMenuText[] =
{
	//Text for the links at the bottom of all AIM pages
	u"В начало",
	u"Наёмники",
	u"Архив",
	u"Правила",
	u"Информация",
	u"Ссылки",
};



//ShopKeeper Interface
// The shopkeeper interface is displayed when the merc wants to interact with 
// the various store clerks scattered through out the game.

STR16 SKI_Text[ ] = 
{
	u"ИМЕЮЩИЕСЯ ТОВАРЫ",	//Header for the merchandise available
	u"СТР.",				//The current store inventory page being displayed
	u"ОБЩАЯ ЦЕНА",			//The total cost of the the items in the Dealer inventory area
	u"ОБЩАЯ ЦЕННОСТЬ",		//The total value of items player wishes to sell
	u"ОЦЕНКА",				//Button text for dealer to evaluate items the player wants to sell
	u"ПЕРЕВОД",				//Button text which completes the deal. Makes the transaction.
	u"УЙТИ",				//Text for the button which will leave the shopkeeper interface.
	u"ЦЕНА РЕМОНТА",		//The amount the dealer will charge to repair the merc's goods
	u"1 ЧАС",				// SINGULAR! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"%d ЧАСОВ",			// PLURAL!   The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"ИСПРАВНО",			// Text appearing over an item that has just been repaired by a NPC repairman dealer
	u"Вам уже некуда класть вещи.",	//Message box that tells the user there is no more room to put there stuff
	u"%d МИНУТ",			// The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"Выбросить предмет на землю.",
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
	u"OK",					//Transfer the money
	u"Взять",				//Take money from the player
	u"Дать",				//Give money to the player
	u"Отмена",				//Cancel the transfer
	u"Очистить",			//Clear the money display
};


//Shopkeeper Interface
STR16	gzSkiAtmText[] = 
{	

	// Text on the bank machine panel that....
	u"Выберите тип",			//tells the user to select either to give or take from the merc
	u"Введите сумму",			//Enter the amount to transfer
	u"Перевести деньги бойцу",	//Giving money to the merc
	u"Забрать деньги у бойца",	//Taking money from the merc
	u"Недостаточно средств",	//Not enough money to transfer
	u"Баланс",					//Display the amount of money the player currently has
};


STR16	SkiMessageBoxText[] =
{
	u"Желаете снять со счета %s, чтобы покрыть разницу?",
	u"Недостаточно средств. Не хватает %s",
	u"Желаете снять со счета %s, чтобы оплатить полную стоимость?",
	u"Попросить торговца сделать перевод",
	u"Попросить торговца починить выбранные предметы",
	u"Закончить беседу",
	u"Текущий баланс",
};


//OptionScreen.c

STR16	zOptionsText[] = 
{
	//button Text
	u"Сохранить",
	u"Загрузить",
	u"Выход",
	u">>",
	u"<<",
	u"Готово",

	//Text above the slider bars
	u"Звуки",
	u"Речь",
	u"Музыка",

	//Confirmation pop when the user selects..
	u"Выйти из игры и вернуться в главное меню?",

	u"Необходимо выбрать или \"Речь\", или \"Субтитры\"",
};


//SaveLoadScreen 
STR16			zSaveLoadText[] = 
{
	u"Сохранить",
	u"Загрузить",
	u"Отмена",
	u"Сохранение выбрано",
	u"Загрузка выбрана",

	u"Игра успешно сохранена",
	u"ОШИБКА сохранения игры!",
	u"Игра успешно загружена",
	u"ОШИБКА загрузки игры!",

	u"Это сохранение было сделано иной версией игры. Скорее всего, загрузить его не удастся. Все равно продолжить?",

	u"Возможно, файлы сохранений повреждены. Желаете их удалить?",

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Версия сохранений игры была изменена. Просим сообщить, если это изменение привело к какой-либо ошибке. Пытаемся загрузить?",
#else
	u"Попытка загрузить сохранение игры устаревшей версии. Автоматически обновить его и загрузить?",
#endif

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Версия игры и файлов сохранений была изменена. Просим сообщить, если это изменение привело к какой-либо ошибке. Пытаемся загрузить?",
#else
	u"Попытка загрузить сохранение игры устаревшей версии. Автоматически обновить его и загрузить?",
#endif

	u"Вы решили записать игру на существующее сохранение #%d?",
	u"Хотите загрузить игру из сохранения #",


	//The first %d is a number that contains the amount of free space on the users hard drive,
	//the second is the recommended amount of free space.
	u"У вас заканчивается свободное место на жестком диске. Сейчас свободно %d Мб, а требуется %d Мб свободного места для JA.",

	u"Сохраняю",		//When saving a game, a message box with this string appears on the screen

	u"Нормальный",
	u"Огромный",
	u"нет",
	u"да",

	u"Элементы фантастики",
	u"Платиновая серия",

	u"Ассортимент Бобби Рэя",
	u"Нормальный",
	u"Большой",
	u"Огромный",
	u"Всё и сразу",

	u"Сохраненная игра была начата в режиме \"Нового Инвентаря\", этот режим не работает при разрешении экрана 640х480. Измените разрешение и загрузите игру снова.",
	u"Загрузка игры, начатой в режиме \"Нового Инвентаря\", невозможна. Установите в Ja2.ini игровую папку 'Data-1.13' и повторите попытку.",

	u"Размер отряда, заданный в сохраненной игре, не поддерживается текущим разрешением. Увеличьте разрешение экрана и попробуйте снова.", 
	u"Количество товара у Бобби Рэя",
};



//MapScreen
STR16		zMarksMapScreenText[] =
{
	u"Уровень карты",
	u"У вас нет ополченцев. Чтобы они появились, вам нужно склонить на свою сторону горожан.",
	u"Доход в сутки",
	u"Наемник застрахован", 
	u"%s не нуждается в отдыхе.", 
	u"%s на марше и не может лечь спать.", 
	u"%s валится с ног от усталости, погоди немного.",
	u"%s ведет машину.",
	u"Отряд не может двигаться, когда один из наемников спит.",

	// stuff for contracts
	u"Хотя у вас и есть деньги на подписание контракта, но их не хватит, чтобы оплатить страховку наемника.",
	u"%s: продление страховки составит %s за %d дополнительных дней. Желаете заплатить?",
	u"Предметы в секторе",
	u"Жизнь наемника застрахована.",
	
	// other items
	u"Медики", // people acting a field medics and bandaging wounded mercs 
	u"Раненые", // people who are being bandaged by a medic 
	u"Готово", // Continue on with the game after autobandage is complete 
	u"Стоп", // Stop autobandaging of patients by medics now 
	u"Извините, этот пункт недоступен в демонстрационной версии.", // informs player this option/button has been disabled in the demo 
	u"%s: нет инструментов.",
	u"%s: нет аптечки.",
	u"Здесь недостаточно добровольцев для тренировки.",
	u"В %s максимальное количество ополченцев.",
	u"У наемника ограниченный контракт.", 
	u"Контракт наемника не застрахован",
	u"Стратегическая карта",
	// HEADROCK HAM 4: Prompt messages when turning on Mobile Militia Restrictions view.
	u"Сейчас у вас нет мобильных групп ополчения. Включите этот режим в следующий раз, когда наберёте их.",
	u"Здесь показано, куда ваши мобильные отряды могут пройти, и куда нет. СЕРЫЙ = не пойдут туда. КРАСНЫЙ = могут пойти туда, но вы запретили им. ЖЁЛТЫЙ = могут вступить в сектор, но не могут его покинуть. ЗЕЛЁНЫЙ = могут свободно передвигаться. Правым щелчком кнопки мыши можно менять цветовой статус сектора.",

	// Flugente: disease texts describing what a map view does	// TODO.Translate
	u"This view shows in which sectors disease has broken out. The number indicates the mean magnitude of infection per person, the colour indicates how widespread it is. GREY= No disease known of. GREEN to RED = escalating levels of infection.",
};


STR16 pLandMarkInSectorString[] =
{
	u"Отряд %d заметил кого-то в секторе %s.",
	u"Отряд %s заметил кого-то в секторе %s.",
};

// confirm the player wants to pay X dollars to build a militia force in town
STR16 pMilitiaConfirmStrings[] =
{
	u"Тренировка отряда ополченцев будет стоить $", // telling player how much it will cost
	u"Подтвердить платеж?", // asking player if they wish to pay the amount requested
	u"Вы не можете себе этого позволить.", // telling the player they can't afford to train this town
	u"Продолжить тренировку в %s (%s %d)?", // continue training this town?
	u"Цена $", // the cost in dollars to train militia
	u"( Д/Н )",   // abbreviated yes/no
	u"",	// unused
	u"Тренировка ополчения в секторе %d будет стоить $%d. %s", // cost to train sveral sectors at once
	u"У вас нет $%d, чтобы приступить к тренировке ополчения.",
	u"%s: Требуется не менее %d процентов лояльности, чтобы продолжить тренировку ополчения.",
	u"Больше вы не можете тренировать ополчение в %s.",
	u"У вас нет $%d чтобы тренировать здесь мобильное подразделение.",
	u"Продолжить тренировку мобильного подразделения в %s (%s %d)?",
	u"Тренировка мобильного подразделения в секторе %d обойдётся в $ %d. %s",
	u"Тренировка мобильного подразделения ополченцев обойдётся в $",
	u"Вы не можете больше тренировать мобильное ополчение, так как достигнут максимум (%d/%d). Вам необходимо сначала %s для того, чтобы продложить тренировку.", 
	u"освободить больше городских секторов", 
	u"освободить новые городские сектора", 
	u"освободить больше городов", 
	u"восстановить потерянные прогресс",
	u"продвинуться дальше", 
	u"нанять больше повстанцев",
	u"Лидер ополченцев сообщает вам, что %d человек дезертировали перед лицом противника %s.", 
};

//Strings used in the popup box when withdrawing, or depositing money from the $ sign at the bottom of the single merc panel
STR16	gzMoneyWithdrawMessageText[] = 
{
	u"За один раз вы можете снять со счета не более $20 000.",
	u"Вы решили положить %s на свой счет?",
};

STR16	gzCopyrightText[] = 
{
	u"Авторские права (C) 1999 Sir-Tech Canada Ltd. Все права защищены.",
};

//option Text
STR16		zOptionsToggleText[] = 
{
	u"Речь",
	u"Молчаливые герои",
	u"Субтитры",
	u"Пауза в диалогах",
	u"Анимированный дым",
	u"Кровь и жестокость", 
	u"Не трогать мышь!",
	u"Старый метод выбора", 
	u"Показать путь движения",
	u"Показать промахи",
	u"Игра в реальном времени",
	u"Подтверждение сна/подъема",
	u"Метрическая система",
	u"Движущаяся подсветка бойца",
	u"Курсор на бойцов",
	u"Курсор на дверь", 
	u"Мерцание вещей",
	u"Показать кроны деревьев",
	u"Показать каркасы",
	u"Трехмерный курсор",
	u"Показать шанс попадания",
	u"Курсор очереди для гранат",
	u"Злорадные враги",	//Allow Enemy Taunts
	u"Стрельба гранатой навесом",
	u"Красться в реальном времени",
	u"Выбор пробелом след. отряда",
	u"Тени предметов в инвентаре",
	u"Дальность оружия в тайлах",
	u"Одиночный трассер",
	u"Шум дождя",
	u"Вороны",
	u"Подсказки над солдатами",	//Show Soldier Tooltips
	u"Автосохранение каждый ход",
	u"Молчаливый пилот вертолёта",
	u"Подробное описание предметов",		//Enhanced Description Box
	u"Только пошаговый режим",				// add forced turn mode
	u"Подсветить навык к повышению",		//Stat Progress Bars	// Show progress towards stat increase
	u"Новая расцветка стратег. карты",	//Alternate Strategy-Map Colors //Change color scheme of Strategic Map
	u"Заметная летящая пуля",				// Show alternate bullet graphics (tracers)
	u"Показать ранг бойца",						// shows mercs ranks
	u"Показать снаряжение на голове",				//Show Face gear graphics
	u"Показать иконки снаряжения",
	u"Отключить меняющийся курсор",		            // Disable Cursor Swap
	u"Тихая тренировка",						// Madd: mercs don't say quotes while training
	u"Тихий ремонт",						// Madd: mercs don't say quotes while repairing
	u"Тихое лечение",						// Madd: mercs don't say quotes while doctoring
	u"Быстрый ход компьютера",			// Automatic fast forward through AI turns
#ifdef ENABLE_ZOMBIES
	u"Зомби в игре!",						// Flugente Zombies 1.0
#endif
	u"Меню в инвентаре бойца",				// the_bob : enable popups for picking items from sector inv
	u"Отметить оставшихся врагов",
	u"Показывать содержимое разгрузок",
	u"Инвертировать колесо мыши",
	u"Боевой порядок",						// when multiple mercs are selected, they will try to keep their relative distances
	u"--Читерские настройки--",				// TOPTION_CHEAT_MODE_OPTIONS_HEADER,
	u"Ускорить доставку Бобби Рэя",			// force all pending Bobby Ray shipments
	u"-----------------",					// TOPTION_CHEAT_MODE_OPTIONS_END
	u"--Настройки отладочной версии--",		// an example options screen options header (pure text)
	u"Сообщать координаты промахов",		//Report Miss Offsets			// Screen messages showing amount and direction of shot deviation.
	u"Сброс всех игровых настроек",			// failsafe show/hide option to reset all options
	u"В самом деле хотите этого?",			// a do once and reset self option (button like effect)
	u"Отладочные настройки везде",			//Debug Options in other builds		// allow debugging in release or mapeditor
	u"Показать Отладочные настройки",		//DEBUG Render Option group	// an example option that will show/hide other options
	u"Отображать Mouse Regions",		//Render Mouse Regions	// an example of a DEBUG build option
	u"-----------------",					// an example options screen options divider (pure text)

	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"Последняя_Строка_Настроек",	//THE_LAST_OPTION
};

//This is the help text associated with the above toggles.
STR16	zOptionsScreenHelpText[] =
{
	// HEADROCK HAM 4: Added more tooltip text to some toggles, in order to explain them better.

	//speech
	u"Включить или выключить\nголос во время диалогов.",

	//Mute Confirmation
	u"Включить или выключить речевое\nподтверждение выполнения приказов.",

	//Subtitles
	u"Включить или выключить отображение\nсубтитров во время диалогов.",

	//Key to advance speech
	u"Если субтитры включены, выберите этот пункт,\nчтобы успеть прочитать диалоги персонажей.",

	//Toggle smoke animation
	u"Отключите анимацию дыма,\nесли он замедляет игру.",

	//Blood n Gore
	u"Отключите этот пункт, если боитесь крови.",

	//Never move my mouse
	u"Если выключено, то курсор автоматически перемещается\nна кнопку всплывающего окна диалога.", 

	//Old selection method
	u"Если включено, то будет использоваться старый метод выбора наемников\n(для тех, кто привык к управлению предыдущих частей Jagged Alliance).",

	//Show movement path
	u"Если включено, то в режиме реального времени будет отображаться путь передвижения\n(если выключено, нажмите |S|h|i|f|t, чтобы увидеть путь).",

	//show misses
	u"Если включено, то камера будет отслеживать\nтраекторию пуль, прошедших мимо цели.",
	
	//Real Time Confirmation
	u"Если включено, то для приказа на передвижение будет требоваться\nдополнительный подтверждающий щелчок мыши на месте назначения.",

	//Display the enemy indicator
	u"Если включено, то вы получите предупреждение,\nкогда наемники лягут спать или проснутся.",

	//Use the metric system
	u"Если включено, то используется метрическая система мер,\nиначе будет британская.",

	//Merc Lighted movement
	u"При ходьбе карта подсвечивается вокруг бойца (|C|t|r|l+|A|l|t+|G).\nОтключите эту настройку для повышения производительности системы.",

	//Smart cursor
	u"Если включено, то перемещение курсора возле наемника\nавтоматически выбирает его.",

	//snap cursor to the door
	u"Если включено, то перемещение курсора возле двери\nавтоматически помещает его на дверь.",

	//glow items 
	u"Если включено, то все предметы подсвечиваются. (|C|t|r|l+|A|l|t+|I)",

	//toggle tree tops
	u"Если включено, то отображаются кроны деревьев. (|T)",

	//toggle wireframe
	u"Если включено, то у препятствий\nдополнительно показывается каркас. (|C|t|r|l+|A|l|t+|W)",

	u"Если включено, то курсор передвижения\nотображается в 3D. (|H|o|m|e)",

	// Options for 1.13
	u"Если включено, шанс попадания\nпоказывается над курсором.",
	u"Если включено, очередь из гранатомета\nиспользует курсор стрельбы очередями.",
	u"Если включено, враг иногда будет комментировать свои действия.",
	u"Если включено, гранатомёты выстреливают \nзаряд под большим углом к горизонту. (|Q)",
	u"Если включено, игра не переходит в пошаговый режим \nпри обнаружении противника (если враг вас не видит). \nРучной вход в пошаговый режим - |C|t|r|l+|X. (|C|t|r|l+|S|h|i|f|t+|X)",
	u"Если включено, |П|р|о|б|е|л выделяет следующий отряд.",
	u"Если включено, показываются тени предметов в инвентаре.",
	u"Если включено, дальность оружия \nпоказывается в игровых квадратах.",
	u"Если включено, трассирующий эффект\nсоздаётся и одиночным выстрелом.",	
	u"Если включено, будет шум дождя во время непогоды.",
	u"Если включено, вороны присутствуют в игре.",
	u"Если включено, при нажатии кнопки |A|l|t \nи наведении курсора мыши на вражеского солдата\nбудет показана дополнительная информация.",
	u"Если включено, игра будет автоматически\nсохраняться после каждого хода игрока.",
	u"Если включено, Небесный Всадник\nне будет вас раздражать болтливостью.",
	u"Если включено, будет задействовано\nподробное описание предметов.",
	u"Если включено и в секторе присутствует враг,\nпошаговый режим будет задействован\nдо полной зачистки сектора (|C|t|r|l+|T).",
	u"Если включено, навык,\nкоторый вскоре повысится, будет подсвечен.",
	u"Если включено, необследованные сектора\nна стратегической карте будут чёрно-белыми.",
	u"Если включено, летящая пуля будет более заметной.",
	u"Если включено, на стратегическом экране будет подписан ранг бойца перед его именем.",
	u"Если включено, на портрете наёмника будет отображено надетое головное снаряжение.",
	u"Если включено, в правом нижнем углу\nна портрете наёмника будут отображены иконки\nнадетого головного снаряжения.",
	u"Если включено, курсор не будет меняться, показывая все возможные действия.\nЧтобы поменяться местами с человеком рядом, нажмите |X.",
	u"Если включено, бойцы не будут сообщать о повышении своих умений.",
	u"Если включено, бойцы не будут сообщать о статусе ремонта.",
	u"Если включено, бойцы не будут сообщать о лечения.",
	u"Если включено, ожидание, пока походят противник, гражданские и животные, будет значительно меньше.",

#ifdef ENABLE_ZOMBIES
	u"Если включено, будут появляться зомби. Развлекайся!",
#endif
	u"Если включено, при просмотре предметов сектора в инвентаре бойца\nбудет доступно меню по нажатию левой кнопки на пустой карман.",
	u"Если включено, высвечивается примерное положение последних врагов в секторе.",
	u"Если включено, показывает содержимое разгрузки, иначе - обычный интерфейс новой системы навески.",
	u"Если включено, инвертирует направление прокрутки колеса мыши.",
	u"Если выбрано несколько наемников, они будут пытаться сохранять взаимное расположение и дистанцию при движении. (|G)",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_HEADER",
	u"Выберите этот пункт, чтобы груз Бобби Рэя прибыл немедленно.",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_END",
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_HEADER",	// an example options screen options header (pure text)
	u"|H|A|M |4 |D|e|b|u|g: When ON, will report the distance each bullet deviates from the\ncenter of the target, taking all NCTH factors into account.",
	u"Если включить, \nповреждённые игровые настройки будут восстановлены.",	// failsafe show/hide option to reset all options
	u"Отметьте строку для подтверждения сброса игровых настроек.",	// a do once and reset self option (button like effect)
	u"Если включено, \nотладочные настройки будут доступны как в игре, \nтак и в редакторе карт.",	// Allows debug options in release or mapeditor builds
	u"Если включено, отладочные настройки \nбудут показаны в общем списке.",	//Toggle to display debugging render options
	u"Attempts to display slash-rects around mouse regions",	// an example of a DEBUG build option
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_END",	// an example options screen options divider (pure text)

	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"Последняя строка в списке настроек.",
};


STR16	gzGIOScreenText[] =
{
	u"УСТАНОВКИ НАЧАЛА ИГРЫ",
#ifdef JA2UB
	u"Случайная история Мануэля",
	u"да",
	u"нет",
#else
	u"Элементы фантастики",
	u"нет",
	u"есть",
#endif	
	u"Платиновая серия",
	u"Ассортимент оружия в игре",
	u"всё доступное",
	u"чуть поменьше",
	u"Уровень сложности",
	u"лёгкий",	//новичок
	u"средний",	//опытный
	u"трудный",	//эксперт
	u"БЕЗУМНЫЙ",	//помешанный
	u"Начать игру",
	u"Главное меню",
	u"Возможность сохранения",
	u"в любое время",
	u"лишь в мирное",
	u"Отключено в демо-версии", 
	u"Ассортимент Бобби Рэя",
	u"хороший",
	u"большой",
	u"огромный",
	u"всё и сразу",
	u"Инвентарь / Навеска",
	u"NOT USED",
	u"NOT USED",
	u"Загрузить",
	u"УСТАНОВКИ ИГРЫ (актуальны только настройки игры сервера)",
	// Added by SANDRO
	u"Умения персонажа",
	u"старые",
	u"новые",
	u"Создаваемых персонажей",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"Враг оставляет всё снаряжение",
	u"нет",
	u"да",
#ifdef JA2UB
	u"Текс и Джон",
	u"Случайно",
	u"Оба сразу",
#else
	u"Число террористов",
	u"случайное",
	u"все сразу",
#endif
	u"Спрятанное оружие секторов",	//Secret Weapon Caches
	u"выборочно",
	u"всё возможное",
	u"Скорость обновления вооружения",	//Progress Speed of Item Choices
	u"очень медленно",
	u"медленно",
	u"умеренно",
	u"быстро",
	u"очень быстро",

	u"старый / старая",
	u"новый / старая",
	u"новый / новая",

	// Squad Size
	u"Бойцов в отряде",
	u"6",
	u"8",
	u"10",
	//L"Faster Bobby Ray Shipments",
	u"Манипуляции с инвентарём за ОД",

	u"Новая система прицеливания",	//New Chance to Hit System
	u"Новая система перехвата хода",
	u"Биография наемников",
	u"Игра с едой",
	u"Количество товара у Бобби Рэя",

	// anv: extra iron man modes
	u"Soft Iron Man",	// TODO.Translate
	u"Extreme Iron Man",	// TODO.Translate
};

STR16	gzMPJScreenText[] =
{
	u"СЕТЕВАЯ ИГРА",	//MULTIPLAYER
	u"Присоединиться",	//Join
	u"Создать игру",	//Host
	u"Отмена",	//Cancel
	u"Обновить",	//Refresh
	u"Имя игрока",	//Player Name
	u"IP сервера",	//Server IP
	u"Порт",	//Port
	u"Имя сервера",	//Server Name
	u"# Plrs",
	u"Версия",	//Version
	u"Тип игры",	//Game Type
	u"Ping",
	u"Впишите имя игрока.",
	u"Впишите корректный IP адрес. (пример 84.114.195.239).",
	u"Впишите корректный порт сервера (используйте диапазон от 1 до 65535).",
};

STR16 gzMPJHelpText[] =
{
	u"Новых игроков можно найти здесь: http://webchat.quakenet.org/?channels=ja2-multiplayer",
	u"Можно нажать 'у', чтобы открыть окно чата внутриигровой, после того как вы были подключены к серверу.",	// TODO.Translate

	u"СОЗДАТЬ ИГРУ",
	u"Введите '127.0.0.1' в поле IP и выберите номер порта начиная с 60000.",	//Enter '127.0.0.1' for the IP and the Port number should be greater than 60000.
	u"Убедитесь что выбранный порт (UDP, TCP) не блокируется роутером. Подробнее читайте здесь: http://portforward.com",
	u"Так же сообщите по IRC или ICQ другим игрокам ваш внешний IP адрес и порт (http://www.whatismyip.com).",
	u"Жмите на кнопку 'Создать игру' для запуска сервера сетевой игры.",
	
	u"ПРИСОЕДИНИТЬСЯ К ИГРЕ",
	u"Создавший игру должен был вам сообщить (по IRC, ICQ и т.д.) свой внешний IP адрес и порт.",
	u"Впишите эти данные в поле IP адреса и номер порта.",
	u"Жмите 'Присоединиться' чтобы подключиться к уже созданной сетевой игре.",
};

STR16	gzMPHScreenText[] =
{
	u"СТАРТОВЫЕ УСТАНОВКИ СЕРВЕРА",			//HOST GAME
	u"Начать игру",					//Start
	u"Главное меню",				//Cancel
	u"Имя сервера",					//Server Name
	u"Тип игры",					//Game Type
	u"Deathmatch",
	u"Team-Deathmatch",
	u"Co-Operative",
	u"Количество игроков",				//Max Players
	u"Солдат в отряде",				//Maximum Mercs
	u"Merc Selection",
	u"Найм бойцов",
	u"Нанят игроком",				//Hired by Player
	u"Деньги при старте",			//Starting Cash
	u"Можно нанимать тех же бойцов",	//Allow Hiring Same Merc
	u"Сообщения о нанятых бойцах",			//Report Hired Mercs
	u"Бобби Рэй",				//Bobby Rays
	u"Место высадки",	//Sector Starting Edge
	u"Впишите имя сервера",				//You must enter a server name
	u"",
	u"",
	u"Время суток",	//Starting Time
	u"",
	u"",
	u"Убойность оружия",	//Weapon Damage
	u"",
	u"Время хода",	//Timed Turns
	u"",
	u"Гражданские в CO-OP",		//Enable Civilians in CO-OP
	u"",
	u"Максимум врагов в CO-OP",	//Maximum Enemies in CO-OP
	u"Синхронизация игровых файлов",	//Synchronize Game Directory
	u"MP Sync. Directory",
	u"Укажите директорию для синхронизации передаваемых файлов.",
	u"(Для разделения директорий используйте '/' вместо '\\'.)",
	u"Указанная директория для синхронизации не существует.",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	// Max. Enemies / Report Hired Merc / Enable Civs in CO-OP
	u"да",
	u"нет",
	// Starting Time
	u"утро",
	u"день",
	u"ночь",
	// Starting Cash
	u"мало",
	u"средне",
	u"много",
	u"неограничено",
	// Time Turns
	u"не ограничено",	//Never
	u"медленно",	//Slow
	u"умеренно",	//Medium
	u"быстро",	//Fast
	// Weapon Damage
	u"очень малая",	//Very low
	u"небольшая",	//Low
	u"хорошая",	//Normal
	// Merc Hire
	u"случайно",
	u"самостоятельно",	//Normal
	// Sector Edge
	u"случайно",
	u"выборочно",
	// Bobby Ray / Hire same merc
	u"нет",
	u"есть",
};

STR16 pDeliveryLocationStrings[] =
{
	u"Остин",		//Austin, Texas, USA
	u"Багдад",		//Baghdad, Iraq (Suddam Hussein's home)
	u"Драссен",		//The main place in JA2 that you can receive items.  The other towns are dummy names...
	u"Гонконг",		//Hong Kong, Hong Kong
	u"Бейрут",		//Beirut, Lebanon	(Middle East)
	u"Лондон",		//London, England
	u"Лос-Анджелес",//Los Angeles, California, USA (SW corner of USA)
	u"Медуна",		//Meduna -- the other airport in JA2 that you can receive items.
	u"Метавира",	//The island of Metavira was the fictional location used by JA1
	u"Майами",		//Miami, Florida, USA (SE corner of USA)
	u"Москва",		//Moscow, USSR
	u"Нью-Йорк",	//New York, New York, USA
	u"Оттава",		//Ottawa, Ontario, Canada -- where JA2 was made!
	u"Париж",		//Paris, France
	u"Триполи",		//Tripoli, Libya (eastern Mediterranean)
	u"Токио",		//Tokyo, Japan
	u"Ванкувер",	//Vancouver, British Columbia, Canada (west coast near US border)
};

STR16 pSkillAtZeroWarning[] =
{ //This string is used in the IMP character generation.  It is possible to select 0 ability
	//in a skill meaning you can't use it.  This text is confirmation to the player.
	u"Вы уверены? Значение ноль означает отсутствие этого навыка вообще.",
};

STR16 pIMPBeginScreenStrings[] =
{
	u"( до 8 символов )",
};

STR16 pIMPFinishButtonText[ 1 ]=
{
	u"Анализ",
};

STR16 pIMPFinishStrings[ ]=
{
	u"Спасибо, %s", //%s is the name of the merc
};

// the strings for imp voices screen
STR16 pIMPVoicesStrings[] =
{
	u"Голос", 
};

STR16 pDepartedMercPortraitStrings[ ]=
{
	u"Погиб в бою",
	u"Уволен",
	u"Другое",
};

// title for program
STR16 pPersTitleText[] =
{
	u"Досье",
};

// paused game strings
STR16 pPausedGameText[] =
{
	u"Пауза в игре",
	u"Продолжить (|P|a|u|s|e)",
	u"Пауза (|P|a|u|s|e)",
};


STR16 pMessageStrings[] =
{
	u"Выйти из игры?",
	u"Да",
	u"ДА",
	u"НЕТ",
	u"ОТМЕНА",
	u"НАНЯТЬ",
	u"СОЛГАТЬ",
	u"Нет описания.", //Save slots that don't have a description.
	u"Игра сохранена.",
	u"Игра сохранена.",
	u"QuickSave", //The name of the quicksave file (filename, text reference)
	u"SaveGame",	//The name of the normal savegame file, such as SaveGame01, SaveGame02, etc.
	u"sav",				//The 3 character dos extension (represents sav)
	u"..\\SavedGames", //The name of the directory where games are saved.
	u"День",
	u"Наёмн",
	u"Свободное место", //An empty save game slot
	u"Демо",				//Demo of JA2
	u"Ловля Багов",				//State of development of a project (JA2) that is a debug build
	u"Релиз",			//Release build for JA2
	u"пвм",				//Abbreviation for Rounds per minute -- the potential # of bullets fired in a minute.
	u"мин",					//Abbreviation for minute.
	u"м",					//One character abbreviation for meter (metric distance measurement unit).
	u"пуль",				//Abbreviation for rounds (# of bullets)
	u"кг",					//Abbreviation for kilogram (metric weight measurement unit)
	u"фунт",				//Abbreviation for pounds (Imperial weight measurement unit)
	u"В начало",				//Home as in homepage on the internet.
	u"USD",					//Abbreviation to US dollars
	u"н/д",					//Lowercase acronym for not applicable.
	u"Посмотрим, что происходит тем временем в другом месте",		//Meanwhile
	u"%s: прибыл в сектор %s%s",//30	Name/Squad has arrived in sector A9.  Order must not change without notifying
//SirTech
	u"Версия",
	u"Пустая ячейка быстрого сохр.",
	u"Эта ячейка зарезервирована для Быстрого Сохранения, которое можно провести с тактической карты или с глобальной карты, нажав клавиши ALT+S.",
	u"Открытая",
	u"Закрытая",
	u"У вас заканчивается свободное дисковое пространство. На диске есть всего %sMб свободного места, а для Jagged Alliance 2 требуется %s Mб.",
	u"Из A.I.M. нанят боец %s.", 
	u"%s ловит %s.",		//'Merc name' has caught 'item' -- let SirTech know if name comes after item.
	u"%s принимает препарат.", //'Merc name' has taken the drug
	u"%s: отсутствуют навыки в медицине.",//40	'Merc name' has no medical skill.

	//CDRom errors (such as ejecting CD while attempting to read the CD)
	u"Нарушена целостность программы.",
	u"ОШИБКА: CD-ROM открыт.",

	//When firing heavier weapons in close quarters, you may not have enough room to do so.
	u"Нет места, чтобы вести отсюда огонь.",
	
	//Can't change stance due to objects in the way...
	u"Сейчас нельзя изменить положение тела.",

	//Simple text indications that appear in the game, when the merc can do one of these things.
	u"Выкинуть",
	u"Бросить",
	u"Передать",

	u"%s передан %s.", //"Item" passed to "merc".  Please try to keep the item %s before the merc %s, otherwise,
											 //must notify SirTech.
	u"Не хватает места, чтобы передать %s %s.", //pass "item" to "merc".  Same instructions as above.

	//A list of attachments appear after the items.  Ex:  Kevlar vest ( Ceramic Plate 'Attached )'
	u" присоединён]",			// 50

	//Cheat modes
	u"Ну и зачем тебе это надо?",
	u"Активирован режим кодов.",

	//Toggling various stealth modes
	u"Отряд идёт тихим шагом.",
	u"Отряд идёт обычным шагом.",
	u"%s идёт тихим шагом.",
	u"%s идёт обычным шагом.",

	//Wireframes are shown through buildings to reveal doors and windows that can't otherwise be seen in 
	//an isometric engine.  You can toggle this mode freely in the game.
	u"Каркас зданий ВКЛ.",
	u"Каркас зданий ВЫКЛ.",

	//These are used in the cheat modes for changing levels in the game.  Going from a basement level to
	//an upper level, etc.  
	u"Нельзя подняться с этого уровня...",
	u"Нет нижних этажей...",
	u"Входим в подвал. Уровень %d...",
	u"Покидаем подвал...",

	u".",		// used in the shop keeper inteface to mark the ownership of the item eg Red's gun
	u"Режим следования ВЫКЛ.",
	u"Режим следования ВКЛ.",
	u"3D курсор ВЫКЛ.",
	u"3D курсор ВКЛ.",
	u"Выбран %d-й отряд.",
	u"Не хватает денег, чтобы заплатить %s ежедневный гонорар %s",	//first %s is the mercs name, the seconds is a string containing the salary
	u"Нет",	//Skip
	u"%s не может уйти в одиночку.",
	u"Файл сохранения был записан под названием SaveGame249.sav. Если необходимо, переименуйте его в SaveGame01 - SaveGame10 и тогда он станет доступен в списке сохранений.", 
	u"%s: выпил(а) немного %s.",
	u"Посылка прибыла в Драссен.",
	u"%s прибудет в точку назначения (сектор %s) в %dй день, примерно в %s.",		//first %s is mercs name, next is the sector location and name where they will be arriving in, lastely is the day an the time of arrival
	u"В журнал добавлена запись!",
	u"Очереди из гранат используют курсор стрельбы очередями (стрельба по площадям возможна)",
	u"Очереди из гранат используют курсор метания (стрельба по площадям невозможна)",
	u"Включены подписи к солдатам", // Changed from Drop All On (Enabled Soldier Tooltips)
	u"Отключены подписи к солдатам", 	// 80	// Changed from Drop All Off (Disabled Soldier Tooltips)
	u"Гранатометы стреляют под обычным углом",
	u"Гранатометы стреляют навесом",
	// forced turn mode strings
    u"Только пошаговый режим",
	u"Режим реального времени",	//Normal turn mode
	u"Выход из пошагового режима",	//Exit combat mode
	u"Включен только пошаговый режим. Вступаем в бой!",	//Forced Turn Mode Active, Entering Combat
	u"Игра сохранена в поле авто-сохранения.",
	u"..\\SavedGames\\MP_SavedGames", //The name of the directory where games are saved.
	u"Клиент",	//Client
	u"Нельзя одновременно установить \"Старый\" инвентарь и \"Новую Систему Навески\".",	//You cannot use the Old Inventory and the New Attachment System at the same time.

	u"Auto Save #", //91		// Text des Auto Saves im Load Screen mit ID
	u"Этот слот зарезервирован для автоматической записи, которую можно включить/отключить (AUTO_SAVE_EVERY_N_HOURS) в файле ja2_options.ini.", //92	// The text, when the user clicks on the save screen on an auto save
	u"Пустой слот авто записи #", //93	// The text, when the auto save slot (1 - 5) is empty (not saved yet)
	u"AutoSaveGame",		// 94	// The filename of the auto save, such as AutoSaveGame01 - AutoSaveGame05
	u"End-Turn Save #",	// 95	// The text for the tactical end turn auto save
	u"Saving Auto Save #",	// 96	// The message box, when doing auto save
	u"Saving",	// 97	// The message box, when doing end turn auto save
	u"Empty End-Turn Save Slot #",	// 98	// The message box, when doing auto save
	u"Этот слот зарезервирвоан для автоматической записи в конце каждого хода, которую можно включить/отключить на экране опций.", //99	// The text, when the user clicks on the save screen on an auto save
	// Mouse tooltips
	u"QuickSave.sav",	// 100
	u"AutoSaveGame%02d.sav",	// 101
	u"Auto%02d.sav",	// 102
	u"SaveGame%02d.sav", //103
	// Lock / release mouse in windowed mode (window boundary)
	u"Захватить курсор мыши.",			// 104
	u"Освободить курсор мыши.",			// 105
	u"Движение в боевом порядке",
	u"Движение в обычном порядке",
	u"Подсветка наемника включена",
	u"Подсветка наемника отключена",
};


CHAR16 ItemPickupHelpPopup[][40] =
{
	u"Взять",
	u"Вверх",
	u"Выбрать все",
	u"Вниз",
	u"Отмена",
};

STR16 pDoctorWarningString[] =
{
	u"%s слишком далеко, чтобы подлечиться.",
	u"Ваши медики не могут оказать первую помощь всем раненым.",
};


STR16 pMilitiaButtonsHelpText[] =
{
	u"Убрать (|R|i|g|h|t |C|l|i|c|k)\nДобавить (|L|e|f|t |C|l|i|c|k)\nНовобранцы", // button help text informing player they can pick up or drop militia with this button
	u"Убрать (|R|i|g|h|t |C|l|i|c|k)\nДобавить (|L|e|f|t |C|l|i|c|k)\nРядовые",
	u"Убрать (|R|i|g|h|t |C|l|i|c|k)\nДобавить (|L|e|f|t |C|l|i|c|k)\nВетераны",
	u"Равномерно распределить ополчение по доступным секторам",
};

STR16 pMapScreenJustStartedHelpText[] =
{
	u"Отправляйтесь в A.I.M. и наймите бойцов (*Подсказка* - это в лэптопе).", // to inform the player to hired some mercs to get things going
#ifdef JA2UB
	u"Когда будете готовы отправиться в Тракону, включите сжатие времени в правом нижнем углу экрана.", // to inform the player to hit time compression to get the game underway
#else
	u"Когда будете готовы отправиться в Арулько, включите сжатие времени в правом нижнем углу экрана.", // to inform the player to hit time compression to get the game underway
#endif
};

STR16 pAntiHackerString[] = 
{
	u"Ошибка. Пропущен или испорчен файл(ы). Игра прекращает работу.",
};


STR16 gzLaptopHelpText[] =
{
	//Buttons:
	u"Просмотреть почту",
	u"Посетить интернет сайты",
	u"Просмотреть полученные данные",
	u"Просмотреть журнал последних событий",
	u"Показать информацию о команде",
	u"Просмотреть финансовые отчеты",
	u"Закрыть лэптоп",

	//Bottom task bar icons (if they exist):
	u"Получена новая почта",
	u"Получены новые данные",

	//Bookmarks:
	u"Международная Ассоциация Наемников A.I.M.",
	u"Бобби Рэй - заказ оружия через Интернет",
	u"Институт Изучения Личности Наемника I.M.P.",
	u"Центр рекрутов M.E.R.C.",
	u"Похоронная служба Макгилликатти",
	u"'Цветы по всему миру'",
	u"Страховые агенты по контрактам A.I.M.",
	//New Bookmarks
	u"",
	u"Энциклопедия",
	u"Брифинг-зал",
	u"Журнал кампании",
	u"Mercenaries Love or Dislike You",	// TODO.Translate
	u"World Health Organization",
	u"Kerberus - Excellence In Security",
};


STR16 gzHelpScreenText[] =
{
	u"Закрыть окно помощи",	
};

STR16 gzNonPersistantPBIText[] =
{
	u"Идет бой. Вы можете отступить только через тактический экран.",
	u"Войти в сектор, чтобы продолжить бой. (|E)",
	u"Провести бой автоматически (|A).",
	u"Во время атаки врага автоматическую битву включить нельзя.",
	u"После того, как вы попали в засаду, автоматическую битву включить нельзя.",
	u"Рядом рептионы - автоматическую битву включить нельзя.",
	u"Рядом враждебные гражданские - автоматическую битву включить нельзя.",
	u"Рядом кошки-убийцы - автоматическую битву включить нельзя.",
	u"ИДЕТ БОЙ",
	u"Сейчас вы не можете отступить.",
};

STR16 gzMiscString[] =
{
	u"Ваши ополченцы продолжают бой без помощи наемников...",
	u"Сейчас машине топливо не требуется.",
	u"Топливный бак полон на %d%%.",
	u"%s полностью под контролем Дейдраны.",
	u"Вы потеряли заправочную станцию.",
};

STR16	gzIntroScreen[] = 
{
	u"Не удается найти вступительный видеоролик",
};

// These strings are combined with a merc name, a volume string (from pNoiseVolStr),
// and a direction (either "above", "below", or a string from pDirectionStr) to 
// report a noise.
// e.g. "Sidney hears a loud sound of MOVEMENT coming from the SOUTH."
STR16 pNewNoiseStr[] =
{
	u"%s слышит %s звук %s.",
	u"%s слышит %s звук движения %s.",
	u"%s слышит %s скрип, идущий %s.",
	u"%s слышит %s звук всплеска %s.",
	u"%s слышит %s звук удара %s.",
	u"%s слышит %s звук стрельбы %s.", // anv: without this, all further noise notifications were off by 1!
	u"%s слышит %s звук взрыва %s.",
	u"%s слышит %s крик %s.",
	u"%s слышит %s звук удара %s.",
	u"%s слышит %s звук удара %s.",
	u"%s слышит %s звон %s.",
	u"%s слышит %s грохот %s.",
	u"",											 // anv: placeholder for silent alarm
	u"%s слышит чей-то %s голос %s.", // anv: report enemy taunt to player
};

STR16 pTauntUnknownVoice[] =
{
	u"Неизвестный голос",
};

STR16 wMapScreenSortButtonHelpText[] =
{
	u"Сортировка по имени (|F|1)",
	u"Сортировка по роду деятельности (|F|2)",
	u"Сортировка по состоянию сна (|F|3)",
	u"Сортировка по месту пребывания (|F|4)",
	u"Сортировка по месту назначения (|F|5)",
	u"Сортировка по времени контракта (|F|6)",
};



STR16		BrokenLinkText[] = 
{
	u"Ошибка 404",
	u"Сайт не найден.",
};


STR16 gzBobbyRShipmentText[] = 
{
	u"Последние поступления",
	u"Заказ №",
	u"Количество",
	u"Заказано",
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
	u"Ведущий программист игры", 				// Chris Camfield
	u"Дизайнер/Сценарист",					// Shaun Lyng
	u"Программист стратегической части и редактора",	//Kris \"The Cow Rape Man\" Marnes
	u"Продюсер/Дизайнер",					// Ian Currie
	u"Дизайнер/Дизайн карт",				// Linda Currie
	u"Художник",						// Eric \"WTF\" Cheng
	u"Тестирование, поддержка",				// Lynn Holowka
	u"Главный художник",					// Norman \"NRG\" Olsen
	u"Мастер по звуку",					// George Brooks
	u"Дизайнер экранов/художник",				// Andrew Stacey
	u"Ведущий художник/аниматор",				// Scot Loving
	u"Ведущий программист",					// Andrew \"Big Cheese Doddle\" Emmons
	u"Программист",						// Dave French
	u"Программист стратегии и баланса игры",		// Alex Meduna
	u"Художник-портретист",					// Joey \"Joeker\" Whelan",
};

STR16	gzCreditNameFunny[]=
{
	u"", 												// Chris Camfield
	u"(Всё ещё зубрит правила пунктуации)",				// Shaun Lyng
	u"(\"Готово! Осталось только баги исправить.\")",	//Kris \"The Cow Rape Man\" Marnes
	u"(Уже слишком стар для всего этого)",				// Ian Currie
	u"(Также работает над Wizardry 8)",					// Linda Currie
	u"(Заставили тестировать под дулом пистолета)",		// Eric \"WTF\" Cheng
	u"(Ушла от нас в CFSA - скатертью дорожка...)",		// Lynn Holowka
	u"",							// Norman \"NRG\" Olsen
	u"",							// George Brooks
	u"(Поклонник джаза и группы Dead Head)",			// Andrew Stacey
	u"(Его настоящее имя Роберт)",						// Scot Loving
	u"(Единственный ответственный человек)",			// Andrew \"Big Cheese Doddle\" Emmons
	u"(Может опять заняться мотогонками)",				// Dave French
	u"(Украден с работы над Wizardry 8)",				// Alex Meduna
	u"(Делал предметы и загрузочные экраны!)",			// Joey \"Joeker\" Whelan",
};

// HEADROCK: Adjusted strings for better feedback, and added new string for LBE repair.
STR16 sRepairsDoneString[] =
{
	u"%s: завершён ремонт личных вещей.",
	u"%s: завершён ремонт всего оружия и брони.",
	u"%s: завершён ремонт всей экипировки отряда.",
	u"%s: завершён ремонт всех крупных вещей отряда.",	//%s finished repairing everyone's large carried items
	u"%s: завершён ремонт всех малых вещей отряда.",	//%s finished repairing everyone's medium carried items
	u"%s: завершён ремонт всех мелких вещей отряда.",	//%s finished repairing everyone's small carried items
	u"%s: завершён ремонт разгрузочных систем отряда.",	//%s finished repairing everyone's LBE gear
};

STR16 zGioDifConfirmText[]=
{
	u"Вы выбрали ЛЁГКИЙ уровень сложности. Этот режим предназначен для первичного ознакомления с Jagged Alliance. Ваш выбор определит ход всей игры, так что будьте осторожны. Вы действительно хотите начать игру в этом режиме?", 
	u"Вы выбрали СРЕДНИЙ уровень сложности. Этот режим предназначен для тех, кто знаком с Jagged Alliance и подобными играми. Ваш выбор определит ход всей игры, так что будьте осторожны. Вы действительно хотите начать игру в этом режиме?", 
	u"Вы выбрали ТЯЖЁЛЫЙ уровень сложности. В этом режиме вам потребуется немалый опыт игры в Jagged Alliance. Ваш выбор определит ход всей игры, так что будьте осторожны. Вы действительно хотите начать игру в этом режиме?", 
	u"Вы выбрали БЕЗУМНЫЙ уровень сложности. Имейте в виду - в этом режиме возможности Дейдраны воистину за пределами разумного! Но если с головой вы не в ладах, то вам даже понравится. Рискнете?",
};

STR16 gzLateLocalizedString[] =
{
	u"%S файл для загрузки экрана не найден...",

	//1-5
	u"Робот не сможет покинуть этот сектор, пока кто-нибудь не возьмет пульт управления.",

	//This message comes up if you have pending bombs waiting to explode in tactical.
	u"Сейчас нельзя включить сжатие времени. Дождитесь взрыва!", 

	//'Name' refuses to move.
	u"%s отказывается подвинуться.",

	//%s a merc name
	u"%s: недостаточно очков действия для изменения положения.",

	//A message that pops up when a vehicle runs out of gas.
	u"%s: закончилось топливо. Машина осталась в %c%d.",

	//6-10

	// the following two strings are combined with the pNewNoise[] strings above to report noises
	// heard above or below the merc
	u"сверху",
	u"снизу",

	//The following strings are used in autoresolve for autobandaging related feedback.
	u"Никто из ваших наемников не имеет медицинских навыков.",
	u"Нечем бинтовать. Ни у кого из наемников нет аптечки.",
	u"Чтобы перевязать всех наемников, не хватило бинтов.",
	u"Никто из ваших наемников не нуждается в перевязке.",
	u"Автоматически перевязывать бойцов.",
	u"Все ваши наемники перевязаны.",

	//14
#ifdef JA2UB
	u"Tracona",
#else
	u"Арулько",
#endif

	u"(на крыше)",

	u"Здоровье: %d/%d",

	//In autoresolve if there were 5 mercs fighting 8 enemies the text would be "5 vs. 8"
	//"vs." is the abbreviation of versus.
	u"%d против %d",
	
	u"%s полон!",  //(ex "The ice cream truck is full")

	u"%s нуждается не в первой помощи или перевязке, а в серьезном лечении и/или отдыхе.", 

	//20
	//Happens when you get shot in the legs, and you fall down.
	u"Из-за ранения в ногу %s падает на землю!",
	//Name can't speak right now.
	u"%s сейчас не может говорить",

	//22-24 plural versions @@@2 elite to veteran
	u"%d новобранца из ополчения произведены в элитные солдаты.",
	u"%d новобранца из ополчения произведены в рядовые.",
	u"%d рядовых ополченца произведены в элитные солдаты.",

	//25
	u"Кнопка",

	//26
	//Name has gone psycho -- when the game forces the player into burstmode (certain unstable characters)
	u"У %s приступ безумия!",

	//27-28
	//Messages why a player can't time compress.
	u"Сейчас небезопасно включать сжатие времени - у вас есть наемники в секторе %s.",
	u"Сейчас небезопасно включать сжатие времени - у вас есть наемники в пещерах с тварями.",

	//29-31 singular versions @@@2 elite to veteran
	u"1 новобранец из ополчения стал элитным солдатом.",
	u"1 новобранец из ополчения стал рядовым ополченцем.",
	u"1 рядовой ополченец стал элитным солдатом.",

	//32-34
	u"%s ничего не говорит.",
	u"Выбраться на поверхность?",
	u"(%dй отряд)",

	//35
	//Ex: "Red has repaired Scope's MP5K".  Careful to maintain the proper order (Red before Scope, Scope before MP5K)
	u"%s отремонтировал(а) у %s %s",

	//36
	u"ГЕПАРД",

	//37-38 "Name trips and falls"
	u"%s спотыкается и падает.",
	u"Этот предмет отсюда взять невозможно.",

	//39
	u"Оставшиеся бойцы не могут сражаться. Сражение с тварями продолжит ополчение.",

	//40-43
	//%s is the name of merc.
	u"%s: закончились медикаменты!",
	u"%s: недостаточно навыков для лечения.",
	u"%s: закончился ремонтный набор!",
	u"%s: недостаточно навыков для ремонта.",

	//44-45
	u"Время ремонта",
	u"%s не видит этого человека.",

	//46-48
	u"%s: отвалилась ствольная насадка!",
	// HEADROCK HAM 3.5: Changed to reflect facility effect.
	u"В этом секторе ополченцев могут тренировать не более %d человек.",	//No more than %d militia trainers are permitted in this sector.
	u"Вы уверены?",

	//49-50
	u"Сжатие времени.",
	u"Бак машины полон.",

	//51-52 Fast help text in mapscreen.
	u"Возобновить сжатие времени (|П|р|о|б|е|л)",
	u"Прекратить сжатие времени (|E|s|c)",

	//53-54 "Magic has unjammed the Glock 18" or "Magic has unjammed Raven's H&K G11" 
	u"%s починил(а) %s",
	u"%s починил(а) %s (%s)",

	//55 
	u"Нельзя включить сжатие времени при просмотре предметов в секторе.",

	u"CD Агония Власти не найден. Программа выходит в ОС.",

	u"Предметы успешно совмещены.",
	
	//58
	//Displayed with the version information when cheats are enabled.
	u"Прогресс игры текущий/максимально достигнутый: %d%%/%d%%",

	u"Сопроводить Джона и Мэри?",
	
	//60
	u"Кнопка нажата.",

	u"%s чувствует, что в бронежилете что-то треснуло!",
	u"%s выпустил на %d больше пуль!",
	u"%s выпустил на одну пулю больше!",

	u"Сперва закрой описание предмета!",

	u"Невозможно ускорить время - враждебные гражданские или кошки-убийцы в секторе.", // 65
};

// HEADROCK HAM 3.5: Added sector name
STR16 gzCWStrings[] = 
{
	u"Вызвать подкрепление из соседних секторов для %s?",
};

// WANNE: Tooltips
STR16 gzTooltipStrings[] =
{
	// Debug info
	u"%s|Место: %d\n",
	u"%s|Яркость: %d / %d\n",
	u"%s|Дистанция до |Цели: %d\n",
	u"%s|I|D: %d\n",
	u"%s|Приказы: %d\n",
	u"%s|Настрой: %d\n",
	u"%s|Текущие |A|Ps: %d\n",
	u"%s|Текущее |Здоровье: %d\n",
	u"%s|Текущая |Энергия: %d\n",
	u"%s|Текущая |Мораль: %d\n",
	u"%s|Текущий |Шок: %d\n",
	u"%s|Текущий |Уровень |Подавления: %d\n",
	// Full info
	u"%s|Каска: %s\n",
	u"%s|Жилет: %s\n",
	u"%s|Брюки: %s\n",
	// Limited, Basic
	u"|Броня: ",
	u"Каска",
	u"Жилет",
	u"Брюки",
	u"Одет",
	u"нет брони",
	u"%s|П|Н|В: %s\n",
	u"нет ПНВ",
	u"%s|Противогаз: %s\n",
	u"нет противогаза",
	u"%s|Голова,|Слот |1: %s\n",
	u"%s|Голова,|Слот |2: %s\n",
	u"\n(в рюкзаке) ",
	u"%s|Оружие: %s ",
	u"без оружия",
	u"Пистолет",
	u"Пистолет-пулемет",
	u"Винтовка",
	u"Ручной пулемет",
	u"Дробовик",
	u"Нож",
	u"Тяжелое оружие",
	u"без каски",
	u"без бронежилета",
	u"без поножей",
	u"|Броня: %s\n", 
	 // Added - SANDRO
	u"%s|Навык 1: %s\n",	//%s|Skill 1: %s\n
	u"%s|Навык 2: %s\n", 
	u"%s|Навык 3: %s\n",
    // Additional suppression effects
    u"%s|A|P потеряно от  |Подавления: %d\n",
    u"%s|Сопротивление |Подавлению: %d\n",
    u"%s|Эффективный |Уровень |Шока: %d\n",
    u"%s|A|I |Мораль: %d\n",
};

STR16 New113Message[] =
{
	u"Началась буря.",
	u"Буря закончилась.",
	u"Начался дождь.",
	u"Дождь закончился.",
	u"Опасайтесь снайперов...",
	u"Огонь на подавление!",	//suppression fire!
	u"*",			//BRST - стабильна по количеству выпущенных пуль
	u"***",			//AUTO - регулируемая очередь
	u"ГР",
	u"ГР *",
	u"ГР ***",
	u"ПС",
	u"ПС *",
	u"ПС ***",
	u"Штык",
	u"Снайпер!",
	u"Невозможно разделить деньги из-за предмета на курсоре.",
	u"Точка высадки прибывающих наёмников перенесена в %s, так как запланированное место высадки %s захвачено противником.",
	u"Выброшена вещь.",
	u"Выброшены все вещи выбранной группы.",
	u"Вещь продана голодающему населению Арулько.",
	u"Проданы все вещи выбранной группы.",
	u"Проверьте, что вашим бойцам мешает лучше видеть.",	//You should check your goggles
	// Real Time Mode messages
	u"Уже в бою.",	//In combat already
	u"В пределах видимости нет врагов.",	//No enemies in sight
	u"Красться в режиме реального времени ОТКЛ.",	//Real-time sneaking OFF
	u"Красться в режиме реального времени ВКЛ.",	//Real-time sneaking ON
	//L"Enemy spotted! (Ctrl + x to enter turn based)",
	u"Обнаружен враг!", // this should be enough - SANDRO
	//////////////////////////////////////////////////////////////////////////////////////
	// These added by SANDRO
	u"%s отлично справился с кражей!",	//%s was successful at stealing!
	u"%s: недостаточно очков действия, чтобы украсть все выбранные вещи.",	//%s did not have enough action points to steal all selected items.
	u"Хотите провести хирургическую операцию %s перед перевязкой? (Вы сможете восстановить около %i здоровья).",	//Do you want to perform surgery on %s before bandaging? (You can heal about %i Health.)
	u"Хотите провести хирургическую операцию %s? (Вы сможете восстановить около %i здоровья).",	//Do you want to perform surgery on %s? (You can heal about %i Health.)
	u"Хотите сначала провести необходимую хирургическую операцию? (пациент(ы) - %i).",	//Do you wish to perform necessary surgeries first? (%i patient(s))
	u"Хотите провести операцию сначала этому пациенту?",	//Do you wish to perform the surgery on this patient first?
	u"Оказывать первую помощь с хирургическим вмешательством или без него?",	//Apply first aid automatically with necessary surgeries or without them?
	u"%s успешно прооперирован(а).",	//Surgery on %s finished.
	u"%s пропустил(а) удар в грудную клетку и теряет единицу максимального значения здоровья!",	//%s is hit in the chest and loses a point of maximum health!
	u"%s пропустил(а) удар в грудную клетку и теряет %d максимального значения здоровья!",	//%s is hit in the chest and loses %d points of maximum health!
	u"%s ослеплен взрывом!",
	u"%s восстановил(а) одну единицу потерянного %s.",	//%s has regained one point of lost %s
	u"%s восстановил(а) %d единиц потерянного %s.",	//%s has regained %d points of lost %s
	u"Ваши навыки разведчика сорвали засаду противника.",
	u"Благодаря вашим навыкам разведчика вы успешно избежали встречи с кошками-убицами!",	
	u"%s получает удар в пах и падает на землю от адской боли!",
/////
	u"Внимание: враг обнаружил труп!!!",
	u"%s [%d патр.]\n%s %1.1f %s",
	u"Недостаточно AP! Нужно %d, у вас есть %d.",
	u"Совет: %s",
	u"Сила игрока: %d - Сила противника: %6.0f",

	u"Нельзя использовать навык!",
	u"Нельзя строить, пока противник в секторе!",
	u"Невозможно наблюдать за этим местом!",
	u"Некорректные координаты для стрельбы артиллерии!",
	u"Помехи на радиочастотах. Связь невозможна!",
	u"Не удалось использовать радиостанцию!",
	u"Недостаточно минометных снарядов в секторе для постановки огня!",
	u"Не обнаружены сигнальные мины в Items.xml!",
	u"Нет минометов, невозможно организовать артналет!",
	u"Режим радиопомех уже включен, нет необходимости делать это снова!",
	u"Режим прослушивания звуков уже включен, нет необходимости делать это снова!",
	u"Режим обнаружения уже включен, нет необходимости делать это снова!",
	u"Режим обнаружения источника помех уже включен, нет необходимости делать это снова!",
	u"%s не может применить %s к %s.",
	u"%s вызывает подкрепления из %s.",
	u"%s радиостанция обесточен.",
	u"работающая радиостанция",
	u"бинокль",
	u"терпение",
};

STR16 New113HAMMessage[] = 
{
	// 0 - 5
	u"%s в страхе пытается укрыться!",	//%s cowers in fear!	%s съёжился от испуга!
	u"%s прижат(а) к земле вражеским огнём!",	//%s is pinned down!
	u"%s дал более длинную очередь!",	//%s fires more rounds than intended!
	u"Вы не можете тренировать ополчение в этом секторе.",	//You cannot train militia in this sector.
	u"Ополченец подобрал %s.",	//Militia picks up %s.
	u"Невозможно тренировать ополчение, пока в секторе враги!",	//Cannot train militia with enemies present!
	// 6 - 10
	u"%s имеет низкий навык Лидерства, чтобы тренировать ополченцев.",	//%s lacks sufficient Leadership score to train militia.
	u"В этом секторе может быть не больше %d тренеров мобильных групп.",	//No more than %d Mobile Militia trainers are permitted in this sector.
	u"Нет свободных мест в %s или вокруг него для новой мобильной группы!",	//No room in %s or around it for new Mobile Militia!
	u"Нужно иметь по %d ополченцев в каждом освобождённом секторе города %s, прежде чем можно будет тренировать мобильные группы.",	//You need to have %d Town Militia in each of %s's liberated sectors before you can train Mobile Militia here.
	u"Невозможно назначить занятие, пока враг в секторе!",	//Can't staff a facility while enemies are present!
	// 11 - 15
	u"%s имеет недостаточно Мудрости для этого занятия.",	//%s lacks sufficient Wisdom to staff this facility.
	u"Учереждение %s полностью укомплектованно персоналом.",	//The %s is already fully-staffed.
	u"Один час этого назначения обойдётся вам в $%d. Согласны оплачивать?",	//It will cost $%d per hour to staff this facility. Do you wish to continue?
    u"У вас недостаточно денег, чтобы оплатить за сегодня. $%d выплачено, ещё нужно $%d. Местным это не понравилось.", //You have insufficient funds to pay for all Facility work today. $%d have been paid, but you still owe $%d. The locals are not pleased.",
    u"У вас недостаточно денег, чтобы выплатить заработную плату всем рабочим. Теперь долг составил $%d. Местным это не понравилось.",
	// 16 - 20
	u"Непогашенный долг составляет $%d, и нет денег, чтобы его погасить!",	//You have an outstanding debt of $%d for Facility Operation, and no money to pay it off!
	u"Непогашенный долг составляет $%d. Вы не можете выбрать это назначение, пока не погасите задолженность.",	//You have an outstanding debt of $%d for Facility Operation. You can't assign this merc to facility duty until you have enough money to pay off the entire debt.
	u"Непогашенный долг составляет $%d. Выплатить деньги по задолженности?",	//You have an outstanding debt of $%d for Facility Operation. Would you like to pay it all back?
	u"Н/Д в этом секторе",	//N/A in this sector
	u"Дневной расход",
	// 21 - 25
	u"Недостаточно денег для выплат нанятому ополчению. %d ополченцев было распущено и отправлено домой.",
	u"Для того, чтобы изучить характеристики предмета во время боя, вам нужно сначала взять его.",
	u"Для того, чтобы во время боя присоединить один предмет к другому, вам нужно сначала взять их.",
	u"Для объединения предметов во время боя вам нужно сначала взять их.",
};

// HEADROCK HAM 5: Text dealing exclusively with Item Transformations.
STR16 gzTransformationMessage[] = 
{
	u"Нет доступных преобразований",	
	u"%s был разделен на несколько частей.",
	u"%s был разделен на несколько частей. Предметы находятся в инвентаре %s.",
	u"Из-за нехватки места в инвентаре %s после преобразования некоторые предметы были брошены на землю.",
	u"%s был разделен на несколько частей. Из-за нехватки места в инвентаре %s пришлось бросить некоторые предметы на землю.",
	u"Преобразовать все %d предметов вместе? (Для того, чтобы преобразовать только один предмет, предварительно отделите его)",
	// 6 - 10
	u"Разделить ящик и поместить в инвентарь",
	u"Разделить на магазины емкостью %d",
	u"%s был разделен на %d магазинов по %d патронов в каждом.",
	u"%s был разделен и помещен в инвентарь %s.",
	u"Недостаточно места в инвентаре %s для магазинов данного калибра!",
};

// WANNE: This hardcoded text should not be used anymore in the game, because we now have those texts externalized in the "TableData\Email\EmailMercLevelUp.xml" file!
// WANNE: This are the email texts, when one of the 4 new 1.13 MERC mercs have levelled up, that Speck sends
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16	New113MERCMercMailTexts[] =
{
	// Gaston: Text from Line 39 in Email.edt
	u"Пожалуйста, примите к сведению, что с настоящего момента гонорар Гастона увеличивается вследствие повышения его профессионального уровня. ± ± Спек Т. Кляйн ± ",
	// Stogie: Text from Line 43 in Email.edt
	u"Пожалуйста, примите к сведению, что повышение боевых навыков лейтенанта Хорга 'Сигары' влечет за собой повышение его гонорара. ± ± Спек Т. Кляйн ± ", 
	// Tex: Text from Line 45 in Email.edt
	u"Прошу принять к сведению, что заслуги Текса позволяют ему требовать более достойной оплаты. Поэтому его гонорар был увеличен, чтобы соответствовать его умениям. ± ± Спек Т. Кляйн ± ",
	// Biggens: Text from Line 49 in Email.edt
	u"Ставим в известность, что отличная работа полковника Фредерика Биггенса заслуживает поощрения в виде повышения гонорара. Постановление считать действительным с текущего момента. ± ± Спек Т. Кляйн ± ",
};

// WANNE: This hardcoded text should not be used anymore in the game, because we now have those texts externalized in the "TableData\Email\EmailMercAvailable.xml" file!
// WANNE: This is email text (each 2 line), when we left a message on AIM and now the merc is back
STR16	New113AIMMercMailTexts[] =
{
	// Monk
	u"FW с сервера A.I.M.: Письмо от Виктора Колесникова",
	u"Привет. Это Монк. Получил твое сообщение. Я вернулся, так что можешь со мной связаться. ± ± Жду звонка. ±",

	// Brain
	u"FW с сервера A.I.M.: Письмо от Янно Аллика",
	u"Я готов обсудить задания. Для всего есть свое время и место. ± ± Янно Аллик ±",

	// Scream
	u"FW с сервера A.I.M.: Письмо от Леннарта Вильде",
	u"Леннарт Вильде вернулся!",

	// Henning
	u"FW с сервера A.I.M.: Письмо от Хеннинга фон Браница",
	u"Получил твое сообщение, спасибо. Если хочешь обсудить работу, свяжись со мной на сайте A.I.M. До встречи! ± ± Хеннинг фон Браниц ±",

	// Luc
	u"FW с сервера A.I.M.: Письмо от Люка Фабра",
	u"Послание получил, мерси! С удовольствием рассмотрю ваши предложения. Вы знаете, где меня найти. ± ± Жду с нетерпением ±",

	// Laura
	u"FW с сервера A.I.M.: Письмо от Лоры Колин",
	u"Привет! Спасибо, что оставили сообщение. Звучит интересно. ± ± Зайдите снова в A.I.M. Хотелось бы услышать больше. ± ± С уважением! ± ± Др. Лора Колин ± ± P.S. Надеюсь, Monk уже в вашей команде? ±",

	// Grace
	u"FW с сервера A.I.M.: Письмо от Грациеллы Джирелли",
	u"Вы хотели связаться со мной, но неудачно.± ± Семейное собрание. Думаю, вы понимаете. Я уже устала от семьи и буду рада. Если вы снова свяжетесь со мной через сайт A.I.M. ± ± Чао! ±",

	// Rudolf
	u"FW с сервера A.I.M.: Письмо от Рудольфа Штайгера",
	u"Ты знаешь, сколько звонков я получаю каждый день? Любой придурок считает, что может позвонить мне. ± ± Но я вернулся, если тебе есть чем меня заинтересовать. ±",

	// WANNE: Generic mail, for additional merc made by modders, index >= 178
	u"FW с сервера A.I.M.: Наёмник доступен",
	u"Я на месте. Жду звонка чтобы обсудить условия контракта. ±",
};

// WANNE: These are the missing skills from the impass.edt file
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16 MissingIMPSkillsDescriptions[] =
{
	// Sniper
	u"Снайпер: У вас глаза ястреба. В свободное время вы развлекаетесь, отстреливая крылышки у мух с расстояния 100 метров! ± ",	//Sniper: Eyes of a hawk, you can shoot the wings from a fly at a hundred yards!
	// Camouflage
	u"Маскировка: На вашем фоне даже кусты выглядят синтетическими! ± ",	//Camouflage: Beside you, even bushes look synthetic!
	// SANDRO - new strings for new traits added
	// MINTY - Altered the texts for more natural English, and added a little flavour too
	// Ranger
	u"Рейнджер: Эти любители из Техаса вам и в подметки не годятся! ± ",	//Ranger: Those amateurs from Texas have nothing on you!
	// Gunslinger
	u"Ковбой: С одним револьвером или с двумя - вы так же опасны, как Билли Кид! ± ",	//Gunslinger: With one handgun or two, you can be as lethal as Billy the Kid!
	// Squadleader
	u"Командир: Вы прирождённый лидер, солдаты просто боготворят вас! ± ",	//Squadleader: A natural leader, your squadmates look to you for inspiration!
	// Technician
	u"Механик: Ангус МакГайвер по сравнению с вами просто никто! Механика, электроника или взрывчатка - вы отремонтируете что угодно! ± ",	//Technician: MacGyver's got nothing on you! Mechanical, electronic or explosive, you can fix it!
	// Doctor
	u"Доктор: Будь то царапины или вскрытое брюхо, требуется ампутация или же наоборот, пришить чего-нибудь - вы с лёгкостью справитесь с любым недугом! ± ",	//Doctor: From grazes to gutshot, to amputations, you can heal them all!
	// Athletics
	u"Спортсмен: Ваша скорость и выносливость достойны олимпийца! ± ",	//Athletics: Your speed and vitality are worthy of an Olympian!
	// Bodybuilding
	u"Культурист: Шварц? Да он слабак! Вы с лёгкостью завалите его одной левой! ± ",	//Bodybuilding: Arnie? What a wimp! You could beat him with one arm behind your back!
	// Demolitions
	u"Подрывник: Сеять гранаты, как семена по полю; минировать поле, как картошку садить - густо и минимум 20 соток; а после созерцать полет конечностей... Вот то, ради чего вы живёте! ± ",	//Demolitions: Sowing grenades like seeds, planting bombs, watching the limbs flying.. This is what you live for!
	// Scouting
	u"Разведчик: Ничто не скроется от вашего зоркого взгляда! ± ",	//Scouting: Nothing can escape your notice!
	// Covert ops
	u"Шпион: Агент 007 по сравнению с вами - дилетант! ± ",
	// Radio Operator
	u"Радист: Использование вами средств связи позволяет расширить тактические и стратегические возможности команды. ± ",
};

STR16 NewInvMessage[] = 
{
	u"В данный момент поднять рюкзак нельзя.",
	u"Вы не можете одновременно носить 2 рюкзака.",
	u"Вы потеряли свой рюкзак...",
	u"Замок рюкзака работает лишь во время битвы.",
	u"Вы не можете передвигаться с открытым рюкзаком.",
	u"Вы уверены, что хотите продать весь хлам этого сектора голодающему населению Арулько?",
	u"Вы уверены, что хотите выбросить весь хлам, валяющийся в этом секторе?",
	u"Тяжеловато будет взбираться с полным рюкзаком на крышу. Может, снимем?",
	u"Все рюкзаки сброшены",
	u"Все рюкзаки подняты",
};

// WANNE - MP: Multiplayer messages
STR16 MPServerMessage[] =
{
	// 0
	u"Запускается сервер RakNet...",
	u"Сервер запущен, ожидание подключений...",
	u"Теперь вам надо подключиться к серверу, нажав '2'.",
	u"Сервер уже запущен.",
	u"Не удалось запустить сервер. Прекращаю работу.",
	// 5
	u"%d/%d клиентов готовы к режиму реального времени.",
	u"Сервер отключился и прекратил свою работу.",
	u"Сервер не запущен.",
	u"Подождите пожалуйста, игроки все еще загружаются...",
	u"Вы не можете изменять зону высадки после запуска сервера.",
	// 10
	u"Отправка файла '%S' - 100/100",	//Sent file '%S' - 100/100
	u"Завершена отправка файлов для '%S'.",	//Finished sending files to '%S'.
	u"Начата отправка файлов для '%S'.",	//Started sending files to '%S'.
	u"Используйте обзор воздушного пространства, чтобы выбрать карту для игры. Если вы ходите сменить карту, это нужно сделать до того, как вы нажмете кнопку 'Начать игру'.",
};

STR16 MPClientMessage[] =
{
	// 0
	u"Запускается клиент RakNet...",		
	u"Подключение к IP: %S ...",
	u"Получены настройки игры:",
	u"Вы уже подключены.",
	u"Вы уже подключаетесь...",
	// 5
	u"Клиент №%d - '%S' нанял %s.",
	u"Клиент №%d - '%S' нанял еще бойца.",
	u"Вы готовы к бою (всего готово = %d/%d).",
	u"Вы отменили готовность к бою (всего готово = %d/%d).",
	u"Отряды подтягиваются к месту битвы...",	//'Starting battle...'
	// 10
	u"Клиент №%d - '%S' готов к бою (всего готово = %d/%d).",
	u"Клиент №%d - '%S' отменил готовность к бою (всего готово = %d/%d).",
	u"Похоже, вы уже готовы к бою, однако, придется подождать остальных. (Если хотите изменить расположение своих бойцов, нажмите кнопку 'ДА').",
	u"Начнем же битву!",
	u"Для начала игры необходимо запустить клиент.",
	// 15
	u"Игра не может быть начата, вы не наняли ни одного бойца.",
	u"Ждем, когда сервер даст добро на доступ к лэптопу...",
	u"Перехвачен",			//Interrupted
	u"Продолжение после перехвата",	//Finish from interrupt
	u"Координаты курсора:",		//Mouse Grid Coordinates
	// 20
	u"X: %d, Y: %d",
	u"Номер квадрата: %d",		//Grid Number
	u"Доступно лишь для сервера.",
	u"Выберите, какую ступень игры принудительно запустить:  ('1' - открыть лэптоп/найм бойцов)  ('2' - запустить/загрузить уровень)  ('3' - разблокировать пользовательский интерфейс)  ('4' - завершить расстановку)",
	u"Sector=%s, Max Clients=%d, Max Mercs=%d, Game_Mode=%d, Same Merc=%d, Damage Multiplier=%f, Timed Turns=%d, Secs/Tic=%d, Dis BobbyRay=%d, Dis Aim/Merc Equip=%d, Dis Morale=%d, Testing=%d",
	// 25
	u"",
	u"Новый игрок: клиент №%d - '%S'.",
	u"Команда: %d.",//not used any more
	u"%s (клиент %d - '%S') был убит %s (клиент %d - '%S')",
	u"Клиент №%d - '%S' выкинут из игры.",
	// 30
	u"Принудительно дать ход клиенту. №1: %S, №2: %S, №3: %S, №4: %S",
	u"Начался ход клиента №%d",
	u"Запрос перехода в режим реального время...",
	u"Переход в режим реального времени.",
	u"Ошибка: что-то пошло не так, возвращаю обратно.",
	// 35
	u"Открыть доступ к лэптопу? (Уверены что все игроки подключились?)",
	u"Сервером был открыт доступ к лэптопу. Приступайте к найму бойцов!",
	u"Перехватчик.",
	u"Клиент не может изменять зону высадки, доступно лишь серверу.",
	u"Вы отказались от предложения сдаться, потому что это не актуально в сетевой игре.",
	// 40
	u"Все ваши бойцы были убиты!",
	u"Активизирован режим наблюдения.",
	u"Вы потерпели поражение!",
	u"Извините, залезать на крышу в сетевой игре запрещено.",
	u"Вы наняли %s.",
	// 45
	u"Вы не можете изменить карту после начала закупки.",
	u"Карта изменена на '%s'",
	u"Клиент '%s' отключился, убираем его из игры.",
	u"Вы были отключены от игры, возвращаемся в главное меню.",
	u"Подключиться не удалось. Повторная попытка через 5 секунд (осталось %i попыток)",
	//50
	u"Подключиться не удалось, сдаюсь...",
	u"Вы не можете начать игру во время подключения других игроков.",
	u"%s : %s",
	u"Отправить всем",
	u"Только союзникам",
	// 55
	u"Не могу присоединиться к игре. Игра уже началась.",
	u"%s (команда): %s",
	u"#%i - '%s'",
	u"%S - 100/100",
	u"%S - %i/100",
	// 60
	u"От сервера получены все необходимые файлы.",
	u"'%S' закачка с сервера завершена.",
	u"'%S' начата закачка с сервера.",
	u"Нельзя начать игру пока все игроки не завершать приём файлов от сервера.",
	u"Для игры на этом сервере необходимо скачать некоторые изменённые файлы, желаете продолжить?",
	// 65
	u"Нажмите 'Готов' для входа на тактическую карту.",
	u"Не удаётся подключиться. Версия вашего клиента (%S) отличается от версии сервера (%S).",
	u"Вы убили вражеского солдата.",
	u"Нельзя запустить игру потому что все команды одинаковые.",
	u"Игра на сервере создана с Новым Инвентарём (NIV), а выбранное вами разрешение экрана не поддерживается NIV.",
	// 70	
	u"Невозможно сохранить принятый файл '%S'",
	u"%s's бомба была разряжена %s",
	u"Вы проиграли. Стыд и срам!",	// All over red rover
	u"Режим наблюдателя выключен",
	u"Укажите номер клиента, который нужно кикнуть. №1: <Отменить>, №2: %S, №3: %S, №4: %S",
	// 75
	u"Команда %s уничтожена.",
	u"Ошибка при запуске клиента. Завершение операции.",
	u"Клиент отсоединился и закрыт.",
	u"Клиент не запущен.",
	u"ИНФОРМАЦИЯ: Если игра зависла (полоса прогресса противника не двигается), сообщите серверу, чтобы нажал ALT + E для передачи хода обратно вам!",
	// 80
	u"ход AI - осталось %d",
};

STR16 gszMPEdgesText[] =
{
	u"С",	//N
	u"В",	//E
	u"Ю",	//S
	u"З",	//W
	u"Ц",	// "C"enter
};

STR16 gszMPTeamNames[] =
{
	u"Фокстрот",	//Foxtrot
	u"Браво",	//Bravo
	u"Дельта",	//Delta
	u"Чарли",	//Charlie
	u"Н/Д",		// Acronym of Not Applicable
};

STR16 gszMPMapscreenText[] =
{
	u"Тип игры: ",		//Game Type: 
	u"Игроков: ",		//Players: 
	u"Всего бойцов: ",	//Mercs each: 
	u"Нельзя изменять сторону высадки отряда после открытия лэптопа.",
	u"Нельзя изменить имя команды после открытия лэптопа.",
	u"Случ. бойцы: ",	//Random Mercs: 
	u"Да",			//Y
	u"Сложность:",		//Difficulty:
	u"Версия сервера:",	//Server Version:
};

STR16 gzMPSScreenText[] =
{
	u"Доска счёта",		//Scoreboard
	u"Продолжить",		//Continue
	u"Отмена",		//Cancel
	u"Игрок",		//Player
	u"Убито",		//Kills
	u"Погибло",		//Deaths
	u"Королевская армия",	//Queen's Army
	u"Выстрелов",		//Hits
	u"Промахи",		//Misses
	u"Меткость",		//Accuracy
	u"Нанесённый урон",	//Damage Dealt
	u"Полученный урон",	//Damage Taken
	u"Дождитесь, пожалуйста, пока сервер нажмёт кнопку 'Продолжить'."
};

STR16 gzMPCScreenText[] =
{
	u"Отмена",						//Cancel
	u"Подключаюсь к серверу...",				//Connecting to Server
	u"Получаю настройки от сервера...",			//Getting Server Settings
	u"Скачиваю выбранные файлы...",				//Downloading custom files
	u"Нажмите 'ESC' для отмены или 'Y' чтобы войти в чат.",	//Press 'ESC' to cancel or 'Y' to chat
	u"Нажмите 'ESC' для отмены",				//Press 'ESC' to cancel
	u"Выполнено."						//Ready
};

STR16 gzMPChatToggleText[] =
{
	u"Отправть всем",
	u"Отправть только союзникам",
};

STR16 gzMPChatboxText[] =
{
	u"Чат сетевой игры Jagged Alliance 2 v1.13",
	u"Заметка: нажмите |В|В|О|Д для отправки сообщения, |К|Л|Ю|Ч для выхода из чата.",
};

// Following strings added - SANDRO
STR16 pSkillTraitBeginIMPStrings[] =
{
	// For old traits
	u"На следующей странице вам нужно выбрать профессиональные навыки в соответствии со специализацией вашего наёмника. Вы можете выбрать либо не более двух разных навыков, либо один и владеть им в совершенстве.",
	u"Можно выбрать всего один навык или вообще остаться без него. Тогда вам будут даны дополнительные баллы для улучшения некоторых параметров. Внимание: навыки электроники, стрельбы с двух рук и маскировки не могут быть экспертными.",
	// For new major/minor traits
	u"Следующий этап - выбор навыков, которые определят специализацию вашего наёмника. На первой странице можно выбрать до %d основных навыков, которые определят роль бойца в отряде. На второй - дополнительные навыки, подчеркивающие личные качества бойца.", 
	u"Всего можно взять не более %d навыков. Так, если вы не выбрали основной навык, то можно взять %d дополнительных. Если же вы выбрали оба основных навыка (или один улучшенный), то будет доступен лишь %d дополнительный...",  
};

STR16 sgAttributeSelectionText[] = 
{
	u"Откорректируйте свои физические параметры согласно вашим истинным способностям. И не стоит их завышать.",
	u"I.M.P.: Параметры и умения.",	//I.M.P. Attributes and skills review.
	u"Бонус:",	//Bonus Pts.
	u"Ваш уровень",	//Starting Level
	// New strings for new traits
	u"На следующей странице укажите свои физические параметры и умения. \"Физические параметры\" - это здоровье, ловкость, проворность, сила и мудрость. Они не могут быть ниже %d.", 
	u"Оставшиеся \"умения\", в отличие от физических параметров, могут быть установлены в ноль, что означает абсолютную некомпетентность в данных областях.", 
	u"Изначально все параметры установлены на минимум. Заметьте, что минимум для некоторых параметров определяется выбранными навыками, и вы не можете понизить их значение.",
};

STR16 pCharacterTraitBeginIMPStrings[] =
{
	u"I.M.P.: Анализ личных качеств",	//I.M.P. Character Analysis
	u"Следующий шаг - анализ ваших личных качеств. На первой странице вам на выбор будет предложен список черт характера. Уверены, что вам могут быть свойственны несколько из указанных черт, но выбрать нужно лишь одну. Выберите лишь самую ярко выраженную вашу черту характера.",
	u"На второй странице вам будет предложен список недостатков, которые, возможно, есть у вас. Если найдёте свой недостаток в списке, отметьте его. Будьте предельно честны при ответах, очень важно предоставить вашим потенциальным работодателям достоверную информацию о вас.",
};

STR16 gzIMPAttitudesText[]=
{
	u"Адекватный",	//Normal
	u"Общительный",	//Friendly
	u"Одиночка",	//Loner
	u"Оптимист",	//Optimist
	u"Пессимист",	//Pessimist
	u"Агрессивный",	//Aggressive
	u"Высокомерный",	//Arrogant
	u"Крутой",	//Big Shot
	u"Мудак",	//Asshole
	u"Трус",	//Coward
	u"I.M.P.: Жизненная позиция",	//I.M.P. Attitudes
};

STR16 gzIMPCharacterTraitText[]=
{
	u"Обычный",	//Neutral
	u"Общительный",	//Sociable
	u"Одиночка",	//Loner
	u"Оптимист",	//Optimist
	u"Самоуверенный",	//Assertive
	u"Мозговитый",	//Intellectual
	u"Простофиля",	//Primitive
	u"Агрессивный",	//Aggressive
	u"Флегматик",	//Phlegmatic
	u"Бесстрашный",	//Dauntless
	u"Миролюбивый",	//Pacifist
	u"Злобный",	//Malicious
	u"Хвастун",	//Show-off
	u"I.M.P.: Личностные качества",	//I.M.P. Character Traits
};

STR16 gzIMPColorChoosingText[] = 
{
	u"I.M.P.: Расцветка и телосложение",
	u"I.M.P.: Расцветка",
	u"Выберите соответствующие цвета вашей кожи, волос и одежды, а также укажите ваше телосложение.",
	u"Выберите соответствующие цвета вашей кожи, волос и одежды.",
	u"Отметьте здесь, чтобы ваш персонаж \nдержал автомат одной рукой.",
	u"\n(Важно: вам понадобится прилично сил для этого.)",
};

STR16 sColorChoiceExplanationTexts[]=
{
	u"Цвет волос",	//Hair Color
	u"Цвет кожи",	//Skin Color
	u"Цвет майки",	//Shirt Color
	u"Цвет штанов",	//Pants Color
	u"Нормальное телосложение",	//Normal Body
	u"Мускулистое телосложение",	//Big Body
};

STR16 gzIMPDisabilityTraitText[]=
{
	u"Идеален",		//No Disability
	u"Непереносимость жары",	//Heat Intolerant
	u"Нервный",		//Nervous
	u"Клаустрафоб",	//Claustrophobic
	u"Не умеющий плавать",	//Nonswimmer
	u"Боязнь насекомых",	//Fear of Insects
	u"Забывчивый",		//Forgetful
	u"Психопат",		//Psychotic
	u"Глухой",
	u"Близорукий",
	u"I.M.P.: Недостатки",	//I.M.P. Disabilities
};

STR16 gzIMPDisabilityTraitEmailTextDeaf[] =
{
	u"Можем поспорить - вы рады, что это не голосовая почта.",
	u"Вы слишком часто слушали громкую музыку на дискотеке или слишком близко слушали взрывы снарядов. Или это просто возраст. В любом случае, вашей команде стоит изучить язык жестов.",
};

STR16 gzIMPDisabilityTraitEmailTextShortSighted[] =
{
	u"Вы будете бесполезны, если потеряете свои очки.",
	u"Это случается, если проводить много времени перед светящимися прямоугольниками. Нужно было есть больше морковок. Вы когда-нибудь видели кролика в очках?",
};

// HEADROCK HAM 3.6: Error strings for assigning a merc to a facility
STR16 gzFacilityErrorMessage[]=
{
	u"%s не хватает Силы, чтобы выполнить это действие.",
	u"%s не хватает Ловкости, чтобы выполнить это действие.",
	u"%s не хватает Проворности, чтобы выполнить это действие.",
	u"%s не хватает Здоровья, чтобы выполнить это действие..",
	u"%s не хватает Мудрости, чтобы выполнить это действие.",
	u"%s не хватает Меткости, чтобы выполнить это действие.",
	// 6 - 10
	u"%s недостаточно развит Медицинский навык, чтобы выполнить это действие.",
	u"%s недостаточно развит навык Механики, чтобы выполнить это действие.",
	u"%s недостаточно развито Лидерство, чтобы выполнить это действие.",
	u"%s недостаточно развит навык Взрывчатки, чтобы выполнить это действие.",
	u"%s недостаточно Опыта, чтобы выполнить это действие.",
	// 11 - 15
	u"У %s слишком плохой боевой дух, чтобы выполнить это действие",
	u"%s слишком устал(а), чтобы выполнить это действие.",
	u"В городе %s вам пока не доверяют. Местные отказываются выполнить этот приказ.",
	u"Слишком много людей уже работают в %s.",
	u"Слишком много людей уже выполняют эту задачу в %s.",
	// 16 - 20
	u"%s не может найти вещи, которые нуждаются в ремонте.",
	u"%s потерял(а) часть %s, пока работал в секторе %s!",
	u"%s потерял(а) часть %s, пока работал над %s в %s!",
	u"%s получил(а) травму, пока работал(а) в секторе %s, и требует незамедлительной медицинской помощи!",
	u"%s получил(а) травму, пока работал(а) над %s в %s, и требует незамедлительной медицинской помощи!",
	// 21 - 25
	u"%s получил(а) травму, пока работал(а) в секторе %s. Травма незначительная.",
	u"%s получил(а) травму, пока работал(а) над %s в %s. Травма незначительная.",
	u"Жители города %s расстроены тем, что %s пребывает в их городе.",
	u"Жители города %s расстроены работой %s в %s.",
	u"%s в секторе %s своими действиями понизил репутацию во всём регионе!",
	// 26 - 30
	u"%s, работая над %s в %s, привёл(а) к понижению репутации во всём регионе!",
	u"%s пьян(а).",
	u"%s заболел(а) в секторе %s и вынужден(а) отложить текущую задачу.",
	u"%s заболел(а) и не может продолжить работу над %s в %s.",
	u"%s получил(а) травму в секторе %s.",
	// 31 - 35
	u"%s получил(а) серьёзную травму в секторе %s.",
	u"Здесь есть пленные, которые осведомлены о личности %s.",
	u"%s хорошо известен как доносчик. Подождите еще хотя бы %d часов.",


};

STR16 gzFacilityRiskResultStrings[]=
{
	u"Сила",	//Strength
	u"Проворность",	//Agility
	u"Ловкость",	//Dexterity
	u"Интеллект",	//Wisdom
	u"Здоровье",	//Health
	u"Меткость",	//Marksmanship
	// 5-10
	u"Лидерство",	//Leadership
	u"Механика",	//Mechanical skill
	u"Медицина",	//Medical skill
	u"Взрывчатка",	//Explosives skill
};

STR16 gzFacilityAssignmentStrings[]=
{
	u"AMBIENT",
	u"Штат",	//Staff
	u"Питание",
	u"Отдых",
	u"Ремонт вещей",
	u"Ремонт %s", // Vehicle name inserted here
	u"Ремонт робота",
	// 6-10
	u"Доктор",
	u"Пациент",
	u"Тренинг Силы",
	u"Тренинг Ловкости",
	u"Тренинг Проворности",
	u"Тренинг Здоровья",
	// 11-15
	u"Тренинг Меткости",
	u"Тренинг Медицины",
	u"Тренинг Механики",
	u"Тренинг Лидерства",
	u"Тренинг Взрывчатки",
	// 16-20
	u"Ученик на Силу",
	u"Ученик на Ловкость",
	u"Ученик на Проворность",
	u"Ученик на Здоровье",
	u"Ученик на Меткость",
	// 21-25
	u"Ученик на Медицину",
	u"Ученик на Механику",
	u"Ученик на Лидерство",
	u"Ученик на Взрывчатку",
	u"Тренер на Силу",
	// 26-30
	u"Тренер на Ловкость",
	u"Тренер на Проворность",
	u"Тренер на Здоровье",
	u"Тренер на Меткость",
	u"Тренер на Медицину",
	// 30-35
	u"Тренер на Механику",
	u"Тренер на Лидерство",
	u"Тренер на Взрывчатку",
	u"Допрашивать пленных",
	u"Осведомитель",
	// 36-40
	u"Вести пропаганду",
	u"Вести пропаганду",	// spread propaganda (globally)
	u"Собирать слухи",
	u"Command Militia",	// militia movement orders
};
STR16 Additional113Text[]=
{
	u"Для запуска Jagged Alliance 2 v1.13 в оконном режиме требуется установить 16-битное качество цветопередачи экрана",
	u"Jagged Alliance 2 v1.13 полноэкранный режим требует запуска с разрешением как на десктопе (%d x %d) или меньше.",
	u"Internal error in reading %s slots from Savegame: Number of slots in Savegame (%d) differs from defined slots in ja2_options.ini settings (%d)",	// TODO.Translate
	// WANNE: Savegame slots validation against INI file 
	u"Наемники (MAX_NUMBER_PLAYER_MERCS) / Машины (MAX_NUMBER_PLAYER_VEHICLES)", 
	u"Противник (MAX_NUMBER_ENEMIES_IN_TACTICAL)", 
	u"Твари (MAX_NUMBER_CREATURES_IN_TACTICAL)", 
	u"Ополчение (MAX_NUMBER_MILITIA_IN_TACTICAL)", 
	u"Гражданские (MAX_NUMBER_CIVS_IN_TACTICAL)",

};

// SANDRO - Taunts (here for now, xml for future, I hope)
// MINTY - Changed some of the following taunts to sound more natural
STR16 sEnemyTauntsFireGun[]=
{
	u"Отведай-ка гостинца!",
	u"Поздоровайся с моим дружком!",
	u"Иди и получи!",
	u"Ты мой!",
	u"Сдохни!",
	u"Обосрался, говнюк?",
	u"Будет больно!",
	u"Давай, ублюдок!",
	u"Давай! Не весь же день тягаться!",
	u"Иди к папочке!",
	u"Закопаю моментом!",
	u"Домой поедешь в деревянном костюме, неудачник!",
	u"Эй, сыграем?",
	u"Сидел бы дома, мудила!",
	u"С-сука!",
};

STR16 sEnemyTauntsFireLauncher[]=
{

	u"Будет, будет... Шашлык из тебя будет!",
	u"Держи подарочек!",
	u"Бах!",
	u"Улыбочку!",
};

STR16 sEnemyTauntsThrow[]=
{
	u"Лови!",
	u"Держи!",
	u"Бум-бах, ой-ой-ой! Умирает зайчик мой!",
	u"Это тебе.",
	u"Муа-ха-ха!",
	u"Лови, свинтус!",
	u"Обожаю этот момент.",
};

STR16 sEnemyTauntsChargeKnife[]=
{
	u"Твой скальп мой, лошара!",
	u"Иди к папочке.",
	u"Сейчас посмотрим на твои кишочки!",
	u"Порву, как Тузик грелку!",
	u"Мясо!",
};

STR16 sEnemyTauntsRunAway[]=
{
	u"Кажется, мы в дерьме...",
	u"Мне говорили вступать в армию, а не в это дерьмо!",
	u"С меня хватит!",
	u"О мой Бог!",
	u"Нам не доплачивают за это дерьмо, валим отсюда...",
	u"Мамочка!",
	u"Я вернусь! И нас будут тысячи!",

};

STR16 sEnemyTauntsSeekNoise[]=
{
	u"Я тебя слышу!",
	u"Кто здесь?",
	u"Что это было?",
	u"Эй! Какого...",

};

STR16 sEnemyTauntsAlert[]=
{
	u"Они здесь!",
	u"Сейчас начнётся веселье!",
	u"Я надеялся, что этого никогда не случится...",

};

STR16 sEnemyTauntsGotHit[]=
{
	u"А-а-г-р-р!",
	u"А-а-а!",
	u"Как же... больно!",
	u"Твою мать!",
	u"Ты пожалеешь... у-м-хх... об этом.",
	u"Что за!..",
	u"Теперь ты меня... разозлил.",

};

STR16 sEnemyTauntsNoticedMerc[]=
{
	u"Что за...!",	
	u"О боже!",
	u"О черт!",
	u"Противник!!!",
	u"Тревога! Тревога!",
	u"Вот он!",
	u"Атаковать!",

};

//////////////////////////////////////////////////////
// HEADROCK HAM 4: Begin new UDB texts and tooltips
//////////////////////////////////////////////////////
STR16 gzItemDescTabButtonText[] =
{
	u"Информация",
	u"Параметры",
	u"Дополнительно",
};

STR16 gzItemDescTabButtonShortText[] =
{
	u"Инфо.",
	u"Пар.",
	u"Доп.",
};

STR16 gzItemDescGenHeaders[] =
{
	u"Основное",
	u"Дополнительное",
	u"Затраты ОД",
	u"Стрельба очередью",
};

STR16 gzItemDescGenIndexes[] =
{
	u"Парам.",
	u"0",
	u"+/-",
	u"=",
};

STR16 gzUDBButtonTooltipText[]=
{
	u"|И|н|ф|о|р|м|а|ц|и|о|н|н|а|я |ч|а|с|т|ь:\n \nЗдесь вы сможете ознакомиться\nс общим описанием предмета.",
	u"|П|а|р|а|м|е|т|р|ы:\n \nЗдесь вы сможете ознакомиться\nс индивидуальными свойствами и параметрами предмета.\n \nОружие: нажмите еще раз, чтобы открыть вторую страницу.",
	u"|Д|о|п|о|л|н|и|т|е|л|ь|н|а|я| |и|н|ф|о|р|м|а|ц|и|я:\n \nЗдесь вы сможете ознакомиться\nс бонусами, дающимися данным предметом.",
};

STR16 gzUDBHeaderTooltipText[]=
{
	u"|О|с|н|о|в|н|ы|е |п|а|р|а|м|е|т|р|ы:\n \nСвойства и данные этого предмета\n(оружие, броня и т.д.).",
	u"|Д|о|п|о|л|н|и|т|е|л|ь|н|ы|е| |п|а|р|а|м|е|т|р|ы:\n \nДополнительные свойства и/или\nвозможные вторичные характеристики.",
	u"|З|а|т|р|а|т|ы| |О|Д:\n \nКоличество очков действия, необходимых\nна стрельбу и другие действия с оружием.",
	u"|С|т|р|е|л|ь|б|а| |о|ч|е|р|е|д|ь|ю| |- |п|а|р|а|м|е|т|р|ы|:\n \nПараметры данного оружия,\nкасающиеся стрельбы очередью.",
};

STR16 gzUDBGenIndexTooltipText[]=
{
	u"|С|и|м|в|о|л|ь|н|о|е| |о|б|о|з|н|а|ч|е|н|и|е| |п|а|р|а|м|е|т|р|о|в\n \nНаведите курсор на символ,\nчтобы увидеть, что он значит.",
	u"|С|т|а|н|д|а|р|т|н|о|е |з|н|а|ч|е|н|и|е\n \nСтандартное значение праметров предмета\n(без штрафов и бонусов навески и боеприпасов).",
	u"|Б|о|н|у|с|ы| |н|а|в|е|с|к|и\n \nБонусы или штрафы, обусловленные\nнавеской, боеприпасами или повреждениями вещи.",
	u"|С|у|м|м|а|р|н|о|е| |з|н|а|ч|е|н|и|е\n \nСуммарное значение параметров предмета\nс учетом всех бонусов/штрафов навески и боеприпасов",
};

STR16 gzUDBAdvIndexTooltipText[]=
{
	u"Символьное обозначение параметров \n(наведите курсор на символ, \nчтобы увидеть что, он значит).",
	u"Бонус/штраф в положении |с|т|о|я.",
	u"Бонус/штраф в положении |с|и|д|я.",
	u"Бонус/штраф в положении |л|ё|ж|а.",
	u"Бонус/штраф",
};

STR16 szUDBGenWeaponsStatsTooltipText[]=
{
	u"|Т|о|ч|н|о|с|т|ь",
	u"|У|р|о|н", 
	u"|Д|а|л|ь|н|о|с|т|ь",
	u"|С|л|о|ж|н|о|с|т|ь |о|б|р|а|щ|е|н|и|я |с |о|р|у|ж|и|е|м",
	u"|Д|о|с|т|у|п|н|ы|е |у|р|о|в|н|и |п|р|и|ц|е|л|и|в|а|н|и|я", 
	u"|К|р|а|т|н|о|с|т|ь |у|в|е|л|и|ч|е|н|и|я |п|р|и|ц|е|л|а",   
	u"|Д|а|л|ь|н|о|с|т|ь |п|р|о|е|ц|и|р|о|в|а|н|и|я", 
	u"|С|к|р|ы|т|а|я |в|с|п|ы|ш|к|а |в|ы|с|т|р|е|л|а", 
	u"|Г|р|о|м|к|о|с|т|ь",
	u"|Н|а|д|ё|ж|н|о|с|т|ь",
	u"|Л|ё|г|к|о|с|т|ь |п|о|ч|и|н|к|и",
	u"|М|и|н|. |р|а|с|с|т|о|я|н|и|е |д|л|я |б|о|н|у|с|а |п|р|и |п|р|и|ц|е|л|и|в|а|н|и|и", 
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|о|п|а|д|а|н|и|я", 	
	u"|О|Д |н|а |в|с|к|и|д|ы|в|а|н|и|е", 
	u"|О|Д |н|а |в|ы|с|т|р|е|л",
	u"|О|Д |н|а |с|т|р|е|л|ь|б|у |о|ч|е|р|е|д|ь|ю", 
	u"|О|Д |н|а |а|в|т|о|м|а|т|и|ч|е|с|к|у|ю |с|т|р|е|л|ь|б|у",
	u"|О|Д |н|а |п|е|р|е|з|а|р|я|д|к|у", 
	u"|О|Д |н|а |д|о|с|ы|л|а|н|и|е |п|а|т|р|о|н|а",
	u"|L|a|t|e|r|a|l |R|e|c|o|i|l",	// No longer used
	u"|П|о|л|н|а|я |о|т|д|а|ч|а",
	u"|К|о|л|-|в|о |п|а|т|р|о|н|о|в |н|а |к|а|ж|д|ы|е |5 |О|Д",
	u"",
};

STR16 szUDBGenWeaponsStatsExplanationsTooltipText[]=
{
	u"\n \nОпределяет, насколько пули, выпущенные\nиз этого оружия, будут отклоняться от\nточки прицеливания.\n \nДиапазон: 0-100.\nБольше - лучше.",
	u"\n \nОпределяет средний урон от\nпуль, выпущенных из этого оружия,\nне учитывающий броню или ее пробитие.\n \nБольше - лучше.",
	u"\n \nМаксимальное расстояние (в тайлах),\nна которое пролетит пуля из этого оружия,\nпрежде чем начнет падать на землю.\n \nБольше - лучше.",
	u"\n \nОпределяет сложность обращения\nс оружием и стрельбы из него.\n \nБольшая сложность приводит к меньшему\nшансу попасть в цель при прицельной\nи особенно при неприцельной стрельбе.\n \nМеньше - лучше.",
	u"\n \nЭто число доступных уровней прицеливания.\n \nЧем МЕНЬШЕ это число, тем БОЛЬШИЙ бонус\nдается за каждый уровень. То есть\nМЕНЬШЕЕ число уровней позволяет быстрее\nприцеливаться без потери точности.\n \nМеньше - лучше.",
	u"\n \nПри значении больше 1.0 будет уменьшать кол-во\nошибок прицеливания на расстоянии.\n \nПомните, что сильное увеличение прицела снижает\nточность, если цель находится слишком близко.\n \nЗначение 1.0 означает, что оптический прицел не установлен.",
	u"\n \nУменьшает кол-во ошибок прицеливания на расстоянии.\n \nЭтот эффект работает до данного расстояния,\nзатем начинает уменьшаться и, в конце концов,\nпропадает на значительном расстоянии.\n \nБольше - лучше.",
	u"\n \nЕсли это свойство активно, то оружие\nне производит вспышку при выстреле.\n \nВраги не смогут обнаружить вас\nтолько по вспышке выстрела, но по-прежнему будут\nслышать вас.",
	u"\n \nЭто расстояние в тайлах, на которое распространяется\nзвук стрельбы. В пределах этого расстояния\nвраги смогут услышать звук вашего выстрела.\n \nМеньше - лучше.",
	u"\n \nОпределяет, как быстро состояние этого\nоружия ухудшается при использовании.\n \nБольше - лучше.",
	u"\n \nОпределяет сложность починки этого оружия,\nа также то, кто сможет полностью починить его.\nЗеленый - может починить кто угодно.\n \nЖелтый - только техники и некоторые NPC\nмогут починить его свыше порога ремонта.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
	u"\n \nМинимальное расстояние, на котором прицел\nдает бонус к точности прицеливания.",
	u"\n \nМодификатор попадания, дающийся лазерным целеуказателем.",	
	u"\n \nЧисло ОД, необходимое для взятия этого\nоружия на изготовку. После взятия на\nизготовку более не требуется тратить\nэти ОД для всех последующих\nвыстрелов. Оружие автоматически снимается\nс изготовки, если его владелец выполняет\nлюбое другое действие, отличное от стрельбы\nили поворота.\n \nМеньше - лучше.",
	u"\n \nЧисло ОД, необходимое для осуществления\nодиночной атаки этим оружием. Для\nстрелкового оружия - стоимость одиночного\nвыстрела без дополнительного\nприцеливания.\n \nЕсли эта иконка серого цвета, то одиночные\nатаки недоступны для этого оружия.\n \nМеньше - лучше.",
	u"\n \nЧисло ОД, необходимых для стрельбы\nочередью.\n \nЧисло пуль в каждой очереди определяется\nсамим оружием и указано на этой иконке.\n \nЕсли эта иконка серого цвета, то стрельба\nочередью недоступна для этого оружия.\n \nМеньше - лучше.",
	u"\n \nЧисло ОД, необходимых для автоматической\nстрельбы тремя пулями.\n \nЕсли вы хотите выстрелить большим\nчислом пуль, то вам необходимо затратить\nбольшее число ОД.\n \nЕсли эта иконка серого цвета, то автоматическая\nстрельба недоступна для этого оружия.\n \nМеньше - лучше.",
	u"\n \nЧисло ОД, необходимых для перезарядки\nэтого оружия.\n \nМеньше - лучше.",
	u"\n \nЧисло ОД, необходимых для досылания\nпатрона в патронник между выстрелами.\n \nМеньше - лучше.",
	u"\n \nThe distance this weapon's muzzle will shift\nhorizontally between each and every bullet in a\nburst or autofire volley.\n \nPositive numbers indicate shifting to the right.\nNegative numbers indicate shifting to the left.\n \nCloser to 0 is better.", // No longer used
	u"\n \nРасстояние, на которое сдвинется ствол\nпри каждом выстреле в режиме очереди\nили автоматической стрельбы, если не задействуется\nсистема противодействия.\n \nМеньше - лучше.",
	u"\n \nУказывает, какое количество пуль будет\nдобавлено к очереди или залпу при автоматической\nстрельбе за каждые 5 ОД.\n \nБольше - лучше.",
	u"\n \nОпределяет сложность починки этого оружия,\nа также то, кто сможет полностью починить ее.\nЗеленый - может починить кто угодно.\n \nЖелтый - только некоторые NPC\nмогут починить ее свыше порога ремонта.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
};

STR16 szUDBGenArmorStatsTooltipText[]=
{
	u"|С|т|е|п|е|н|ь |з|а|щ|и|т|ы",
	u"|П|о|к|р|ы|т|и|е",
	u"|С|к|о|р|о|с|т|ь |у|х|у|д|ш|е|н|и|я",
	u"|Л|ё|г|к|о|с|т|ь |п|о|ч|и|н|к|и",
};

STR16 szUDBGenArmorStatsExplanationsTooltipText[]=
{
	u"\n \nЭто основное качество брони определяет,\n какой урон при попадании будет заблокирован\nброней.\n \nПомните, что бронебойные атаки и различные\nслучайные факторы могут повлиять на\nокончательное снижение урона.\n \nБольше - лучше.",
	u"\n \nОпределяет, какая часть защищаемой\nчасти тела покрыта броней. Если покрытие\nменьше 100%, то у любой атаки есть определенный\nшанс на попадание в незащищенную часть тела\nи нанесение ей максимального урона.\n \nБольше - лучше.",
	u"\n \nОпределяет, как быстро состояние этой\nброни ухудшается при попадании в\nнее в зависимости от урона от атаки.\n \nМеньше - лучше.",
	u"\n \nОпределяет сложность починки этой брони,\nа также то, кто сможет полностью починить ее.\nЗеленый - может починить кто угодно.\n \nЖелтый - только техники и некоторые NPC\nмогут починить ее свыше порога ремонта.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
	u"\n \nОпределяет сложность починки этой брони,\nа также то, кто сможет полностью починить ее.\nЗеленый - может починить кто угодно.\n \nЖелтый - только некоторые NPC\nмогут починить ее свыше порога ремонта.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
};

STR16 szUDBGenAmmoStatsTooltipText[]=
{
	u"|П|р|о|б|и|т|и|е |б|р|о|н|и",
	u"|У|р|о|н |п|о|с|л|е |п|р|о|б|и|т|и|я",
	u"|У|р|о|н |п|е|р|е|д |п|о|п|а|д|а|н|и|е|м",
	u"|В|л|и|я|н|и|е |н|а |т|е|м|п|е|р|а|т|у|р|у",
	u"|У|р|о|н |о|т |я|д|а",
	u"|В|л|и|я|н|и|е |н|а |з|а|г|р|я|з|н|е|н|и|е",
};

STR16 szUDBGenAmmoStatsExplanationsTooltipText[]=
{
	u"\n \nСпособность пули пробить броню\nцели. При значении меньше 1.0 пуля снижает\nстепень защиты брони, в которую она\nпопадет. При значении больше 1.0 пуля\nувеличивает степень защиты брони.\n \nМеньше - лучше.",
	u"\n \nОпределяет, как будет изменяться урон\nот пули, пробившей броню.\n \nПри значении больше 1.0 урон увеличивается.\n \nПри значении меньше 1.0 урон уменьшается.\n \nБольше - лучше.",
	u"\n \nМножитель, применяющийся к показателю\nурона непосредственно перед попаданием\nв цель.\n \nПри значении больше 1.0 урон увеличивается.\n \nПри значении меньше 1.0 урон уменьшается.\n \nБольше - лучше.",
	u"\n \nДополнительное тепло, вырабатываемое этими\nбоеприпасами.\n \nМеньше - лучше.",
	u"\n \nОпределяет, какой процент урона пули\nбудет ядовитым.",
	u"\n \nДополнительное загрязнение, вырабатываемое\nэтими боеприпасами.\n \nМеньше - лучше.",
};

STR16 szUDBGenExplosiveStatsTooltipText[]=
{
	u"|У|р|о|н",
	u"|У|р|о|н |о|г|л|у|ш|е|н|и|я",
	u"|В|з|в|р|ы|в |п|р|и |к|о|н|т|а|к|т|е",
	u"|Р|а|д|и|у|с |в|з|р|ы|в|а",
	u"|Р|а|д|и|у|с |о|г|л|у|ш|е|н|и|я",
	u"|Р|а|д|и|у|с |ш|у|м|а", 
	u"|Н|а|ч|а|л|ь|н|ы|й |р|а|д|и|у|с |с|л|е|з|о|т|о|ч|и|в|о|г|о |г|а|з|а",
	u"|Н|а|ч|а|л|ь|н|ы|й |р|а|д|и|у|с |г|о|р|ч|и|ч|н|о|г|о |г|а|з|а",
	u"|Н|а|ч|а|л|ь|н|ы|й |р|а|д|и|у|с |с|в|е|т|а",
	u"|Н|а|ч|а|л|ь|н|ы|й |р|а|д|и|у|с |д|ы|м|а",
	u"|н|а|ч|а|л|ь|н|ы|й |р|а|д|и|у|с |о|г|н|я",
	u"|К|о|н|е|ч|н|ы|й |р|а|д|и|у|с |с|л|е|з|о|т|о|ч|и|в|о|г|о |г|а|з|а",
	u"|К|о|н|е|ч|н|ы|й |р|а|д|и|у|с |г|о|р|ч|и|ч|н|о|г|о |г|а|з|а",
	u"|К|о|н|е|ч|н|ы|й |р|а|д|и|у|с |с|в|е|т|а",
	u"|К|о|н|е|ч|н|ы|й |р|а|д|и|у|с |д|ы|м|а",
	u"|К|о|н|е|ч|н|ы|й |р|а|д|и|у|с |о|г|н|я",
	u"|Д|л|и|т|е|л|ь|н|о|с|т|ь |э|ф|ф|е|к|т|а",
	u"|Ч|и|с|л|о |о|с|к|о|л|к|о|в",
	u"|У|р|о|н |о|т |о|с|к|о|л|к|о|в",
	u"|Д|а|л|ь|н|о|с|т|ь |р|а|з|л|ё|т|а |о|с|к|о|л|к|о|в",
	u"|Г|р|о|м|к|о|с|т|ь",
	u"|Н|е|с|т|а|б|и|л|ь|н|о|с|т|ь",
	u"|Л|ё|г|к|о|с|т|ь |п|о|ч|и|н|к|и",
};

STR16 szUDBGenExplosiveStatsExplanationsTooltipText[]=
{
	u"\n \nУрон, наносимый взрывом.\n \nОбратите внимание, что бризантная взрывчатка\nнаносит этот урон только один раз (при взрыве),\nа взрывчатка с длительным эффектом наносит\nурон каждый ход, до тех пор, пока эффект\nне закончится.\n \nБольше - лучше.",
	u"\n \nОглушающий урон, наносимый взрывом.\n \nОбратите внимание, что бризантная взрывчатка\nнаносит этот урон только один раз (при взрыве),\nа взрывчатка с длительным эффектом наносит\nурон каждый ход, до тех пор, пока эффект\nне закончится.\n \nБольше - лучше.",
	u"\n \nЭта взрывчатка не будет отскакивать от\nпрепятствий, а взорвется при контакте с ними.",
	u"\n \nРадиус взрывной волны.\n \nЦели будут получать тем меньший урон,\nчем дальше они от эпицентра взрыва.\n \nБольше - лучше.",
	u"\n \nРадиус оглушающей волны.\n \nЦели будут получать тем меньший урон,\nчем дальше они от эпицентра взрыва.\n \nБольше - лучше.",
	u"\n \nРасстояние, которое преодолеет шум от\nэтой ловушки. Солдаты в пределах этого расстояния\nсмогут услышать шум и поднять тревогу.\n \nБольше - лучше.",
	u"\n \nНачальный радиус действия слезоточивого газа.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход,\nесли только на них не будет противогаза.\n \nБольше - лучше.",
	u"\n \nНачальный радиус действия горчичного газа.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход,\nесли только на них не будет противогаза.\n \nБольше - лучше.",
	u"\n \nНачальный радиус области света.\n \nТайлы ближе к центру будут очень\nяркими, а тайлы ближе к краю - лишь слегка\nярче обычного.\n \nЭффект со временем тускнеет.\n \nБольше - лучше.",
	u"\n \nНачальный радиус облака дыма.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход (при наличии),\nесли только на них не будет противогаза.\n Любого, кто окажется в этом облаке, будет\nчрезвычайно трудно заметить, и сам он\nтакже ограничит свое поле зрения.\n \nБольше - лучше.",
	u"\n \nНачальный радиус пожара.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход,\nесли только на них не будет противогаза.\n \nБольше - лучше.",
	u"\n \nКонечный радиус действия слезоточивого газа.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход,\nесли только на них не будет противогаза.\n \nБольше - лучше.",
	u"\n \nКонечный радиус действия горчичного газа.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход,\nесли только на них не будет противогаза.\n \nБольше - лучше.",
	u"\n \nКонечный радиус области света.\n \nТайлы ближе к центру будут очень\nяркими, а тайлы ближе к краю - лишь слегка\nярче обычного.\n \nЭффект со временем тускнеет.\n \nБольше - лучше.",
	u"\n \nКонечный радиус облака дыма.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход (при наличии),\nесли только на них не будет противогаза.\n Любого, кто окажется в этом облаке, будет\nчрезвычайно трудно заметить, и сам он\nтакже ограничит свое поле зрения.\n \nБольше - лучше.",
	u"\n \nКонечный радиус пожара.\n \nВраги, попавшие в этот радиус, будут получать\nурон и оглушающий урон каждый ход,\nеслитолько на них не будет противогаза.\n \nБольше - лучше.",
	u"\n \nДлительность эффекта.\n \nКаждый ход радиус эффекта увеличивается\nна один тайл в каждом направлении, пока не\nдостигнет конечного радиуса. По окончании\nвремени действия эффект полностью\nисчезает.\n \nБольше - лучше.",
	u"\n \nЧисло осколков при взрыве.\n \nОсколки действуют по принципу пуль, и они могут\nпопасть в любого, кто стоит достаточно близко\nк взрыву.\n \nБольше - лучше.",
	u"\n \nПотенциальный урон от каждого осколка,\nобразовавшегося при взрыве.\n \nБольше - лучше.",
	u"\n \nСреднее расстояние, на которое полетят осколки\nот взрыва. Некоторые могут пролететь\nгораздо дальше, а некоторые - ближе среднего.\n \nБольше - лучше.",
	u"\n \nРасстояние в тайлах, в пределах которого\nсолдаты и наемники услышат звук взрыва.\n \nВраги, услышавшие его, поймут, что вы в\nсекторе.\n \nМеньше - лучше.",
	u"\n \nЭто значение определяет вероятность в\nпроцентах, что эта взрывчатка спонтанно взорвется\nпри ее повреждении (например, при близком взрыве).\n \nНошение с собой в бою нестабильной\nвзрывчатки крайне опасно и не\nрекомендуется.\n \nДиапазон: 0-100.\nМеньше - лучше. ",
	u"\n \nОпределяет сложность починки взрывчатки,\nа также то, кто сможет полностью починить ее.\nЗеленый - может починить кто угодно.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
};

STR16 szUDBGenCommonStatsTooltipText[]=
{
	u"|Л|ё|г|к|о|с|т|ь |п|о|ч|и|н|к|и",
};

STR16 szUDBGenCommonStatsExplanationsTooltipText[]=
{
	u"\n \nОпределяет сложность починки этого предмета,\nа также то, кто сможет полностью починить его.\nЗеленый - может починить кто угодно.\n \nКрасный - эту вещь починить невозможно.\n \nБольше - лучше.",
};

STR16 szUDBGenSecondaryStatsTooltipText[]=
{
	u"|Т|р|а|с|с|и|р|у|ю|щ|и|е |п|а|т|р|о|н|ы",
	u"|П|р|о|т|и|в|о|т|а|н|к|о|в|ы|е |п|а|т|р|о|н|ы",
	u"|И|г|н|о|р|и|р|у|е|т |б|р|о|н|ю",
	u"|К|и|с|л|о|т|н|ы|е |п|а|т|р|о|н|ы",
	u"|Р|а|з|р|у|ш|а|ю|щ|и|е |з|а|м|к|и |п|а|т|р|о|н|ы",
	u"|У|с|т|о|й|ч|и|в|ы|й |к|о |в|з|р|ы|в|а|м",
	u"|В|о|д|о|н|е|п|р|о|н|и|ц|а|е|м|ы|й",
	u"|Э|л|е|к|т|р|о|н|и|к|а",
	u"|П|р|о|т|и|в|о|г|а|з",
	u"|Н|у|ж|д|а|е|т|с|я |в |б|а|т|а|р|е|й|к|а|х",
	u"|М|о|ж|е|т |в|з|л|а|м|ы|в|а|т|ь |з|а|м|к|и",
	u"|М|о|ж|е|т |р|е|з|а|т|ь |п|р|о|в|о|л|о|к|у",
	u"|М|о|ж|е|т |р|а|з|р|у|ш|а|т|ь |з|а|м|к|и",
	u"|М|е|т|а|л|л|о|и|с|к|а|т|е|л|ь",
	u"|П|у|л|ь|т |д|и|с|т|а|н|ц|и|о|н|н|о|г|о |у|п|р|а|в|л|е|н|и|я",
	u"|Д|и|с|т|а|н|ц|и|о|н|н|ы|й |д|е|т|о|н|а|т|о|р",
	u"|Д|е|т|о|н|а|т|о|р |с |т|а|й|м|е|р|о|м",
	u"|С|о|д|е|р|ж|и|т |т|о|п|л|и|в|о",
	u"|Н|а|б|о|р |и|н|с|т|р|у|м|е|н|т|о|в",
	u"|Т|е|п|л|о|в|а|я |о|п|т|и|к|а",
	u"|Р|е|н|т|г|е|н|-|п|р|и|б|о|р",
	u"|С|о|д|е|р|ж|и|т |п|и|т|ь|е|в|у|ю |в|о|д|у",
	u"|С|о|д|е|р|ж|и|т |а|л|к|о|г|о|л|ь",
	u"|А|п|т|е|ч|к|а |п|е|р|в|о|й |п|о|м|о|щ|и",
	u"|М|е|д|и|ц|и|н|с|к|и|й |н|а|б|о|р",
	u"|Б|о|м|б|а |д|л|я |з|а|м|к|о|в",
	u"|Н|а|п|и|т|о|к",
	u"|П|и|щ|а",
	u"|П|а|т|р|о|н|н|а|я |л|е|н|т|а",
	u"|Ж|и|л|е|т |д|л|я |п|а|т|р|о|н|о|в",
	u"|Н|а|б|о|р |д|л|я |р|а|з|м|и|н|и|р|о|в|а|н|и|я",
	u"|С|к|р|ы|т|ы|й |п|р|е|д|м|е|т",
	u"|Н|е|в|о|з|м|о|ж|н|о |п|о|в|р|е|д|и|т|ь",
	u"|С|д|е|л|а|н|о |и|з |м|е|т|а|л|л|а",
	u"|Т|о|н|е|т",
	u"|Д|в|у|р|у|ч|н|о|е",
	u"|Б|л|о|к|и|р|у|е|т |о|т|к|р|ы|т|ы|й |п|р|и|ц|е|л",
	u"|A|n|t|i|-|M|a|t|e|r|i|a|l |A|m|m|o",	// TODO.Translate
	u"|F|a|c|e |P|r|o|t|e|c|t|i|o|n",
	u"|I|n|f|e|c|t|i|o|n |P|r|o|t|e|c|t|i|o|n",	// 39
};

STR16 szUDBGenSecondaryStatsExplanationsTooltipText[]=
{
	u"\n \nЭти боеприпасы создают трассирующий\nэффект при стрельбе очередью или в режиме\nавтоматической стрельбы.\n \nТрассеры помогают точнее стрелять.\n \nТакже трассеры создают области света,\nкоторые освещают цель в темноте. Но они\nтакже выдают врагу положение стрелка.\n \nТрассирующие патроны автоматически отменяют\nдействие любых навесок по гашению вспышки\nвыстрела, установленных на том же оружии.",
	u"\n \nЭти боеприпасы могут повредить танковую\nброню. Патроны БЕЗ этого свойства не\nнанесут никакого урона никакому танку.\n \nДаже с этим свойством большинство видов\nоружия не нанесут большого урона, так что\nне ожидайте чего-то особенного.",
	u"\n \nЭти боеприпасы полностью игнорируют\nброню.\n \nПри стрельбе по бронированной цели патроны\nбудут вести себя так, как будто цель\nабсолютно не защищена, и нанесут максимально большой\nурон цели.",
	u"\n \nПри попадании этих боеприпасов в броню\nпоследняя очень быстро будет разрушаться.\n \nПотенциально с их помощью можно полностью\nлишить цель брони.",
	u"\n \nЭти боеприпасы отлично работают\nпри разрушении замков.\n \nСтрельба ими по запертым дверям или контейнерам\nнанесет огромный урон замку.",
	u"\n \nЭта броня в три раза более устойчива\nко взрывам.\n \nКогда взрыв попадет в броню, степень защиты\nпоследней будет считаться утроенной\nпо сравнению со стандартным значением.",
	u"\n \nЭта вещь водонепронимаема. Она не\nполучает повреждений при погружении под воду.\n \nСостояние вещей БЕЗ этого свойства постепенно\n ухудшается, если их владелец плывет.",
	u"\n \nЭта вещь содержит сложную\nэлектронику.\n \nТакие вещи сложнее чинить, по крайней\nмере без навыков электронщика.",
	u"\n \nКогда эта вещь находится на лице\nперсонажа, она защищает его ото всех\nвидов ядовитых газов.\n \nУчтите, что некоторые газы имеют коррозийный\nэффект, так что будут разъедать и маску.",
	u"\n \nЭтому предмету требуются батарейки.\nБез них вы не сможете включить данный предмет.\n \nВставляются батарейки так же, как прицел\nприкрепляется к оружию.",
	u"\n \nЭтот предмет можно использовать\nдля вскрытия запертых дверей и контейнеров.\n \nВзлом не производит шума, но требует\nзначительных навыков механика, без которых\nвозможно вскрыть лишь самые простые\nзамки. Эта вещь улучшает шанс\nвзлома на ", //JMich_SkillsModifiers: needs to be followed by a number
	u"\n \nПри помощи этой вещи можно делать\nпроходы в проволочных заграждениях.\n \nЭто может дать быстрый доступ к\nфлангам или тылу врага.",
	u"\n \nЭтой вещью можно разбивать запертые\nдвери или контейнеры. Разбивание требует\nнедюжинной силы, производит много шума и быстро\nтратит энергию персонажа. Однако это отличный\nспособ вскрыть замок без подходящих\nнавыков или отмычек. Эта вещь улучшает\nшанс взлома на ", //JMich_SkillsModifiers: needs to be followed by a number
	u"\n \nЭтот предмет используется для нахождения\nобъектов под землей.\n \nОсновное назначение - поиск установленных мин.",
	u"\n \nС помощью этого предмета можно\nвзрывать бомбы, на которых установлен\nдистанционный детонатор.\n \nСначала установите бомбу, затем\nвоспользуйтесь дистанционным детонатором для\nвзрыва в нужное вам время.",
	u"\n \nЕсли этот детонатор присоединить\nк взрывчатке, то его можно будет взорвать\nпри помощи пульта дистанционного\nуправления.\n \nВзрывчатка с таким детонатором полезна в качестве\nловушки, потому как взрывается только по\nвашему приказу.",
	u"\n \nПосле присоединения этого детонатора к\nвзрывчатке и взвода его начинется обратный\nотсчет. По достижении нуля взрывчатка\nвзрывается.",
	u"\n \nЭтот предмет содержит в себе\nбензин.\n \nОн может пригодиться, если вам необходимо\nбудет заправить машину.",
	u"\n \nЭтот предмет содержит в себе\nразличные инструменты, при помощи которых\nможно чинить другие вещи.\n \nТакой набор необходим, если вы\nхотите дать задание наемникам чинить\nвещи. Эта вещь изменяет эффективность\nремонта на ", //JMich_SkillsModifiers: need to be followed by a number
	u"\n \nЕсли надеть этот предмет, то с его\nпомощью вы сможете увидеть врагов\nчерез стены благодаря выделяемому\nими теплу.",
	u"\n \nЭто устройство можно использовать\nдля нахождения врагов при помощи\nрентгеновских лучей.\n \nОно покажет местонахождение всех\nврагов в определенном радиусе на короткое\nвремя.\n \nДержите подальше от репродуктивных органов!",
	u"\n \nВ этом предмете находится свежая\nпитьевая вода.\n \nИспользуйте, когда появится жажда.",
	u"\n \nВ этом предмете находится огненная вода,\nалкоголь, бухло - называйте как хотите.\n \nПрименять с осторожностью. Не пейте за рулем.\n \nМожет вызвать цирроз печени.",
	u"\n \nЭто базовый набор для оказания\nпервой медицинской помощи.\n \nИспользуйте, чтобы перевязать ваших бойцов\nи не дать им истечь кровью.\n \nДля настоящего лечения используйте\nмедицинский набор и/или продолжительный\nотдых.",
	u"\n \nЭто настоящий медицинский набор,\nкоторый можно использовать для проведения\nхирургических операций.\n \nТакой набор необходим, если вы\nхотите дать задание наемникам заниматься\nлечением.",
	u"\n \nС помощью этой вещи можно\nвзрывать запертые двери и контейнеры.\n \nДля правильного использования требуется\nнавык обращения со взрывчаткой.\n \nВзрыв очень громкий, и он опасен\nдля большинства персонажей.",
	u"\n \nЭтот предмет утолит вашу жажду,\nесли вы выпьете его.",
	u"\n \nЭтот предмет утолит ваш голод\n,если вы съедите его.",
	u"\n \nВы сможете питать патронами\nчей-нибудь пулемет, если будете держать\nэту ленту в руках.",
	u"\n \nВ этом жилет можно хранить\nпатронные ленты для боепитания вашего\nпулемета.",
	u"\n \nЭтот предмет улучшает шанс\nобезвреживания ловушки на ",
	u"\n \nЭтот предмет и все, что к нему\nприсоединено или находится внутри\nнего, скрыто от посторонних глаз.",
	u"\n \nЭтот предмет нельзя повредить.",
	u"\n \nЭтот предмет сделан из металла.\nОн получает меньше урона, чем\nдругие вещи.",
	u"\n \nЭтот предмет тонет в воде.",
	u"\n \nДля использования этого предмета\nтребуются обе руки.",
	u"\n \nЭтот предмет блокирует открытые\nприцельные приспособления оружия, так что вы не\nсможете воспользоваться ими.",
	u"\n \nThis ammo can destroy light walls\nand various other objects.",	// TODO.Translate
	u"\n \nIf worn on your face, this will lower\nthe chance to be infected by other people.",
	u"\n \nIf kept in your inventory, this will\nlower\nthe chance to be infected by other people.",
};

STR16 szUDBAdvStatsTooltipText[]=
{
	u"|М|о|д|и|ф|и|к|а|т|о|р |т|о|ч|н|о|с|т|и",
	u"|Ф|и|к|с|и|р|о|в|а|н|н|ы|й |м|о|д|и|ф|и|к|а|т|о|р |с|т|р|е|л|ь|б|ы",
	u"|П|р|о|ц|е|н|т|н|ы|й |м|о|д|и|ф|и|к|а|т|о|р |с|т|р|е|л|ь|б|ы",
	u"|Ф|и|к|с|и|р|о|в|а|н|н|ы|й |м|о|д|и|ф|и|к|а|т|о|р |п|р|и|ц|е|л|и|в|а|н|и|я",
	u"|П|р|о|ц|е|н|т|н|ы|й |м|о|д|и|ф|и|к|а|т|о|р |п|р|и|ц|е|л|и|в|а|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |д|о|с|т|у|п|н|ы|х |у|р|о|в|н|е|й |п|р|и|ц|е|л|и|в|а|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|о|р|о|г|а |п|р|и|ц|е|л|и|в|а|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |о|б|р|а|щ|е|н|и|я |с |о|р|у|ж|и|е|м ",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|а|д|е|н|и|я |п|у|л|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |о|т|с|л|е|ж|и|в|а|н|и|я |ц|е|л|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |у|р|о|н|а",	
	u"|М|о|д|и|ф|и|к|а|т|о|р |р|у|к|о|п|а|ш|н|о|г|о |у|р|о|н|а",
	u"|М|о|д|и|ф|и|к|а|т|о|р |д|а|л|ь|н|о|с|т|и",
	u"|К|р|а|т|н|о|с|т|ь |у|в|е|л|и|ч|е|н|и|я |п|р|и|ц|е|л|а",
	u"|Д|а|л|ь|н|о|с|т|ь |п|р|о|е|ц|и|р|о|в|а|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |б|о|к|о|в|о|й |о|т|д|а|ч|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |в|е|р|т|и|к|а|л|ь|н|о|й |о|т|д|а|ч|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |м|а|к|с|и|м|а|л|ь|н|о|г|о |п|р|о|т|и|в|о|д|е|й|с|т|в|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р т|о|ч|н|о|с|т|и |п|р|и |п|р|о|т|и|в|о|д|е|й|с|т|в|и|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |ч|а|с|т|о|т|ы |п|р|о|т|и|в|о|д|е|й|с|т|в|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |в|с|е|х |О|Д",
	u"|М|о|д|и|ф|и|к|а|т|о|р |О|Д |н|а |в|с|к|и|д|ы|в|а|н|и|е",
	u"|М|о|д|и|ф|и|к|а|т|о|р |О|Д |о|д|н|о|й |а|т|а|к|и", 
	u"|М|о|д|и|ф|и|к|а|т|о|р |О|Д |о|ч|е|р|е|д|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |О|Д |а|в|т|о|м|а|т|и|ч|е|с|к|о|й |с|т|р|е|л|ь|б|ы",
	u"|М|о|д|и|ф|и|к|а|т|о|р |О|Д |п|е|р|е|з|а|р|я|д|к|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |р|а|з|м|е|р|а |м|а|г|а|з|и|н|а",
	u"|М|о|д|и|ф|и|к|а|т|о|р |р|а|з|м|е|р|а |о|ч|е|р|е|д|и",
	u"|С|к|р|ы|т|а|я |в|с|п|ы|ш|к|а |в|ы|с|т|р|е|л|а",
	u"|М|о|д|и|ф|и|к|а|т|о|р |г|р|о|м|к|о|с|т|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |р|а|з|м|е|р|а |п|р|е|д|м|е|т|а",
	u"|М|о|д|и|ф|и|к|а|т|о|р |н|а|д|ё|ж|н|о|с|т|и",
	u"|Л|е|с|н|о|й |к|а|м|у|ф|л|я|ж",
	u"|Г|о|р|о|д|с|к|о|й |к|а|м|у|ф|л|я|ж",
	u"|П|у|с|т|ы|н|н|ы|й |к|а|м|у|ф|л|я|ж",
	u"|З|и|м|н|и|й |к|а|м|у|ф|л|я|ж",
	u"|М|о|д|и|ф|и|к|а|т|о|р |с|к|р|ы|т|н|о|с|т|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |с|л|ы|ш|и|м|о|с|т|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |о|б|ы|ч|н|о|й |в|и|д|и|м|о|с|т|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |н|о|ч|н|о|й |в|и|д|и|м|о|с|т|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |д|н|е|в|н|о|й |в|и|д|и|м|o|с|т|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |в|и|д|и|м|о|с|т|и |п|р|и |я|р|к|о|м |с|в|е|т|е",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|е|щ|е|р|н|о|й |в|и|д|и|м|о|с|т|и",
	u"|Т|у|н|н|е|л|ь|н|о|е |з|р|е|н|и|е",
	u"|М|а|к|с|и|м|а|л|ь|н|о|е |п|р|о|т|и|в|о|д|е|й|с|т|в|и|е",
	u"|Ч|а|с|т|о|т|а |п|р|о|т|и|в|о|д|е|й|с|т|в|и|я",
	u"|Б|о|н|у|с| |п|о|п|а|д|а|н|и|я",
	u"|Б|о|ну|с |п|р|и|ц|е|л|и|в|а|н|и|я",
	u"|Т|е|м|п|е|р|а|т|у|р|а |о|д|н|о|г|о |в|ы|с|т|р|е|л|а",
	u"|С|к|о|р|о|с|т|ь |о|с|т|ы|в|а|н|и|я",
	u"|П|о|р|о|г |о|с|е|ч|к|и",
	u"|П|о|р|о|г |п|о|в|р|е|ж|д|е|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |т|е|м|п|е|р|а|т|у|р|ы",
	u"|М|о|д|и|ф|и|к|а|т|о|р |о|с|т|ы|в|а|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|о|р|о|г|а |о|с|е|ч|к|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|о|р|о|г|а |п|о|в|р|е|ж|д|е|н|и|я",
	u"|У|р|о|в|е|н|ь |я|д|а",
	u"|М|о|д|и|ф|и|к|а|т|о|р |з|а|г|р|я|з|н|е|н|и|я",
	u"|М|о|д|и|ф|и|к|а|т|о|р |я|д|а",
	u"|У|т|о|л|е|н|и|е |г|о|л|о|д|а",
	u"|У|т|о|л|е|н|и|е |ж|а|ж|д|ы",
	u"|Р|а|з|м|е|р |п|о|р|ц|и|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |м|о|р|а|л|и",
	u"|М|о|д|и|ф|и|к|а|т|о|р |п|о|р|ч|и",
	u"|О|п|т|и|м|а|л|ь|н|а|я |д|а|л|ь|н|о|с|т|ь |л|а|з|е|р|а",
	u"|М|о|д|и|ф|и|к|а|т|о|р |о|т|д|а|ч|и |в |%",
};

// Alternate tooltip text for weapon Advanced Stats. Just different wording, nothing spectacular.
STR16 szUDBAdvStatsExplanationsTooltipText[]=
{
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет значение его точности.\n \nПовышенная точность оружия позволяет\nчаще попадать из него по более удаленным\nцелям.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭтот предмет изменяет точность,\nс которой стрелок совершает ЛЮБОЙ\nвыстрел, на указанное значение.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭтот предмет изменяет точность,\nс которой стрелок совершает ЛЮБОЙ\nвыстрел, на указанный процент.\n \nБольше - лучше.",
	u"\n \nЭтот предмет изменяет точность,\nдающуюся за каждый дополнительный\nуровень прицеливания, на указанное значение.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭтот предмет изменяет точность,\nдающуюся за каждый дополнительный\nуровень прицеливания, на указанный процент.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭтот предмет изменяет число\nдоступных уровней прицеливания.\n \nЧем МЕНЬШЕ это число, тем БОЛЬШИЙ бонус\nдается за каждый уровень. То есть\nМЕНЬШЕЕ число уровней позволяет быстрее\nприцеливаться без потери точности.\n \nМеньше - лучше.",
	u"\n \nЭтот предмет изменяет максимальную\nточность стрелка при использовании огнестрельного\nоружия на указанный процент.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет сложность обращения\nс ним.\n \nНизкая сложность означает, что с оружием\nлегче управляться независимо от уровня\nприцеливания.\n \nЭтот модификатор основан на изначальной\nсложности обращения с оружием, высокой у винтовок\nи тяжелого вооружения и низкой у пистолетов и ПП.\n \nМеньше - лучше.",
	u"\n \nЭтот предмет изменяет вероятность\nпули пролететь дальше максимальной\nдальности выстрела для данного оружия.\n \nВысокий бонус может заставить пулю\nпролететь дальше максимальной дальности\nкак минимум на пару тайлов.\n \nБольше - лучше.",
	u"\n \nЭтот предмет изменяет вероятность\nпопадания по бегущей цели.\n \nБольше - лучше.",
	u"\n \nЭтот предмет изменяет урон от данного\nоружия на указанное значение.\n \nБольше - лучше.",
	u"\n \nЭтот предмет изменяет урон от данного\nоружия ближнего боя на указанное значение.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет максимальную дальность\nвыстрела.\n \nМаксимальная дальность - это расстояние, пролетев которое,\nпуля начнет падать на землю.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет дает возможность оптического\nприближения удаленных целей.\n \nПомните, что сильное увеличение прицела снижает\nточность, если цель находится слишком близко.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет проецирует точку на цели,\nчто облегчает прицеливание.\n \nЭтот эффект работает до данного расстояния,\nзатем начинает уменьшаться и, в конце концов,\nпропадает на значительном расстоянии.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nспособному вести огонь очередями, этот\nпредмет изменяет горизонтальную отдачу\nпри такой стрельбе на указанный процент.\n \nСнижение отдачи позволяет дольше\nудерживать ствол оружия в направлении цели\nво время залпа.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nспособному вести огонь очередями, этот\nпредмет изменяет вертикальную отдачу\nпри такой стрельбе на указанный процент.\n \nСнижение отдачи позволяет дольше\nудерживать ствол оружия в направлении цели\nво время залпа.\n \nМеньше - лучше.",
	u"\n \nЭтот предмет изменяет способность\nстрелка справляться с отдачей оружия\nпри стрельбе очередями.\n \nВысокое значение позволяет уверенно\nконтролировать оружие с сильной отдачей\nдаже персонажам с малым значением силы.\n \nБольше - лучше.",
	u"\n \nЭтот предмет изменяет способность\nстрелка при стрельбе очередями\nудерживать ствол оружия направленным\nна цель.\n \nВысокое значение позволяет попадать\nв цель при стрельбе очередями\nдаже на дальних дистанциях.\n \nБольше - лучше.",
	u"\n \nЭтот предмет изменяет частоту,\nс которой стрелок при стрельбе очередями\nоценивает, сколько ему нужно приложить сил\nдля противодействия отдаче.\n \nБольшая частота означает, что при правильном \nприложении силы очередь в целом будет точнее.\n \nБольше - лучше.",
	u"\n \nЭтот предмет напрямую изменяет\nколичество ОД, доступных персонажу\nв начале каждого хода.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет количество ОД,\nтребуемых для взятия оружия на изготовку.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к любому оружию,\nэтот предмет изменяет количество ОД,\nтребуемых для совершения одной атаки.\n \nОбратите внимание, что для оружия,\nспособного вести огонь очередями,\nэтот модификатор влияет и на этот режим\nстрельбы тоже.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nспособному вести огонь очередями, этот\nпредмет изменяет количество ОД,\nтребуемых для такой стрельбы.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nспособному вести автоматический огонь,\nэтот предмет изменяет количество ОД,\nтребуемых для такой стрельбы.\n \nОбратите внимание, что этот модификатор\nне влияет на стоимость добавления одной\nпули к очереди, а только на начальную стоимость\nочереди.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет количество ОД,\nтребуемых для перезарядки этого оружия.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет количество пуль в\nмагазине, который можно зарядить в это оружие.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет количество пуль,\nвыпускаемых очередью.\n \nЕсли изначально у оружия не было режима\nстрельбы очередью, то после присоединения\nэтого предмета указанный режим появится.\n \nИ наоборот, большое отрицательное значение\nданного параметра может полностью\nвыключить этот режим.\n \nБольше ОБЫЧНО лучше, но одной из\nзадач стрельбы очередью является\nэкономия патронов...",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет будет скрывать вспышку\nвыстрела.\n \nБлагодаря этому враги не смогут обнаружить\nстрелка по вспышке, что особенно важно\nночью.",
	u"\n \nПрисоединенный к оружию, этот предмет\nизменяет расстояние, с которого звук выстрела\nэтого оружия слышен врагами и наемниками.\n \nЕсли этот модификатор опускает\nзначение громкости оружия до 0,\nто оружие считается совершенно бесшумным.\n \nМеньше - лучше.",
	u"\n \nЭтот предмет изменяет размер\nлюбой другой вещи, к которой\nон присоединен.\n \nРазмер вещей важен в новой\nсистеме инвентаря, в которой в слоты\nможно поместить вещи определенных\nразмеров и форм.\n \nУвеличив размер вещи, вы уже не сможете\nпоместить ее в слот, в который\nона раньше спокойно вмещалась.\n \nУменьшив размер вещи, вы сможете\nпоместить ее в слот меньшего размера\nили же поместить больше таких вещей\nв тот же слот.\n \nВ целом, меньше - лучше.",
	u"\n \nПрисоединенный к любому оружию,\nэтот предмет изменяет надежность этого\nоружия.\n \nПри положительном значении состояние оружия\nбудет ухудшаться медленнее, и наоборот.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет значение\nлесного камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться возле\nдеревьев или в высокой траве.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет значение\nгородского камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться на\nасфальте или бетоне.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет значение\nпустынного камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться на\nпеске, гравии или среди пустынной растительности.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет значение\nзимнего камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться на\nснежной поверхности.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет показатель\nскрытности владельца, что влияет на возможность\nврагов УСЛЫШАТЬ его передвижение в режиме\nскрытности.\n \nЭтот модификатор меняет НЕ видимость\nвладельца, а лишь производимый им шум.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет уровень слуха\nвладельца на указанный процент.\n \nПри положительном значении владелец\nсможет услышать шум с более дальних\nрасстояний, и наоборот.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет уровень зрения\nвладельца на указанный процент.\n \nЭтот модификатор работает для всех\nусловий.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет уровень зрения\nвладельца на указанный процент.\n \nЭтот модификатор работает для ночных\nусловий.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет уровень зрения\nвладельца на указанный процент.\n \nЭтот модификатор работает для условий,\nкогда освещенность средняя или выше.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет уровень зрения\nвладельца на указанный процент.\n \nЭтот модификатор работает для условий,\nкогда освещенность очень высока, например\nпри использовании осветителя или в полдень.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет уровень зрения\nвладельца на указанный процент.\n \nЭтот модификатор работает только в темноте\nи только под землей.\n \nБольше - лучше.",
	u"\n \nНадевание этой вещи или прикрепление\nее к носимой вещи изменяет поле зрения\nвладельца.\n \nБольшее значение означает более выраженный\nэффект туннельного зрения.\n \nМеньше - лучше.",
	u"\n \nСпособность стрелка справляться с\nотдачей при стрельбе очередями или автоматической\nстрельбе.\n \nБольше - лучше.",
	u"\n \nСпособность стрелка чаще оценивать,\nсколько ему нужно приложить сил\nдля противодействия отдаче.\n \nБольшая частота означает, что при правильном\nприложении силы очередь в целом будет точнее.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет шанс попадания из\nэтого оружия.\n \nПри условии точного прицеливания\nповышенный шанс позволяет чаще попадать\nиз оружия.\n \nБольше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nэтот предмет изменяет бонус прицеливания для\nэтого оружия.\n \nПри условии точного прицеливания\nэтот бонус позволяет чаще попадать из\nоружия на дальних дистанциях.\n \nБольше - лучше.",
	u"\n \nОдиночный выстрел повышает температуру\nна это значение.\n \nРазличные типы боеприпасов и навесок\nвлияют на это значение.\n \nМеньше - лучше.",
	u"\n \nКаждый ход температура снижается\nна это значение.\n \nБольше - лучше.",
	u"\n \nЕсли температура выше этого значения,\nто оружие будет давать осечки чаще.\n \nБольше - лучше.",
	u"\n \nЕсли температура предмета выше этого\nзначения, то его состояние будет ухудшаться\nбыстрее.\n \nБольше - лучше.",
	u"\n \nОдиночный выстрел из оружия будет\nповышать температуру на этот процент.\n \nМеньше - лучше. ",
	u"\n \nСкорость остывания оружия изменяется\nна этот процент.\n \nБольше - лучше.",
	u"\n \nПорог осечки для оружия изменяется\nна этот процент.\n \nБольше - лучше.",
	u"\n \nПорог повреждения оружия изменяется\nна этот процент.\n \nБольше - лучше.",
	u"\n \nОпределяет, какой процент от нанесенного\nурона будет ядовитым.\n \nЭффективность определяется степенью защиты\nили поглощения яда у врага.",
	u"\n \nОдиночный выстрел загрязняет оружие\nна это значение.\n \nРазличные типы боеприпасов и навесок\nвлияют на это значение.\n \nМеньше - лучше.",
	u"\n \nПри употреблении продукта\nорганизм получает указанное количество яда.\n \nМеньше - лучше.",
	u"\n \nКоличество энергии в килокалориях.\n \nБольше - лучше.",
	u"\n \nОбъем воды в литрах.\n \nБольше - лучше.",
	u"\n \nОпределяет, какой процент\nбудет съеден за раз.\n \nМеньше - лучше.",
	u"\n \nМораль изменяется на это значение.\n \nБольше - лучше.",
	u"\n \nПища портится со временем.\nЕсли она на 50% покрыта плесенью,\nто она становится ядовитой.\nЭтот модификатор определяет, с какой\nскоростью будет портиться еда.\n \nМеньше - лучше.",
	u"\n \nПрисоединенный к огнестрельному оружию,\nспособному вести огонь очередями, этот\nпредмет изменяет отдачу оружия на\nуказанный процент.\n \nСнижение отдачи позволяет дольше\nудерживать ствол оружия в направлении цели\nво время залпа.\n \nМеньше - лучше.",
};

STR16 szUDBAdvStatsExplanationsTooltipTextForWeapons[]=
{
	u"\n \nТочность этого оружия изменена\nбоеприпасами, навеской или внутренними\nсвойствами.\n \nПовышенная точность оружия позволяет\nчаще попадать из него по более удаленным\nцелям.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭто оружие изменяет точность,\nс которой стрелок совершает ЛЮБОЙ\nвыстрел, на указанное значение.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭто оружие изменяет точность,\nс которой стрелок совершает ЛЮБОЙ\nвыстрел, на указанный процент.\n \nБольше - лучше.",
	u"\n \nЭто оружие изменяет точность,\nдающуюся за каждый дополнительный\nуровень прицеливания, на указанное значение.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЭто оружие изменяет точность,\nдающуюся за каждый дополнительный\nуровень прицеливания, на указанный процент.\n \nДиапазон: -100..+100.\nБольше - лучше.",
	u"\n \nЧисло доступных уровней прицеливания\n для этого оружия изменено боеприпасами,\nнавеской или внутренними свойствами.\n \nЧем МЕНЬШЕ это число, тем БОЛЬШИЙ бонус\nдается за каждый уровень. То есть\nМЕНЬШЕЕ число уровней позволяет быстрее\nприцеливаться без потери точности.\n \nМеньше - лучше.",
	u"\n \nЭто оружие изменяет максимальную\nточность стрелка на указанный процент.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия или его\nвнутренние свойства изменяют сложность\nобращения с ним.\n \nНизкая сложность означает, что с оружием\nлегче управляться независимо от уровня\nприцеливания.\n \nЭтот модификатор основан на изначальной\nсложности обращения с оружием, высокой у винтовок\nитяжелого вооружения и низкой у пистолетов и ПП.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия или его\nвнутренние свойства изменили вероятность\nпули пролететь дальше максимальной\nдальности выстрела для данного оружия.\n \nВысокий бонус может увеличить максимальную\nдальность как минимум на пару тайлов.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия или его\nвнутренние свойства изменили вероятность\nпопадания по бегущей цели.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили урон от данного\nоружия на указанное значение.\n \nБольше - лучше.",
	u"\n \nНавеска или внутренние свойства данного\nоружия ближнего боя изменили урон\nна указанное значение.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили максимальную дальность выстрела.\n \nМаксимальная дальность - это расстояние, пролетев которое,\n пуля начнет падать на землю.\n \nБольше - лучше.",
	u"\n \nЭто оружие оборудовано оптическим\nприцелом, что позволяет уверенно поражать\nудаленные цели.\n \nПомните, что сильное увеличение прицела снижает\nточность, если цель находится слишком близко.\n \nБольше - лучше.",
	u"\n \nЭто оружие оборудовано устройством,\nкоторое проецирует точку на цели,\nчто облегчает прицеливание.\n \nЭтот эффект работает до данного расстояния,\nзатем начинает уменьшаться и, в конце концов,\nпропадает на значительном расстоянии.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили силу горизонтальной отдачи.\n \nСнижение отдачи позволяет дольше\nудерживать ствол оружия в направлении цели\nво время залпа.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили силу вертикальной отдачи.\n \nСнижение отдачи позволяет дольше\nудерживать ствол оружия в направлении цели\nво время залпа.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия или его\nвнутренние свойства изменяют способность\nстрелка справляться с отдачей\nпри стрельбе очередями.\n \nВысокое значение позволяет уверенно\nконтролировать оружие с сильной отдачей\nдаже персонажам с малым значением силы.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия или его\nвнутренние свойства изменяют способность\nстрелка при стрельбе очередями\nудерживать ствол оружия направленным\nна цель.\n \nВысокое значение позволяет попадать\nв цель при стрельбе очередями\nдаже на дальних дистанциях.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия или его\nвнутренние свойства изменяют частоту,\nс которой стрелок при стрельбе очередями\nоценивает, сколько ему нужно приложить сил\nдля противодействия отдаче.\n \nБольшая частота означает, что при правильном \nприложении силы очередь в целом будет точнее.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит количество ОД,\nдоступных его владельцу на начало\nкаждого хода.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили стоимость ОД, требуемых для\nвзятия оружия на изготовку.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили стоимость ОД, требуемых для\nсовершения одной атаки.\n \nОбратите внимание, что для оружия,\nспособного вести огонь очередями,\nэтот модификатор влияет и на эти режимы\nстрельбы тоже.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили стоимость ОД, требуемых для\nстрельбы очередями.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили стоимость ОД, требуемых для\nавтоматической стрельбы.\n \nОбратите внимание, что этот модификатор\nне влияет на стоимость добавления одной\nпули к очереди, а только на начальную стоимость\nочереди.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили стоимость ОД, требуемых для\nперезарядки оружия.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили количество пуль в\nмагазине, который можно зарядить в это оружие.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили количество пуль,\nвыпускаемых очередью.\n \nЕсли изначально у оружия не было режима\nстрельбы очередью, то после присоединения\nэтого предмета указанный режим появится.\n \nИ наоборот, большое отрицательное значение\nданного параметра может полностью\nвыключить этот режим.\n \nБольше ОБЫЧНО лучше, но одной из\nзадач стрельбы очередью является\nэкономия патронов...",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nскрывают вспышку\nвыстрела.\n \nБлагодаря этому враги не смогут обнаружить\nстрелка по вспышке, что особенно важно\nночью.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили расстояние, с которого звук выстрела\nэтого оружия слышен врагами и наемниками.\n \nЕсли этот модификатор опускает\nзначение громкости оружия до 0,\nто оружие считается совершенно бесшумным.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили размер\nэтого оружия.\n \nРазмер вещей важен в новой\nсистеме инвентаря, в которой в слоты\nможно поместить вещи определенных\nразмеров и форм.\n \nУвеличив размер вещи, вы уже не сможете\nпоместить ее в слот, в который\nона раньше помещалась.\n \nУменьшив размер вещи, вы сможете\nпоместить ее в слот меньшего размера\nили же поместить больше таких вещей\nв тот же слот.\n \nВ целом, меньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили надежность этого оружия.\n \nПри положительном значении состояние оружия\nбудет ухудшаться медленнее, и наоборот.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит значение\nлесного камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться возле\nдеревьев или в высокой траве.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит значение\nгородского камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться на\nасфальте или бетоне.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит значение\nпустынного камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться на\nпеске, гравии или среди пустынной растительности.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит значение\nзимнего камуфляжа владельца.\n \nЧтобы этот камуфляж сработал,\nвладельцу необходимо находиться на\nснежной поверхности.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит показатель\nскрытности владельца, что влияет на возможность\nврагов УСЛЫШАТЬ его передвижение в режиме\nскрытности.\n \nЭтот модификатор меняет НЕ видимость\nвладельца, а лишь производимый им шум.\n \nБольше - лучше.",
	u"\n \nЕсли это оружие держать в руках,\nто оно изменит уровень слуха\nвладельца на указанный процент.\n \nПри положительном значении владелец\nсможет услышать шум с более дальних\nрасстояний, и наоборот.\n \nБольше - лучше.",
	u"\n \nЕсли взять это оружие на изготовку, оно изменит\nуровень зрения его владельца на\nуказанный процент благодаря навеске\nили внутренним свойствам оружия.\n \nЭтот модификатор работает для всех\nусловий.\n \nБольше - лучше.",
	u"\n \nЕсли взять это оружие на изготовку, оно изменит\nуровень зрения его владельца на\nуказанный процент благодаря навеске\nили внутренним свойствам оружия.\n \nЭтот модификатор работает для ночных\nусловий.\n \nБольше - лучше.",
	u"\n \nЕсли взять это оружие на изготовку, оно изменит\nуровень зрения его владельца на\nуказанный процент благодаря навеске\nили внутренним свойствам оружия.\n \nЭтот модификатор работает для условий,\nкогда освещенность средняя или выше.\n \nБольше - лучше.",
	u"\n \nЕсли взять это оружие на изготовку, оно изменит\nуровень зрения его владельца на\nуказанный процент благодаря навеске\nили внутренним свойствам оружия.\n \nЭтот модификатор работает для условий,\nкогда освещенность очень высока, например\nпри использовании осветителя или в полдень.\n \nБольше - лучше.",
	u"\n \nЕсли взять это оружие на изготовку, оно изменит\nуровень зрения его владельца на\nуказанный процент благодаря навеске\nили внутренним свойствам оружия.\n \nЭтот модификатор работает только в темноте\nи только под землей.\n \nБольше - лучше.",
	u"\n \nЕсли взять это оружие на изготовку,\nоно изменит поле зрения владельца.\n \nБольшее значение означает более выраженный\nэффект туннельного зрения.\n \nМеньше - лучше.",
	u"\n \nСпособность стрелка справляться с\nотдачей при стрельбе очередями или автоматической\nстрельбе.\n \nБольше - лучше.",
	u"\n \nСпособность стрелка чаще оценивать\nсколько ему нужно приложить сил\nдля противодействия отдаче.\n \nМеньшая частота означает, что при правильном\nприложении силы очередь в целом будет точнее.\n \nМеньше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили шанс попадания из\nэтого оружия.\n \nПри условии точного прицеливания\nповышенный шанс позволяет чаще попадать\nиз оружия.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили бонус прицеливания для\nэтого оружия.\n \nПри условии точного прицеливания\nэтот бонус позволяет чаще попадать из\nоружия на дальних дистанциях.\n \nБольше - лучше.",
	u"\n \nОдиночный выстрел повышает температуру\nна это значение.\n \nРазличные типы боеприпасов\nвлияют на это значение.\n \nМеньше - лучше.",
	u"\n \nКаждый ход температура снижается\nна это значение.\n \nБольше - лучше.",
	u"\n \nЕсли температура выше этого значения,\nто оружие будет давать осечки чаще.\n \nБольше - лучше.",
	u"\n \nЕсли температура предмета выше этого\nзначения, то его состояние будет ухудшаться\nбыстрее.\n \nБольше - лучше.",
	u"\n \nНавеска этого оружия, боеприпасы\nк нему или его внутренние свойства\nизменили отдачу оружия на\nуказанный процент.\n \nСнижение отдачи позволяет дольше\nудерживать ствол оружия в направлении цели\nво время залпа.\n \nМеньше - лучше.",
};

// HEADROCK HAM 4: Text for the new CTH indicator.
STR16 gzNCTHlabels[]=
{
	u"ОДИНОЧНЫЙ",	//SINGLE
	u"ОД",
};
//////////////////////////////////////////////////////
// HEADROCK HAM 4: End new UDB texts and tooltips
//////////////////////////////////////////////////////

// HEADROCK HAM 5: Screen messages for sector inventory sorting reports.
STR16 gzMapInventorySortingMessage[] =
{
	u"В квадрате  %c%d завершена сборка аммуниции в ящики.",
	u"С предметов в квадрате %c%d снята вся навеска.",
	u"В квадрате %c%d всё оружие разряжено.",
	u"В квадрате %c%d все вещи сгруппированы и объединены.",
};

STR16 gzMapInventoryFilterOptions[] =
{
	u"Показать всё",
	u"Оружие",
	u"Патроны",
	u"Взрывчатка",
	u"Холодное оружие",
	u"Броня",
	u"Разгруз. системы",
	u"Наборы",
	u"Прочие предметы",
	u"Скрыть всё",
};

// Flugente: Temperature-based text similar to HAM 4's condition-based text.
STR16 gTemperatureDesc[] =
{
	u"Температура ",
	u"очень низкая",
	u"низкая",
	u"умеренная",
	u"высокая",
	u"очень высокая",
	u"опасная",
	u"КРИТИЧЕСКАЯ",
	u"ФАТАЛЬНАЯ",
	u"неизвестна",
	u"."
};

// Flugente: food condition texts
STR16 gFoodDesc[] =
{
	u"Пища ",
	u"свежая",
	u"хорошая",
	u"нормальная",
	u"несвежая",
	u"порченная",
	u"подгнившая",
	u"."
};

CHAR16* ranks[] = 
{	u"",			//ExpLevel 0
	u"Рядовой ",		//ExpLevel 1
	u"Ефрейтор ",		//ExpLevel 2
	u"Мл. сержант ",		//ExpLevel 3
	u"Сержант ",		//ExpLevel 4
	u"Лейтенант ",		//ExpLevel 5
	u"Капитан ",		//ExpLevel 6
	u"Майор ",		//ExpLevel 7
	u"Подполк. ",		//ExpLevel 8
	u"Полковник ",		//ExpLevel 9
	u"Генерал "		//ExpLevel 10
};


STR16	gzNewLaptopMessages[]=
{
	u"Спрашивайте о нашем специальном предложении!",
	u"Временно недоступно",
	u"Ознакомительная игра 'Jagged Alliance 2: Цена Свободы' содержит только первые 6 карт секторов. Финальная версия игры будет включать в себя гораздо больше возможностей (полная информация содержится в приложенном файле Readme.txt).",
};

STR16	zNewTacticalMessages[]=
{
	//L"Расстояние до цели: %d ед., Освещенность: %d/%d",
	u"Передатчик подключен к вашему ноутбуку.",
	u"Вы не можете нанять %s",
	u"Предложение действует ограниченное время и покрывает стоимость найма на всю миссию, плюс вы так же получите оборудование, перечисленное ниже.",
	u"Наемник %s - наше невероятное суперпредложение 'одна плата за все'. Вы также бесплатно получите его персональную экипировку.",
	u"Гонорар",
	u"В секторе кто-то есть...",
	//L"Дальнобойность оружия: %d ед., Шанс попасть: %d%%",
	u"Показать укрытия",
	u"Линия прицела",
	u"Новые наемники не могут высадиться здесь.",
	u"Так как ваш ноутбук лишился антенны, то вы не сможете нанять новых наемников. Возможно, сейчас вам стоит загрузить одну из сохраненных игр, или начать игру заново!",
	u"%s слышит металлический хруст под телом Джерри. Кажется, это чмо сломало антенну вашего ноутбука.",  //the %s is the name of a merc.
	u"После прочтения записей, оставленных помощником командира Морриса, %s видит, что не все еще потеряно. В записке содержатся координаты городов Арулько для запуска по ним ракет. Кроме того, там также указаны координаты самой ракетной базы.",
	u"Изучив панель управления, %s понимает, что координаты цели можно изменить, и тогда ракета уничтожит эту базу.  %s не собирается умирать, а значит нужно быстрее отсюда выбираться. Похоже, что самый быстрый способ это лифт...",
	u"В начале игры вы выбрали сохранение лишь в \"мирное время\" и теперь не можете записываться во время боя.",
	u"(Нельзя сохраняться во время боя)",
	u"Текущая кампания длиннее 30 символов.",
	u"Текущая кампания не найдена.",
	u"Кампания: По умолчанию ( %S )",
	u"Кампания: %S",
	u"Вы выбрали кампанию %S. Эта кампания является модификацией оригинальной кампании Unfinished Business. Вы уверены, что хотите играть кампанию %S?",
	u"Чтобы воспользоваться редактором, смените кампанию по умолчанию на другую.",
	// anv: extra iron man modes
	u"This is a SOFT IRON MAN game and you cannot save during turn-based combat.",	// TODO.Translate	
	u"This is an EXTREME IRON MAN game and you can only save once per day, at %02d:00.",	// TODO.Translate
};

// The_bob : pocket popup text defs	
STR16	gszPocketPopupText[]=
{
	u"Гранатомёты",	// POCKET_POPUP_GRENADE_LAUNCHERS,
	u"Ракетницы",	// POCKET_POPUP_ROCKET_LAUNCHERS
	u"Холодное и метательное оружие",	// POCKET_POPUP_MEELE_AND_THROWN
	u"- нет подходящих патронов -",	//POCKET_POPUP_NO_AMMO
	u"- нет оружия в инвентаре -",	//POCKET_POPUP_NO_GUNS
	u"ещё...",		//POCKET_POPUP_MOAR
};

// Flugente: externalised texts for some features
STR16	szCovertTextStr[]=
{
	u"%s одет в камуфляж!",
	u"%s несет рюкзак!",
	u"%s несет труп!",
	u"%s: %s выглядит подозрительно!",
	u"%s: %s - это военное оборудование!",
	u"%s несет слишком много оружия!",
	u"%s: %s слишком круто для солдата %s!",
	u"%s: Слишком много навески на %s!",
	u"%s занимается подозрительной деятельностью!",
	u"%s не выглядит как гражданский!",
	u"%s имеет кровотечение!",
	u"%s пьян и ведет себя не как солдат!",
	u"При ближайшем рассмотрении, маскировка %s не выдерживает проверки!",
	u"%s не должен находиться здесь!",
	u"%s не должен находиться здесь в данное время!",
	u"%s был замечен около свежего трупа!",
	u"%s имеет нестандартную экипировку!",
	u"%s целится в %s!",
	u"%s сумел разоблачить маскировку %s!",
	u"В Items.xml нет предметов одежды!",
	u"Не работает со старой системой (OAS)!",
	u"Недостаточно ОД!",
	u"Обнаружена неверная палитра!",
	u"Вам необходим навык шпиона для этого!",
	u"Не найдена униформа!",
	u"%s переоделся в гражданского.",
	u"%s переоделся в солдата.",
	u"%s носит униформу неправильного образца!",
	u"Требовать сдачи в плен, будучи переодетым, было не очень осмотрительно...",
	u"%s был разоблачен!",
	u"%s: маскировка выглядит нормально...",
	u"%s: маскировка не выдержит проверки.",
	u"%s был пойман на краже!",
	u"%s пытался залезть в инвентарь %s.",
	u"An elite soldier did not recognize %s!",	// TODO.Translate
	u"A officer knew %s was unfamiliar!",
};

STR16	szCorpseTextStr[]=
{
	u"Предмета 'голова' не найдено в Items.xml!",
	u"Тело невозможно обезглавить!",
	u"Мясных изделий не найдено в Items.xml!",
	u"Ты больной! Тебе лечиться надо! Действие невозможно.",
	u"Снимать с тела нечего!",
	u"%s не может снять одежду с этого трупа!",
	u"Это тело невозможно забрать с собой!", //This corpse cannot be taken!
	u"Освободите руки, чтобы тянуть тело!", //No free hand to carry corpse
	u"Предметов тела не найдено в Items.xml!", //No corpse item found in Items.xml
	u"Неверный ID тела!", //Invalid corpse ID
};

STR16	szFoodTextStr[]=
{
	u"%s не хочет есть %s",
	u"%s не хочет пить %s",
	u"%s ест %s",
	u"%s пьёт %s",
	u"%s ослабел от переедания!",
	u"%s ослабел от голода!",
	u"%s потерял здоровье от переедания!",
	u"%s потерял здоровье от голода!",
	u"%s ослабел от того, что выпил слишком много воды!",
	u"%s ослабел от жажды!",
	u"%s потерял здоровье от того, что выпил слишком много воды!",
	u"%s потерял здоровье от жажды!",
	u"Наполнение фляжек в секторе невозможно, Система Еды отключена!"
};


STR16	szPrisonerTextStr[]=
{
	u"%d офицеров, %d элитных солдат, %d рядовых и %d полицейских были допрошены.",
	u"%d пленных заплатили выкуп.",
	u"%d пленных выдали расположение отрядов армии.",
	u"%d офицеров, %d элитных солдат, %d рядовых и %d полицейских решили присоединиться к нам.",
	u"Пленные устроили бунт в %s!",
	u"%d пленные были отправлены в %s!",
	u"Пленные были отпущены!",
	u"Армия контролирует тюрьму %s, все пленные были освобождены!",
	u"Противник отказывается сдаться!",
	u"Противник отказывается взять вас в плен - они предпочли бы видеть вас мертвыми!",
	u"Этот режим отключен в настройках.",
	u"%s освободил %s!",
	u"A prisoner revealed the location of a high-ranking army officer in %s!",	// TODO.Translate
};

STR16	szMTATextStr[]=	
{
	u"ничего",
	u"укрепление строится",
	u"укрепление убирается",
	u"наполнение мешков",
	u"%s был вынужден прекратить %s.",
	u"Выбранное укрепление не может быть построено в этом секторе",
};

STR16	szInventoryArmTextStr[]= 
{
	u"Взорвать (%d ОД)",
	u"Взорвать",
	u"Активировать (%d ОД)",
	u"Активировать",
	u"Обезвредить (%d ОД)",
	u"Обезвредить",
};


STR16		szBackgroundText_Flags[]=
{
	u" может употреблять наркотики из инвентаря\n",
	u" вне зависимости от других особенностей биографии\n",
	u" +1 уровень в подземных секторах\n",
	u" может красть предметы\n",

	u" +1 уровень ловушек при установке мин\n",
	u" разлагает других наемников\n",
	u" только женский",							// won't show up, text exists for compatibility reasons
	u" только мужской",								// won't show up, text exists for compatibility reasons

	u" huge loyality penalty in all towns if we die\n",		// TODO.Translate
};


STR16	szBackgroundText_Value[]=
{
	u" %s%d%% ОД в холодных секторах\n",
	u" %s%d%% ОД в пустынных секторах\n",	
	u" %s%d%% ОД в болотных секторах\n",
	u" %s%d%% ОД в городских секторах\n",
	u" %s%d%% ОД в речных секторах\n",
	u" %s%d%% ОД в тропических секторах\n",
	u" %s%d%% ОД в секторах на побережье\n",
	u" %s%d%% ОД в горных секторах\n",

	u" %s%d%% подвижность\n",
	u" %s%d%% ловкость\n",
	u" %s%d%% сила\n",
	u" %s%d%% лидерство\n",
	u" %s%d%% меткость\n",
	u" %s%d%% маханика\n",	
	u" %s%d%% взрывчатка\n",
	u" %s%d%% медицина\n",
	u" %s%d%% мудрость\n",

	u" %s%d%% ОД на крышах\n",
	u" %s%d%% ОД для плавания\n",
	u" %s%d%% ОД для строительства укреплений\n",
	u" %s%d%% ОД для стрельбы из минометов\n",
	u" %s%d%% ОД для доступа к инвентарю\n",
	u" смотрит в разных направлениях при высадке\n %s%d%% APs после высадки\n",
	u" %s%d%% ОД на первом ходу при штурме сектора\n",
		
	u" %s%d%% скорость движения пешком\n",
	u" %s%d%% скорость движения на машине\n",
	u" %s%d%% скорость движения на воздушном транспорте\n",
	u" %s%d%% скорость движения на водном транспорте\n",

	u" %s%d%% сопротивление яду\n",
	u" %s%d%% сопротивление страху\n",
	u" %s%d%% сопротивление подавлению\n",
	u" %s%d%% физическое сопротивление\n",
	u" %s%d%% сопротивление алкогол.\n",
	u" %s%d%% disease resistance\n",	// TODO.Translate


	u" %s%d%% эффективность ведения допроса\n",
	u" %s%d%% эффективность тюремной охраны\n",
	u" %s%d%% лучше цены при торговле оружием и патронами\n",
	u" %s%d%% лучшие цены при торговле броней, разгрузками, ножами, наборам и др.\n",
	u" %s%d%% к силе капитуляции при ведении переговоров\n",
	u" %s%d%% быстрее бег\n",
	u" %s%d%% скорость перевязки\n",
	u" питье восстанавливает %s%d%% энергии\n",
	u" %s%d%% сила для переноски вещей\n",
	u" %s%d%% потребление еды\n",
	u" %s%d%% потребление воды\n",
	u" %s%d потребность в сне\n",
	u" %s%d%% урон от ножей\n",	
	u" %s%d%% точность атаки ножами\n",
	u" %s%d%% эффективность камуфляжа\n",
	u" %s%d%% скрытность\n",
	u" %s%d%% макс. CTH\n",
	u" %s%d дальность слуха ночью\n",
	u" %s%d дальность слуха днем\n",
	u" %s%d эффективность при разминировании ловушек\n",

	u" %s%d%% эффективность дружеского обращения\n",
	u" %s%d%% эффективность прямого обращении\n",
	u" %s%d%% эффективность угроз\n",
	u" %s%d%% эффективность найма\n",

	u" %s%d%% CTH с вышибными зарядами\n",
	u" %s%d%% CTH с оружием против животных\n",
	u" %s%d%% стоимость страховки\n",
	u" %s%d%% эффективность наблюдателя в снайперской паре\n",

	u" %s%d%% effectiveness at diagnosing diseases\n",	// TODO.Translate
	u" %s%d%% effectiveness at treating population against diseases\n",

	u" dislikes some other backgrounds",	// TODO.Translate
};

STR16		szBackgroundTitleText[] =	
{
	u"I.M.P. Биография",
};

// Flugente: personality
STR16		szPersonalityTitleText[] =
{
	u"I.M.P. Предубеждения",
};

STR16		szPersonalityDisplayText[]=
{
	u"Вы выглядите",
	u"и ваша внешность",
	u"важно для вас.",
	u"У вас есть",
	u"и беспокоитесь",
	u"об этом.",
	u"Вы",
	u"и ненавидите всех",
	u".",
	u"расист по отношению к не-",
	u"людям.",
};

// texts showing up when hovering over the box, used to explain what a selection does. Do not use more than 200 characters!
STR16		szPersonalityHelpText[]=
{
	u"Как вы выглядите?",
	u"Насколько для вас важен внешний вид других?",
	u"Ваша манера поведения?",
	u"Насколько для вас важна манера поведения других?",
	u"Ваша национальность?",
	u"Какая национальность вам неприятна?",
	u"Насколько вам неприятна эта национальность?",
	u"насколько вы расист?",
	u"Ваша раса? Вы будете\nотноситься плохо к другим расам.",
	u"Насколько вы сексист по отношению к другим полам?",
};

STR16		szRaceText[]=
{
	u"белый",
	u"черный",
	u"азиат",
	u"эскимос",
	u"испанец",
};

STR16		szAppearanceText[]=
{
	u"средний",
	u"уродливый",
	u"невзрачный",
	u"привлекательный",
	u"как ребенок",
};

STR16		szRefinementText[]=
{
	u"обычное поведение",
	u"хамское поведение",
	u"снобское поведение",
};

STR16		szRefinementTextTypes[] =	// TODO.Translate
{
	u"normal people",
	u"slobs",
	u"snobs",
};


STR16		szNationalityText[]=
{
	u"Американец",		// 0
	u"Араб",
	u"Австралиец",
	u"Британец",
	u"Канадец",
	u"Кубинец",			// 5
	u"Датчанин",
	u"Француз",
	u"Русский",
	u"Нигериец",
	u"Швейцарец",			// 10
	u"Ямаец",
	u"Поляк",
	u"Китаец",
	u"Ирладец",
	u"Южноафриканец",	// 15
	u"Венгр",
	u"Шотландец",
	u"Арулькец",
	u"Немец",
	u"Африканец",			// 20
	u"Итальянец",
	u"Голландец",
	u"Румын",
	u"Метавирец",

	// newly added from here on
	u"Грек",			// 25
	u"Эстонец",
	u"Венесуэлец",
	u"Японец",
	u"Турок",
	u"Индиец",			// 30
	u"Мексиканец",
	u"Норвежец",
	u"Испанец",
	u"Бразилец",
	u"Финн",			// 35
	u"Иранец",
	u"Израильтянин",
	u"Болгарин",
	u"Швед",
	u"Иракец",			// 40
	u"Сириец",
	u"Бельгиец",
	u"Португалец",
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
	u"нормально относится к другим национальностям.",		// used in personnel.cpp
	u"неизвестно",		// used in IMP generation
};

STR16		szCareLevelText[]=
{
	u"не",
	u"немного",
	u"очень",
};

STR16		szRacistText[]=
{
	u"не",
	u"немного",
	u"очень",
};

STR16		szSexistText[]=
{
	u"не сексист",
	u"сексист",
	u"убежденный сексист",
	u"джентльмен",
};

// Flugente: power pack texts
STR16 gPowerPackDesc[] =
{
	u"Батарейки: ",
	u"заряжены",
	u"хороший заряд",
	u"половина заряда",
	u"низкий заряд",
	u"разряжены",
	u"."
};

// WANNE: Special characters like % or someting else should go here
// We can't put them directly in the CPP code files, because they need special encoding (UTF8) for some languages (e.g: Chinese)
STR16 sSpecialCharacters[] =
{
	u"%",		// Percentage character
};

STR16	szSoldierClassName[]=
{
	u"Наемник",
	u"Ополченец",
	u"Рядовой ополченец",
	u"Элитный ополченец",

	u"Гражданский",

	u"Полицейский",
	u"Солдат",
	u"Спецназ",
	u"Танк",

	u"Тварь",
	u"Зомби",
};

STR16	szCampaignHistoryWebSite[]=
{
	u"Пресс-служба (%s)",
	u"Министерство распространения информации (%s)",
	u"Революционное движение (%s)",
	u"The Times International",
	u"International Times",
	u"R.I.S. (Служба информационной разведки)",

	u"Информация от %s",
	u"Мы - нейтральный источник информации. Мы собираем различные новостные статьи от %s. Мы не оцениваем эти источники - мы просто публикуем их, так что вы сами можете составить свое мнение. Мы публикуем статьи из раличных источников, среди них ",
	
	u"Сводка",
	u"Отчеты",
	u"Новости",
	u"О нас",
};

STR16	szCampaignHistoryDetail[]=
{
	u"%s, %s %s %s in %s.",

	u"повстанцы",
	u"армия",

	u"атакован",
	u"попал в засаду",
	u"высадился",

	u"Атака осуществлена с %s.",
	u"%s подкрепления пришли с %s.",
	u"Атакованы с %s, %s получили подкрепления с %s.",
	u"севера",
	u"востока",
	u"юга",
	u"запада",
	u"и",
	u"неизвестно",

	u"Здания в секторе получили повреждения.",
	u"Во время боя здания в секторе получили повреждения, %d гражданских были убиты и %d ранены.",
	u"Во время атаки %s и %s вызвали подкрепления.",
	u"Во время атаки %s вызвали подкрепления.",
	u"Очевидцы отмечают использование химического оружия обеими сторонами.",
	u"Химическое оружие было использовано %s.",
	u"В результате серьезной эскалации конфликта отмечается использование танков обеими сторонами.",
	u"%d танков было использовано %s, %d было уничтожено в ожесточенном бою.",
	u"Обе стороны утверждают, что использовали снайперов.",
	u"По непроверенным данным, в столкновении участвовало %s снайперов.",
	u"Этот сектор имеет большое стратегическое значение, поскольку в нем расположена одна из батарей ПВО, которыми располагает армия %s. Аэрофотосьемка показывает, что центр управления получил серьезные повреждения. В результате воздушное пространство над %s некоторое время будет незащищенным.",
	u"Ситуация становится все более запутанной, так как, судя по всему, разногласия между повстанцами достигли серьезного уровня. У нас есть подтверждение, что между повстанцами и иностранными наемниками произошел бой.",
	u"Положение правительственных войск оказалось более шатким, чем представлялось ранее. Есть свидетельства раскола и стрельбы между армейскими подразделениями.",
};

STR16	szCampaignHistoryTimeString[]=
{
	u"Глубокой ночью",		// 23 - 3
	u"На рассвете",					// 3 - 6
	u"Рано утром",	// 6 - 8
	u"В утренние часы",	// 8 - 11
	u"В полдень",					// 11 - 14
	u"После полудня",		// 14 - 18
	u"Вечером",			// 18 - 21
	u"Ночью",		// 21 - 23
};

STR16	szCampaignHistoryMoneyTypeString[]=
{
	u"Начальные финансы",
	u"Доход от шахт",
	u"Торговля",
	u"Другие источники",
};

STR16	szCampaignHistoryConsumptionTypeString[]=
{
	u"Патроны",
	u"Взрывчатка",
	u"Еда",
	u"Медикаменты",
	u"Обслуживание",
};

STR16	szCampaignHistoryResultString[]=
{
	u"Армейские силы были уничтожены без особого сопротивления.",

	u"Повстанцы легко сокрушили противника, нанеся тяжелый урон.",	
	u"Повстанцы без особых усилий нанесли противнику тяжелый урон и захватили несколько пленных.",
	
	u"Повстанцы сумели победить противника в результате тяжелого боя. Армия понесла потери.",
	u"Повстанцы понесли потери, но смогли нанести поражение правительственным войскам. По непроверенным данным, несколько солдат могли попасть в плен.",
	u"Повстанцы сумели нанести поражение правительственным войскам, но из-за высоких потерь эта победа может оказаться пирровой. Неизвестно, сумеют ли они удержать завоеванные позиции под непрерывными атаками противника.",
	
	u"Численное превосходство армии принесло свои плоды. Повстанцы не имели ни единого шанса и вынуждены были отступить, чтобы избежать гибели или плена.",	
	u"Несмотря на численное превосходство повстанцев в этом секторе, армия легко разделалась с ними.",
	
	u"Повстанцы не были готовы противостоять правительственным войскам, которые превосходили их в численности и вооружении, и были разбиты армией с легкостью.",	
	u"Несмотря на то, что на стороне повстанцев было численное преимущество, армия оказалась лучше вооружена. Повстанцы потерпели поражение",

	u"В результате ожесточенного боя обе стороны понесли существенные потери, но в итоге сказалось численное преимущество армии. Повстанцы были разгромлены. Возможно, часть из них сумела выжить, но в настоящий момент мы не можем проверить эту информацию.",	
	u"В произошедшей интенсивной перестрелке сказалась лучшая подготовка армии, и повстанцы были вынуждены отступить.",
	u"Ни одна из сторон не собиралась уступать. Несмотря на то, что армия устранила угрозу восстания в районе, понесенные потери означают, что армейское подразделение существует только формально. Однако, если армия может позволить себе воевать с таким уровнем потерь, повстанцы очень скоро физически закончатся.",
};

STR16	szCampaignHistoryImportanceString[]=
{
	u"Неприменимый",
	u"Неважный",
	u"Заметный",
	u"Примечательный",
	u"Существенный",
	u"Интересный",
	u"Важный",
	u"Очень важный",
	u"Серьезный",
	u"Значительный",
	u"Важнейший",
};

STR16	szCampaignHistoryWebpageString[]=
{
	u"Убито",
	u"Ранено",
	u"Пленных",
	u"Выстрелов",

	u"Денег",
	u"Издержки",
	u"Потери",
	u"Участники",

	u"Повышеный",
	u"Общий",
	u"Детальный",
	u"Предыдущий",

	u"Следующий",
	u"Эпизод",
	u"День",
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

STR16	szMercCompareEventText[]=		// TODO.Translate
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

STR16	szWHOWebSite[] =		// TODO.Translate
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
        u"Команды инвентаря",

        u"ПНВ",
        u"Перезар.",
        u"Собрать",
        u"",

        u"Сортиров",
        u"Объед.",
        u"Отдел.",
        u"Организ.",

        u"Ящики",
        u"Коробки",
        u"Сбросить",
        u"Поднять",

        u"",
        u"",
        u"",
        u"",
};

STR16   szTacticalCoverDialogString[]=
{
        u"Режим отображения",

        u"Выкл",
        u"Укрытие",
        u"Обзор",
        u"",

        u"Roles",		// TODO.Translate
        u"",
        u"",
        u"",

        u"Ловушки",
        u"Сеть",
        u"Детект.",
        u"",

        u"Сеть A",
        u"Сеть B",
        u"Сеть C",
        u"Сеть D",
};

STR16   szTacticalCoverDialogPrintString[]=
{
        
        u"Отображение выключено",
        u"Показываются укрытия",
        u"Показывается область видимости",
        u"",

        u"",
        u"",
        u"",
        u"",

        u"Показываеются сети",
        u"Показываются уровени сети",
        u"Показываются ловушки",
        u"",

        u"Показывается сеть A",
        u"Показывается сеть B",
        u"Показывается сеть C",
        u"Показывается сеть D",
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

// TODO.Translate
STR16	szDynamicDialogueText_GenderText[] =
{
	u"he",
	u"she",
	u"him",
	u"her",
};

// TODO.Translate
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


#endif //RUSSIAN
