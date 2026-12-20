// Modified 2026-12-16 by the JA2 Native Port contributors: escape the militia loyalty percent sign, restore the SAM sector placeholder, complete weapon tooltips, and fix the multiplayer download placeholder.
// Modified 2026-12-15 by the JA2 Native Port contributors: add missing laptop titles and restore commas in turn, helicopter ETA, and facility assignment strings.
// Modified 2026-10-30 by the JA2 Native Port contributors: encyclopedia filter text sizes, wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// Modified 2026-12-11 by the JA2 Native Port contributors: distinguish outside assignments from an existing hire.
// WANNE: This pragma should not be needed anymore for Polish version, after we set the encoding to UTF8 
// WANNE: Yes we need this here exclusivly in Polish version, because we do not have a codepage in the code like for other versions.
//#pragma setlocale("POLISH")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
#else
	#include "Language Defines.h"
	#if defined( POLISH )
		#include "Text.h"
		#include "FileMan.h"
		#include "Scheduling.h"
		#include "EditorMercs.h"
		#include "Item Statistics.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_PolishText_public_symbol(void){;}

#ifdef POLISH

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

	Other examples are used multiple times, like the Esc key  or "|E|s|c" or Space -> (|S|p|a|c|j|a)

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
	u"Lokalizacje", //0
	u"Postacie",
	u"Przedmioty",
	u"Zadania",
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
	u"Enter",		// TODO.Translate
};

STR16	pOtherButtonsText[] =
{
	u"Odprawa",
	u"Akceptuj",
};

STR16	pOtherButtonsHelpText[] =
{
	u"Odprawa",
	u"Akceptuj misje",
};


STR16	pLocationPageText[] =
{
	u"Poprzednia str.",
	u"Zdjęcia", 
	u"Następna str.",
};

STR16	pSectorPageText[] =
{
	u"<<",
	u"Strona główna",
	u">>",
	u"Typ: ",
	u"Brak danych",
	u"Brak zdefiniowanych misji. Dodaj misje do pliku TableData\\BriefingRoom\\BriefingRoom.xml. Pierwsza misja ma byæ widoczna. Ustaw Hidden = 0",
	u"Briefing Room. Please click the 'Enter' button.",		// TODO.Translate
};

STR16	pEncyclopediaTypeText[] = 
{
	u"Nieznane",// 0 - unknown
	u"Miasto", //1 - cities
	u"Wyrzutnia rakiet", //2 - SAM Site
	u"Inna lokacja", //3 - other location
	u"Kopalnia", //4 - mines 
	u"Kompleks militarny", //5 - military complex 
	u"Laboratorium",  //6 - laboratory complex 
	u"Fabryka", //7 - factory complex 
	u"Szpital", //8 - hospital 
	u"Więzienie", //9 - prison
    u"Port lotniczy", //10 - air port 
};

STR16	pEncyclopediaHelpCharacterText[] = 
{
	u"Pokaż wszystko",
	u"Pokaż AIM",
	u"Pokaż MERC",
	u"Pokaż RPC",
	u"Pokaż NPC",
	u"Pokaż Pojazd",
	u"Pokaż IMP",
	u"Pokaż EPC",
	u"Filtr",
};

STR16	pEncyclopediaShortCharacterText[] = 
{
	u"Wszy.",
	u"AIM",
	u"MERC",
	u"RPC",
	u"NPC",
	u"Pojazd",
	u"IMP",
	u"EPC",
	u"Filtr",
};

STR16	pEncyclopediaHelpText[] = 
{
	u"Pokaż wszystko",
	u"Pokaż miasta",
	u"Pokaż wyrzutnie rakiet",
	u"Pokaż inne lokacje",
	u"Pokaż kopalnie",
	u"Pokaż lokacje militarne",
	u"Pokaż laboratoria",
	u"Pokaż fabryki",
	u"Pokaż szpitale",
	u"Pokaż więzienie",
	u"Pokaż porty lotnicze",
};

STR16	pEncyclopediaSkrotyText[] = 
{
	u"Wszy.",
	u"Miasta",
	u"W-R",
	u"Inne",
	u"Kop.",
	u"Kom.M.",
	u"Lab.",
	u"Fabry.",
	u"Szpit.",
	u"Więz.",
	u"Por.L.",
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
	u"Wszystko", //0
	u"Broń",
	u"Amu.",
	u"Oporz.",
	u"Różne",
	
	u"Wszystko", //5
	u"Broń",
	u"Amunicja",
	u"Oporz¹dzenie",
	u"Różne",
};


STR16			BoxFilter[] =
{
	// Guns
	u"Inny", //0
	u"Pist.",
	u"P.masz.",
	u"K.masz.",
	u"Kar.",
	u"K.snaj.",
	u"K.boj.",
	u"L.k.m.",
	u"Strz.", //8

	// Ammo
	u"Pist.",
	u"P.masz.",
	u"K.masz.",
	u"Kar.",
	u"K.snaj.",
	u"K.boj.",
	u"L.k.masz.",
	u"Strz.", //16

	// Used
	u"Broń",
	u"Panc.",
	u"Oporz.",
	u"Różne", //20

	// Armour
	u"Hełmy",
	u"Kami.",
	u"G.ochr.",
	u"P.cer.",

	// Misc
	u"Ostrza",
	u"N.do.rzu.",
	u"Punch.W.",
	u"Gr.",
	u"Bomby",
	u"Apt.",
	u"Ekwi.",
	u"N.twa.",
	u"Oporz.",	//LBE Gear
	u"Inne",
};




//-----------

// Editor
//Editor Taskbar Creation.cpp
STR16 iEditorItemStatsButtonsText[] =
{
	u"Usuń",
	u"Przedmiot usuń (|D|e|l)",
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
 u"Przełącz wyœwietlanie graczy", //0
 u"Przełącz wyœwietlanie wrogów",
 u"Przełącz wyœwietlanie zwierząt",
 u"Przełącz wyœwietlanie rebeliantów",
 u"Przełącz wyœwietlanie cywili",
 
 u"Gracz",
 u"Wróg",
 u"Stworzenia",
 u"Rebelianci",
 u"Cywile",
 
 u"Szczegóły", //10
 u"Tryb informacji ogólnych",
 u"Tryb fizyczny",
 u"Tryb atrybutów",
 u"Tryb wyposażenia",
 u"Tryb profilu",
 u"Tryb planowania",
 u"Tryb planowania",
 u"Usuń",
 u"Usuń zaznaczonego najemnika (|D|e|l)",
 u"Kolejny", //20
 u"Znajdź następnego najemnika (|S|p|a|c|j|a)\nZnajdź poprzedniego najemnika ((|C|t|r|l+|S|p|a|c|j|a)",
 u"Włącz priorytet egzystencji",
 u"Postać ma dostęp do wszystkich zamkniętych drzwi",
 
 //Orders
 u"STACJONARNY",
 u"CZUJNY", 
 u"NA STRA¯Y",
 u"SZUKAJ WROGA",
 u"BLISKI PATROL",
 u"DALEKI PATROL",
 u"PKT PATROL.",//30
 u"LOS PKT PATR.",
 
 //Attitudes
 u"OBRONA",
 u"DZIELNY SOLO",
 u"DZIELNY POMOC",
 u"AGRESYWNA",
 u"SPRYTNY SOLO",
 u"SPRYTNY POMOC",
 
 u"Set merc to face %s",
 
 u"Znaj",
 
 u"MARNE", //40
 u"SŁABE",
 u"ŚREDNIE",
 u"DOBRE",
 u"ŚWIETNE",
 
 u"MARNE",
 u"SŁABE",
 u"ŚREDNIE",
 u"DOBRE",
 u"ŚWIETNE",
 
 u"Poprzedni zbiór kolorów",//"Previous color set", //50
 u"Następny zbiór kolorów",//"Next color set",
 
 u"Poprzednia budowa ciała",//"Previous body type",
 u"Następna budowa ciała",//"Next body type",
 
 u"Ustaw niezgodnoŚć czasu (+ or - 15 minut)",
 u"Ustaw niezgodnoŚć czasu (+ or - 15 minut)",
 u"Ustaw niezgodnoŚć czasu (+ or - 15 minut)",
 u"Ustaw niezgodnoŚć czasu (+ or - 15 minut)",
 
 u"Brak akcji",
 u"Brak akcji",
 u"Brak akcji", //60
 u"Brak akcji",
 
 u"CzyŚć zadanie",
 
 u"Find selected merc",
};

STR16 iEditorBuildingsToolbarText[] =
{
	u"DACHY",  //0
	u"ŚCIANY",
	u"DANE POM.",

	u"RozmieŚć Ściany, używając metody wyboru",
	u"RozmieŚć drzwi, używając metody wyboru",
	u"RozmieŚć dachy, używając metody wyboru",
	u"RozmieŚć okna, używając metody wyboru",
	u"RozmieŚć uszkodzone Ściany, używając metody wyboru",
	u"RozmieŚć meble, używając metody wyboru",
	u"RozmieŚć tekstury Ścian, używając metody wyboru",
	u"RozmieŚć podłogi, używając metody wyboru", //10
	u"RozmieŚć generyczne meble, używając metody wyboru",
	u"RozmieŚć Ściany, używając metody domyŚlnej",
	u"RozmieŚć drzwi, używając metody domyŚlnej",
	u"RozmieŚć okna, używając metody domyŚlnej",
	u"RozmieŚć uszkodzone Ściany, używając metody domyŚlnej",
	u"Zablokuj drzwi, lub umieŚć pułapkę na drzwiach",

	u"Dodaj nowe pomieszczenie",
	u"Edytuj Ściany jaskini.",
	u"Usuń obszar z istniejącego budynku.",
	u"Usuń budynek", //20
	u"Dodaj/zastąp dach budynku nowym płaskim dachem.",
	u"kopiuj budynek",
	u"Przesuń budynek",
	u"Rysuj numer pomieszczenia\n(Hold |S|h|i|f|t to reuse room number)",	// TODO.Translate
	u"Usuń numer pomieszczenia",

	u"Przełącz tryb wymazywania (|E)",
	u"Cofnij ostatnią zmianę (|B|a|c|k|s|p|a|c|e)",
	u"Wybierz rozmiar pędzla (|A/|Z)",
	u"Dachy (|H)",
	u"Ściany (|W)", //30
	u"Dane Pom. (|N)",
};

STR16 iEditorItemsToolbarText[] =
{
	u"Broń", //0
	u"Amun.",
	u"Pancerz",
	u"LBE",
	u"Mat.Wyb.",
	u"E1",
	u"E2",
	u"E3",
	u"Włączniki",
	u"Klucze",
	u"Rnd",	//10 // TODO.Translate
	u"Previous (|,)",		// previous page // TODO.Translate
	u"Next (|.)",		// next page // TODO.Translate
};

STR16 iEditorMapInfoToolbarText[] =
{
	u"Dodaj źródło Światła z otoczenia", //0
	u"Przełącz fałszywe Światła z otoczenia.",
	u"Dodaj pola wyjŚcia (p-klik, aby usunąć istniejące).",
	u"Wybierz rozmiar pędzla (|A/|Z)",
	u"Cofnij ostatnią zmianę (|B|a|c|k|s|p|a|c|e)",
	u"Przełącz tryb wymazywania (|E)",
	u"OkreŚl punkt północny dla celów potwierdzenia.",
	u"OkreŚl punkt zachodu dla celów potwierdzenia.",
	u"OkreŚl punkt wschodu dla celów potwierdzenia.",
	u"OkreŚl punkt południa dla celów potwierdzenia.",
	u"OkreŚl punkt Środka dla celów potwierdzenia.", //10
	u"OkreŚl odosobniony punkt dla celów potwierdzenia.",
};

STR16 iEditorOptionsToolbarText[]=
{
	u"Nowa na wolnym powietrzu",  //0
	u"Nowa piwnica",
	u"Nowy poziom jaskini",
	u"Zapisz mapę (|C|t|r|l+|S)",
	u"Wczytaj mapę (|C|t|r|l+|L)",
	u"Wybierz zestaw",
	u"Wyjdź z trybu edycji do trybu gry",
	u"Wyjdź z trybu edycji (|A|l|t+|X)",
	u"Utwórz mapę radaru",
	u"Kiedy zaznaczone, mapa będzie zapisana w oryginalnym formacie JA2. Items with ID > 350 will be lost.\nTa opcja jest ważna przy normalnych wielkoŚciach map, których numery siatki nie są (siatki wyjŚcia) > 25600.",	// TODO.Translate
	u"Kiedy zaznaczone, wczytana mapa lub nowa, będzie powiększona automatycznie do wybranych rozmiarów.",
};

STR16 iEditorTerrainToolbarText[] =
{
	u"Rysuj tekstury terenu (|G)", //0
	u"Ustaw tekstury terenu mapy",
	u"UmieŚć brzegi i urwiska (|C)",
	u"Rysuj drogi (|P)",
	u"Rysuj gruzy (|D)",
	u"UmieŚć drzewa i krzewy (|T)",
	u"UmieŚć skały (|R)",
	u"UmieŚć beczki i inne Śmieci (|O)",
	u"Wypełnij teren",
	u"Cofnij ostatnią zmianę (|B|a|c|k|s|p|a|c|e)",
	u"Przełącz tryb wymazywania (|E)", //10
	u"Wybierz rozmiar pędzla (|A/|Z)",
	u"Zwiększ gęstoŚć pędzla (|])",
	u"Zmniejsz gęstoŚć pędzla (|[)",
};

STR16 iEditorTaskbarInternalText[]=
{
	u"Teren", //0
	u"Budynki",
	u"Przedmioty",
	u"Najemnicy",
	u"Dane mapy",
	u"Opcje",
	u"|./|,: Cycle 'width: xx' dimensions\n|P|g |U|p/|P|g |D|n: Previous/Next tile for selected object(s)/in smart method", //Terrain fasthelp text // TODO.Translate
	u"|./|,: Cycle 'width: xx' dimensions\n|P|g |U|p/|P|g |D|n: Previous/Next tile for selected object(s)/in smart method", //Buildings fasthelp text // TODO.Translate
	u"|S|p|a|c|e: Select next item\n|C|t|r|l+|S|p|a|c|e: Select previous item\n \n|/: Place same item under mouse cursor\n|C|t|r|l+|/: Place new item under mouse cursor", //Items fasthelp text
	u"|1-|9: Set waypoints\n|C|t|r|l+|C/|C|t|r|l+|V: Copy/Paste merc", //Mercs fasthelp text // TODO.Translate
	u"|C|t|r|l+|G: Go to grid no\n|S|h|i|f|t: Scroll beyond map boundary\n \n|I: Toggle overhead map\n|J: Toggle draw high ground\n|K: Toggle high ground markers\n|S|h|i|f|t+|L: Toggle map edge points\n|S|h|i|f|t+|T: Toggle treetops\n|U: Toggle world raise\n \n|./|,: Cycle 'width: xx' dimensions", //Map Info fasthelp text
	u"|C|t|r|l+|N: Create new map\n \n|F|5: Show Summary Info/Country Map\n|F|1|0: Remove all lights\n|F|1|1: Reverse schedules\n|F|1|2: Clear schedules\n \n|S|h|i|f|t+|R: Toggle random placement based on quantity of selected object(s)\n \nCommand Line options\n|-|D|O|M|A|P|S: Batch radarmap generation\n|-|D|O|M|A|P|S|C|N|V: Batch radarmap generation and covert maps to latest version", //Options fasthelp text
};

//Editor Taskbar Utils.cpp

STR16 iRenderMapEntryPointsAndLightsText[] =
{
	u"Północny pkt wejŚcja", //0
	u"Zachodni pkt wejŚcja",
	u"Wschodni pkt wejŚcja",
	u"Południowy pkt wejŚcja",
	u"Środkowy pkt wejŚcja",
	u"Odizolowany pkt wejŚcja",
	
	u"Brzask",
	u"Noc",
	u"24h",
};

STR16 iBuildTriggerNameText[] =
{
	u"Włącznik Paniki1", //0
	u"Włącznik Paniki2",
	u"Włącznik Paniki3",
	u"Włącznik%d",
	 
	u"Akcja nacisku",
	u"Akcja Paniki1",
	u"Akcja Paniki2",
	u"Akcja Paniki3",
	u"Akcja%d",
};

STR16 iRenderDoorLockInfoText[]=
{
	u"Niezablokowane (ID)", //0
	u"Pułapka eksplodująca",
	u"Pułapka elektryczna",
	u"Cicha pułapka",
	u"Cichy alarm",
	u"Super-Elektryczna Pułapka", //5
	u"Alarm domu publicznego",
	u"Poziom pułapki %d",
};

STR16 iRenderEditorInfoText[]=
{
	u"Zapisz stary format mapy JA2 (v1.12) Version: 5.00 / 25", //0
	u"Brak mapy.",
	u"Plik:  %S, Aktualny zestaw:  %s",
	u"Powiększ istniejącą mapę lub nową.",
};
//EditorBuildings.cpp
STR16 iUpdateBuildingsInfoText[] =
{
	u"PRZEŁ¥CZ", //0
	u"WIDOKI",
	u"METODA WYBORU",
	u"METODA DOMYŚLNA",
	u"METODA BUDOWANIA",
	u"Pomieszczenia", //5
};

STR16 iRenderDoorEditingWindowText[] =
{
	u"Edytuj atrybuty zamka na mapie (siatka) %d.",
	u"Typ blokady (ID)",
	u"Typ pułapki",
	u"Poziom pułapki",
	u"Zablokowane",
};

//EditorItems.cpp

STR16 pInitEditorItemsInfoText[] = 
{
	u"Akcja nacisku", //0
	u"Akcja Paniki1",
	u"Akcja Paniki2",
	u"Akcja Paniki3",
	u"Akcja%d",
	
	u"Włącznik Paniki1", //5
	u"Włącznik Paniki2",
	u"Włącznik Paniki3",
	u"Włącznik%d",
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
	
	u"Brzask",
	u"Noc",
	u"24h", //5

	u"Promień",

	u"Pod ziemią",
	u"Poziom Światła",

	u"Ter. Otw.",
	u"Piwnica", //10
	u"Jaskinia",

	u"Ograniczenie",
	u"Scroll ID",

	u"Cel",
	u"Sektor", //15
	u"Cel",
	u"Poziom piw.",
	u"Cel",
	u"Śiatka",
};
//EditorMercs.cpp
CHAR16 gszScheduleActions[ 11 ][20] =
{
	u"Brak akcji",
	u"Zablokuj drzwi",
	u"Odblokuj drzwi",
	u"Otwórz drzwi",
	u"Zamknij drzwi",
	u"Idź do siatki",
	u"OpóŚć sektor",
	u"Wejdź do sektora",
	u"Pozostań w sektorze",
	u"Idź spać",
	u"Zignoruj to!"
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
	u"Zdrowie",
	u"Akt. zdrowie",
	u"Siła",
	u"ZwinnoŚć",
	u"SprawnoŚć",
	u"Charyzma",
	u"MądroŚć",
	u"CelnoŚć",
	u"Mat. Wybuchowe",
	u"Medycyna",
	u"Scientific",
	u"Poz. doŚw.", 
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
	u"Nazwa najemnika:", //0
	u"Rozkaz:",
	u"Postawa walki:",
};

STR16 pCreateEditMercWindowText[] = 
{
	u"Kolor najemnika", //0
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
	u"Losowy", //0
	u"Reg Male",
	u"Big Male",
	u"Stocky Male",
	u"Reg Female",
	u"NE Czołg", //5
	u"NW Czołg",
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
	u"Nieuzbrojony robot",
	u"Larwa", //20
	u"Infant",
	u"Yng F Monster",
	u"Yng M Monster",
	u"Adt F Monster",
	u"Adt M Monster", //25
	u"Queen Monster",
	u"Dziki kot",
};

STR16 pUpdateMercsInfoText[] = 
{
	u" --=ROZKAZY=-- ", //0
	u"--=POSTAWA=--",
	
	u"RELATIVE",
	u"ATRYBUTY",
	
	u"RELATIVE",
	u"WYPOSA¯ENIA",
			
	u"RELATIVE",
	u"ATRYBUTY",
	
	u"Armia",
	u"Admin.",
	u"Gwardia", //10
	
	u"Poz. doŚw.",
	u"Zdrowie",
	u"Akt. zdrowie",
	u"CelnoŚć",
	u"Siła",
	u"ZwinnoŚć",
	u"SprawnoŚć",
	u"Inteligencja",
	u"Zdol. dowodzenia",
	u"Mat. wybuchowe", //20
	u"Zdol. medyczne",
	u"Zdol. mechaniczne",
	u"Morale",
	
	u"Kolor włosów:",
	u"Kolor skóry:",
	u"Kolor kamizelki:",
	u"Kolor spodni:",
	
	u"LOSOWY",
	u"LOSOWY",
	u"LOSOWY", //30
	u"LOSOWY",
	
	u"Podaj index profilu i naciŚnij ENTER. ",
	u"Wszystkie informacje (statystyki, itd.) będą pobrane z pliku Prof.dat lub MercStartingGear.xml. ",
	u"JeŚli nie chcesz użyć profilu, to zostaw pole puste i naciŚnij ENTER. ",
	u"Nie podawaj wartoŚci '200'! WartoŚć '200' nie może być profilem! ",
	u"Wybierz profil od 0 do ",
	
	u"Aktualny Profil:  brak              ",
	u"Aktualny Profil: %s",
	
	u"STACJONARNY",
	u"CZUJNY", //40
	u"NA STRA¯Y",
	u"SZUKAJ WROGA",
	u"BLISKI PATROL",
	u"DALEKI PATROL",
	u"PKT PATROL.",
	u"LOS PKT PATR.",

	u"Akcja",
	u"Czas",
	u"V",
	u"Siatka 1", //50
	u"Siatka 2",
	u"1)",
	u"2)",
	u"3)",
	u"4)",
	
	u"zablokuj",
	u"odblokuj",
	u"otwórz",
	u"zamknij",
	
	u"Kliknij na siatkę przylegającą do drzwi (%s).", //60
	u"Kliknij na siatkę, gdzie chcesz się przemieŚcić gdy drzwi są otwarte\\zamknięte (%s).",
	u"Kliknij na siatkę, gdzie chciałbyŚ się przemieŚcić.",
	u"Kliknij na siatkę, gdzie chciałbyŚ spać. Postać po obudzeniu się automatycznie wróci do oryginalnej pozycji.",
	u" NaciŚnij ESC, by wyjŚć z trybu edycji planu.",
};

CHAR16 pRenderMercStringsText[][100] =
{
	u"Slot #%d",
	u"Rozkaz patrolu bez punktów poŚrednich",
	u"Waypoints with no patrol orders",
};

STR16 pClearCurrentScheduleText[] =
{
	u"Brak akcji",
};

STR16 pCopyMercPlacementText[] =
{
	u"Umiejscowienie nie zostało skopiowane, gdyż żadne nie zostało wybrane.",
	u"Umiejscowienie skopiowane.",
};

STR16 pPasteMercPlacementText[] = 
{
	u"Umiejscowienie nie zostało wklejone, gdyż żadne umiejscowienie nie jest zapisane w buforze.",
	u"Umiejscowienie wklejone.",
	u"Umiejscowienie nie zostało wklejone, gdyż maksymalna liczba umiejscowień dla tej drużyny jest już wykorzystana.",
};

//editscreen.cpp
STR16 pEditModeShutdownText[] = 
{
	u"Czy chcesz wyjŚć z trybu edytora do trybu gry ?",
	u"Czy chcesz zakończyć pracę edytora ?",
};

STR16 pHandleKeyboardShortcutsText[] = 
{
	u"Czy jesteŚ pewny, że chcesz usunąć wszystkie Światła?", //0
	u"Czy jesteŚ pewny, że chcesz cofnąć plany?",
	u"Czy jesteŚ pewny, że chcesz usunąć wszystkie plany?",
	
	u"Włączono rozmieszczanie elementów przez kilknięcie",
	u"Wyłączono rozmieszczanie elementów przez kilknięcie",
	
	u"Włączono rysowanie wysokiego podłoża", //5
	u"Wyłączono rysowanie wysokiego podłoża",
	
	u"Number of edge points: N=%d E=%d S=%d W=%d",
	
	u"Włączono losowe rozmieszczanie",
	u"Wyłączono losowe rozmieszczanie",
	
	u"Usuń korony drzew", //10
	u"Pokaż korony drzew",
	
	u"World Raise Reset",
	
	u"World Raise Set Old",
	u"World Raise Set",
};

STR16 pPerformSelectedActionText[] = 
{
	u"Utworzono mape radaru dla %S", //0
	
	u"Usunąć aktualną mapę i rozpocząć nowy poziom piwnicy ?",
	u"Usunąć aktualną mapę i rozpocząć nowy poziom jaskini ?",
	u"Usunąć aktualną mapę i rozpocząć nowy poziom na wolnym powietrzu ?",
	
	u" Wipe out ground textures? ",
};

STR16 pWaitForHelpScreenResponseText[] = 
{
	u"HOME", //0
	u"Przełącz fałszywe Światła z otoczenia ON/OFF",

	u"INSERT",
	u"Przełącz tryb wypełnienia ON/OFF",

	u"BKSPC",
	u"Usuń ostatnią  zmianę",

	u"DEL",
	u"Quick erase object under mouse cursor",

	u"ESC",
	u"Wyjdź z edytora",

	u"PGUP/PGDN", //10
	u"Change object to be pasted",

	u"F1",
	u"WyŚwietl ekran pomocy",

	u"F10",
	u"Zapisz mapę",

	u"F11",
	u"Wczytaj mapę",

	u"+/-",
	u"Change shadow darkness by .01",

	u"SHFT +/-",  //20
	u"Change shadow darkness by .05",

	u"0 - 9",
	u"Change map/tileset filename",

	u"b",
	u"Wybierz wielkoŚć pędzla",

	u"d",
	u"Rysuj Śmieci",

	u"o",
	u"Draw obstacle",

	u"r", //30
	u"Rysuj skały",

	u"t",
	u"Toggle trees display ON/OFF",

	u"g",
	u"Rysuj tekstury ziemi",

	u"w",
	u"Rysuj Ściany budunków",

	u"e",
	u"Przełącz tryb wymazywania ON/OFF",

	u"h",  //40
	u"Przełącz tryb dachów ON/OFF",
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
CHAR16 gszActionItemDesc[ 34 ][ 30 ] =
{
	L"Mina klaksonowa",
	L"Mina oświetlająca",
	L"Eksplozja gazu Łzaw.",
	L"Eksplozja granatu Oszałam.",
	L"Eksplozja granatu dymnego",
	L"Gaz musztardowy",
	L"Mina przeciwpiechotna",
	L"Otwórz drzwi",
	L"Zamknij drzwi",
	L"3x3 Hidden Pit",
	L"5x5 Hidden Pit",
	L"Mała eksplozja",
	L"średnia eksplozja",
	L"Duża eksplozja",
	L"Otwórz/Zamknij drzwi",
	L"Przełącz wszystkie Akcje1",
	L"Przełącz wszystkie Akcje2",
	L"Przełącz wszystkie Akcje3",
	L"Przełącz wszystkie Akcje4",
	L"Wejście do burdelu",
	L"Wyjście z burdelu",
	L"Alarm Kingpin'a",
	L"Seks z prostytutką",
	L"Pokaż pokój",
	L"Alarm lokalny",
	L"Alarm globalny",
	L"Dźwięk klaksonu",
	L"Odbezpiecz drzwi",
	L"Przełącz blokadę (drzwi)",
	L"Usuń pułapkę (drzwi)",
	L"Tog pressure items",
	L"Alarm w Museum",
	L"Alarm dzikich kotów",
	L"Duży gaz łzawiący",
};
*/
STR16 pUpdateItemStatsPanelText[] =
{
	u"Chowanie flagi", //0
	u"Brak wybranego przedmiotu.",
	u"Slot dostępny dla",
	u"losowej generacji.",
	u"Nie można edytować kluczy.",
	u"Profil identifikacyjny właŚciciela",
	u"Item class not implemented.",
	u"Slot locked as empty.",
	u"Stan",
	u"Naboje",
	u"Poziom pułapki", //10
	u"IloŚć",
	u"Poziom pułapki",
	u"Stan",
	u"Poziom pułapki",
	u"Stan",
	u"IloŚć",
	u"Poziom pułapki",
	u"Dolary",
	u"Stan",
	u"Poziom pułapki", //20
	u"Poziom pułapki",
	u"Tolerancja",
	u"Wyzwalacz alarmu",
	u"Istn. szansa",
	u"B",
	u"R",
	u"S",
};

STR16 pSetupGameTypeFlagsText[] =
{
	u"Przedmiot będzie wyŚwietlany w trybie Sci-Fi i realistycznym", //0
	u"Przedmiot będzie wyŚwietlany tylko w trybie realistycznym",
	u"Przedmiot będzie wyŚwietlany tylko w trybie Sci-Fi",
};

STR16 pSetupGunGUIText[] =
{
	u"TŁUMIK", //0
	u"CEL. SNAJP",
	u"CEL. LSER.",
	u"DWÓJNÓG",
	u"KACZY DZIÓB",
	u"GRANATNIK", //5
};

STR16 pSetupArmourGUIText[] =
{
	u"PŁYTKI CERAM.", //0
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
	u"Ok", //0
	u"A",
	u"G",
	u"B1",
	u"B2",
	u"B3", //5
	u"WCZYTAJ",
	u"ZAPISZ",
	u"Aktual.",
};

STR16 pRenderSectorInformationText[] =
{
	u"Zestaw:  %s", //0
	u"Wersja:  Podsumowanie:  1.%02d,  Map:  %1.2f / %02d",
	u"IloŚć przedmiotów:  %d", 
	u"IloŚć Świateł:  %d",
	u"IloŚć punktów wyjŚcia:  %d",
	
	u"N",
	u"E",
	u"S",
	u"W",
	u"C",
	u"I", //10
	
	u"IloŚć pomieszczeń:  %d",
	u"Całkowita populacja :  %d",
	u"Wróg:  %d",
	u"Admin.:  %d",
	
	u"(%d szczegółowych, profile : %d  -- %d mają priorytet egzystencji)",
	u"¯ołnierze:  %d",
	
	u"(%d szczegółowych, profile : %d  -- %d mają priorytet egzystencji)",
	u"Gwardia:  %d",
	
	u"(%d szczegółowych, profile : %d  -- %d mają priorytet egzystencji)",
	u"Cywile:  %d",  //20
	
	u"(%d szczegółowych, profile : %d  -- %d mają priorytet egzystencji)",
	
	u"Ludzie:  %d",
	u"Krowy:  %d",
	u"Dzikie koty:  %d",
	
	u"Zwierzęta:  %d",
	
	u"Stworzenia:  %d",
	u"Dzikie koty:  %d",
	
	u"IloŚć zablokowanych drzwi oraz pułapki zamontowane na drzwiach:  %d",
	u"Zablokowane:  %d",
	u"Pułapki:  %d", //30
	u"Zablokowane i pułapki:  %d",
	
	u"Cywile z planami:  %d",
	
	u"Zbyt wiele wyjŚć (siatki) (więcej niż 4)...",
	u"Siatka wejŚcia-wyjŚcia (piwnice itd.) :  %d (%d dalekie miejsce docelowe)",
	u"Siatka wejŚcia-wyjŚcia (piwnice itd.) :  brak",
	u"Siatka wejŚcia-wyjŚcia (piwnice itd.) :  poziom 1 używane miejsca %d siatki",
	u"Siatka wejŚcia-wyjŚcia (piwnice itd.) :  poziom 2 -- 1) Qty: %d, 2) Qty: %d",
	u"Siatka wejŚcia-wyjŚcia (piwnice itd.) :  poziom 3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d",
	u"Siatka wejŚcia-wyjŚcia (piwnice itd.) :  poziom 3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d, 4) Qty: %d",
	u"Enemy Relative Attributes:  %d marne, %d słabe, %d Średnie, %d dobre, %d Świetne (%+d Całkowity)", //40
	u"Enemy Relative Equipment:  %d marne, %d słabe, %d Średnie, %d dobre, %d Świetne (%+d Całkowity)",
	u"%d umiejscowienie mają rozkazy patrolu bez żadnego zdefiniowanego punktu poŚredniego.",
	u"%d umiejscowienia mają punkty poŚrednie, ale bez żadnych rozkazów.",
	u"%d siatki mają niejasne numery pokoju.",
	
};

STR16 pRenderItemDetailsText[] =
{
	u"R",  //0
	u"S",
	u"Wróg",
	
	u"ZBYT WIELE PRZEDMIOTÓW DO WYŚWIETLENIA!",
	
	u"Paniki1",
	u"Paniki2",
	u"Paniki3",
	u"Norm1",
	u"Norm2",
	u"Norm3",
	u"Norm4", //10
	u"Akcje nacisku",
	
	u"ZBYT WIELE PRZEDMIOTÓW DO WYŚWIETLENIA!",
	
	u"PRIORITY ENEMY DROPPED ITEMS",
	u"Nic",
	
	u"ZBYT WIELE PRZEDMIOTÓW DO WYŚWIETLENIA!",
	u"NORMAL ENEMY DROPPED ITEMS",
	u"ZBYT WIELE PRZEDMIOTÓW DO WYŚWIETLENIA!",
	u"Nic",
	u"ZBYT WIELE PRZEDMIOTÓW DO WYŚWIETLENIA!",
	u"BŁ¥D:  Nie można wczytać przedmiotów dla tej mapy. Powód nieznany.", //20	
};

STR16 pRenderSummaryWindowText[] =
{
	u"EDYTOR KAMPANII -- %s Version 1.%02d", //0
	u"(NIE WCZYTANO MAPY).",
	u"You currently have %d outdated maps.",
	u"The more maps that need to be updated, the longer it takes.  It'll take ",
	u"approximately 4 minutes on a P200MMX to analyse 100 maps, so",
	u"depending on your computer, it may vary.",
	u"Do you wish to regenerate info for ALL these maps at this time (y/n)?",
	
	u"Aktualnie nie ma wybranego sektora.",
	
	u"Entering a temp file name that doesn't follow campaign editor conventions...",
	
	u"You need to either load an existing map or create a new map before being",
	u"able to enter the editor, or you can quit (ESC or Alt+x).", //10

	u", poziom na powietrzu",					
	u", podziemny poziom 1",	
	u", podziemny poziom 2",	
	u", podziemny poziom 3",	
	u", alternatywny poziom G",					
	u", alternatywny poziom 1",	
	u", alternatywny poziom 2",	
	u", alternatywny poziom 3",
	
	u"SZCZEGÓŁY PRZEDMIOTÓW -- sektor %s",
	u"Podsumowanie informacji dla sektora %s:", //20
	
	u"Podsumowanie informacji dla sektora %s",
	u"nie egzystują.",
	
	u"Podsumowanie informacji dla sektora %s",
	u"nie egzystują.",
	
	u"Brak informacji o egzystencji dla sektora %s.",
	
	u"Brak informacji o egzystencji dla sektora %s.",
	
	u"PLIK:  %s",
	
	u"PLIK:  %s",
	
	u"Override READONLY",
	u"Nadpisz plik", //30
	
	u"You currently have no summary data.  By creating one, you will be able to keep track",
	u"of information pertaining to all of the sectors you edit and save.  The creation process",
	u"will analyse all maps in your \\MAPS directory, and generate a new one.  This could",
	u"take a few minutes depending on how many valid maps you have.  Valid maps are",
	u"maps following the proper naming convention from a1.dat - p16.dat.  Underground maps", 
	u"are signified by appending _b1 to _b3 before the .dat (ex:  a9_b1.dat). ",
	
	u"Czy chcesz to teraz zrobić (y/n)?",
	
	u"Brak informacji o podsumowaniu.  Anulowano tworzenie.",
	
	u"Siatka",
	u"Postęp", //40
	u"Use Alternate Maps",
	
	u"Podsumowanie",
	u"Przedmioty",
};

STR16 pUpdateSectorSummaryText[] =
{
	u"Analizuję mapę:  %s...",
};

STR16 pSummaryLoadMapCallbackText[] =
{
	u"Wczytuję mapę:  %s",
};

STR16 pReportErrorText[] =
{
	u"Skipping update for %s.  Probably due to tileset conflicts...",
};

STR16 pRegenerateSummaryInfoForAllOutdatedMapsText[] =
{
	u"Generuje informację o mapię",
};

STR16 pSummaryUpdateCallbackText[] =
{
	u"Generuję podsumowanie mapy",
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
	u"%S[%d] z domyŚlnego zestawu %s (%d, %S)",
	u"Plik: %S, podindeks: %d (%d, %S)",
	u"Zestaw:  %s",
};
// TODO.Translate
STR16 pDisplaySelectionWindowButtonText[] =
{
	u"Accept selections (|E|n|t|e|r)",
	u"Cancel selections (|E|s|c)\nClear selections (|S|p|a|c|e)",
	u"Scroll window up (|U|p)",
	u"Scroll window down (|D|o|w|n)",
};

//Cursor Modes.cpp
STR16 wszSelType[6] = {
 u"Mały", 
 u"Średni", 
 u"Duży", 
 u"B.Duży", 
 u"SzerokoŚć: xx", 
 u"Obszar" 
 };
 
//---

CHAR16  gszAimPages[ 6 ][ 20 ] =
{
	u"Str. 1/2", //0
	u"Str. 2/2",
	
	u"Str. 1/3",
	u"Str. 2/3",
	u"Str. 3/3",
	
	u"Str. 1/1", //5
};

// by Jazz: TODO.Translate
CHAR16 zGrod[][500] =
{
	u"Robot", //0    // Robot
};

STR16 pCreditsJA2113[] =
{
	u"@T,{;JA2 v1.13 Development Team",
	u"@T,C144,R134,{;Kodowanie",
	u"@T,C144,R134,{;Grafika i dźwięki",
	u"@};(Różne inne mody!)",
	u"@T,C144,R134,{;Przedmioty",
	u"@T,C144,R134,{;Pozostali autorzy",
	u"@};(Wszyscy pozostali członkowie sceny JA którzy nas wsparli!)",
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
//	L".38 cal",
//	L"9mm",
//	L".45 cal",
//	L".357 cal",
//	L"12 gauge",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm NATO",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monstrum",
//	L"Rakiety",
//	L"strzałka", // dart
//	L"", // flame
//	L".50 cal", // barrett
//	L"9mm Hvy", // Val silent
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
//	L".38 cal",
//	L"9mm",
//	L".45 cal",
//	L".357 cal",
//	L"12 gauge",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm N.",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monstrum",
//	L"Rakiety",
//	L"strzałka", // dart
//	L"", // flamethrower
//	L".50 cal", // barrett
//	L"9mm Hvy", // Val silent
//};


CHAR16 WeaponType[MAXITEMS][30] =
{
	u"Inny",
	u"Pistolet",
	u"Pistolet maszynowy",
	u"Karabin maszynowy",
	u"Karabin",
	u"Karabin snajperski",
	u"Karabin bojowy",
	u"Lekki karabin maszynowy",
	u"Strzelba"
};

CHAR16 TeamTurnString[][STRING_LENGTH] =
{
	u"Tura gracza", // player's turn
	u"Tura przeciwnika",
	u"Tura stworzeń",
	u"Tura samoobrony",
	u"Tura cywili",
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

	u"%s dostał(a) w głowę i traci 1 punkt inteligencji!",
	u"%s dostał(a) w ramię i traci 1 punkt zręczności!",
	u"%s dostał(a) w klatkę piersiową i traci 1 punkt siły!",
	u"%s dostał(a) w nogi i traci 1 punkt zwinności!",
	u"%s dostał(a) w głowę i traci %d pkt. inteligencji!",
	u"%s dostał(a) w ramię i traci %d pkt. zręczności!",
	u"%s dostał(a) w klatkę piersiową i traci %d pkt. siły!",
	u"%s dostał(a) w nogi i traci %d pkt. zwinności!",
	u"Przerwanie!",

	// The first %s is a merc's name, the second is a string from pNoiseVolStr,
	// the third is a string from pNoiseTypeStr, and the last is a string from pDirectionStr

	u"", //OBSOLETE
	u"Dotarły twoje posiłki!",

	// In the following four lines, all %s's are merc names

	u"%s przeładowuje.",
	u"%s posiada za mało Punktów Akcji!",
	u"%s udziela pierwszej pomocy. (Naciśnij dowolny klawisz aby przerwać.)",
	u"%s i %s udzielają pierwszej pomocy. (Naciśnij dowolny klawisz aby przerwać.)",
	// the following 17 strings are used to create lists of gun advantages and disadvantages
	// (separated by commas)
	u"niezawodna",
	u"zawodna",
	u"łatwa w naprawie",
	u"trudna do naprawy",
	u"solidna",
	u"niesolidna",
	u"szybkostrzelna",
	u"wolno strzelająca",
	u"daleki zasięg",
	u"krótki zasięg",
	u"mała waga",
	u"duża waga",
	u"niewielkie rozmiary",
	u"szybki ciągły ogień",
	u"brak możliwości strzelania serią",
	u"duży magazynek",
	u"mały magazynek",

	// In the following two lines, all %s's are merc names

	u"%s: kamuflaż się starł.",
	u"%s: kamuflaż się zmył.",

	// The first %s is a merc name and the second %s is an item name

	u"Brak amunicji w dodatkowej broni!",
	u"%s ukradł(a): %s.",

	// The %s is a merc name

	u"%s ma broń bez funkcji ciągłego ognia.",

	u"Już masz coś takiego dołączone.",
	u"Połączyć przedmioty?",

	// Both %s's are item names

	u"%s i %s nie pasują do siebie.",

	u"Brak",
	u"Wyjmij amunicję",
	u"Dodatki",
	
	//You cannot use "item(s)" and your "other item" at the same time.
	//Ex:  You cannot use sun goggles and you gas mask at the same time.
	u" %s i %s nie mogą być używane jednocześnie.",

	u"Element, który masz na kursorze myszy może być dołączony do pewnych przedmiotów, poprzez umieszczenie go w jednym z czterech slotów.",
	u"Element, który masz na kursorze myszy może być dołączony do pewnych przedmiotów, poprzez umieszczenie go w jednym z czterech slotów. (Jednak w tym przypadku, przedmioty do siebie nie pasują.)",
	u"Ten sektor nie został oczyszczony z wrogów!",
	u"Wciąż musisz dać %s %s", 
	u"%s dostał(a) w głowę!",
	u"Przerwać walkę?",
	u"Ta zmiana będzie trwała. Kontynuować?",
	u"%s ma więcej energii!",
	u"%s poślizgnął(nęła) się na kulkach!",
	u"%s nie chwycił(a) - %s!",
	u"%s naprawił(a) %s",
	u"Przerwanie dla: ",
	u"Poddać się?",
	u"Ta osoba nie chce twojej pomocy.",
	u"NIE SĄDZĘ!",
  	u"Aby podróżować helikopterem Skyridera, musisz najpierw zmienić przydział najemników na POJAZD/HELIKOPTER.",
	u"%s miał(a) czas by przeładować tylko jedną broń",
	u"Tura dzikich kotów",
	u"ogień ciągły",
	u"brak ognia ciągłego",
	u"celna",
	u"niecelna",
	u"broń samoczynna",
	u"Wróg nie ma przedmiotów, które można ukraść!",
	u"Wróg nie ma żadnego przedmiotu w ręce!",
	
	//add new camo string
	u"%s: kamuflaż pustynny się starł.",
	u"%s: kamuflaż pustynny się zmył.",
	
	u"%s: kamuflaż leśny się starł.",
	u"%s: kamuflaż leśny się zmył.",
	
	u"%s: kamuflaż miejski się starł.",
	u"%s: kamuflaż miejski się zmył.",
	
	u"%s: kamuflaż zimowy się starł.",
	u"%s: kamuflaż zimowy się zmył.",

	u"Niemożesz przydzielić %s do tego slotu.",
	u"The %s will not fit in any open slots.",
	u"There's not enough space for this pocket.", //TODO:Translate

	u"%s has repaired the %s as much as possible.", // TODO.Translate
	u"%s has repaired %s's %s as much as possible.",
};

// the country and its noun in the game
CHAR16 pCountryNames[][MAX_TOWN_NAME_LENGHT] =
{
#ifdef JA2UB
	u"Tracony",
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
	u"Pauza",
	u"Normalna",
	u"5 min.",
	u"30 min.",
	u"60 min.",
	u"6 godz.", //NEW
};


// Assignment Strings: what assignment does the merc  have right now? For example, are they on a squad, training, 
// administering medical aid (doctor) or training a town. All are abbreviated. 8 letters is the longest it can be.

STR16 pAssignmentStrings[] =
{
	u"Oddz. 1",
	u"Oddz. 2",
	u"Oddz. 3",
	u"Oddz. 4",
	u"Oddz. 5",
	u"Oddz. 6",
	u"Oddz. 7",
	u"Oddz. 8",
	u"Oddz. 9",
	u"Oddz. 10",
	u"Oddz. 11",
	u"Oddz. 12",
	u"Oddz. 13",
	u"Oddz. 14",
	u"Oddz. 15",
	u"Oddz. 16",
	u"Oddz. 17",
	u"Oddz. 18",
	u"Oddz. 19",
	u"Oddz. 20",
	u"Służba", // on active duty
	u"Lekarz", // administering medical aid
	u"Pacjent", // getting medical aid
	u"Pojazd", // in a vehicle
	u"Podróż", // in transit - abbreviated form
	u"Naprawa", // repairing
	u"Radio Scan",	// scanning for nearby patrols	// TODO.Translate
	u"Praktyka", // training themselves  
	u"Samoobr.", // training a town to revolt 
	u"R.Samoobr.", //training moving militia units
	u"Instruk.", // training a teammate
	u"Uczeń", // being trained by someone else 
	u"Get Item",	// get items	// TODO.Translate
	u"Staff", // operating a strategic facility			// TODO.Translate
	u"Eat",		// eating at a facility (cantina etc.) // TODO.Translate
	u"Rest", // Resting at a facility					// TODO.Translate
	u"Prison",		// Flugente: interrogate prisoners
	u"Nie żyje", // dead
	u"Obezwł.", // abbreviation for incapacitated
	u"Jeniec", // Prisoner of war - captured
	u"Szpital", // patient in a hospital 
	u"Pusty",	// Vehicle is empty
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
	u"Samoobrona", // the title of the militia box
	u"Bez przydziału", //the number of unassigned militia troops
	u"Nie możesz przemieszczać oddziałów samoobrony gdy nieprzyjaciel jest w sektorze!",
	u"Część samoobrony nie została przydzielona do sektoru. Czy chcesz ich rozwiązać?",
};


STR16 pMilitiaButtonString[] =
{
	u"Automatyczne", // auto place the militia troops for the player
	u"OK", // done placing militia troops
	u"Rozwiąż", // HEADROCK HAM 3.6: Disband militia
	u"Unassign All", // move all milita troops to unassigned pool	// TODO.Translate
};

STR16 pConditionStrings[] = 
{
	u"Doskonały", //the state of a soldier .. excellent health
	u"Dobry", // good health
	u"Dość dobry", // fair health
	u"Ranny", // wounded health	
	u"Zmęczony",//L"Wyczerpany", // tired
	u"Krwawi", // bleeding to death
	u"Nieprzyt.", // knocked out 
	u"Umierający", // near death
	u"Nie żyje", // dead
};

STR16 pEpcMenuStrings[] =
{
	u"Służba", // set merc on active duty
	u"Pacjent", // set as a patient to receive medical aid
	u"Pojazd", // tell merc to enter vehicle
	u"Wypuść", // let the escorted character go off on their own
	u"Anuluj", // close this menu
};


// look at pAssignmentString above for comments

STR16 pPersonnelAssignmentStrings[] =
{
	u"Oddz. 1",
	u"Oddz. 2",
	u"Oddz. 3",
	u"Oddz. 4",
	u"Oddz. 5",
	u"Oddz. 6",
	u"Oddz. 7",
	u"Oddz. 8",
	u"Oddz. 9",
	u"Oddz. 10",
	u"Oddz. 11",
	u"Oddz. 12",
	u"Oddz. 13",
	u"Oddz. 14",
	u"Oddz. 15",
	u"Oddz. 16",
	u"Oddz. 17",
	u"Oddz. 18",
	u"Oddz. 19",
	u"Oddz. 20",
	u"Służba",
	u"Lekarz",
	u"Pacjent",
	u"Pojazd",
	u"Podróż",
	u"Naprawa",
	u"Radio Scan",	// radio scan	// TODO.Translate
	u"Praktyka",
	u"Trenuje samoobronę",
	u"Training Mobile Militia",	// TODO.Translate
	u"Instruktor",
	u"Uczeń",
	u"Get Item",	// get items	// TODO.Translate
	u"Facility Staff",			// TODO.Translate
	u"Eat",		// eating at a facility (cantina etc.) // TODO.Translate
	u"Resting at Facility",		// TODO.Translate
	u"Interrogate prisoners",		// Flugente: interrogate prisoners	TODO.Translate
	u"Nie żyje",
	u"Obezwładniony",
	u"Jeniec",
	u"Szpital",
	u"Pusty",	// Vehicle is empty
	u"Więzienny kapuś",	// facility: undercover prisoner (snitch)
	u"Szerzy propagandę",	// facility: spread propaganda
	u"Szerzy propagandę",	// facility: spread propaganda (globally)
	u"Zbiera plotki",			// facility: gather rumours	
	u"Szerzy propagandę",	// spread propaganda
	u"Zbiera plotki",			// gather information
	u"Commanding Militia",	// militia movement orders	// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// refer to above for comments

STR16 pLongAssignmentStrings[] =
{
	u"Oddział 1",
	u"Oddział 2",
	u"Oddział 3",
	u"Oddział 4",
	u"Oddział 5",
	u"Oddział 6",
	u"Oddział 7",
	u"Oddział 8",
	u"Oddział 9",
	u"Oddział 10",
	u"Oddział 11",
	u"Oddział 12",
	u"Oddział 13",
	u"Oddział 14",
	u"Oddział 15",
	u"Oddział 16",
	u"Oddział 17",
	u"Oddział 18",
	u"Oddział 19",
	u"Oddział 20",
	u"Służba",
	u"Lekarz",
	u"Pacjent",
	u"Pojazd",
	u"W podróży",
	u"Naprawa",
	u"Radio Scan",	// radio scan	// TODO.Translate
	u"Praktyka",
	u"Trenuj samoobronę",
	u"Train Mobiles",		// TODO.Translate
	u"Trenuj oddział",
	u"Uczeń",
	u"Get Item",	// get items	// TODO.Translate
	u"Staff Facility",		// TODO.Translate
	u"Rest at Facility",	// TODO.Translate
	u"Interrogate prisoners",		// Flugente: interrogate prisoners TODO.Translate
	u"Nie żyje",
	u"Obezwładniony",
	u"Jeniec",
	u"W szpitalu", // patient in a hospital 
	u"Pusty",	// Vehicle is empty
	u"Więzienny kapuś",		// facility: undercover prisoner (snitch)
	u"Szerz propagandę",	// facility: spread propaganda
	u"Szerz propagandę",	// facility: spread propaganda (globally)
	u"Zbieraj plotki",		// facility: gather rumours	
	u"Szerz propagandę",	// spread propaganda
	u"Zbieraj plotki",		// gather information
	u"Commanding Militia",	// militia movement orders	// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// the contract options

STR16 pContractStrings[] =
{
	u"Opcje kontraktu:", 
	u"", // a blank line, required
	u"Zaproponuj 1 dzień", // offer merc a one day contract extension
	u"Zaproponuj 1 tydzień", // 1 week
	u"Zaproponuj 2 tygodnie", // 2 week
	u"Zwolnij", // end merc's contract
	u"Anuluj", // stop showing this menu
};

STR16 pPOWStrings[] =
{
	u"Jeniec",  //an acronym for Prisoner of War
	u"??",
};

STR16 pLongAttributeStrings[] =
{
	u"SIŁA", //The merc's strength attribute. Others below represent the other attributes.
	u"ZRĘCZNOŚĆ",  
	u"ZWINNOŚĆ", 
	u"INTELIGENCJA", 
	u"UMIEJĘTNOŚCI STRZELECKIE",
	u"WIEDZA MEDYCZNA",
	u"ZNAJOMOŚĆ MECHANIKI",
	u"UMIEJĘTNOŚĆ DOWODZENIA",
	u"ZNAJOMOŚĆ MATERIAŁÓW WYBUCHOWYCH",
	u"POZIOM DOŚWIADCZENIA",
};

STR16 pInvPanelTitleStrings[] =
{
	u"Osłona", // the armor rating of the merc
	u"Ekwip.", // the weight the merc is carrying
	u"Kamuf.", // the merc's camouflage rating
	u"Kamuflaż:",
	u"Ochrona:",
};

STR16 pShortAttributeStrings[] =
{
	u"Zwn", // the abbreviated version of : agility
	u"Zrc", // dexterity
	u"Sił", // strength
	u"Dow", // leadership
	u"Int", // wisdom
	u"Doś", // experience level
	u"Str", // marksmanship skill
	u"Mec", // mechanical skill
	u"Wyb", // explosive skill
	u"Med", // medical skill
};


STR16 pUpperLeftMapScreenStrings[] =
{
	u"Przydział", // the mercs current assignment 
	u"Kontrakt", // the contract info about the merc
	u"Zdrowie", // the health level of the current merc
	u"Morale", // the morale of the current merc
	u"Stan",	// the condition of the current vehicle
	u"Paliwo",	// the fuel level of the current vehicle
};

STR16 pTrainingStrings[] =
{
	u"Praktyka", // tell merc to train self 
	u"Samoobrona", // tell merc to train town 
	u"Instruktor", // tell merc to act as trainer
	u"Uczeń", // tell merc to be train by other 
};

STR16 pGuardMenuStrings[] =
{
	u"Limit ognia:", // the allowable rate of fire for a merc who is guarding
	u" Agresywny ogień", // the merc can be aggressive in their choice of fire rates
	u" Oszczędzaj amunicję", // conserve ammo 
	u" Strzelaj w ostateczności", // fire only when the merc needs to 
	u"Inne opcje:", // other options available to merc
	u" Może się wycofać", // merc can retreat
	u" Może szukać schronienia",  // merc is allowed to seek cover
	u" Może pomagać partnerom", // merc can assist teammates
	u"OK", // done with this menu
	u"Anuluj", // cancel this menu
};

// This string has the same comments as above, however the * denotes the option has been selected by the player

STR16 pOtherGuardMenuStrings[] =
{
	u"Limit ognia:",
	u" *Agresywny ogień*",
	u" *Oszczędzaj amunicję*",
	u" *Strzelaj w ostateczności*",
	u"Inne opcje:",
	u" *Może się wycofać*",
	u" *Może szukać schronienia*",
	u" *Może pomagać partnerom*",
	u"OK",
	u"Anuluj",
};

STR16 pAssignMenuStrings[] =
{
	u"Służba", // merc is on active duty
	u"Lekarz", // the merc is acting as a doctor
	u"Disease", // merc is a doctor doing diagnosis TODO.Translate
	u"Pacjent", // the merc is receiving medical attention
	u"Pojazd", // the merc is in a vehicle
	u"Naprawa", // the merc is repairing items 
	u"Nasłuch", // Flugente: the merc is scanning for patrols in neighbouring sectors
	u"Kapuś", // anv: snitch actions
	u"Szkolenie", // the merc is training
	u"Get Item",	// get items	// TODO.Translate
	u"Facility", // the merc is using/staffing a facility	// TODO.Translate
	u"Anuluj", // cancel this menu
};

//lal
STR16 pMilitiaControlMenuStrings[] =
{
	u"Atakuj", // set militia to aggresive
	u"Utrzymaj pozycję", // set militia to stationary
	u"Wycofaj się", // retreat militia
	u"Chodź do mnie", // retreat militia
	u"Padnij", // retreat militia	
	u"Crouch",	// TODO.Translate
	u"Kryj się",
	u"Wszyscy: Atakujcie", 
	u"Wszyscy: Utrzymajcie pozycje",
	u"Wszyscy: Wycofajcie się",
	u"Wszyscy: Chodźcie do mnie",
	u"Wszyscy: Rozproszcie się",
	u"Wszyscy: Padnijcie",
	u"All: Crouch",	// TODO.Translate
	u"Wszyscy: Kryjcie się",
	//L"Wszyscy: Szukajcie przedmiotów",
	u"Anuluj", // cancel this menu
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

STR16 pSnitchMenuStrings[] =
{
	// snitch
	u"Drużynowy kapuś",
	u"Zlecenie w mieście",	
	u"Anuluj",
};

STR16 pSnitchMenuDescStrings[] =
{
	// snitch
	u"Przedyskutuj zachowanie kapusia względem jego kolegów.",
	u"Podejmij zlecenie w sektorze miejskim.",
	u"Anuluj",
};

STR16 pSnitchToggleMenuStrings[] =
{
	// toggle snitching
	u"Zgłaszaj skargi",
	u"Nie zgłaszaj skarg",
	u"Zapobiegaj złemu zachowaniu",
	u"Nie zapobiegaj złemu zachowaniu",
	u"Anuluj",
};

STR16 pSnitchToggleMenuDescStrings[] =
{
	u"Zgłaszaj swojemu dowódcy wszelkie skargi jakie usłyszysz ze strony pozostałych najemników.",
	u"Niczego nie zgłaszaj.",
	u"Próbuj powstrzymywać pozostałych najemników przed pijaństwem czy kradzieżami.",
	u"Nie zwracaj uwagi na zachowanie pozostałych najemników.",
	u"Anuluj",
};

STR16 pSnitchSectorMenuStrings[] =
{
	// sector assignments
	u"Szerz propagandę",
	u"Zbieraj plotki",
	u"Anuluj",
};

STR16 pSnitchSectorMenuDescStrings[] =
{
	u"Wychwalaj postępowanie najemników aby podnieść lojalność miasta i zaprzeczaj wszelkim negatywnym doniesieniom.",
	u"Nasłuchuj wszelkich pogłosek o wrogiej aktywności.",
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
	u"%s został zdemaskowany jako kapuś, ale w porę to spostrzegł i zdołał ujść z życiem.",
	u"%s został zdemaskowany jako kapuś, ale zdołał załagodzić sytuację i ujść z życiem.",
	u"%s został zdemaskowany jako kapuś, ale zdołał uniknąć próby zamachu.",
	u"%s został zdemaskowany jako kapuś, ale strażnicy zdołali zapobiec wybuchowi agresji wśród więźniów.",

	u"%s został zdemaskowany jako kapuś i niemal utopiony przez współwięźniów nim strażnicy zdołali go uratować.",
	u"%s został zdemaskowany jako kapuś i niemal pobity na śmierć przez współwięźniów nim strażnicy zdołali go uratować.",
	u"%s został zdemaskowany jako kapuś i niemal zasztyletowany przez współwięźniów nim strażnicy zdołali go uratować.",
	u"%s został zdemaskowany jako kapuś i niemal uduszony przez współwięźniów nim strażnicy zdołali go uratować.",

	u"%s został zdemaskowany jako kapuś i utopiony w kiblu przez współwięźniów.",
	u"%s został zdemaskowany jako kapuś i pobity na śmierć przez współwięźniów.",
	u"%s został zdemaskowany jako kapuś i zasztyletowany przez współwięźniów.",
	u"%s został zdemaskowany jako kapuś i uduszony przez współwięźniów.",
};

STR16 pSnitchGatheringRumoursResultStrings[] =
{
	u"%s słyszał pogłoski o aktywnośći wroga w %d sektorach.",

};

STR16 pRemoveMercStrings[] =
{
	u"Usuń najemnika", // remove dead merc from current team
	u"Anuluj",
};

STR16 pAttributeMenuStrings[] =
{
	u"Zdrowie",
	u"Zwinność",
	u"Zręczność",
	u"Siła",
	u"Um. dowodzenia",
	u"Um. strzeleckie",
	u"Zn. mechaniki",
	u"Zn. mat. wyb.",
	u"Wiedza med.",
	u"Anuluj",
};

STR16 pTrainingMenuStrings[] =
{
 u"Praktyka", // train yourself 
 u"Samoobrona", // train the town 
 u"Mobile Militia",		// TODO.Translate
 u"Instruktor", // train your teammates 
 u"Uczeń",  // be trained by an instructor 
 u"Anuluj", // cancel this menu
};


STR16 pSquadMenuStrings[] =
{
	u"Oddział  1",
	u"Oddział  2",
	u"Oddział  3",
	u"Oddział  4",
	u"Oddział  5",
	u"Oddział  6",
	u"Oddział  7",
	u"Oddział  8",
	u"Oddział  9",
	u"Oddział 10",
	u"Oddział 11",
	u"Oddział 12",
	u"Oddział 13",
	u"Oddział 14",
	u"Oddział 15",
	u"Oddział 16",
	u"Oddział 17",
	u"Oddział 18",
	u"Oddział 19",
	u"Oddział 20",
	u"Anuluj",
};

STR16 pPersonnelTitle[] =
{
	u"Personel", // the title for the personnel screen/program application
};

STR16 pPersonnelScreenStrings[] =
{
	u"Zdrowie: ", // health of merc
	u"Zwinność: ", 
	u"Zręczność: ",
 	u"Siła: ",
 	u"Um. dowodzenia: ",
 	u"Inteligencja: ",
 	u"Poziom dośw.: ", // experience level
 	u"Um. strzeleckie: ", 
 	u"Zn. mechaniki: ",
 	u"Zn. mat. wybuchowych: ",
 	u"Wiedza medyczna: ",
 	u"Zastaw na życie: ", // amount of medical deposit put down on the merc
 	u"Bieżący kontrakt: ", // cost of current contract
 	u"Liczba zabójstw: ", // number of kills by merc
 	u"Liczba asyst: ", // number of assists on kills by merc
 	u"Dzienny koszt:", // daily cost of merc
 	u"Ogólny koszt:", // total cost of merc
 	u"Wartość kontraktu:", // cost of current contract
 	u"Usługi ogółem", // total service rendered by merc
 	u"Zaległa kwota", // amount left on MERC merc to be paid
 	u"Celność:", // percentage of shots that hit target
 	u"Ilość walk:", // number of battles fought
 	u"Ranny(a):", // number of times merc has been wounded
 	u"Umiejętności:",
 	u"Brak umięjętności",
	u"Osiągnięcia:", // added by SANDRO
};

// SANDRO - helptexts for merc records
STR16 pPersonnelRecordsHelpTexts[] =
{
	u"Elitarni: %d\n",
	u"Regularni: %d\n",
	u"Administratorzy: %d\n",
	u"Wrodzy Cywile: %d\n",
	u"Stworzenia: %d\n",
	u"Czołgi: %d\n", 
	u"Inne: %d\n",

	u"Do najemników: %d\n",
	u"Milicja: %d\n",
	u"Inni: %d\n",

	u"Strzałów: %d\n",
	u"Wystrzelonych Pocisków: %d\n",
	u"Rzuconych Granatów: %d\n",
	u"Rzuconych Noży: %d\n",
	u"Ataków Nożem: %d\n",
	u"Ataków Wręcz: %d\n",
	u"Udanych Trafień: %d\n",

	u"Zamki Otwarte Wytrychem: %d\n",
	u"Zamki Wyłamane: %d\n",
	u"Usunięte Pułapka: %d\n",
	u"Zdetonowane Ładunki: %d\n",
	u"Naprawione Przedmioty: %d\n",
	u"Połączone Przedmioty: %d\n",
	u"Ukradzione Przedmioty: %d\n",
	u"Wytrenowana Milicja: %d\n",
	u"Zabandażowani Najemnicy: %d\n",
	u"Wykonane Operacje Chirurgiczne: %d\n",
	u"Spotkani NPC: %d\n",
	u"Odkryte Sektory: %d\n",
	u"Uniknięte Zasadzki: %d\n",
	u"Wykonane Zadania: %d\n",

	u"Bitwy Taktyczne: %d\n",
	u"Bitwy Autorozstrzygnięte: %d\n",
	u"Wykonane Odwroty: %d\n",
	u"Napotkanych Zasadzek: %d\n",
	u"Największa Walka: %d Wrogów\n",

	u"Postrzelony: %d\n",
	u"Ugodzony Nożem: %d\n",
	u"Uderzony: %d\n",
	u"Wysadzony W Powietrze: %d\n",
	u"Uszkodzonych Atrybutów: %d\n",
	u"Poddany Zabiegom Chirurgicznym: %d\n",
	u"Wypadków Przy Pracy: %d\n",

	u"Charakter:",
	u"Niepełnosprawność:",

	u"Attitudes:",	// WANNE: For old traits display instead of "Character:"!

	u"Zombies: %d\n", // TODO.Translate

	u"Background:", // TODO.Translate
	u"Personality:", // TODO.Translate
};


//These string correspond to enums used in by the SkillTrait enums in SoldierProfileType.h
STR16 gzMercSkillText[] = 
{
	u"Brak umiejętności",
	u"Otwieranie zamków",
	u"Walka wręcz",		//JA25: modified
	u"Elektronika",
	u"Nocne operacje",			//JA25: modified
	u"Rzucanie",
	u"Szkolenie",
	u"Ciężka broń",
	u"Broń automatyczna",
	u"Skradanie się",
	u"Oburęczność",
	u"Kradzież",
	u"Sztuki walki",
	u"Broń biała",
	u"Snajper",				//JA25: modified
	u"Kamuflaż",						//JA25: modified
	u"(Eksp.)",
};

//////////////////////////////////////////////////////////
// SANDRO - added this
STR16 gzMercSkillTextNew[] = 
{
	// Major traits
	u"Brak Umiejętności",
	u"Broń Automatyczna",
	u"Broń Ciężka",
	u"Strzelec Wyborowy",
	u"Myśliwy",
	u"Pistolero",
	u"Walka Wręcz",
	u"Zastępca Szeryfa",
	u"Technik",
	u"Paramedyk",	
	// Minor traits
	u"Oburęczność",
	u"Walka Wręcz",
	u"Rzucanie",
	u"Operacje Nocne",
	u"Ukradkowość",
	u"Atletyka",
	u"Bodybuilding",
	u"Ładunki Wybuchowe",
	u"Uczenie",
	u"Zwiad",
	// covert ops is a major trait that was added later
	u"Tajne Operacje",		// 20
	// new minor traits
	u"Radiooperator",	// 21
	u"Kapuś",	// 22

	// second names for major skills
	u"Strzelec RKMu",
	u"Bombardier",
	u"Snajper",
	u"Myśliwy",
	u"Pistolero",
	u"Sztuki Walki",
	u"Dowódca Drużyny",
	u"Inżynier",
	u"Doktor",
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
	u"Szpieg",			// 42
	u"Placeholder",		// for radio operator (minor trait)
	u"Placeholder",		// for snitch(minor trait)
	u"Więcej...",
	u"różne",			// for VARIOUSSKILLS
};
//////////////////////////////////////////////////////////


// This is pop up help text for the options that are available to the merc

STR16 pTacticalPopupButtonStrings[] =
{
	u"W|stań/Idź",
	u"S|chyl się/Idź",
	u"Wstań/Biegnij (|R)",
	u"|Padnij/Czołgaj się",
	u"Patrz (|L)",
	u"Akcja",
	u"Rozmawiaj",
	u"Zbadaj (|C|t|r|l)",

	// Pop up door menu
	u"Otwórz",
	u"Poszukaj pułapek",
	u"Użyj wytrychów",
	u"Wyważ",
	u"Usuń pułapki",
	u"Zamknij na klucz",
	u"Otwórz kluczem",
	u"Użyj ładunku wybuchowego",
	u"Użyj łomu",
	u"Anuluj (|E|s|c)",
	u"Zamknij"
};

// Door Traps. When we examine a door, it could have a particular trap on it. These are the traps.

STR16 pDoorTrapStrings[] =
{
	u"nie posiada żadnych pułapek",
	u"ma założony ładunek wybuchowy",
	u"jest pod napięciem",
	u"posiada syrenę alarmową",
	u"posiada dyskretny alarm"
};

// Contract Extension. These are used for the contract extension with AIM mercenaries.

STR16 pContractExtendStrings[] =
{
	u"dzień",
	u"tydzień",
	u"dwa tygodnie",
};

// On the map screen, there are four columns. This text is popup help text that identifies the individual columns.

STR16 pMapScreenMouseRegionHelpText[] =
{
	u"Wybór postaci",
	u"Przydział najemnika",
	u"Nanieś trasę podróży",
	u"Kontrakt najemnika",
	u"Usuń najemnika",
	u"Śpij", 
};

// volumes of noises 

STR16 pNoiseVolStr[] =
{
	u"CICHY",
	u"WYRAŹNY",
	u"GŁOŚNY",
	u"BARDZO GŁOŚNY"
};

// types of noises 

STR16 pNoiseTypeStr[] = // OBSOLETE
{
	u"NIEOKREŚLONY DŹWIĘK",
	u"ODGŁOS RUCHU",
	u"ODGŁOS SKRZYPNIĘCIA",
	u"PLUSK",
	u"ODGŁOS UDERZENIA",
	u"STRZAŁ",
	u"WYBUCH",
	u"KRZYK",
	u"ODGŁOS UDERZENIA",
	u"ODGŁOS UDERZENIA",
	u"ŁOMOT",
	u"TRZASK"
};

// Directions that are used to report noises

STR16 pDirectionStr[] = 
{
	u"PŁN-WSCH",
	u"WSCH",
	u"PŁD-WSCH",
	u"PŁD",
	u"PŁD-ZACH",
	u"ZACH",
	u"PŁN-ZACH",
	u"PŁN"
};

// These are the different terrain types. 

STR16 pLandTypeStrings[] =
{
	u"Miasto",
	u"Droga",
	u"Otwarty teren",
	u"Pustynia",
	u"Las",
	u"Las",	 
	u"Bagno",
	u"Woda",	
	u"Wzgórza",
	u"Teren nieprzejezdny",
	u"Rzeka",	//river from north to south
	u"Rzeka",	//river from east to west
	u"Terytorium innego kraju",
	//NONE of the following are used for directional travel, just for the sector description.
	u"Tropiki",
	u"Pola uprawne",
	u"Otwarty teren, droga",
	u"Las, droga",
	u"Las, droga",
	u"Tropiki, droga",
	u"Las, droga",
	u"Wybrzeże",
	u"Góry, droga",
	u"Wybrzeże, droga",
	u"Pustynia, droga",
	u"Bagno, droga",
	u"Las, Rakiety Z-P",
	u"Pustynia, Rakiety Z-P",
	u"Tropiki, Rakiety Z-P",
	u"Meduna, Rakiety Z-P",
	
	//These are descriptions for special sectors
	u"Szpital w Cambrii",
	u"Lotnisko w Drassen",
	u"Lotnisko w Medunie",
	u"Rakiety Z-P",
	u"Refuel site", // TODO.Translate
	u"Kryjówka rebeliantów", //The rebel base underground in sector A10
	u"Tixa - Lochy",	//The basement of the Tixa Prison (J9)
	u"Gniazdo stworzeń",	//Any mine sector with creatures in it
	u"Orta - Piwnica",	//The basement of Orta (K4)
	u"Tunel",				//The tunnel access from the maze garden in Meduna 
						//leading to the secret shelter underneath the palace
	u"Schron",				//The shelter underneath the queen's palace
	u"",							//Unused
};

STR16 gpStrategicString[] =
{
	u"",	//Unused
	u"%s wykryto w sektorze %c%d, a inny oddział jest w drodze.",	//STR_DETECTED_SINGULAR
	u"%s wykryto w sektorze %c%d, a inne oddziały są w drodze.",	//STR_DETECTED_PLURAL
	u"Chcesz skoordynować jednoczesne przybycie?",			//STR_COORDINATE

	//Dialog strings for enemies.

	u"Wróg daje ci szansę się poddać.",			//STR_ENEMY_SURRENDER_OFFER
	u"Wróg schwytał resztę twoich nieprzytomnych najemników.",	//STR_ENEMY_CAPTURED

	//The text that goes on the autoresolve buttons							

	u"Odwrót", 		//The retreat button				//STR_AR_RETREAT_BUTTON
	u"OK",		//The done button				//STR_AR_DONE_BUTTON

	//The headers are for the autoresolve type (MUST BE UPPERCASE)

	u"OBRONA",								//STR_AR_DEFEND_HEADER
	u"ATAK",								//STR_AR_ATTACK_HEADER
	u"STARCIE",								//STR_AR_ENCOUNTER_HEADER
	u"Sektor",		//The Sector A9 part of the header		//STR_AR_SECTOR_HEADER

	//The battle ending conditions						

	u"ZWYCIĘSTWO!",								//STR_AR_OVER_VICTORY
	u"PORAŻKA!",								//STR_AR_OVER_DEFEAT
	u"KAPITULACJA!",							//STR_AR_OVER_SURRENDERED
	u"NIEWOLA!",								//STR_AR_OVER_CAPTURED
	u"ODWRÓT!",								//STR_AR_OVER_RETREATED

	//These are the labels for the different types of enemies we fight in autoresolve.

	u"Samoobrona",							//STR_AR_MILITIA_NAME,
	u"Elity",								//STR_AR_ELITE_NAME,
	u"Żołnierze",								//STR_AR_TROOP_NAME,
	u"Administrator",							//STR_AR_ADMINISTRATOR_NAME,
	u"Stworzenie",								//STR_AR_CREATURE_NAME,

	//Label for the length of time the battle took

	u"Czas trwania",							//STR_AR_TIME_ELAPSED,

	//Labels for status of merc if retreating.  (UPPERCASE)			

	u"WYCOFAŁ(A) SIĘ",								//STR_AR_MERC_RETREATED,
	u"WYCOFUJE SIĘ",								//STR_AR_MERC_RETREATING,
	u"WYCOFAJ SIĘ",								//STR_AR_MERC_RETREAT,

	//PRE BATTLE INTERFACE STRINGS 
	//Goes on the three buttons in the prebattle interface.  The Auto resolve button represents
	//a system that automatically resolves the combat for the player without having to do anything.
	//These strings must be short (two lines -- 6-8 chars per line)

	u"Rozst. autom.",							//STR_PB_AUTORESOLVE_BTN,
	u"Idź do sektora",							//STR_PB_GOTOSECTOR_BTN,
	u"Wycof. ludzi",							//STR_PB_RETREATMERCS_BTN,

	//The different headers(titles) for the prebattle interface.
	u"STARCIE Z WROGIEM",							//STR_PB_ENEMYENCOUNTER_HEADER,
	u"INWAZJA WROGA",							//STR_PB_ENEMYINVASION_HEADER, // 30
	u"ZASADZKA WROGA",								//STR_PB_ENEMYAMBUSH_HEADER
	u"WEJŚCIE DO WROGIEGO SEKTORA",				//STR_PB_ENTERINGENEMYSECTOR_HEADER
	u"ATAK STWORÓW",							//STR_PB_CREATUREATTACK_HEADER
	u"ATAK DZIKICH KOTÓW",							//STR_PB_BLOODCATAMBUSH_HEADER
	u"WEJŚCIE DO LEGOWISKA DZIKICH KOTÓW",			//STR_PB_ENTERINGBLOODCATLAIR_HEADER

	//Various single words for direct translation.  The Civilians represent the civilian
	//militia occupying the sector being attacked.  Limited to 9-10 chars

	u"Położenie",
	u"Wrogowie",
	u"Najemnicy",
	u"Samoobrona",
	u"Stwory",
	u"Dzikie koty",
	u"Sektor",
	u"Brak",		//If there are no uninvolved mercs in this fight.
	u"N/D",			//Acronym of Not Applicable
	u"d",			//One letter abbreviation of day
	u"g",			//One letter abbreviation of hour

	//TACTICAL PLACEMENT USER INTERFACE STRINGS
	//The four buttons 

	u"Wyczyść",
	u"Rozprosz",
	u"Zgrupuj",
	u"OK",

	//The help text for the four buttons.  Use \n to denote new line (just like enter).

	u"Kasuje wszystkie pozy|cje najemników, \ni pozwala ponownie je wprowadzić.", 
	u"Po każdym naciśnięciu rozmie|szcza\nlosowo twoich najemników.",
	u"|Grupuje najemników w wybranym miejscu.",
	u"Kliknij ten klawisz gdy już rozmieścisz \nswoich najemników. (|E|n|t|e|r)",
	u"Musisz rozmieścić wszystkich najemników \nzanim rozpoczniesz walkę.",

	//Various strings (translate word for word)

	u"Sektor",
	u"Wybierz początkowe pozycje",

	//Strings used for various popup message boxes.  Can be as long as desired.

	u"To miejsce nie jest zbyt dobre. Jest niedostępne. Spróbuj gdzie indziej.",
	u"Rozmieść swoich najemników na podświetlonej części mapy.",

	//This message is for mercs arriving in sectors.  Ex:  Red has arrived in sector A9.
	//Don't uppercase first character, or add spaces on either end.

	u"przybył(a) do sektora", 

	//These entries are for button popup help text for the prebattle interface.  All popup help
	//text supports the use of \n to denote new line.  Do not use spaces before or after the \n.
	u"Automatycznie prowadzi walkę za ciebie, \nnie ładując planszy. (|A)",
	u"Atakując sektor wroga \nnie można automatycznie rozstrzygnąć walki.",
	u"Wejście do sektora \nby nawiązać walkę z wrogiem. (|E)",
	u"Wycofuje oddział \ndo sąsiedniego sektora. (|R)",				//singular version
	u"Wycofuje wszystkie oddziały \ndo sąsiedniego sektora. (|R)", //multiple groups with same previous sector

	//various popup messages for battle conditions.  

	//%c%d is the sector -- ex:  A9
	u"Nieprzyjaciel zatakował oddziały samoobrony w sektorze %c%d.",
	//%c%d is the sector -- ex:  A9
	u"Stworzenia zaatakowały oddziały samoobrony w sektorze %c%d.",
	//1st %d refers to the number of civilians eaten by monsters,  %c%d is the sector -- ex:  A9
	//Note:  the minimum number of civilians eaten will be two.
	u"Stworzenia zatakowały i zabiły %d cywili w sektorze %s.",
	//%c%d is the sector -- ex:  A9
	u"Nieprzyjaciel zatakował twoich najemników w sektorze %s.  Żaden z twoich najemników nie może walczyć!",
	//%c%d is the sector -- ex:  A9
	u"Stworzenia zatakowały twoich najemników w sektorze %s.  Żaden z twoich najemników nie może walczyć!",

	// Flugente: militia movement forbidden due to limited roaming	// TODO.Translate
	u"Militia cannot move here (RESTRICT_ROAMING = TRUE).",
	u"War room isn't staffed - militia move aborted!",
};

STR16 gpGameClockString[] = 
{
	//This is the day represented in the game clock.  Must be very short, 4 characters max.
	u"Dzień",	
};

//When the merc finds a key, they can get a description of it which 
//tells them where and when they found it.
STR16 sKeyDescriptionStrings[2] =
{
	u"Zn. w sektorze:",
	u"Zn. w dniu:",
};

//The headers used to describe various weapon statistics.

CHAR16		gWeaponStatsDesc[][ 19 ] =
{
	// HEADROCK: Changed this for Extended Description project
	u"Stan:",
	u"Waga:", 
	u"PA Koszty",	
	u"Zas.:",		// Range
	u"Siła:",		// Damage
	u"Ilość:", 		// Number of bullets left in a magazine
    u"PA:",                 // abbreviation for Action Points
	u"=",
	u"=",
						//Lal: additional strings for tooltips
	u"Celność:",	//9
	u"Zasięg:",		//10	
	u"Siła:",		//11
	u"Waga:",		//12
	u"Ogłuszenie:",//13
	// HEADROCK: Added new strings for extended description ** REDUNDANT **
	u"Attachments:",	//14	// TODO.Translate
	u"AUTO/5:",		//15
	u"Remaining ammo:",		//16	// TODO.Translate

	u"Domyślne:",	//17 //WarmSteel - So we can also display default attachments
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
	u"AP/przygot.",
	u"AP za 1 strzał",
	u"AP za serię",
	u"AP za Auto",
	u"AP/przeładuj",
	u"AP/przeładuj ręcznie",
	u"Burst Penalty (Lower is better)",	//19
	u"Modf. dwójnogu",
	u"Auto/5AP",
	u"Autofire Penalty (Lower is better)",
	u"PA: (mniej - lepiej)",	//23
	u"AP za rzut",
	u"AP za strzał",
	u"AP/cios-nóż",
	u"Wył. 1 strzał!",
	u"Wył. serię!",
	u"Wył. auto!",
	u"AP/cios-łom",
    u"",
	u"|R|e|p|a|i|r |E|a|s|e\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16		gzMiscItemStatsFasthelp[ 35 ] =
{
	u"Modyf. rozmiaru (mniej - lepiej)", // 0
	u"Modyf. sprawności",
	u"Modyf. głośności (mniej - lepiej)",
	u"Ukrywa błysk",
	u"Modf. dwójnogu",
	u"Modyf. zasięgu", // 5
	u"Modyf. trafień",
	u"Max zasg. lasera",
	u"Modf bonusu celowania",
	u"Modyf. dług. serii",
	u"Modyf. kary za serię (więcej - lepiej)", // 10
	u"Modyf. kary za ogień auto (więcej - lepiej)",
	u"Modyf. AP",
	u"Modyf. AP za serię (mniej - lepiej)",
	u"Modyf. AP za ogień auto (mniej - lepiej)",
	u"Modf AP/przygotwanie (mniej - lepiej)", // 15
	u"Modf AP/przeładowanie (mniej - lepiej)",
	u"Modyf. wlk. magazynka",
	u"Modyf. AP/atak (mniej - lepiej)",
	u"Modyf. obrażeń",
	u"Modf obr. walki wręcz", // 20
	u"Kam leśny",
	u"Kam miasto",
	u"Kam pustyn.",
	u"Kam śnieg",
	u"Modyf. skradania", // 25
	u"Modyf. zasg. słuchu",
	u"Modyf. zasg. wzroku",
	u"Modyf. zasg. wzroku/dzień",
	u"Modyf. zasg. wzroku/noc",
	u"Modyf. zasg. wzroku/jasne światło", //30
	u"Modyf. zasg. wzr./jaskinia",
	u"Widzenie tunelowe w % (mniej - lepiej)",
	u"Min. zasg. dla bonusu cel.",
	u"Hold |C|t|r|l to compare items", // item compare help text // TODO.Translate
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
	u"Kwota",
	u"Pozostało:", //this is the overall balance
	u"Kwota",
	u"Wydzielić:", // the amount he wants to separate from the overall balance to get two piles of money

	u"Bieżące",
	u"Saldo:",
	u"Kwota",
	u"do podjęcia:",
};

//The health of various creatures, enemies, characters in the game. The numbers following each are for comment
//only, but represent the precentage of points remaining. 

CHAR16 zHealthStr[][13] =
{
	u"UMIERAJĄCY",		//	>= 0
	u"KRYTYCZNY", 		//	>= 15
	u"KIEPSKI",		//	>= 30
	u"RANNY",    	//	>= 45
	u"ZDROWY",    	//	>= 60
	u"SILNY",     	// 	>= 75
	u"DOSKONAŁY",		// 	>= 90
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
	u"Wydziel",
	u"Podejmij",
};

// short words meaning "Advantages" for "Pros" and "Disadvantages" for "Cons." 
CHAR16		gzProsLabel[10] = 
{
	u"Zalety:",
};

CHAR16		gzConsLabel[10] = 
{
	u"Wady:",
};

//Conversation options a player has when encountering an NPC
CHAR16 zTalkMenuStrings[6][ SMALL_STRING_LENGTH ] =
{
	u"Powtórz", 	//meaning "Repeat yourself"
	u"Przyjaźnie",		//approach in a friendly
	u"Bezpośrednio",		//approach directly - let's get down to business
	u"Groźnie",		//approach threateningly - talk now, or I'll blow your face off
	u"Daj",		
	u"Rekrutuj",
};

//Some NPCs buy, sell or repair items. These different options are available for those NPCs as well.
CHAR16 zDealerStrings[4][ SMALL_STRING_LENGTH ]=
{
	u"Kup/Sprzedaj",
	u"Kup",
	u"Sprzedaj",
	u"Napraw",
};

CHAR16 zDialogActions[1][ SMALL_STRING_LENGTH ] = 
{
	u"OK",
};


//These are vehicles in the game.

STR16 pVehicleStrings[] =
{
 u"Eldorado",
 u"Hummer", // a hummer jeep/truck -- military vehicle
 u"Furgonetka z lodami",
 u"Jeep",
 u"Czołg",
 u"Helikopter",
};

STR16 pShortVehicleStrings[] =
{
	u"Eldor.",
	u"Hummer",			// the HMVV
	u"Furg.",
	u"Jeep",
	u"Czołg",
	u"Heli.", 				// the helicopter
};

STR16	zVehicleName[] =
{
	u"Eldorado",
	u"Hummer",		//a military jeep. This is a brand name.
	u"Furg.",			// Ice cream truck
	u"Jeep",
	u"Czołg",
	u"Heli.", 		//an abbreviation for Helicopter
};

STR16 pVehicleSeatsStrings[] =
{
	 u"Nie jesteś w stanie strzelać z tego miejsca.",
	 u"Nie możesz sie przesiąść między tymi dwoma miejscami bez opuszczania pojazdu.",
};

//These are messages Used in the Tactical Screen

CHAR16 TacticalStr[][ MED_STRING_LENGTH ] =
{
	u"Nalot",
	u"Udzielić automatycznie pierwszej pomocy?",
	
	// CAMFIELD NUKE THIS and add quote #66.
	
	u"%s zauważył(a) że dostawa jest niekompletna.",
	
	// The %s is a string from pDoorTrapStrings
	
	u"Zamek %s.", 
	u"Brak zamka.",
	u"Sukces!",
	u"Niepowodzenie.",
	u"Sukces!",
	u"Niepowodzenie.",
	u"Zamek nie ma pułapek.",
	u"Sukces!",
	// The %s is a merc name
	u"%s nie posiada odpowiedniego klucza.",
	u"Zamek został rozbrojony.",
	u"Zamek nie ma pułapek.",
	u"Zamknięte.",
	u"DRZWI",
	u"ZABEZP.",
	u"ZAMKNIĘTE",
	u"OTWARTE",
	u"ROZWALONE",
	u"Tu jest przełącznik. Włączyć go?",
	u"Rozbroić pułapkę?",
	u"Poprz...",
	u"Nast...",
	u"Więcej...",

	// In the next 2 strings, %s is an item name

	u"%s - położono na ziemi.",
	u"%s - przekazano do - %s.",

	// In the next 2 strings, %s is a name

	u"%s otrzymał(a) całą zapłatę.",
	u"%s - należność wobec niej/niego wynosi jeszcze %d.",
	u"Wybierz częstotliwość sygnału detonującego:",  	//in this case, frequency refers to a radio signal
	u"Ile tur do eksplozji:",	//how much time, in turns, until the bomb blows
	u"Ustaw częstotliwość zdalnego detonatora:", 	//in this case, frequency refers to a radio signal
	u"Rozbroić pułapkę?",
	u"Usunąć niebieską flagę?",
	u"Umieścić tutaj niebieską flagę?",
	u"Kończąca tura",

	// In the next string, %s is a name. Stance refers to way they are standing.

	u"Na pewno chcesz zaatakować - %s?",
	u"Pojazdy nie mogą zmieniać pozycji.",
	u"Robot nie może zmieniać pozycji.",

	// In the next 3 strings, %s is a name

	u"%s nie może zmienić pozycji w tym miejscu.",
	u"%s nie może tu otrzymać pierwszej pomocy.",	
	u"%s nie potrzebuje pierwszej pomocy.",
	u"Nie można ruszyć w to miejsce.",
	u"Oddział jest już kompletny. Nie ma miejsca dla nowych rekrutów.",	//there's no room for a recruit on the player's team

	// In the next string, %s is a name

	u"%s pracuje już dla ciebie.",

	// Here %s is a name and %d is a number

	u"%s - należność wobec niej/niego wynosi %d$.",

	// In the next string, %s is a name

	u"%s - Eskortować tą osobę?",

	// In the next string, the first %s is a name and the second %s is an amount of money (including $ sign)

	u"%s - Zatrudnić tą osobę za %s dziennie?",

	// This line is used repeatedly to ask player if they wish to participate in a boxing match. 

	u"Chcesz walczyć?",

	// In the next string, the first %s is an item name and the 
	// second %s is an amount of money (including $ sign)

	u"%s - Kupić to za %s?",

	// In the next string, %s is a name

	u"%s jest pod eskortą oddziału %d.",

	// These messages are displayed during play to alert the player to a particular situation

	u"ZACIĘTA",					//weapon is jammed.
	u"Robot potrzebuje amunicji kaliber %s.",		//Robot is out of ammo
	u"Rzucić tam? To niemożliwe.",		//Merc can't throw to the destination he selected

	// These are different buttons that the player can turn on and off.

	u"Skradanie się (|Z)",
	u"Ekran |Mapy",
	u"Koniec tury (|D)",
	u"Rozmowa",
	u"Wycisz",
	u"Pozycja do góry (|P|g|U|p)",
	u"Poziom kursora (|T|a|b)",
	u"Wspinaj się / Zeskocz (|J)",
	u"Pozycja w dół (|P|g|D|n)",
	u"Badać (|C|t|r|l)",
	u"Poprzedni najemnik",
	u"Następny najemnik (|S|p|a|c|j|a)",
	u"|Opcje",
	u"Ciągły ogień (|B)",
	u"Spójrz/Obróć się (|L)",
	u"Zdrowie: %d/%d\nEnergia: %d/%d\nMorale: %s",
	u"Co?",					//this means "what?"
	u"Kont",					//an abbrieviation for "Continued"
	u"%s ma włączone potwierdzenia głosowe.",
	u"%s ma wyłączone potwierdzenia głosowe.",
	u"Stan: %d/%d\nPaliwo: %d/%d",
	u"Wysiądź z pojazdu" ,
	u"Zmień oddział ( |S|h|i|f|t |S|p|a|c|j|a )",
	u"Prowadź",
	u"N/D",						//this is an acronym for "Not Applicable."
	u"Użyj ( Walka wręcz )",
	u"Użyj ( Broni palnej )",
	u"Użyj ( Broni białej )",
	u"Użyj ( Mat. wybuchowych )",
	u"Użyj ( Apteczki )",
	u"(Łap)",
	u"(Przeładuj)",
	u"(Daj)",
	u"%s - pułapka została uruchomiona.",
	u"%s przybył(a) na miejsce.",
	u"%s stracił(a) wszystkie Punkty Akcji.",
	u"%s jest nieosiągalny(na).",
	u"%s ma już założone opatrunki.",
	u"%s nie ma bandaży.",
	u"Wróg w sektorze!",
	u"Nie ma wroga w zasięgu wzroku.",
	u"Zbyt mało Punktów Akcji.",
	u"Nikt nie używa zdalnego sterowania.",
	u"Ciągły ogień opróżnił magazynek!",
	u"ŻOŁNIERZ",
	u"STWÓR",
	u"SAMOOBRONA",
	u"CYWIL",
	u"ZOMBIE",		// TODO.Translate
	u"PRISONER",// TODO.Translate
	u"Wyjście z sektora",
	u"OK",
	u"Anuluj",
	u"Wybrany najemnik",
	u"Wszyscy najemnicy w oddziale",
	u"Idź do sektora",
	u"Otwórz mapę",
	u"Nie można opuścić sektora z tej strony.",
	u"You can't leave in turn based mode.",		// TODO.Translate
	u"%s jest zbyt daleko.",
	u"Usuń korony drzew",
	u"Pokaż korony drzew",
	u"WRONA",				//Crow, as in the large black bird
	u"SZYJA",
	u"GŁOWA",
	u"TUŁÓW",
	u"NOGI",
	u"Powiedzieć królowej to, co chce wiedzieć?",
	u"Wzór odcisku palca pobrany",
	u"Niewłaściwy wzór odcisku palca. Broń bezużyteczna.",
	u"Cel osiągnięty",
	u"Droga zablokowana",
	u"Wpłata/Podjęcie pieniędzy",		//Help text over the $ button on the Single Merc Panel 
	u"Nikt nie potrzebuje pierwszej pomocy.",
	u"Zac.",						// Short form of JAMMED, for small inv slots
	u"Nie można się tam dostać.",					// used ( now ) for when we click on a cliff
	u"Przejście zablokowane. Czy chcesz zamienić się miejscami z tą osobą?",
	u"Osoba nie chce się przesunąć.",
	// In the following message, '%s' would be replaced with a quantity of money (e.g. $200)
	u"Zgadzasz się zapłacić %s?",
	u"Zgadzasz się na darmowe leczenie?",
	u"Zgadasz się na małżeństwo z %s?", //Darylem
	u"Kółko na klucze",
	u"Nie możesz tego zrobić z eskortowaną osobą.",
	u"Oszczędzić %s?", //Krotta
	u"Poza zasięgiem broni",
	u"Górnik",
	u"Pojazdem można podróżować tylko pomiędzy sektorami",
	u"Teraz nie można automatycznie udzielić pierwszej pomocy",
	u"Przejście zablokowane dla - %s",
	u"Twoi najemnicy, schwytani przez żołnierzy %s, są tutaj uwięzieni!", //Deidranny
	u"Zamek został trafiony",
	u"Zamek został zniszczony",
	u"Ktoś inny majstruje przy tych drzwiach.",
	u"Stan: %d/%d\nPaliwo: %d/%d",
	u"%s nie widzi - %s.",  // Cannot see person trying to talk to
	u"Dodatek usunięty",
	u"Nie możesz zdobyć kolejnego pojazdu, ponieważ posiadasz już 2",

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
	u"Jeśli zaznaczysz tę opcję, to sąsiedni sektor zostanie natychmiast załadowany.",
	u"Jeśli zaznaczysz tę opcję, to na czas podróży pojawi się automatycznie ekran mapy.",

	//If you attempt to leave a sector when you have multiple squads in a hostile sector.
	u"Ten sektor jest okupowany przez wroga i nie możesz tu zostawić najemników.\nMusisz uporać się z tą sytuacją zanim załadujesz inny sektor.",

	//Because you only have one squad in the sector, and the "move all" option is checked, the "go to sector" option is locked to on. 
	//The helptext explains why it is locked.
	u"Gdy wyprowadzisz swoich pozostałych najemników z tego sektora,\nsąsiedni sektor zostanie automatycznie załadowany.",
	u"Gdy wyprowadzisz swoich pozostałych najemników z tego sektora,\nto na czas podróży pojawi się automatycznie ekran mapy.",

	//If an EPC is the selected merc, it won't allow the merc to leave alone as the merc is being escorted.  The "single" button is disabled.
	u"%s jest pod eskortą twoich najemników i nie może bez nich opuścić tego sektora.",

	//If only one conscious merc is left and is selected, and there are EPCs in the squad, the merc will be prohibited from leaving alone.
	//There are several strings depending on the gender of the merc and how many EPCs are in the squad.
	//DO NOT USE THE NEWLINE HERE AS IT IS USED FOR BOTH HELPTEXT AND SCREEN MESSAGES!
	u"%s nie może sam opuścić tego sektora, gdyż %s jest pod jego eskortą.", //male singular
	u"%s nie może sama opuścić tego sektora, gdyż %s jest pod jej eskortą.", //female singular
	u"%s nie może sam opuścić tego sektora, gdyż eskortuje inne osoby.", //male plural
	u"%s nie może sama opuścić tego sektora, gdyż eskortuje inne osoby.", //female plural

	//If one or more of your mercs in the selected squad aren't in range of the traversal area, then the  "move all" option is disabled,
	//and this helptext explains why.
	u"Wszyscy twoi najemnicy muszą być w pobliżu,\naby oddział mógł się przemieszczać.",

	u"", //UNUSED

	//Standard helptext for single movement.  Explains what will happen (splitting the squad)
	u"Jeśli zaznaczysz tę opcję, %s będzie podróżować w pojedynkę\ni automatycznie znajdzie się w osobnym oddziale.",

	//Standard helptext for all movement.  Explains what will happen (moving the squad)
	u"Jeśli zaznaczysz tę opcję, aktualnie\nwybrany oddział opuści ten sektor.",

	//This strings is used BEFORE the "exiting sector" interface is created.  If you have an EPC selected and you attempt to tactically
	//traverse the EPC while the escorting mercs aren't near enough (or dead, dying, or unconscious), this message will appear and the
	//"exiting sector" interface will not appear.  This is just like the situation where
	//This string is special, as it is not used as helptext.  Do not use the special newline character (\n) for this string.
	u"%s jest pod eskortą twoich najemników i nie może bez nich opuścić tego sektora. Aby opuścić sektor twoi najemnicy muszą być w pobliżu.",
};



STR16 pRepairStrings[] = 
{
	u"Wyposażenie", 		// tell merc to repair items in inventory
	u"Baza rakiet Z-P", // tell merc to repair SAM site - SAM is an acronym for Surface to Air Missile
	u"Anuluj", 		// cancel this menu
	u"Robot", 		// repair the robot
};


// NOTE: combine prestatbuildstring with statgain to get a line like the example below.
// "John has gained 3 points of marksmanship skill." 

STR16 sPreStatBuildString[] =
{
	u"traci", 		// the merc has lost a statistic
	u"zyskuje", 		// the merc has gained a statistic
	u"pkt.",	// singular
	u"pkt.",	// plural
	u"pkt.",	// singular
	u"pkt.",	// plural
};

STR16 sStatGainStrings[] =
{
	u"zdrowia.",
	u"zwinności.",
	u"zręczności.",
	u"inteligencji.",
	u"umiejętności medycznych.",
	u"umiejętności w dziedzinie materiałów wybuchowych.",
	u"umiejętności w dziedzinie mechaniki.",
	u"umiejętności strzeleckich.",
	u"doświadczenia.",
	u"siły.",
	u"umiejętności dowodzenia.",
};


STR16 pHelicopterEtaStrings[] =
{
	u"Całkowita trasa:  ",// total distance for helicopter to travel
	u" Bezp.:   ", 			// distance to travel to destination
	u" Niebezp.:", 			// distance to return from destination to airport
	u"Całkowity koszt: ", 		// total cost of trip by helicopter
	u"PCP:  ", 			// ETA is an acronym for "estimated time of arrival" 
	u"Helikopter ma mało paliwa i musi wylądować na terenie wroga.",	// warning that the sector the helicopter is going to use for refueling is under enemy control -> 
	u"Pasażerowie: ",
	u"Wybór Skyridera lub pasażerów?",
	u"Skyrider",
	u"Pasażerowie",
	u"Helikopter został poważnie uszkodzony i musi wylądować na terenie wroga!",	// warning that the sector the helicopter is going to use for refueling is under enemy control -> 
	u"Helikopter powróci teraz wprost do bazy, czy chcesz najpierw wysadzić pasażerów?",
	u"Remaining Fuel:",	// TODO.Translate
	u"Dist. To Refuel Site:",	// TODO.Translate
};

STR16 pHelicopterRepairRefuelStrings[]=
{
	// anv: Waldo The Mechanic - prompt and notifications
	u"Czy chcesz aby %s rozpoczął naprawę? Będzie to kosztować %d$, a helikopter pozostanie niedostępny przez około %d godzin(y).",
	u"Helikopter jest obecnie rozmontowany. Zaczekaj aż naprawa zostanie ukończona.",
	u"Helikopter jest znów dostępny do lotu.",
	u"Helicopter jest zatankowany do pełna.",
};

STR16 sMapLevelString[] =
{
	u"Poziom:", 			// what level below the ground is the player viewing in mapscreen
};

STR16 gsLoyalString[] =
{
	u"Lojalności", 			// the loyalty rating of a town ie : Loyal 53%
};


// error message for when player is trying to give a merc a travel order while he's underground.

STR16 gsUndergroundString[] =
{
	u"nie można wydawać rozkazów podróży pod ziemią.", 
};

STR16 gsTimeStrings[] =
{
	u"g",				// hours abbreviation
	u"m",				// minutes abbreviation
	u"s",				// seconds abbreviation
	u"d",				// days abbreviation
};

// text for the various facilities in the sector

STR16 sFacilitiesStrings[] =
{
	u"Brak", 		
	u"Szpital",  		 
	u"Factory",	// TODO.Translate
	u"Więzienie",
	u"Baza wojskowa",
	u"Lotnisko",
	u"Strzelnica",		// a field for soldiers to practise their shooting skills
};

// text for inventory pop up button

STR16 pMapPopUpInventoryText[] =
{
	u"Inwentarz",
	u"Zamknij",
};

// town strings

STR16 pwTownInfoStrings[] =
{
	u"Rozmiar",					// 0 // size of the town in sectors
	u"", 						// blank line, required
	u"Pod kontrolą", 					// how much of town is controlled
	u"Brak", 					// none of this town
	u"Przynależna kopalnia", 				// mine associated with this town
	u"Lojalność",					// 5 // the loyalty level of this town
	u"Wyszkolonych", 					// the forces in the town trained by the player
	u"",
	u"Główne obiekty", 				// main facilities in this town
	u"Poziom", 					// the training level of civilians in this town
	u"Szkolenie cywili",				// 10 // state of civilian training in town
	u"Samoobrona", 					// the state of the trained civilians in the town
	u"Mobile Training",			// HEADROCK HAM 3.6: The stat of Mobile militia training in town	// TODO.Translate
	u"Prisoners",				// Flugente: display number of prisoners	// TODO.Translate
};

// Mine strings

STR16 pwMineStrings[] =
{
	u"Kopalnia",						// 0
	u"Srebro",
	u"Złoto",
	u"Dzienna produkcja",
	u"Możliwa produkcja",
	u"Opuszczona",				// 5
	u"Zamknięta",
	u"Na wyczerpaniu",
	u"Produkuje",
	u"Stan",
	u"Tempo produkcji",
	u"Resource",				// 10	L"Typ złoża",	// TODO.Translate
	u"Kontrola miasta",
	u"Lojalność miasta",
};

// blank sector strings

STR16 pwMiscSectorStrings[] =
{
	u"Siły wroga",
	u"Sektor",
	u"Przedmiotów",
	u"Nieznane",
	u"Pod kontrolą",
	u"Tak",
	u"Nie",
};

// error strings for inventory

STR16 pMapInventoryErrorString[] =
{
	u"%s jest zbyt daleko.",	//Merc is in sector with item but not close enough
	u"Nie można wybrać tego najemnika.",  //MARK CARTER
	u"%s nie może stąd zabrać tego przedmiotu, gdyż nie jest w tym sektorze.",
	u"Podczas walki nie można korzystać z tego panelu.",
	u"Podczas walki nie można korzystać z tego panelu.",
	u"%s nie może tu zostawić tego przedmiotu, gdyż nie jest w tym sektorze.",
	u"W trakcie walki nie możesz doładowywać magazynka.",
};

STR16 pMapInventoryStrings[] =
{
	u"Położenie", 			// sector these items are in
	u"Razem przedmiotów", 		// total number of items in sector
};


// help text for the user

STR16 pMapScreenFastHelpTextList[] =
{
	u"Kliknij w kolumnie 'Przydz.', aby przydzielić najemnika do innego oddziału lub wybranego zadania.",
	u"Aby wyznaczyć najemnikowi cel w innym sektorze, kliknij pole w kolumnie 'Cel'.",
	u"Gdy najemnicy otrzymają już rozkaz przemieszczenia się, kompresja czasu pozwala im szybciej dotrzeć na miejsce.",
	u"Kliknij lewym klawiszem aby wybrać sektor. Kliknij ponownie aby wydać najemnikom rozkazy przemieszczenia, lub kliknij prawym klawiszem by uzyskać informacje o sektorze.",
	u"Naciśnij w dowolnym momencie klawisz 'H' by wyświetlić okienko pomocy.",
	u"Próbny tekst",
	u"Próbny tekst",
	u"Próbny tekst",
	u"Próbny tekst",
	u"Niewiele możesz tu zrobić, dopóki najemnicy nie przylecą do Arulco. Gdy już zbierzesz swój oddział, kliknij przycisk Kompresji Czasu, w prawym dolnym rogu. W ten sposób twoi najemnicy szybciej dotrą na miejsce.",
};

// movement menu text

STR16 pMovementMenuStrings[] =
{
	u"Przemieść najemników", 	// title for movement box 
	u"Nanieś trasę podróży", 		// done with movement menu, start plotting movement
	u"Anuluj", 		// cancel this menu
	u"Inni",		// title for group of mercs not on squads nor in vehicles
};


STR16 pUpdateMercStrings[] =
{
	u"Oj:", 			// an error has occured
	u"Wygasł kontrakt najemników:", 	// this pop up came up due to a merc contract ending
	u"Najemnicy wypełnili zadanie:", // this pop up....due to more than one merc finishing assignments
	u"Najemnicy wrócili do pracy:", // this pop up ....due to more than one merc waking up and returing to work
	u"Odpoczywający najemnicy:", // this pop up ....due to more than one merc being tired and going to sleep
	u"Wkrótce wygasną kontrakty:", 	// this pop up came up due to a merc contract ending
};

// map screen map border buttons help text

STR16 pMapScreenBorderButtonHelpText[] =
{
	u"Pokaż miasta (|W)",
	u"Pokaż kopalnie (|M)",
	u"Pokaż oddziały i wrogów (|T)",
	u"Pokaż przestrzeń powietrzną (|A)",
	u"Pokaż przedmioty (|I)",
	u"Pokaż samoobronę i wrogów (|Z)",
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
	u"Ekran taktyczny (|E|s|c)",
	u"|Opcje",
	u"Kompresja czasu (|+)", 	// time compress more
	u"Kompresja czasu (|-)", 	// time compress less
	u"Poprzedni komunikat (|S|t|r|z|a|ł|k|a |w |g|ó|r|ę)\nPoprzednia strona (|P|g|U|p)", 	// previous message in scrollable list
	u"Następny komunikat (|S|t|r|z|a|ł|k|a |w |d|ó|ł)\nNastępna strona (|P|g|D|n)", 	// next message in the scrollable list
	u"Włącz/Wyłącz kompresję czasu (|S|p|a|c|j|a)",	// start/stop time compression
};

STR16 pMapScreenBottomText[] =
{
	u"Saldo dostępne", 	// current balance in player bank account
};

STR16 pMercDeadString[] =
{
	u"%s nie żyje.",
};


STR16 pDayStrings[] =
{
	u"Dzień",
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
	L"Pomoc",
	L"Psych Pro Inc",
	L"Speck",
	L"R.I.S.",		//5
	L"Barry",
	L"Blood",
	L"Lynx",
	L"Grizzly",
	L"Vicki",			//10
	L"Trevor",
	L"Grunty",
	L"Ivan",
	L"Steroid",
	L"Igor",			//15
	L"Shadow",
	L"Red",
	L"Reaper",
	L"Fidel",
	L"Fox",				//20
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
	L"Stephen",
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
	L"M.I.S. Ubezpieczenia",	
	L"Bobby Rays",
	L"Kingpin",
	L"John Kulba",
	L"A.I.M.",
};
*/

// next/prev strings

STR16 pTraverseStrings[] =
{
  u"Poprzedni",
  u"Następny",
};

// new mail notify string 

STR16 pNewMailStrings[] =
{
 u"Masz nową pocztę...",
};


// confirm player's intent to delete messages

STR16 pDeleteMailStrings[] =
{
 u"Usunąć wiadomość?",
 u"Usunąć wiadomość?",
};


// the sort header strings

STR16 pEmailHeaders[] =
{
 	u"Od:",
 	u"Temat:",
 	u"Dzień:",
};

// email titlebar text

STR16 pEmailTitleText[] =
{
 	u"Skrzynka odbiorcza",
};


// the financial screen strings
STR16 pFinanceTitle[] =
{
	u"Księgowy Plus",		//the name we made up for the financial program in the game
};

STR16 pFinanceSummary[] =
{
	u"Wypłata:", 				// credit (subtract from) to player's account
	u"Wpłata:", 				// debit (add to) to player's account
	u"Wczorajsze wpływy:",
	u"Wczorajsze dodatkowe wpływy:",
	u"Wczorajsze wydatki:",
	u"Saldo na koniec dnia:",
	u"Dzisiejsze wpływy:",
	u"Dzisiejsze dodatkowe wpływy:",
	u"Dzisiejsze wydatki:",
	u"Saldo dostępne:",
	u"Przewidywane wpływy:",
	u"Przewidywane saldo:", 		// projected balance for player for tommorow
};


// headers to each list in financial screen

STR16 pFinanceHeaders[] =
{
	u"Dzień", 					// the day column
	u"Ma", 				// the credits column
	u"Winien",				// the debits column
	u"Transakcja", 			// transaction type - see TransactionText below
	u"Saldo", 				// balance at this point in time
	u"Strona", 				// page number
	u"Dzień (dni)", 		// the day(s) of transactions this page displays 
};


STR16 pTransactionText[] =
{
	u"Narosłe odsetki",			// interest the player has accumulated so far
	u"Anonimowa wpłata",
	u"Koszt transakcji", 
	u"Wynajęto -", 				// Merc was hired
	u"Zakupy u Bobby'ego Ray'a", 		// Bobby Ray is the name of an arms dealer
	u"Uregulowanie rachunków w M.E.R.C.",
	u"Zastaw na życie dla - %s", 		// medical deposit for merc
	u"Analiza profilu w IMP", 		// IMP is the acronym for International Mercenary Profiling
	u"Ubezpieczneie dla - %s", 
	u"Redukcja ubezp. dla - %s",
	u"Przedł. ubezp. dla - %s", 				// johnny contract extended
	u"Anulowano ubezp. dla - %s", 
	u"Odszkodowanie za - %s", 		// insurance claim for merc
	u"1 dzień", 				// merc's contract extended for a day
	u"1 tydzień", 				// merc's contract extended for a week
	u"2 tygodnie", 				// ... for 2 weeks
	u"Przychód z kopalni", 
	u"", //String nuked
	u"Zakup kwiatów",
	u"Pełny zwrot zastawu za - %s",
	u"Częściowy zwrot zastawu za - %s",
	u"Brak zwrotu zastawu za - %s",
	u"Zapłata dla - %s",		// %s is the name of the npc being paid
	u"Transfer funduszy do - %s", 			// transfer funds to a merc
	u"Transfer funduszy od - %s", 		// transfer funds from a merc
	u"Samoobrona w - %s", // initial cost to equip a town's militia
	u"Zakupy u - %s.",	//is used for the Shop keeper interface.  The dealers name will be appended to the end of the string.
	u"%s wpłacił(a) pieniądze.",
	u"Sprzedano rzecz(y) miejscowym",
	u"Wykorzystanie Placówki", // HEADROCK HAM 3.6	
	u"Utrzymanie Samoobr.", // HEADROCK HAM 3.6
	u"Ransom for released prisoners",	// Flugente: prisoner system TODO.Translate
	u"WHO data subscription",	// Flugente: disease TODO.Translate
	u"Payment to Kerberus",	// Flugente: PMC
};

STR16 pTransactionAlternateText[] =
{
	u"Ubezpieczenie dla -", 				// insurance for a merc
	u"Przedł. kontrakt z - %s o 1 dzień.", 				// entend mercs contract by a day
	u"Przedł. kontrakt z - %s o 1 tydzień.",
	u"Przedł. kontrakt z - %s o 2 tygodnie.",
};

// helicopter pilot payment 

STR16 pSkyriderText[] =
{
	u"Skyriderowi zapłacono %d$", 			// skyrider was paid an amount of money
	u"Skyriderowi trzeba jeszcze zapłacić %d$", 		// skyrider is still owed an amount of money
	u"Skyrider zatankował",	// skyrider has finished refueling
	u"",//unused
	u"",//unused
	u"Skyrider jest gotów do kolejnego lotu.", // Skyrider was grounded but has been freed
	u"Skyrider nie ma pasażerów. Jeśli chcesz przetransportować najemników, zmień ich przydział na POJAZD/HELIKOPTER.",
};


// strings for different levels of merc morale

STR16 pMoralStrings[] =
{
 u"Świetne", 
 u"Dobre",
 u"Stabilne",
 u"Słabe",
 u"Panika",
 u"Złe",
};

// Mercs equipment has now arrived and is now available in Omerta or Drassen.

STR16 pLeftEquipmentString[] =
{ 
	u"%s - jego/jej sprzęt jest już w Omercie( A9 ).", 
	u"%s - jego/jej sprzęt jest już w Drassen( B13 ).",
};

// Status that appears on the Map Screen

STR16 pMapScreenStatusStrings[] =
{
	u"Zdrowie",
	u"Energia",
	u"Morale",
	u"Stan",	// the condition of the current vehicle (its "health")
	u"Paliwo",	// the fuel level of the current vehicle (its "energy")
	u"Poison",	// TODO.Translate
	u"Water",		// drink level
	u"Food",		// food level
};


STR16 pMapScreenPrevNextCharButtonHelpText[] =
{
	u"Poprzedni najemnik (|S|t|r|z|a|ł|k|a |w |l|e|w|o)", 			// previous merc in the list
	u"Następny najemnik (|S|t|r|z|a|ł|k|a |w |p|r|a|w|o)", 				// next merc in the list
};


STR16 pEtaString[] =
{
	u"PCP:", 				// eta is an acronym for Estimated Time of Arrival
};

STR16 pTrashItemText[] =
{
	u"Więcej tego nie zobaczysz. Czy na pewno chcesz to zrobić?", 	// do you want to continue and lose the item forever
	u"To wygląda na coś NAPRAWDĘ ważnego. Czy NA PEWNO chcesz to zniszczyć?", // does the user REALLY want to trash this item
};


STR16 pMapErrorString[] = 
{
	u"Oddział nie może się przemieszczać, jeśli któryś z najemników śpi.",

//1-5
	u"Najpierw wyprowadź oddział na powierzchnię.",
	u"Rozkazy przemieszczenia? To jest sektor wroga!",
	u"Aby podróżować najemnicy muszą być przydzieleni do oddziału lub pojazdu.",
	u"Nie masz jeszcze ludzi.", 		// you have no members, can't do anything 
	u"Najemnik nie może wypełnić tego rozkazu.",			 		// merc can't comply with your order
//6-10
	u"musi mieć eskortę, aby się przemieszczać. Umieść go w oddziale z eskortą.", // merc can't move unescorted .. for a male
	u"musi mieć eskortę, aby się przemieszczać. Umieść ją w oddziale z eskortą.", // for a female
	u"Najemnik nie przybył jeszcze do %s!",
	u"Wygląda na to, że trzeba wpierw uregulować sprawy kontraktu.",
	u"Nie można przemieścić najemnika. Trwa nalot powietrzny.",
//11-15
	u"Rozkazy przemieszczenia? Trwa walka!",
	u"Zaatakowały cię dzikie koty, w sektorze %s!",
	u"W sektorze %s znajduje się coś, co wygląda na legowisko dzikich kotów!", 
	u"", 
	u"Baza rakiet Ziemia-Powietrze w sektorze %s została przejęta.",
//16-20
	u"%s - kopalnia została przejęta. Twój dzienny przychód został zredukowany do %s.",
	u"Nieprzyjaciel bezkonfliktowo przejął sektor %s.",
	u"Przynajmniej jeden z twoich najemników nie został do tego przydzielony.",
	u"%s nie może się przyłączyć, ponieważ %s jest pełny",
	u"%s nie może się przyłączyć, ponieważ %s jest zbyt daleko.",
//21-25
	u"%s - kopalnia została przejęta przez siły Deidranny!",
	u"Siły wroga właśnie zaatakowały bazę rakiet Ziemia-Powietrze w - %s.",
	u"Siły wroga właśnie zaatakowały - %s.",
	u"Właśnie zauważono siły wroga w - %s.",
	u"Siły wroga właśnie przejęły - %s.",
//26-30
	u"Przynajmniej jeden z twoich najemników nie mógł się położyć spać.",
	u"Przynajmniej jeden z twoich najemników nie mógł wstać.",
	u"Oddziały samoobrony nie pojawią się dopóki nie zostaną wyszkolone.",
	u"%s nie może się w tej chwili przemieszczać.",
	u"Żołnierze samoobrony, którzy znajdują się poza granicami miasta, nie mogą być przeniesieni do innego sektora.",
//31-35
	u"Nie możesz trenować samoobrony w - %s.",
	u"Pusty pojazd nie może się poruszać!",
	u"%s ma zbyt wiele ran by podróżować!",
	u"Musisz wpierw opuścić muzeum!",
	u"%s nie żyje!",
//36-40
	u"%s nie może się zamienić z - %s, ponieważ się porusza",
	u"%s nie może w ten sposób wejśc do pojazdu",
	u"%s nie może się dołączyć do - %s",
	u"Nie możesz kompresować czasu dopóki nie zatrudnisz sobie kilku nowych najemników!",
	u"Ten pojazd może się poruszać tylko po drodze!",
//41-45
	u"Nie można zmieniać przydziału najemników, którzy są w drodze",
	u"Pojazd nie ma paliwa!",
	u"%s jest zbyt zmęczony(na) by podróżować.",
	u"Żaden z pasażerów nie jest w stanie kierować tym pojazdem.",
	u"Jeden lub więcej członków tego oddziału nie może się w tej chwili przemieszczać.",
//46-50
	u"Jeden lub więcej INNYCH członków tego oddziału nie może się w tej chwili przemieszczać.",
	u"Pojazd jest uszkodzony!",
	u"Pamiętaj, że w jednym sektorze tylko dwóch najemników może trenować żołnierzy samoobrony.",
	u"Robot nie może się poruszać bez operatora. Umieść ich razem w jednym oddziale.",
};


// help text used during strategic route plotting
STR16 pMapPlotStrings[] =
{
	u"Kliknij ponownie sektor docelowy, aby zatwierdzić trasę podróży, lub kliknij inny sektor, aby ją wydłużyć.",
	u"Trasa podróży zatwierdzona.",
	u"Cel podróży nie został zmieniony.",
	u"Trasa podróży została anulowana.",
	u"Trasa podróży została skrócona.",
};


// help text used when moving the merc arrival sector
STR16 pBullseyeStrings[] =
{
	u"Kliknij sektor, do którego mają przylatywać najemnicy.",
	u"Dobrze. Przylatujący najemnicy będą zrzucani w %s",
	u"Najemnicy nie mogą tu przylatywać. Przestrzeń powietrzna nie jest zabezpieczona!",
	u"Anulowano. Sektor zrzutu nie został zmieniony.",
	u"Przestrzeń powietrzna nad %s nie jest już bezpieczna! Sektor zrzutu został przesunięty do %s.",
};


// help text for mouse regions

STR16 pMiscMapScreenMouseRegionHelpText[] =
{
	u"Otwórz wyposażenie (|E|n|t|e|r)",
	u"Zniszcz przedmiot",
	u"Zamknij wyposażenie (|E|n|t|e|r)",
};



// male version of where equipment is left
STR16 pMercHeLeaveString[] =
{
	u"Czy %s ma zostawić swój sprzęt w sektorze, w którym się obecnie znajduje (%s), czy w (%s), skąd odlatuje?",
	u"%s wkrótce odchodzi i zostawi swój sprzęt w (%s).",
};


// female version
STR16 pMercSheLeaveString[] =
{
	u"Czy %s ma zostawić swój sprzęt w sektorze, w którym się obecnie znajduje (%s), czy w (%s), skąd odlatuje? ",
	u"%s wkrótce odchodzi i zostawi swój sprzęt w (%s.",
};


STR16 pMercContractOverStrings[] =
{
	u" zakończył kontrakt więc wyjechał.", 		// merc's contract is over and has departed
	u" zakończyła kontrakt więc wyjechała.", 		// merc's contract is over and has departed
	u" - jego kontrakt został zerwany więc odszedł.", 		// merc's contract has been terminated
	u" - jej kontrakt został zerwany więc odeszła.",		// merc's contract has been terminated
	u"Masz za duży dług wobec M.E.R.C. więc %s odchodzi.", // Your M.E.R.C. account is invalid so merc left
};

// Text used on IMP Web Pages

// WDS: Allow flexible numbers of IMPs of each sex
//    note: I only updated the English text to remove "three" below
STR16 pImpPopUpStrings[] =
{
	u"Nieprawidłowy kod dostępu",
	u"Czy na pewno chcesz wznowić proces określenia profilu?",
	u"Wprowadź nazwisko oraz płeć",
	u"Wstępna kontrola stanu twoich finansów wykazała, że nie stać cię na analizę profilu.",
	u"Opcja tym razem nieaktywna.",
	u"Aby wykonać profil, musisz mieć miejsce dla przynajmniej jednego członka załogi.",
	u"Profil został już wykonany.",
	u"Nie można załadować postaci I.M.P. z dysku.",
	u"Wykorzystałeś już maksymalną liczbę postaci I.M.P.",
	u"Masz już w oddziale trzy postacie I.M.P. tej samej płci.",					//L"You have already the maximum number of I.M.P characters with that gender on your team.",  BYŁo ->>L"You have already three I.M.P characters with the same gender on your team.",
	u"Nie stać cię na postać I.M.P.",	// 10
	u"Nowa postać I.M.P. dołączyła do oddziału.",
	u"You have already selected the maximum number of traits.",	// TODO.Translate
};


// button labels used on the IMP site

STR16 pImpButtonText[] =
{
	u"O Nas", 			// about the IMP site
	u"ZACZNIJ", 			// begin profiling
	u"Umiejętności", 		// personality section
	u"Atrybuty", 		// personal stats/attributes section
	u"Appearance", 			// changed from portrait
	u"Głos %d", 			// the voice selection
	u"Gotowe", 			// done profiling
	u"Zacznij od początku", 		// start over profiling
	u"Tak, wybieram tą odpowiedź.", 
	u"Tak", 
	u"Nie",
	u"Skończone", 			// finished answering questions
	u"Poprz.", 			// previous question..abbreviated form
	u"Nast.", 			// next question
	u"TAK, JESTEM.", 		// yes, I am certain 
	u"NIE, CHCĘ ZACZĄĆ OD NOWA.", // no, I want to start over the profiling process
	u"TAK",
	u"NIE",
	u"Wstecz", 			// back one page
	u"Anuluj", 			// cancel selection
	u"Tak.",
	u"Nie, Chcę spojrzeć jeszcze raz.",
	u"Rejestr", 			// the IMP site registry..when name and gender is selected
	u"Analizuję...", 			// analyzing your profile results
	u"OK",
	u"Postać", // Change from "Voice"
	u"Brak",
};

STR16 pExtraIMPStrings[] =
{
	// These texts have been also slightly changed 
	u"Po wybraniu twoich cech pora wybrać twoje umiejętności.",
	u"Wybierz twoje atrybuty.",
	u"Aby dokonać prawdziwego profilowania wybież portret, głos i kolory.",
	u"Teraz, po wybraniu wyglądu, przejdź do analizy postaci.",
};

STR16 pFilesTitle[] =
{
	u"Przeglądarka plików",
};

STR16 pFilesSenderList[] =
{
	u"Raport Rozp.", 		// the recon report sent to the player. Recon is an abbreviation for reconissance
	u"Intercept #1", 		// first intercept file .. Intercept is the title of the organization sending the file...similar in function to INTERPOL/CIA/KGB..refer to fist record in files.txt for the translated title
	u"Intercept #2",	   // second intercept file
	u"Intercept #3",			 // third intercept file
	u"Intercept #4", // fourth intercept file
	u"Intercept #5", // fifth intercept file
	u"Intercept #6", // sixth intercept file
};

// Text having to do with the History Log

STR16 pHistoryTitle[] =
{
	u"Historia",
};

STR16 pHistoryHeaders[] =
{
	u"Dzień", 			// the day the history event occurred
	u"Strona", 			// the current page in the history report we are in
	u"Dzień", 			// the days the history report occurs over
	u"Położenie", 			// location (in sector) the event occurred
	u"Zdarzenie", 			// the event label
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
	L"%s najęty(ta) w A.I.M.", 										// merc was hired from the aim site
	L"%s najęty(ta) w M.E.R.C.", 									// merc was hired from the aim site
	L"%s ginie.", 															// merc was killed
	L"Uregulowano rachunki w M.E.R.C.",								// paid outstanding bills at MERC
	L"Przyjęto zlecenie od Enrico Chivaldori",	
	//6-10
	L"Profil IMP wygenerowany",
	L"Podpisano umowę ubezpieczeniową dla %s.", 				// insurance contract purchased
	L"Anulowano umowę ubezpieczeniową dla %s.", 				// insurance contract canceled
	L"Wypłata ubezpieczenia za %s.", 							// insurance claim payout for merc
	L"Przedłużono kontrakt z: %s o 1 dzień.", 						// Extented "mercs name"'s for a day
	//11-15
	L"Przedłużono kontrakt z: %s o 1 tydzień.", 					// Extented "mercs name"'s for a week
	L"Przedłużono kontrakt z: %s o 2 tygodnie.", 					// Extented "mercs name"'s 2 weeks
	L"%s zwolniony(na).", 													// "merc's name" was dismissed.
	L"%s odchodzi.", 																		// "merc's name" quit.
	L"przyjęto zadanie.", 															// a particular quest started
	//16-20
	L"zadanie wykonane.",
	L"Rozmawiano szefem kopalni %s",									// talked to head miner of town
	L"Wyzwolono - %s",
	L"Użyto kodu Cheat",
	L"Żywność powinna być jutro w Omercie",
	//21-25
	L"%s odchodzi, aby wziąć ślub z Darylem Hickiem",
	L"Wygasł kontrakt z - %s.",
	L"%s zrekrutowany(na).",
	L"Enrico narzeka na brak postępów",
	L"Walka wygrana",
	//26-30
	L"%s - w kopalni kończy się ruda",
	L"%s - w kopalni skończyła się ruda",
	L"%s - kopalnia została zamknięta",
	L"%s - kopalnia została otwarta",
	L"Informacja o więzieniu zwanym Tixa.",
	//31-35
	L"Informacja o tajnej fabryce broni zwanej Orta.",
	L"Naukowiec w Orcie ofiarował kilka karabinów rakietowych.",
	L"Królowa Deidranna robi użytek ze zwłok.",
	L"Frank opowiedział o walkach w San Monie.",
	L"Pewien pacjent twierdzi, że widział coś w kopalni.",
	//36-40
	L"Gość o imieniu Devin sprzedaje materiały wybuchowe.",
	L"Spotkanie ze sławynm eks-najemnikiem A.I.M. - Mike'iem!",
	L"Tony handluje bronią.",
	L"Otrzymano karabin rakietowy od sierżanta Krotta.",
	L"Dano Kyle'owi akt własności sklepu Angela.",
	//41-45
	L"Madlab zaoferował się zbudować robota.",
	L"Gabby potrafi zrobić miksturę chroniącą przed robakami.",
	L"Keith wypadł z interesu.",
	L"Howard dostarczał cyjanek królowej Deidrannie.",
	L"Spotkanie z handlarzem Keithem w Cambrii.",
	//46-50
	L"Spotkanie z aptekarzem Howardem w Balime",
	L"Spotkanie z Perko, prowadzącym mały warsztat.",
	L"Spotkanie z Samem z Balime - prowadzi sklep z narzędziami.",
	L"Franz handluje sprzętem elektronicznym.",
	L"Arnold prowadzi warsztat w Grumm.",
	//51-55
	L"Fredo naprawia sprzęt elektroniczny w Grumm.",
	L"Otrzymano darowiznę od bogatego gościa w Balime.",
	L"Spotkano Jake'a, który prowadzi złomowisko.",
	L"Jakiś włóczęga dał nam elektroniczną kartę dostępu.",
	L"Przekupiono Waltera, aby otworzył drzwi do piwnicy.",
	//56-60
	L"Dave oferuje darmowe tankowania, jeśli będzie miał paliwo.",
	L"Greased Pablo's palms.",
	L"Kingpin trzyma pieniądze w kopalni w San Mona.",
	L"%s wygrał(a) walkę",
	L"%s przegrał(a) walkę",
	//61-65
	L"%s zdyskwalifikowany(na) podczas walki",
	L"Znaleziono dużo pieniędzy w opuszczonej kopalni.",
	L"Spotkano zabójcę nasłanego przez Kingpina.",
	L"Utrata kontroli nad sektorem",				//ENEMY_INVASION_CODE
	L"Sektor obroniony",
	//66-70
	L"Przegrana bitwa",							//ENEMY_ENCOUNTER_CODE
	L"Fatalna zasadzka",						//ENEMY_AMBUSH_CODE
	L"Usunieto zasadzkę wroga",
	L"Nieudany atak",			//ENTERING_ENEMY_SECTOR_CODE
	L"Udany atak!",
	//71-75
	L"Stworzenia zaatakowały",			//CREATURE_ATTACK_CODE
	L"Zabity(ta) przez dzikie koty",			//BLOODCAT_AMBUSH_CODE
	L"Wyrżnięto dzikie koty",
	L"%s zabity(ta)",
	L"Przekazano Carmenowi głowę terrorysty",
	//76-80
	L"Slay odszedł",
	L"Zabito: %s",
	L"Spotkanie z Waldo - mechanikiem lotniczym.",
	L"Rozpoczęto naprawę helikoptera. Szacowany czas: %d godzin(y).",
};
*/

STR16 pHistoryLocations[] =
{
	u"N/D",						// N/A is an acronym for Not Applicable
};

// icon text strings that appear on the laptop

STR16 pLaptopIcons[] =
{
	u"E-mail",
	u"Sieć",
	u"Finanse",
	u"Personel",
	u"Historia",
	u"Pliki",
	u"Zamknij",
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
	u"Pogrzeby",
	u"Kwiaty",
	u"Ubezpieczenia",
	u"Anuluj",
	u"Encyclopedia",
	u"Briefing Room",
	u"Campaign History",	// TODO.Translate
	u"MeLoDY",
	u"WHO",
	u"Kerberus",
};

STR16 pBookmarkTitle[] =
{
	u"Ulubione",
	u"Aby w przyszłości otworzyć to menu, kliknij prawym klawiszem myszy.",
};

// When loading or download a web page

STR16 pDownloadString[] =
{
	u"Ładowanie strony...",
	u"Otwieranie strony...",
};

//This is the text used on the bank machines, here called ATMs for Automatic Teller Machine

STR16 gsAtmSideButtonText[] =
{
	u"OK",
	u"Weź", 			// take money from merc
	u"Daj", 			// give money to merc
	u"Anuluj", 			// cancel transaction
	u"Skasuj", 			// clear amount being displayed on the screen
};

STR16 gsAtmStartButtonText[] =
{
	u"Transfer $", 		// transfer money to merc -- short form
	u"Atrybuty", 			// view stats of the merc
	u"Wyposażenie", 			// view the inventory of the merc
	u"Zatrudnienie",
};

STR16 sATMText[ ]=
{
	u"Przesłać fundusze?", 		// transfer funds to merc?
	u"OK?", 			// are we certain?
	u"Wprowadź kwotę", 		// enter the amount you want to transfer to merc
	u"Wybierz typ", 		// select the type of transfer to merc
	u"Brak środków", 	// not enough money to transfer to merc
	u"Kwota musi być podzielna przez $10", // transfer amount must be a multiple of $10
};

// Web error messages. Please use foreign language equivilant for these messages. 
// DNS is the acronym for Domain Name Server
// URL is the acronym for Uniform Resource Locator

STR16 pErrorStrings[] =
{
	u"Błąd",
	u"Serwer nie posiada DNS.",	
	u"Sprawdź adres URL i spróbuj ponownie.",
	u"OK",
	u"Niestabilne połączenie z Hostem. Transfer może trwać dłużej.",
};


STR16 pPersonnelString[] =
{
	u"Najemnicy:", 			// mercs we have
};


STR16 pWebTitle[ ]=
{
	u"sir-FER 4.0",		// our name for the version of the browser, play on company name
};


// The titles for the web program title bar, for each page loaded

STR16 pWebPagesTitles[] =
{
	u"A.I.M.",
	u"A.I.M. Członkowie",
	u"A.I.M. Portrety",		// a mug shot is another name for a portrait
	u"A.I.M. Lista",
	u"A.I.M.",
	u"A.I.M. Weterani",
	u"A.I.M. Polisy",
	u"A.I.M. Historia",
	u"A.I.M. Linki",
	u"M.E.R.C.",
	u"M.E.R.C. Konta",
	u"M.E.R.C. Rejestracja",
	u"M.E.R.C. Indeks",
	u"Bobby Ray's",
	u"Bobby Ray's - Broń",
	u"Bobby Ray's - Amunicja",
	u"Bobby Ray's - Pancerz",
	u"Bobby Ray's - Różne",							//misc is an abbreviation for miscellaneous				
	u"Bobby Ray's - Używane",
	u"Bobby Ray's - Zamówienie pocztowe",
	u"I.M.P.",
	u"I.M.P.",
	u"United Floral Service",
	u"United Floral Service - Galeria",
	u"United Floral Service - Zamówienie",
	u"United Floral Service - Galeria kartek",
	u"Malleus, Incus & Stapes - Brokerzy ubezpieczeniowi",
	u"Informacja",
	u"Kontrakt",
	u"Uwagi",
	u"McGillicutty - Zakład pogrzebowy",
	u"",
	u"Nie odnaleziono URL.",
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
	u"Bobby Ray's - Ostatnie dostawy",
	u"Encyclopedia",
	u"Encyclopedia - Dane",
	u"Briefing Room",
	u"Briefing Room - Dane",
	u"Briefing Room",
	u"A.I.M. Weterani",
};

STR16 pShowBookmarkString[] =
{
	u"Sir-Pomoc",
	u"Kliknij ponownie Sieć by otworzyć menu Ulubione.",
};

STR16 pLaptopTitles[] =
{
	u"Poczta",
	u"Przeglądarka plików",
	u"Personel",
	u"Księgowy Plus",
	u"Historia",
};

STR16 pPersonnelDepartedStateStrings[] =
{
	//reasons why a merc has left.
	u"Śmierć w akcji",
	u"Zwolnienie",
	u"Inny",
	u"Małżeństwo",
	u"Koniec kontraktu",
	u"Rezygnacja",
};
// personnel strings appearing in the Personnel Manager on the laptop

STR16 pPersonelTeamStrings[] =
{
	u"Bieżący oddział",
	u"Wyjazdy",
	u"Koszt dzienny:",
	u"Najwyższy koszt:",
	u"Najniższy koszt:",
	u"Śmierć w akcji:",
	u"Zwolnienie:",
	u"Inny:",
};


STR16 pPersonnelCurrentTeamStatsStrings[] =
{
	u"Najniższy",
	u"Średni",
	u"Najwyższy",
};


STR16 pPersonnelTeamStatsStrings[] =
{
	u"ZDR",
	u"ZWN",
	u"ZRCZ",
	u"SIŁA",
	u"DOW",
	u"INT",
	u"DOŚW",
	u"STRZ",
	u"MECH",
	u"WYB",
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
	u"Kontrakt",
};

// text that appears on the update panel buttons

STR16 pUpdatePanelButtons[] =
{
	u"Dalej",
	u"Stop",
};

// Text which appears when everyone on your team is incapacitated and incapable of battle

CHAR16 LargeTacticalStr[][ LARGE_STRING_LENGTH ] =
{
	u"Pokonano cię w tym sektorze!",
	u"Wróg nie zna litości i pożera was wszystkich!",
	u"Nieprzytomni członkowie twojego oddziału zostali pojmani!",
	u"Członkowie twojego oddziału zostali uwięzieni.",
};


//Insurance Contract.c
//The text on the buttons at the bottom of the screen.

STR16			InsContractText[] = 
{ 
	u"Wstecz",
	u"Dalej",
	u"Akceptuję",
	u"Skasuj",
};



//Insurance Info
// Text on the buttons on the bottom of the screen

STR16		InsInfoText[] = 
{ 
	u"Wstecz", 
	u"Dalej"
};



//For use at the M.E.R.C. web site. Text relating to the player's account with MERC

STR16			MercAccountText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Autoryzacja",
	u"Strona główna",
	u"Konto #:",
	u"Najemnik",
	u"Dni",
	u"Stawka",	//5
	u"Opłata",
	u"Razem:",
	u"Czy na pewno chcesz zatwierdzić płatność: %s?",		//the %s is a string that contains the dollar amount ( ex. "$150" )
};

// Merc Account Page buttons
STR16			MercAccountPageText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Wstecz",
	u"Dalej",
};

//For use at the M.E.R.C. web site. Text relating a MERC mercenary


STR16			MercInfo[] =
{
	u"Zdrowie",
	u"Zwinność",
	u"Sprawność",
	u"Siła",
	u"Um. dowodz.",
	u"Inteligencja",
	u"Poz. doświadczenia",
	u"Um. strzeleckie",
	u"Zn. mechaniki",
	u"Mat. wybuchowe",
	u"Wiedza medyczna",

	u"Poprzedni",
	u"Najmij",
	u"Następny",
	u"Dodatkowe informacje",
	u"Strona główna",
	u"Najęty",
	u"Koszt:",
	u"Dziennie",
	u"Gear:", // TODO.Translate
	u"Razem:",
	u"Nie żyje",

	u"You have a full team of mercs already.", // TODO.Translate
	u"Weź sprzęt?",
	u"Niedostępny",
	u"Unsettled Bills", // TODO.Translate
	u"Bio", // TODO.Translate
	u"Inv",
};



// For use at the M.E.R.C. web site. Text relating to opening an account with MERC

STR16			MercNoAccountText[] =
{
	//Text on the buttons at the bottom of the screen
	u"Otwórz konto",
	u"Anuluj",
	u"Nie posiadasz konta. Czy chcesz sobie założyć?"
};



// For use at the M.E.R.C. web site. MERC Homepage

STR16			MercHomePageText[] =
{
	//Description of various parts on the MERC page
	u"Speck T. Kline, założyciel i właściciel",
	u"Aby otworzyć konto naciśnij tu",
	u"Aby zobaczyć konto naciśnij tu",
	u"Aby obejrzeć akta naciśnij tu",
	// The version number on the video conferencing system that pops up when Speck is talking
	u"Speck Com v3.2",
	u"Transfer failed. No funds available.",	// TODO.Translate
};

// For use at MiGillicutty's Web Page.

STR16			sFuneralString[] =
{
	u"Zakład pogrzebowy McGillicutty, pomaga rodzinom pogrążonym w smutku od 1983.",
	u"Kierownik, były najemnik A.I.M. Murray \'Pops\' McGillicutty jest doświadczonym pracownikiem zakładu pogrzebowego.",
	u"Przez całe życie obcował ze śmiercią, 'Pops' wie jak trudne są te chwile.",
	u"Zakład pogrzebowy McGillicutty oferuje szeroki zakres usług, od duchowego wsparcia po rekonstrukcję silnie zniekształconych zwłok.",
	u"Pozwól by McGillicutty ci pomógł a twój ukochany będzie spoczywał w pokoju.",

	// Text for the various links available at the bottom of the page
	u"WYŚLIJ KWIATY",
	u"KOLEKCJA TRUMIEN I URN",
	u"USŁUGI KREMA- CYJNE",
	u"USŁUGI PLANOWANIA POGRZEBU",
	u"KARTKI POGRZE- BOWE",

	// The text that comes up when you click on any of the links ( except for send flowers ).
	u"Niestety, z powodu śmierci w rodzinie, nie działają jeszcze wszystkie elementy tej strony.",
	u"Przepraszamy za powyższe uniedogodnienie."
};

// Text for the florist Home page

STR16			sFloristText[] = 
{
	//Text on the button on the bottom of the page

	u"Galeria",

	//Address of United Florist

	u"\"Zrzucamy z samolotu w dowolnym miejscu\"",
	u"1-555-POCZUJ-MNIE",
	u"333 Dr Nos, Miasto Nasion, CA USA 90210",
	u"http://www.poczuj-mnie.com",

	// detail of the florist page

	u"Działamy szybko i sprawnie!",	
	u"Gwarantujemy dostawę w dowolny punkt na Ziemi, następnego dnia po złożeniu zamówienia!",
	u"Oferujemy najniższe ceny na świecie!",	
	u"Pokaż nam ofertę z niższą ceną, a dostaniesz w nagrodę tuzin róż, za darmo!",
	u"Latająca flora, fauna i kwiaty od 1981.",
	u"Nasz ozdobiony bombowiec zrzuci twój bukiet w promieniu co najwyżej dziesięciu mil od żądanego miejsca. Kiedy tylko zechcesz!",
	u"Pozwól nam zaspokoić twoje kwieciste fantazje.",
	u"Bruce, nasz światowej renomy projektant bukietów, zerwie dla ciebie najświeższe i najwspanialsze kwiaty z naszej szklarni.",
	u"I pamiętaj, jeśli czegoś nie mamy, możemy to szybko zasadzić!"
};



//Florist OrderForm

STR16			sOrderFormText[] = 
{
	//Text on the buttons

	u"Powrót",
	u"Wyślij",
	u"Skasuj",
	u"Galeria",

	u"Nazwa bukietu:",
	u"Cena:",			//5
	u"Zamówienie numer:",
	u"Czas dostawy",
	u"nast. dnia",
	u"dostawa gdy to będzie możliwe",
	u"Miejsce dostawy",			//10
	u"Dodatkowe usługi",
	u"Zgnieciony bukiet($10)",
	u"Czarne Róże($20)",
	u"Zwiędnięty bukiet($10)",
	u"Ciasto owocowe (jeżeli będzie)($10)",		//15
	u"Osobiste kondolencje:",
	u"Ze względu na rozmiar karteczek, tekst nie może zawierać więcej niż 75 znaków.",
	u"...możesz też przejrzeć nasze",

	u"STANDARDOWE KARTKI",	
	u"Informacja o rachunku",//20

	//The text that goes beside the area where the user can enter their name

	u"Nazwisko:",
};




//Florist Gallery.c

STR16		sFloristGalleryText[] =
{
	//text on the buttons

	u"Poprz.",	//abbreviation for previous
	u"Nast.",	//abbreviation for next

	u"Kliknij wybraną pozycję aby złożyć zamówienie.",
	u"Uwaga: $10 dodatkowej opłaty za zwiędnięty lub zgnieciony bukiet.",

	//text on the button

	u"Główna",
};

//Florist Cards

STR16			sFloristCards[] =
{
	u"Kliknij swój wybór",
	u"Wstecz"
};



// Text for Bobby Ray's Mail Order Site

STR16			BobbyROrderFormText[] = 
{
	u"Formularz zamówienia",				//Title of the page
	u"Ilość",					// The number of items ordered
	u"Waga (%s)",			// The weight of the item
	u"Nazwa",				// The name of the item
	u"Cena",				// the item's weight
	u"Wartość",				//5	// The total price of all of items of the same type
	u"W sumie",				// The sub total of all the item totals added
	u"Transport",		// S&H is an acronym for Shipping and Handling 
	u"Razem",			// The grand total of all item totals + the shipping and handling
	u"Miejsce dostawy",	
	u"Czas dostawy",			//10	// See below
	u"Koszt (za %s.)",			// The cost to ship the items
	u"Ekspres - 24h",			// Gets deliverd the next day
	u"2 dni robocze",			// Gets delivered in 2 days
	u"Standardowa dostawa",			// Gets delivered in 3 days
	u" Wyczyść",//15			// Clears the order page
	u" Akceptuję",			// Accept the order
	u"Wstecz",				// text on the button that returns to the previous page
	u"Strona główna",				// Text on the button that returns to the home page
	u"* oznacza używane rzeczy",		// Disclaimer stating that the item is used
	u"Nie stać cię na to.",		//20	// A popup message that to warn of not enough money
	u"<BRAK>",				// Gets displayed when there is no valid city selected
	u"Miejsce docelowe przesyłki: %s. Potwierdzasz?",		// A popup that asks if the city selected is the correct one
	u"Waga przesyłki*",			// Displays the weight of the package
	u"* Min. Waga",				// Disclaimer states that there is a minimum weight for the package
	u"Dostawy",
};

STR16			BobbyRFilter[] =
{
	// Guns
	u"Pistolet",
	u"Pistolet maszynowy",
	u"Karabin maszynowy",
	u"Karabin",
	u"Karabin snajperski",
	u"Karabin bojowy",
	u"Lekki karabin maszynowy",
	u"Strzelba",
	u"Inny",

	// Ammo
	u"Pistolet",
	u"Pistolet maszynowy",
	u"Karabin maszynowy",
	u"Karabin",
	u"Karabin snajperski",
	u"Karabin bojowy",
	u"Lekki karabin maszynowy",
	u"Strzelba",

	// Used
	u"Broń",
	u"Pancerz",
	u"Oporządzenie",
	u"Różne",

	// Armour
	u"Hełmy",
	u"Kamizelki",
	u"Getry ochronne",
	u"Płytki ceramiczne",

	// Misc
	u"Ostrza",
	u"Noże do rzucania",
	u"Blunt W.", // TODO.Translate
	u"Granaty",
	u"Bomby",
	u"Apteczki",
	u"Ekwipunek",
	u"Na twarz",
	u"Oporządzenie",	//LBE Gear
	u"Optics", // Madd: new BR filters		// TODO.Translate
	u"Grip/LAM",
	u"Muzzle",
	u"Stock",
	u"Mag/Trig.",
	u"Other Att.",
	u"Inne",
};


// This text is used when on the various Bobby Ray Web site pages that sell items

STR16			BobbyRText[] = 
{
	u"Zamów",				// Title
	// instructions on how to order
	u"Kliknij wybrane towary. Lewym klawiszem zwiększasz ilość towaru, a prawym zmniejszasz. Gdy już skompletujesz swoje zakupy przejdź do formularza zamówienia.",			

	//Text on the buttons to go the various links

	u"Poprzednia",		// 
	u"Broń", 			//3
	u"Amunicja",			//4
	u"Ochraniacze",			//5
	u"Różne",			//6	//misc is an abbreviation for miscellaneous
	u"Używane",			//7
	u"Następna",
	u"FORMULARZ",
	u"Strona główna",			//10

	//The following 2 lines are used on the Ammunition page.  
	//They are used for help text to display how many items the player's merc has
	//that can use this type of ammo

	u"Twój zespół posiada",//11
	u"szt. broni do której pasuje amunicja tego typu", //12

	//The following lines provide information on the items

	u"Waga:",			// Weight of all the items of the same type
	u"Kal:",			// the caliber of the gun
	u"Mag:",			// number of rounds of ammo the Magazine can hold
	u"Zas:",				// The range of the gun
	u"Siła:",				// Damage of the weapon	
	u"CS:",			// Weapon's Rate Of Fire, acronym ROF
	u"PA:",				// Weapon's Action Points, acronym AP
	u"Ogłuszenie:",			// Weapon's Stun Damage
	u"Ochrona:",		// Armour's Protection
	u"Kamuf.:",			// Armour's Camouflage
	u"Koszt:",			// Cost of the item
	u"Na stanie:",			// The number of items still in the store's inventory
	u"Ilość na zamów.:",		// The number of items on order
	u"Uszkodz.",			// If the item is damaged
	u"Waga:",			// the Weight of the item
	u"Razem:",			// The total cost of all items on order
	u"* Stan: %%",		// if the item is damaged, displays the percent function of the item

	//Popup that tells the player that they can only order 10 items at a time
	
	u"Przepraszamy za to utrudnienie, ale na jednym zamówieniu może się znajdować tylko " ,//First part
	u" pozycji! Jeśli potrzebujesz więcej, złóż kolejne zamówienie.",

	// A popup that tells the user that they are trying to order more items then the store has in stock

	u"Przykro nam. Chwilowo nie mamy tego więcej na magazynie. Proszę spróbować później.",

	//A popup that tells the user that the store is temporarily sold out

	u"Przykro nam, ale chwilowo nie mamy tego towaru na magazynie",

};


// Text for Bobby Ray's Home Page

STR16			BobbyRaysFrontText[] =
{
	//Details on the web site

	u"Tu znajdziesz nowości z dziedziny broni i osprzętu wojskowego",
	u"Zaspokoimy wszystkie twoje potrzeby w dziedzinie materiałów wybuchowych",
	u"UŻYWANE RZECZY",

	//Text for the various links to the sub pages

	u"RÓŻNE",
	u"BROŃ",
	u"AMUNICJA",		//5
	u"OCHRANIACZE",

	//Details on the web site

	u"Jeśli MY tego nie mamy, to znaczy, że nigdzie tego nie dostaniesz!",
	u"W trakcie budowy",
};



// Text for the AIM page.
// This is the text used when the user selects the way to sort the aim mercanaries on the AIM mug shot page

STR16			AimSortText[] =
{
	u"Członkowie A.I.M.",				// Title
	// Title for the way to sort
	u"Sortuj wg:",					

	// sort by...

	u"Ceny",
	u"Doświadczenia",
	u"Um. strzeleckich",
	u"Zn. mechaniki",
	u"Zn. mat. wyb.",
	u"Um. med.",
	u"Zdrowie",
	u"Zwinność",
	u"Sprawność",
	u"Siła",
	u"Um. dowodzenia",
	u"Inteligencja",
	u"Nazwisko",

	//Text of the links to other AIM pages

	u"Portrety najemników",
	u"Akta najemnika",
	u"Pokaż galerię byłych członków A.I.M.",

	// text to display how the entries will be sorted

	u"Rosnąco",
	u"Malejąco",
};


//Aim Policies.c
//The page in which the AIM policies and regulations are displayed

STR16		AimPolicyText[] =
{
	// The text on the buttons at the bottom of the page

	u"Poprzednia str.",
	u"Strona główna", 
	u"Przepisy",
	u"Następna str.",
	u"Rezygnuję",
	u"Akceptuję",
};



//Aim Member.c
//The page in which the players hires AIM mercenaries

// Instructions to the user to either start video conferencing with the merc, or to go the mug shot index

STR16			AimMemberText[] =
{
	u"Lewy klawisz myszy",
	u"kontakt z najemnikiem",
	u"Prawy klawisz myszy",
	u"lista portretów",
};

//Aim Member.c
//The page in which the players hires AIM mercenaries

STR16			CharacterInfo[] =
{
	// The various attributes of the merc

	u"Zdrowie",
	u"Zwinność",
	u"Sprawność",
	u"Siła",
	u"Um. dowodzenia",
	u"Inteligencja",
	u"Poziom dośw.",
	u"Um. strzeleckie",
	u"Zn. mechaniki",
	u"Zn. mat. wyb.",
	u"Wiedza med.",				//10

	// the contract expenses' area

	u"Zapłata",
	u"Czas",
	u"1 dzień",
	u"1 tydzień",
	u"2 tygodnie",

	// text for the buttons that either go to the previous merc, 
	// start talking to the merc, or go to the next merc

	u"Poprzedni",
	u"Kontakt",
	u"Następny",

	u"Dodatkowe informacje",				// Title for the additional info for the merc's bio
	u"Aktywni członkowie",		//20		// Title of the page
	u"Opcjonalne wyposażenie:",				// Displays the optional gear cost
	u"gear",			//"gear",	//tais: Displays the optional gear cost in nsgi, this moved and can have only a small room, so just make it "gear" without extra's // TODO.Translate
	u"Wymagany jest zastaw na życie",			// If the merc required a medical deposit, this is displayed
	u"Zestaw nr 1",				// Text on Starting Gear Selection Button 1
	u"Zestaw nr 2",				// Text on Starting Gear Selection Button 2
	u"Zestaw nr 3",				// Text on Starting Gear Selection Button 3
	u"Zestaw nr 4",				// Text on Starting Gear Selection Button 4
	u"Zestaw nr 5",				// Text on Starting Gear Selection Button 5
};


//Aim Member.c
//The page in which the player's hires AIM mercenaries

//The following text is used with the video conference popup

STR16			VideoConfercingText[] =
{
	u"Wartość kontraktu:",				//Title beside the cost of hiring the merc

	//Text on the buttons to select the length of time the merc can be hired

	u"Jeden dzień",										
	u"Jeden tydzień",
	u"Dwa tygodnie",

	//Text on the buttons to determine if you want the merc to come with the equipment 

	u"Bez sprzętu",
	u"Weź sprzęt",

	// Text on the Buttons

	u"TRANSFER",			// to actually hire the merc
	u"ANULUJ",				// go back to the previous menu
	u"WYNAJMIJ",				// go to menu in which you can hire the merc
	u"ROZŁĄCZ",				// stops talking with the merc
	u"OK",									
	u"NAGRAJ SIĘ",			// if the merc is not there, you can leave a message 

	//Text on the top of the video conference popup

	u"Wideo konferencja z - ",		
	u"Łączę. . .",

	u"z zastawem"			// Displays if you are hiring the merc with the medical deposit
};



//Aim Member.c
//The page in which the player hires AIM mercenaries

// The text that pops up when you select the TRANSFER FUNDS button

STR16			AimPopUpText[] =
{
	u"TRANSFER ZAKOŃCZONY POMYŚLNIE",	// You hired the merc
	u"PRZEPROWADZENIE TRANSFERU NIE MOŻLIWE",		// Player doesn't have enough money, message 1
	u"BRAK ŚRODKÓW",				// Player doesn't have enough money, message 2

	// if the merc is not available, one of the following is displayed over the merc's face

	u"Na misji",
	u"Proszę zostaw wiadomość",
	u"Nie żyje",

	//If you try to hire more mercs than game can support

	u"You have a full team of mercs already.", // TODO.Translate

	u"Nagrana wiadomość",
	u"Wiadomość zapisana",
};


//AIM Link.c

STR16			AimLinkText[] =
{
	u"A.I.M. Linki",	//The title of the AIM links page
};



//Aim History

// This page displays the history of AIM

STR16			AimHistoryText[] =
{
	u"A.I.M. Historia",					//Title

	// Text on the buttons at the bottom of the page

	u"Poprzednia str.",
	u"Strona główna", 
	u"Byli członkowie",
	u"Następna str."
};


//Aim Mug Shot Index

//The page in which all the AIM members' portraits are displayed in the order selected by the AIM sort page.

STR16			AimFiText[] =
{
	// displays the way in which the mercs were sorted

	u"Ceny",
	u"Doświadczenia",
	u"Um. strzeleckich",
	u"Zn. mechaniki",
	u"Zn. mat. wyb.",
	u"Um. med.",
	u"Zdrowie",
	u"Zwinność",
	u"Sprawność",
	u"Siła",
	u"Um. dowodzenia",
	u"Inteligencja",
	u"Nazwisko",

	// The title of the page, the above text gets added at the end of this text

	u"Członkowie A.I.M. posortowani rosnąco wg %s",
	u"Członkowie A.I.M. posortowani malejąco wg %s",

	// Instructions to the players on what to do

	u"Lewy klawisz",
	u"Wybór najemnika",			//10
	u"Prawy klawisz",
	u"Opcje sortowania",

	// Gets displayed on top of the merc's portrait if they are...

	u"Wyjechał(a)",
	u"Nie żyje",						//14
	u"Na misji",
};



//AimArchives.
// The page that displays information about the older AIM alumni merc... mercs who are no longer with AIM

STR16			AimAlumniText[] =
{
	// Text of the buttons

	u"STRONA 1",
	u"STRONA 2",
	u"STRONA 3",

	u"Byli członkowie A.I.M.",	// Title of the page


	u"OK",			// Stops displaying information on selected merc
	u"Next page",	// TODO.Translate
};






//AIM Home Page

STR16			AimScreenText[] =
{
	// AIM disclaimers
	
	u"Znaki A.I.M. i logo A.I.M. są prawnie chronione w większości krajów.",
	u"Więc nawet nie myśl o próbie ich podrobienia.",
	u"Copyright 1998-1999 A.I.M., Ltd. All rights reserved.",

	//Text for an advertisement that gets displayed on the AIM page

	u"United Floral Service",
	u"\"Zrzucamy gdziekolwiek\"",				//10
	u"Zrób to jak należy...",
	u"...za pierwszym razem",
	u"Broń i akcesoria, jeśli czegoś nie mamy, to tego nie potrzebujesz.",
};


//Aim Home Page

STR16			AimBottomMenuText[] =
{
	//Text for the links at the bottom of all AIM pages
	u"Strona główna",
	u"Członkowie",
	u"Byli członkowie",
	u"Przepisy",
	u"Historia",
	u"Linki",
};



//ShopKeeper Interface
// The shopkeeper interface is displayed when the merc wants to interact with 
// the various store clerks scattered through out the game.

STR16 SKI_Text[ ] = 
{
	u"TOWARY NA STANIE",		//Header for the merchandise available
	u"STRONA",				//The current store inventory page being displayed
	u"KOSZT OGÓŁEM",				//The total cost of the the items in the Dealer inventory area
	u"WARTOŚĆ OGÓŁEM",			//The total value of items player wishes to sell
	u"WYCENA",				//Button text for dealer to evaluate items the player wants to sell
	u"TRANSAKCJA",			//Button text which completes the deal. Makes the transaction.
	u"OK",				//Text for the button which will leave the shopkeeper interface.
	u"KOSZT NAPRAWY",			//The amount the dealer will charge to repair the merc's goods
	u"1 GODZINA",			// SINGULAR! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"%d GODZIN(Y)",		// PLURAL!   The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"NAPRAWIONO",		// Text appearing over an item that has just been repaired by a NPC repairman dealer
	u"Brak miejsca by zaoferować więcej rzeczy.",	//Message box that tells the user there is no more room to put there stuff
	u"%d MINUT(Y)",		// The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"Upuść przedmiot na ziemię.",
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
	u"Weź",					// Take money from the player
	u"Daj",					// Give money to the player
	u"Anuluj",					// Cancel the transfer
	u"Skasuj",					// Clear the money display
};


//Shopkeeper Interface
STR16	gzSkiAtmText[] = 
{	

	// Text on the bank machine panel that....
	u"Wybierz",			// tells the user to select either to give or take from the merc
	u"Wprowadź kwotę",			// Enter the amount to transfer
	u"Transfer gotówki do najemnika",		// Giving money to the merc
	u"Transfer gotówki od najemnika",		// Taking money from the merc
	u"Brak środków",			// Not enough money to transfer
	u"Saldo",				// Display the amount of money the player currently has
};


STR16	SkiMessageBoxText[] =
{
	u"Czy chcesz dołożyć %s ze swojego konta, aby pokryć różnicę?",
	u"Brak środków. Brakuje ci %s",
	u"Czy chcesz przeznaczyć %s ze swojego konta, aby pokryć koszty?",
	u"Poproś o rozpoczęcie transakscji",
	u"Poproś o naprawę wybranych przedmiotów",
	u"Zakończ rozmowę",
	u"Saldo dostępne",
};


//OptionScreen.c

STR16	zOptionsText[] = 
{
	//button Text
	u"Zapisz grę",
	u"Odczytaj grę",
	u"Wyjście",
	u">>",
	u"<<",
	u"OK",

	//Text above the slider bars
	u"Efekty",
	u"Dialogi",
	u"Muzyka",

	//Confirmation pop when the user selects..
	u"Zakończyć grę i wrócić do głównego menu?",

	u"Musisz włączyć opcję dialogów lub napisów.",
};


//SaveLoadScreen 
STR16			zSaveLoadText[] = 
{
	u"Zapisz grę",
	u"Odczytaj grę",
	u"Anuluj",
	u"Zapisz wybraną",
	u"Odczytaj wybraną",

	u"Gra została pomyślnie zapisana",
	u"BŁĄD podczas zapisu gry!",
	u"Gra została pomyślnie odczytana",
	u"BŁĄD podczas odczytu gry!",

	u"Wersja gry w zapisanym pliku różni się od bieżącej. Prawdopodobnie można bezpiecznie kontynuować. Kontynuować?",
	u"Zapisane pliki gier mogą być uszkodzone. Czy chcesz je usunąć?",

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.	
#ifdef JA2BETAVERSION
	u"Nieprawidłowa wersja zapisu gry. W razie problemów prosimy o raport. Kontynuować?",
#else
	u"Próba odczytu starszej wersji zapisu gry. Zaktualizować ten zapis i odczytać grę?",
#endif

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"Nieprawidłowa wersja zapisu gry. W razie problemów prosimy o raport. Kontynuować?",
#else
	u"Próba odczytu starszej wersji zapisu gry. Zaktualizować ten zapis i odczytać grę?",
#endif

	u"Czy na pewno chcesz nadpisać grę na pozycji %d?",
	u"Chcesz odczytać grę z pozycji",


	//The first %d is a number that contains the amount of free space on the users hard drive,
	//the second is the recommended amount of free space.
	u"Brak miejsca na dysku twardym.  Na dysku wolne jest %d MB, a wymagane jest przynajmniej %d MB.",	

	u"Zapisuję",			//When saving a game, a message box with this string appears on the screen

	u"Standardowe uzbrojenie",
	u"Całe mnóstwo broni",
	u"Realistyczna gra",
	u"Elementy S-F",

	u"Stopień trudności",
	u"Platynowy tryb", //Placeholder English

	u"Bobby Ray Quality",// TODO.Translate
	u"Normalne",
	u"Świetne",
	u"Wyśmienite",
	u"Niewiarygodne",

	u"Nowy inwentarz nie działa w rozdzielczości 640x480. Aby z niego korzystać zmień rozdzielczość i spróbuj ponownie.",
	u"Nowy inwentarz nie korzysta z domyślnego folderu 'Data'.",

	u"The squad size from the savegame is not supported by the current screen resolution. Please increase the screen resolution and try again.", // TODO.Translate
	u"Bobby Ray Quantity", // TODO.Translate
};



//MapScreen
STR16		zMarksMapScreenText[] =
{
	u"Poziom mapy",
	u"Nie masz jeszcze żołnierzy samoobrony.  Musisz najpierw wytrenować mieszkańców miast.",
	u"Dzienny przychód",
	u"Najmemnik ma polisę ubezpieczeniową", 
    u"%s nie potrzebuje snu.", 
	u"%s jest w drodze i nie może spać", 
	u"%s jest zbyt zmęczony(na), spróbuj trochę później.",
	u"%s prowadzi.",
	u"Oddział nie może się poruszać jeżeli jeden z najemników śpi.",

	// stuff for contracts
	u"Mimo, że możesz opłacić kontrakt, to jednak nie masz gotówki by opłacić składkę ubezpieczeniową za najemnika.",
	u"%s - składka ubezpieczeniowa najemnika będzie kosztować %s za %d dzień(dni). Czy chcesz ją opłacić?",
	u"Inwentarz sektora",
	u"Najemnik posiada zastaw na życie.", 
	
	// other items
	u"Lekarze", // people acting a field medics and bandaging wounded mercs 
	u"Pacjenci", // people who are being bandaged by a medic 
	u"Gotowe", // Continue on with the game after autobandage is complete 
	u"Przerwij", // Stop autobandaging of patients by medics now 
	u"Przykro nam, ale ta opcja jest wyłączona w wersji demo.", // informs player this option/button has been disabled in the demo 
	u"%s nie ma zestawu narzędzi.",
	u"%s nie ma apteczki.",
	u"Brak chętnych ludzi do szkolenia, w tej chwili.",
	u"%s posiada już maksymalną liczbę oddziałów samoobrony.",
	u"Najemnik ma kontrakt na określony czas.",
	u"Kontrakt najemnika nie jest ubezpieczony",
	u"Mapa",		// 24
	// HEADROCK HAM 4: Prompt messages when turning on Mobile Militia Restrictions view.
	u"You currently have no Mobile Militia. Return to this view mode once you've recruited some.",
	u"This view shows where your Mobile Militia can and cannot go. GREY = Mobile Militia refuse to go here. RED = Mobile Militia can go here, but you've told them not to. YELLOW = Mobile Militia can enter this sector, but not leave. GREEN = Mobile Militia can go here freely. Right click a Green/Yellow sector to cycle its behavior.",

	// Flugente: disease texts describing what a map view does TODO.Translate
	u"This view shows in which sectors disease has broken out. The number indicates the mean magnitude of infection per person, the colour indicates how widespread it is. GREY= No disease known of. GREEN to RED = escalating levels of infection.",
};


STR16 pLandMarkInSectorString[] =
{
	u"Oddział %d zauważył kogoś w sektorze %s",
	u"Oddział %s zauważył kogoś w sektorze %s",
};

// confirm the player wants to pay X dollars to build a militia force in town
STR16 pMilitiaConfirmStrings[] =
{
	u"Szkolenie oddziału samoobrony będzie kosztowało $", // telling player how much it will cost
	u"Zatwierdzasz wydatek?", // asking player if they wish to pay the amount requested
	u"Nie stać cię na to.", // telling the player they can't afford to train this town
	u"Kontynuować szkolenie samoobrony w - %s (%s %d)?", // continue training this town?
	u"Koszt $", // the cost in dollars to train militia
	u"( T/N )",   // abbreviated yes/no
	u"",	// unused
	u"Szkolenie samoobrony w %d sektorach będzie kosztowało $ %d. %s", // cost to train sveral sectors at once
	u"Nie masz %d$, aby wyszkolić samoobronę w tym mieście.",
	u"%s musi mieć %d%% lojalności, aby można było kontynuować szkolenie samoobrony.",
	u"Nie możesz już dłużej szkolić samoobrony w mieście %s.",
	u"Nie masz %d$ i nie możesz trenować tutaj ruchomej samoobrony.", // HEADROCK HAM 3.6: Mobile Militia
	u"Kontynuuj trening ruchomej samoobrony w %s (%s %d)?", // HEADROCK HAM 3.6: Mobile Militia
	u"Trenowanie ruchomej samoobrony w %d sektorach będzie kosztować %d$. %s", // HEADROCK HAM 3.6: Mobile Militia
	u"Trenowanie ruchomej samoobrony będzie kosztować $", // HEADROCK HAM 3.6: Mobile Militia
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
	u"Jednorazowo możesz wypłacić do 20,000$.",
	u"Czy na pewno chcesz wpłacić %s na swoje konto?",
};

STR16	gzCopyrightText[] = 
{
	u"Prawa autorskie należą do (C) 1999 Sir-tech Canada Ltd. Wszelkie prawa zastrzeżone.",
};

//option Text
STR16		zOptionsToggleText[] = 
{
	u"Dialogi",
	u"Wycisz potwierdzenia",
	u"Napisy",
	u"Wstrzymuj napisy",
	u"Animowany dym",
	u"Drastyczne sceny",
	u"Nigdy nie ruszaj mojej myszki!",
	u"Stara metoda wyboru",
	u"Pokazuj trasę ruchu",
	u"Pokazuj chybione strzały",
	u"Potwierdzenia Real-Time",
	u"Najemnik śpi/budzi się",
	u"Używaj systemu metrycznego",
	u"Oświetlenie podczas ruchu",
	u"Przyciągaj kursor do najemników",
	u"Przyciągaj kursor do drzwi",
	u"Pulsujące przedmioty",
	u"Pokazuj korony drzew",
	u"Pokazuj siatkę",
	u"Pokazuj kursor 3D",
	u"Pokazuj szansę na trafienie",
	u"Zamiana kursora granatnika",
	u"Pozwól na przechwałki wrogów", // Changed from "Enemies Drop all Items" - SANDRO
	u"Wysoki kąt strzałów z granatnika",
	u"Pozwól na skradanie się w czasie rzeczywistym", // Changed from "Restrict extra Aim Levels" - SANDRO
	u"Spacja = następny oddział",
	u"Pokazuj cienie przedmiotów",
	u"Pokazuj zasięg broni w polach",
	u"Efekt smugowy dla poj. strzału",
	u"Odgłosy padającego deszczu",
	u"Pokazuj wrony",
	u"Show Soldier Tooltips",
	u"Automatyczny zapis",
	u"Cichy Skyrider",
	u"Rozszerzone Okno Opisu (EDB)",	//Enhanced Description Box
	u"Wymuś tryb turowy",					// add forced turn mode
	u"Stat Progress Bars",					// Show progress towards stat increase		// TODO.Translate
	u"Alternate Strategy-Map Colors",		// Change color scheme of Strategic Map
	u"Alternate bullet graphics",			// Show alternate bullet graphics (tracers) // TODO.Translate
	u"Show Merc Ranks",						// shows mercs ranks		// TODO.Translate
	u"Show Face gear graphics",				// TODO.Translate
	u"Show Face gear icons",
	u"Disable Cursor Swap",		            // Disable Cursor Swap		// TODO.Translate
	u"Quiet Training",						// Madd: mercs don't say quotes while training // TODO.Translate
	u"Quiet Repairing",						// Madd: mercs don't say quotes while repairing // TODO.Translate
	u"Quiet Doctoring",						// Madd: mercs don't say quotes while doctoring // TODO.Translate
	u"Auto Fast Forward AI Turns",			// Automatic fast forward through AI turns		// TODO.Translate

#ifdef ENABLE_ZOMBIES
	u"Allow Zombies",						// Flugente Zombies 1.0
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
	u"Jeśli WŁĄCZONE, w grze pojawiać się będą dialogi.",

	//Mute Confirmation
	u"Jeśli WŁĄCZONE, głosowe potwierdzenia postaci zostaną wyciszone.",

	//Subtitles
	u"Jeśli WŁĄCZONE, pojawiać się będą napisy podczas rozmów z innymi postaciami.",

	//Key to advance speech
	u"Jeśli WŁĄCZONE, napisy pojawiające się podczas dialogów będą znikały dopiero po kliknięciu.",

	//Toggle smoke animation
	u"Jeśli WŁĄCZONE, dym z granatów będzie animowany. Może spowolnić działanie gry.",

	//Blood n Gore
	u"Jeśli WŁĄCZONE, pokazywane będą bardzo drastyczne sceny.",

	//Never move my mouse
	u"Jeśli WŁĄCZONE, kursor nie będzie automatycznie ustawiał się nad pojawiającymi się okienkami dialogowymi.",

	//Old selection method
	u"Jeśli WŁĄCZONE, wybór postaci będzie działał tak jak w poprzednich częściach gry.",

	//Show movement path
	u"Jeśli WŁĄCZONE, będziesz widział trasę ruchu w trybie Real-Time.",

	//show misses
	u"Jeśli WŁĄCZONE, będzie mógł obserwować w co trafiają twoje kule gdy spudłujesz.",
	
	//Real Time Confirmation
	u"Jeśli WŁĄCZONE, każdy ruch najemnika w trybie Real-Time będzie wymagał dodatkowego, potwierdzającego kliknięcia.",

	//Sleep/Wake notification
	u"Jeśli WŁĄCZONE, wyświetlana będzie informacja, że najemnik położył się spać lub wstał i wrócił do pracy.",

	//Use the metric system
	u"Jeśli WŁĄCZONE, gra będzie używała systemu metrycznego.",

	//Merc Lighted movement
	u"Jeśli WŁĄCZONE, teren wokół najemnika będzie oświetlony podczas ruchu. Może spowolnić działanie gry. ( |C|t|r|l+|A|l|t+|G )",

	//Smart cursor
	u"Jeśli WŁĄCZONE, kursor będzie automatycznie ustawiał się na najemnikach gdy znajdzie się w ich pobliżu.",

	//snap cursor to the door
	u"Jeśli WŁĄCZONE, kursor będzie automatycznie ustawiał się na drzwiach gdy znajdzie się w ich pobliżu.",

	//glow items 
	u"Jeśli WŁĄCZONE, przedmioty będą pulsować. ( |C|t|r|l+|A|l|t+|I )",

	//toggle tree tops
	u"Jeśli WŁĄCZONE, wyświetlane będą korony drzew. ( |T )",

	//toggle wireframe
	u"Jeśli WŁĄCZONE, wyświetlane będą zarysy niewidocznych ścian. ( |C|t|r|l+|A|l|t+|W )",

	u"Jeśli WŁĄCZONE, kursor ruchu wyświetlany będzie w 3D. (|H|o|m|e)",

	// Options for 1.13
	u"Jeśli WŁĄCZONE, kursor będzie pokazywał szansę na trafienie.",
	u"Jeśli WŁĄCZONE, seria z granatnika będzie używała kursora serii z broni palnej.",
	u"Jeśli WŁĄCZONE, to wrogowie będą czasami komentować pewne akcje.", // Changed from Enemies Drop All Items - SANDRO
	u"Jeśli WŁĄCZONE, granatniki będą strzelały pod wysokim kątem. ( |Q )",
	u"Jeśli WŁĄCZONE, zapobiega przejściu do trybu turowego po zauważeniu wroga podczas skradania. Aby wymusić tryb turowy z tą opcją aktywną naciśnij |C|t|r|l+|X. (|C|t|r|l+|S|h|i|f|t+|X)", // Changed from Restrict Extra Aim Levels - SANDRO
	u"Jeśli WŁĄCZONE, |S|p|a|c|j|a wybiera kolejny oddział.",
	u"Jeśli WŁĄCZONE, pokazywane będą cienie przedmiotów.",
	u"Jeśli WŁĄCZONE, zasięg broni będzie wyświetlany w polach.",
	u"Jeśli WŁĄCZONE, pojedynczy strzał będzie z efektem pocisku smugowego",
	u"Jeśli WŁĄCZONE, będziesz słyszał padający deszcz.",
	u"Jeśli WŁĄCZONE, w grze pojawiać się będą wrony.",
	u"Jeśli WŁĄCZONE, wskazanie postaci wroga kursorem i naciśnięcie A|l|t ukaże okienko informacji dodatkowych.",
	u"Jeśli WŁĄCZONE, gra będzie zapisywana każdorazowo po zakończeniu tury gracza.",
	u"Jeśli WŁĄCZONE, Skyrider nie będzie nic mówił.",
	u"Jeśli WŁĄCZONE, gra będzie obciążała procesor w mniejszym stopniu.",
	u"Jeśli WŁĄCZONE i wróg jest obecny, \ntryb turowy jest włączony, \ndopóki sektor nie zostanie oczyszczony (|C|t|r|l+|T).",	// add forced turn mode
	u"Jeśli WŁĄCZONE, pokazuje postęp w doświadczeniu postaci.",
	u"When ON, the Strategic Map will be colored differently based on exploration.",
	u"Jeśli WŁĄCZONE, zastępuje starą animację pocisku nową.",
	u"When ON, ranks will be displayed before merc names in the strategic view.",			// TODO.Translate
	u"When ON, you will see the equipped face gear on the merc portraits.",	// TODO.Translate
	u"When ON, you will see icons for the equipped face gear on the merc portraits in the lower right corner.",
	u"When ON, the cursor will not toggle between exchange position and other actions. Press |x to initiate quick exchange.",	// TODO.Translate
	u"When ON, mercs will not report progress during training.",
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
	u"Wymuś wszystkie oczekiwane dostawy od Bobby Ray's.",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_END",
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_HEADER",			// an example options screen options header (pure text)
	u"|H|A|M |4 |D|e|b|u|g: When ON, will report the distance each bullet deviates from the\ncenter of the target, taking all NCTH factors into account.",
	u"Kliknij by naprawić błędy w ustawieniach gry.",							// failsafe show/hide option to reset all options
	u"Kliknij by naprawić błędy w ustawieniach gry.",							// a do once and reset self option (button like effect)
	u"Udostępnia tryb debugowania w edytorze map oraz wersji końcowej.",				// allow debugging in release or mapeditor
	u"Przełącz na tryb wyświetlania/ukrycia opcji renderowania debugowego.",						// an example option that will show/hide other options
	u"Wyświetl wymiary wokół kursora myszy.",			// an example of a DEBUG build option
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_END",				// an example options screen options divider (pure text)


	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"TOPTION_LAST_OPTION",
};

STR16	gzGIOScreenText[] =
{
	u"POCZĄTKOWE USTAWIENIA GRY",
#ifdef JA2UB
	u"Dialogi Manuela",
	u"Wył.",
	u"Wł.",
#else
	u"Styl gry",
	u"Realistyczny",
	u"S-F",
#endif	
	u"Platynowy", //Placeholder English
	u"Dostępny arsenał",
	u"Mnóstwo",
	u"Standardowo",
	u"Stopień trudności",
	u"Nowicjusz",
	u"Doświadczony",
	u"Ekspert",
	u"SZALONY",
	u"Start",		// TODO.Translate
	u"Anuluj",
	u"Zapis gry",
	u"W dowolny momencie",
	u"Człowiek z żelaza",
	u"Nie działa w wersji demo",
	u"Jakość zasobów Bobby'ego Ray'a",
	u"Normalna",
	u"Świetna",
	u"Wyśmienita",
	u"Niewiarygodna",
	u"System ekwipunku / dodatków",
	u"Nieużywane",
	u"Nieużywane",
	u"Wczytaj grę MP",
	u"POCZĄTKOWE USTAWIENIA GRY (Tylko te po stronie serwera będą w użyciu)",
	// Added by SANDRO
	u"System zdolności",
	u"Stary",
	u"Nowy",
	u"Maks. liczba IMP",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"Polegli wrogowie pozostawiają cały ekwipunek",
	u"Wył.",
	u"Wł.",
#ifdef JA2UB
	u"Tex i John",
	u"Losowo",
	u"Obaj",
#else
	u"Liczba terrorystów",
	u"Losowo",
	u"Wszyscy",
#endif	
	u"Ukryte składowiska broni",
	u"Losowe",
	u"Wszystkie",
	u"Przyrost dostępności przedmiotów",
	u"Bardzo wolny",
	u"Wolny",
	u"Normalny",
	u"Szybki",
	u"Bardzo szybki",

	u"Stary / Stary",
	u"Nowy / Stary",
	u"Nowy / Nowy",

	// Squad Size
	u"Maks. liczebność oddziału",
	u"6",
	u"8",
	u"10",
	//L"Faster Bobby Ray Shipments",
	u"Manipulacja ekwipunkiem kosztuje punkty akcji",

	u"Nowy system szans trafienia",
	u"Ulepszony system przerwań",
	u"Historie najemników",
	u"System pożywienia",
	u"Wielkość zasobów Bobby'ego Ray'a",

	// anv: extra iron man modes
	u"Człowiek z żeliwa",
	u"Człowiek ze stali",
};

STR16	gzMPJScreenText[] =
{
	u"MULTIPLAYER",
	u"Dołącz",
	u"Uruchom serwer",
	u"Anuluj",
	u"Odśwież",
	u"Nazwa gracza",
	u"IP Serwera",
	u"Port",
	u"Nazwa serwera",
	u"# Plrs",			// ?? if plrs=players then "# graczy"
	u"Wersja",
	u"Typ rozgrywki",
	u"Ping",
	u"Musisz podać nazwę gracza",
	u"Musisz podać odpowiedni numer IP serwera. (np. 84.114.195.239).",
	u"Musisz podać odpowiedni port serwera pomiędzy 1 i 65535.",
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
	u"Bagdad",			//Baghdad, Iraq (Suddam Hussein's home)
	u"Drassen",			//The main place in JA2 that you can receive items.  The other towns are dummy names...
	u"Hong Kong",		//Hong Kong, Hong Kong
	u"Bejrut",			//Beirut, Lebanon	(Middle East)
	u"Londyn",			//London, England
	u"Los Angeles",	//Los Angeles, California, USA (SW corner of USA)
	u"Meduna",			//Meduna -- the other airport in JA2 that you can receive items.
	u"Metavira",		//The island of Metavira was the fictional location used by JA1
	u"Miami",				//Miami, Florida, USA (SE corner of USA)
	u"Moskwa",			//Moscow, USSR
	u"Nowy Jork",		//New York, New York, USA
	u"Ottawa",			//Ottawa, Ontario, Canada -- where JA2 was made!
	u"Paryż",				//Paris, France
	u"Trypolis",			//Tripoli, Libya (eastern Mediterranean)
	u"Tokio",				//Tokyo, Japan
	u"Vancouver",		//Vancouver, British Columbia, Canada (west coast near US border)
};

STR16 pSkillAtZeroWarning[] =
{ //This string is used in the IMP character generation.  It is possible to select 0 ability
	//in a skill meaning you can't use it.  This text is confirmation to the player.
	u"Na pewno? Wartość zero oznacza brak jakichkolwiek umiejętności w tej dziedzinie.",
};

STR16 pIMPBeginScreenStrings[] =
{
	u"( Maks. 8 znaków )",
};

STR16 pIMPFinishButtonText[ 1 ]=
{
	u"Analizuję",
};

STR16 pIMPFinishStrings[ ]=
{
	u"Dziękujemy, %s", //%s is the name of the merc
};

// the strings for imp voices screen
STR16 pIMPVoicesStrings[] =
{
	u"Głos", 
};

STR16 pDepartedMercPortraitStrings[ ]=
{
	u"Śmierć w akcji",
	u"Zwolnienie",
	u"Inny",
};

// title for program
STR16 pPersTitleText[] =
{
	u"Personel",
};

// paused game strings
STR16 pPausedGameText[] =
{
	u"Gra wstrzymana",
	u"Wznów grę (|P|a|u|s|e)",
	u"Wstrzymaj grę (|P|a|u|s|e)",
};


STR16 pMessageStrings[] =
{
	u"Zakończyć grę?",
	u"OK",
	u"TAK",
	u"NIE",
	u"ANULUJ",
	u"NAJMIJ",
	u"LIE",
	u"Brak opisu", //Save slots that don't have a description.
	u"Gra zapisana.",
	u"Gra zapisana.",
	u"QuickSave", //10	The name of the quicksave file (filename, text reference)
	u"SaveGame",	//The name of the normal savegame file, such as SaveGame01, SaveGame02, etc.
	u"sav",				//The 3 character dos extension (represents sav)
	u"..\\SavedGames", //The name of the directory where games are saved.
	u"Dzień",
	u"Najemn.",
	u"Wolna pozycja", //An empty save game slot
	u"Demo",				//Demo of JA2
	u"Debug",				//State of development of a project (JA2) that is a debug build
	u"",			//Release build for JA2
	u"strz/min",					//20	Abbreviation for Rounds per minute -- the potential # of bullets fired in a minute.
	u"min",					//Abbreviation for minute.
	u"m",						//One character abbreviation for meter (metric distance measurement unit).
	u"kul",				//Abbreviation for rounds (# of bullets)
	u"kg",					//Abbreviation for kilogram (metric weight measurement unit)
	u"lb",					//Abbreviation for pounds (Imperial weight measurement unit)
	u"Strona główna",				//Home as in homepage on the internet.
	u"USD",					//Abbreviation to US dollars
	u"N/D",					//Lowercase acronym for not applicable.
	u"Tymczasem",		//Meanwhile
	u"%s przybył(a) do sektora %s%s", //30	Name/Squad has arrived in sector A9.  Order must not change without notifying
																		//SirTech
	u"Wersja",
	u"Wolna pozycja na szybki zapis",
	u"Ta pozycja zarezerwowana jest na szybkie zapisy wykonywane podczas gry kombinacją klawiszy ALT+S.",
	u"Otwarte",
	u"Zamknięte",
	u"Brak miejsca na dysku twardym.  Na dysku wolne jest %s MB, a wymagane jest przynajmniej %s MB.",
	u"Najęto - %s z A.I.M.", 
	u"%s złapał(a) %s",		//'Merc name' has caught 'item' -- let SirTech know if name comes after item.
	u"%s zaaplikował(a) sobie lekarstwo", //'Merc name' has taken the drug
	u"%s nie posiada wiedzy medycznej",//40	'Merc name' has no medical skill.

	//CDRom errors (such as ejecting CD while attempting to read the CD)
	u"Integralność gry została narażona na szwank.",
	u"BŁĄD: Wyjęto płytę CD",

	//When firing heavier weapons in close quarters, you may not have enough room to do so.
	u"Nie ma miejsca, żeby stąd oddać strzał.",
	
	//Can't change stance due to objects in the way...
	u"Nie można zmienić pozycji w tej chwili.",

	//Simple text indications that appear in the game, when the merc can do one of these things.
	u"Upuść",
	u"Rzuć",
	u"Podaj",

	u"%s przekazano do - %s.", //"Item" passed to "merc".  Please try to keep the item %s before the merc %s, otherwise,
											 //must notify SirTech.
	u"Brak wolnego miejsca, by przekazać %s do - %s.", //pass "item" to "merc".  Same instructions as above.

	//A list of attachments appear after the items.  Ex:  Kevlar vest ( Ceramic Plate 'Attached )'
	u" dołączono]",			// 50

	//Cheat modes
	u"Pierwszy poziom lamerskich zagrywek osiągnięty",
	u"Drugi poziom lamerskich zagrywek osiągnięty",

	//Toggling various stealth modes
	u"Oddział ma włączony tryb skradania się.",
	u"Oddział ma wyłączony tryb skradania się.",
	u"%s ma włączony tryb skradania się.",
	u"%s ma wyłączony tryb skradania się.",

	//Wireframes are shown through buildings to reveal doors and windows that can't otherwise be seen in 
	//an isometric engine.  You can toggle this mode freely in the game.
	u"Dodatkowe siatki włączone.",
	u"Dodatkowe siatki wyłączone.",

	//These are used in the cheat modes for changing levels in the game.  Going from a basement level to
	//an upper level, etc.  
	u"Nie można wyjść do góry z tego poziomu...",
	u"Nie ma już niższych poziomów...",		// 60
	u"Wejście na %d poziom pod ziemią...",
	u"Wyjście z podziemii...",

	u"'s",		// used in the shop keeper inteface to mark the ownership of the item eg Red's gun
	u"Automatyczne centrowanie ekranu wyłączone.",
	u"Automatyczne centrowanie ekranu włączone.",
	u"Kursor 3D wyłączony.",
	u"Kursor 3D włączony.",
	u"Oddział %d aktywny.",
	u"%s - Nie stać cię by wypłacić jej/jemu dzienną pensję w wysokości %s.",	//first %s is the mercs name, the seconds is a string containing the salary
	u"Pomiń",				// 70
	u"%s nie może odejść sam(a).",
	u"Utworzono zapis gry o nazwie SaveGame249.sav. W razie potrzeby zmień jego nazwę na SaveGame01..10. Wtedy będzie można go odczytać ze standardowego okna odczytu gry.",
	u"%s wypił(a) trochę - %s",
	u"Przesyłka dotarła do Drassen.",
 	u"%s przybędzie do wyznaczonego punktu zrzutu (sektor %s) w dniu %d, około godziny %s.",		//first %s is mercs name, next is the sector location and name where they will be arriving in, lastely is the day an the time of arrival	
	u"Lista historii zaktualizowana.",
	u"Seria z granatnika używa kursora celowania (dostępny ogień rozproszony)",		//L"Grenade Bursts use Targeting Cursor (Spread fire enabled)", BYŁO -->>L"Grenade Bursts - Using Targeting Cursor (Spread fire enabled)",
	u"Seria z granatnika używa kursora trajektorii (dostępny ogień rozproszony)",		//L"Grenade Bursts use Trajectory Cursor (Spread fire disabled)", BYŁO -->L"Grenade Bursts - Using Trajectory Cursor (Spread fire disabled)",
	u"Enabled Soldier Tooltips", // Changed from Drop All On - SANDRO
	u"Disabled Soldier Tooltips", 	// 80	// Changed from Drop All Off - SANDRO
	u"Granatniki strzelają pod standardowymi kątami",					//L"Grenade Launchers fire at standard angles", BYŁo->>L"Grenade Launchers - Fire at standard angles",
	u"Granatniki strzelają pod wysokimi kątami",						//L"Grenade Launchers fire at higher angles", BYŁo-->>L"Grenade Launchers - Fire at high angles",
	// forced turn mode strings
    u"Forced Turn Mode",
	u"Normal turn mode",
	u"Exit combat mode",
	u"Forced Turn Mode Active, Entering Combat",
	u"Automatyczny zapis został pomyślnie wykonany.",
	u"..\\SavedGames\\MP_SavedGames", //The name of the directory where games are saved.
	u"Client",

	u"Nie możesz używać nowego trybu wyposażenia i nowego systemu dodatków jednocześnie.",
	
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
	u"W górę",
	u"Wybierz wszystko",
	u"W dół",
	u"Anuluj",
};

STR16 pDoctorWarningString[] =
{
	u"%s jest za daleko, aby poddać się leczeniu.",
	u"Lekarze nie mogli opatrzyć wszystkich rannych.",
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
	u"Zajrzyj do A.I.M. i zatrudnij kilku najemników (*Wskazówka* musisz otworzyć laptopa)", // to inform the player to hired some mercs to get things going
#ifdef JA2UB
	u"Jeśli chcesz już udać się do Tracony, kliknij przycisk kompresji czasu, w prawym dolnym rogu ekranu.", // to inform the player to hit time compression to get the game underway
#else
	u"Jeśli chcesz już udać się do Arulco, kliknij przycisk kompresji czasu, w prawym dolnym rogu ekranu.", // to inform the player to hit time compression to get the game underway
#endif
};

STR16 pAntiHackerString[] = 
{
	u"Błąd. Brakuje pliku, lub jest on uszkodzony. Gra zostanie przerwana.",
};


STR16 gzLaptopHelpText[] =
{
	//Buttons:
	u"Przeglądanie poczty",
	u"Przeglądanie stron internetowych",
	u"Przeglądanie plików i załączników pocztowych",
	u"Rejestr zdarzeń",
	u"Informacje o członkach oddziału",
	u"Finanse i rejestr transakcji",
	u"Koniec pracy z laptopem",

	//Bottom task bar icons (if they exist):
	u"Masz nową pocztę",
	u"Masz nowe pliki",

	//Bookmarks:
	u"Międzynarodowe Stowarzyszenie Najemników",
	u"Bobby Ray's - Internetowy sklep z bronią",
	u"Instytut Badań Najemników",
	u"Bardziej Ekonomiczne Centrum Rekrutacyjne",
	u"McGillicutty's - Zakład pogrzebowy",
	u"United Floral Service",
	u"Brokerzy ubezpieczeniowi",
	//New Bookmarks
	u"",
	u"Encyklopedia",
	u"Briefing Room",
	u"Campaign History",	// TODO.Translate
	u"Mercenaries Love or Dislike You",	// TODO.Translate
	u"World Health Organization",
	u"Kerberus - Excellence In Security",
};


STR16 gzHelpScreenText[] =
{
	u"Zamknij okno pomocy",	
};

STR16 gzNonPersistantPBIText[] =
{
	u"Trwa walka. Najemników można wycofać tylko na ekranie taktycznym.",
	u"W|ejdź do sektora, aby kontynuować walkę.",
	u"|Automatycznie rozstrzyga walkę.",
	u"Nie można automatycznie rozstrzygnąć walki, gdy atakujesz.",
	u"Nie można automatycznie rozstrzygnąć walki, gdy wpadasz w pułapkę.",
	u"Nie można automatycznie rozstrzygnąć walki, gdy walczysz ze stworzeniami w kopalni.",
	u"Nie można automatycznie rozstrzygnąć walki, gdy w sektorze są wrodzy cywile.",
	u"Nie można automatycznie rozstrzygnąć walki, gdy w sektorze są dzikie koty.",
	u"TRWA WALKA",
	u"W tym momencie nie możesz się wycofać.",
};

STR16 gzMiscString[] =
{
	u"Żołnierze samoobrony kontynuują walkę bez pomocy twoich najemników...",
	u"W tym momencie tankowanie nie jest konieczne.",
	u"W baku jest %d%% paliwa.",
	u"Żołnierze Deidranny przejęli całkowitą kontrolę nad - %s.",
	u"Nie masz już gdzie zatankować.",
};

STR16	gzIntroScreen[] = 
{
	u"Nie odnaleziono filmu wprowadzającego",
};

// These strings are combined with a merc name, a volume string (from pNoiseVolStr),
// and a direction (either "above", "below", or a string from pDirectionStr) to 
// report a noise.
// e.g. "Sidney hears a loud sound of MOVEMENT coming from the SOUTH."
STR16 pNewNoiseStr[] =
{
	u"%s słyszy %s DŹWIĘK dochodzący z %s.",
	u"%s słyszy %s ODGŁOS RUCHU dochodzący z %s.",
	u"%s słyszy %s ODGŁOS SKRZYPNIĘCIA dochodzący z %s.",
	u"%s słyszy %s PLUSK dochodzący z %s.",
	u"%s słyszy %s ODGŁOS UDERZENIA dochodzący z %s.",
	u"%s słyszy %s ODGŁOS STRZAŁU dochodzący z %s.", // anv: without this, all further noise notifications were off by 1!		// TODO.Translate
	u"%s słyszy %s WYBUCH dochodzący z %s.",
	u"%s słyszy %s KRZYK dochodzący z %s.",
	u"%s słyszy %s ODGŁOS UDERZENIA dochodzący z %s.",
	u"%s słyszy %s ODGŁOS UDERZENIA dochodzący z %s.",
	u"%s słyszy %s ŁOMOT dochodzący z %s.",
	u"%s słyszy %s TRZASK dochodzący z %s.",
	u"",											 // anv: placeholder for silent alarm		// TODO.Translate
	u"%s słyszy czyjś %s GŁOS dochodzący z %s.", // anv: report enemy taunt to player		// TODO.Translate
};

// TODO.Translate
STR16 pTauntUnknownVoice[] =
{
	u"Nieznany głos",
};

STR16 wMapScreenSortButtonHelpText[] =
{
	u"Sortuj według kolumny Imię (|F|1)",
	u"Sortuj według kolumny Przydział (|F|2)",
	u"Sortuj według kolumny Sen (|F|3)",
	u"Sortuj według kolumny Lokalizacja (|F|4)",
	u"Sortuj według kolumny Cel podróży (|F|5)",
	u"Sortuj według kolumny Wyjazd (|F|6)",
};



STR16		BrokenLinkText[] = 
{
	u"Błąd 404",
	u"Nie odnaleziono strony.",
};


STR16 gzBobbyRShipmentText[] = 
{
	u"Ostatnie dostawy",
	u"Zamówienie nr ",
	u"Ilość przedmiotów",
	u"Zamówiono:",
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
	u"Co-designer/Writer",							// Shaun Lyng
	u"Strategic Systems & Editor Programmer",					//Kris \"The Cow Rape Man\" Marnes
	u"Producer/Co-designer",						// Ian Currie
	u"Co-designer/Map Designer",				// Linda Currie
	u"Artist",													// Eric \"WTF\" Cheng
	u"Beta Coordinator, Support",				// Lynn Holowka
	u"Artist Extraordinaire",						// Norman \"NRG\" Olsen
	u"Sound Guru",											// George Brooks
	u"Screen Designer/Artist",					// Andrew Stacey
	u"Lead Artist/Animator",						// Scot Loving
	u"Lead Programmer",									// Andrew \"Big Cheese Doddle\" Emmons
	u"Programmer",											// Dave French
	u"Strategic Systems & Game Balance Programmer",					// Alex Meduna
	u"Portraits Artist",								// Joey \"Joeker\" Whelan",
};

STR16	gzCreditNameFunny[]=
{
	u"", 																			// Chris Camfield
	u"(wciąż uczy się interpunkcji)",					// Shaun Lyng
	u"(\"Skończone, tylko to poskładam\")",	//Kris \"The Cow Rape Man\" Marnes
	u"(robię się na to za stary)",				// Ian Currie
	u"(i pracuje nad Wizardry 8)",						// Linda Currie
	u"(zmuszony pod bronią do końcowych testów jakości produktu)",			// Eric \"WTF\" Cheng
	u"(Opuścił nas dla Stowarzyszenia na Rzecz Rozsądnych Wynagrodzeń. Ciekawe czemu... )",	// Lynn Holowka
	u"",																			// Norman \"NRG\" Olsen
	u"",																			// George Brooks
	u"(miłośnik zespołu Dead Head i jazzu)",						// Andrew Stacey
	u"(tak naprawdę na imię ma Robert)",							// Scot Loving
	u"(jedyna odpowiedzialna osoba)",					// Andrew \"Big Cheese Doddle\" Emmons
	u"(teraz może wrócić do motocrossu)",	// Dave French
	u"(ukradziony z projektu Wizardry 8)",							// Alex Meduna
	u"(zrobił przedmioty i ekrany wczytywania!!)",	// Joey \"Joeker\" Whelan",
};

STR16 sRepairsDoneString[] =
{
	u"%s skończył(a) naprawiać własne wyposażenie",
	u"%s skończył(a) naprawiać broń i ochraniacze wszystkich członków oddziału",
	u"%s skończył(a) naprawiać wyposażenie wszystkich członków oddziału",
	u"%s skończył(a) naprawiać ciężkie wyposażenie wszystkich członków oddziału",
	u"%s skończył(a) naprawiać średnie wyposażenie wszystkich członków oddziału",
	u"%s skończył(a) naprawiać lekkie wyposażenie wszystkich członków oddziału",
	u"%s skończył(a) naprawiać strój LBE wszystkich członków oddziału",
};

STR16 zGioDifConfirmText[]=
{
	u"Wybrano opcję NOWICJUSZ. Opcja ta jest przeznaczona dla niedoświadczonych graczy, lub dla tych, którzy nie mają ochoty na długie i ciężkie walki. Pamiętaj, że opcja ta ma wpływ na przebieg całej gry. Czy na pewno chcesz grać w trybie Nowicjusz?",
	u"Wybrano opcję DOŚWIADCZONY. Opcja ta jest przenaczona dla graczy posiadających już pewne doświadczenie w grach tego typu. Pamiętaj, że opcja ta ma wpływ na przebieg całej gry. Czy na pewno chcesz grać w trybie Doświadczony?",
	u"Wybrano opcję EKSPERT. Jakby co, to ostrzegaliśmy cię. Nie obwiniaj nas, jeśli wrócisz w plastikowym worku. Pamiętaj, że opcja ta ma wpływ na przebieg całej gry. Czy na pewno chcesz grać w trybie Ekspert?",
	u"Wybrano opcję SZALONY. OSTRZEŻENIE: Nie obwiniaj nas, jeśli wrócisz w malutkich kawałeczkach... Deidranna NAPRAWDę skopie ci tyłek. Mocno. Pamiętaj, że opcja ta ma wpływ na przebieg całej gry. Czy na pewno chcesz grać w trybie SZALONY?",
};

STR16 gzLateLocalizedString[] =
{
	u"%S - nie odnaleziono pliku...",

	//1-5
	u"Robot nie może opuścić sektora bez operatora.",

	//This message comes up if you have pending bombs waiting to explode in tactical.
	u"Nie można teraz kompresować czasu.  Poczekaj na fajerwerki!",  

	//'Name' refuses to move.
	u"%s nie chce się przesunąć.",

	//%s a merc name
	u"%s ma zbyt mało energii, aby zmienić pozycję.",

	//A message that pops up when a vehicle runs out of gas.
	u"%s nie ma paliwa i stoi w sektorze %c%d.",

	//6-10

	// the following two strings are combined with the pNewNoise[] strings above to report noises
	// heard above or below the merc
	u"GÓRY",
	u"DOŁU",

	//The following strings are used in autoresolve for autobandaging related feedback.
	u"Żaden z twoich najemników nie posiada wiedzy medycznej.",
	u"Brak środków medycznych, aby założyć rannym opatrunki.",
	u"Zabrakło środków medycznych, aby założyć wszystkim rannym opatrunki.",
	u"Żaden z twoich najemników nie potrzebuje pomocy medycznej.",
	u"Automatyczne zakładanie opatrunków rannym najemnikom.",
	u"Wszystkim twoim najemnikom założono opatrunki.",

	//14
#ifdef JA2UB
	u"Tracona",
#else
	u"Arulco",
#endif

  u"(dach)",

	u"Zdrowie: %d/%d",

	//In autoresolve if there were 5 mercs fighting 8 enemies the text would be "5 vs. 8"
	//"vs." is the abbreviation of versus.
	u"%d vs. %d",
	
	u"%s - brak wolnych miejsc!",  //(ex "The ice cream truck is full")

  u"%s nie potrzebuje pierwszej pomocy lecz opieki lekarza lub dłuższego odpoczynku.",

	//20
	//Happens when you get shot in the legs, and you fall down.
	u"%s dostał(a) w nogi i upadł(a)!",
	//Name can't speak right now.
	u"%s nie może teraz mówić.",

	//22-24 plural versions 
	u"%d zielonych żołnierzy samoobrony awansowało na weteranów.",
	u"%d zielonych żołnierzy samoobrony awansowało na regularnych żołnierzy.",
	u"%d regularnych żołnierzy samoobrony awansowało na weteranów.",

	//25
	u"Przełącznik",

	//26
	//Name has gone psycho -- when the game forces the player into burstmode (certain unstable characters)
	u"%s dostaje świra!",

	//27-28
	//Messages why a player can't time compress.
	u"Niebezpiecznie jest kompresować teraz czas, gdyż masz najemników w sektorze %s.",
	u"Niebezpiecznie jest kompresować teraz czas, gdyż masz najemników w kopalni zaatakowanej przez robale.",

	//29-31 singular versions 
	u"1 zielony żołnierz samoobrony awansował na weterana.",
	u"1 zielony żołnierz samoobrony awansował na regularnego żołnierza.",
	u"1 regularny żołnierz samoobrony awansował na weterana.",

	//32-34
	u"%s nic nie mówi.",
	u"Wyjść na powierzchnię?",
	u"(Oddział %d)",

	//35
	//Ex: "Red has repaired Scope's MP5K".  Careful to maintain the proper order (Red before Scope, Scope before MP5K)
	u"%s naprawił(a) najemnikowi - %s, jego/jej - %s",

	//36
	u"DZIKI KOT",

	//37-38 "Name trips and falls"
	u"%s potyka się i upada",
	u"Nie można stąd podnieść tego przedmiotu.",

	//39
	u"Żaden z twoich najemników nie jest w stanie walczyć.  Żołnierze samoobrony sami będą walczyć z robalami.",

	//40-43
	//%s is the name of merc.
	u"%s nie ma środków medycznych!",
	u"%s nie posiada odpowiedniej wiedzy, aby kogokolwiek wyleczyć!",
	u"%s nie ma narzędzi!",
	u"%s nie posiada odpowiedniej wiedzy, aby cokolwiek naprawić!",

	//44-45
	u"Czas naprawy",
	u"%s nie widzi tej osoby.",

	//46-48
	u"%s - przedłużka lufy jego/jej broni odpada!",
	u"W tym sektorze może być maks. %d instruktorów szkolących samoobronę.",
  	u"Na pewno?",

	//49-50
	u"Kompresja czasu",
	u"Pojazd ma pełny zbiornik paliwa.",

	//51-52 Fast help text in mapscreen.
	u"Kontynuuj kompresję czasu (|S|p|a|c|j|a)",
	u"Zatrzymaj kompresję czasu (|E|s|c)",

	//53-54 "Magic has unjammed the Glock 18" or "Magic has unjammed Raven's H&K G11" 
	u"%s odblokował(a) - %s",
	u"%s odblokował(a) najemnikowi - %s, jego/jej - %s",

	//55 
	u"Nie można kompresować czasu, gdy otwarty jest inwentarz sektora.",

	u"Nie odnaleziono płyty nr 2 Jagged Alliance 2.",

	u"Przedmioty zostały pomyślnie połączone.",
	
	//58
	//Displayed with the version information when cheats are enabled.
	u"Bieżący/Maks. postęp: %d%%/%d%%",

	u"Eskortować Johna i Mary?",
	
	// 60
	u"Przełącznik aktywowany.",

	u"%s: dodatki do pancerza zostały zniszczone!",
	u"%s wystrzelił(a) %d pocisk(ów) więcej niż to było zamierzone!",
	u"%s wystrzelił(a) 1 pocisk(ów) więcej niż to było zamierzone!",

	u"You need to close the item description box first!",	// TODO.Translate

	u"Cannot compress time - hostile civilians and/or bloodcats are in this sector.", // 65	// TODO.Translate
};

STR16 gzCWStrings[] = 
{
	u"Wezwać posiłki do %s z przyległych sektorów?",
};

// WANNE: Tooltips
STR16 gzTooltipStrings[] =
{
	// Debug info
	u"%s|Miejsce: %d\n",
	u"%s|Jasność: %d / %d\n",
	u"%s|Odległość do |Celu: %d\n",
	u"%s|I|D: %d\n",
	u"%s|Rozkazy: %d\n",
	u"%s|Postawa: %d\n",
	u"%s|Aktualne |P|A: %d\n",
	u"%s|Aktualne |Zdrowie: %d\n",
	u"%s|Current |Breath: %d\n",	// TODO.Translate
	u"%s|Current |Morale: %d\n",
	u"%s|Current |S|hock: %d\n",// TODO.Translate
	u"%s|Current |S|uppression Points: %d\n",// TODO.Translate
	// Full info
	u"%s|Hełm: %s\n",
	u"%s|Kamizelka: %s\n",
	u"%s|Getry ochronne: %s\n",
	// Limited, Basic
	u"|Pancerz: ",
	u"hełm",
	u"kamizelka",
	u"getry ochronne",
	u"używane",
	u"brak pancerza",
	u"%s|N|V|G: %s\n",
	u"brak NVG",
	u"%s|Maska |Gazowa: %s\n",
	u"brak maski gazowej",
	u"%s|Pozycja |Głowy |1: %s\n",
	u"%s|Pozycja |Głów |2: %s\n",
	u"\n(w plecaku) ",
	u"%s|Broń: %s ",
	u"brak broni",
	u"rewolwer",
	u"SMG",
	u"karabin",
	u"MG",
	u"strzelba",
	u"nóż",
	u"broń Ciężka",
	u"brak hełmu",
	u"brak kamizelki",
	u"brak getrów ochronnych",
	u"|Pancerz: %s\n", 
	 // Added - SANDRO
	u"%s|Umiejętność 1: %s\n",
	u"%s|Umiejętność 2: %s\n", 
	u"%s|Umiejętność 3: %s\n",
    // Additional suppression effects - sevenfm	//  TODO.Translate
    u"%s|A|Ps lost due to |S|uppression: %d\n",
    u"%s|Suppression |Tolerance: %d\n",
    u"%s|Effective |S|hock |Level: %d\n",
    u"%s|A|I |Morale: %d\n",
};

STR16 New113Message[] =
{
	u"Nadeszła burza.",
	u"Burza skończyła się.",
	u"Rozpadał się deszcz.",
	u"Deszcz przestał padać.",
	u"Uważaj na snajperów...",
	u"Ogień dławiący!",	
	u"BRST",
	u"AUTO",
	u"GL",
	u"GL BRST",
	u"GL AUTO",
	u"UB",			// TODO.Translate
	u"UBRST",
	u"UAUTO",
	u"BAYONET",
	u"Snajper!",
	u"Nie można podzielić pieniędzy z powodu przedmiotu na kursorze.",
	u"Przybycie nowych rekrutów zostało przekierowane do sektora %s , z uwagi na to, że poprzedni punkt zrzutu w sektorze %s jest zajęty przez wroga.",
	u"Przedmiot usunięty",
	u"Usunięto wszystkie przedmioty tego typu",
	u"Przedmiot sprzedany",
	u"Wszystkie przedmioty tego typu sprzedane",
	u"Sprawdź swoje gogle",
	// Real Time Mode messages
	u"W trakcie walki",
	u"Brak wrogów w zasięgu wzroku",
	u"Wyłączone skradanie w czasie rzeczywistym",
	u"Włączone skradanie w czasie rzeczywistym",
	//L"Spotkano wroga! (Ctrl + x by uruchomić tryb turowy)",
	u"Spotkano wroga!", // this should be enough - SANDRO
	//////////////////////////////////////////////////////////////////////////////////////
	// These added by SANDRO
	u"%s dokonał(a) udanej kradzieży!",
	u"%s nie posiada wystarczającej liczby PA by ukraść wszystkie zaznaczone przedmioty.",
	u"Chcesz operować %s zanim użyjesz bandaży? (możesz przywrócić około %i punktów zdrowia.)",
	u"Chcesz operować %s zanim użyjesz bandaży? (możesz przywrócić około %i punktów zdrowia.)",
	u"Czy chcesz najpierw operować przed użyciem bandaży? (%i pacjent(ów))",
	u"Czy chcesz najpierw operować pacjenta?",
	u"Czy podczas udzielania pierwszej pomocy wykonywać niezbędne operacje?",
	u"operacja na %s zakończona.",
	u"%s otrzymuje trafienie w korpus i traci punkt maksymalnego zdrowia!",
	u"%s otrzymuje trafienie w korpus i traci %d punktów maksymalnego zdrowia!",
	u"%s is blinded by the blast!",	// TODO.Translate
	u"%s odzyskał(a) utracony punkt %s",
	u"%s odzyskał(a) %d utraconych punktów %s",
	u"Twoja umiejętność zwiadowcy uchroniła cię przed zasadzką!",
	u"Twoja umiejętność zwiadowcy pozwoliła ci ominąć stado krwawych kotów!",
	u"%s został trafiony w pachwinę i pada na ziemię!",
	//////////////////////////////////////////////////////////////////////////////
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

STR16 New113HAMMessage[] = 
{
	// 0 - 5
	u"%s kuli się ze strachu!",
	u"%s został przyparty do muru!",
	u"%s oddał(a) więcej strzałów niż zamierzał(a)!",
	u"Nie możesz szkolić samoobrony w tym sektorze.",
	u"Samoobrona znajduje %s.",
	u"Nie można szkolić samoobrony, gdy wróg jest w sektorze!", 
	// 6 - 10
	u"%s Brak odpowiednich umiejętności dowodzenia do szkolenia samoobrony.",
	u"W tym sektorze jest dozwolonych nie więcej niż %d instruktorów samoobrony.",
	u"W %s oraz okolicy nie ma miejsca dla nowych oddziałów samoobrony!",
	u"Musisz mieć conajmniej %d jednostek samoobrony w każdym z %s wyzwolonych sektorów zanim będziesz mógł szkolić tu nowe oddziały.",
	u"Nie możesz obsadzić fabryki dopóki w okolicy są wrogie jednostki!",  // not sure
	// 11 - 15
	u"%s zbyt niska inteligencja do obsadzenia tej fabryki.",
	u"%s posiada już maksymalną liczbę personelu.",
	u"Obsadzenie tej fabryki będzie kosztować $%d za godzinę. Chcesz kontynuować?",
	u"Nie posiadasz funduszy potrzebnych na opłacenie wszystkich fabryk. Zapłacono $%d, ale wciąż pozostało $%d do zapłaty. Tubylcy są zaniepokojeni.",
	u"Nie posiadasz funduszy potrzebnych na opłacenie wszystkich fabryk. Pozostało $%d do zapłaty. Tubylcy są zaniepokojeni.",
	// 16 - 20
	u"Zalegasz $%d dla Fabryki i nie posiadasz funduszy umożliwiających spłatę długu!",
	u"Zalegasz $%d dla Fabryki!. Nie możesz przydzielić tego najemnika do fabryki do momentu spłaty długu.",
	u"Zalegasz $%d dla Fabryki!. Czy chcesz spłacić ten dług?",
	u"Niedostępny w tym sektorze",
	u"Dzienne wydatki",
	// 21 - 25
	u"Brak funduszy do opłacenia wykazanych jednostek samoobrony! %d jednostek opuszcza oddziały i wraca do domu.",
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
	u"Niniejszym informuję, iż w związku z dotychczasowymi osiągnięciami Gastona, opłata za jego usługi została podniesiona. Osobiście, nie jestem tymfaktem zaskoczony.  ± ± Speck T. Kline ± ",
	// Stogie: Text from Line 43 in Email.edt
	u"Informujemy, iż od chwili obecnej cena za usługi świadczone przez pana Stoggiego wzrosła w związku ze wzrostem jego umiejętności. ± ± Speck T. Kline ± ", 
	// Tex: Text from Line 45 in Email.edt
	u"Informujemy, iż nabyte przez Texa doświadczenie upoważnia go do wyższego wynagrodzenia, z tego względu jego wynagrodzenie zostało zwiększone w celu lepszego odzwierciedlenia jego wartości. ± ± Speck T. Kline ± ",
	// Biggens: Text from Line 49 in Email.edt
	u"Proszę o zwrócenie uwagi, iż w związku ze wzrostem jakości usług świadczonych przez pana Biggens`a jego pensja także uległa podwyższeniu. ± ± Speck T. Kline ± ",
};

// TODO.Translate
// WANNE: This is email text (each 2 line), when we left a message on AIM and now the merc is back
STR16	New113AIMMercMailTexts[] =
{
	// Monk
	u"PD z Serwera AIM: Wiadomość od - Victor Kolesnikov",
	u"Hej, tu Monk. Dostałem Twoją wiadomość. Już jestem z powrotem  - jeśli chcesz się skontaktować. ± ± Zadzwoń. ±",

	// Brain
	u"PD z Serwera AIM: Wiadomość od - Janno Allik",
	u"Jestem już gotów do przyjęcia nowego zadania. Wszystko musi mieć swoją porę. ± ± Janno Allik ±",

	// Scream
	u"PD z Serwera AIM: Wiadomość od - Lennart Vilde",
	u"Lennart Vilde jest obecnie dostępny! ±",

	// Henning
	u"PD z Serwera AIM: Wiadomość od - Henning von Branitz",
	u"Otrzymałem Twoją wiadomość, dziękuję. Jeśli chcesz omówić możliwość zatrudnienia, skontaktuj się ze mną za pośrednictwem strony AIM . ± ± Na razie! ± ± Henning von Branitz ±",

	// Luc
	u"PD z Serwera AIM: Wiadomość od - Luc Fabre",
	u"Otrzymałem wiadomość, merci! Chętnie rozważę Twoje propozycje. Wiesz, gdzie mnie znaleźć. ± ± Oczekuję odpowiedzi ±",

	// Laura
	u"PD z Serwera AIM: Wiadomość od - Laura Colin",
	u"Pozdrowienia! Dobrze, że zostawiłeś wiadomość.  Sprawa wygląda interesująco. ± ± Zajrzyj jeszcze raz do AIM. Chętnie poznam więcej informacji. ± ± Wyrazy szacunku ± ± Dr Laura Colin ±",

	// Grace
	u"PD z Serwera AIM: Wiadomość od - Graziella Girelli",
	u"Chciałeś się ze mną skontaktować, ale Ci się nie udało.± ± Miałam spotkanie rodzinne, na pewno to rozumiesz. Teraz mam już dość swojej rodziny i bardzo się ucieszę, jeśli skontaktujesz się ze mną ponownie za pośrednictwem witryny AIM . ± ± Ciao! ±",

	// Rudolf
	u"PD z Serwera AIM: Wiadomość od - Rudolf Steiger",
	u"Wiesz, ile telefonów odbieram każdego dnia? Co drugi baran myśli, że może do mnie wydzwaniać.  ± ± W każdym razie już jestem, jeśli masz dla mnie coś ciekawego. ±",

	// TODO.Translate
	// WANNE: Generic mail, for additional merc made by modders, index >= 178
	u"FW from AIM Server: Message about merc availability",
	u"I got your message. Waiting for your call. ±",
};

// WANNE: These are the missing skills from the impass.edt file
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16 MissingIMPSkillsDescriptions[] =
{
	// Sniper
	u"Snajper: Sokole oczy! Możesz odstrzelić skrzydła muszce ze stu jardów. ± ",
	// Camouflage
	u"Kamuflaż: Przy tobie nawet krzaki wyglądają na sztuczne! ± ",	
	// SANDRO - new strings for new traits added
	// Ranger
	u"Strażnik: To ty jesteś tym z pustyni Teksasu! ± ",	
	// Gunslinger
	u"Rewolwerowiec: Z pistoletem lub dwoma, możesz być tak śmiercionośny jak Billy Kid! ± ",
	// Squadleader
	u"Przywódca: Urodzony dowódca i szef, jesteś naprawdę grubą rybą bez kitu! ± ",
	// Technician
	u"Mechanik: Naprawa sprzętu, rozbrajanie pułapek, podkładanie bomb, to twoja działka! ± ",
	// Doctor
	u"Chirurg: Możesz przeprowadzić skomplikowaną operację przy użyciu scyzoryka i gumy do żucia! ± ",
	// Athletics
	u"Atleta: Kondycji mógłby ci pozazdrościć niejeden maratończyk! ± ",
	// Bodybuilding
	u"Budowa ciała: Ta ogromna muskularna postać, której nie sposób przeoczyć, to w rzeczy samej ty! ± ",
	// Demolitions
	u"Materiały wybuchowe: Potrafisz wysadzić miasto przy użyciu standardowego wyposażenia kuchni! ± ",
	// Scouting
	u"Zwiadowca: Nic nie umknie twej uwadze! ± ",
	// Covert ops
	u"Covert Operations: You make 007 look like an amateur! ± ",		// TODO.Translate
	// Radio Operator
	u"Radio Operator: Your usage of communication devices broaden your team's tactical and strategic skills. ± ",	// TOO.Translate
};

STR16 NewInvMessage[] = 
{
	u"Nie możesz teraz podnieść plecaka.",
	u"Nie ma miejsca, aby położyć tutaj plecak",
	u"Nie znaleziono plecaka",
	u"Zamek błyskawiczny działa tylko podczas walki.",
	u"Nie możesz się przemieszczać, gdy zamek plecaka jest aktywny.",
	u"Na pewno chcesz sprzedać wszystkie przedmioty z tego sektora?",
	u"Na pewno chcesz skasować wszystkie przedmioty z tego sektora?",
	u"Nie można wspinać się z plecakiem",
	u"All backpacks dropped",	// TODO.Translate
	u"All owned backpacks picked up",
};

// WANNE - MP: Multiplayer messages
STR16 MPServerMessage[] =
{
	// 0
	u"Inicjacja serwera RakNet...",
	u"Serwer wł., oczekiwanie na połączenie",
	u"Musisz teraz połączyć swojego klienta z serwerem, wciskając 2",
	u"Serwer już działa",
	u"Wł. nie powiodło się. Przerwanie.",
	// 5
	u"%d/%d klientów gotowych na tryb realtime.",
	u"Serwer rozłączony i wył.",
	u"Serwer nie działa",
	u"Ładowanie klientów, czekaj.",
	u"Nie można zmieniać miejsc zrzutu po starcie serwera.",
	// 10
	u"Wysłano '%S' pliku - 100/100",
	u"Zakończono wysyłanie plików do '%S'.",
	u"Rozpoczęto wysyłanie plików do '%S'.",
	u"Use the Airspace view to select a map you wish to play. If you want to change the map you have to do this before clicking the 'Start Game' button.",	// TODO.Translate
};

STR16 MPClientMessage[] =
{
	// 0
	u"Inicjacja klienta RakNet…",
	u"Łączenie z IP: %S ...",
	u"Otrzymano ustawienia:",
	u"Jesteś już połączony.",
	u"Jesteś już w trakcie łączenia",
	// 5
	u"Klient #%d - '%S' wynajął '%s'.",
	u"Klient #%d - '%S' has hired another merc.",
	u"Gotowy! Wszystkich gotowych - %d/%d.",
	u"Nie jesteś już gotowy. Gotowych - %d/%d.",
	u"Początek bitwy...",
	// 10
	u"Klient #%d - '%S' jest gotów. Gotowych - %d/%d.",
	u"Klient #%d - '%S' nie jest już gotowy. Gotowych - %d/%d",
	u"Jesteś gotów. Czekanie na pozostałych… Naciśnij OK., jeśli już nie jesteś gotów.",
	u"Zaczynajmy już!",
	u"Klient A musi działać, by zacząć grę.",
	// 15
	u"Nie można zacząć. Brak najemników.",
	u"Czekaj na zgodę serwera, by odblokować laptopa…",
	u"Przerwano",
	u"Koniec przerwania",
	u"Położenie siatki myszy:",
	// 20
	u"X: %d, Y: %d",
	u"Numer siatki %d",
	u"Właściwości serwera",
	u"Ustaw ręcznie stopień nadrzędności serwera: ‘1’ – wł.laptop/rekrut.; ‘2’- wł./ładuj poziom; ‘3’ – odblok. UI; ‘4’ – kończy rozmieszczanie",	
	u"Sektor=%s, MaxKlientów=%d, Max Najem=%d, Tryb_Gry=%d, TenSamNaj=%d, Mnożnik obraż.=%f, TuryCzas=%d, Sek/ruch=%d, Dis BobbyRay=%d, Wył Aim/Merc Ekwip=%d, Wył morale=%d, Test=%d",
	// 25
	u"",
	u"Nowe połączenie Client #%d - '%S'.",
	u"Drużyna: %d.",//not used any more
	u"'%s' (klient %d - '%S') zabity przez '%s' (client %d - '%S')",
	u"Wyrzucono #%d - '%S'",
	// 30
	u"Zacząć turę dla klientów. #1: %S, #2: %S, #3: %S, #4: %S",
	u"Początek tury dla #%d",
	u"Żądanie trybu realtime…",
	u"Zmieniono w tryb realtime.",
	u"Błąd. Coś poszło nie tak przy przełączaniu.",
	// 35
	u"Odblokować laptopy? (Czy gracze są już podłączeni?)",
	u"Serwer odblokował laptopa. Zaczynaj rekrutować!",
	u"Przerywający",
	u"Nie możesz zmieniać strefy zrzutu, jeśli nie  jesteś serwerem gry.",
	u"Odrzuciłeś ofertę poddania się, gdyż grasz w trybie Multiplayer.",
	// 40
	u"Wszyscy twoi ludzie są martwi!",
	u"Tryb obserwatora wł..",
	u"Zostałeś pokonany!",
	u"Wspinanie wyłączone w MP",
	u"Wynajęto '%s'",
	// 45
	u"Nie możesz zmienić mapy w trakcie dokonywania zakupu",
	u"Mapa zmieniona na '%s'",
	u"Klient '%s' rozłączony, usuwanie z gry",
	u"Zostałeś rozłączony, powrót do głównego menu",
	u"Próba połączenia zakończona niepowodzeniem, kolejna poróba za 5 sekund, %i prób pozostało...",
	//50
	u"Próba połączenia zakończona niepowodzeniem, rezygnacja z kolejnych prób...",
	u"Nie możesz rozpocząć gry dopóki nie są podłączeni inni gracze",
	u"%s : %s",
	u"Wyślij do wszystkich",
	u"Wyślij do sprzymierzeńców",
	// 55
	u"Nie można dołączyć do gry. Ta gra już się rozpoczęła",
	u"%s (drużyna): %s",
	u"#%i - '%s'",
	u"%S - 100/100",
	u"%S - %i/100",
	// 60
	u"Pobrano wszystkie pliki z serwera.",
	u"Pobrano '%S' z serwera",
	u"Rozpoczęto pobieranie '%S' z serwera",
	u"Nie można rozpocząć gry dopóki wszyscy nie zakończą pobierania plików z serwera",
	u"Ten serwer przed rozpoczęciem gry wymaga pobrania zmodyfikowanych plików, czy chcesz kontynuować",
	// 65
	u"Naciśnij 'Gotowe' aby przejść do ekranu taktycznego",
	u"Nie można się połączyć ponieważ twoja wersja %S różni się od wersji %S na serwerze.",
	u"Zabiłeś wrogą jednostkę",
	u"Nie można dołączyć do gry. Ta gra już się rozpoczęła",
	u"The server has choosen New Inventory (NIV), but your screen resolution does not support NIV.",
	// 70		// TODO.Translate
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
	u"Pn", //- Północ
	u"W", //- Wschód
	u"Pd", //- Południe
	u"Z", //- Zachód
	u"C",   // "C" - Centralny
};

STR16 gszMPTeamNames[] =
{
	u"Foxtrot",
	u"Bravo",
	u"Delta",
	u"Charlie",
	u"N/D",         // Acronym of Not Applicable
};

STR16 gszMPMapscreenText[] =
{
	u"Tryb gry: ",
	u"Gracze: ",
	u"Mercs each: ",
	u"Nie możesz zmienić początkowego wierzchołka dopóki laptop jest odblokowany.",
	u"Nie możesz zmieniać drużyn dopóki laptop jest odblokowany.",
	u"Losowi najemnicy: ",
	u"T", //if "Y" means Yes here
	u"Poziom trudności:",
	u"Wersja serwera:",
};

STR16 gzMPSScreenText[] =
{
	u"Tabela punktów",
	u"Kontynuuj",
	u"Anuluj",
	u"Gracz",
	u"Zabitych",
	u"Liczba zgonów",
	u"Armia królowej",
	u"Trafienia",
	u"Strzały chybione",
	u"Celność",
	u"Obrażenia zadane",
	u"Obrażenia otrzymane",
	u"Czekaj na połączenie z serwerem aby nacisnąć 'Kontynuuj'",
};

STR16 gzMPCScreenText[] =
{
	u"Anuluj",
	u"Łączenie z serwerem",
	u"Pobieranie ustawień serwera",
	u"Pobieranie plików",
	u"Naciśnij 'ESC' aby anulować lub 'Y' aby wejść na chat",
	u"Naciśnij 'ESC'aby anuować",
	u"Gotowe",
};

STR16 gzMPChatToggleText[] =
{
	u"Wyślij do wszystkich",
	u"Wyślij do sprzymierzeńców",
};

STR16 gzMPChatboxText[] =
{
	u"Multiplayer Chat",
	u"Chat: Naciśnij 'ENTER' aby wysłać lub 'ESC' by anulować",
};

// Following strings added - SANDRO
STR16 pSkillTraitBeginIMPStrings[] =
{
	// Odnośnie starych umiejętności
	u"Na następnej stronie, wybierzesz umiejętności dotyczące twojej specjalizacji jako najemnika. Nie można wybrać więcej niż dwóch różnych umiejętności, albo jednej w stopniu eksperta.",
	
	//L"Możesz także wybrać jedną, albo nawet nie wybrać żadnej umiejętności, co da ci bonus do liczby punktów atrybutów. Zauważ, że elektronika i oburęczność nie mogą być wybrane w stopniu eksperta.",

	// TODO.Translate (added Camouflage)
	u"You can also choose only one or even no traits, which will give you a bonus to your attribute points as a compensation. Note that Electronics, Ambidextrous and Camouflage traits cannot be achieved at expert levels.",

	// Odnośnie nowych/pomniejszych umiejętności
	u"Następny etap dotyczy wybierania umiejętności dotyczących twojej specjalizacji jako najemnika. Na pierwszej stronie, możesz wybrać do %d głównych umiejętności, które reprezentują twoją rolę w zespole. Druga strona to lista pomniejszych cech, które reprezentują twoją osobowość.",
	u"Wybranie więcej niż %d jednocześnie jest niemożliwe. Oznacza to, że jeżeli nie wybierzesz żadnych głównych umiejętności, możesz wybrać %d pomniejsze cechy. Jeśli wybierzesz 2 główne umiejętności (albo jedną zaawansowaną), możesz wybrać tylko %d cechę dodatkową...",
};

STR16 sgAttributeSelectionText[] = 
{
	u"Proszę, wybierz swoje atrybuty fizyczne zgodnie z twoimi prawdziwymi umiejętnościami. Nie możesz podnieść żadnego z powyższych wyników.",
	u"Przegląd atrybutów i umiejętności I.M.P..",
	u"Punkty bonusowe.:",
	u"Poziom startowy",
	// New strings for new traits
	u"Na następnej stronie wybierzesz swoje atrybuty fizyczne i umiejętności. 'Atrybuty' to: zdrowie, zwinność, zręczność, siła oraz inteligencja. Atrybuty nie mogą być niższe niż %d.",
	u"Reszta to 'umiejętności', w przeciwieństwie do atrybutów, mogą być ustawione na zero, co oznacza, że nie masz w nich kompletnie żadnej wprawy.",
	u"Wszystkie punkty są na początku ustawione na minimum. Zauważ, że niektóre atrybuty są ustawione na wartościach, co ma związek z wcześniej wybranymi umiejętnościami. Nie możesz ustawić ich niżej.",
};

STR16 pCharacterTraitBeginIMPStrings[] =
{
	u"Analiza charakteru I.M.P.",
	u"Analiza charakteru to następny krok w tworzeniu twojego profile. Na pierwszej stronie zostanie ci przedstawiona lista cech charakteru do wybrania. Domyślamy się, że możesz identyfikować się z większą ich ilością, jednak będziesz mógł wybrać tylko jedną. Wybierz taką, z którą czujesz się najbardziej związany.",
	u"Druga strona przedstawia listę niepełnosprawności, na które możesz cierpieć. Jeśli cierpisz na jedną z nich, wybierz ją (wierzymy, że każdy ma tylko jedną taką niepełnosprawność). Bądź szczery, ponieważ to ważne, by poinformować potencjalnych pracodawców o twoim faktycznym stanie zdrowia.",
};

STR16 gzIMPAttitudesText[]=
{
	u"Normalny",
	u"Przyjazny",
	u"Samotnik",
	u"Optymista",
	u"Pesymista",
	u"Agresywny",
	u"Arogancki",
	u"Gruba ryba",
	u"Dupek",
	u"Tchórz",
	u"Nastawienie I.M.P.-a",
};

STR16 gzIMPCharacterTraitText[]=
{
	u"Normalny",
	u"Towarzyski",
	u"Samotnik",
	u"Optymista",
	u"Asertywny",
	u"Intelektualista",
	u"Prymityw",
	u"Agresywny",
	u"Flegmatyk",
	u"Nieustraszony",
	u"Pacyfista",
	u"Podstępny",
	u"Gwiazdor",
	u"Cechy charakteru I.M.P.-a",
};

STR16 gzIMPColorChoosingText[] = 
{
	u"Kolory i sylwetka ciała I.M.P.-a",
	u"Kolory I.M.P.",
	u"Proszę wybrać odpowiednie kolory skóry, włosów i ubrań oraz swoją sylwetkę ciała.",
	u" Proszę wybrać odpowiednie kolory skóry, włosów i ubrań.",
	u"Zaznacz, by używać alternatywnego sposobu trzymania broni.",
	u"\n(Uwaga: będziesz potrzebować do tego dużej siły.)",
};

STR16 sColorChoiceExplanationTexts[]=
{
	u"Kolor włosów",
	u"Kolor skóry",
	u"Kolor koszulki",
	u"Kolor spodni",
	u"Normalne ciało",
	u"Duże ciało",
};

STR16 gzIMPDisabilityTraitText[]=
{
	u"Bez niepełnosprawności",
	u"Nie lubi ciepła",
	u"Nerwowy",
	u"Klaustrofobik",
	u"Nie umie pływać",
	u"Boi się owadów",
	u"Zapominalski",
	u"Psychol",
	u"Deaf",
	u"Shortsighted",
	u"Niepełnosprawności I.M.P.-a",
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

// HEADROCK HAM 3.6: Error strings for assigning a merc to a facility
STR16 gzFacilityErrorMessage[]=
{
	u"%s nie ma wystarczającej siły, by tego dokonać",
	u"%s nie ma wystarczającej zręczności, by tego dokonać",
	u"%s nie ma wystarczającej zwinności, by tego dokonać",
	u"%s nie ma dość zdrowia, by tego dokonać",
	u"%s nie ma wystarczającej inteligencji, by tego dokonać",
	u"%s nie ma wystarczającej celności, by tego dokonać",
	// 6 - 10
	u"%s nie ma wystarczających um. medycznych, by tego dokonać.",
	u"%s nie ma wystarczających um. mechaniki, by tego dokonać.",
	u"%s nie ma wystarczających um. dowodzenia, by tego dokonać.",
	u"%s nie ma wystarczających um. mat. wyb., by tego dokonać.",
	u"%s nie ma wystarczającego doświadczenia, by tego dokonać.",
	// 11 - 15
	u"%s ma za małe morale, by tego dokonać",
	u"%s nie ma wystarczająco dużo energii, by tego dokonać",
	u"W %s jest zbyt mała lojalność. Mieszkańcy nie pozwolą ci tego zrobić.",
	u"W %s pracuje już zbyt wiele osób.",
	u"W %s zbyt wiele osób wykonuje już to polecenie.",
	// 16 - 20
	u"%s nie znajduje przedmiotów do naprawy.",
	u"%s traci nieco %s, pracując w sektorze %s",
	u"%s traci nieco %s, pracując w %s w sektorze %s",
	u"%s odnosi rany, pracując w sektorze %s i wymaga natychmiastowej pomocy medycznej!",
	u"%s odnosi rany, pracując w %s w sektorze %s i wymaga natychmiastowej pomocy medycznej!",
	// 21 - 25
	u"%s odnosi rany, pracując w sektorze %s. Nie wygląda to jednak bardzo poważnie.",
	u"%s odnosi rany, pracując w %s w sektorze %s. Nie wygląda to jednak bardzo poważnie.",
	u"Mieszkańcy miasta %s wydają się poirytowani tym, że %s przebywa w ich okolicy.",
	u"Mieszkańcy miasta %s wydają się poirytowani tym, że %s pracuje w %s.",
	u"%s po swych działaniach w sektorze %s powoduje spadek poparcia w regionie.",
	// 26 - 30
	u"%s swymi działaniami w %s w %s powoduje spadek poparcia w regionie.",
	u"%s jest w stanie upojenia alkoholowego",
	u"%s ciężko choruje w sektorze %s i przechodzi w stan spoczynku",
	u"%s cięzko choruje i nie może dalej pracować w %s w %s",
	u"%s doznaje ciężkich obrażeń w sektorze %s",	//	%s was injured in sector %s. // <--- This is a log message string.
	// 31 - 35
	u"%s doznaje ciężkich obrażeń w sektorze %s", //<--- This is a log message string.
	u"Obecni więźniowie zdają sobie sprawę, iż %s jest najemnikiem.",
	u"%s jest obecnie powszechnie znany jako kapuś. Odczekaj przynajmniej %d godzin(ę).",


};

STR16 gzFacilityRiskResultStrings[]=
{
	u"Siła",
	u"Zwinność",
	u"Zręczność",
	u"Inteligencja",
	u"Zdrowie",
	u"Umiejętności strzeleckie",   //short: "Um. strzeleckie"
	// 5-10
	u"Umiejętność dowodzenia",   //short: "Um. dowodzenia"
	u"Znajomość mechaniki",   //short: "Zn. mechaniki"
	u"Wiedza medyczna",
	u"Znajomość materiałów wybuchowych",   //short: "Zn. mat. wybuchowych"
};

STR16 gzFacilityAssignmentStrings[]=
{
	u"AMBIENT",
	u"Staff",
	u"Eat",// TODO.Translate
	u"Odpoczywa",
	u"Naprawa ekwipunku",
	u"Naprawa %s",
	u"Naprawa Robota",
	// 6-10
	u"Lekarz",
	u"Pacjent",
	u"Trening siły",
	u"Trening zręczności",
	u"Trening zwinności",
	u"Trening zdrowia",
	// 11-15
	u"Trening um. strzeleckich",
	u"Trening wiedzy medycznej",
	u"Trening zn. mechaniki",
	u"Trening dowodzenia",
	u"Trening zn. mat. wybuchowych",
	// 16-20
	u"Uczeń siła",
	u"Uczeń zręczność",
	u"Uczeń zwinność",
	u"Uczeń zdrowie",
	u"Uczeń um. strzeleckie",
	// 21-25
	u"Uczeń wiedza medyczna",
	u"Uczeń zn. mechaniki",
	u"Uczeń um. dowodzenia",
	u"Uczeń zn. mat. wybuchowych",
	u"Instruktor siła",
	// 26-30
	u"Instruktor zręczność",
	u"Instruktor zwinność",
	u"Instruktor zdrowie",
	u"Instruktor um. strzeleckie",
	u"Instruktor wiedza medyczna",
	// 30-35
	u"Instruktor zn. mechaniki",
	u"Instruktor um. dowodzenia",
	u"Instruktor zn. mat. wybuchowych",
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
	u"Jagged Alliance 2 v1.13 trybie okienkowym wymaga głębi koloru 16-bitowego lub mniej.",
	u"Jagged Alliance 2 v1.13 fullscreen mode requires to run at your desktop resolution (%d x %d) or less.",	// TODO.Translate
	u"Internal error in reading %s slots from Savegame: Number of slots in Savegame (%d) differs from defined slots in ja2_options.ini settings (%d)",	// TODO.Translate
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
	u"Masz cwelu!",
	u"A masz!",
	u"Nażryj się!",
	u"Jesteście moi!",
	u"Zdychaj!",
	u"Boisz się kurwo?",
	u"To dopiero zaboli!",
	u"Dawaj skurwielu!",
	u"Dawaj! Nie mam całego dnia!",
	u"Chodź do tatusia!",
	u"Zaraz pójdziesz do piachu!",
	u"Wracasz do domu w dębowej jesionce frajerze!",
	u"Chcesz się zabawić?"
	u"Trzeba było zostać w domu kurwo."
	u"Ciota!",
};

STR16 sEnemyTauntsFireLauncher[]=
{

	u"Urządzamy grilla.",
	u"Mam dla ciebie prezent.",
	u"Bum!",
	u"Uśmiech!",
};

STR16 sEnemyTauntsThrow[]=
{
	u"Łap!",
	u"A masz!",
	u"Przyszła kryska na Matyska!",
	u"To dla ciebie!",
	u"Hahahaha!",
	u"Łap świnio!",
	u"Uwielbiam to.",
};

STR16 sEnemyTauntsChargeKnife[]=
{
	u"Zedrę ci skalp!",
	u"Chodź do tatusia.",
	u"Pochwal się flakami!",
	u"Porżnę cię na kawałki!",
	u"Skurwysyny!",
};

STR16 sEnemyTauntsRunAway[]=
{
	u"Jesteśmy po uszy w gównie...",
	u"Idź do wojska -mówili. Nie ma chuja, nie po to!",
	u"Mam już dość.",
	u"O mój Boże.",
	u"Za to mi nie płacą.",
	u"Nie wytrzymam tego!",
	u"Wrócę z kumplami.",

};

STR16 sEnemyTauntsSeekNoise[]=
{
	u"Słyszałem to!",
	u"Kto tam?",
	u"Co to było?",
	u"Hej! Co do...",

};

STR16 sEnemyTauntsAlert[]=
{
	u"Są tutaj!",
	u"Czas zacząć zabawę."
	u"Liczyłem na to, że to się nie stanie.",

};

STR16 sEnemyTauntsGotHit[]=
{
	u"Au!",
	u"Uł...",
	u"To... boli!",
	u"Skurwysyny!",
	u"Pożałujecie... tego.",
	u"Co do..!",
	u"Teraz się... wkurwiłem.",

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
	u"|D|e|f|u|s|a|l |K|i|t",	// TODO.Translate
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
	u"\n \nThis item can be used to pick open locked\ndoors or containers.\n \nLockpicking is silent, although it requires\nsubstantial mechanical skill to pick anything\nbut the simplest locks. This item modifies\nthe lockpicking chance by ", //JMich_SkillsModifiers: needs to be followed by a number		// TODO.Translate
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

//Ja25 UB

STR16	gzNewLaptopMessages[]=
{
	u"Zapytaj o naszą specjalną ofertę",
	u"Temporarily Unavailable",
	u"This special press preview of Jagged Alliance 2: Unfinished Business contains the only first 6 sector maps. The final version of the game will feature many more - please see the included readme file for details.",
};

STR16	zNewTacticalMessages[]=
{
	//L"Odległość od celu (w polach): %d, Jasność = %d/%d",
	u"Nadajnik został podłączony do twojego laptopa.",
	u"Nie możesz zatrudnić %s(a)",
	u"Na określony czas, poniższe honorarium pokryje koszt całej misji razem z wyposażeniem zamieszczonym poniżej.",
	u"Zatrudnij %s(a) już teraz i weź udział w naszej promocji 'jedno honorarium pokrywa wszystko'.  Ponadto w tej niewiarygodnej ofercie cały ekwipunek najemnika otrzymasz za darmo.",
	u"Honorarium",
	u"Ktoś jest w sektorze...",
	//L"Zasięg broni (w polach): %d, Szansa na trafienie: %d procent",
	u"Pokaż osłonę",
	u"Zasięg wzroku",
	u"Nowi rekruci nie mogą tam przybyć.",
	u"Dopóki twój laptop będzie bez nadajnika, nie będziesz mógł zatrudniać nowych członków zespołu.  Możliwe, że to odpowiedni moment by odczytać zapisany stan gry lub zacząć grać od nowa!",
	u"%s słyszy dźwięk zgniatanego metalu dochodzący spod ciała Jerry'ego.  Niestety zabrzmiało to jak dźwięk zgniatanej anteny twojego laptopa.",  //the %s is the name of a merc.  @@@  Modified
	u"Po przejrzeniu notatki pozostawionej przez podkomendanta Morrisa, %s zauważa pewną możliwość.  Notatka zawiera koordynaty potrzebne do wystrzelenia pocisków w stronę różnych miast w Arulco. Są na niej również współrzędne, z których pociski te zostaną wystrzelone.",
	u"Przyglądając się panelowi kontrolnemu, %s spostrzega, że liczby można zamienić tak, by pociski zniszczyły tę placówkę.  %s musi znaleźć drogę ucieczki. Winda zdaje się być najszybszym rozwiązaniem...",
	u"Grasz w trybie CZŁOWIEKA Z ŻELAZA i nie możesz zapisywać gry, gdy wróg jest w sektorze.",	//	@@@  new text
	u"(Nie można zapisywać gry podczas walki)", //@@@@ new text
	u"Kampania ma więcej niż 30 postaci.",							// @@@ new text
	u"Nie można odnaleźć kampanii.",																	// @@@ new text
	u"Kampania: Standardowa ( %S )",																							// @@@ new text
	u"Kampania: %S",																													// @@@ new text
	u"Wybrałeś kampanię %S. Ta kampania została stworzona przez fanów gry. Czy jesteś pewien, że chcesz w nią zagrać?",			// @@@ new text
	u"Żeby użyć edytora powinieneś wcześniej wybrać kampanię inną niż standardowa.",		///@@new
	// anv: extra iron man modes
	u"Grasz w trybie CZŁOWIEKA Z ŻELIWA i nie możesz zapisywać gry w trakcie walki turowej.",
	u"Grasz w trybie CZŁOWIEKA ZE STALI i możesz zapisywać grę tylko raz dziennie, o %02d:00.",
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

#endif //POLISH
