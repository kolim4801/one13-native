// Modified 2026-12-20 by the JA2 Native Port contributors: fix French save prompt, typo, and apostrophe glyphs.
// Modified 2026-12-16 by the JA2 Native Port contributors: add missing armor repair and poison damage tooltips. Add the final weapon tooltip entry and restore multiplayer and IMP format placeholders.
// Modified 2026-12-15 by the JA2 Native Port contributors: add missing web titles and restore the editor item stats text as UTF-16.
// Modified 2026-10-30 by the JA2 Native Port contributors: encyclopedia filter text sizes, wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("FRENCH")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
#else
	#include "Language Defines.h"
	#ifdef FRENCH
		#include "Text.h"
		#include "FileMan.h"
		#include "Scheduling.h"
		#include "EditorMercs.h"
		#include "Item Statistics.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_FrenchText_public_symbol(void){;}

#ifdef FRENCH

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
	u"Lieux", // 0
	u"Personnages",
	u"Objets",
	u"Quêtes",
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
	u"Quitter",
};

STR16	pOtherButtonsText[] =
{
	u"Briefing", 
	u"Accepter",
};

STR16	pOtherButtonsHelpText[] =
{
	u"Briefing",
	u"Accepter mission",
};


STR16	pLocationPageText[] =
{
	u"Page préc.",
	u"Photo", 
	u"Page suiv.",
};

STR16	pSectorPageText[] =
{
	u"<<",
	u"Accueil",
	u">>",
	u"Type : ",
	u"Vide",
	u"Pas de mission définie. Ajouter mission au fichier TableData\\BriefingRoom\\BriefingRoom.xml. La première mission doit être visible. Mettre la valeur Hidden = 0.",
	u"Salle de briefing. Appuyez sur la touche 'ENTRÉE'.",
};

STR16	pEncyclopediaTypeText[] = 
{
	u"Inconnu",// 0 - unknown
	u"Ville", //1 - cities
	u"Site SAM", //2 - SAM Site
	u"Autre lieu", //3 - other location
	u"Mine", //4 - mines 
	u"Base militaire", //5 - military complex 
	u"Laboratoire",  //6 - laboratory complex 
	u"Entreprise", //7 - factory complex 
	u"Hôpital", //8 - hospital 
	u"Prison", //9 - prison
    u"Aéroport", //10 - air port 
};

STR16	pEncyclopediaHelpCharacterText[] = 
{
	u"Voir tout",
	u"Voir AIM",
	u"Voir MERC",
	u"Voir PR",
	u"Voir PNJ",
	u"Voir Véhicule",
	u"Voir IMP",
	u"Voir PNJE",
	u"Filtre",
};

STR16	pEncyclopediaShortCharacterText[] = 
{
	u"Tout",
	u"AIM",
	u"MERC",
	u"PR",
	u"PNJ",
	u"Véh.",
	u"IMP",
	u"PNJE",
	u"Filtre",
};

STR16	pEncyclopediaHelpText[] = 
{
	u"Voir tout",
	u"Voir Ville",
	u"Voir Site SAM",
	u"Voir Autre lieu",
	u"Voir mine",
	u"Voir Base militaire",
	u"Voir Laboratoire",
	u"Voir Entreprise",
	u"Voir Hôpital",
	u"Voir prison",
	u"Voir Aéroport",
};

STR16	pEncyclopediaSkrotyText[] = 
{
	u"Tout",
	u"Ville",
	u"SAM",
	u"Autre",
	u"Mine",
	u"Milit.",
	u"Labo.",
	u"Usine",
	u"Hôpit.",
	u"Prison",
	u"Aérop.",
};

STR16	pEncyclopediaFilterLocationText[] =
{//major location filter button text max 7 chars
//..L"------v"
	u"Tout",//0
	u"Ville",
	u"SAM",
	u"Mine",
	u"Aérop.",
	u"Nature",
	u"Ss-sol",
	u"Instal.",
	u"Autre",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Voir tout.",//facility index + 1
	u"Voir ville.",
	u"Voir site SAM.",
	u"Voir mine.",
	u"Voir aéroport.",
	u"Voir les extérieurs.",
	u"Voir les sous-sols.",
	u"Voir secteur avec installation(s)\n[|B|G] Suivant\n[|B|D] Réinitialise filtre.",
	u"Voir autre secteur.",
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
	u"Tout",//0
	u"AIM",
	u"MERC",
	u"PR",
	u"PNJ",
	u"IMP",
	u"Autre",//add new filter buttons before other
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Voir tout.",//Other index + 1
	u"Voir membre de l'AIM.",
	u"Voir membre de MERC.",
	u"Voir rebellle.",
	u"Voir Personnage Non Jouable.",
	u"Voir personnage IMP.",
	u"Voir autre personnage\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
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
	u"Véh.",
	u"PNJE",
	u"",//reserved. Insert new Other filters above!
};

STR16	pEncyclopediaFilterItemText[] = 
{//major item filter button text max 7 chars
//..L"------v"
	u"Tout",//0
	u"Arme",
	u"Munit.",
	u"Prot.",
	u"LBE",
	u"Acces.",
	u"Divers",//add new filter buttons before misc
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Tout voir",//misc index + 1
	u"Voir les armes\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
	u"Voir les munitions\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
	u"Voir les protections\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
	u"Voir l'équipement LBE\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
	u"Voir les accessoires\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
	u"Voir les objets\n[|B|G] Catégorie suivante\n[|B|D] Réinitialise filtre.",
};

STR16 pEncyclopediaSubFilterItemText[] =
{//item subfilter button text max 7 chars
//..L"------v"
//Guns......v"
	u"A/poing",
	u"PM",
	u"Mitra.",
	u"Fusil",
	u"Sniper",
	u"F/Ass.",
	u"FM",
	u"F/pompe",
	u"Arme/L",
	u"",//reserved. insert new gun filters above!
//Amunition.v"
	u"A/poing",
	u"PM",
	u"Mitra.",
	u"Fusil",
	u"Sniper",
	u"F/Ass.",
	u"FM",
	u"F/pompe",
	u"Arme/L",
	u"",//reserved. insert new ammo filters above!
//Armor.....v"
	u"Casque",
	u"Veste",
	u"Pant.",
	u"Blind.",
	u"",//reserved. insert new armor filters above!
//LBE.......v"
	u"Dédié",
	u"Veste",
	u"Sac",
	u"Sac/dos",
	u"Poche",
	u"Autre",
	u"",//reserved. insert new LBE filters above!
//Attachments"
	u"Optique",
	u"Attache",
	u"Bouche",
	u"Externe",
	u"Interne",
	u"Autre",
	u"",//reserved. insert new attachment filters above!
//Misc......v"
	u"A/bl.",
	u"A/Jet",
	u"Mêlée",
	u"Grenade",
	u"Explos.",
	u"Médical",
	u"Kit",
	u"Face",
	u"Autre",
	u"",//reserved. insert new misc filters above!
//add filters for a new button here
};

STR16 pEncyclopediaFilterQuestText[] =
{//major quest filter button text max 7 chars
//..L"------v"
	u"Tout",
	u"Activée",
	u"Achevée",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"Tout voir",//misc index + 1
	u"Voir les quêtes activées",
	u"Voir les quêtes achevées",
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
	u"Tout", //0
	u"Arme",
	u"Mun.",
	u"LBE",
	u"Divers",
	
	u"Tout", //5
	u"Arme",
	u"Munition",
	u"Mat. LBE",
	u"Divers",
};

STR16			BoxFilter[] =
{
	// Guns
	u"A/Lourde",
	u"A/Poing",
	u"PM",
	u"Mitrail.",
	u"Fusil",
	u"Sniper",
	u"F/Assaut",
	u"FM",
	u"F/Pompe",

	// Ammo
	u"A/Poing",
	u"PM", //10
	u"Mitrail.",
	u"Fusil",
	u"Sniper",
	u"F/Assaut",
	u"FM",
	u"F/Pompe",

	// Used
	u"Arme",
	u"Protection",
	u"Mat. LBE",
	u"Divers", //20

	// Armour
	u"Casque",
	u"Veste",
	u"Pantalon",
	u"Blindage",

	// Misc
	u"A/blanche",
	u"Arme/Jet",
	u"Mêlée",
	u"Grenade",
	u"Explosif",
	u"Médical", //30
	u"Kit&Habit",
	u"Mat. Face",
	u"Mat. LBE",
	u"Divers", //34
};
//-----------

// Editor
//Editor Taskbar Creation.cpp
STR16 iEditorItemStatsButtonsText[] =
{
	u"Supprimer",
	u"Article supprimer (|S|u|p|p|r)",
};

STR16 FaceDirs[8] = 
{ 
	u"NORD",
	u"NORD-Est",
	u"EST",
	u"SUD-EST",
	u"SUD",
	u"SUD-OUEST",
	u"OUEST",
	u"NORD-OUEST"
};

STR16 iEditorMercsToolbarText[] = 
{
 u"Activer l'affichage du joueur", //0
 u"Activer l'affichage des ennemis",
 u"Activer l'affichage des créatures",
 u"Activer l'affichage des rebelles",
 u"Activer l'affichage des civils",
 
 u"Joueur",
 u"Ennemi",
 u"Créature",
 u"Rebelle",
 u"Civil",
 
 u"PLACEMENT DÉTAILLÉ", //10
 u"Information général mode",
 u"Apparence physique mode",
 u"Attribut mode",
 u"Inventaire mode",
 u"ID profile mode",
 u"Calendrier mode",
 u"Calendrier mode",
 u"SUPPRIMER",
 u"Supprimer le mercenaire sélectionné (|S|u|p|p|r)",
 u"SUIVANT", //20
 u"Mercenaire suivant (|E|S|P|A|C|E)\nMercenaire précédente (|C|T|R|L+|E|S|P|A|C|E)",
 u"Changer l'existence prioritaire",
 u"Changer, si le placement a\naccès à toutes les portes",
 
 //Orders
 u"STATIONNAIRE",
 u"EN DÉFENSE",
 u"DE GARDE",
 u"CHERCHER LES ENNEMIS",
 u"PATROUILLE PROCHE",
 u"PATROUILLE LONTAINE",
 u"POINT DE RASSEMBLEMENT", //30
 u"TOUR DE PATROUILLE",
 
 //Attitudes
 u"DÉFENSE",
 u"SOLO BRAVE",
 u"SOUTIEN BRAVE",
 u"AGGRESIF",
 u"SOLO RUSÉ",
 u"SOUTIEN RUSÉ",
 
 u"Placez mercenaire face à %s",	// Max 30 characters
 
 u"Trouvé",
 u"MAUVAIS", //40
 u"FAIBLE",
 u"MOYEN",
 u"BON",
 u"EXCELLENT",
 
 u"MAUVAIS",
 u"FAIBLE",
 u"MOYEN",
 u"BON",
 u"EXCELLENT",
 
 u"Couleur précédente", //50
 u"Couleur suivante",
 
 u"Corps précédent",
 u"Corps suivant",
 
 u"Changer la variation de temps (+ ou - 15 minutes)",
 u"Changer la variation de temps (+ ou - 15 minutes)",
 u"Changer la variation de temps (+ ou - 15 minutes)",
 u"Changer la variation de temps (+ ou - 15 minutes)",
 
 u"Pas d'action",
 u"Pas d'action",
 u"Pas d'action", //60
 u"Pas d'action",
 
 u"Effacer le calendrier",
 
 u"trouver le mercenaire sélectionné",
};

STR16 iEditorBuildingsToolbarText[] =
{
	u"TOITS",  //0
	u"MURS",
	u"INFO PIÈCE",

	u"Placer les murs en utilisant la méthode de sélection",
	u"Placer les portes en utilisant la méthode de sélection",
	u"Placer les toits en utilisant la méthode de sélection",
	u"Placer les fenêtres en utilisant la méthode de sélection",
	u"Placer les murs endommagés en utilisant la méthode de sélection.",
	u"Placer les meubles en utilisant la méthode de sélection",
	u"Placer les décalcomanies murales en utilisant la méthode de sélection",
	u"Placer les étages en utilisant la méthode de sélection", //10
	u"Placer les meubles génériques en utilisant la méthode de sélection",
	u"Placer les murs avec la méthode rapide",
	u"Placer les portes avec la méthode rapide",
	u"Placer les fenêtres avec la méthode rapide",
	u"Placer les murs endommagés avec la méthode rapide",
	u"Verrouiller ou piéger les portes existantes",

	u"Ajouter une nouvelle salle",
	u"Éditer les murs de caverne.",
	u"Enlever un secteur de la construction existante.",
	u"Enlever une construction", //20
	u"Ajouter/remplacer le toit de la construction par un nouveau toit plat.",
	u"Copier une construction",
	u"Bouger une construction",
	u"Dessiner le numéro de pièce.\n(Maintenir |M|A|J pour réutiliser le numéro de pièce)",
	u"Supprimer le numéro de pièce",

	u"Activer le mode supprimer (|E)",
	u"Effacer le dernier changement (|R|e|t|o|u|r)",
	u"Taille du cycle (|A/|Z)",
	u"Toits (|H)",
	u"Murs (|W)", //30
	u"Info Pièce (|N)",
};

STR16 iEditorItemsToolbarText[] =
{
	u"Arm.", //0
	u"Mun.",
	u"Prot.",
	u"LBE",
	u"Exp",
	u"E1",
	u"E2",
	u"E3",
	u"Détentes",
	u"Clés",
	u"Cps",	//10
	u"Précédent (|,)",		// previous page
	u"Suivant (|.)",		// next page
};

STR16 iEditorMapInfoToolbarText[] =
{
	u"Ajouter une source de lumière ambiante", //0
	u"Basculer en fausse lumière ambiante.",
	u"Ajouter des réseaux de sortie (clic droit pour une requête existante).",
	u"Taille de cycle (|A/|Z)",
	u"Effacer le dernier changement (|R|e|t|o|u|r)",
	u"Basculer en mode supprimer (|E)",
	u"Spécifier un point au NORD pour valider le but.",
	u"Spécifier un point à l'OUEST pour valider le but.",
	u"Spécifier un point à l'EST pour valider le but.",
	u"Spécifier un point au SUD pour valider le but.",
	u"Spécifier un point du centre pour valider le but.", //10
	u"Spécifier un point isolé pour valider le but.",
};

STR16 iEditorOptionsToolbarText[]=
{
	u"Nouvelle carte",  //0
	u"Nouveau sous-sol",
	u"Nouveau niveau de caverne",
	u"Sauvegarder la carte (|C|T|R|L+|S)",
	u"Charger la carte (|C|T|R|L+|L)",
	u"Sélectionner un tileset",
	u"Quitter le mode éditeur",
	u"Quitter le jeu (|A|L|T+|X)",
	u"Créer un carte de radar",
	u"Une fois la carte vérifiée, elle sera sauvée sous le format original JA2. Les objets avec l'ID > 350 seront perdus.\nCette option est seulement valable sur les cartes de taille \"normale\" qui ne font pas référence aux nombre de réseaux (ex : réseau de sortie) > 25600.",
	u"Une fois la carte vérifiée et chargée, elle sera élargie automatiquement selon les rangées et colonnes choisies.",
};

STR16 iEditorTerrainToolbarText[] =
{
	u"Dessiner des textures de sol (|G)", //0
	u"Sélectionner les textures du sol de la carte",
	u"Placer les rives et falaises (|C)",
	u"Dessiner les routes (|P)",
	u"Dessiner les débris (|D)",
	u"Placer les arbres & buissons (|T)",
	u"Placer les rochers (|R)",
	u"Placer barrils & autres camelotes (|O)",
	u"Remplir le secteur",
	u"Effacer le dernier changement (|R|e|t|o|u|r)",
	u"Basculer en mode supprimer (|E)", //10
	u"Taille du cycle (|A/|Z)",
	u"Augmenter la densité du pinceau (|])",
	u"Diminuer la densité du pinceau (|[)",
};

STR16 iEditorTaskbarInternalText[]=
{
	u"Terrain", //0
	u"Bâtiment",
	u"Objets",
	u"Mercenaires",
	u"Info carte",
	u"Options",
	u"|./|, : Cycle entre les dimensions 'largeur : xx'\n|P|g |U|p/|P|g |D|n : case précédente/suivante pour l(es)'objet(s) sélectionné(s)/en méthode intelligente", //Terrain fasthelp text
	u"|./|, : Cycle entre les dimensions 'largeur : xx'\n|P|g |U|p/|P|g |D|n : case précédente/suivante pour l(es)'objet(s) sélectionné(s)/en méthode intelligente", //Buildings fasthelp text
	u"|E|S|P|A|C|E : Sélectionne l'objet suivant\n|C|T|R|L+|E|S|P|A|C|E : Sélectionne l'objet précédent\n \n|/ : Place le même objet sous le curseur de la souris\n|C|T|R|L+|/ : Place le nouveau objet sous le curseur de la souris", //Items fasthelp text
	u"|1-|9 : Pose de waypoints\n|C|T|R|L+|C/|C|T|R|L+|V : Copie/colle mercenaire", //Mercs fasthelp text
	u"|C|T|R|L+|G : Va à la case\n|M|A|J : fait défiler la carte au-delà de ses limites\n \n|I : (dés)active la carte vue de dessus\n|J : (dés)active l'affichage des terrains élevés\n|K : (dés)active les marqueurs de terrain élevé\n|M|A|J+|L : (dés)active les points d'angle de la carte\n|M|A|J+|T : (dés)active les feuillages\n|U : (dés)active la montée du monde\n \n|./|, : Cycle entre les dimensions 'largeur : xx'", //Map Info fasthelp text
	u"|C|T|R|L+|N : Crée une nouvelle carte\n \n|F|5 : Montre le résumé des informations/Carte du monde\n|F|1|0 : Retire toutes les lumières\n|F|1|1 : recule les horaires\n|F|1|2 : Efface les horaires\n \n|M|A|J+|R : (dés)active les placements aléatoires basés sur la quantité du/des objet(s) sélectionné(s)\n \nOptions en ligne de commande\n|-|F|A|I|R|E|C|A|R|T|E|S : Génère la carte de type radar\n|-|F|A|I|R|E|C|A|R|T|E|S|C|N|V : Génère la carte de type radar ainsi que le couvert pour la dernière version", //Options fasthelp text
};

//Editor Taskbar Utils.cpp

STR16 iRenderMapEntryPointsAndLightsText[] =
{
	u"Point d'entrée NORD", //0
	u"Point d'entrée OUEST",
	u"Point d'entrée EST",
	u"Point d'entrée SUD",
	u"Point d'entrée centre",
	u"Point d'entrée isolé",
	
	u"Principale",
	u"Nuit",
	u"24 heures",
};

STR16 iBuildTriggerNameText[] =
{
	u"Déclencheur de panique 1", //0
	u"Déclencheur de panique 2",
	u"Déclencheur de panique 3",
	u"Déclencheur %d",
	 
	u"Action de pression",
	u"Action de panique 1",
	u"Action de panique 2",
	u"Action de panique 3",
	u"Action %d",
};

STR16 iRenderDoorLockInfoText[]=
{
	u"Pas de verrouillage d'ID", //0
	u"Piège explosif",
	u"Piège électrique",
	u"Piège sonore",
	u"Alarme silencieuse",
	u"Super piège électrique", //5
	u"Piège sonore de maison close",
	u"Piège de niveau %d",
};

STR16 iRenderEditorInfoText[]=
{
	u"Enregistrer la carte au format vanilla JA2 (v1.12) (Version : 5.00/25)", //0
	u"Aucune carte n'est actuellement chargée.",
	u"Fichier :  %S, Tileset actuel :  %s",
	u"Élargir la carte au chargement",
};
//EditorBuildings.cpp
STR16 iUpdateBuildingsInfoText[] =
{
	u"BASCULER", //0
	u"VUES",
	u"MODE DE SÉLECTION",
	u"MÉTHODE RAPIDE",
	u"MODE DE CONSTRUCTION",
	u"Pièce #", //5
};

STR16 iRenderDoorEditingWindowText[] =
{
	u"Modification des attributs de verrouillage à l'index %d de la carte.",
	u"Verrouillage ID",
	u"Type de piège",
	u"Niveau du piège",
	u"Verrouillé",
};

//EditorItems.cpp

STR16 pInitEditorItemsInfoText[] = 
{
	u"Action de pression", //0
	u"Action de panique 1",
	u"Action de panique 2",
	u"Action de panique 3",
	u"Action %d",
	
	u"Déclencheur de panique 1", //5
	u"Déclencheur de panique 2",
	u"Déclencheur de panique 3",
	u"Déclencheur %d",
};

STR16 pDisplayItemStatisticsTex[] =
{
	u"Info Status Ligne 1",
	u"Info Status Ligne 2",
	u"Info Status Ligne 3",
	u"Info Status Ligne 4",
	u"Info Status Ligne 5",
};

//EditorMapInfo.cpp
STR16 pUpdateMapInfoText[] =
{
	u"R", //0
	u"G",
	u"B",
	
	u"Amorcer",
	u"Nuit",
	u"24 H", //5

	u"Rayon",

	u"Souterrain",
	u"Niveau de lumière",

	u"Extérieur",
	u"Sous-sol", //10
	u"Caves",

	u"Restreint",
	u"Défiler ID",

	u"Destination",
	u"Secteur", //15
	u"Destination",
	u"Niveau sous-sol",
	u"Dest.",
	u"Grille No",
};
//EditorMercs.cpp
CHAR16 gszScheduleActions[ 11 ][20] =
{
	u"Pas d'action",
	u"Porte verrouillée",
	u"Porte déverrouillée",
	u"Porte ouverte",
	u"Porte fermée",
	u"Aller à la No",
	u"Quitter le secteur",
	u"Entrer secteur",
	u"Rester secteur",
	u"Dormir",
	u"Ignorez cela !"
};

STR16 zDiffNames[5] = 
{ 
	u"Mauviette", 
	u"Simplet", 
	u"Moyen",
	u"Dur", 
	u"Utilisateurs de stéroïde seulement" 
};

STR16 EditMercStat[12] = 
{ 
	u"Santé max",
	u"Santé actuel",
	u"Force",
	u"Agilité",
	u"Dextérité",
	u"Charisme",
	u"Sagesse",
	u"Tir",
	u"Explosif",
	u"Médecine",
	u"Mécanique",
	u"Niveau exp", 
};


STR16 EditMercOrders[8] = 
{ 
	u"Stationnaire",
	u"En garde",
	u"Patrouille proche",
	u"Patrouille lointaine",
	u"Point de patrouille",
	u"Sur appel",
	u"Chercher ennemi", 
	u"Point de patrouille aléatoire",
};

STR16 EditMercAttitudes[6] = 
{ 
	u"Défensif",
	u"Solitaire courageux",
	u"Brave copain",
	u"Solitaire Rusé",
	u"Copain Rusé",
	u"Aggressif", 
};

STR16 pDisplayEditMercWindowText[] =
{
	u"Nom mercenaire :", //0
	u"Ordre :",
	u"Attitude de combat :",
};

STR16 pCreateEditMercWindowText[] = 
{
	u"Couleur mercenaire", //0
	u"Fait",
	
	u"Mercenaire précédent attendant les ordres",
	u"Mercenaire suivant attendant les ordres", 
	
	u"Mercenaire précédent pour l'attidude de combat",
	u"Mercenaire suivant pour l'attidude de combat",	//5
	
	u"Diminuer les stats du mercenaire",
	u"Augmenter les stats du mercenaire",
};

STR16 pDisplayBodyTypeInfoText[] =
{
	u"Aléatoire", //0
	u"Hme norm",
	u"Hme Grd",
	u"Hme trappu",
	u"Femme norm",
	u"Char NE", //5
	u"Char NO",
	u"Civil gros",
	u"H Civil",
	u"Minijupe",
	u"F Civil", //10
	u"Enf. chap.",
	u"Hummer",
	u"Eldorado",
	u"Camion glace",
	u"Jeep", //15
	u"Enf civil",
	u"Vache",
	u"Infirme",
	u"Robot désarmé",
	u"Larve", //20
	u"Jeune",
	u"Pt Monstre F",
	u"Pt Monstre M",
	u"Monstre Adt F",
	u"Monstre Adt M", //25
	u"Monstre Reine",
	u"Chat Sauvg",
};

STR16 pUpdateMercsInfoText[] = 
{
	u" --=ORDRES=-- ", //0
	u"--=ATTITUDE=--",
	
	u"ATTRIBUTS",
	u"RELATIF",
	
	u"ÉQUIPEMENT",
	u"RELATIF",
			
	u"ATTRIBUTS",
	u"RELATIF",
	
	u"Armée",
	u"Admin",
	u"Élite", //10
	
	u"Niveau d'exp.",
	u"Santé",
	u"Santé Max.",
	u"Tir",
	u"Force",
	u"Agilité",
	u"Dextérité",
	u"Sagesse",
	u"Commandement",
	u"Explosif", //20
	u"Médicine",
	u"Mécanique",
	u"Moral",
	
	u"Couleur cheveux :",
	u"Couleur peau :",
	u"Couleur veste :",
	u"Couleur pantalon :",
	
	u"ALÉATOIRE",
	u"ALÉATOIRE",
	u"ALÉATOIRE", //30
	u"ALÉATOIRE",
	
	u"En spécifiant un indice de profil, toutes les informations seront extraites du profil ",
	u"et remplacées par les valeurs que vous avez édité. Les fonctions d'édition seront aussi désactivées ",
	u"bien que vous soyez toujours en mesure de regarder les stats, etc. En appuyant sur ENTREE cela extraira ",
	u"automatiquement le numéro que vous avez tapé. Un champ vide effacera le profil. Le nombre ",
	u"actuel de profil allant de 0 à ",
	
	u"Profil actuel :  n/a              ",
	u"Profil actuel : %s",
	
	u"STATIONNAIRE",
	u"DE GARDE", //40
	u"EN DÉFENSE",
	u"CHERCHER LES ENNEMIS",
	u"PATROUILLE PROCHE",
	u"PATROUILLE LONTAINE",
	u"POINT DE RASSEMBLEMENT",
	u"TOUR DE PATROUILLE",

	u"Action",
	u"Temps",
	u"V",
	u"Grille No 1", //50
	u"Grille No 2",
	u"1)",
	u"2)",
	u"3)",
	u"4)",
	
	u"verrouillée",
	u"déverrouillée",
	u"ouverte",
	u"fermée",
	
	u"Cliquez sur la case adjacente à la porte que vous souhaitez %s.", //60
	u"Cliquez sur la case où vous voulez aller après avoir %s la porte.",
	u"Cliquez sur la case où vous voulez aller.",
	u"Cliquez sur la case où vous voulez dormir. Le personnage retournera automatiquement à sa position initiale lorsqu'il se lèvera.",
	u"Cliquez sur la ESC pour annuler l'entrée de cette ligne dans le calendrier.",
};

CHAR16 pRenderMercStringsText[][100] =
{
	u"Emplacement #%d",
	u"Ordres de patrouille sans waypoints",
	u"Waypoints sans ordres de patrouille",
};

STR16 pClearCurrentScheduleText[] =
{
	u"Pas d'action",
};

STR16 pCopyMercPlacementText[] =
{
	u"Placement non copié car aucun placement sélectionné.",
	u"Placement copié.",
};

STR16 pPasteMercPlacementText[] = 
{
	u"Placement non collé car aucun placement n'a été enregistré.",
	u"Placement collé.",
	u"Placement non collé car le nombre maximum de placement pour cette équipe est dépassé.",
};

//editscreen.cpp
STR16 pEditModeShutdownText[] = 
{
	u"Quitter l'éditeur ?",
};

STR16 pHandleKeyboardShortcutsText[] = 
{
	u"Êtes-vous sur de vouloir retirer toutes les lumières ?", //0
	u"Êtes-vous sur de vouloir inverser le calendrier ?",
	u"Êtes-vous sur de vouloir effacer tous les horaires ?",
	
	u"Cliquage de placement activé",
	u"Cliquage de placement désactivé",
	
	u"Dessin des hauteurs activés", //5
	u"Dessin des hauteurs désactivés",
	
	u"Nombre de points de bord : N=%d E=%d S=%d O=%d",
	
	u"Placement aléatoire activé",
	u"Placement aléatoire désactivé",
	
	u"Cacher la cîme des arbres", //10
	u"Montrer la cîme des arbres",
	
	u"Réinitialisation de l'aggrandissement de la carte",
	
	u"Ancienne méthode d'aggrandissement",
	u"Aggrandissement fait",
};

STR16 pPerformSelectedActionText[] = 
{
	u"Création de carte radar pour %S", //0
	
	u"Supprimer la carte actuelle et commencer un nouveau niveau de sous-sol ?",
	u"Supprimer la carte actuelle et commencer un nouveau niveau de cave ?",
	u"Supprimer la carte actuelle et commencer un nouveau niveau extérieur ?",
	
	u" Essuyer les textures du sol ? ",
};

STR16 pWaitForHelpScreenResponseText[] = 
{
	u"Début", //0
	u"Activer l'éditeur de faux éclairage. Marche/arrêt",

	u"INSER",
	u"Activer le mode de remplissage. Marche/arrêt",

	u"RET.AR",
	u"Annuler la dernière modification",

	u"SUPR",
	u"Effacement rapide d'objet sous le curseur de la souris",

	u"ESC",
	u"Quitter l'éditeur",

	u"PHAUT/PBAS", //10
	u"Changement d'objets qui doivent être collé",

	u"F1",
	u"Écran d'aide",

	u"F10",
	u"Sauvegarder la carte actuelle",

	u"F11",
	u"Charger la carte",

	u"+/-",
	u"Changer l'obscurité de .01",

	u"MAJ +/-",  //20
	u"Changer l'obscurité de .05",

	u"0 - 9",
	u"Changer le nom de carte/tileset",

	u"b",
	u"Changer la taille du pinceau",

	u"d",
	u"Dessiner des débris",

	u"o",
	u"Dessiner des obstacles",

	u"r", //30
	u"Dessiner des rochers",

	u"t",
	u"Activer l'affichage des arbres. Marche/arrêt",

	u"g",
	u"Dessiner les textures du sol",

	u"w",
	u"Dessiner les murs des bâtiments",

	u"e",
	u"Activer le mode effacer. Marche/arrêt",

	u"h",  //40
	u"Activer les toits. Marche/arrêt",
};

STR16 pAutoLoadMapText[] =
{
	u"La carte vient d'être corrompue. N'enregistrez pas, ne quittez pas, demandez à parler à Kris ! S'il n'est pas là, sauvez la carte en utilisant un nom de fichier temporaire et documentez tout ce que vous venez de faire, surtout la dernière action !",
	u"Le calendrier vient d'être corrompu. N'enregistrez pas, ne quittez pas, demandez à parler à Kris ! S'il n'est pas là, sauvez la carte en utilisant un nom de fichier temporaire et documentez tout ce que vous venez de faire, surtout la dernière action !",
};

STR16 pShowHighGroundText[] =
{
	u"Afficher les marqueurs des textures de sol",
	u"Cacher les marqueurs des textures de sol",
};

//Item Statistics.cpp
CHAR16 gszActionItemDesc[ 34 ][ 30 ] =	// NUM_ACTIONITEMS = 34
{
	u"Mine klaxon",
	u"Mine Flash",
	u"Explosion lacrymo",
	u"Explosion Assourd.",
	u"Explosion Fumée",
	u"Gaz moutarde",
	u"Mine",
	u"Ouvrir porte",
	u"Fermer porte",
	u"Puit caché 3x3 ",
	u"Puit caché 5x5",
	u"Pt Explosion",
	u"Moy Explosion",
	u"Grd Explosion",
	u"Encl porte",
	u"Encl Action1s",
	u"Encl Action2s",
	u"Encl Action3s",
	u"Encl Action4s",
	u"Entrer ds bordel",
	u"Sortir du Bordel",
	u"Alarme sbire",
	u"Sexe avec pute",
	u"Montrer pièce",
	u"Alarme locale",
	u"Alarme globale",
	u"Bruit klaxon",
	u"Déver. porte",
	u"Encl verrou",
	u"Déminer porte",
	u"Encl Obj press",
	u"Alarme musée",
	u"Alarme chtsvg",
	u"Grd lacrymo",
};

//Item Statistics.cpp
STR16 pUpdateItemStatsPanelText[] =
{
	u"Drapeaux M./A.", //0
	u"Aucun obj selec",
	u"Emp. dispo pour",
	u"Création aléatoire",
	u"Touche non modif",
	u"ID du proprio",
	u"Classe d'obj non incluse",
	u"Emp. vide verr",
	u"Statut",
	u"Balles",
	u"Niv piège", //10
	u"Quantité",
	u"Niv piège",
	u"Statut",
	u"Niv piège",
	u"Statut",
	u"Quantité",
	u"Niv piège",
	u"Dollars",
	u"Statut",
	u"Niv piège", //20
	u"Niv piège",
	u"Tolérance",
	u"Déclic alarme",
	u"Chance exist",// !!! Context
	u"B",// !!! Context
	u"R",
	u"S",
};

STR16 pSetupGameTypeFlagsText[] =
{
	u"Obj apparaît en mode SF et réaliste. (|B)", //0
	u"Obj apparaît slt en mode |réaliste.",
	u"Obj apparaît slt en mode |SF.",
};

STR16 pSetupGunGUIText[] =
{
	u"SILENCIEUX", //0
	u"LNTTESNIPER",
	u"LNTTELASER",
	u"BIPIED",
	u"BCCANARD",
	u"LANCE-G", //5
};

STR16 pSetupArmourGUIText[] =
{
	u"PLAQ CÉRAMIQUE", //0
};

STR16 pSetupExplosivesGUIText[] =
{
	u"DÉTONATEUR",
};

STR16 pSetupTriggersGUIText[] =
{
	u"Si le déclencheur de panique est une alarme,\nl'ennemi ne la sonnera pas\ns'il vous a déjà détecté.",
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
	u"CHARGER",
	u"SAUVER",
	u"MISE À JOUR",
};

STR16 pRenderSectorInformationText[] =
{
	u"Tileset :  %s", //0
	u"Info. version :  Résumé :  1.%02d,  Carte :  %1.2f/%02d",
	u"Nombre d'objets :  %d", 
	u"Nombre de lumières :  %d",
	u"Nombre de points d'entrée :  %d",
	
	u"N",
	u"E",
	u"S",
	u"O",
	u"C",
	u"I", //10
	
	u"Nombre de pièces :  %d",
	u"Population totale :  %d",
	u"Ennemis :  %d",
	u"Admins :  %d",
	
	u"(%d detaillé, %d profil -- %d existe en priorité)",
	u"Troupes :  %d",
	
	u"(%d detaillé, %d profil -- %d existe en priorité)",
	u"Élites :  %d",
	
	u"(%d detaillé, %d profil -- %d existe en priorité)",
	u"Civils :  %d",  //20
	
	u"(%d detaillé, %d profil -- %d existe en priorité)",
	
	u"Humains :  %d",
	u"Vaches :  %d",
	u"Cht sauvg :  %d",
	
	u"Créatures :  %d",
	
	u"Monstres :  %d",
	u"Cht sauvg :  %d",
	
	u"Nombre de portes verr. et/ou piègées :  %d",
	u"Ver. :  %d",
	u"Piègées :  %d", //30
	u"Ver. & piègées :  %d",
	
	u"Civils prgrammés :  %d",
	
	u"Trop de destinations vers grille de sortie (plus de 4)...",
	u"GrilleSortie :  %d (%d vers destination longue dist)",
	u"GrilleSortie :  aucune",
	u"GrilleSortie :  1 destination utilisant %d GrilleSortie",
	u"GrilleSortie :  2 -- 1) Qté : %d, 2) Qté : %d",
	u"GrilleSortie :  3 -- 1) Qté : %d, 2) Qté : %d, 3) Qté : %d",
	u"GrilleSortie :  3 -- 1) Qté : %d, 2) Qté : %d, 3) Qté : %d, 4) Qté : %d",
	u"Car. relative ennemi :  %d mauvais, %d faible, %d norm, %d bon, %d super (%+d en tout)", //40
	u"Équipement relatif ennemi :  %d mauvais, %d faible, %d norm, %d bon, %d super (%+d en tout)",
	u"%d placements ont des ordres de patrouille, sans aucun waypoint défini.",
	u"%d placements ont des waypoints, mais sans aucun ordres de patrouille.",
	u"%d Numéro de grille ont un numéro de pièce étrange. Validez svp.",
	
};

STR16 pRenderItemDetailsText[] =
{
	u"R",  //0
	u"S",
	u"Ennemi",
	
	u"TROP D'OBJETS À L'ÉCRAN!",
	
	u"Panique1",
	u"Panique2",
	u"Panique3",
	u"Normal1",
	u"Normal2",
	u"Normal3",
	u"Normal4", //10
	u"Actions appuyer",
	
	u"TROP D'OBJETS À L'ÉCRAN !",
	
	u"OBJ LÂCHÉ PR ENMI PRIOR",
	u"Rien",
	
	u"TROP D'OBJETS À L'ÉCRAN !",
	u"OBJ LÂCHÉ PR ENMI NORM",
	u"TROP D'OBJETS À L'ÉCRAN !",
	u"Rien",
	u"TROP D'OBJETS À L'ÉCRAN !",
	u"ERREUR :  Imposs charg obj sur carte. Raison inconn.", //20	
};

STR16 pRenderSummaryWindowText[] =
{
	u"ÉDITEUR CAMPAGNE -- %s Version 1.%02d", //0
	u"(AUC MAP CHRGÉE).",
	u" %d de vos cartes sont obsolètes.",
	u"Plus de cartes à MAJ = plus de temps. Ça prend ",
	u"à peu près 4 min sur un P200MMX pour analyser 100 cartes, donc",
	u"la durée peu varier selon votre pc.",
	u"Voulez-vous MAJ TOUTES ces cartes (y/n) ?",
	
	u"Aucun secteur sélectionné.",
	
	u"Nom de fichier temp en conflit avec le format de l'éditeur de campagne",
	
	u"Il faut charger ou bien créer une carte afin d'entrer dans l'éditeur",
	u",ou bien vous pouvez quitter (ESC ou Alt+x).", //10

	u", RDC",					
	u", Sous-sol -1",	
	u", Sous-sol -2",	
	u", Sous-sol -3",	
	u", RDC alternatif",					
	u", Niv B1 alternatif",	
	u", Niv B2 alternatif",	
	u", Niv B3 alternatif",
	
	u"DÉTAILS OBJETS -- secteur %s",
	u"Les informations sommaires pour le secteur %s :", //20
	
	u"Les informations sommaires pour le secteur %s",
	u"n'existent pas.",
	
	u"Les informations sommaires pour le secteur %s",
	u"n'existent pas.",
	
	u"Pas d'informations existantes pour le secteur %s.",
	
	u"Pas d'informations existantes pour le secteur %s.",
	
	u"FICHIER :  %s",
	
	u"FICHIER :  %s",
	
	u"Outrepasser LECTURESEULE",//!!! Length limitation ? -> should be OK
	u"Écraser Fichier", //30
	
	u"Vous n'avez actuellement aucune donnée sommaire. En en créant un, vous pourrez garder la trace",
	u"des informations se rapportant à tous les secteurs que vous éditez et sauvez. La progression de la création",
	u"va analyser toutes les cartes contenu dans votre dossier \\MAPS, et en générer un nouveau. Cela peut prendre",
	u"quelques minutes, tout dépend de combien de carte valide vous avez. Les cartes valides sont",
	u"les cartes qui suivent la convention de nommage : a1.dat - p16.dat.  Les cartes souterraines",
	u"sont identifiées en ajoutant _b1 à _b3 avant le .dat (ex :  a9_b1.dat). ",
	
	u"Voulez-vous faire cela maintenant ?(o/n)?",
	
	u"Aucun renseignement sommaire. Création refusée.",
	
	u"Grille",
	u"Progression", //40
	u"Utilisez une carte alternative",
	
	u"Résumé",
	u"Objets",
};

STR16 pUpdateSectorSummaryText[] =
{
	u"Analyse de la carte :  %s...",
};

STR16 pSummaryLoadMapCallbackText[] =
{
	u"Chargement de la carte :  %s",
};

STR16 pReportErrorText[] =
{
	u"Pas de MAJ pour %s. probablement dû à des conflits tilesets",
};

STR16 pRegenerateSummaryInfoForAllOutdatedMapsText[] =
{
	u"Production d'informations sur la carte",
};

STR16 pSummaryUpdateCallbackText[] =
{
	u"Production de résumé de la carte",
};

STR16 pApologizeOverrideAndForceUpdateEverythingText[] =
{
	u"MISE À JOUR VERSION MAJEURE",
	u"Il y a %d cartes qui requièrent une mise à jour majeure.",
	u"Mise à jour de toutes les cartes obsolètes",
};

//selectwin.cpp
STR16 pDisplaySelectionWindowGraphicalInformationText[] =
{
	u"%S[%d] appartient à tileset def %s (%d, %S)",
	u"Fichier :  %S, sousindex :  %d (%d, %S)",
	u"Tileset utilisé :  %s",
};

STR16 pDisplaySelectionWindowButtonText[] =
{
	u"Confirmer les choix (|E|N|T|R|É|E)",
	u"Annuler les choix (|E|S|C)\nEffacer les choix (|E|S|P|A|C|E)",
	u"Faire défiler la fenêtre vers le haut (|H|A|U|T)",
	u"Faire défiler la fenêtre vers le bas (|B|A|S)",
};

//Cursor Modes.cpp
STR16 wszSelType[6] = {
 u"Petit", 
 u"Moyen", 
 u"Large", 
 u"Très large", 
 u"Largeur : xx", 
 u"Secteur" 
 };

//---

CHAR16  gszAimPages[ 6 ][ 20 ] =
{
	u"Page 1/2", //0
	u"Page 2/2",
	
	u"Page 1/3",
	u"Page 2/3",
	u"Page 3/3",
	
	u"Page 1/1", //5
};

CHAR16 zGrod[][500] =
{
	u"Robot", //0    // Robot
};

STR16 pCreditsJA2113[] =
{
	u"@T,{;JA2 v1.13 Eq Développeurs",
	u"@T,C144,R134,{;Code",
	u"@T,C144,R134,{;Graphismes et Sons",
	u"@};(Autre mods!)",
	u"@T,C144,R134,{;Objets",
	u"@T,C144,R134,{;Autre contributeurs",
	u"@};(Tous les membres de la communauté qui ont contribué !)",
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
//	L"cal .38",
//	L"9mm",
//	L"cal .45",
//	L"cal .357",
//	L"cal 12",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm OTAN",
//	L"7.62mm PV",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monstre",
//	L"Roquette",
//	L"", // dart
//	L"", // flame
//	L".50 cal", // barrett
//	L"9mm Lrd", // Val silent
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
//	L"cal .38",
//	L"9mm",
//	L"cal .45",
//	L"cal .357",
//	L"cal 12",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm O.",
//	L"7.62mm PV",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monstre",
//	L"Roquette",
//	L"", // dart
//	L"", // Lance-Flammes
//	L".50 cal", // barrett
//	L"9mm Lrd", // Val silent
//};


CHAR16 WeaponType[][30] =
{
	u"Divers",
	u"Pistolet",
	u"Pistolet-Mitrailleur",
	u"Mitraillette",
	u"Fusil",
	u"Fusil de précision",
	u"Fusil d'assaut",
	u"Fusil-mitrailleur",
	u"Fusil à pompe",
};

CHAR16 TeamTurnString[][STRING_LENGTH] =
{
	u"Tour du joueur", // player's turn
	u"Tour de l'ennemi",
	u"Tour des créatures",
	u"Tour de la milice",
	u"Tour des civils",
	u"Plan_joueur",// planning turn
	u"Client #1",//hayden
	u"Client #2",//hayden
	u"Client #3",//hayden
	u"Client #4",//hayden

};

CHAR16 Message[][STRING_LENGTH] =
{
	u"",

	// In the following 8 strings, the %s is the merc's name, and the %d (if any) is a number.

	u"%s est touché(e) à la tête et perd un point de sagesse !",
	u"%s est touché(e) à l'épaule et perd un point de dextérité !",
	u"%s est touché(e) à la poitrine et perd un point de force !",
	u"%s est touché(e) à la jambe et perd un point d'agilité !",
	u"%s est touché(e) à la tête et perd %d points de sagesse !",
	u"%s est touché(e) à l'épaule et perd %d points de dextérité !",
	u"%s est touché(e) à la poitrine et perd %d points de force !",
	u"%s est touché(e) à la jambe et perd %d points d'agilité !",
	u"Interruption !",

	// The first %s is a merc's name, the second is a string from pNoiseVolStr,
	// the third is a string from pNoiseTypeStr, and the last is a string from pDirectionStr

	u"", //OBSOLETE
	u"Les renforts sont arrivés !",

	// In the following four lines, all %s's are merc names

	u"%s recharge.",
	u"%s n'a pas assez de points d'action !",
	u"%s applique les premiers soins (Appuyez sur une touche pour annuler).",
	u"%s et %s appliquent les premiers soins (Appuyez sur une touche pour annuler).",
	// the following 17 strings are used to create lists of gun advantages and disadvantages
	// (separated by commas)
	u"fiable",
	u"peu fiable",
	u"facile à entretenir",
	u"difficile à entretenir",
	u"puissant",
	u"peu puissant",
	u"cadence de tir élevée",
	u"faible cadence de tir",
	u"longue portée",
	u"courte portée",
	u"léger",
	u"lourd",
	u"petit",
	u"tir en rafale",
	u"pas de tir en rafale",
	u"grand chargeur",
	u"petit chargeur",

	// In the following two lines, all %s's are merc names

	u"Le camouflage de %s s'est effacé.",
	u"Le camouflage de %s est parti.",

	// The first %s is a merc name and the second %s is an item name

	u"La deuxième arme est vide !",
	u"%s a volé le/la %s.",

	// The %s is a merc name

	u"L'arme de %s ne peut pas tirer en rafale.",

	u"Vous avez déjà ajouté cet accessoire.",
	u"Combiner les objets ?",

	// Both %s's are item names

	u"Vous ne pouvez combiner un(e) %s avec un(e) %s.",

	u"Aucun",
	u"Retirer chargeur",
	u"Accessoire(s) ",
	
	//You cannot use "item(s)" and your "other item" at the same time.
	//Ex:  You cannot use sun goggles and your gas mask at the same time.
	u"Vous ne pouvez utiliser votre %s et votre %s simultanément.",

	u"Vous pouvez combiner cet accessoire avec certains objets en le mettant dans l'un des quatre emplacements disponibles.",
	u"Vous pouvez combiner cet accessoire avec certains objets en le mettant dans l'un des quatre emplacements disponibles (Ici, cet accessoire n'est pas compatible avec cet objet).",
	u"Ce secteur n'a pas été sécurisé !",
	u"Vous devez donner %s à %s",//inverted !! you still need to give the letter to X
	u"%s a été touché(e) à la tête !",
	u"Cesser le combat ?",
	u"Cet accessoire ne pourra plus être enlevé. Désirez-vous toujours le mettre ?",
	u"%s se sent beaucoup mieux !",
	u"%s a glissé sur des billes !",
	u"%s n'est pas parvenu(e) à ramasser le/la %s !",
	u"%s a réparé le/la %s",
	u"Interruption pour ",
	u"Voulez-vous vous rendre ?",
	u"Cette personne refuse votre aide.",
	u"JE NE CROIS PAS !",
	u"Pour utiliser l'hélicoptère de Skyrider, vous devez ASSIGNER vos mercenaires au VÉHICULE.",
	u"%s ne peut recharger qu'UNE arme",
	u"Tour des chats s.",
	u"automatique",
	u"Pas de tir auto",
	u"précis",
	u"peu précis",
	u"Pas de coup par coup",
	u"Plus rien à voler sur l'ennemi !",
	u"L'ennemi n'a rien dans les mains !",

	u"%s a perdu son camouflage désert.",
	u"%s a perdu son camouflage désert à cause de l'eau.",
	
	u"%s a perdu son camouflage forêt.",
	u"%s a perdu son camouflage forêt à cause de l'eau.",
	
	u"%s a perdu son camouflage urbain.",
	u"%s a perdu son camouflage urbain à cause de l'eau.",
	
	u"%s a perdu son camouflage neige.",
	u"%s a perdu son camouflage neige à cause de l'eau.",

	u"Vous ne pouvez pas attacher %s à cet emplacement.",
	u"%s n'ira dans aucun emplacement de libre.",
	u"Pas assez de place pour cette poche.",

	u"%s a réparé au mieux : %s.",
	u"%s a aidé %s pour réparer au mieux : %s.",
};

// the country and its noun in the game		// TODO.Translate
CHAR16 pCountryNames[][MAX_TOWN_NAME_LENGHT] =
{
#ifdef JA2UB
	u"Tracona",
	u"traconien(ne)",  // TODO.Translate //A voir fini (to see finished)
#else
	u"Arulco",
	u"arulcain(e)",  // TODO.Translate //A voir fini (to see finished)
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
	u"6 H", 
};


// Assignment Strings: what assignment does the merc  have right now? For example, are they on a squad, training, 
// administering medical aid (doctor) or training a town. All are abbreviated. 8 letters is the longest it can be.

STR16 pAssignmentStrings[] =
{
	u"Esc. 1",
	u"Esc. 2",
	u"Esc. 3",
	u"Esc. 4",
	u"Esc. 5",
	u"Esc. 6",
	u"Esc. 7",
	u"Esc. 8",
	u"Esc. 9",
	u"Esc. 10",
	u"Esc. 11",
	u"Esc. 12",
	u"Esc. 13",
	u"Esc. 14",
	u"Esc. 15",
	u"Esc. 16",
	u"Esc. 17",
	u"Esc. 18",
	u"Esc. 19",
	u"Esc. 20",
	u"Service", // on active duty
	u"Docteur", // administering medical aid
	u"Patient(e)", // getting medical aid
	u"Transport", // in a vehicle
	u"Transit", // in transit - abbreviated form
	u"Réparat.", // repairing
	u"Radio",	// scanning for nearby patrols
	u"Formation", // training themselves  
	u"Milice", // training a town to revolt
	u"Milice M.", //training moving militia units	
	u"Entraîneur", // training a teammate //!!! Too long ? (11 char) -> 11 chars is OK
	u"Élève", // being trained by someone else 
	u"Dépl obj.",	// move items
	u"Renseign.", // operating a strategic facility
	u"Mange",		// eating at a facility (cantina etc.)
	u"Repos", // Resting at a facility
	u"Prison",		// Flugente: interrogate prisoners
	u"Mort(e)", // dead
	u"Invalide", // abbreviation for incapacitated
	u"Capturé(e)", // Prisoner of war - captured
	u"Hôpital", // patient in a hospital 
	u"Vide",	// Vehicle is empty
	u"Infiltré",	// facility: undercover prisoner (snitch)
	u"Propag.",	// facility: spread propaganda
	u"Propag.",	// facility: spread propaganda (globally)
	u"Rumeur",	// facility: gather information
	u"Propag.",	// spread propaganda
	u"Rumeur",	// gather information
	u"Command.",	// militia movement orders
	u"Diagnose", // disease diagnosis	//TODO.Translate
	u"Treat D.", // treat disease among the population
};


STR16 pMilitiaString[] =
{
	u"Milice", // the title of the militia box
	u"Disponibles", //the number of unassigned militia troops
	u"Vous ne pouvez réorganiser la milice lors d'un combat !",
	u"Des milices ne sont pas assignées à un secteur. Voulez-vous les démobiliser ?",//!!! Too long ? (80 char) -> it is OK
};


STR16 pMilitiaButtonString[] =
{
	u"Auto", // auto place the militia troops for the player
	u"OK", // done placing militia troops
	u"Démobiliser", // HEADROCK HAM 3.6: Disband militia
	u"Tout ôter", // move all milita troops to unassigned pool
};

STR16 pConditionStrings[] = 
{
	u"Excellent", //the state of a soldier .. excellent health
	u"Bon", // good health
	u"En forme", // fair health
	u"Blessé(e)", // wounded health
	u"Fatigué(e)", // tired
	u"Épuisé(e)", // bleeding to death
	u"Inconscient(e)", // knocked out 
	u"Mourant(e)", // near death
	u"Mort(e)", // dead
};

STR16 pEpcMenuStrings[] =
{
	u"Service", // set merc on active duty
	u"Patient(e)", // set as a patient to receive medical aid
	u"Transport", // tell merc to enter vehicle
	u"Laisser", // let the escorted character go off on their own
	u"Annuler", // close this menu
};


// look at pAssignmentString above for comments

STR16 pPersonnelAssignmentStrings[] =
{
	u"Esc. 1",
	u"Esc. 2",
	u"Esc. 3",
	u"Esc. 4",
	u"Esc. 5",
	u"Esc. 6",
	u"Esc. 7",
	u"Esc. 8",
	u"Esc. 9",
	u"Esc. 10",
	u"Esc. 11",
	u"Esc. 12",
	u"Esc. 13",
	u"Esc. 14",
	u"Esc. 15",
	u"Esc. 16",
	u"Esc. 17",
	u"Esc. 18",
	u"Esc. 19",
	u"Esc. 20",
	u"Service",
	u"Docteur",
	u"Patient",
	u"Transport",
	u"Transit",
	u"Réparation",
	u"Radioécouteur",	// radio scan
	u"Formation", 
	u"Milice",
	u"Forme la milice mobile",//!!! Too long ? -> It is OK
	u"Entraîneur",
	u"Élève",
	u"Déplace les objets",	// move items
	u"Renseignement",	//!!! Idem ? -> The current translation is OK
	u"Mange",	 // eating at a facility (cantina etc.)
	u"Repos",
	u"Interroge prisonier(s)",	 // Flugente: interrogate prisoners
	u"Mort(e)",
	u"Invalide",
	u"Capturé(e)",
	u"Hôpital", 
	u"Vide",	// Vehicle is empty
	u"Infiltré",	// facility: undercover prisoner (snitch) // TODO.Translate //A voir fini (to see finished)
	u"Répand une propagande", // facility: spread propaganda // TODO.Translate //A voir fini (to see finished)
	u"Fait de la propagande", // facility: spread propaganda (globally) // TODO.Translate //A voir fini (to see finished)
	u"Collecte les rumeurs",	 // facility: gather rumours	 // TODO.Translate //A voir fini (to see finished)
	u"Propagande",	 // spread propaganda // TODO.Translate //A voir fini (to see finished)
	u"Rumeur",	 // gather information // TODO.Translate //A voir fini (to see finished) 
	u"Commande",	// militia movement orders
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// refer to above for comments

STR16 pLongAssignmentStrings[] =
{
	u"Esc. 1",
	u"Esc. 2",
	u"Esc. 3",
	u"Esc. 4",
	u"Esc. 5",
	u"Esc. 6",
	u"Esc. 7",
	u"Esc. 8",
	u"Esc. 9",
	u"Esc. 10",
	u"Esc. 11",
	u"Esc. 12",
	u"Esc. 13",
	u"Esc. 14",
	u"Esc. 15",
	u"Esc. 16",
	u"Esc. 17",
	u"Esc. 18",
	u"Esc. 19",
	u"Esc. 20",
	u"Service",
	u"Docteur",
	u"Patient",
	u"Transport",
	u"Transit",
	u"Réparation",
	u"Radioécouteur",	// radio scan
	u"Formation", 
	u"Milice",
	u"Milice mobile",
	u"Entraîneur",
	u"Elève",
	u"Déplacer les objets",	// move items
	u"Renseignement",	//!!! Idem ? -> Current translation is OK
	u"Repos",
	u"Interroger captif(s)",	 // Flugente: interrogate prisoners
	u"Mort(e)",
	u"Invalide",
	u"Capturé(e)",
	u"Hôpital", // patient in a hospital 
	u"Vide",	// Vehicle is empty
	u"Infiltré", // facility: undercover prisoner (snitch) // TODO.Translate //A voir fini (to see finished)
	u"Répandre une propagande", // facility: spread propaganda // TODO.Translate //A voir fini (to see finished)
	u"Faire de la propagande", // facility: spread propaganda (globally) // TODO.Translate //A voir fini (to see finished)
	u"Récolter les rumeurs",	 // facility: gather rumours // TODO.Translate //A voir fini (to see finished)
	u"Propagande", // spread propaganda
	u"Rumeurs", // gather information 
	u"Commander",	// militia movement orders
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// the contract options

STR16 pContractStrings[] =
{
	u"Options du contrat :", 
	u"", // a blank line, required
	u"Extension 1 jour", // offer merc a one day contract extension
	u"Extension 1 semaine", // 1 week
	u"Extension 2 semaines", // 2 week
	u"Renvoyer", // end merc's contract
	u"Annuler", // stop showing this menu
};

STR16 pPOWStrings[] =
{
	u"Capturé(e)",  //an acronym for Prisoner of War
	u"??",
};

STR16 pLongAttributeStrings[] =
{
	u"FORCE", 
	u"DEXTÉRITÉ",  
	u"AGILITÉ", 
	u"SAGESSE", 
	u"PRÉCISION",//!!! Accurate but not very good. Char limit ? -> 12 characters is the limit
	u"MÉDECINE",
	u"MÉCANIQUE",
	u"COMMANDEMENT",
	u"EXPLOSIFS",
	u"NIVEAU",
};

STR16 pInvPanelTitleStrings[] =
{
	u"Protec.", // the armor rating of the merc
	u"Poids", // the weight the merc is carrying
	u"Cam.", // the merc's camouflage rating
	u"Camouflage :",
	u"Protection :",
};

STR16 pShortAttributeStrings[] =
{
	u"Agi", // the abbreviated version of : agilité
	u"Dex", // dextérité
	u"For", // strength
	u"Com", // leadership
	u"Sag", // sagesse
	u"Niv", // experience level
	u"Tir", // marksmanship skill
	u"Méc", // mechanical skill
	u"Exp", // explosive skill
	u"Méd", // medical skill
};


STR16 pUpperLeftMapScreenStrings[] =
{
	u"Affectation", // the mercs current assignment 
	u"Contrat", // the contract info about the merc
	u"Santé", // the health level of the current merc
	u"Moral", // the morale of the current merc
	u"Cond.",	// the condition of the current vehicle
	u"Carb.",	// the fuel level of the current vehicle
};

STR16 pTrainingStrings[] =
{
	u"Formation", // tell merc to train self 
	u"Milice", // tell merc to train town 
	u"Entraîneur", // tell merc to act as trainer
	u"Élève", // tell merc to be train by other 
};

STR16 pGuardMenuStrings[] =
{
	u"Cadence de tir :", // the allowable rate of fire for a merc who is guarding
	u"Feu à volonté", // the merc can be aggressive in their choice of fire rates
	u"Économiser munitions", // conserve ammo 
	u"Tir restreint", // fire only when the merc needs to 
	u"Autres Options :", // other options available to merc
	u"Retraite", // merc can retreat
	u"Abri",  // merc is allowed to seek cover
	u"Assistance", // merc can assist teammates
	u"OK", // done with this menu
	u"Annuler", // cancel this menu
};

// This string has the same comments as above, however the * denotes the option has been selected by the player

STR16 pOtherGuardMenuStrings[] =
{
	u"Cadence de tir :",
	u"*Feu à volonté*",
	u"*Économiser munitions*",
	u"*Tir restreint*",
	u"Autres Options :",
	u"*Retraite*",
	u"*Abri*",
	u"*Assistance*",
	u"OK",
	u"Annuler",
};

STR16 pAssignMenuStrings[] =
{
	u"Service", // merc is on active duty
	u"Docteur", // the merc is acting as a doctor
	u"Disease", // merc is a doctor doing diagnosis TODO.Translate
	u"Patient(e)", // the merc is receiving medical attention
	u"Transport", // the merc is in a vehicle
	u"Réparat.", // the merc is repairing items 
	u"Radio", // Flugente: the merc is scanning for patrols in neighbouring sectors
	u"Infiltré",   // anv: snitch actions
	u"Formation", // the merc is training
	u"Dépl obj.",	// move items
	u"Affectat.", // the merc is using/staffing a facility
	u"Annuler", // cancel this menu
};

//lal
STR16 pMilitiaControlMenuStrings[] =
{
	u"Attaquez", // set militia to aggresive
	u"Tenez la position", // set militia to stationary
	u"Retraite", // retreat militia
	u"Rejoignez-moi", // retreat militia
	u"Couchez-vous", // retreat militia	
	u"Accroupi",
	u"À couvert !",
	u"Tous : Attaquez", 
	u"Tous : Tenez la position",
	u"Tous : Retraite",
	u"Tous : Rejoignez-moi",
	u"Tous : Dispersez-vous",
	u"Tous : Couchez-vous",
	u"Tous : Accroupi",
	u"Tous : À couvert!",
	//L"All: Trouver matériel",
	u"Annuler", // cancel this menu
};

//Flugente
STR16 pTraitSkillsMenuStrings[] =
{
	// radio operator
	u"Tir d'artillerie",
	u"Brouiller les communications",
	u"Balayer les fréquences",
	u"Écouter les alentours",
	u"Appeler des renforts",
	u"Éteindre la radio",

	// various
	u"Guetteur",
};

//Flugente: short description of the above skills for the skill selection menu
STR16 pTraitSkillsMenuDescStrings[] =
{
	// radio operator
	u"Ordonner un tir d'artillerie au secteur...",
	u"Brouiller toutes les fréquences radios pour rendre les communications impossibles.",
	u"Pour trouver une fréquence émettrice.",
	u"Utiliser votre radio pour connaître les mouvements de l'ennemi.",
	u"Appeler des renforts des secteurs voisins.",
	u"Éteindre la radio pour économiser la batterie.",

	// various
	u"Observer une zone avec un tireur d'élite donne un bonus de CDT sur tout ce que vous voyez.",
};

STR16 pTraitSkillsDenialStrings[] =
{
	u"Nécessite :\n",
	u" - %d PA\n",
	u" - %s\n",
	u" - %s ou plus\n",
	u" - %s ou plus ou",
	u" - %d minutes pour être prêt\n",
	u" - positions des mortiers dans les secteurs voisins\n",
	u" - %s |o|u %s |e|t %s ou %s ou plus\n"
	u" - possession par un démon",
};

STR16 pSkillMenuStrings[] =	// TODO.Translate
{
	u"Milice",
	u"Autre escouade",
	u"Annuler",
	u"%d miliciens",

	u"Tous",
};

STR16 pSnitchMenuStrings[] =
{
	// snitch
	u"Infiltrer l'équipe",
	u"Infiltrer la ville",	
	u"Annuler",
};

STR16 pSnitchMenuDescStrings[] =
{
	// snitch
	u"Discuter du comportement du mouchard vis-à-vis de ses coéquipiers.",
	u"Prendre une mission dans ce secteur.",
	u"Annuler",
};

STR16 pSnitchToggleMenuStrings[] =
{
	// toggle snitching
	u"Rapporter les plaintes",
	u"Ne pas rapporter",
	u"Prévenir les mauvaises conduites",
	u"Ignorer les mauvaises conduites",
	u"Annuler",
};

STR16 pSnitchToggleMenuDescStrings[] =
{
	u"Signaler toute plainte des autres mercenaires à votre commandant.",
	u"Ne rien signaler.",
	u"Essayer d'empêcher les chapardages et la prise de produits addictifs des autres mercenaires.",
	u"Ne pas se soucier de ce que font les autres mercenaires.",
	u"Annuler",
};

STR16 pSnitchSectorMenuStrings[] =
{
	// sector assignments
	u"Fait de la propagande",   // TODO.Translate //A voir fini (to see finished)
	u"Récolte les rumeurs",   // TODO.Translate //A voir fini (to see finished)
	u"Annuler",
};

STR16 pSnitchSectorMenuDescStrings[] =
{
	u"Glorifier les actions des mercenaires pour accroître la fidélité de la ville et étouffer toute mauvaises nouvelles.",
	u"Prêter une oreille attentive aux rumeurs sur l'activité des forces ennemies.",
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
	u"%s s'est exposé(e) comme mouchard, mais s'en est rendu compte et a pu s'en sortir vivant.",
	u"%s s'est exposé(e) comme mouchard, mais a réussi à désamorcer la situation et a pu s'en sortir vivant.",
	u"%s s'est exposé(e) comme mouchard, mais a réussi à éviter la tentative d'assassinat.",
	u"%s s'est exposé(e) comme mouchard, mais les gardes ont empêché tout débordement violent.",

	u"%s s'est exposé(e) comme mouchard et a failli être noyé par les autres détenus avant que les gardes ne le/la sauvent.",
	u"%s s'est exposé(e) comme mouchard et a failli se faire battre à mort avant que les gardes ne le/la sauvent.",
	u"%s s'est exposé(e) comme mouchard et a failli se faire poignarder avant que les gardes ne le/la sauvent.",
	u"%s s'est exposé(e) comme mouchard et a failli se faire étrangler avant que les gardes ne le/la sauvent.",

	u"%s s'est exposé(e) comme mouchard et a été noyé(e) dans les toilettes par les autres détenus.",
	u"%s s'est exposé(e) comme mouchard et a été battu(e) à mort par les autres détenus.",
	u"%s s'est exposé(e) comme mouchard et les autres détenus l'ont poignardé(e).",
	u"%s s'est exposé(e) comme mouchard et les autres détenus l'ont étranglé(e).",
};

STR16 pSnitchGatheringRumoursResultStrings[] =
{
	u"%s a entendu des rumeurs sur une activité ennemie dans le secteur %d.",

};

STR16 pRemoveMercStrings[] =
{
	u"Enlever Merc", // remove dead merc from current team
	u"Annuler",
};

STR16 pAttributeMenuStrings[] =
{
	u"Santé",
	u"Agilité",
	u"Dextérité",
	u"Force",
	u"Commandement",
	u"Tir",
	u"Mécanique",
	u"Explosifs",
	u"Médecine",
	u"Annuler",
};

STR16 pTrainingMenuStrings[] =
{
	u"Formation", // train yourself 
	u"Milice", // train the town 
	u"Milice mobile",
	u"Entraîneur", // train your teammates 
	u"Élève",  // be trained by an instructor 
	u"Annuler", // cancel this menu
};


STR16 pSquadMenuStrings[] =
{
	u"Esc. 1",
	u"Esc. 2",
	u"Esc. 3",
	u"Esc. 4",
	u"Esc. 5",
	u"Esc. 6",
	u"Esc. 7",
	u"Esc. 8",
	u"Esc. 9",
	u"Esc. 10",
	u"Esc. 11",
	u"Esc. 12",
	u"Esc. 13",
	u"Esc. 14",
	u"Esc. 15",
	u"Esc. 16",
	u"Esc. 17",
	u"Esc. 18",
	u"Esc. 19",
	u"Esc. 20",
	u"Annuler",
};

STR16 pPersonnelTitle[] =
{
	u"Personnel", // the title for the personnel screen/program application
};

STR16 pPersonnelScreenStrings[] =
{
	u"Santé : ", // health of merc
	u"Agilité : ", 
	u"Dextérité : ",
	u"Force : ",
	u"Commandement : ",
	u"Sagesse : ",
	u"Niv. Exp. : ", // experience level
	u"Tir : ", 
	u"Mécanique : ",
	u"Explosifs : ",
	u"Médecine : ",
	u"Acompte méd. : ", // amount of medical deposit put down on the merc
	u"Contrat : ", // cost of current contract
	u"Tué : ", // number of kills by merc
	u"Participation : ", // number of assists on kills by merc //!!!ugly. Char limit ? -> 17 chars
	u"Coût/jour :", // daily cost of merc
	u"Coût total :", // total cost of merc
	u"Contrat :", // cost of current contract
	u"Service fait :", // total service rendered by merc
	u"Salaire :", // amount left on MERC merc to be paid
	u"Tir réussi :", // percentage of shots that hit target
	u"Bataille :", // number of battles fought
	u"Blessure :", // number of times merc has been wounded
	u"Spécialité :",
	u"Aucune spécialité",
	u"Réalisation :", // added by SANDRO
};

// SANDRO - helptexts for merc records
STR16 pPersonnelRecordsHelpTexts[] =
{
	u"Soldat d'élite : %d\n",
	u"Soldat régulier : %d\n",
	u"Soldat d'administration : %d\n",
	u"Groupe hostile : %d\n",
	u"Créature : %d\n",
	u"Char : %d\n", 
	u"Autre : %d\n",

	u"Mercenaire : %d\n",
	u"Milice : %d\n",
	u"Autre : %d\n",

	u"Coup tiré : %d\n",
	u"Roquette tirée : %d\n",
	u"Grenade lancée : %d\n",
	u"Couteau lancé : %d\n",
	u"Attaque à l'arme blanche : %d\n",
	u"Attaque à mains nues : %d\n",
	u"Tir réussi : %d\n",

	u"Serrure crochetée : %d\n",
	u"Serrure fracturée : %d\n",
	u"Piège retiré : %d\n",
	u"Bombe explosée : %d\n",
	u"Objet réparé : %d\n",
	u"Objet combiné : %d\n",
	u"objet volé : %d\n",
	u"Milice entrainée : %d\n",
	u"Merc. soigné : %d\n",
	u"Chirurgie faite : %d\n",
	u"Personne rencontrée : %d\n",
	u"Secteur visité : %d\n",
	u"Embuscade empêchée : %d\n",
	u"Quête faite : %d\n",//!!!Ugly. Char limit ? -> Total: 28 chars

	u"Tactique de combat : %d\n",
	u"Combat auto-résolu : %d\n",
	u"Temps écoulé : %d\n",
	u"Embuscade expérimentée : %d\n",
	u"Meilleur combat : %d ennemis\n",//!!! Ennemies/Ennemis ? -> whatever you like

	u"Tir : %d\n",
	u"Arme blanche : %d\n",
	u"Bagarre : %d\n",
	u"Explosion : %d\n",
	u"Grave : %d\n",
	u"Chirurgie subie : %d\n",
	u"Accident : %d\n",

	u"Caractère :",
	u"Faiblesse :",

	u"Attitude :",	// WANNE: For old traits display instead of "Character:"!

	u"Zombi : %d\n",

	u"Passif :",
	u"Personnalité :",
};


//These string correspond to enums used in by the SkillTrait enums in SoldierProfileType.h
STR16 gzMercSkillText[] = 
{
	u"Aucune spécialité",
	u"Crochetage",
	u"Combat à mains nues",
	u"Électronique",
	u"Opérations de nuit",
	u"Le lancer",
	u"Instructeur",
	u"Arme lourde",
	u"Arme automatique",
	u"Discrétion",
	u"Ambidextre",
	u"Voleur",
	u"Arts martiaux",
	u"Arme blanche",
	u"Tireur d'élite",
	u"Camouflage",					
	u"(Expert)",
};

//////////////////////////////////////////////////////////
// SANDRO - added this
STR16 gzMercSkillTextNew[] = 
{
	// Major traits
	u"Aucune spécialité",
	u"Arme automatique",
	u"Arme lourde",
	u"Tireur d'élite",
	u"Reconnaissance",// Hunter
	u"Flingueur",
	u"Combat à mains nues",
	u"Meneur",
	u"Technicien",
	u"Médecin",
	// Minor traits
	u"Ambidextre",
	u"Mêlée",
	u"Le lancer",
	u"Opérations de nuit",
	u"Discrétion",
	u"Athlétique",
	u"Culturiste",
	u"Sabotage",
	u"Instructeur",
	u"Reconnaissance",
	// covert ops is a major trait that was added later
	u"Espionnage",		// 20

	// new minor traits
	u"Opérateur radio",	// 21
	u"Infiltré",	// 22

	// second names for major skills
	u"Mitrailleur",
	u"Bombardier",
	u"Sniper",
	u"Ranger",
	u"Combattant",
	u"Arts martiaux",
	u"Commandant",
	u"Ingénieur",
	u"Chirurgien",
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
	u"Espion",			// 42
	u"Placeholder",		// for radio operator (minor trait)
	u"Placeholder",		// for snitch (minor trait)
	u"Plus...",         // 45
	u"Divers",			// for VARIOUSSKILLS
};
//////////////////////////////////////////////////////////

// This is pop up help text for the options that are available to the merc

STR16 pTacticalPopupButtonStrings[] =
{
	u"Debout/Marcher (|S)",
	u"Accroupi/Avancer (|C)",
	u"Debout/Courir (|R)",
	u"À terre/Ramper (|P)",
	u"Regarder (|L)",
	u"Action",
	u"Parler",
	u"Examiner (|C|T|R|L)",

	// Pop up door menu
	u"Ouvrir à la main",
	u"Examen poussé",
	u"Crocheter",
	u"Enfoncer",
	u"Désamorcer",
	u"Verrouiller",
	u"Déverrouiller",
	u"Utiliser explosif",
	u"Utiliser pied de biche",
	u"Annuler (|E|C|H|A|P)",
	u"Fermer",
};

// Door Traps. When we examine a door, it could have a particular trap on it. These are the traps.

STR16 pDoorTrapStrings[] =
{
	u"aucun piège",
	u"un piège explosif",
	u"un piège électrique",
	u"une alarme sonore",
	u"une alarme silencieuse",
};

// Contract Extension. These are used for the contract extension with AIM mercenaries.

STR16 pContractExtendStrings[] =
{
	u"jour",
	u"semaine",
	u"2 semaines",
};

// On the map screen, there are four columns. This text is popup help text that identifies the individual columns.

STR16 pMapScreenMouseRegionHelpText[] =
{
	u"Choix du personnage",
	u"Affectation",
	u"Destination",
	u"|Contrat du mercenaire", //!!! Char typo before "Contrat" ?
	u"Retirer mercenaire",
	u"Repos", 
};

// volumes of noises 

STR16 pNoiseVolStr[] =
{
	u"FAIBLE",
	u"MOYEN",
	u"FORT",
	u"TRÈS FORT",
};

// types of noises 

STR16 pNoiseTypeStr[] = // OBSOLETE
{
	u"INCONNU",
	u"MOUVEMENT",
	u"GRINCEMENT",
	u"CLAPOTEMENT",
	u"IMPACT",
	u"COUP DE FEU",
	u"EXPLOSION",
	u"CRI",
	u"IMPACT",
	u"IMPACT",
	u"BRUIT",
	u"COLLISION",
};

// Directions that are used to report noises

STR16 pDirectionStr[] = 
{
	u"au NORD-EST",
	u"à l'EST",
	u"au SUD-EST",
	u"au SUD",
	u"au SUD-OUEST",
	u"à l'OUEST",
	u"au NORD-OUEST",
	u"au NORD",
};

// These are the different terrain types. 

STR16 pLandTypeStrings[] =
{
	u"Ville",
	u"Route",
	u"Plaine",
	u"Désert",
	u"Bois",
	u"Forêt",	 
	u"Marais",
	u"Eau",	
	u"Collines",
	u"Infranchissable",
	u"Rivière",	//river from north to south
	u"Rivière",	//river from east to west
	u"Pays étranger",
	//NONE of the following are used for directional travel, just for the sector description.
	u"Tropical",
	u"Cultures",
	u"Plaine, route",
	u"Bois, route",
	u"Ferme, route",
	u"Tropical, route",
	u"Forêt, route",
	u"Route côtière",
	u"Montagne, route",
	u"Côte, route",
	u"Désert, route",
	u"Marais, route",
	u"Bois, site SAM",
	u"Désert, site SAM",
	u"Tropical, site SAM",
	u"Meduna, site SAM",
	
	//These are descriptions for special sectors
	u"Hôpital Cambria",
	u"Aéroport Drassen",
	u"Aéroport Meduna",
	u"Site SAM",
	u"Dépôt",
	u"Base rebelle", //The rebel base underground in sector A10
	u"Prison Tixa",	//The basement of the Tixa Prison (J9)
	u"Repaire créatures",	//Any mine sector with creatures in it
	u"Sous-sol d'Orta",	//The basement of Orta (K4)
	u"Tunnel",				//The tunnel access from the maze garden in Meduna 
										//leading to the secret shelter underneath the palace
	u"Abri",				//The shelter underneath the queen's palace !!! "Bunker" is much better here. Char limit ?
	u"",							//Unused
};

STR16 gpStrategicString[] =
{
	u"",	//Unused
	u"%s détecté dans le secteur %c%d et une autre escouade est en route.",	//STR_DETECTED_SINGULAR
	u"%s détecté dans le secteur %c%d et d'autres escouades sont en route.",	//STR_DETECTED_PLURAL
	u"Voulez-vous coordonner une arrivée simultanée ?",													//STR_COORDINATE

	//Dialog strings for enemies.

	u"L'ennemi vous propose de vous rendre.",			//STR_ENEMY_SURRENDER_OFFER
	u"L'ennemi a capturé vos mercenaires inconscients.",	//STR_ENEMY_CAPTURED

	//The text that goes on the autoresolve buttons							

	u"Retraite", 		//The retreat button				//STR_AR_RETREAT_BUTTON
	u"OK",		//The done button				//STR_AR_DONE_BUTTON

	//The headers are for the autoresolve type (MUST BE UPPERCASE)

	u"DÉFENSEURS",								//STR_AR_DEFEND_HEADER
	u"ATTAQUANTS",								//STR_AR_ATTACK_HEADER
	u"RENCONTRE",								//STR_AR_ENCOUNTER_HEADER
	u"Secteur",		//The Sector A9 part of the header		//STR_AR_SECTOR_HEADER

	//The battle ending conditions						

	u"VICTOIRE !",								//STR_AR_OVER_VICTORY
	u"DÉFAITE !",								//STR_AR_OVER_DEFEAT
	u"RÉDDITION !",							//STR_AR_OVER_SURRENDERED
	u"CAPTURE !",								//STR_AR_OVER_CAPTURED
	u"RETRAITE !",								//STR_AR_OVER_RETREATED

	//These are the labels for the different types of enemies we fight in autoresolve.

	u"Milice",							//STR_AR_MILITIA_NAME,
	u"Élite",								//STR_AR_ELITE_NAME,
	u"Troupe",								//STR_AR_TROOP_NAME,
	u"Admin",								//STR_AR_ADMINISTRATOR_NAME,
	u"Créature",								//STR_AR_CREATURE_NAME,

	//Label for the length of time the battle took

	u"Temps écoulé",							//STR_AR_TIME_ELAPSED,

	//Labels for status of merc if retreating.  (UPPERCASE)			

	u"SE RETIRE",								//STR_AR_MERC_RETREATED,
	u"EN RETRAITE",								//STR_AR_MERC_RETREATING,
	u"RETRAITE",								//STR_AR_MERC_RETREAT,

	//PRE BATTLE INTERFACE STRINGS 
	//Goes on the three buttons in the prebattle interface.  The Auto resolve button represents
	//a system that automatically resolves the combat for the player without having to do anything.
	//These strings must be short (two lines -- 6-8 chars per line)

	u"Auto.",							//STR_PB_AUTORESOLVE_BTN,
	u"Combat",							//STR_PB_GOTOSECTOR_BTN,
	u"Retraite",							//STR_PB_RETREATMERCS_BTN,

	//The different headers(titles) for the prebattle interface.
	u"ENNEMIS REPÉRÉS",							//STR_PB_ENEMYENCOUNTER_HEADER,
	u"ATTAQUE ENNEMIE",							//STR_PB_ENEMYINVASION_HEADER, // 30
	u"EMBUSCADE !",								//STR_PB_ENEMYAMBUSH_HEADER
	u"VOUS PÉNÉTREZ EN SECTEUR ENNEMI",				//STR_PB_ENTERINGENEMYSECTOR_HEADER
	u"ATTAQUE DE CRÉATURES",							//STR_PB_CREATUREATTACK_HEADER
	u"AMBUSCADE DE CHATS SAUVAGES",							//STR_PB_BLOODCATAMBUSH_HEADER
	u"VOUS ENTREZ DANS LE REPAIRE DES CHATS SAUVAGES",			//STR_PB_ENTERINGBLOODCATLAIR_HEADER

	//Various single words for direct translation.  The Civilians represent the civilian
	//militia occupying the sector being attacked.  Limited to 9-10 chars

	u"Lieu",
	u"Ennemis",
	u"Mercs",
	u"Milice",
	u"Créatures",
	u"Chats",
	u"Secteur",
	u"Aucun",		//If there are non uninvolved mercs in this fight.
	u"N/A",			//Acronym of Not Applicable
	u"j",			//One letter abbreviation of day
	u"h",			//One letter abbreviation of hour

	//TACTICAL PLACEMENT USER INTERFACE STRINGS
	//The four buttons 

	u"Annuler",
	u"Dispersé",
	u"Groupé",
	u"OK",

	//The help text for the four buttons.  Use \n to denote new line (just like enter).

	u"Annule le déploiement des mercenaires \net vous permet de les déployer vous-même. (|C)", 
	u"Disperse aléatoirement vos mercenaires \nà chaque fois. (|S)",
	u"Vous permet de placer votre groupe de mercenaires. (|G)",
	u"Cliquez sur ce bouton lorsque vous avez déployé \nvos mercenaires. (|E|N|T|R|É|E)",
	u"Vous devez déployer vos mercenaires \navant d'engager le combat.",

	//Various strings (translate word for word)

	u"Secteur",
	u"Définissez les points d'entrée",

	//Strings used for various popup message boxes.  Can be as long as desired.

	u"Il semblerait que l'endroit soit inaccessible...",
	u"Déployez vos mercenaires dans la zone en surbrillance.",

	//This message is for mercs arriving in sectors.  Ex:  Red has arrived in sector A9.
	//Don't uppercase first character, or add spaces on either end.

	u"est arrivé(e) dans le secteur", 

	//These entries are for button popup help text for the prebattle interface.  All popup help
	//text supports the use of \n to denote new line.  Do not use spaces before or after the \n.
	u"Résolution automatique du combat\nsans charger la carte. (|A)",
	u"Résolution automatique impossible lorsque\nvous attaquez.",
	u"Pénétrez dans le secteur pour engager le combat. (|E)",
	u"Battre en retraite vers le secteur précédent. (|R)",				//singular version
	u"Battre en retraite vers les secteurs précédents. (|R)", //multiple groups with same previous sector !!! Changed "Faire" to "Battre en". Char limit ?

	//various popup messages for battle conditions.  

	//%c%d is the sector -- ex:  A9
	u"L'ennemi attaque votre milice dans le secteur %c%d.",
	//%c%d is the sector -- ex:  A9
	u"Les créatures attaquent votre milice dans le secteur %c%d.",
	//1st %d refers to the number of civilians eaten by monsters,  %c%d is the sector -- ex:  A9
	//Note:  the minimum number of civilians eaten will be two.
	u"Les créatures ont tué %d civils dans le secteur %s.",
	//%s is the sector location -- ex:  A9: Omerta
	u"L'ennemi attaque vos mercenaires dans le secteur %s. Aucun de vos hommes ne peut combattre !",
	//%s is the sector location -- ex:  A9: Omerta
	u"Les créatures attaquent vos mercenaires dans le secteur %s. Aucun de vos hommes ne peut combattre !",

	// Flugente: militia movement forbidden due to limited roaming
	u"La milice ne peut pas se déplacer (RESTRICT_ROAMING = TRUE).",
	u"La salle d'opérations n'est pas ouverte... Le mouvement de la milice a avorté !",
};

STR16 gpGameClockString[] = 
{
	//This is the day represented in the game clock.  Must be very short, 4 characters max.
	u"Jour",	
};

//When the merc finds a key, they can get a description of it which 
//tells them where and when they found it.
STR16 sKeyDescriptionStrings[2] =
{
	u"Secteur :",
	u"Jour :",
};

//The headers used to describe various weapon statistics.

CHAR16		gWeaponStatsDesc[][ 19 ] =
{
	// HEADROCK: Changed this for Extended Description project
	u"État :",
	u"Poids :", 
	u"P. d'action",	
	u"Por. :",		// Range
	u"Dég. :",		// Damage
	u"Munition :", 		// Number of bullets left in a magazine
	u"PA :",			// abbreviation for Action Points
	u"=",
	u"=",
						//Lal: additional strings for tooltips
	u"Précision :",	//9
	u"Portée :",		//10	
	u"Dégât :", 	//11
	u"Poids :",		//12
	u"Choc :",//13
	// HEADROCK: Added new strings for extended description ** REDUNDANT **
	u"Accessoire :",	//14
	u"AUTO/5 :",		//15
	u"Balle rest. :",		//16
	u"Par défaut :",	//17 //WarmSteel - So we can also display default attachments
	u"Encras. :",	// 18	//added by Flugente
	u"Place :", // 19 //space left on Molle items

};

// HEADROCK: Several arrays of tooltip text for new Extended Description Box
STR16		gzWeaponStatsFasthelpTactical[ 33 ] =
{
	u"|P|o|r|t|é|e\n \nC'est la portée de l'arme. Un tir, au-delà de\ncette valeur, donnera des pénalités.\n \nValeur élevée recommandée.",
	u"|D|é|g|â|t\n \nC'est la valeur des dégâts. L'arme infligera\ngénéralement cette valeur (ou presque)\nà toutes cibles non protégées.\n \nValeur élevée recommandée.",
	u"|P|r|é|c|i|s|i|o|n\n \nC'est la conception particulière de\nchaque arme qui donne ce bonus/pénalité\naux chances de toucher.\n \nValeur élevée recommandée.",
	u"|V|i|s|é|e\n \nC'est le nombre maximum de clics pour viser.\n \nChaque clic donnera un tir plus précis.\n \nValeur élevée recommandée.",
	u"|V|i|s|é|e |m|o|d|i|f|i|é|e\n \nLes lunettes de visée améliorent l'efficacité\nde l'arme à chaque clic.\n \nValeur élevée recommandée.",
	u"|P|o|r|t|é|e |m|i|n|i|m|u|m |d|u |v|i|s|e|u|r\n \nC'est la portée minimum pour tirer\navec un viseur ou +.\n \nSi la cible est plus près que ce nombre de cases,\nles clics pour viser resteront à leur efficacité\npar défaut.\n \nValeur faible recommandée.",
	u"|F|a|c|t|e|u|r |d|e |d|é|g|â|t|s\n \nLa valeur des chances de toucher une\ncible avec les accessoires de l'arme.\n \nValeur élevée recommandée.",
	u"|P|o|r|t|é|e |o|p|t|i|m|a|l|e |d|u |l|a|s|e|r\n \nC'est la portée (en cases) pour\nune pleine efficacité du laser.\n \nSi la cible est au-delà de ce nombre, le laser\nfournira un faible bonus ou pas du tout.\n \nValeur élevée recommandée.",
	u"|C|a|c|h|e|-|f|l|a|m|m|e\n \nQuand cette icône apparaît, ça signifie que\nl'arme ne fait pas d'éclair lors du tir.\nAinsi, le tireur sera moins repérable.",
	u"|S|o|n|o|r|i|t|é\n \nDistance (en cases) de l'intensité sonore\nque fait l'arme lors d'un tir.\n \nValeur faible recommandée.\n \n(Sauf pour attirer les ennemis délibérément...).",
	u"|F|i|a|b|i|l|i|t|é\n \nCette valeur indique (en général) la\nrapidité avec laquelle cette arme va\nse détériorer lors des combats.\n \nValeur élevée recommandée.",
	u"|R|é|p|a|r|a|t|i|o|n\n \nCette valeur indique la rapidité avec\nlaquelle l'arme sera réparée. (Par un\nmercenaire affecté à cette tâche).\n \nValeur élevée recommandée.",
	u"",	//12
	u"PA pour mettre en joue",
	u"PA par tir",
	u"PA par rafale",
	u"PA pour tir auto.",
	u"PA pour recharger",
	u"PA pour recharger manuellement",
	u"Pénalité rafale (Valeur faible recommandée)",	//19
	u"Facteur de bipied",
	u"Nombre de tirs pour 5 PA",
	u"Pénalité auto (Valeur faible recommandée)",
	u"Pénalité rafale/auto (Valeur faible recommandée)",	//23
	u"PA pour jeter",
	u"PA pour lancer",
	u"PA pour poignarder",
	u"Pas de tir simple !",
	u"Pas de tir en rafale !",
	u"Pas de tir auto !",
	u"PA pour frapper",
    u"",
	u"|F|a|c|i|l|i|t|é |d|e |r|é|p|a|r|a|t|i|o|n\n \nDétermine la difficulté à réparer une arme\net qui peut la réparer complètement.\n \nVert = N'importe qui peut la réparer.\n \nJaune = Seuls des PNJ spécialisés peuvent la\nréparer au-delà du seuil de réparation.\n \nRouge = L'arme ne peut pas être réparée.\n \nValeur élevée recommandée.",
};

STR16		gzMiscItemStatsFasthelp[ 35 ] =
{
	u"Facteur d'encombrement (Valeur faible recommandée)", // 0
	u"Facteur de fiabilité",
	u"Facteur d'intensité sonore (Valeur faible recommandée)",
	u"Cache-flamme",
	u"Facteur de bipied",
	u"Facteur de portée", // 5
	u"Facteur de toucher",
	u"Portée optimum du laser",
	u"Facteur de bonus de visée",
	u"Facteur de longueur de rafale",
	u"Facteur de pénalité de rafale (Valeur élevée recommandée)", // 10
	u"Facteur de pénalité tir auto. (Valeur élevée recommandée)",
	u"Facteur de PA",
	u"Facteur de PA rafale (Valeur faible recommandée)",
	u"Facteur de PA tir auto (Valeur faible recommandée)",
	u"Facteur de PA mise en joue (Valeur faible recommandée)", // 15
	u"Facteur de PA recharger (Valeur faible recommandée)",
	u"Facteur de capacité chargeur",
	u"Facteur de PA attaque (Valeur faible recommandée)",
	u"Facteur de dégâts",
	u"Facteur de dégâts mêlée", // 20
	u"Camouflage bois",
	u"Camouflage urbain",
	u"Camouflage désert",
	u"Camouflage neige",
	u"Facteur de discrétion", // 25
	u"Facteur de portée auditive",
	u"Facteur de portée visuelle",
	u"Facteur de portée visuelle jour",
	u"Facteur de portée visuelle nuit",
	u"Facteur de portée visuelle faible lumière", //30
	u"Facteur de portée visuelle cave",
	u"Pourcentage d'effet tunnel (Valeur faible recommandée)",
	u"Portée minimale pour bonus de visée",
	u"Maintenez |C|T|R|L pour comparer les objets", // item compare help text
};

// HEADROCK: End new tooltip text

// HEADROCK HAM 4: New condition-based text similar to JA1.
STR16 gConditionDesc[] =
{
	u"En ",
	u"PARFAITE",
	u"EXCELLENTE",
	u"BONNE",
	u"MOYENNE",
	u"FAIBLE",
	u"MAUVAISE",
	u"PITEUSE",
	u" condition."
};

//The headers used for the merc's money.

CHAR16 gMoneyStatsDesc[][ 14 ] =
{
	u"Montant ",
	u"restant :", //this is the overall balance
	u"Montant ",
	u"pris :", // the amount he wants to separate from the overall balance to get two piles of money

	u"Solde",
	u"actuel :",
	u"Montant",
	u" à retirer :",
};

//The health of various creatures, enemies, characters in the game. The numbers following each are for comment
//only, but represent the precentage of points remaining. 

CHAR16 zHealthStr[][13] =
{
	u"MOURANT",		//	>= 0
	u"CRITIQUE", 		//	>= 15
	u"FAIBLE",		//	>= 30
	u"BLESSÉ",    	//	>= 45
	u"EN FORME",    	//	>= 60
	u"BON",     	// 	>= 75
	u"EXCELLENT",		// 	>= 90
	u"EN PRISON",	// added by Flugente
};

STR16 gzHiddenHitCountStr[1] =
{
	u" ?",	
};

STR16	gzMoneyAmounts[6] = 
{ 
	u"1000",
	u"100",
	u"10",
	u"OK",
	u"Partager",
	u"Retirer",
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
	u"Pardon ?", 	//meaning "Repeat yourself" 
	u"Amical",		//approach in a friendly
	u"Direct",		//approach directly - let's get down to business
	u"Menaçant",		//approach threateningly - talk now, or I'll blow your face off
	u"Donner",		
	u"Recruter",
};

//Some NPCs buy, sell or repair items. These different options are available for those NPCs as well.
CHAR16 zDealerStrings[4][ SMALL_STRING_LENGTH ]=
{
	u"Acheter/Vendre",
	u"Acheter",
	u"Vendre",
	u"Réparer",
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
 u"Camion de glaces",
 u"Jeep",
 u"Char",
 u"Hélicoptère",
};

STR16 pShortVehicleStrings[] =
{
	u"Eldor.",
	u"Hummer",			// the HMVV
	u"Camion",
	u"Jeep",
	u"Char",
	u"Hélico", 				// the helicopter
};

STR16	zVehicleName[] =
{
	u"Eldorado",
	u"Hummer",		//a military jeep. This is a brand name.
	u"Camion",			// Ice cream truck
	u"Jeep",
	u"Char",
	u"Hélico", 		//an abbreviation for Helicopter
};

STR16 pVehicleSeatsStrings[] =
{
	 u"You cannot shoot from this seat.",	// TODO.Translate
	 u"You cannot swap those two seats in combat without exiting vehicle first.",	// TODO.Translate
};

//These are messages Used in the Tactical Screen

CHAR16 TacticalStr[][ MED_STRING_LENGTH ] =
{
	u"Raid aérien",
	u"Appliquer les premiers soins ?",
	
	// CAMFIELD NUKE THIS and add quote #66.
	
	u"%s a remarqué qu'il manque des objets dans cet envoi.",
	
	// The %s is a string from pDoorTrapStrings
	
	u"La serrure est piégée par %s.", 
	u"Pas de serrure.",
	u"Réussite !",
	u"Échec.",
	u"Réussite !",
	u"Échec.",
	u"La serrure n'est pas piégée.",
	u"Réussite !",
	// The %s is a merc name
	u"%s ne possède pas la bonne clé.",
	u"Le piège est désamorcé.",
	u"La serrure n'est pas piégée.",
	u"Verrouillée.",
	u"PORTE",
	u"PIÉGÉE",
	u"VERROUILLÉE",
	u"OUVERTE",
	u"ENFONCÉE",
	u"Un interrupteur. Voulez-vous l'actionner ?",
	u"Désamorcer le piège ?",
	u"Préc...",
	u"Suiv...",
	u"Plus...",

	// In the next 2 strings, %s is an item name

	u"%s posé(e) à terre.",
	u"%s donné(e) à %s.",

	// In the next 2 strings, %s is a name

	u"%s a été payé(e).",
	u"%s doit encore recevoir %d.",
	u"Choisir la fréquence :",  	//in this case, frequency refers to a radio signal
	u"Nombre de tours avant explosion :",	//how much time, in turns, until the bomb blows
	u"Régler la fréquence :", 	//in this case, frequency refers to a radio signal
	u"Désamorcer le piège ?",
	u"Enlever le drapeau bleu ?",
	u"Poser un drapeau bleu ?",
	u"Fin du tour",

	// In the next string, %s is a name. Stance refers to way they are standing.

	u"Voulez-vous vraiment attaquer %s ?",
	u"Les véhicules ne peuvent changer de position.",
	u"Le robot ne peut changer de position.",

	// In the next 3 strings, %s is a name

	u"%s ne peut adopter cette position ici.",
	u"%s ne peut recevoir de premiers soins ici.",	
	u"%s n'a pas besoin de premiers soins.",
	u"Impossible d'aller ici.",
	u"Votre escouade est au complet. Vous ne pouvez pas ajouter quelqu'un.",	//there's non room for a recruit on the player's team

	// In the next string, %s is a name

	u"%s a été recruté(e).",

	// Here %s is a name and %d is a number

	u"%s doit recevoir %d $.",

	// In the next string, %s is a name

	u"Escorter %s ?",

	// In the next string, the first %s is a name and the second %s is an amount of money (including $ sign)

	u"Engager %s à %s la journée ?",

	// This line is used repeatedly to ask player if they wish to participate in a boxing match. 

	u"Voulez-vous engager le combat ?",

	// In the next string, the first %s is an item name and the 
	// second %s is an amount of money (including $ sign)

	u"Acheter %s pour %s ?",

	// In the next string, %s is a name

	u"%s est escorté(e) par l'escouade %d.",

	// These messages are displayed during play to alert the player to a particular situation

	u"ENRAYÉ",					//weapon is jammed.
	u"Le robot a besoin de munitions calibre %s.",		//Robot is out of ammo
	u"Lancer ici ? Aucune chance.",		//Merc can't throw to the destination he selected

	// These are different buttons that the player can turn on and off.

	u"Discrétion (|Z)",
	u"Carte (|M)",
	u"Fin du tour (|D)",
	u"Parler à",
	u"Muet",
	u"Se relever (|P|g|U|p)",
	u"Niveau du curseur (|T|A|B)",
	u"Escalader/Sauter (|J)",
	u"Se coucher (|P|g|D|n)",
	u"Examiner (|C|T|R|L)",
	u"Mercenaire précédent",
	u"Mercenaire suivant (|E|S|P|A|C|E)",
	u"Options (|O)",
	u"Rafale (|B)",
	u"Regarder/Pivoter (|L)",
	u"Santé : %d/%d\nÉnergie : %d/%d\nMoral : %s",
	u"Pardon ?",					//this means "what?" 
	u"Suite",					//an abbrieviation for "Continued" 
	u"Sourdine désactivée pour %s.",
	u"Sourdine activée pour %s.",
	u"État : %d/%d\nCarburant : %d/%d",
	u"Sortir du véhicule" ,
	u"Changer d'escouade (|M|A|J| |E|S|P|A|C|E)",
	u"Conduire",
	u"N/A",						//this is an acronym for "Not Applicable." 
	u"Utiliser (À mains nues)",
	u"Utiliser (Arme à feu)",
	u"Utiliser (Arme blanche)",
	u"Utiliser (Explosifs)",
	u"Utiliser (Trousse de soins)",
	u"(Prendre)",
	u"(Recharger)",
	u"(Donner)",
	u"%s part.",
	u"%s arrive.",
	u"%s n'a plus de points d'action.",
	u"%s n'est pas disponible.",
	u"%s est couvert de bandages.",
	u"%s n'a plus de bandages.",
	u"Ennemis dans le secteur !",
	u"Pas d'ennemi en vue.",
	u"Pas assez de points d'action.",
	u"Personne n'utilise une télécommande.",
	u"La rafale a vidé le chargeur !",
	u"SOLDAT",
	u"CRÉPITUS",
	u"MILICE",
	u"CIVIL",
	u"ZOMBI",
	u"PRISONNIER",
	u"Quitter Secteur",
	u"OK",
	u"Annuler",
	u"Mercenaire",
	u"Tous",
	u"GO",
	u"Carte",
	u"Vous ne pouvez pas quitter ce secteur par ce côté.",
	u"Vous ne pouvez pas quitter le mode tour par tour.",
	u"%s est trop loin.",
	u"Enlever cime des arbres",
	u"Afficher cime des arbres",
	u"CORBEAU",				//Crow, as in the large black bird
	u"COU",
	u"TÊTE",
	u"TORSE",
	u"JAMBES",
	u"Donner informations à la Reine ?",
	u"Acquisition de l'ID digitale",
	u"ID digitale refusée. Arme désactivée.",
	u"Cible acquise",
	u"Chemin bloqué",
	u"Dépôt/Retrait",		//Help text over the $ button on the Single Merc Panel 
	u"Personne n'a besoin de premiers soins.",
	u"Enra.",											// Short form of JAMMED, for small inv slots
	u"Impossible d'aller ici.",					// used ( now ) for when we click on a cliff
	u"Chemin bloqué. Voulez-vous changer de place avec cette personne ?",
	u"La personne refuse de bouger.",
	// In the following message, '%s' would be replaced with a quantity of money (e.g. $200)
	u"Êtes-vous d'accord pour payer %s ?",
	u"Acceptez-vous le traitement médical gratuit ?",
	u"Voulez-vous épouser %s ?", //Daryl
	u"Trousseau de clés",
	u"Vous ne pouvez pas faire ça avec ce personnage.",
	u"Épargner %s ?", //Krott
	u"Hors de portée",
	u"Mineur",
	u"Un véhicule ne peut rouler qu'entre des secteurs",
	u"Impossible d'apposer des bandages maintenant",
	u"Chemin bloqué pour %s",
	u"Vos mercenaires capturés par l'armée de %s sont emprisonnés ici !", //Deidranna
	u"Verrou touché",
	u"Verrou détruit",
	u"Quelqu'un d'autre veut essayer sur cette porte.",
	u"État : %d/%d\nCarburant : %d/%d",
	u"%s ne peut pas voir %s.",  // Cannot see person trying to talk to
	u"Accessoire retiré",
	u"Ne peut pas gagner un autre véhicule car vous en avez déjà 2",

	// added by Flugente for defusing/setting up trap networks
	u"Choisir la fréquence de la bombe (1-4) ou désamorçage (A-D) :",
	u"Régler la fréquence de désamorçage :",
	u"Régler la fréquence de détonation (1-4) et désamorçage (A-D) :",
	u"Régler le nombre de tours avant l'explosion (1-4) et désamorçage (A-D) :",
	u"Régler l'ordre des fils (1-4) et du réseau (A-D) :",

	// added by Flugente to display health and poisoning
	u"Santé : %d/%d\nPoison : %d/%d\nÉnergie : %d/%d\nMoral : %s",

	// added by Flugente to display food status
	u"Santé : %d/%d\nÉnergie : %d/%d\nMoral : %s\nSoif : %d%s\nFaim : %d%s",
	u"Santé : %d/%d\nPoison : %d/%d\nÉnergie : %d/%d\nMoral : %s\nSoif : %d%s\nFaim : %d%s",

	// added by Flugente: selection of a function to call in tactical
	u"Que voulez-vous faire ?",
	u"Remplir les gourdes",
	u"Nettoyer votre arme",
	u"Nettoyer les armes",
	u"Retirer les habits",
	u"En faire sa tenue",
	u"Inspecter la milice",
	u"Rééquiper milice",
	u"Tester déguisement",
	u"Inutilisé",

	// added by Flugente: decide what to do with the corpses
	u"Que voulez-vous faire avec ce corps ?",
	u"Couper la tête",
	u"Dépecer",
	u"Voler les habits",
	u"Porter le corps",

	// Flugente: weapon cleaning
	u"%s a nettoyé %s",

	// added by Flugente: decide what to do with prisoners
	u"Vous n'avez pas de prison. Vous les laissez partir.",
	u"Où voulez-vous envoyer les prisonniers ?",
	u"Les relâcher",
	u"Voulez-vous proposer ?",
	u"Leur reddition",
	u"Votre reddition",
	u"Parler",

    // added by sevenfm: disarm messagebox options, messages when arming wrong bomb
    u"Désamorcer le piège",
    u"Vérifier le piège",
    u"Enlever le drapeau bleu",
    u"Faire exploser !",
    u"Activer fil piège",
    u"Désactiver fil piège",
    u"Montrer fil piège",
    u"Pas de détonateur ou détonateur à distance trouvé !",
    u"Cet explosif est déjà armé !",
    u"Sans danger",
    u"Quasiment sans danger",
    u"Risqué",
    u"Dangereux",
    u"Danger élevé !",

    u"Masque",
    u"LVN",
    u"Objet",       // TODO.Translate. A voir définition mot(to see finished, definition of word) 
        
    u"Cette option fonctionne uniquement avec nouveau le système d'inventaire",
    u"Aucun objet dans votre main principale",
    u"Nulle part où placer l'objet dans la main principale",
    u"Aucun objet défini pour cet emplacement",
    u"Aucune main libre pour un nouvel objet",
    u"Objet non trouvé",
    u"Vous ne pouvez pas prendre d'objet avec la main principale",
};

//Varying helptext explains (for the "Go to Sector/Map" checkbox) what will happen given different circumstances in the "exiting sector" interface.
STR16 pExitingSectorHelpText[] =
{
	//Helptext for the "Go to Sector" checkbox button, that explains what will happen when the box is checked.
	u"Si vous cochez ce bouton, le secteur adjacent sera immédiatement chargé.",
	u"Si vous cochez ce bouton, vous arriverez directement dans l'écran de carte\nle temps que vos mercenaires arrivent.",

	//If you attempt to leave a sector when you have multiple squads in a hostile sector.
	u"Vous ne pouvez laisser vos mercenaires ici.\nVous devez d'abord nettoyer ce secteur.",

	//Because you only have one squad in the sector, and the "move all" option is checked, the "go to sector" option is locked to on. 
	//The helptext explains why it is locked.
	u"Faites sortir vos derniers mercenaires du secteur\npour charger le secteur adjacent.",
	u"Faites sortir vos derniers mercenaires du secteur\npour aller dans l'écran de carte le temps que vos mercenaires fassent le voyage.",

	//If an EPC is the selected merc, it won't allow the merc to leave alone as the merc is being escorted.  The "single" button is disabled.
	u"%s doit être escorté(e) par vos mercenaires et ne peut quitter ce secteur tout(e) seul(e).",

	//If only one conscious merc is left and is selected, and there are EPCs in the squad, the merc will be prohibited from leaving alone.
	//There are several strings depending on the gender of the merc and how many EPCs are in the squad.
	//DO NOT USE THE NEWLINE HERE AS IT IS USED FOR BOTH HELPTEXT AND SCREEN MESSAGES!
	u"%s escorte %s, il ne peut quitter ce secteur seul.", //male singular
	u"%s escorte %s, elle ne peut quitter ce secteur seule.", //female singular
	u"%s escorte plusieurs personnages, il ne peut quitter ce secteur seul.", //male plural
	u"%s escorte plusieurs personnages, elle ne peut quitter ce secteur seule.", //female plural

	//If one or more of your mercs in the selected squad aren't in range of the traversal area, then the  "move all" option is disabled,
	//and this helptext explains why.
	u"Tous vos mercenaires doivent être dans les environs\npour que l'escouade avance.",

	u"", //UNUSED

	//Standard helptext for single movement.  Explains what will happen (splitting the squad)
	u"Si vous cochez ce bouton, %s voyagera seul et sera\nautomatiquement assigné à une nouvelle escouade.",

	//Standard helptext for all movement.  Explains what will happen (moving the squad)
	u"Si vous cochez ce bouton, votre escouade\nquittera le secteur.",

	//This strings is used BEFORE the "exiting sector" interface is created.  If you have an EPC selected and you attempt to tactically
	//traverse the EPC while the escorting mercs aren't near enough (or dead, dying, or unconscious), this message will appear and the
	//"exiting sector" interface will not appear.  This is just like the situation where
	//This string is special, as it is not used as helptext.  Do not use the special newline character (\n) for this string.
	u"%s est escorté par vos mercenaires et ne peut quitter ce secteur seul. Vos mercenaires doivent être à proximité.",
};



STR16 pRepairStrings[] = 
{
	u"Objets", 		// tell merc to repair items in inventory
	u"Site SAM", 		// tell merc to repair SAM site - SAM is an acronym for Surface to Air Missile
	u"Annuler", 		// cancel this menu
	u"Robot", 		// repair the robot
};


// NOTE: combine prestatbuildstring with statgain to get a line like the example below.
// "John has gained 3 points of marksmanship skill." 

STR16 sPreStatBuildString[] =
{
	u"perd", 			// the merc has lost a statistic
	u"gagne", 		// the merc has gained a statistic
	u"point en",	// singular
	u"points en",	// plural
	u"niveau d'",	// singular
	u"niveaux d'",	// plural
};

STR16 sStatGainStrings[] =
{
	u"santé.",
	u"agilité.",
	u"dextérité.",
	u"sagesse.",
	u"compétence médicale.",
	u"compétence en explosifs.",
	u"compétence mécanique.",
	u"tir",
	u"expérience.",
	u"force.",
	u"commandement.",
};


STR16 pHelicopterEtaStrings[] =
{
	u"Distance totale :  ", 			// total distance for helicopter to travel
	u" Aller :  ", 			// distance to travel to destination
	u" Retour : ", 			// distance to return from destination to airport
	u"Coût : ", 		// total cost of trip by helicopter
	u"HPA :  ", 			// ETA is an acronym for "estimated time of arrival" 
	u"L'hélicoptère n'a plus de carburant et doit se poser en terrain ennemi !",	// warning that the sector the helicopter is going to use for refueling is under enemy control -> 
	u"Passagers : ",
	u"Sélectionner Skyrider ou l'aire d'atterrissage ?",
	u"Skyrider",
	u"Arrivée",
	u"L'hélicoptère est trop endommagé et doit atterrir en territoire ennemi !",	// warning that the sector the helicopter is going to use for refueling is under enemy control ->
	u"L'hélicoptère va retourner directement à sa base, voulez-vous faire descendre les passagers ?",
	u"Carburant restant :",
	u"Ravitaillement :",
};

STR16 pHelicopterRepairRefuelStrings[]=
{
	// anv: Waldo The Mechanic - prompt and notifications
	u"Voulez-vous que %s commence les réparations ? Ça vous coûtera %d $ et l'hélicoptère ne sera pas disponible avant %d heure(s).",
	u"L'hélicoptère est actuellement démonté. Attendez jusqu'à ce que les réparations soient terminées.",
	u"Les réparations sont terminées. L'hélicoptère est à nouveau disponible.",
	u"L'hélicoptère est complètement ravitaillé.",
};

STR16 sMapLevelString[] =
{
	u"Niveau souterrain :", 			// what level below the ground is the player viewing in mapscreen
};

STR16 gsLoyalString[] =
{
	u"Loyauté", 			// the loyalty rating of a town ie : Loyal 53%
};


// error message for when player is trying to give a merc a travel order while he's underground.

STR16 gsUndergroundString[] =
{
	u"Impossible de donner des ordres.", 
};

STR16 gsTimeStrings[] =
{
	u"h",				// hours abbreviation
	u"m",				// minutes abbreviation
	u"s",				// seconds abbreviation
	u"j",				// days abbreviation
};

// text for the various facilities in the sector

STR16 sFacilitiesStrings[] =
{
	u"0",
	u"Hôpital",
	u"Usine",
	u"Prison",
	u"Militaire",
	u"Aéroport",
	u"Champ de tir",		// a field for soldiers to practise their shooting skills
};

// text for inventory pop up button

STR16 pMapPopUpInventoryText[] =
{
	u"Inventaire",
	u"Quitter",
};

// town strings

STR16 pwTownInfoStrings[] =
{
	u"Taille ",					// 0 // size of the town in sectors
	u"", 						// blank line, required
	u"Contrôle ", 					// how much of town is controlled
	u"Aucune", 					// none of this town
	u"Mine associée ", 				// mine associated with this town
	u"Loyauté ",					// 5 // the loyalty level of this town
	u"Forces entraînées ", 					// the forces in the town trained by the player
	u"",
	u"Principale installation ", 				// main facilities in this town
	u"Niveau ", 					// the training level of civilians in this town
	u"Formation ",				// 10 // state of civilian training in town
	u"Milice ", 					// the state of the trained civilians in the town
	u"Formation mobile ",			// HEADROCK HAM 3.6: The stat of Mobile militia training in town
	u"Prisonniers ",				// Flugente: display number of prisoners
};

// Mine strings

STR16 pwMineStrings[] =
{
	u"Mine",						// 0
	u"Argent",
	u"Or",
	u"Production quotidienne",
	u"Production estimée",
	u"Abandonnée",				// 5
	u"Fermée",
	u"Épuisée",
	u"Production",
	u"État",
	u"Productivité",
	u"Ressource",				// 10
	u"Contrôle de la ville",
	u"Loyauté de la ville",
};

// blank sector strings

STR16 pwMiscSectorStrings[] =
{
	u"Forces ennemies ",
	u"Secteur ",
	u"Nombre d'objets ",
	u"Inconnu",
	u"Contrôlé ",
	u"Oui",
	u"Non",
};

// error strings for inventory

STR16 pMapInventoryErrorString[] =
{
	u"%s n'est pas assez près.",	//Merc is in sector with item but not close enough
	u"Sélection impossible.",  //MARK CARTER
	u"%s n'est pas dans le bon secteur.",
	u"En combat, vous devez prendre les objets vous-même.",
	u"En combat, vous devez abandonner les objets vous-même.",
	u"%s n'est pas dans le bon secteur.",
	u"Pendant le combat, vous ne pouvez pas recharger avec une caisse de munitions.",
};

STR16 pMapInventoryStrings[] =
{
	u"Lieu", 			// sector these items are in
	u"Objets", 		// total number of items in sector
};


// help text for the user

STR16 pMapScreenFastHelpTextList[] =
{
	u"Cliquez sur la colonne assignation pour affecter un mercenaire à une nouvelle tâche",
	u"Cliquez sur la colonne destination pour ordonner à un mercenaire de se rendre dans un secteur",
	u"Utilisez la compression du temps pour que le voyage du mercenaire vous paraisse moins long.",
	u"Cliquez sur un secteur pour le sélectionner. Cliquez à nouveau pour donner un ordre de mouvement à un mercenaire ou effectuez un clic droit pour obtenir des informations sur le secteur.",
	u"Appuyez sur \"H\" pour afficher l'aide en ligne.",
	u"Test Texte",
	u"Test Texte",
	u"Test Texte",
	u"Test Texte",
	u"Cet écran ne vous est d'aucune utilité tant que vous n'êtes pas arrivé à Arulco. Une fois votre équipe constituée, cliquez sur le bouton de compression du temps en bas à droite. Le temps vous paraîtra moins long...",
};

// movement menu text

STR16 pMovementMenuStrings[] =
{
	u"Déplacement", 	// title for movement box 
	u"Route", 		// done with movement menu, start plotting movement
	u"Annuler", 		// cancel this menu
	u"Autre",		// title for group of mercs not on squads nor in vehicles
};


STR16 pUpdateMercStrings[] =
{
	u"Oups :", 			// an error has occured
	u"Expiration du contrat :", 	// this pop up came up due to a merc contract ending
	u"Tâches accomplies :", // this pop up....due to more than one merc finishing assignments
	u"Mercenaires disponibles :", // this pop up ....due to more than one merc waking up and returing to work
	u"Mercenaires au repos :", // this pop up ....due to more than one merc being tired and going to sleep
	u"Contrats arrivant à échéance :", 	// this pop up came up due to a merc contract ending
};

// map screen map border buttons help text

STR16 pMapScreenBorderButtonHelpText[] =
{
	u"Villes (|W)",
	u"Mines (|M)",
	u"Escouades & Ennemis (|T)",
	u"Espace aérien (|A)",
	u"Objets (|I)",
	u"Milice & Ennemis (|Z)",
	u"Montrer la milice mobile |Restrictions", // HEADROCK HAM 4: Mobile Restrictions Button
	u"Show Disease Data", // TODO.Translate
};

STR16 pMapScreenInvenButtonHelpText[] =
{
	u"Suivant (|.)",		// next page
	u"Précédent (|,)",		// previous page
	u"Quitter l'inventaire du secteur (|E|S|C)",	// exit sector inventory

	u"Zoom inventaire", // HEAROCK HAM 5: Inventory Zoom Button
	u"Empiler les mêmes objets", // HEADROCK HAM 5: Stack and Merge
	u"|C|l|i|c |G|. : Trier munitions par caisse\n|C|l|i|c |D|. : Trier munitions par boîte", // HEADROCK HAM 5: Sort ammo
	// 6 - 10
	u"Ôter tous les accessoires des objets", // HEADROCK HAM 5: Separate Attachments
	u"Décharger toutes les armes", //HEADROCK HAM 5: Eject Ammo
	u"|C|l|i|c |G|. : Voir tous les objets\n|C|l|i|c |D|. : Cacher tous les objets", // HEADROCK HAM 5: Filter Button
	u"|C|l|i|c |G|. : Avec/sans armes\n|C|l|i|c |D|. : Voir que les armes", // HEADROCK HAM 5: Filter Button
	u"|C|l|i|c |G|. : Avec/sans munitions\n|C|l|i|c |D|. : Voir que les munitions", // HEADROCK HAM 5: Filter Button
	// 11 - 15
	u"|C|l|i|c |G|. : Avec/sans explosifs\n|C|l|i|c |D|. : Voir que les explosifs", // HEADROCK HAM 5: Filter Button
	u"|C|l|i|c |G|. : Avec/sans armes blanches\n|C|l|i|c |D|. : Voir que les armes blanches", // HEADROCK HAM 5: Filter Button
	u"|C|l|i|c |G|. : Avec/sans protections\n|C|l|i|c |D|. : Voir que les protections", // HEADROCK HAM 5: Filter Button
	u"|C|l|i|c |G|. : Avec/sans LBE\n|C|l|i|c |D|. : Voir que les LBE", // HEADROCK HAM 5: Filter Button
	u"|C|l|i|c |G|. : Avec/sans kits\n|C|l|i|c |D|. : Voir que les kits", // HEADROCK HAM 5: Filter Button
	// 16 - 20
	u"|C|l|i|c |G|. : Avec/sans objets divers\n|C|l|i|c |D|. : Voir que les objets divers", // HEADROCK HAM 5: Filter Button
	u"Pour afficher ou non les objets déplacés.", // Flugente: move item display
};

STR16 pMapScreenBottomFastHelp[] =
{
	u"PC Portable (|L)",
	u"Tactique (|E|C|H|A|P)",
	u"Options (|O)",
	u"Compression du temps (|+)", 	// time compress more
	u"Compression du temps (|-)", 	// time compress less
	u"Message précédent (|H|A|U|T)\nPage précédente (|P|g|U|p)", 	// previous message in scrollable list
	u"Message suivant (|B|A|S)\nPage suivante (|P|g|D|n)", 	// next message in the scrollable list
	u"Arrêter/Reprendre (|E|S|P|A|C|E)",	// start/stop time compression
};

STR16 pMapScreenBottomText[] =
{
	u"Solde actuel", 	// current balance in player bank account
};

STR16 pMercDeadString[] =
{
	u"%s est mort(e).",
};


STR16 pDayStrings[] =
{
	u"Jour",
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
	L"M.I.S. Assurance",	
	L"Bobby Ray",
	L"Kingpin",
	L"John Kulba",
	L"A.I.M.",
};
*/

// next/prev strings

STR16 pTraverseStrings[] =
{
  u"Précédent",
  u"Suivant",
};

// new mail notify string 

STR16 pNewMailStrings[] =
{
 u"Nouveaux messages...",
};


// confirm player's intent to delete messages

STR16 pDeleteMailStrings[] =
{
 u"Effacer message ?",
 u"Effacer message NON CONSULTÉ ?",
};


// the sort header strings

STR16 pEmailHeaders[] =
{
	u"De :",
	u"Sujet :",
	u"Date :",
};

// email titlebar text

STR16 pEmailTitleText[] =
{
	u"Boîte mail",
};


// the financial screen strings
STR16 pFinanceTitle[] =
{
	u"Comptable Plus",		//the name we made up for the financial program in the game
};

STR16 pFinanceSummary[] =
{
	u"Crédit :", 				// credit (subtract from) to player's account
	u"Débit :", 				// debit (add to) to player's account
	u"Revenus (hier) :",
	u"Dépôts (hier) :",
	u"Dépenses (hier) :",
	u"Solde (fin de journée) :",
	u"Revenus (aujourd'hui) :",
	u"Dépôts (aujourd'hui) :",
	u"Dépenses (aujourd'hui) :",
	u"Solde actuel :",
	u"Revenus (prévision) :",
	u"Solde (prévision) :", 		// projected balance for player for tommorow
};


// headers to each list in financial screen

STR16 pFinanceHeaders[] =
{
	u"Jour", 				// the day column
	u"Crédit", 			// the credits column (to ADD money to your account)
	u"Débit",				// the debits column (to SUBTRACT money from your account)
	u"Transaction", // transaction type - see TransactionText below
	u"Solde", 		// balance at this point in time
	u"Page", 				// page number
	u"Jour(s)", 			// the day(s) of transactions this page displays 
};


STR16 pTransactionText[] =
{
	u"Intérêts cumulés",			// interest the player has accumulated so far
	u"Dépôt anonyme",
	u"Commission", 
	u"Engagé", 				// Merc was hired
	u"Achats Bobby Ray", 		// Bobby Ray is the name of an arms dealer
	u"Règlement MERC",
	u"Acompte médical pour %s", 		// medical deposit for merc
	u"Analyse IMP", 		// IMP is the acronym for International Mercenary Profiling
	u"Assurance pour %s", 
	u"Réduction d'assurance pour %s",
	u"Extension d'assurance pour %s", 				// johnny contract extended
	u"Annulation d'assurance pour %s", 
	u"Indemnisation pour %s", 		// insurance claim for merc
	u"1 jour", 				// merc's contract extended for a day
	u"1 semaine", 				// merc's contract extended for a week
	u"2 semaines", 				// ... for 2 weeks
	u"Revenus des mines", 
	u"", //String nuked
	u"Achat de fleurs",
	u"Remboursement médical pour %s",
	u"Remb. médical partiel pour %s",
	u"Pas de remb. médical pour %s",
	u"Paiement à %s",		// %s is the name of the npc being paid
	u"Transfert de fonds pour %s", 			// transfer funds to a merc
	u"Transfert de fonds de %s", 		// transfer funds from a merc
	u"Coût milice de %s", // initial cost to equip a town's militia
	u"Achats à %s.",	//is used for the Shop keeper interface.  The dealers name will be appended to the en d of the string.
	u"Montant déposé par %s.",
	u"Matériel vendu à la population",
	u"Infrastucture utilisée", // HEADROCK HAM 3.6
	u"Entretien de la milice", // HEADROCK HAM 3.6
	u"Argent des prisonniers libérés",	// Flugente: prisoner system
	u"WHO data subscription",	// Flugente: disease TODO.Translate
	u"Payment to Kerberus",	// Flugente: PMC
};

STR16 pTransactionAlternateText[] =
{
	u"Assurance pour", 				// insurance for a merc
	u"Ext. contrat de %s (1 jour).", 				// entend mercs contract by a day
	u"Ext. contrat de %s (1 semaine).",
	u"Ext. contrat de %s (2 semaines).",
};

// helicopter pilot payment 

STR16 pSkyriderText[] =
{
	u"Skyrider a reçu %d $", 			// skyrider was paid an amount of money
	u"Skyrider attend toujours ses %d $", 		// skyrider is still owed an amount of money
	u"Skyrider a fait le plein",	// skyrider has finished refueling
	u"",//unused
	u"",//unused
	u"Skyrider est prêt à redécoller.", // Skyrider was grounded but has been freed
	u"Skyrider n'a pas de passager. Si vous voulez envoyer des mercenaires dans un autre secteur, n'oubliez pas de les assigner à l'hélicoptère.",
};


// strings for different levels of merc morale

STR16 pMoralStrings[] =
{
	u"Superbe", 
	u"Bon",
	u"Stable",
	u"Bas",
	u"Paniqué",
	u"Mauvais",
};

// Mercs equipment has now arrived and is now available in Omerta or Drassen.

STR16 pLeftEquipmentString[] =
{ 
	u"L'équipement de %s est maintenant disponible à Omerta (A9).", 
	u"L'équipement de %s est maintenant disponible à Drassen (B13).",
};

// Status that appears on the Map Screen

STR16 pMapScreenStatusStrings[] =
{
	u"Santé",
	u"Énergie",
	u"Moral",
	u"État",	// the condition of the current vehicle (its "Santé")
	u"Carburant",	// the fuel level of the current vehicle (its "energy")
	u"Poison",
	u"Soif",		// drink level
	u"Faim",		// food level
};


STR16 pMapScreenPrevNextCharButtonHelpText[] =
{
	u"Mercenaire précédent (|G|a|u|c|h|e)", 			// previous merc in the list
	u"Mercenaire suivant (|D|r|o|i|t|e)", 				// next merc in the list
};


STR16 pEtaString[] =
{
	u"HPA :", 				// eta is an acronym for Estimated Time of Arrival
};

STR16 pTrashItemText[] =
{
	u"Vous ne le reverrez jamais. Vous êtes sûr de vous ?", 	// do you want to continue and lose the item forever
	u"Cet objet a l'air VRAIMENT important. Vous êtes bien sûr (mais alors BIEN SÛR) de vouloir l'abandonner ?", // does the user REALLY want to trash this item
};


STR16 pMapErrorString[] = 
{
	u"L'escouade ne peut se déplacer, si l'un de ses membres se repose.",

//1-5
	u"Déplacez d'abord votre escouade.",
	u"Des ordres de mouvement ? C'est un secteur hostile !",
	u"Les mercenaires doivent d'abord être assignés à une escouade ou un véhicule.",
	u"Vous n'avez plus aucun membre dans votre escouade.", 		// you have non members, can't do anything 
	u"Le mercenaire ne peut obéir.",			 		// merc can't comply with your order
//6-10
	u"doit être escorté. Mettez-le dans une escouade.", // merc can't move unescorted .. for a male
	u"doit être escortée. Mettez-la dans une escouade.", // for a female
	u"Ce mercenaire n'est pas encore arrivé à %s !",
	u"Il faudrait d'abord revoir les termes du contrat...",
	u"",
//11-15
	u"Des ordres de mouvement ? Vous êtes en plein combat !",
	u"Vous êtes tombé dans une embuscade de chats sauvages dans le secteur %s !",
	u"Vous venez d'entrer dans le repaire des chats sauvages (secteur %s) !", 
	u"", 
	u"Le site SAM en %s est sous contrôle ennemi.",
//16-20
	u"La mine en %s est sous contrôle ennemi. Votre revenu journalier est réduit à %s.",
	u"L'ennemi vient de prendre le contrôle du secteur %s.",
	u"L'un au moins de vos mercenaires ne peut effectuer cette tâche.",
	u"%s ne peut rejoindre %s (plein).",
	u"%s ne peut rejoindre %s (éloignement).",
//21-25
	u"La mine en %s a été reprise par les forces de Deidranna !",
	u"Les forces de Deidranna viennent d'envahir le site SAM en %s",
	u"Les forces de Deidranna viennent d'envahir %s",
	u"Les forces de Deidranna ont été repérées en %s.",
	u"Les forces de Deidranna viennent de prendre %s.",
//26-30
	u"L'un au moins de vos mercenaires n'est pas fatigué.",
	u"L'un au moins de vos mercenaires ne peut être réveillé.",
	u"La milice n'apparaît sur l'écran qu'une fois son entraînement achevé.",
	u"%s ne peut recevoir d'ordre de mouvement pour le moment.",
	u"Les miliciens qui ne se trouvent pas dans les limites d'une ville ne peuvent être déplacés.",
//31-35
	u"Vous ne pouvez pas entraîner de milice en %s.",
	u"Un véhicule ne peut se déplacer, s'il est vide !",
	u"L'état de santé de %s ne lui permet pas de voyager !",
	u"Vous devez d'abord quitter le musée !",
	u"%s est mort(e) !",
//36-40
	u"%s ne peut passer à %s (en mouvement)",
	u"%s ne peut pas pénétrer dans le véhicule de cette façon",
	u"%s ne peut rejoindre %s",
	u"Vous devez d'abord engager des mercenaires !",
	u"Ce véhicule ne peut circuler que sur les routes !",
//41-45
	u"Vous ne pouvez réaffecter des mercenaires qui sont en déplacement",
	u"Plus d'essence !",
	u"%s est trop fatigué(e) pour entreprendre ce voyage.",
	u"Personne n'est capable de conduire ce véhicule.",
	u"L'un au moins des membres de cette escouade ne peut se déplacer.",
//46-50
	u"L'un au moins des AUTRES mercenaires ne peut se déplacer.",
	u"Le véhicule est trop endommagé !",
	u"Deux mercenaires au plus peuvent être assignés à l'entraînement de la milice dans chaque secteur.",
	u"Le robot ne peut se déplacer sans son contrôleur. Mettez-les ensemble dans la même escouade.",
};


// help text used during strategic route plotting
STR16 pMapPlotStrings[] =
{
	u"Cliquez à nouveau sur votre destination pour la confirmer ou cliquez sur d'autres secteurs pour définir de nouvelles étapes.",
	u"Route confirmée.",
	u"Destination inchangée.",
	u"Route annulée.",
	u"Route raccourcie.",
};


// help text used when moving the merc arrival sector
STR16 pBullseyeStrings[] =
{
	u"Cliquez sur la nouvelle destination de vos mercenaires.",
	u"OK. Les mercenaires arriveront en %s",
	u"Les mercenaires ne peuvent être déployés ici, l'espace aérien n'est pas sécurisé !",
	u"Annulé. Secteur d'arrivée inchangé.",
	u"L'espace aérien en %s n'est plus sûr ! Le secteur d'arrivée est maintenant %s.",
};


// help text for mouse regions

STR16 pMiscMapScreenMouseRegionHelpText[] =
{
	u"Inventaire (|E|N|T|R|É|E)",
	u"Jeter objet",
	u"Quitter Inventaire (|E|N|T|R|É|E)",
};



// male version of where equipment is left
STR16 pMercHeLeaveString[] =
{
	u"%s doit-il abandonner son paquetage sur place (%s) ou à (%s) avant de quitter ?",
	u"%s est sur le point de partir et laissera son paquetage en %s.",
};


// female version
STR16 pMercSheLeaveString[] =
{
	u"%s doit-elle abandonner son paquetage sur place (%s) ou à (%s) avant de quitter ?",
	u"%s est sur le point de partir et laissera son paquetage en %s.",
};


STR16 pMercContractOverStrings[] =
{
	u"a rempli son contrat, il est rentré chez lui.", 		// merc's contract is over and has departed
	u"a rempli son contrat, elle est rentrée chez elle.", 		// merc's contract is over and has departed
	u"est parti, son contrat ayant été annulé.", 		// merc's contract has been terminated
	u"est partie, son contrat ayant été annulé.",		// merc's contract has been terminated
	u"Vous devez trop d'argent à la MERC, %s quitte Arulco.", // Your M.E.R.C. account is invalid so merc left
};

// Text used on IMP Web Pages

// WDS: Allow flexible numbers of IMPs of each sex
//    note: I only updated the English text to remove "three" below
STR16 pImpPopUpStrings[] =
{
	u"Code incorrect",
	u"Vous allez établir un nouveau profil. Êtes-vous sûr de vouloir recommencer ?",
	u"Veuillez entrer votre nom et votre sexe.",
	u"Vous n'avez pas les moyens de vous offrir une analyse de profil.",
	u"Option inaccessible pour le moment.",
	u"Pour que cette analyse soit efficace, il doit vous rester au moins une place dans votre escouade.",
	u"Profil déjà établi.",
	u"Impossible de charger le profil.",
	u"Vous avez déjà atteint le nombre maximum d'IMP.",
	u"Vous avez déjà trois IMP du même sexe dans l'escouade.",
	u"Vous n'avez pas les moyens.",	// 10
	u"Le nouvel IMP a rejoint votre escouade.",
	u"Vous avez déjà sélectionné le maximal de traits de caractères.",
};


// button labels used on the IMP site

STR16 pImpButtonText[] =
{
	u"Nous", 			// about the IMP site
	u"COMMENCER", 			// begin profiling
	u"Personnalité", 		// personality section
	u"Caractéristiques", 		// personal stats/attributes section
	u"Apparence", 			// changed from portrait
	u"Voix %d", 			// the voice selection
	u"OK", 			// done profiling
	u"Recommencer", 		// start over profiling
	u"Oui, la réponse en surbrillance me convient.", 
	u"Oui", 
	u"Non",
	u"Terminé", 			// finished answering questions
	u"Préc.", 			// previous question..abbreviated form
	u"Suiv.", 			// next question
	u"OUI, JE SUIS SÛR.", 		// oui, I am certain 
	u"NON, JE VEUX RECOMMENCER.", // non, I want to start over the profiling process
	u"OUI",
	u"NON",
	u"Retour", 			// back one page
	u"Annuler", 			// cancel selection
	u"Oui, je suis sûr.",
	u"Non, je ne suis pas sûr.",
	u"Registre", 			// the IMP site registry..when name and gender is selected
	u"Analyse", 			// analyzing your profile results
	u"OK",
	u"Caractère", // Change from "Voice"
	u"Aucune",
};

STR16 pExtraIMPStrings[] =
{
	// These texts have been also slightly changed
	u"Vos traits de caractères étant choisis, il est temps de choisir vos compétences.",
	u"Pour compléter le processus, choisissez vos attributs.",
	u"Pour commencer votre profil réel, choisissez un portrait, une voix et vos couleurs",
	u"Maintenant que vous avez complété votre apparence, proccédons à l'analyse de votre personnage.",
};

STR16 pFilesTitle[] =
{
  u"Fichiers",
};

STR16 pFilesSenderList[] =
{
#ifdef JA2UB
u"Rapport Tracona", 		// the recon report sent to the player. Recon is an abbreviation for reconissance
#else
u"Rapport Arulco", 		// the recon report sent to the player. Recon is an abbreviation for reconissance
#endif
	u"Interception #1", 		// first intercept file .. Intercept is the title of the organization sending the file...similar in function to INTERPOL/CIA/KGB..refer to fist record in files.txt for the translated title
	u"Interception #2",	   // second intercept file
	u"Interception #3",			 // third intercept file
	u"Interception #4", // fourth intercept file
	u"Interception #5", // fifth intercept file
	u"Interception #6", // sixth intercept file
};

// Text having to do with the History Log

STR16 pHistoryTitle[] =
{
	u"Historique",
};

STR16 pHistoryHeaders[] =
{
	u"Jour", 			// the day the history event occurred
	u"Page", 			// the current page in the history report we are in
	u"Jour", 			// the days the history report occurs over
	u"Lieu", 			// location (in sector) the event occurred
	u"Événement", 			// the event label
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
	L"",																						// leave this line blank
	//1-5
	L"%s engagé(e) sur le site AIM.", 										// merc was hired from the aim site
	L"%s engagé(e) sur le site MERC.", 									// merc was hired from the aim site
	L"%s est mort(e).", 															// merc was killed
	L"Versements MERC.",								// paid outstanding bills at MERC
	L"Ordre de mission de Chivaldori Enrico accepté",	
	//6-10
	L"IMP : Profil fait",
	L"Souscription d'un contrat d'assurance pour %s.", 				// insurance contract purchased
	L"Annulation du contrat d'assurance de %s.", 				// insurance contract canceled
	L"Indemnité pour %s.", 							// insurance claim payout for merc
	L"Extension du contrat de %s (1 jour).", 						// Extented "mercs name"'s for a day
	//11-15
	L"Extension du contrat de %s (1 semaine).", 					// Extented "mercs name"'s for a week
	L"Extension du contrat de %s (2 semaines).", 					// Extented "mercs name"'s 2 weeks
	L"%s a été renvoyé(e).", 													// "merc's name" was dismissed.
	L"%s a démissionné(e).", 																		// "merc's name" quit.
	L"quête commencée.", 															// a particular quest started
	//16-20
	L"quête achevée.",
	L"Entretien avec le chef des mineurs de %s",									// talked to head miner of town
	L"Libération de %s",
	L"Activation du mode triche",
	L"Le ravitaillement devrait arriver demain à Omerta",
	//21-25
	L"%s a quitté l'escouade pour épouser Hick Daryl",
	L"Expiration du contrat de %s.",
	L"Recrutement de %s.",
	L"Plainte d'Enrico pour manque de résultats",
	L"Victoire",
	//26-30
	L"La mine de %s commence à s'épuiser",
	L"La mine de %s est épuisée",
	L"La mine de %s a été fermée",
	L"La mine de %s a été réouverte",
	L"Une prison du nom de Tixa a été découverte.",
	//31-35
	L"Rumeurs sur une usine d'armes secrètes : Orta.",
	L"Les chercheurs d'Orta vous donnent des fusils à roquettes.",
	L"Deidranna fait des expériences sur les cadavres.",
	L"Frank parle de combats organisés à San Mona.",
	L"Un témoin a aperçu quelque chose dans les mines.",
	//36-40
	L"Rencontre avec Devin (vendeur d'explosifs).",
	L"Rencontre avec Mike, le fameux ex-mercenaire de l'AIM !",
	L"Rencontre avec Tony (vendeur d'armes).",
	L"Fusil à roquettes récupéré auprès du sergent Krott.",
	L"Acte de propriété du magasin d'Angel donné à Kyle.",
	//41-45
	L"Foulab propose de construire un robot.",
	L"Gabby fait des décoctions rendant invisible aux créatures.",
	L"Keith est hors-jeu.",
	L"Howard fournit du cyanure à la Reine Deidranna.",
	L"Rencontre avec Keith (vendeur à Cambria).",
	//46-50
	L"Rencontre avec Howard (pharmacien à Balime).",
	L"Rencontre avec Perko (réparateur en tous genres).",
	L"Rencontre avec Sam de Balime (vendeur de matériel).",
	L"Franz vend du matériel électronique.",
	L"Arnold tient un magasin de réparations à Grumm.",
	//51-55
	L"Fredo répare le matériel électronique à Grumm.",
	L"Don provenant d'un homme influent de Balime.",
	L"Rencontre avec Jake, vendeur de pièces détachées.",
	L"Clé électronique reçue.",
	L"Corruption de Walter pour ouvrir l'accès aux sous-sols.",
	//56-60
	L"Dave refait gratuitement le plein, s'il a du carburant.",
	L"Pot-de-vin donné à Pablo.",
	L"Caïd cache un trésor dans la mine de San Mona.",
	L"Victoire de %s dans le combat extrème",
	L"Défaite de %s dans le combat extrème",
	//61-65
	L"Disqualification de %s dans le combat extrème",
	L"Importante somme découverte dans la mine abandonnée.",
	L"Rencontre avec un tueur engagé par Caïd.",
	L"Perte du secteur",				//ENEMY_INVASION_CODE
	L"Secteur défendu",
	//66-70
	L"Défaite",							//ENEMY_ENCOUNTER_CODE
	L"Embuscade",						//ENEMY_AMBUSH_CODE
	L"Embuscade ennemie déjouée",
	L"Échec de l'attaque",			//ENTERING_ENEMY_SECTOR_CODE
	L"Réussite de l'attaque !",
	//71-75
	L"Attaque de créatures",			//CREATURE_ATTACK_CODE
	L"Ambuscade de chats sauvages",			//BLOODCAT_AMBUSH_CODE
	L"Élimination des chats sauvages",
	L"%s a été tué(e)",
	L"Tête de terroriste donnée à Carmen",
	//76-80
	L"Reste Slay",
	L"%s a été tué(e)",
	L"Rencontre avec Waldo, mécanicien aéronautique.",
	L"Réparations de l'hélico ont débuté, temps estimé : %d h.",
};
*/

STR16 pHistoryLocations[] =
{
	u"N/A",						// N/A is an acronym for Not Applicable
};

// icon text strings that appear on the laptop

STR16 pLaptopIcons[] =
{
	u"E-mail",
	u"Favoris",
	u"Finances",
	u"Personnel",
	u"Historique",
	u"Fichiers",
	u"Éteindre",
	u"sir-FER 4.0",			// our play on the company name (Sirtech) and web surFER
};

// bookmarks for different websites
// IMPORTANT make sure you move down the Cancel string as bookmarks are being added

STR16 pBookMarkStrings[] =
{
	u"AIM",
	u"Bobby Ray",
	u"IMP",
	u"MERC",
	u"Morgue",
	u"Fleuriste",
	u"Assurance",
	u"Annuler",
	u"Encyclopédie",
	u"Briefing",
	u"Comptes rendus",
	u"MeLoDY",
	u"WHO",
	u"Kerberus",
};

STR16 pBookmarkTitle[] =
{
	u"Favoris",
	u"Faites un clic droit pour accéder plus tard à ce menu.",
};

// When loading or download a web page

STR16 pDownloadString[] =
{
	u"Téléchargement",
	u"Chargement",
};

//This is the text used on the bank machines, here called ATMs for Automatic Teller Machine

STR16 gsAtmSideButtonText[] =
{
	u"OK",
	u"Prendre", 			// take money from merc
	u"Donner", 			// give money to merc
	u"Annuler", 			// cancel transaction
	u"Effacer", 			// clear amount being displayed on the screen
};

STR16 gsAtmStartButtonText[] =
{
	u"Transférer $ ", 		// transfer money to merc -- short form
	u"Stats", 			// view stats of the merc
	u"Inventaire", 			// view the inventory of the merc
	u"Historique",
};

STR16 sATMText[ ]=
{
	u"Transférer les fonds ?", 		// transfer funds to merc?
	u"Ok ?", 			// are we certain?
	u"Entrer montant", 		// enter the amount you want to transfer to merc
	u"Choix du type", 		// select the type of transfer to merc
	u"Fonds insuffisants", 	// not enough money to transfer to merc
	u"Le montant doit être un multiple de 10 $", // transfer amount must be a multiple of $10
};

// Web error messages. Please use foreign language equivilant for these messages. 
// DNS is the acronym for Domain Name Server
// URL is the acronym for Uniform Resource Locator

STR16 pErrorStrings[] =
{
	u"Erreur",
	u"Le serveur ne trouve pas l'entrée DNS.",	
	u"Vérifiez l'adresse URL et essayez à nouveau.",
	u"OK",
	u"Connexion à l'hôte.",
};


STR16 pPersonnelString[] =
{
	u"Merc. :", 			// mercs we have
};


STR16 pWebTitle[ ]=
{
	u"sir-FER 4.0",		// our name for the version of the browser, play on company name
};


// The titles for the web program title bar, for each page loaded

STR16 pWebPagesTitles[] =
{
	u"AIM",
	u"Membres AIM",
	u"Galerie AIM",		// a mug shot is another name for a portrait
	u"Tri AIM",
	u"AIM",
	u"Anciens AIM",
	u"Règlement AIM",
	u"Historique AIM",
	u"Liens AIM",
	u"MERC",
	u"Comptes MERC",
	u"Enregistrement MERC",
	u"Index MERC",
	u"Bobby Ray",
	u"Bobby Ray : Armes",
	u"Bobby Ray : Munitions",
	u"Bobby Ray : Protections",
	u"Bobby Ray : Divers",							//misc is an abbreviation for miscellaneous				
	u"Bobby Ray : Occasions",
	u"Bobby Ray : Commande",
	u"IMP",
	u"IMP",
	u"Service des Fleuristes Associés",
	u"Service des Fleuristes Associés : Exposition",
	u"Service des Fleuristes Associés : Bon de commande",
	u"Service des Fleuristes Associés : Cartes",
	u"Malleus, Incus & Stapes Courtiers",
	u"Information",
	u"Contrat",
	u"Commentaires",
	u"Morgue McGillicutty",
	u"",
	u"URL introuvable.",
	u"%s, conseil de presse : Bilan du conflit",
	u"%s, conseil de presse : Rapports",
	u"%s, conseil de presse : Dernières nouvelles",
	u"%s, conseil de presse : À propos de nous",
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
	u"Bobby Ray : Dernières commandes",
	u"Encyclopédie",
	u"Encyclopédie : Données",
	u"Salle de briefing",
	u"Salle de briefing : Données",
	u"Salle de briefing",
	u"A.I.M. Anciens",
};

STR16 pShowBookmarkString[] =
{
	u"Sir-Help",
	u"Cliquez à nouveau pour accéder aux Favoris.",
};

STR16 pLaptopTitles[] =
{
	u"Boîte mail",
	u"Fichiers",
	u"Personnel",
	u"Comptable Plus",
	u"Historique",
};

STR16 pPersonnelDepartedStateStrings[] =
{
	//reasons why a merc has left.
	u"Mort en mission",
	u"Parti(e)",
	u"Autre",
	u"Mariage",
	u"Contrat terminé",
	u"Quitter",
};
// personnel strings appearing in the Personnel Manager on the laptop

STR16 pPersonelTeamStrings[] =
{
	u"Équipe actuelle",
	u"Départs",
	u"Coût quotidien :",
	u"Coût maximum :",
	u"Coût minimum :",
	u"Morts en mission :",
	u"Démissions :",
	u"Autres :",
};


STR16 pPersonnelCurrentTeamStatsStrings[] =
{
	u"Minimum",
	u"Moyenne",
	u"Maximum",
};


STR16 pPersonnelTeamStatsStrings[] =
{
	u"SAN",
	u"AGI",
	u"DEX",
	u"FOR",
	u"COM",
	u"SAG",
	u"NIV",
	u"TIR",
	u"TECH",
	u"EXPL",
	u"MÉD",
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
	u"Contrat",
};

// text that appears on the update panel buttons

STR16 pUpdatePanelButtons[] =
{
	u"Continuer",
	u"Stop",
};

// Text which appears when everyone on your team is incapacitated and incapable of battle

CHAR16 LargeTacticalStr[][ LARGE_STRING_LENGTH ] =
{
	u"Vous avez été vaincu dans ce secteur !",
	u"L'ennemi, sans aucune compassion, ne fait pas de quartier !",
	u"Vos mercenaires inconscients ont été capturés !",
	u"Vos mercenaires ont été faits prisonniers.",
};


//Insurance Contract.c
//The text on the buttons at the bottom of the screen.

STR16			InsContractText[] = 
{ 
	u"Précédent",
	u"Suivant",
	u"Accepter",
	u"Annuler",
};



//Insurance Info
// Text on the buttons on the bottom of the screen

STR16		InsInfoText[] = 
{ 
	u"Précédent", 
	u"Suivant",
};



//For use at the M.E.R.C. web site. Text relating to the player's account with MERC

STR16			MercAccountText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Autoriser",
	u"Accueil",
	u"Compte :",
	u"Mercenaire",
	u"Jours",
	u"Taux",	//5
	u"Montant",
	u"Total :",
	u"Désirez-vous autoriser le versement de %s ?",		//the %s is a string that contains the dollar amount ( ex. "$150" )
};

// Merc Account Page buttons
STR16			MercAccountPageText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"Précédent",
	u"Suivant",
};


//For use at the M.E.R.C. web site. Text relating a MERC mercenary


STR16			MercInfo[] =
{
	u"Santé",
	u"Agilité",
	u"Dextérité",
	u"Force",
	u"Commandement",
	u"Sagesse",
	u"Niveau",
	u"Tir",
	u"Mécanique",
	u"Explosifs",
	u"Médecine",

	u"Précédent",
	u"Engager",
	u"Suivant",
	u"Infos complémentaires",
	u"Accueil",
	u"Engagé(e)",
	u"Salaire :",
	u"Par jour",
	u"Paquetage :",
	u"Total :",
	u"Décédé(e)",

	u"Vous ne pouvez engager plus de 18 mercenaires.",
	u"Acheter paquetage ?",
	u"Indisponible",											
	u"Payez sa solde",
	u"Biographie",
	u"Inventaire",								
};



// For use at the M.E.R.C. web site. Text relating to opening an account with MERC

STR16			MercNoAccountText[] =
{
	//Text on the buttons at the bottom of the screen
	u"Ouvrir compte",
	u"Annuler",
	u"Vous ne possédez pas de compte. Désirez-vous en ouvrir un ?",
};



// For use at the M.E.R.C. web site. MERC Homepage

STR16			MercHomePageText[] =
{
	//Description of various parts on the MERC page
	u"Kline Speck T., fondateur",
	u"Cliquez ici pour ouvrir un compte",
	u"Cliquez ici pour voir votre compte",
	u"Cliquez ici pour consulter les fichiers",
	// The version number on the video conferencing system that pops up when Speck is talking
	u"Speck Com v3.2",
	u"Le transfert a échoué. Aucun fonds disponible.",
};

// For use at MiGillicutty's Web Page.

STR16			sFuneralString[] =
{
	u"Morgue McGillicutty : À votre écoute depuis 1983.",
	u"McGillicutty Murray dit Pops, notre directeur bien aimé, est un ancien mercenaire de l'AIM. Sa spécialité : la mort des autres.",
	u"Pops l'a côtoyée pendant si longtemps qu'il est un expert de la mort, à tous points de vue.",
	u"La morgue McGillicutty vous offre un large éventail de services funéraires, depuis une écoute compréhensive jusqu'à la reconstitution des corps... dispersés.",
	u"Laissez donc la morgue McGillicutty vous aider, pour que votre compagnon repose enfin en paix.",

	// Text for the various links available at the bottom of the page
	u"ENVOYER FLEURS",
	u"CERCUEILS & URNES",
	u"CRÉMATION",
	u"SERVICES FUNÉRAIRES",
	u"NOTRE ÉTIQUETTE",

	// The text that comes up when you click on any of the links ( except for send flowers ).
	u"Le concepteur de ce site s'est malheureusement absenté pour cause de décès familial. Il reviendra dès que possible pour rendre ce service encore plus efficace.",
	u"Veuillez croire en nos sentiments les plus respectueux dans cette période qui doit vous être douloureuse.",
};

// Text for the florist Home page

STR16			sFloristText[] = 
{
	//Text on the button on the bottom of the page

	u"Vitrine",

	//Address of United Florist

	u"\"Nous livrons partout dans le monde\"",
	u"0-800-SENTMOI",
	u"333 NoseGay Dr, Seedy City, CA USA 90210",
	u"http://www.sentmoi.com",

	// detail of the florist page

	u"Rapides et efficaces !",
	u"Livraison en 24 heures partout dans le monde (ou presque).",
	u"Les prix les plus bas (ou presque) !",
	u"Si vous trouvez moins cher, nous vous livrons gratuitement une douzaine de roses !",
	u"Flore, Faune & Fleurs depuis 1981.",
	u"Nos bombardiers (recyclés) vous livrent votre bouquet dans un rayon de 20 km (ou presque). N'importe quand... N'importe où !",
	u"Nous répondons à tous vos besoins (ou presque) !",
	u"Bruce, notre expert fleuriste-conseil, trouvera pour vous les plus belles fleurs et vous composera le plus beau bouquet que vous ayez vu !",
	u"Et n'oubliez pas que si nous ne l'avons pas, nous pouvons le faire pousser... et vite !",
};



//Florist OrderForm

STR16			sOrderFormText[] = 
{
	//Text on the buttons

	u"Retour",
	u"Envoi",
	u"Annuler",
	u"Galerie",

	u"Nom du bouquet :",
	u"Prix :",			//5
	u"Référence :",
	u"Date de livraison",
	u"jour suivant",
	u"dès que possible",
	u"Lieu de livraison",			//10
	u"Autres services",
	u"Pot Pourri (10 $)",
	u"Roses Noires (20 $)",
	u"Nature Morte (10 $)",
	u"Gâteau (si dispo)(10 $)",		//15
	u"Carte personnelle :",
	u"Veuillez écrire votre message en 75 caractères maximum...",
	u"...ou utiliser l'une de nos",

	u"CARTES STANDARDS",	
	u"Informations",//20

	//The text that goes beside the area where the user can enter their name

	u"Nom :",
};




//Florist Gallery.c

STR16		sFloristGalleryText[] =
{
	//text on the buttons

	u"Préc.",	//abbreviation for previous
	u"Suiv.",	//abbreviation for next

	u"Cliquez sur le bouquet que vous désirez commander.",
	u"Note : les bouquets \"pot pourri\" et \"nature morte\" vous seront facturés 10 $ supplémentaires.",

	//text on the button

	u"Accueil",
};

//Florist Cards

STR16			sFloristCards[] =
{
	u"Faites votre choix",
	u"Retour",
};



// Text for Bobby Ray's Mail Order Site

STR16			BobbyROrderFormText[] = 
{
	u"Commande",				//Title of the page
	u"Qté",					// The number of items ordered
	u"Poids (%s)",			// The weight of the item
	u"Description",				// The name of the item
	u"Prix unitaire",				// the item's weight
	u"Total",				//5	// The total price of all of items of the same type
	u"Sous-total",				// The sub total of all the item totals added
	u"Transport",		// S&H is an acronym for Shipping and Handling 
	u"Total",			// The grand total of all item totals + the shipping and handling
	u"Lieu de livraison",				
	u"Type d'envoi",			//10	// See below
	u"Coût (par %s.)",			// The cost to ship the items
	u"Du jour au lendemain",			// Gets deliverd the next day
	u"2 c'est mieux qu'un",			// Gets delivered in 2 days
	u"Jamais 2 sans 3",			// Gets delivered in 3 days
	u"Effacer commande",//15			// Clears the order page
	u"Confirmer commande",			// Accept the order
	u"Retour",				// text on the button that returns to the previous page
	u"Accueil",				// Text on the button that returns to the home page
	u"* Matériel d'occasion",		// Disclaimer stating that the item is used
	u"Vous n'avez pas les moyens.",		//20	// A popup message that to warn of not enough money
	u"<AUCUNE>",				// Gets displayed when there is non valid city selected
	u"Êtes-vous sûr de vouloir envoyer cette commande à %s ?",		// A popup that asks if the city selected is the correct one
	u"Poids total **",			// Displays the weight of the package
	u"** Pds Min.",				// Disclaimer states that there is a minimum weight for the package
	u"Envois",	
};

STR16			BobbyRFilter[] =
{
	// Guns
	u"A/Poing",
	u"PM",
	u"Mitrail.",
	u"Fusil",
	u"Sniper",
	u"F/Assaut",
	u"FM",
	u"F/Pompe",
	u"A/Lourde",

	// Ammo
	u"A/Poing",
	u"PM",
	u"Mitrail.",
	u"Fusil",
	u"Sniper",
	u"F/Assaut",
	u"FM",
	u"F/Pompe",

	// Used
	u"Arme",
	u"Protection",
	u"Mat. LBE",
	u"Divers",

	// Armour
	u"Casque",
	u"Veste",
	u"Pantalon",
	u"Blindage",

	// Misc
	u"A/blanche",
	u"Arme/Jet",
	u"Mêlée",
	u"Grenade",
	u"Explosif",
	u"Médical",
	u"Kit&Habit",
	u"Mat. Face",
	u"Mat. LBE",
	u"Optique", // Madd: new BR filters	
	u"Pied&LAM",
	u"Bouche",
	u"Crosse",
	u"Mag&Dét.",
	u"Accessoire",
	u"Divers",
};


// This text is used when on the various Bobby Ray Web site pages that sell items

STR16			BobbyRText[] = 
{
	u"Pour commander",				// Title
	// instructions on how to order
	u"Cliquez sur les objets désirés. Cliquez à nouveau pour sélectionner plusieurs exemplaires d'un même objet. Effectuez un clic droit pour désélectionner un objet. Il ne vous reste plus qu'à passer commande.",			

	//Text on the buttons to go the various links

	u" PRÉCÉDENT",		// 
	u"Arme", 			//3
	u"Munition",			//4
	u"Protection",			//5
	u"Divers",			//6	//misc is an abbreviation for miscellaneous
	u"Occasion",			//7
	u"SUIVANT",
	u"COMMANDER",
	u"Accueil",			//10

	//The following 2 lines are used on the Ammunition page.  
	//They are used for help text to display how many items the player's merc has
	//that can use this type of ammo

	u"Votre escouade possède",//11
	u"arme(s) qui utilise(nt) ce type de munitions", //12

	//The following lines provide information on the items

	u"Poids :",		// Weight of all the items of the same type
	u"Cal :",			// the caliber of the gun
	u"Chgr :",			// number of rounds of ammo the Magazine can hold
	u"Portée :",			// The range of the gun
	u"Dégâts :",			// Damage of the weapon	
	u"CdT :",			// Weapon's Rate Of Fire, acronym ROF
	u"PA :",				// Weapon's Action Points, acronym AP
	u"Étourdis. :",	// Weapon's Stun Damage
	u"Prot. :",		// Armour's Protection
	u"Cam. :",			// Armour's Camouflage
	u"Prix :",			// Cost of the item
	u"Stock :",			// The number of items still in the store's inventory
	u"Quantité :",		// The number of items on order
	u"Endommagé",			// If the item is damaged
	u"Poids :",			// the Weight of the item
	u"Sous-total :",			// The total cost of all items on order
	u"* %% efficacité",		// if the item is damaged, displays the percent function of the item

	//Popup that tells the player that they can only order 10 items at a time
	
	u"Pas de chance ! Vous ne pouvez commander que " ,//First part
	u" objets différents en une fois. Si vous désirez passer une commande plus importante, il vous faudra remplir un nouveau bon de commande.",

	// A popup that tells the user that they are trying to order more items then the store has in stock

	u"Nous sommes navrés, mais notre stock est vide. N'hésitez pas à revenir plus tard !",

	//A popup that tells the user that the store is temporarily sold out

	u"Nous sommes navrés, mais nous n'en avons plus en rayon.",

};


// Text for Bobby Ray's Home Page

STR16			BobbyRaysFrontText[] =
{
	//Details on the web site

	u"Vous cherchez des armes et du matériel militaire ? Vous avez frappé à la bonne porte",
	u"Un seul credo : force de frappe !",
	u"Occasions et secondes mains",

	//Text for the various links to the sub pages

	u"Divers",
	u"ARMES",
	u"MUNITIONS",		//5
	u"PROTECTIONS",

	//Details on the web site

	u"Si nous n'en vendons pas, c'est que ça n'existe pas !",
	u"En construction",
};



// Text for the AIM page.
// This is the text used when the user selects the way to sort the aim mercanaries on the AIM mug shot page

STR16			AimSortText[] =
{
	u"Membres AIM",				// Title
	// Title for the way to sort
	u"Tri par :",					

	// sort by...

	u"Prix",
	u"Expérience",
	u"Tir",
	u"Mécanique",
	u"Explosifs",
	u"Médecine",
	u"Santé",
	u"Agilité",
	u"Dextérité",
	u"Force",
	u"Commandement",
	u"Sagesse",
	u"Nom",

	//Text of the links to other AIM pages

	u"Afficher l'index de la galerie de portraits",
	u"Consulter le fichier individuel",
	u"Consulter la galerie des anciens de l'AIM",

	// text to display how the entries will be sorted

	u"Ascendant",
	u"Descendant",
};


//Aim Policies.c
//The page in which the AIM policies and regulations are displayed

STR16		AimPolicyText[] =
{
	// The text on the buttons at the bottom of the page

	u"Précédent",
	u"Accueil", 
	u"Index",
	u"Suivant",
	u"Je refuse",
	u"J'accepte",
};



//Aim Member.c
//The page in which the players hires AIM mercenaries

// Instructions to the user to either start video conferencing with the merc, or to go the mug shot index

STR16			AimMemberText[] =
{
	u"Cliquez pour",
	u"contacter le mercenaire.",
	u"Clic droit pour",
	u"afficher l'index.",
};					

//Aim Member.c
//The page in which the players hires AIM mercenaries

STR16			CharacterInfo[] =
{
	// The various attributes of the merc

	u"Santé",
	u"Agilité",
	u"Dextérité",
	u"Force",
	u"Commandement",
	u"Sagesse",
	u"Niveau",
	u"Tir",
	u"Mécanique",
	u"Explosifs",
	u"Médecine",				//10

	// the contract expenses' area

	u"Tarif",							
	u"Contrat",				
	u"1 jour",					
	u"1 semaine",
	u"2 semaines",

	// text for the buttons that either go to the previous merc, 
	// start talking to the merc, or go to the next merc

	u"Précédent",
	u"Contacter",
	u"Suivant",

	u"Info. complémentaires",				// Title for the additional info for the merc's bio
	u"Membres actifs",		//20		// Title of the page
	u"Matériel optionnel :",				// Displays the optional gear cost
	u"Paquetage",			//"gear",	//tais: Displays the optional gear cost in nsgi, this moved and can have only a small room, so just make it "gear" without extra's
	u"Dépôt médical",			// If the merc required a medical deposit, this is displayed
	u"Kit 1",				// Text on Starting Gear Selection Button 1
	u"Kit 2",				// Text on Starting Gear Selection Button 2
	u"Kit 3",				// Text on Starting Gear Selection Button 3
	u"Kit 4",				// Text on Starting Gear Selection Button 4
	u"Kit 5",				// Text on Starting Gear Selection Button 5
};


//Aim Member.c
//The page in which the player's hires AIM mercenaries

//The following text is used with the video conference popup

STR16			VideoConfercingText[] =
{
	u"Contrat :",				//Title beside the cost of hiring the merc

	//Text on the buttons to select the length of time the merc can be hired

	u"1 jour",										
	u"1 semaine",
	u"2 semaines",

	//Text on the buttons to determine if you want the merc to come with the equipment 

	u"Pas de paquetage",
	u"Acheter paquetage",

	// Text on the Buttons

	u"TRANSFERT",			// to actually hire the merc
	u"Annuler",				// go back to the previous menu
	u"ENGAGER",				// go to menu in which you can hire the merc
	u"RACCROCHER",				// stops talking with the merc
	u"OK",									
	u"MESSAGE",			// if the merc is not there, you can leave a message 

	//Text on the top of the video conference popup

	u"Conférence vidéo avec",		
	u"Connexion. . .",

	u"tout compris"			// Displays if you are hiring the merc with the medical deposit
};



//Aim Member.c
//The page in which the player hires AIM mercenaries

// The text that pops up when you select the TRANSFER FUNDS button

STR16			AimPopUpText[] =
{
	u"TRANSFERT ACCEPTÉ",	// You hired the merc
	u"TRANSFERT REFUSÉ",		// Player doesn't have enough money, message 1
	u"FONDS INSUFFISANTS",				// Player doesn't have enough money, message 2

	// if the merc is not available, one of the following is displayed over the merc's face

	u"En mission",											
	u"Veuillez laisser un message",
	u"Décédé(e)",

	//If you try to hire more mercs than game can support

	u"Équipe de mercenaires déjà au complet.",

	u"Message pré-enregistré",
	u"Message enregistré",
};


//AIM Link.c

STR16			AimLinkText[] =
{
	u"Liens AIM",	//The title of the AIM links page
};



//Aim History

// This page displays the history of AIM

STR16			AimHistoryText[] =
{
	u"Historique AIM",					//Title

	// Text on the buttons at the bottom of the page

	u"Précédent",
	u"Accueil", 
	u"Anciens",
	u"Suivant",
};


//Aim Mug Shot Index

//The page in which all the AIM members' portraits are displayed in the order selected by the AIM sort page.

STR16			AimFiText[] =
{
	// displays the way in which the mercs were sorted

	u"Prix",
	u"Expérience",
	u"Tir",
	u"Mécanique",
	u"Explosifs",
	u"Médecine",
	u"Santé",
	u"Agilité",
	u"Dextérité",
	u"Force",
	u"Commandement",
	u"Sagesse",
	u"Nom",

	// The title of the page, the above text gets added at the end of this text

	u"Tri ascendant des membres de l'AIM par %s",
	u"Tri descendant des membres de l'AIM par %s",

	// Instructions to the players on what to do

	u"Cliquez pour",
	u"sélectionner le mercenaire",			//10
	u"Clic droit pour",
	u"les options de tri",

	// Gets displayed on top of the merc's portrait if they are...

	u"Absent(e)",
	u"Décédé(e)",						//14
	u"En mission",
};



//AimArchives.
// The page that displays information about the older AIM alumni merc... mercs who are no longer with AIM

STR16			AimAlumniText[] =
{
	// Text of the buttons

	u"PAGE 1",
	u"PAGE 2",
	u"PAGE 3",

	u"Anciens",	// Title of the page

	u"OK",			// Stops displaying information on selected merc
	u"Page suiv.",

};






//AIM Home Page

STR16			AimScreenText[] =
{
	// AIM disclaimers
	
	u"AIM et le logo A.I.M. sont des marques déposées dans la plupart des pays.",
	u"N'espérez même pas nous copier !",
	u"Copyright 2008-2009 A.I.M., Ltd. Tous droits réservés.",

	//Text for an advertisement that gets displayed on the AIM page

	u"Service des Fleuristes Associés",
	u"\"Nous livrons partout dans le monde\"",				//10
	u"Faites-le dans les règles de l'art",
	u"... la première fois",
	u"Si nous ne l'avons pas, c'est que vous n'en avez pas besoin.",
};


//Aim Home Page

STR16			AimBottomMenuText[] =
{
	//Text for the links at the bottom of all AIM pages
	u"Accueil",
	u"Membres",
	u"Anciens",
	u"Règlement",
	u"Historique",
	u"Liens",
};



//ShopKeeper Interface
// The shopkeeper interface is displayed when the merc wants to interact with 
// the various store clerks scattered through out the game.

STR16 SKI_Text[ ] = 
{
	u"MARCHANDISE EN STOCK",		//Header for the merchandise available
	u"PAGE",				//The current store inventory page being displayed
	u"COÛT TOTAL",				//The total cost of the the items in the Dealer inventory area
	u"VALEUR TOTALE",			//The total value of items player wishes to sell
	u"ÉVALUATION",				//Button text for dealer to evaluate items the player wants to sell
	u"TRANSACTION",			//Button text which completes the deal. Makes the transaction.
	u"OK",				//Text for the button which will leave the shopkeeper interface.
	u"COÛT RÉPARATION",			//The amount the dealer will charge to repair the merc's goods
	u"1 HEURE",			// SINGULAR! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"%d HEURES",		// PLURAL!   The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"RÉPARÉ",		// Text appearing over an item that has just been repaired by a NPC repairman dealer
	u"Plus d'emplacements libres.",	//Message box that tells the user there is non more room to put there stuff
	u"%d MINUTES",		// The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"Objet lâché à terre.",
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
	u"Prendre",					// Take money from the player
	u"Donner",					// Give money to the player
	u"Annuler",					// Cancel the transfer
	u"Effacer",					// Clear the money display
};


//Shopkeeper Interface
STR16	gzSkiAtmText[] = 
{	

	// Text on the bank machine panel that....
	u"Choix",			// tells the user to select either to give or take from the merc
	u"Montant",			// Enter the amount to transfer
	u"Transfert de fonds au mercenaire",		// Giving money to the merc
	u"Transfert de fonds du mercenaire",		// Taking money from the merc
	u"Fonds insuffisants",			// Not enough money to transfer
	u"Solde",				// Display the amount of money the player currently has
};


STR16	SkiMessageBoxText[] =
{
	u"Voulez-vous déduire %s de votre compte pour combler la différence ?",
	u"Pas assez d'argent. Il vous manque %s",
	u"Voulez-vous déduire %s de votre compte pour couvrir le coût ?",
	u"Demander au vendeur de lancer la transaction",
	u"Demander au vendeur de réparer les objets sélectionnés",
	u"Terminer l'entretien",
	u"Solde actuel",
};


//OptionScreen.c

STR16	zOptionsText[] = 
{
	//button Text
	u"Sauvegarder",
	u"Charger",
	u"Quitter",
	u">>",
	u"<<",
	u"OK",

	//Text above the slider bars
	u"Effets",
	u"Dialogue",
	u"Musique",

	//Confirmation pop when the user selects..
	u"Quitter la partie et revenir au menu principal ?",

	u"Activez le mode dialogue ou sous-titre.",
};


//SaveLoadScreen 
STR16			zSaveLoadText[] = 
{
	u"Enregistrer",
	u"Charger partie",
	u"Annuler",
	u"Enregistrement",
	u"Chargement",

	u"Enregistrement réussi",
	u"ERREUR lors de la sauvegarde !",
	u"Chargement réussi",
	u"ERREUR lors du chargement !",

	u"La version de la sauvegarde est différente de celle du jeu. Désirez-vous continuer?",
	u"Les fichiers de sauvegarde sont peut-être altérés. Voulez-vous les effacer?",

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"La version de la sauvegarde a changé. Désirez-vous continuer ?",
#else
	u"Tentative de chargement d'une sauvegarde de version précédente. Voulez-vous effectuer une mise à jour ?",
#endif

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"La version de la sauvegarde a changé. Désirez-vous continuer?",
#else
	u"Tentative de chargement d'une sauvegarde de version précédente. Voulez-vous effectuer une mise à jour?",
#endif

	u"Êtes-vous sûr de vouloir écraser la sauvegarde #%d ?",
	u"Voulez-vous charger la sauvegarde n°", // Matches _EnglishText.cpp:5472 (no %d)


	//The first %d is a number that contains the amount of free space on the users hard drive,
	//the second is the recommended amount of free space.
	u"Vous risquez de manquer d'espace. Il ne vous reste que %d Mo de libre alors que le jeu nécessite %d Mo d'espace libre.",	

	u"Enregistrement",			//When saving a game, a message box with this string appears on the screen

	u"Quelques armes",
	u"Toutes armes",
	u"Style réaliste",
	u"Style SF",

	u"Difficulté",
	u"Platinum Mode", //Placeholder English

	u"Qualité de Bobby Ray",
	u"Bonne",
	u"Meilleure",
	u"Excellente",
	u"Superbe",

	u"Le nouvel inventaire (NIV) ne peut se lancer en 640x480. Changez de résolution.",
	u"Le nouvel inventaire (NIV) ne fonctionne pas depuis le dossier \"data\" original.",

	u"La taille de l'équipe de votre sauvegarde n'est pas supportée par la résolution actuelle de votre écran. Augmenter la résolution et ré-essayez.",
	u"Stock de Bobby Ray",
};



//MapScreen
STR16		zMarksMapScreenText[] =
{
	u"Niveau carte",
	u"Vous n'avez pas de milice : vous devez entraîner les habitants de la ville.",
	u"Revenu quotidien",
	u"Assurance vie", 
	u"%s n'est pas fatigué(e).", 
	u"%s est en mouvement et ne peut dormir.", 
	u"%s est trop fatigué(e) pour obéir.",
	u"%s conduit.",
	u"L'escouade ne peut progresser, si l'un de ses membres se repose.",

	// stuff for contracts
	u"Vous pouvez payer les honoraires de ce mercenaire, mais vous ne pouvez pas vous offrir son assurance.",
	u"La prime d'assurance de %s coûte %s pour %d jour(s) supplémentaire(s). Voulez-vous la payer ?",
	u"Inventaire du secteur",
	u"Le mercenaire a un dépôt médical.",
	
	// other items
	u"Docteurs", // people acting a field medics and bandaging wounded mercs 
	u"Patients", // people who are being bandaged by a medic 
	u"OK", // Continue on with the game after autobandage is complete 
	u"Stop", // Stop autobandaging of patients by medics now 
	u"Désolé. Cette option n'est pas disponible.", // informs player this option/button has been disabled in the demo 
	u"%s n'a pas de caisse à outils.",
	u"%s n'a pas de trousse de soins.",
	u"Il y a trop peu de volontaires pour l'entraînement.",
	u"%s ne peut pas former plus de miliciens.",
	u"Le mercenaire a un contrat déterminé.", 
	u"Ce mercenaire n'est pas assuré.",
	u"Écran carte",		// 24
	// HEADROCK HAM 4: Prompt messages when turning on Mobile Militia Restrictions view.
	u"Vous n'avez actuellement aucune milice mobile. Retournez à ce mode du vue quand vous en aurez recruté.",
	u"Cette vue montre où votre milice mobile peut aller ou pas. Gris = La milice mobile refuse d'y aller. ROUGE = La milice mobile peut y aller, mais vous avez dit de ne pas y aller. JAUNE = La milice mobile peut entrer dans ce secteur, mais ne peut pas en sortir. VERT = la milice mobile peut y aller librement. Clic droit sur un secteur vert/jaune/rouge pour changer de couleur.",

	// Flugente: disease texts describing what a map view does TODO.Translate
	u"This view shows in which sectors disease has broken out. The number indicates the mean magnitude of infection per person, the colour indicates how widespread it is. GREY= No disease known of. GREEN to RED = escalating levels of infection.",
};


STR16 pLandMarkInSectorString[] =
{
	u"L'escouade %d a remarqué quelque chose dans le secteur %s",
	u"L'escouade %s a remarqué quelque chose dans le secteur %s",
};

// confirm the player wants to pay X dollars to build a militia force in town
STR16 pMilitiaConfirmStrings[] =
{
	u"L'entraînement de la milice vous coûtera $ ", // telling player how much it will cost
	u"Êtes-vous d'accord ?", // asking player if they wish to pay the amount requested
	u"Vous n'en avez pas les moyens.", // telling the player they can't afford to train this town
	u"Voulez-vous poursuivre l'entraînement de la milice à %s (%s %d) ?", // continue training this town?
	u"Coût $ ", // the cost in dollars to train militia
	u"(O/N)",   // abbreviated oui/non
	u"",	// unused
	u"L'entraînement des milices dans %d secteurs vous coûtera %d $. %s", // cost to train sveral sectors at once
	u"Vous ne pouvez pas payer les %d $ nécessaires à l'entraînement.",
	u"Vous ne pouvez poursuivre l'entraînement de la milice à %s que si cette ville est à niveau de loyauté de %d pour cent.",
	u"Vous ne pouvez plus entraîner de milice à %s.",
	u"Vous ne pouvez pas payer les %d $ nécessaires à l'entraînement de la milice mobile.", // HEADROCK HAM 3.6: Mobile Militia
	u"Voulez-vous poursuivre l'entraînement de la milice mobile à %s (%s %d)?", // HEADROCK HAM 3.6: Mobile Militia	
	u"L'entraînement des milices mobiles dans %d secteurs vous coûtera %d $. %s", // HEADROCK HAM 3.6: Mobile Militia
	u"L'entraînement de la milice mobile vous coûtera $ ", // HEADROCK HAM 3.6: Mobile Militia
	u"Vous ne pouvez plus former de milice mobile, car le maximum est atteint (%d/%d). Vous devez d'abord %s pour continuer.",
	u"libérer plus de secteurs d'une ville",
	u"libérer de nouveaux secteurs d'une ville",
	u"libérer plus de villes",
	u"reprendre vos secteurs perdus",
	u"progresser dans votre avancée",
	u"recruter plus de rebelles",
	u"Le chef de la milice informe que %d compagnon(s) ont fui face à l'ennemi dans le secteur %s.",
};

//Strings used in the popup box when withdrawing, or depositing money from the $ sign at the bottom of the single merc panel
STR16	gzMoneyWithdrawMessageText[] = 
{
	u"Vous ne pouvez retirer que 20 000 $ à la fois.",
	u"Êtes-vous sûr de vouloir déposer %s sur votre compte ?",
};

STR16	gzCopyrightText[] = 
{
	u"Copyright (C) 1999 Sir-tech Canada Ltd. Tous droits réservés.",
};

//option Text
STR16		zOptionsToggleText[] = 
{
	u"Dialogue",
	u"Confirmations muettes",
	u"Sous-titres",
	u"Pause des dialogues",
	u"Animation fumée",
	u"Du sang et des tripes",
	u"Ne pas toucher à ma souris !",
	u"Ancienne méthode de sélection",
	u"Afficher chemin",
	u"Afficher tirs manqués",
	u"Confirmation temps réel",
	u"Notifications sommeil/réveil",
	u"Système métrique",
	u"Mouvemts mercenaires éclairés",
	u"Figer curseur sur mercenaires",
	u"Figer curseur sur les portes",
	u"Objets en surbrillance",
	u"Afficher cimes",
	u"Affichage fil de fer",
	u"Curseur toit",
	u"Afficher chance de toucher",
	u"Curseur raf. pour raf. lance G.",
	u"Remarques des ennemis", // Changed from "Enemies Drop all Items" - SANDRO
	u"Lance-grenades grand angle",
	u"Autori. déplcmt silenci. tps réel", // Changed from "Restrict extra Aim Levels" - SANDRO
	u"Espace pour escouade suivante",
	u"Ombres objets",
	u"Afficher portée armes en cases",
	u"Balle traçante pour tir simple",
	u"Son de pluie",
	u"Afficher corbeaux",
	u"Afficher infobulle soldat",
	u"Sauvegarde auto",
	u"Silence Skyrider !",
	u"EDB (mod rajoutant info utiles)",
	u"Mode tour par tour forcé",			// add forced turn mode
	u"Afficher la progression",					// Show progress towards stat increase
	u"Couleur alternative carte",		// Change color scheme of Strategic Map
	u"Montrer tirs alternatifs",			// Show alternate bullet graphics (tracers)
	u"Afficher grade du mercenaire",						// shows mercs ranks
	u"Afficher équip. sur portrait",
	u"Afficher icônes sur portrait",
	u"Désactiver échange curseur",		            // Disable Cursor Swap
	u"Entraîner en silence",						// Madd: mercs don't say quotes while training
	u"Réparer en silence",						// Madd: mercs don't say quotes while repairing
	u"Soigner en silence",						// Madd: mercs don't say quotes while doctoring
	u"Accélérer les tours ennemis",			// Automatic fast forward through AI turns
#ifdef ENABLE_ZOMBIES
	u"Avec zombis",						// Flugente Zombies 1.0
#endif
	u"Propose objet/inventaire",				// the_bob : enable popups for picking items from sector inv
	u"Situer ennemi restant",				
	u"Afficher contenu LBE/DESC.",				
	u"Inverser molette/souris",
	u"Déplacement tactique",					// when multiple mercs are selected, they will try to keep their relative distances
	u"--Options mode triche--",				// TOPTION_CHEAT_MODE_OPTIONS_HEADER,
	u"Forcer envois Bobby Ray",			// force all pending Bobby Ray shipments
	u"-----------------",					// TOPTION_CHEAT_MODE_OPTIONS_END
	u"--OPTIONS DE DEBUG--",					// an example options screen options header (pure text)
	u"Afficher déviation balle",					// Screen messages showing amount and direction of shot deviation.	
	u"Réinitialiser TOUTES les options du jeu",				// failsafe show/hide option to reset all options
	u"Voulez-vous vraiment réinitialiser ?",		// a do once and reset self option (button like effect)
	u"Autres Options de débug",		// allow debugging in release or mapeditor
	u"Afficher les options de débug",			// an example option that will show/hide other options
	u"Afficher zones souris activables",				// an example of a DEBUG build option
	u"-----------------",					// an example options screen options divider (pure text)

	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"THE_LAST_OPTION",
};

//This is the help text associated with the above toggles.
STR16	zOptionsScreenHelpText[] =
{
	// HEADROCK HAM 4: Added more tooltip text to some toggles, in order to explain them better.

	//speech
	u"Activez cette option pour entendre vos mercenaires lorsqu'ils parlent.",

	//Mute Confirmation
	u"Active/désactive les confirmations des mercenaires.",

	//Subtitles
	u"Affichage des sous-titres à l'écran.",

	//Key to advance speech
	u"Si les sous-titres s'affichent à l'écran,\ncette option vous permet de prendre le temps de les lire.",

	//Toggle smoke animation
	u"Désactivez cette option, si votre machine n'est pas suffisamment puissante.",

	//Blood n Gore
	u"Désactivez cette option, si le jeu vous paraît trop violent.",

	//Never move my mouse
	u"Activez cette option pour que le curseur ne se place pas automatiquement sur les boutons qui s'affichent.",

	//Old selection method
	u"Activez cette option pour retrouver vos automatismes de la version précédente.",

	//Show movement path
	u"Activez cette option pour afficher le chemin suivi par les mercenaires.\nVous pouvez la désactiver et utiliser la touche |M|A|J en cours de jeu.",

	//show misses
	u"Activez cette option pour voir où atterrissent tous vos tirs.",
	
	//Real Time Confirmation
	u"Activez cette option pour afficher une confirmation de mouvement en temps réel.",

	//Sleep/Wake notification
	u"Activez cette option pour être mis au courant de l'état de veille de vos mercenaires.",

	//Use the metric system
	u"Activez cette option pour que le jeu utilise le système métrique.",

	//Merc Lighted movement
	u"Activez cette option pour éclairer les environs des mercenaires. (|C|T|R|L+|A|L|T+|G)\nDésactivez-la, si votre machine n'est pas suffisamment puissante.",

	//Smart cursor
	u"Activez cette option pour que le curseur se positionne directement sur un mercenaire quand il est à proximité.",

	//snap cursor to the door
	u"Activez cette option pour que le curseur se positionne directement sur une porte quand il est à proximité.",

	//glow items 
	u"Activez cette option pour mettre les objets en évidence. (|C|T|R|L+|A|L|T+||I)",

	//toggle tree tops
	u"Activez cette option pour afficher la cime des arbres. (|T)",

	//toggle wireframe
	u"Activez cette option pour afficher les murs en fil de fer. (|C|T|R|L+|A|L|T+||W)",

	u"Activez cette option pour afficher le curseur toit. (|Début)",

	// Options for 1.13
	u"Si activé, affiche une barre de probabilités de succès sur le curseur.",
	u"Si activé, les rafales de lance-grenades ont un curseur de rafale.",
	u"Si activé, les ennemis feront de temps en temps des remarques sur certaines actions.", // Changed from Enemies Drop All Items - SANDRO
	u"Si activé, les grenades des lance-grenades ont un grand angle (|Q).",
	u"Si activé, le mode tour par tour ne sera pas actif, si vous n'êtes pas vu ou entendu par l'ennemi à moins d'appuyer sur |C|t|r+|X.", // Changed from Restrict Extra Aim Levels - SANDRO
	u"Si activé, |E|S|P|A|C|E sélectionne l'escouade suivante.",
	u"Si activé, les ombres d'objets sont affichées.",
	u"Si activé, la portée des armes est affichée en nombres de cases.",
	u"Si activé, les effets de traçantes sont affichés pour les tirs simples.",
	u"Si activé, le son de pluie est audible quand il pleut.",
	u"Si activé, les corbeaux sont présents dans le jeu.",
	u"Si activé, une fenêtre info-bulle apparaît lorsque vous appuyez sur |A|L|T et que le curseur est sur un ennemi.",
	u"Si activé, le jeu est sauvegardé à chaque nouveau tour du joueur.",
	u"Si activé, les confirmations insistantes de Skyrider cessent.",
	u"Si activé, l'EDB sera affiché pour les armes et objets.",
	u"Si cette option est activée et que des ennemis sont présents,\nle mode tour par tour est actif tant qu'il reste \ndes ennemis dans le secteur (|C|T|R|L+|T).",	// add forced turn mode
	u"Si activé, affiche une barre de progression sur chaque compétence",
	u"Si activé, la carte stratégique sera colorée différemment selon l'exploration.",
	u"Si activé, le graphisme des tirs alternatifs sera affiché quand vous tirerez.",
	u"Si activée, le grade sera affiché devant le nom du merc. dans la carte stratégique.",
	u"Si activé, vous verrez l'équipement du mercenaire à travers son portrait.",
	u"Si activé, vous verrez les icônes correspondant à l'équipement porté en bas à droite du portrait.",
	u"Si activé, le curseur ne basculera pas entre changer de position et une autre action. Appuyez sur |x pour initier un échange rapide.",
	u"Si activé, les mercenaires ne feront pas de compte rendu des progrès pendant la formation.",
	u"Si activé, les mercenaires ne feront pas de compte rendu des progrès sur les réparations.",
	u"Si activé, les mercenaires ne feront pas de compte rendu des progrès sur les soins.",
	u"Si activé, les tours de l'IA seront plus rapides.",
#ifdef ENABLE_ZOMBIES
	u"Si activé, les zombis seront présents. Soyez au courant !",							// allow zombies
#endif
	u"Si activé, ouvrir inventaire d'un mercenaire et celui du secteur.\nClic gauche sur un emplacement vide inv/obj/arme et une fenêtre \nproposera des choix.",
	u"Si activé, la zone où se trouve le reste des ennemis dans le secteur, est mis en évidence.",
	u"Si activé, montre le contenu d'un élément LBE quand la fenêtre de description est ouverte.",
	u"Si activé, inverse le sens de la molette de la souris.",
	u"Lorsque plusieurs mercenaires sont sélectionnés, ils vont garder leurs distances en se déplaçant. (|G)",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_HEADER",
	u"Forcer tous les envois en attente de Bobby Ray",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_END",
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_HEADER",			// an example options screen options header (pure text)
	u"|H|A|M |4 |D|e|b|u|g : Si activé, annoncera la distance de déviation de chaque tir à partir\ndu centre de la cible, en prenant en compte tous les facteurs du NSCDT.",
	u"Cliquer ici pour corriger les paramètres de jeu corrompus",							// failsafe show/hide option to reset all options
	u"Cliquer ici pour corriger les paramètres de jeu corrompus",							// a do once and reset self option (button like effect)
	u"Autoriser les options de debug dans les releases ou les mapeditor",				// allow debugging in release or mapeditor
	u"Activer pour afficher les options de debug",						// an example option that will show/hide other options
	u"Essaye de rendre visible les zones souris en les encadrant",			// an example of a DEBUG build option
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_END",				// an example options screen options divider (pure text)


	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"TOPTION_LAST_OPTION",
};


STR16	gzGIOScreenText[] =
{
	u"CONFIGURATION DU JEU",
#ifdef JA2UB
	u"Texte de Manuel aléatoire",
	u"Non",
	u"Oui",
#else
	u"Style de jeu",
	u"Réaliste",
	u"S-F",
#endif	
	u"Platinum", //Placeholder English
	u"Armes disponibles",
	u"Toutes",
	u"Quelques-unes",
	u"Difficulté",
	u"Novice",
	u"Expérimenté",
	u"Expert",
	u"INCROYABLE",
	u"Commencer",
	u"Annuler",
	u"En combat",
	u"Sauv. à volonté",
	u"Iron Man",
	u"Désactivé pour la démo",
	u"Qualité de Bobby Ray",
	u"Bonne",
	u"Meilleure",
	u"Excellente",
	u"Superbe",
	u"Inventaire/Accessoire",
	u"NON UTILISÉ",
	u"NON UTILISÉ",
	u"Charge jeu multi",
	u"CONFIGURATION DU JEU (Les paramètres serveur seulement prennent effet)",
	// Added by SANDRO
	u"Compétences (Traits)",
	u"Anciennnes",
	u"Nouvelles",
	u"Nombre max. de merc IMP",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"Objets lâchés par l'ennemi",
	u"Non",
	u"Oui",
#ifdef JA2UB
	u"John et Tex",
	u"Aléatoire",
	u"Les deux",
#else
	u"Nombre de terroristes",
	u"Aléatoire",
	u"Tous",
#endif	
	u"Cachettes d'armes secrètes",
	u"Aléatoire",
	u"Toutes",
	u"Progression des objets",
	u"Très lente",
	u"Lente",
	u"Normal",
	u"Rapide",
	u"Très rapide",
	u"Ancien/Ancien",
	u"Nouveau/Ancien",
	u"Nouveau/Nouveau",

	// Squad Size
	u"Taille max. de l'escouade",
	u"6",
	u"8",
	u"10",
	//L"Faster Bobby Ray Shipments",
	u"Coût de l'inventaire en PA",
	
	u"Nouv. syst. chance de toucher",
	u"Syst. amélioré d'interruption",
	u"Passif des mercenaires",
	u"Système alimentaire",
	u"Stock de Bobby Ray",

	// anv: extra iron man modes
	u"Soft Iron Man",	// TODO.Translate
	u"Extreme Iron Man",	// TODO.Translate
};

STR16	gzMPJScreenText[] =
{
	u"MULTIJOUEURS",
	u"Rejoindre",
	u"Héberger",
	u"Annuler",
	u"Rafraichir",
	u"Nom du joueur",
	u"IP du serveur",
	u"Port",
	u"nom du serveur",
	u"# Plrs",
	u"Version",
	u"Type de jeu",
	u"Ping",
	u"Vous devez entrer un nom de joueur",
	u"Vous devez entrer une adresse IP de serveur valide. Par exemple : 84.114.195.239",
	u"Vous devez entrer un port de serveur valide entre 1 et 65535.",
};


STR16 gzMPJHelpText[] =
{
	u"Visiter http://webchat.quakenet.org/?channels=ja2-multiplayer pour trouver d'autres joueurs.",
	u"Vous pouvez appuyer sur 'y' pour ouvrir la fenêtre de chat ingame, après avoir été connecté au serveur.",	// TODO.Translate

	u"HÉBERGER",
	u"Entrer '127.0.0.1' pour l'IP et un nombre plus grand que 60000 pour le port.",
	u"Assurez vous que les ports (UDP, TCP) sont ouverts sur votre routeur. Pour plus d'informations visitez : http://portforward.com",
	u"Vous devez envoyer (via IRC, MSN, ICQ, etc.) votre IP externe (http://www.whatismyip.com) et votre numéro de port aux autres joueurs.",
	u"Cliquez sur \"Héberger\" pour héberger une nouvelle partie en multijoueurs.",
	
	u"REJOINDRE",
	u"L'hébergeur doit vous envoyer (via IRC, MSN, ICQ, etc.) son IP externe ansi que son numéro de port.",
	u"Entrez l'IP externe ainsi que le port du serveur.",
	u"Cliquer sur \"Rejoindre\" pour rejoindre une partie multijoueurs déjà existante.",
};

STR16	gzMPHScreenText[] =
{
	u"HÉBERGER",
	u"Commencer",
	u"Annuler",
	u"Nom du serveur",
	u"Type de jeu",
	u"À mort",
	u"À mort/Équipe",
	u"Coopératif",
	u"Joueurs max.",
	u"Mercs max.",
	u"Sélection mercenaire",
	u"Mercenaire embauché",
	u"Embauché par les joueurs",
	u"Départ avec argent",
	u"Autoriser l'embauche d'un même mercenaire",
	u"Reporter les mercenaires embauchés",
	u"Bobby Ray",
	u"Bord de départ",
	u"Vous devez entrer un nom de serveur",
	u"",
	u"",
	u"Départs",
	u"",
	u"",
	u"Dégâts des armes",
	u"",
	u"Tounures prévues",
	u"",
	u"Activer les civils en CO-OP",
	u"",
	u"Maximum d'ennemis en CO-OP",
	u"Synchroniser le répertoire du jeu",
	u"MP Sync. Directory",
	u"Vous devez entrer un répertoire de transfert de fichier.",
	u"(Utilisez '/' au lieu '\\' pour délimiter les dossiers.)",
	u"Le répertoire de synchronisation indiqué n'existe pas.",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	// Max. Enemies / Report Hired Merc / Enable Civs in CO-OP
	u"Oui",
	u"Non",
	// Starting Time
	u"Matin",
	u"Après-midi",
	u"Nuit",
	// Starting Cash
	u"Faible",
	u"Moyen",
	u"Haut",
	u"Illimité",
	// Time Turns
	u"Jamais",
	u"Lent",
	u"Moyen",
	u"Rapide",
	// Weapon Damage
	u"Très lent",
	u"Lent",
	u"Normal",
	// Merc Hire
	u"Aléatoire",
	u"Normal",
	// Sector Edge
	u"Aléatoire",
	u"Sélectionnable",
	// Bobby Ray / Hire same merc
	u"Désactiver",
	u"Autoriser",
};

STR16 pDeliveryLocationStrings[] =
{
	u"Austin",			//Austin, Texas, USA	
	u"Bagdad",			//Baghdad, Iraq (Suddam Hussein's home)
	u"Drassen",			//The main place in JA2 that you can receive items.  The other towns are dummy names...
	u"Hong Kong",		//Hong Kong, Hong Kong
	u"Beyrouth",			//Beirut, Lebanon	(Middle East)
	u"Londres",			//London, England
	u"Los Angeles",	//Los Angeles, California, USA (SW corner of USA)
	u"Meduna",			//Meduna -- the other airport in JA2 that you can receive items.
	u"Métavira",		//The island of Metavira was the fictional location used by JA1
	u"Miami",				//Miami, Florida, USA (SE corner of USA)
	u"Moscou",			//Moscow, USSR
	u"New-York",		//New York, New York, USA
	u"Ottawa",			//Ottawa, Ontario, Canada -- where JA2 was made!
	u"Paris",				//Paris, France
	u"Tripoli",			//Tripoli, Libya (eastern Mediterranean)
	u"Tokyo",				//Tokyo, Japan
	u"Vancouver",		//Vancouver, British Columbia, Canada (west coast near US border)
};

STR16 pSkillAtZeroWarning[] =
{ //This string is used in the IMP character generation.  It is possible to select 0 ability
	//in a skill meaning you can't use it.  This text is confirmation to the player.
	u"Êtes-vous sûr de vous ? Une valeur de ZÉRO signifie que vous serez INCAPABLE d'utiliser cette compétence.",
};

STR16 pIMPBeginScreenStrings[] =
{
	u"(8 Caractères Max)",
};

STR16 pIMPFinishButtonText[ 1 ]=
{
	u"Analyse",
};

STR16 pIMPFinishStrings[ ]=
{
	u"Nous vous remercions, %s", //%s is the name of the merc
};

// the strings for imp voices screen
STR16 pIMPVoicesStrings[] =
{
	u"Voix", 
};

STR16 pDepartedMercPortraitStrings[ ]=
{
	u"Mort(e)",
	u"Renvoyé(e)",
	u"Autre",
};

// title for program
STR16 pPersTitleText[] =
{
	u"Personnel",
};

// paused game strings
STR16 pPausedGameText[] =
{
	u"Pause",
	u"Reprendre (|P|a|u|s|e)",
	u"Pause (|P|a|u|s|e)",
};


STR16 pMessageStrings[] =
{
	u"Quitter la partie ?",
	u"OK",
	u"OUI",
	u"NON",
	u"Annuler",
	u"CONTRAT",
	u"MENT",
	u"Sans description", //Save slots that don't have a description.
	u"Partie sauvegardée.",
	u"Partie sauvegardée.",
	u"QuickSave", //The name of the quicksave file (filename, text reference)
	u"SaveGame",	//The name of the normal savegame file, such as SaveGame01, SaveGame02, etc.
	u"sav",				//The 3 character dos extension (represents sav)
	u"..\\SavedGames", //The name of the directory where games are saved.
	u"Jour",
	u"Mercs",
	u"Vide", //An empty save game slot
	u"Démo",				//Demo of JA2
	u"Debug",				//State of development of a project (JA2) that is a debug build
	u"Version",			//Release build for JA2
	u"CpM",					//Abbreviation for Rounds per minute -- the potential # of bullets fired in a minute.
	u"min",					//Abbreviation for minute.
	u"m",						//One character abbreviation for meter (metric distance measurement unit).
	u"cart.",				//Abbreviation for rounds (# of bullets)
	u"kg",					//Abbreviation for kilogram (metric weight measurement unit)
	u"lb",					//Abbreviation for pounds (Imperial weight measurement unit)
	u"Accueil",				//Home as in homepage on the internet.
	u"USD",					//Abbreviation to US dollars
	u"n/a",					//Lowercase acronym for not applicable.
	u"Entre-temps",		//Meanwhile
	u"%s est arrivée dans le secteur %s%s", //Name/Squad has arrived in sector A9.  Order must not change without notifying
																		//SirTech
	u"Version",
	u"Emplacement de sauvegarde rapide vide",
	u"Cet emplacement est réservé aux sauvegardes rapides effectuées depuis l'écran tactique (ALT+S).",
	u"Ouverte",
	u"Fermée",
	u"Espace disque insuffisant. Il ne vous reste que %s Mo de libre et Jagged Alliance 2 nécessite %s Mo.",
	u"%s embauché(e) sur le site AIM", 
	u"%s prend %s.",		//'Merc name' has caught 'item' -- let SirTech know if name comes after item.
	u"%s a pris la drogue.", //'Merc name' has taken the drug
	u"%s n'a aucune compétence médicale.",//'Merc name' has non medical skill.

	//CDRom errors (such as ejecting CD while attempting to read the CD)
	u"L'intégrité du jeu n'est plus assurée.",
	u"ERREUR : CD-ROM manquant",

	//When firing heavier weapons in close quarters, you may not have enough room to do so.
	u"Pas assez de place !",
	
	//Can't change stance due to objects in the way...
	u"Impossible de changer de position ici.",

	//Simple text indications that appear in the game, when the merc can do one of these things.
	u"Lâcher",
	u"Lancer",
	u"Donner",

	u"%s donné à %s.", //"Item" passed to "merc".  Please try to keep the item %s before the merc %s, otherwise,
											 //must notify SirTech.
	u"Impossible de donner %s à %s.", //pass "item" to "merc".  Same instructions as above.

	//A list of attachments appear after the items.  Ex:  Kevlar vest ( Ceramic Plate 'Attached )'
	u" combiné(s)]",

	//Cheat modes
	u"Triche niveau 1",
	u"Triche niveau 2",

	//Toggling various stealth modes
	u"Escouade en mode discrétion.",
	u"Escouade en mode normal.",
	u"%s en mode discrétion.",
	u"%s en mode normal.",

	//Wireframes are shown through buildings to reveal doors and windows that can't otherwise be seen in 
	//an isometric engine.  You can toggle this mode freely in the game.
	u"Fil de fer activé.",
	u"Fil de fer désactivé.",

	//These are used in the cheat modes for changing levels in the game.  Going from a basement level to
	//an upper level, etc.  
	u"Impossible de remonter...",
	u"Pas de niveau inférieur...",
	u"Entrer dans le sous-sol %d...",
	u"Sortir du sous-sol...",

	u"'s",		// used in the shop keeper inteface to mark the ownership of the item eg Red's gun
	u"Mode poursuite désactivé.",
	u"Mode poursuite activé.",
	u"Curseur toit désactivé.",
	u"Curseur toit activé.",
	u"Escouade %d active.",
	u"Vous ne pouvez pas payer le salaire de %s qui se monte à %s.",	//first %s is the mercs name, the seconds is a string containing the salary
	u"Passer",
	u"%s ne peut sortir seul.",
	u"Une sauvegarde a été crée (Partie249.sav). Renommez-la (Partie01 - Partie10) pour pouvoir la charger ultérieurement.",
	u"%s a bu %s.",
	u"Un colis vient d'arriver à Drassen.",
 	u"%s devrait arriver au point d'entrée (secteur %s) au jour %d vers %s.",		//first %s is mercs name, next is the sector location and name where they will be arriving in, lastely is the day an the time of arrival
	u"Historique mis à jour.",
	u"Curseur de visée pour raf. gre. (Dispersion activée).",
	u"Curseur de trajectoire raf. gre. (Dispersion desact.).",
	u"Infobulle soldat activée", // Changed from Drop All On - SANDRO
	u"Infobulle soldat désactivée", 	// 80	// Changed from Drop All Off - SANDRO
	u"Petit angle pour lance-grenades",
	u"Grand angle pour lance-grenades",
	// forced turn mode strings
    u"Mode tour par tour forcé",
	u"Mode tour par tour normal",
	u"Mode de combat quitté",
	u"Mode tour par tour forcé activé, mode de combat activé",
	u"Partie enregistrée dans l'emplacement de sauvegarde automatique.",
	u"..\\SavedGames\\MP_SavedGames", //The name of the directory where games are saved.
	u"Client",
	
	u"Vous ne pouvez pas utiliser l'ancien système d'inventaire et le nouveau système d'accessoire en même temps.",
	
	u"Auto Save #", //91		// Text des Auto Saves im Load Screen mit ID
	u"Cet emplacement est réservé pour les sauvegardes automatiques et peut être activé/désactivé dans ja2_options.ini (AUTO_SAVE_EVERY_N_HOURS).", //92	// The text, when the user clicks on the save screen on an auto save
	u"Emplacement vide auto #", //93	// The text, when the auto save slot (1 - 5) is empty (not saved yet)
	u"AutoSaveJeu",		// 94	// The filename of the auto save, such as AutoSaveGame01 - AutoSaveGame05
	u"Save fin-tour #",	// 95	// The text for the tactical end turn auto save
	u"Enregistrement auto #",	// 96	// The message box, when doing auto save
	u"Enregistrement",	// 97	// The message box, when doing end turn auto save
	u"Emplacement fin-tour vide #",	// 98	// The message box, when doing auto save
	u"Cet emplacement est réservé pour les sauvegardes fin-tour et peut être activé/désactivé dans l'écran option.", //99	// The text, when the user clicks on the save screen on an auto save
	// Mouse tooltips
	u"QuickSave.sav",	// 100
	u"AutoSaveGame%02d.sav",	// 101
	u"Auto%02d.sav",	// 102
	u"SaveGame%02d.sav", //103
	// Lock / release mouse in windowed mode (window boundary)
	u"Verrouiller le curseur pour qu'il reste dans la fenêtre.",			// 104
	u"Libérer le curseur pour qu'il se déplace hors de la fenêtre.",			// 105
	u"Déplacement tactique activé",
	u"Déplacement tactique désactivé",
	u"Éclairage du mercenaire activé",
	u"Éclairage du mercenaire désactivé",
};


CHAR16 ItemPickupHelpPopup[][40] =
{
	u"OK",
	u"Défilement haut",
	u"Tout sélectionner",
	u"Défilement bas",
	u"Annuler",
};

STR16 pDoctorWarningString[] =
{
	u"%s est trop loin pour être soigné.",
	u"Impossible de soigner tout le monde.",
};

STR16 pMilitiaButtonsHelpText[] =
{
	u"Prendre (Clic droit)/poser (Clic gauche) Miliciens", // button help text informing player they can pick up or drop militia with this button
	u"Prendre (Clic droit)/poser (Clic gauche) Soldats",
	u"Prendre (Clic droit)/poser (Clic gauche) Vétérans",
	u"Répartition automatique",
};

STR16 pMapScreenJustStartedHelpText[] =
{
	u"Allez sur le site de l'AIM et engagez des mercenaires (*Conseil* allez voir dans le Poste de travail)", // to inform the player to hired some mercs to get things going
#ifdef JA2UB
	u"Cliquez sur le bouton de compression du temps pour faire avancer votre escouade sur le terrain.", // to inform the player to hit time compression to get the game underway
#else
	u"Cliquez sur le bouton de compression du temps pour faire avancer votre escouade sur le terrain.", // to inform the player to hit time compression to get the game underway
#endif
};

STR16 pAntiHackerString[] = 
{
	u"Erreur. Fichier manquant ou corrompu. L'application va s'arrêter.",
};


STR16 gzLaptopHelpText[] =
{
	//Buttons:
	u"Voir messages",
	u"Consulter les sites Internet",
	u"Consulter les documents attachés",
	u"Lire le compte-rendu",
	u"Afficher les infos de l'escouade",
	u"Afficher les états financiers",
	u"Fermer le Poste de travail",

	//Bottom task bar icons (if they exist):
	u"Vous avez de nouveaux messages",
	u"Vous avez reçu de nouveaux fichiers",

	//Bookmarks:
	u"Association Internationale des Mercenaires",
	u"Bobby Ray : Petits et Gros Calibres",
	u"Institut des Mercenaires Professionnels",
	u"Mouvement pour l'Entraînement et le Recrutement des Commandos",
	u"Morgue McGillicutty",
	u"Service des Fleuristes Associés",
	u"Courtiers d'Assurance des Mercenaires de l'AIM",
	//New Bookmarks
	u"",
	u"Encyclopédie",
	u"Salle de briefing",
	u"Comptes rendus",
	u"Mercenaries Love or Dislike You",	// TODO.Translate
	u"World Health Organization",
	u"Kerberus - Excellence In Security",
};


STR16 gzHelpScreenText[] =
{
	u"Quitter l'écran d'aide",	
};

STR16 gzNonPersistantPBIText[] =
{
	u"Vous êtes en plein combat. Vous pouvez donner l'ordre de retraite depuis l'écran tactique.",
	u"Pénétrez dans le secteur pour reprendre le cours du combat. (|E)",
	u"Résolution automatique du combat. (|A)",
	u"Résolution automatique impossible lorsque vous êtes l'attaquant.",
	u"Résolution automatique impossible lorsque vous êtes pris en embuscade.",
	u"Résolution automatique impossible lorsque vous combattez des créatures dans les mines.",
	u"Résolution automatique impossible en présence de civils hostiles.",
	u"Résolution automatique impossible en présence de chats sauvages.",
	u"COMBAT EN COURS",
	u"Retraite impossible.",
};

STR16 gzMiscString[] =
{
	u"Votre milice continue le combat sans vos mercenaires...",
	u"Ce véhicule n'a plus besoin de carburant pour le moment.",
	u"Le réservoir est plein à %d%%.",
	u"L'armée de Deidranna a repris le contrôle de %s.",
	u"Vous avez perdu un site de ravitaillement.",
};

STR16	gzIntroScreen[] = 
{
	u"Vidéo d'introduction introuvable",
};

// These strings are combined with a merc name, a volume string (from pNoiseVolStr),
// and a direction (either "above", "below", or a string from pDirectionStr) to 
// report a noise.
// e.g. "Sidney hears a loud sound of MOVEMENT coming from the SOUTH."
STR16 pNewNoiseStr[] =
{
	u"%s entend un bruit de %s %s.",
	u"%s entend un bruit %s de MOUVEMENT %s.",
	u"%s entend un GRINCEMENT %s %s.",
	u"%s entend un CLAPOTIS %s %s.",
	u"%s entend un IMPACT %s %s.",
	u"%s entend un COUP DE FEU %s %s.", // anv: without this, all further noise notifications were off by 1!
	u"%s entend une EXPLOSION %s %s.",
	u"%s entend un CRI %s %s.",
	u"%s entend un IMPACT %s %s.",
	u"%s entend un IMPACT %s %s.",
	u"%s entend un BRUIT %s %s.",
	u"%s entend un BRUIT %s %s.",
	u"",											 // anv: placeholder for silent alarm
	u"%s entend une VOIX %s %s.", // anv: report enemy taunt to player
};


STR16 pTauntUnknownVoice[] =
{
	u"Voix inconnue",
};

STR16 wMapScreenSortButtonHelpText[] =
{
	u"Tri par nom (|F|1)",
	u"Tri par affectation (|F|2)",
	u"Tri par état de veille (|F|3)",
	u"Tri par lieu (|F|4)",
	u"Tri par destination (|F|5)",
	u"Tri par date de départ (|F|6)",
};



STR16		BrokenLinkText[] = 
{
	u"Erreur 404",
	u"Site introuvable.",
};


STR16 gzBobbyRShipmentText[] = 
{
	u"Derniers envois",
	u"Commande #",
	u"Quantité d'objets",
	u"Commandé",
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
	u"Programmeur", 			// Chris Camfield
	u"Co-designer/Écrivain",							// Shaun Lyng
	u"Systèmes stratégiques & Programmeur",					//Kris Marnes
	u"Producteur/Co-designer",						// Ian Currie
	u"Co-designer/Conception des cartes",				// Linda Currie
	u"Artiste",													// Eric \"WTF\" Cheng
	u"Coordination, Assistance",				// Lynn Holowka
	u"Artiste Extraordinaire",						// Norman \"NRG\" Olsen
	u"Gourou du son",											// George Brooks
	u"Conception écrans/Artiste",					// Andrew Stacey
	u"Artiste en chef/Animateur",						// Scot Loving
	u"Programmeur en chef",									// Andrew \"Big Cheese Doddle\" Emmons
	u"Programmeur",											// Dave French
	u"Systèmes stratégiques & Programmeur",					// Alex Meduna
	u"Portraits",								// Joey \"Joeker\" Whelan",
};

STR16	gzCreditNameFunny[]=
{
	u"", 																			// Chris Camfield
	u"(ah, la ponctuation...)",					// Shaun Lyng
	u"(\"C'est bon, trois fois rien\")",	//Kris \"The Cow Rape Man\" Marnes
	u"(j'ai passé l'âge)",				// Ian Currie
	u"(et en plus je bosse sur Wizardry 8)",						// Linda Currie
	u"(on m'a forcé !)",			// Eric \"WTF\" Cheng
	u"(partie en cours de route...)",	// Lynn Holowka
	u"",																			// Norman \"NRG\" Olsen
	u"",																			// George Brooks
	u"(Tête de mort et fou de jazz)",						// Andrew Stacey
	u"(en fait il s'appelle Robert)",							// Scot Loving
	u"(la seule personne un peu responsable de l'équipe)",					// Andrew \"Big Cheese Doddle\" Emmons
	u"(bon, je vais pouvoir réparer ma moto)",	// Dave French
	u"(piqué à l'équipe de Wizardry 8)",							// Alex Meduna
	u"(conception des objets et des écrans de chargement !)",	// Joey \"Joeker\" Whelan",
};

STR16 sRepairsDoneString[] =
{
	u"%s a terminé la réparation de ses objets",
	u"%s a terminé la réparation des armes & protections",
	u"%s a terminé la réparation des objets portés",
	u"%s a fini de réparer les grands objets portés par chacun",
	u"%s a fini de réparer les moyens objets portés par chacun",
	u"%s a fini de réparer les petits objets portés par chacun",
	u"%s a fini de réparer le mécanisme LBE de chacun",
};

STR16 zGioDifConfirmText[]=
{
	u"Vous avez choisi le mode de difficulté NOVICE. Ce mode de jeu est conseillé pour les joueurs qui découvrent Jagged Alliance, qui n'ont pas l'habitude de jouer à des jeux de stratégie ou qui souhaitent que les combats ne durent pas trop longtemps. Ce choix influe sur de nombreux paramètres du jeu. Êtes-vous certain de vouloir jouer en mode Novice ?",
	u"Vous avez choisi le mode de difficulté EXPÉRIMENTE. Ce mode de jeu est conseillé pour les joueurs qui ont déjà joué à Jagged Alliance ou des jeux de stratégie. Ce choix influe sur de nombreux paramètres du jeu. Êtes-vous certain de vouloir jouer en mode Expérimenté ?",
	u"Vous avez choisi le mode de difficulté EXPERT. Vous aurez été prévenu. Ne venez pas vous plaindre, si vos mercenaires quittent Arulco dans un cerceuil. Ce choix influe sur de nombreux paramètres du jeu. Êtes-vous certain de vouloir jouer en mode Expert ?",
	u"Vous avez choisi le mode de difficulté INCROYABLE. ATTENTION : Ne venez pas vous plaindre, si vos mercenaires quittent Arulco en petits morceaux... Deidranna va vous tuer. À coup sûr.  Ce choix influe sur de nombreux paramètres du jeu. Êtes-vous certain de vouloir jouer en mode INCROYABLE ?",
};

STR16 gzLateLocalizedString[] =
{
	u"Données de l'écran de chargement de %S introuvables...",

	//1-5
	u"Le robot ne peut quitter ce secteur par lui-même.",

	//This message comes up if you have pending bombs waiting to explode in tactical.
	u"Compression du temps impossible. C'est bientôt le feu d'artifice !",  

	//'Name' refuses to move.
	u"%s refuse d'avancer.",

	//%s a merc name
	u"%s n'a pas assez d'énergie pour changer de position.",

	//A message that pops up when a vehicle runs out of gas.
	u"%s n'a plus de carburant ; le véhicule est bloqué à %c%d.",

	//6-10

	// the following two strings are combined with the pNewNoise[] strings above to report noises
	// heard above or below the merc
	u"au-dessus",
	u"en-dessous",

	//The following strings are used in autoresolve for autobandaging related feedback.
	u"Aucun de vos mercenaires n'a de compétence médicale.",
	u"Plus de bandages !",
	u"Pas assez de bandages pour soigner tout le monde.",
	u"Aucun de vos mercenaires n'a besoin de soins.",
	u"Soins automatiques.",
	u"Tous vos mercenaires ont été soignés.",

	//14
#ifdef JA2UB
	u"Tracona",
#else
	u"Arulco",
#endif
    u"(toit)",

	u"Santé : %d/%d",

	//In autoresolve if there were 5 mercs fighting 8 enemies the text would be "5 vs. 8"
	//"vs." is the abbreviation of versus.
	u"%d contre %d",
	
	u"Plus de place dans le %s !",  //(ex "The ice cream truck is full")

    u"%s requiert des soins bien plus importants et/ou du repos.",

	//20
	//Happens when you get shot in the legs, and you fall down.
	u"%s a été touché aux jambes ! Il ne peut plus se tenir debout !",
	//Name can't speak right now.
	u"%s ne peut pas parler pour le moment.",

	//22-24 plural versions 
	u"%d miliciens ont été promus vétérans.",
	u"%d miliciens ont été promus soldats.",
	u"%d soldats ont été promus vétérans.",

	//25
	u"Échanger",

	//26
	//Name has gone psycho -- when the game forces the player into burstmode (certain unstable characters)
	u"%s est devenu dingue !",

	//27-28
	//Messages why a player can't time compress.
	u"Nous vous déconseillons d'utiliser la compression du temps ; vous avez des mercenaires dans le secteur %s.",
	u"Nous vous déconseillons d'utiliser la compression du temps lorsque vos mercenaires se trouvent dans des mines infestées de créatures.",

	//29-31 singular versions 
	u"1 milicien a été promu vétéran.",
	u"1 milicien a été promu soldat.",
	u"1 soldat a été promu vétéran.",

	//32-34
	u"%s ne dit rien.",
	u"Revenir à la surface ?",
	u"(Escouade %d)",

	//35
	//Ex: "Red has repaired Scope's MP5K".  Careful to maintain the proper order (Red before Scope, Scope before MP5K)
	u"%s a réparé pour %s : %s",//inverted order !!! Red has repaired the MP5 of Scope

	//36
	u"Chat",	// Max. 9 Characters. Should be "bloodcat".

	//37-38 "Name trips and falls"
	u"%s trébuche et tombe",
	u"Cet objet ne peut être pris d'ici.",

	//39
	u"Il ne vous reste aucun mercenaire en état de se battre. La milice combattra les créatures seule.",

	//40-43
	//%s is the name of merc.
	u"%s n'a plus de trousse de soins !",
	u"%s n'a aucune compétence médicale !",
	u"%s n'a plus de caisse à outils !",
	u"%s n'a aucune compétence en mécanique !",

	//44-45
	u"Temps de réparation",
	u"%s ne peut pas voir cette personne.",

	//46-48
	u"Le prolongateur de %s est tombé !",
	u"Seulement %d personnes sont autorisées dans ce secteur pour former la milice mobile.",	
    u"Êtes-vous sûr ?",

	//49-50
	u"Compression du temps",
	u"Le réservoir est plein.",

	//51-52 Fast help text in mapscreen.
	u"Compression du temps (|E|S|P|A|C|E)",
	u"Arrêt de la compression du temps (|E|C|H|A|P)",

	//53-54 "Magic has unjammed the Glock 18" or "Magic has unjammed Raven's H&K G11" 
	u"%s a désenrayé : %s",
	u"%s a désenrayé pour %s : %s",//inverted !!! magic has unjammed the g11 of raven

	//55 
	u"Compression du temps impossible dans l'écran d'inventaire.",

	u"Le CD Play de Jagged Alliance 2 est introuvable. L'application va se terminer.",

	u"Objets associés.",
	
	//58
	//Displayed with the version information when cheats are enabled.
	u"Actuel/Maximum : %d%%/%d%%",

	u"Escorter John et Mary ?",

	//60	
	u"Interrupteur activé.",

	u"%s : attachement de protection détruit !",
	u"%s tire %d fois de plus que prévu !",
	u"%s tire 1 fois de plus que prévu !",

	u"Vous devez d'abord fermer la fenêtre de description !",

	u"Compression du temps impossible avec des civils hostiles et/ou des chats sauvages dans ce secteur. ", // 65
};

STR16 gzCWStrings[] = 
{
	u"Faut-il appelez des renforts pour %s dans les secteurs adjacents ?",
};

// WANNE: Tooltips
STR16 gzTooltipStrings[] =
{
	// Debug info
	u"%s|Emplacement : %d\n",
	u"%s|Luminosité : %d/%d\n",
	u"%s|Distance de la |Cible : %d\n",
	u"%s|I|D : %d\n",
	u"%s|Ordres : %d\n",
	u"%s|Attitude : %d\n",
	u"%s|P|A |Actuel : %d\n",
	u"%s|Santé |Actuelle : %d\n",
	u"%s|Énergie |Actuelle : %d\n",
	u"%s|Moral |Actuel : %d\n",
	u"%s|C|hoc |Actuel : %d\n",
	u"%s|V|aleur de |S|uppression |Actuelle : %d\n",
	// Full info
	u"%s|Casque : %s\n",
	u"%s|Veste : %s\n",
	u"%s|Pantalon : %s\n",
	// Limited, Basic
	u"|Protection : ",
	u"casque",
	u"veste",
	u"pantalon",
	u"oui",
	u"pas de protection",
	u"%s|L|V|N : %s\n",
	u"Pas de lunette de vision de nuit",
	u"%s|Masque à |Gaz : %s\n",
	u"pas de masque à gaz",
	u"%s|Emplacement |1 |tête : %s\n",
	u"%s|Emplacement |2 |tête : %s\n",
	u"\n(dans le sac de transport) ",
	u"%s|Arme : %s ",
	u"pas d'arme",
	u"Pistolet",
	u"PM",
	u"Fusil",
	u"FM",
	u"Fusil à pompe",
	u"Arme blanche",
	u"Armes lourdes",
	u"pas de casque",
	u"pas de veste",
	u"pas de pantalon",
	u"|Protection : %s\n", 
	 // Added - SANDRO
	u"%s|Compétence 1 : %s\n",
	u"%s|Compétence 2 : %s\n", 
	u"%s|Compétence 3 : %s\n",
    // Additional suppression effects - sevenfm	
    u"%s|P|A perdu(s) en raison de |S|uppression : %d\n",
    u"%s|Tolérance de |Suppression : %d\n",
    u"%s|Niveau |Effectif du |C|hoc : %d\n",
    u"%s|Moral de l'|I|A : %d\n",
};

STR16 New113Message[] =
{
	u"La tempête débute.",
	u"La tempête est finie.",
	u"Il commence à pleuvoir.",
	u"La pluie cesse.",
	u"Attention aux tireurs isolés...",
	u"Tir de couverture !",	
	u"RAF.",
	u"AUTO",
	u"LG",
	u"RAF. LG",
	u"LG AUTO",
	u"S/CA",
	u"S/CA R",
	u"S/CA A",
	u"BAÏONNETTE",
	u"Tireur embusqué !",
	u"Impossible de partager l'argent avec un objet sélectionné.",
	u"Arrivée de nouvelles recrues est déroutée au secteur %s, car le point d'arrivée prévu %s est sous contrôle ennemi.",
	u"Article supprimé",
	u"A supprimé tous les articles de ce type",
	u"Article vendu",
	u"A vendu tous les articles de ce type",
	u"Vous devriez vérifier si votre accessoire de vision convient bien à ce type de lieu",
	// Real Time Mode messages
	u"Encore en combat",
	u"pas d'ennemi en vue",
	u"Mode discrétion en temps réel désactivé",
	u"Mode discrétion en temps réel activé",
	u"Ennemis repérés !", // this should be enough - SANDRO
	//////////////////////////////////////////////////////////////////////////////////////
	// These added by SANDRO
	u"%s a réussi son vol !",
	u"%s n'avait pas assez de points d'action pour voler tous les articles choisis.",
	u"Voulez-vous faire de la chirurgie sur %s avant de le bander ? (Vous pouvez lui guérir %i santé.)",
	u"Voulez-vous faire de la chirurgie sur %s ? (Vous pouvez lui guérir %i santé.)",
	u"Voulez-vous lui faire les premiers soins d'abord ? (%i patient(s))",
	u"Voulez-vous faire les premiers soins sur ce patient d'abord ?",
	u"Appliquez les premiers soins automatiquement avec chirurgie ou sans ?",
	u"La chirurgie sur %s est finie.",
	u"%s est touché(e) au torse et perd un maximum de points de vie !",
	u"%s est touché(e) au torse et perd %d points de vie !",
	u"%s est devenu(e) aveugle par le souffle de l'explosion !",
	u"%s a regagné 1 point sur les %s perdus",
	u"%s a regagné %d points sur les %s perdus",
	u"Vos compétences de reconnaissance vous ont empêchés d'être pris en embuscade par l'ennemi !",
	u"Grâce à vos compétences de reconnaissance vous avez réussi à éviter un groupe de félins !",
	u"%s est frappé à l'aine et tombe de douleur !",
	//////////////////////////////////////////////////////////////////////////////////////
	u"Attention : Cadavre ennemi trouvé !!!",
	u"%s [%d cart]\n%s %1.1f %s",
	u"PA insuffisant ! Coût %d et vous avez %d.",
	u"Astuce : %s",
	u"Moral du joueur : %d - Moral de l'ennemi : %6.0f",		// Surrender values to be printed, if DISPLAY_SURRENDER_VALUES = TRUE

	u"Compétence inutilisable dans ces conditions !",
	u"Impossible de construire pendant que des ennemis sont dans le secteur !",
	u"Impossible de faire un repérage radio à cet endroit !",
	u"Numéro de grille incorrect pour un tir d'artillerie !",
	u"Les fréquences radio sont brouillées. Pas de communications possibles !",
	u"L'action radio a échoué !",
	u"Pas assez d'obus de mortier dans le secteur pour un tir de barrage !",
	u"Aucun obus éclairant trouvé dans Items.xml !",
	u"Aucun mortier trouvé, tir de barrage impossible !",
	u"Brouillage radio déjà en cours, inutile d'en lancer un autre !",
	u"Écoute des sons alentour déjà en cours, inutile d'en lancer une autre !",
	u"Repérage radio déjà en cours, inutile d'en lancer un autre !",
	u"Balayage des fréquences déjà en cours, inutile d'en lancer un autre !",
	u"%s n'a pas pu appliquer %s à %s.",
	u"%s demande des renforts depuis %s.",
	u"%s a épuisé la batterie de sa radio.",
	u"une radio",
	u"des jumelles",
	u"de la patience",
};

STR16 New113HAMMessage[] = 
{
	// 0 - 5
	u"%s sombre dans la peur !",
	u"%s est cloué(e) au sol !",
	u"%s tire plus de fois que désiré !",
	u"Vous ne pouvez pas former de milice dans ce secteur.",
	u"La milice prend %s.",
	u"Vous ne pouvez pas former de milice, alors que des ennemis sont présents !", 
	// 6 - 10
	u"%s n'a pas assez de points en commandement pour former la milice.",
	u"Seulement %d personnes sont autorisées dans ce secteur pour former la milice mobile.",
	u"Aucune case de libre à %s ou autour pour de nouvelles milices mobiles !",
	u"Vous devez avoir %d villes de milice dans chaque secteur libéré de %s pour pouvoir former une milice mobile.",
	u"Aucune affectation ne peut être faite tant que les ennemis sont présents !",
	// 11 - 15
	u"%s n'a pas assez en sagesse pour être affecté(e) à cette installation.",
	u"L'installation : %s est déjà entièrement pourvue en personnel.",
	u"Cela va coûter %d $ par heure pour cette affectation. Voulez-vous continuer ?",
	u"À ce jour, vous n'avez pas assez d'argent pour payer toutes vos dépenses. Vos %d $ ont déjà été versés, mais vous devez encore %d $. Les habitants ne sont pas très patients...",
	u"À ce jour, vous n'avez pas assez d'argent pour payer toutes vos dépenses. Vous devez %d $. Les habitants ne sont pas très patients...",
	// 16 - 20
	u"Vous avez une dette échue de %d $ et pas d'argent pour la régler !",
	u"Vous avez une dette échue de %d $. Vous ne pouvez pas donner cette affectation avant que vous n'ayez assez d'argent pour régler la dette entière.",
	u"Vous avez une dette échue de %d $. Voulez-vous payer ?",
	u"N/A à ce secteur",
	u"Coût quotidien",
	// 21 - 25
	u"Fonds insuffisants pour payer toute la milice enrôlée ! %d membres de la milice sont partis pour rentrer chez eux.",
	u"Pour voir la description d'un objet pendant un combat, vous devez d'abord le prendre vous-même.", // HAM 5
	u"Pour attacher un objet à un autre pendant un combat, vous devez d'abord les prendre vous-même.", // HAM 5
	u"Pour combiner deux objets pendant un combat, vous devez d'abord les prendre vous-même.", // HAM 5
};

// HEADROCK HAM 5: Text dealing exclusively with Item Transformations.
STR16 gzTransformationMessage[] = 
{
	u"Aucun choix disponible",
	u"%s a été séparé(e) en plusieurs morceaux.",
	u"%s a été séparé(e) en plusieurs morceaux. %s les a récupérés dans son inventaire.",
	u"Il n'y avait pas suffisamment de place dans l'inventaire après la transformation, %s a dû poser des objets au sol.",
	u"%s a été séparé(e) en plusieurs morceaux. Il n'y avait pas suffisamment de place dans l'inventaire, %s a dû poser des objets au sol.",
	u"Voulez-vous transformer les %d objets dans ce tas ? (Pour transformer un seul objet, retirez-le du tas d'abord)",
	// 6 - 10
	u"Compléter l'inventaire",
	u"Conditionner en chargeurs %d coups",
	u"%s a été conditionné en %d chargeurs %d coups.",
	u"%s a été réparti dans l'inventaire de : %s.",
	u"%s n'a plus de place dans son inventaire pour des chargeurs de ce calibre !",
};

// WANNE: This are the email texts, when one of the 4 new 1.13 MERC mercs have levelled up, that Speck sends
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16	New113MERCMercMailTexts[] =
{
	// Gaston: Text from Line 39 in Email.edt
	u"Nous vous informons que de par ses perfomances passées, Gaston voit ses honoraires augmentés. Personellement, je ne suis pas surpris. ± ± Kline Speck T ± ",
	// Stogie: Text from Line 43 in Email.edt
	u"Soyez informé qu'à paritr de maintenant, les honoraires de Stogie ont augmenté en accord avec ses compétences. ± ± Kline Speck T. ± ", 
	// Tex: Text from Line 45 in Email.edt
	u"Sachez que l'expérience de Tex lui autorise une promotion. Son salaire a donc été ajusté pour refléter sa vraie valeur. ± ± Kline Speck T. ± ",
	// Biggins: Text from Line 49 in Email.edt
	u"Prenez note. De par ses performances accrues, Biggins voit le prix de ses services augmentés. ± ± Kline Speck T. ± ",
};

// WANNE: This is email text (each 2 line), when we left a message on AIM and now the merc is back
STR16	New113AIMMercMailTexts[] =
{
	// Monk
	u"TR du serveur AIM : Message de Kolesnikov Victor",
	u"Salut. Ici Monk. Message reçu. Je suis disponible si vous voulez me voir. ± ± J'attends votre appel. ±",

	// Brain
	u"TR du serveur AIM : Message de Allik Janno",
	u"Je suis prêt à considérer votre offre. Il y a un temps et un lieu pour tout. ± ± Allik Janno ±",

	// Scream
	u"TR du serveur AIM : Message de Vilde Lennart",
	u"Vilde Lennart est maintenant disponible! ±",

	// Henning
	u"TR du serveur AIM : Message de von Branitz Henning",
	u"J'ai reçu votre message, merci. Pour parler d'embauche, contactez-moi sur le site web de l'AIM. ± ± Von Branitz Henning ±",

	// Luc
	u"TR du serveur AIM : Message de Fabre Luc",
	u"Message reçu, merci ! Je suis heureux de considérer votre proposition. Vous savez où me trouver. ± ± Au plaisir de vous entendre. ±",

	// Laura
	u"TR du serveur AIM : Message du Dr Colin Laura",
	u"Salutations ! Merci pour votre message, il semble intéressant. ± ± Visiter l'AIM à nouveau, je serais ravie d'en entendre plus. ± ± Cordialement ! ± ± Dr Colin Laura ±",

	// Grace
	u"TR du serveur AIM : Message de Girelli Graziella",
	u"Vous vouliez me contacter, mais vous n'avez pas réussi. ± ± Une réunion de famille. Je suis sûr que vous comprenez ? J'en ai maintenant assez de la famille et serais très heureuse si vous voulez me contacter de nouveau sur le site AIM. ± ± Ciao ! ±",

	// Rudolf
	u"TR du serveur AIM : Message de Steiger Rudolf",
	u"Vous savez combien j'ai d'appel par jour ? Tous les branleurs pensent pouvoir m'appeler. ± ± Mais je suis de retour, si vous avez quelque chose d'intéressant pour moi. ±",

	// WANNE: Generic mail, for additional merc made by modders, index >= 178
	u"TR du serveur AIM : Message des disponibilités des mercs",
	u"J'ai reçu votre message. J'attends votre appel. ±",
};

// WANNE: These are the missing skills from the impass.edt file
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16 MissingIMPSkillsDescriptions[] =
{
	// Sniper
	u"Tireur d'élite : Des yeux de faucon, vous pouvez tirer les ailes d'une mouche à cent mètres ! ± ",
	// Camouflage
	u"Camouflage : Sans compter qu'à côté de vous, les buissons semblent synthétiques ! ± ",	
	// SANDRO - new strings for new traits added
	// Ranger
	u"Ranger : Vous êtes celui du désert du Texas, n'est-ce pas ! ± ",	
	// Gunslinger
	u"Bandit : Avec un pistolet ou deux, vous pouvez être aussi mortel que Billy the Kid ! ± ",
	// Squadleader
	u"Commandant : Naturel leader et commandant, vous êtes le gros calibre, sans blague ! ± ",
	// Technician
	u"Technicien : Fixer des objets, retirer des pièges, poser des bombes, c'est ça votre boulot ! ± ",
	// Doctor
	u"Docteur :  Vous pouvez faire une intervention chirurgicale avec un couteau suisse et un chewing gum et cela n'importe où ! ± ",
	// Athletics
	u"Athlétique : Votre vitesse et votre vitalité sont au top des possibilités actuelles ! ± ",
	// Bodybuilding
	u"Culturiste : Cette grande figure musclée qui ne peut pas être dominée, est en faite vous en réalité ! ± ",
	// Demolitions
	u"Sabotage : Vous pouvez réduire à néant toute une ville rien qu'avec des produits ménagers ! ± ",
	// Scouting
	u"Reconnaissance : Rien n'échappe à votre vigilance ! ± ",
	// Covert ops
	u"Déguisement : Vous ferez passer 007 pour un amateur ! ± ",
	// Radio Operator
	u"Opérateur radio : Votre maitrise des appareils de communication élargit le champs des compétences tactiques et stratégiques de votre équipe. ± ",
};

STR16 NewInvMessage[] = 
{
	u"Le sac à dos ne peut être ramassé pour le moment",
	u"Pas de place pour le sac à dos",
	u"Sac à dos non trouvé",
	u"La fermeture éclair fonctionne seulement en combat",
	u"Ne peut se déplacer, si la fermeture éclair est ouverte",
	u"Êtes-vous sûr de vouloir vendre tous les articles du secteur ?",
	u"Êtes-vous sûr de vouloir supprimer tous les articles du secteur ?",
	u"Ne peut pas escalader avec un sac à dos",
	u"Tous les sacs à dos sont posés à terre",
	u"Tous les sacs à dos sont ramassés",
};

// WANNE - MP: Multiplayer messages
STR16 MPServerMessage[] =
{
	// 0
	u"Initialisation du serveur RakNet...",
	u"Le serveur a démarré, en attente de connexion...",
	u"Vous devez maintenant vous connecter avec votre client sur le serveur en pressant '2'.",
	u"Le serveur est déjà démarré.",
	u"Le serveur n'a pas pu démarré. Terminé.",
	// 5
	u"%d/%d clients sont déjà en mode realtime.",
	u"Le serveur s'est déconnecté et s'est éteint.",
	u"Le serveur n'est pas démarré.",
	u"Les clients sont en cours de chargement, veuillez patienter...",
	u"Vous ne pouvez pas changer de dropzone alors que le serveur vient de démarrer.",
	// 10
	u"Fichier envoyé '%S' - 100/100",
	u"Envoie de fichier fini pour '%S'.",
	u"Départ d'envoie de fichier pour '%S'.",
	u"Utilisez la vue aérienne pour sélectionner la carte que vous voulez jouer. Si vous voulez changer de carte, vous devez le faire avant de cliquer sur \"Démarrer la partie\".",
};

STR16 MPClientMessage[] =
{
	// 0
	u"Initialisation du client RakNet...",		
	u"Connexion à l'IP : %S ...",
	u"Réception des optiosn de jeu :",
	u"Vous êtes déjà connecté.",
	u"Vous êtes déjà connecté...",
	// 5
	u"Client #%d - '%S' a engagé '%s'.",
	u"Client #%d - '%S' a engagé un autre mercenaire.",
	u"Vous êtes prêt - Total prêts = %d/%d.",
	u"Vous n'êtes pas encore prêts - Total prêt = %d/%d.",
	u"Départ de bataille...",
	// 10
	u"Client #%d - '%S' est prêt - Total prêts = %d/%d.",
	u"Client #%d - '%S' n'est pas encore prêt - Total prêts = %d/%d",
	u"Vous êtes prêt. En attente des autres clients... Cliquez sur 'OK', si vous n'êtes plus prêt.",
	u"Laissez-nous, la bataille commence !",
	u"Un client doit poser sa candidature pour démarrer la partie.",
	// 15
	u"Le jeu ne peut démarrer. Aucun mercenaire n'a été engagé...",
	u"En attente de 'OK' de la part du serveur pour ouvrir le portable...",
	u"Interrompu",
	u"Fin de l'interromption",
	u"Coordonnées de réseau de souris :",
	// 20
	u"X : %d, Y : %d",
	u"Réseau numéro : %d",
	u"Le serveur figure seulement",
	u"Choissez les étapes à ignorer :  ('1' - Activer portable/l'embauche)  ('2' - lancer/charger level)  ('3' - Unlock UI)  ('4' - placement de finition)",	
	u"Secteur=%s, Clients max.=%d, Mercs max.=%d, Game_Mode=%d, Same Merc=%d, Multiplicateur de Dégâts=%f, Timed Turns=%d, Secs/Tic=%d, Dis BobbyRay=%d, Dis Aim/Merc Équip=%d, Dis Moral=%d, Testing=%d",
	// 25
	u"",
	u"Nouvelle conncetion : Client #%d - '%S'.",
	u"Équipe : %d.",//not used any more
	u"'%s' (client %d - '%S') a été tué par '%s' (client %d - '%S')",
	u"Client kické #%d - '%S'",
	// 30
	u"Début de manche pour les numéros de clients : #1 - '%S' | #2 - '%S' | #3 - '%S' | #4 - '%S'",
	u"Début de manche pour le client #%d",
	u"Requête pour le realtime...",
	u"Commutation en mode realtime.",
	u"Erreur lors de la commutation.",
	// 35
	u"Dévérouiller le portable pour l'embauche ? (Tous les clients sont connectés ?)",
	u"Le serveur a déverrouillé le portable pour l'embauche. Vous pouvez commencez a embauché !",
	u"Interruption.",
	u"Vous ne pouvez pas changer la dropzone, si vous êtes seulement un client et pas le gérant du serveur.",
	u"Vous avez décliné l'offre de vous rendre, car vous êtes dans une partie multijoueur.",
	// 40
	u"Tous vos mercenaires sont morts !",
	u"Mode spectateur activé.",
	u"Vous avez été vaincu !",
	u"Désolé, escalader sur les toits est interdit en multijoueur.",
	u"Vous avez embauché '%s'",
	// 45
	u"Vous ne pouvez pas changer la carte une fois que l'achat a commencé",
	u"Changement de carte : '%s'",
	u"Le client '%s' s'est déconnecté, il a été retiré du jeu",
	u"Vous avez été déconnecté du jeu, retourner au menu principal",
	u"Connexion échouée, reconnexion dans 5 s. Encore %i tentatives...",
	//50
	u"Connexion échouée, abandon de l'opération...",
	u"Vous ne pouvez pas démarrer la partie tant qu'un autre joueur ne s'est pas connecté",
	u"%s : %s",
	u"Envoyer à tous",
	u"Alliés seulement",
	// 55
	u"Vous ne pouvez pas rejoindre cette partie car elle a déjà commencé.",
	u"%s (équipe) : %s",
	u"#%i - '%s'",
	u"%S - 100/100",
	u"%S - %i/100",
	// 60
	u"Réception de tous les fichiers depuis le serveur.",
	u"'%S' a fini de télécharger depuis le serveur.",
	u"'%S' a commencé à télécharger depuis le serveur.",
	u"Vous ne pouvez pas démarrer le jeu tant que tous les joueurs n'ont pas fini de recevoir les fichiers",
	u"Ce serveur requiert des fichiers modifiés pour pouvoir jouer, voulez-vous continuer ?",
	// 65
	u"Cliquez sur 'Ready' pour aller à l'écran tactique.",
	u"Vous ne pouvez pas vous connecter car votre version %S est différente de celle du serveur %S.",
	u"Vous avez tué un soldat ennemi.",
	u"Vous ne pouvez pas commencer la partie car toutes les équipes sont les mêmes.",
	u"Le serveur a choisi l'option du Nouvel Inventaire (NI), mais la résolution de votre écran ne le supporte pas.",
	// 70
	u"Impossible de sauver les fichiers reçus '%S'",
	u"La bombe de %s a été désamorcé par %s",
	u"Vous avez perdu, quel honte !",	// All over red rover
	u"Mode spectateur désactivé",
	u"Choisir le numéro du client à exclure : #1: <Annuler>, #2: %S, #3: %S, #4: %S",
	// 75
	u"La team %s a été anéantie.",
	u"Le client n'a pas réussi à démarrer. Terminé.",
	u"Le client s'est déconnecté et s'est fermé.",
	u"Le client n'est pas démarré.",
	u"INFO : Si le jeu est bloqué (la barre de progression des adversaires ne se déplace pas), notifier le au serveur en appuyant sur ALT + E pour aller directement à votre tour de jeu !",
	// 80
	u"Tour de l'IA - %d restant(s)",
};

STR16 gszMPEdgesText[] =
{
	u"N",
	u"E",
	u"S",
	u"O",
	u"C",	// "C"enter
};

STR16 gszMPTeamNames[] =
{
	u"Foxtrot",
	u"Bravo",
	u"Delta",
	u"Charlie",
	u"N/A",		// Acronym of Not Applicable
};

STR16 gszMPMapscreenText[] =
{
	u"Type de jeu : ",
	u"Joueurs : ",
	u"Merc pris : ",
	u"Vous ne pouvez pas changer le bord de départ tant que le portable est ouvert.",
	u"Vous ne pouvez pas changer d'équipe tant que le portable est ouvert.",
	u"Merc aléatoire : ",
	u"O",
	u"Difficulté : ",
	u"Version Serveur : ",
};

STR16 gzMPSScreenText[] =
{
	u"Tableaux des scores",
	u"Continue",
	u"Annulé",
	u"Joueurs",
	u"Tués",
	u"Morts",
	u"Armée de la Reine",
	u"Touchés",
	u"Ratés",
	u"Précision",
	u"Dégâts faits",
	u"Dégâts reçus",
	u"Attendez le serveur avant d'appuyer sur \"Continue\"."
};

STR16 gzMPCScreenText[] =
{
	u"Annulé",
	u"Connexion au serveur",
	u"Obtention des options du serveur",
	u"Téléchargement des fichiers modifiés",
	u"Appuyer sur \"ESC\" pour annulé ou \"Y\" pour parler",
	u"Appuyer sur \"ESC\" pour annulé",
	u"Prêt"
};

STR16 gzMPChatToggleText[] =
{
	u"Envoyer à tous",
	u"Envoyer aux alliés seulement",
};

STR16 gzMPChatboxText[] =
{
	u"Chat multijoueurs",
	u"\"ENTRÉE\" pour envoyer, \"ESC\" pour annuler",
};

// Following strings added - SANDRO
STR16 pSkillTraitBeginIMPStrings[] =
{
	// For old traits
	u"À la page suivante, vous allez choisir vos traits de compétence selon votre spécialisation professionnel comme un mercenaire. Pas plus de deux traits différents ou un trait expert peuvent être choisis.",
	u"Vous pouvez aussi choisir seulement un ou même aucun trait, ce qui vous donnera un bonus à vos points d'attributs, une sorte de compensation. Notez que les compétences : mécanique, ambidextre et camouflage ne peuvent pas être prises aux niveaux experts.",
	// For new major/minor traits
	u"L'étape suivante est le choix de vos traits de compétences. À la première page vous pouvez choisir jusqu'à %d traits principaux qui représentent surtout votre rôle dans une escouade. Tandis qu'à la deuxième page, c'est la liste de vos traits mineurs qui représentent des exploits personnels.",
	u"Pas plus de %d choix au total sont possibles. Ce qui signifie que si vous ne choisissez aucun trait principal, vous pourrez alors choisir %d traits secondaires. Si vous choisissez deux traits principaux (ou un en expert), vous pourrez alors choisir jusqu'à %d trait(s) secondaire(s)...",
};

STR16 sgAttributeSelectionText[] = 
{
	u"Ajustez, s'il vous plaît, vos attributs physiques selon vos vraies capacités. Vous ne pouvez pas augmenter les scores au-dessus de",
	u"IMP : Examen des attributs et compétences",
	u"Points bonus :",
	u"Départ au niveau",
	// New strings for new traits
	u"À la page suivante vous allez spécifier vos attributs physiques comme : la santé, la dextérité, l'agilité, la force et la sagesse. Les attributs ne peuvent pas aller plus bas que %d.",
	u"Le reste est appelé \"habilités\" et à la différence des attributs, ils peuvent être mis à zéro signifiant que vous serez un incapable dans cette habilité !",
	u"Tous les scores sont mis à un minimum au début. Notez que certains attributs sont mis a des valeurs spécifiques correspondant aux traits de compétence que vous avez choisis. Vous ne pouvez pas mettre ces attributs plus bas.",
};

STR16 pCharacterTraitBeginIMPStrings[] =
{
	u"IMP : Analyse du cacractère",
	u"L'analyse de votre personnage est la prochaine étape. À la première page, on vous montrera une liste d'attitudes à choisir. Nous imaginons bien que vous pourriez vous identifier à plusieurs d'entre elles, mais vous ne pourrez en choisir qu'une seule. Choisissez celle qui vous correspond le plus.",
	u"La deuxième page montre des handicaps que vous pourriez avoir. Si vous souffrez de n'importe lequel de ces handicaps, choisissez le (un seul choix est possible). Soyez honnête, pensez que c'est un entretien d'embauche et qu'il est toujours important de faire connaitre votre vraie personnalité.",
};

STR16 gzIMPAttitudesText[]=
{
	u"Normal",
	u"Amical",
	u"Solitaire",
	u"Optimiste",
	u"Péssimiste",
	u"Aggressif",
	u"Arrogant",
	u"Gros tireur",
	u"Trou du cul",
	u"Lâche",
	u"IMP : Attitudes",
};

STR16 gzIMPCharacterTraitText[]=
{
	u"Normal",
	u"Sociable",
	u"Solitaire",
	u"Optimiste",
	u"Assuré",
	u"Intellectuel",
	u"Primitif",
	u"Aggressif",
	u"Flegmatique",
	u"Intrépide",
	u"Pacifiste",
	u"Malicieux",
	u"Frimeur",
	u"IMP : Traits de caractère",
};

STR16 gzIMPColorChoosingText[] = 
{
	u"IMP : Teint et musculature",
	u"IMP : Couleurs",
	u"Choisissez les couleurs respectives de votre peau, vos cheveux et vos habits. Ainsi que votre physionomie (traits physiques).",
	u"Choisissez les couleurs respectives de votre peau, vos cheveux et vos habits.",
	u"Cocher ici pour utiliser une prise en main alternative du fusil.",
	u"\n(Attention : vous devez avoir une grande force pour l'utiliser.)",
};

STR16 sColorChoiceExplanationTexts[]=
{
	u"Cheveux",
	u"Teint",
	u"T-shirt",
	u"Pantalon",
	u"Corps normal",
	u"Corps musclé",
};

STR16 gzIMPDisabilityTraitText[]=
{
	u"Pas d'handicap",
	u"Déteste la chaleur",
	u"Nerveux",
	u"Claustrophobe",
	u"Mauvais nageur",
	u"Peur des insectes",
	u"Distrait",
	u"Psychotique",
	u"Mauvaise audition",
	u"Mauvaise vue",
	u"IMP : Handicaps",
};

STR16 gzIMPDisabilityTraitEmailTextDeaf[] =
{
	u"Nous gageons que vous êtes heureux que ceci ne soit pas un message audio.",
	u"Vous avez peut-être fréquenté trop de discothèques dans votre jeunesse ou vous avez été pris sous un bombardement... Ou vous êtes tout simplement vieux. Dans tous les cas, votre équipe ferait bien d'apprendre le langage des signes.",
};

STR16 gzIMPDisabilityTraitEmailTextShortSighted[] =	
{
	u"Vous êtes foutu si vous perdez vos lunettes.",
	u"C'est ce qui arrive lorsque l'on passe ses journées devant un écran. Vous auriez dû manger plus de carottes. Avez-vous déjà vu un lapin à lunettes ? Improbable, hein ?",
};

// HEADROCK HAM 3.6: Error strings for assigning a merc to a facility
STR16 gzFacilityErrorMessage[]=
{
	u"%s n'a pas assez de force pour accomplir cette tâche.",
	u"%s n'a pas assez de dextérité pour accomplir cette tâche.",
	u"%s n'est pas assez agile pour accomplir cette tâche.",
	u"%s n'est pas assez en bonne santé pour accomplir cette tâche.",
	u"%s n'a pas assez de sagesse pour accomplir cette tâche.",
	u"%s n'est pas assez bon tireur pour accomplir cette tâche.",
	// 6 - 10
	u"%s n'est pas assez bon médecin pour accomplir cette tâche.",
	u"%s n'est pas assez bon en mécanique pour accomplir cette tâche.",
	u"%s n'est pas assez bon en commandement pour accomplir cette tâche.",
	u"%s n'est pas assez bon en explosif pour accomplir cette tâche.",
	u"%s n'a pas assez d'expérience pour accomplir cette tâche.",
	// 11 - 15
	u"%s n'a pas assez de moral pour accomplir cette tâche.",
	u"%s est trop épuisé pour effectuer cette tâche.",
	u"Loyauté insuffisante à %s. Les habitants refusent de vous permettre de faire cette tâche.",
	u"Il n'y a plus d'affectation possible pour : %s.",
	u"Il n'y a plus d'affectation possible pour : %s.",
	// 16 - 20
	u"%s n'a pas trouvé d'objets à réparer.",
	u"%s a perdu %s, alors qu'il travaillait dans le secteur %s !",
	u"%s a perdu %s, alors qu'il travaillait sur %s à %s !",
	u"%s a été blessé, alors qu'il travaillait dans le secteur %s et nécessite des soins médicaux immédiats !",
	u"%s a été blessé, alors qu'il travaillait %s à %s et nécessite des soins médicaux immédiats !",
	// 21 - 25
	u"%s a été blessé, alors qu'il travaillait dans le secteur %s. Il ne semble pas être en trop mauvais état.",
	u"%s a été blessé, alors qu'il travaillait sur %s à %s. Il ne semble pas être en trop mauvais état.",
	u"Les résidents de %s semblent être excédés par la présence de %s.",
	u"Les résidents de %s semblent être excédés par le travail de %s sur %s.",
	u"Les actions de %s dans le secteur %s ont causé une perte de loyauté à travers la région !",
	// 26 - 30
	u"Les actions de %s sur %s à %s ont causé une perte de loyauté à travers la région !",
	u"%s est ivre.", // <--- This is a log message string.
	u"%s est devenu gravement malade dans le secteur %s et commence à manquer à son devoir.",
	u"%s est devenu gravement malade et ne peut continuer son travail sur %s à %s.",
	u"%s a été blessé dans le secteur %s.", // <--- This is a log message string.
	// 31 - 35
	u"%s a été gravement blessé dans le secteur %s.", //<--- This is a log message string.
	u"Il y a actuellement des prisonniers qui ont connaissance de l'identité de : %s",
	u"%s est actuellement trop connu(e) comme indic. Attendez au moins %d heures.",


};

STR16 gzFacilityRiskResultStrings[]=
{
	u"Force",
	u"Agilité",
	u"Dextérité",
	u"Sagesse",
	u"Santé",
	u"Tir",
	// 5-10
	u"Commandant",
	u"Mécanique",
	u"Médecin",
	u"Explosif",
};

STR16 gzFacilityAssignmentStrings[]=
{
	u"AMBIENT",
	u"Collecter renseignements",
	u"Manger",
	u"Repos",
	u"Réparer les objets",
	u"Réparer %s", // Vehicle name inserted here
	u"Réparer le robot",
	// 6-10
	u"Docteur",
	u"Patient",
	u"Apprendre Force",
	u"Apprendre Dextérité",
	u"Apprendre Agilité",
	u"Apprendre Santé",
	// 11-15
	u"Apprendre Tir",
	u"Apprendre Médecin",
	u"Apprendre Mécanique",
	u"Apprendre Commandement",
	u"Apprendre Explosif",
	// 16-20
	u"Élève Force",
	u"Élève Dextérité",
	u"Élève Agilité",
	u"Élève Santé",
	u"Élève Tir",
	// 21-25
	u"Élève Médecin",
	u"Élève Mécanique",
	u"Élève Commandement",
	u"Élève Explosif",
	u"Entraîneur Force",
	// 26-30
	u"Entraîneur Dextérité",
	u"Entraîneur Agilité",
	u"Entraîneur Santé",
	u"Entraîneur Tir",
	u"Entraîneur Médecin",
	// 30-35
	u"Entraîneur Mécanique",
	u"Entraîneur Commandement",
	u"Entraîneur Explosif",
	u"Interroger prisonnier",	// added by Flugente
	u"Infiltré",
	// 36-40
	u"Répand une propagande",
	u"Fait de la propagande",	// spread propaganda (globally)
	u"Collecte les rumeurs",
	u"Dirige la Milice",	// militia movement orders
};
STR16 Additional113Text[]=
{
	u"Jagged Alliance 2 v1.13 mode fenêtré exige une profondeur de couleur de 16 bit ou moins.",
	u"Jagged Alliance 2 v1.13 mode plein écran nécessite pour fonctionner la résolution du bureau de votre ordinateur (%d x %d) ou moins.",
	u"Erreur interne en lisant %s emplacements depuis la sauvegarde : Le nombre d'emplacements dans la sauvegarde (%d) diffère des emplacements définis dans les paramètres de ja2_options.ini (%d)",
	// WANNE: Savegame slots validation against INI file
	u"Mercenaires (MAX_NUMBER_PLAYER_MERCS) / Véhicule (MAX_NUMBER_PLAYER_VEHICLES)", 
	u"Ennemis (MAX_NUMBER_ENEMIES_IN_TACTICAL)", 
	u"Créatures (MAX_NUMBER_CREATURES_IN_TACTICAL)", 
	u"Milices (MAX_NUMBER_MILITIA_IN_TACTICAL)", 
	u"Civils (MAX_NUMBER_CIVS_IN_TACTICAL)",
};

// SANDRO - Taunts (here for now, xml for future, I hope)
STR16 sEnemyTauntsFireGun[]=
{
	u"Suce-moi ça !",
	u"Dis bonjour à ma pétoire !",
	u"Viens par là !",
	u"T'es à moi !",
	u"Meurs !",
	u"T'as peur enfoiré ?",
	u"Ça va faire mal !",
	u"Viens-là bâtard !",
	u"Allez viens ! Je n'ai pas toute la vie !",
	u"Viens voir papa !",
	u"Je vais t'envoyer à six pieds sous terre dans peu de temps !",
	u"Retourne chez ta mère, looserr !",
	u"Hé, tu veux jouer ?",
	u"T'aurais dû rester chez toi, salope !",
	u"Enculé(e) !",
};

STR16 sEnemyTauntsFireLauncher[]=
{

	u"C'est l'heure du barbecue !",
	u"J'ai un cadeau pour toi !",
	u"Paf !",
	u"Souris, l'oiseau va sortir !",
};

STR16 sEnemyTauntsThrow[]=
{
	u"Attrape !",
	u"Et c'est parti !",
	u"Prends-toi ça !",
	u"Et un pour toi !",
	u"Mouhahaha !",
	u"Attrape ça sale porc !",
	u"Ça va faire mal !",
};

STR16 sEnemyTauntsChargeKnife[]=
{
	u"J'vais te trépaner !",
	u"Viens voir papa !",
	u"Montre-moi tes couilles !",
	u"Je vais te découper en rondelles !",
	u"Hannibal Lecter, ppfft tu ne me connais pas !",
};

STR16 sEnemyTauntsRunAway[]=
{
	u"On est vraiment dans une grosse merde...",
	u"Ils disent de rejoindre l'armée. Mais pas pour cette merde !",
	u"J'en ai plein le cul !",
	u"Oh mon Dieu !",
	u"On n'est pas assez payé pour ce foutoir !",
	u"C'est vraiment trop pour moi.",
	u"Je vais chercher quelques potes !",

};

STR16 sEnemyTauntsSeekNoise[]=
{
	u"T'as entendu !",
	u"Qui est là ?",
	u"Qu'est-ce que c'est ?",
	u"Eh ! C'est quoi ce bordel ?",

};

STR16 sEnemyTauntsAlert[]=
{
	u"Ils sont là !",
	u"Yeah, la partie peut commencer !",
	u"J'espérais que ça n'arriverait jamais...",

};

STR16 sEnemyTauntsGotHit[]=
{
	u"Aaaïe !",
	u"Pouah !",
	u"Ça... Ça fait mal !",
	u"Enfoiré !",
	u"Tu vas regret... uhh... ter ça.",
	u"C'est quoi ce bordel ?",
	u"Maintenant vous... m'avez énervé(e) !",

};


STR16 sEnemyTauntsNoticedMerc[]=
{
	u"Da'ffff... !",
	u"Oh mon Dieu !",
	u"Oh putain !",
	u"Ennemi !!!",
	u"Alerte ! Alerte !",
	u"Ils sont là !",
	u"Attaque !",

};

//////////////////////////////////////////////////////
// HEADROCK HAM 4: Begin new UDB texts and tooltips
//////////////////////////////////////////////////////
STR16 gzItemDescTabButtonText[] =
{
	u"Description",
	u"Général",
	u"Avancés",
};

STR16 gzItemDescTabButtonShortText[] =
{
	u"Desc",
	u"Gén",
	u"Ava",
};

STR16 gzItemDescGenHeaders[] =
{
	u"Primaire",
	u"Secondaire",
	u"Coût PA",
	u"Rafale/auto",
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
	u"|P|a|g|e |d|e |d|e|s|c|r|i|p|t|i|o|n :\n \nMontre les informations textuelles de base sur cet objet.",
	u"|P|r|o|p|r|i|é|t|é|s |g|é|n|é|r|a|l|e|s :\n \nMontre les données spécifiques de cet objet.\n \nArmes : Cliquez à nouveau pour voir la deuxième page.",
	u"|P|r|o|p|r|i|é|t|é|s |a|v|a|n|c|é|e|s :\n \nMontre les bonus donnés par cet objet.",
};

STR16 gzUDBHeaderTooltipText[]=
{
	u"|P|r|o|p|r|i|é|t|é|s |p|r|i|m|a|i|r|e|s :\n \nPropriétés et données liées à la classe de cet objet\n(Armes/Armures/ etc.).",
	u"|P|r|o|p|r|i|é|t|é|s |s|e|c|o|n|d|a|i|r|e|s :\n \nLes caractéristiques supplémentaires de cet objet,\net/ou capacités secondaires possibles.",
	u"|C|o|û|t |e|n |P|A :\n \nCoût en PA pour tirer ou manipuler cette arme.",
	u"|R|a|f|a|l|e|/|A|u|t|o|m|a|t|i|q|u|e :\n \nDonnées liées au tir de cette arme en mode rafale ou auto.",
};

STR16 gzUDBGenIndexTooltipText[]=
{
	u"|P|r|o|p|r|i|é|t|é |i|c|ô|n|e\n \nSurvol avec la souris pour révéler le nom de la propriété.",
	u"|V|a|l|e|u|r |b|a|s|i|q|u|e\n \nValeurs de base données par cet objet, excluant\nles bonus ou pénalités liés aux accessoires ou munitions.",
	u"|B|o|n|u|s |d|e|s |a|c|c|e|s|s|o|i|r|e|s\n \nBonus ou pénalités donnés par les munitions ou accessoires.",
	u"|V|a|l|e|u|r |f|i|n|a|l|e\n \nValeur finale donnée par cette objet, incluant les\nbonus/pénalités des accessoires et munitions.",
};

STR16 gzUDBAdvIndexTooltipText[]=
{
	u"Propriété icône (survoler avec la souris pour voir le nom).",
	u"Bonus/pénalité donné |d|e|b|o|u|t.",
	u"Bonus/pénalité donné |a|c|c|r|o|u|p|i.",
	u"Bonus/pénalité donné |c|o|u|c|h|é.",
	u"Bonus/pénalité donné",
};

STR16 szUDBGenWeaponsStatsTooltipText[]=
{
	u"|P|r|é|c|i|s|i|o|n",
	u"|D|é|g|â|t",
	u"|P|o|r|t|é|e",
	u"|D|i|f|f|i|c|u|l|t|é |d|e |p|r|i|s|e |e|n |m|a|i|n",
	u"|N|i|v|e|a|u |d|e |v|i|s|é|e",
	u"|G|r|o|s|s|i|s|s|e|m|e|n|t |d|e |l|a |l|u|n|e|t|t|e",
	u"|F|a|c|t|e|u|r |d|e |p|r|o|j|e|c|t|i|o|n",
	u"|C|a|c|h|e|-|f|l|a|m|m|e",
	u"|I|n|t|e|n|s|i|t|é",
	u"|F|i|a|b|i|l|i|t|é",
	u"|F|a|c|i|l|i|t|é |d|e |r|é|p|a|r|a|t|i|o|n",
	u"|P|o|r|t|é|e |m|i|n|i|m|u|m |p|o|u|r |b|o|n|u|s |d|e |v|i|s|é|e",
	u"|F|a|c|t|e|u|r |d|e |d|é|g|â|t|s",	
	u"|N|o|m|b|r|e |d|e |P|A |p|o|u|r |m|e|t|t|r|e |e|n |j|o|u|e",
	u"|N|o|m|b|r|e |d|e |P|A |p|o|u|r |t|i|r|e|r",
	u"|N|o|m|b|r|e |d|e |P|A |t|i|r |e|n |r|a|f|a|l|e",
	u"|N|o|m|b|r|e |d|e |P|A |t|i|r |e|n |a|u|t|o|m|a|t|i|q|u|e",
	u"|N|o|m|b|r|e |d|e |P|A |p|o|u|r |r|e|c|h|a|r|g|e|r",
	u"|N|o|m|b|r|e |d|e |P|A |p|o|u|r |r|e|c|h|a|r|g|e|r |m|a|n|u|e|l|l|e|m|e|n|t",
	u"",	// No longer used!
	u"|R|e|c|u|l| |t|o|t|a|l",
	u"|T|i|r |a|u|t|o|m|a|t|i|q|u|e |p|o|u|r |5 |P|A",
	u"",
};

STR16 szUDBGenWeaponsStatsExplanationsTooltipText[]=
{
	u"\n \nDétermine si des balles tirées par cette arme dévieront\nloin de l'impact d'origine.\n \nÉchelle : 0-100.\nValeur élevée recommandée.",
	u"\n \nDétermine la quantité moyenne de dégâts faits par\ndes balles tirées de cette arme, avant\n de tenir compte de l'armure et de la pénétration d'armure.\n \nValeur élevée recommandée.",
	u"\n \nDistance maximale (en cases) que vont parcourir les balles\ntirées par cette arme avant de redescendre vers le sol.\n \nValeur élevée recommandée.",
	u"\n \nDétermine la difficulté pour tenir cette arme au tir. Une difficulté de manipulation élevée réduit les chances de toucher en visant, mais particulièrement sans viser. Valeur faible recommandée.",
	u"\n \nCeci est le nombre de niveau de visée supplémentaire que\nvous pouvez ajouter en visant avec cette arme.\n \nRéduire le nombre de niveau de visée signifie que chaque\nniveau ajoute proportionnellement plus de précision au tir.\nPar conséquent, avoir peu de niveaux de visée vous\npermettra de garder une bonne précision avec une vitesse\nde mise en joue élevée !\n \nValeur faible recommandée.",
	u"\n \nUne valeur plus grande de *1.0, réduit proportionnellement\nles erreurs de visée à distance.\n \nN'oubliez pas qu'un trop gros zoom sur une cible\nproche vous pénalisera !\n \nLa valeur de 1.0 signifie qu'aucune lunette est installée.",
	u"\n \nRéduit proportionnellement les erreurs de visée à distance.\n \nCes effets ne sont valables qu'à une distance donnée,\net se dissipent ou disparaissent\nà une longue distance.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette propriété est en vigueur, l'arme\nne produit pas d'éclair lors du tir.\n \nLes ennemis ne seront plus en mesure de vous repérer\nà cause de la flamme (mais ils\npourront toujours vous entendre !).",
	u"\n \nDistance (en cases) de l'intensité sonore que fait votre arme\nlorsque vous tirez avec.\n \nLes ennemis placés en deçà de cette distance entendront\nvotre tir.\n \nValeur faible recommandée.",
	u"\n \nDétermine la vitesse de déterioration de cette arme\nà l'usage.\n \nValeur élevée recommandée.",
	u"\n \nDétermine la difficulté de réparation de cette arme.\n \nValeur élevée recommandée.",
	u"\n \nPortée minimum où la lunette de visée fournit un bonus de visée.",
	u"\n \nFacteur de chance de toucher accordé par un laser.",	
	u"\n \nLe nombre de PA requis pour mettre en joue.\n \nQuand cette arme est prête, vous pouvez tirez plusieurs fois\nsans avoir de coût supplémentaire.\n \nAnnule automatiquement cette opération, si vous faîtes des\nactions autre que pivoter ou tirer.\n \nValeur faible recommandée.",
	u"\n \nLe nombre de PA requis pour effectuer\nune attaque simple avec cette arme.\n \nPour les fusils, c'est le coût pour un tir\nsimple sans niveau de visée.\n \nSi cette icône est grisée, les tirs simples\nne sont pas possible.\n \nValeur faible recommandée.",
	u"\n \nLe nombre de PA requis pour tirer une Rafale.\n \nle nombre de balles tirées pour chaque rafale est\ndéterminé par l'arme elle-même, et indiqué\npar le nombre de balles sur cette icône.\n \nSi cette icône est grisée, le mode rafale\nn'est pas possible avec cette arme.\n \nValeur faible recommandée.",
	u"\n \nLe nombre de PA requis pour tirer en Automatique.\n \nSi vous voulez tirez plus de balles,\ncela coûtera plus de PA.\n \nSi cette icône est grisée, le mode Auto\nn'est pas possible avec cette arme.\n \nValeur faible recommandée.",
	u"\n \nLe nombre de PA requis pour recharger cette arme.\n \nValeur faible recommandée.",
	u"\n \nLe nombre de PA requis pour recharger cette arme\nentre chaque tir.\n \nValeur faible recommandée.",
	u"",	// No longer used!
	u"\n \nLa distance totale de la bouche de cette arme qui se\ndéplacera entre chaque balle en rafale ou en\nautomatique, si aucune force inverse n'est appliquée.\n \nValeur faible recommandée.", // HEADROCK HAM 5: Altered to reflect unified number.
	u"\n \nIndique le nombre de balles qui seront ajoutées\nau mode auto tous les 5 PA que vous dépensez.\n \nValeur élevée recommandée.",
	u"\n \nDétermine la difficulté à réparer une arme\net qui peut la réparer complètement.\n \nVert = N'importe qui peut la réparer.\n \nJaune = Seuls des PNJ spécialisés peuvent la\nréparer au-delà du seuil de réparation.\n \nRouge = L'arme ne peut pas être réparée.\n \nValeur élevée recommandée.",
};

STR16 szUDBGenArmorStatsTooltipText[]=
{
	u"|V|a|l|e|u|r |d|e |p|r|o|t|e|c|t|i|o|n",
	u"|C|o|u|v|e|r|t|u|r|e",
	u"|T|a|u|x |d|e |d|é|g|r|a|d|a|t|i|o|n",
	u"|F|a|c|i|l|i|t|é |d|e |r|é|p|a|r|a|t|i|o|n",
};

STR16 szUDBGenArmorStatsExplanationsTooltipText[]=
{
	u"\n \nCette propriété d'armure définit de combien elle\nabsorbe les dégâts de chaque attaque.\n \nN'oubliez pas que les attaques perforantes et\ndivers facteurs aléatoires peuvent altérer\nla réduction final des dégâts.\n \nValeur élevée recommandée.",
	u"\n \nDétermine la protection de l'armure\nsur votre corps.\n \nSi la protection est inférieure à 100%, les attaques\nont une certaine chance de passer à travers l'armure\nen causant un maximum de dégâts.\n \nValeur élevée recommandée.",
	u"\n \nIndique à quelle vitesse les conditions de l'armure\nvont chuter et qui est proportionnelle aux\ndégâts subis.\n \nValeur faible recommandée.",
	u"\n \nIndique la difficulté de réparation de cette\narmure et qui peut la réparer entièrement.\n \nVert = Tout le monde peut la réparer.\n \nJaune = Seuls les techniciens et certains PNJ\npeuvent la réparer au-delà du seuil de réparation.\n \nRouge = Cet objet ne peut pas être réparé.\n \nValeur élevée recommandée.",
	u"\n \nIndique la difficulté de réparation de cette\narmure et qui peut la réparer entièrement.\n \nVert = Tout le monde peut la réparer.\n \nJaune = Seuls certains PNJ peuvent la réparer\nau-delà du seuil de réparation.\n \nRouge = Cet objet ne peut pas être réparé.\n \nValeur élevée recommandée.",
};

STR16 szUDBGenAmmoStatsTooltipText[]=
{
	u"|T|a|u|x |d|e |p|é|n|é|t|r|a|t|i|o|n",
	u"|É|c|r|a|s|e|m|e|n|t |d|e |l|a |b|a|l|l|e",
	u"|E|x|p|l|o|s|i|o|n |a|v|a|n|t |i|m|p|a|c|t",
	u"|T|e|m|p|é|r|a|t|u|r|e |d|u |t|i|r",
	u"|T|a|u|x |d|'|e|m|p|o|i|s|o|n|n|e|m|e|n|t",
	u"|E|n|c|r|a|s|s|e|m|e|n|t",
};

STR16 szUDBGenAmmoStatsExplanationsTooltipText[]=
{
	u"\n \nCeci est la capacité de la balle à pénétrer\nl'armure de la cible.\n \nAvec une valeur supérieure à 1.0, la balle réduiera fortement\nla valeur de protection de l'armure touchée.\n \nValeur élevée recommandée.",
	u"\n \nDétermine le potentiel de la balle à faire des dégâts\nsur le corps après avoir traversée l'armure.\n \nAvec une valeur supérieure à 1.0, la balle fera de lourds dégâts\naprès pénétration\nAvec une valeur inférieure à 1.0, la balle fera des dégâts moindre\naprès pénétration.\n \nValeur élevée recommandée.",
	u"\n \nMultiplicateur de potentiel de dégâts juste avant\nl'impact de la balle.\n \nAvec une valeur supérieure à 1.0, la balle fera de lourds dégâts.\nUne valeur inférieure à 1.0 fera des dégâts moindre.\n \nValeur élevée recommandée.",
	u"\n \nTempérature additionnelle générée par ces munitions.\n \nValeur faible recommandée",
	u"\n \nDétermine le pourcentage de dégâts d'une balle empoisonnée.\n \nValeur élevée recommandée.",
	u"\n \nEncrassement additionnel généré par ces munitions.\n \nValeur faible recommandée",
};

STR16 szUDBGenExplosiveStatsTooltipText[]=
{
	u"|D|é|g|â|t|s",
	u"|D|é|g|â|t|s |é|t|o|u|r|d|i|s|s|a|n|t",
	u"|E|x|p|l|o|s|i|o|n |à |l|'|i|m|p|a|c|t",		// HEADROCK HAM 5
	u"|R|a|y|o|n |d|'|e|x|p|l|o|s|i|o|n",
	u"|R|a|y|o|n |d|'|e|x|p|l|o|s|i|o|n |é|t|o|u|r|d|i|s|a|n|t|e",
	u"|R|a|y|o|n |d|'|e|x|p|l|o|s|i|o|n |s|o|n|o|r|e",
	u"|D|é|b|u|t |r|a|y|o|n |g|a|z |l|a|c|r|y|m|o|g|è|n|e",
	u"|D|é|b|u|t |r|a|y|o|n |g|a|z |m|o|u|t|a|r|d|e",
	u"|D|é|b|u|t |r|a|y|o|n |f|l|a|s|h |l|u|m|i|n|e|u|x",
	u"|D|é|b|u|t |r|a|y|o|n |f|u|m|é|e",
	u"|D|é|b|u|t |r|a|y|o|n |i|n|c|e|n|d|i|e",
	u"|F|i|n |r|a|y|o|n |g|a|z |l|a|c|r|y|m|o|g|è|n|e",
	u"|F|i|n |r|a|y|o|n |g|a|z |m|o|u|t|a|r|d|e",
	u"|F|i|n |r|a|y|o|n |f|l|a|s|h |l|u|m|i|n|e|u|x",
	u"|F|i|n |r|a|y|o|n |f|u|m|é|e",
	u"|F|i|n |r|a|y|o|n |i|n|c|e|n|d|i|e",
	u"|D|u|r|é|e |d|e |l|'|e|f|f|e|t",
	// HEADROCK HAM 5: Fragmentation
	u"|N|o|m|b|r|e |d|e |s|h|r|a|p|n|e|l|s",
	u"|D|é|g|â|t|s |p|a|r |s|h|r|a|p|n|e|l",
	u"|P|o|r|t|é|e |d|e|s |s|h|r|a|p|n|e|l|s",
	// HEADROCK HAM 5: End Fragmentations
	u"|I|n|t|e|n|s|i|t|é |s|o|n|o|r|e",
	u"|V|o|l|a|t|i|l|i|t|é",
	u"|F|a|c|i|l|i|t|é |d|e |r|é|p|a|r|a|t|i|o|n",
};

STR16 szUDBGenExplosiveStatsExplanationsTooltipText[]=
{
	u"\n \nLa quantité de dégâts causés par cet explosif.\n \nNotez que les explosifs de type \"explosion\" livrent des dégâts\nseulement une fois (quand ils explosent), tandis que les\nexplosifs à effets prolongés livrent cette quantité de dégâts\nà chaque tour jusqu'à ce que l'effet se dissipe.\n \nValeur élevée recommandée.",
	u"\n \nLa quantité de dégâts non mortels (étourdissant) causés\npar cet explosif.\n \nNotez que les explosifs de type \"explosion\" livrent des\ndégâts seulement une fois (quand ils explosent), tandis\nque les explosifs à effets prolongés livrent cette\nquantité de dégâts d'étourdissement à chaque tour jusqu'à\nce que l'effet se dissipe.\n \nValeur élevée recommandée.",
	u"\n \nCet explosif ne rebondit pas. Il explose dès qu'il touche un obstacle.",	// HEADROCK HAM 5
	u"\n \nRayon de l'explosion causé par cet objet.\n \nPlus les ennemis seront loin du centre de l'explosion\nmoins ils subiront de dégâts.\n \nValeur élevée recommandée.",
	u"\n \nRayon de l'onde de choc causé par cet objet.\n \nPlus les ennemis seront loin du centre de l'explosion\nmoins ils subiront de dégâts.\n \nValeur élevée recommandée.",
	u"\n \nDistance du parcours du bruit causé par ce piège.\n Les ennemis placés en deçà de cette distance entendront\n votre piège et sonneront l'alerte.\n \nValeur faible recommandée.",
	u"\n \nRayon de départ libéré par la lacrymogène.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour,\nà moins qu'ils portent un masque à gaz.\n \nÀ noter également la fin du rayon et la durée de\nl'effet (afficher ci-dessous).\n \nValeur élevée recommandée.",
	u"\n \nRayon de départ libéré par le gaz moutarde.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour,\nà moins qu'ils portent un masque à gaz.\n \nÀ noter également la fin du rayon et la durée de\nl'effet (afficher ci-dessous).\n \nValeur élevée recommandée.",
	u"\n \nRayon de départ émis par le flash lumineux.\n \nLes cases autours du centre de l'effet deviendront très\nlumineuses, quand celles autours ne seront que\nlégèrement plus lumineuse que la normale.\n \nÀ noter également la fin du rayon et la durée de\nl'effet (afficher ci-dessous).\n \nÀ noter aussi que contrairement aux autres explosifs qui\nont une durée d'effet, le flash lumineux faiblit\nau cours du temps, avant de disparaître.\n \nValeur élevée recommandée.",
	u"\n \nRayon de départ libéré par la fumée.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour,\nà moins qu'ils portent un masque à gaz. plus important,\nquiconque se trouvant à l'intérieur de la fumée aura des difficultés à se repérer,\net perdra aussi sa visibilité.\n \nÀ noter également la fin du rayon et la durée de\nl'effet (afficher ci-dessous).\n \nValeur élevée recommandée.",
	u"\n \nRayon de départ causés par les flammes.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour.\n \nÀ noter également la fin du rayon et la durée de\nl'effet (afficher ci-dessous).\n \nValeur élevée recommandée.",
	u"\n \nRayon de fin libéré par la lacrymogène avant\nqu'il ne se dissipe.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour,\nà moins qu'ils portent un masque à gaz.\n \nÀ noter également le début du rayon et la durée de\nl'effet.\n \nValeur élevée recommandée.",
	u"\n \nRayon de fin libéré par le gaz moutarde avant\nqu'il ne se dissipe.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour,\nà moins qu'ils portent un masque à gaz.\n \nÀ noter également le début du rayon et la durée de\nl'effet.\n \nValeur élevée recommandée.",
	u"\n \nRayon de fin émis par le flash lumineux.\n \nLes cases autours du centre de l'effet deviendront très\nlumineuses, quand celles autours ne seront que\nlégèrement plus lumineuse que la normale.\n \nÀ noter également la fin du rayon et la durée de\nl'effet.\n \nÀ noter aussi que contrairement aux autres explosifs qui\nont une durée d'effet, le flash lumineux faiblit\nau cours du temps, avant de disparaître.\n \nValeur élevée recommandée.",
	u"\n \nRayon de fin libéré par la fumée.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour,\nà moins qu'ils portent un masque à gaz. plus important,\nquiconque se trouvant à l'intérieur de la fumée aura des difficultés à se repérer,\net perdra aussi sa visibilité.\n \nÀ noter également la fin du rayon et la durée de\nl'effet.\n \nValeur élevée recommandée.",
	u"\n \nRayon de départ causés par les flammes.\n \nLes ennemis placés en deçà de cette distance subiront\ndes dégâts et des étourdissements à chaque tour.\n \nÀ noter également la fin du rayon et la durée de\nl'effet.\n \nValeur élevée recommandée.",
	u"\n \nDurée des effets de l'explosion.\n \nChaque tour, le rayon s'aggrandit d'une case dans\n toutes les directions, avant d'atteindre\nla valeur de fin de rayon indiquée.\n \nQuand la durée a été atteinte, les effets se\ndissipent complètement.\n \nÀ noter aussi que contrairement aux autres explosifs qui\nont une durée d'effet, le flash lumineux faiblit\nau cours du temps, avant de disparaître.\n \nValeur élevée recommandée.",
	// HEADROCK HAM 5: Fragmentation
	u"\n \nC'est le nombre de shrapnels qui seront\néjectés lors de l'explosion.\n \nLes shrapnels sont comme des balles et\ntoucheront toutes les personnes qui\nsont assez proche de l'explosion.\n \nValeur élevée recommandée.",
	u"\n \nLe potentiel des dégâts causés par chaque shrapnel.\n \nValeur élevée recommandée.",
	u"\n \nC'est la portée moyenne des shrapnels. Ils peuvent\ncouvrir plus ou moins loin de cette distance.\n \nValeur élevée recommandée.",
	// HEADROCK HAM 5: End Fragmentations
	u"\n \nDistance (en cases) en deçà de laquelle chaque\nsoldat et mercenaire peuvent entendre l'explosion.\n \nLes ennemis qui entendent cette explosion peuvent alerter de\nvotre présence.\n \nValeur faible recommandée.",
	u"\n \nCette valeur représente la chance (sur 100) que cette\nexplosif explose spontanément chaque fois qu'il est endommagé\n(Par exemple, quand il y a d'autres explosions à proximité).\n \nTransporter des explosifs hautement volatiles en combat\nest donc extrêmement risqué et devrait être évitée.\n \nÉchelle : 0-100.\nValeur faible recommandée.",
	u"\n \nDétermine la difficulté à réparer complètement un explosif.\n \nVert = N'importe qui peut le réparer.\n \nRouge = Il ne peut pas être réparé.\n \nValeur élevée recommandée.",
};

STR16 szUDBGenCommonStatsTooltipText[]=
{
	u"|F|a|c|i|l|i|t|é |d|e |r|é|p|a|r|a|t|i|o|n",
};

STR16 szUDBGenCommonStatsExplanationsTooltipText[]=
{
	u"\n \nDétermine la difficulté à réparer complètement un objet.\n \nVert = N'importe qui peut le réparer.\n \nRouge = Il ne peut pas être réparé.\n \nValeur élevée recommandée.",
};

STR16 szUDBGenSecondaryStatsTooltipText[]=
{
	u"|B|a|l|l|e|s |t|r|a|ç|a|n|t|e|s",
	u"|M|u|n|i|t|i|o|n|s |a|n|t|i|-|c|h|a|r",
	u"|I|g|n|o|r|e |l|'|a|r|m|u|r|e",
	u"|M|u|n|i|t|i|o|n|s |a|c|i|d|e|s",
	u"|M|u|n|i|t|i|o|n|s |c|a|s|s|a|n|t |s|e|r|r|u|r|e",
	u"|R|é|s|i|s|t|a|n|t |a|u|x |e|x|p|l|o|s|i|f|s",
	u"|É|t|a|n|c|h|é|i|t|é",
	u"|É|l|e|c|t|r|o|n|i|q|u|e",
	u"|M|a|s|q|u|e |à |g|a|z",
	u"|B|e|s|o|i|n |d|e |p|i|l|e|s",
	u"|P|e|u|t |c|r|o|c|h|e|t|e|r |l|e|s |s|e|r|r|u|r|e|s",
	u"|P|e|u|t |c|o|u|p|e|r |d|e|s |f|i|l|s",
	u"|P|e|u|t |c|a|s|s|e|r |l|e|s |v|e|r|r|o|u|s",
	u"|D|é|t|e|c|t|e|u|r |d|e |m|é|t|a|l",
	u"|D|é|c|l|e|n|c|h|e|u|r |à |d|i|s|t|a|n|c|e",
	u"|D|é|t|o|n|a|t|e|u|r |à |d|i|s|t|a|n|c|e",
	u"|M|i|n|u|t|e|r|i|e |d|e| |d|é|t|o|n|a|t|e|u|r",
	u"|C|o|n|t|i|e|n|t |d|e |l|'|e|s|s|e|n|c|e",
	u"|C|a|i|s|s|e |à |o|u|t|i|l|s",
	u"|O|p|t|i|q|u|e|s |t|h|e|r|m|i|q|u|e|s",
	u"|D|i|s|p|o|s|i|t|i|f |à |r|a|y|o|n|s |X",
	u"|C|o|n|t|i|e|n|t |d|e |l|'|e|a|u |p|o|t|a|b|l|e",
	u"|C|o|n|t|i|e|n|t |d|e |l|'|a|l|c|o|o|l",
	u"|T|r|o|u|s|s|e |d|e |1|e|r |s|o|i|n|s",
	u"|T|r|o|u|s|s|e |m|é|d|i|c|a|l|e",
	u"|B|o|m|b|e |p|o|u|r |s|e|r|r|u|r|e |d|e |p|o|r|t|e",
	u"|B|o|i|s|s|o|n",
	u"|R|e|p|a|s",
	u"|B|a|n|d|e|s |d|e |m|u|n|i|t|i|o|n|s",
	u"|H|a|r|n|a|i|s |à |m|u|n|i|t|i|o|n|s",
	u"|K|i|t |d|e |d|é|s|a|m|o|r|ç|a|g|e",
	u"|O|b|j|e|t |d|i|s|s|i|m|u|l|a|b|l|e",
	u"|N|e |p|e|u|t |ê|t|r|e |e|n|d|o|m|m|a|g|é",
	u"|F|a|i|t |e|n |m|é|t|a|l",
	u"|N|e |f|l|o|t|t|e |p|a|s",
	u"|À |d|e|u|x |m|a|i|n|s",
	u"|B|l|o|q|u|e |l|e |v|i|s|e|u|r",
	u"|A|n|t|i|-|M|a|t|e|r|i|a|l |A|m|m|o",	// TODO.Translate
	u"|F|a|c|e |P|r|o|t|e|c|t|i|o|n",
	u"|I|n|f|e|c|t|i|o|n |P|r|o|t|e|c|t|i|o|n",	// 39
};

STR16 szUDBGenSecondaryStatsExplanationsTooltipText[]=
{
	u"\n \nCes munitions, en mode Auto ou rafale, ont la propriété d'être\ndes des balles traçantes.\n \nLa lumière qu'apporte les balles traçantes lors d'une rafale\npermet d'avoir une meilleur précision et d'être ainsi plus\nmortel malgré le recul de l'arme.\n \nDe plus, ces balles créent un halo lumineux permettant de\nrévéler l'ennemi pendant la nuit. Cependant, elles révèlent\naussi la position du tireur à l'ennemi !\n \nLes balles traçantes désactive automatiquement le\ncache-flamme installé sur l'arme utilisé.",
	u"\n \nCes munitions peuvent faire des dégâts aux chars.\n \nLes munitions SANS cette propriété ne feront aucun dégât quel que\nsoit le char.\n \nMême avec cette propriété, n'oubliez pas que la plupart des armes\nne feront que peu de dégâts, donc n'en abusez pas.",
	u"\n \nCes munitions ignorent complètement l'armure.\n \nQuand vous tirez sur un ennemi avec une armure, cela sera comme s'il\nn'en avait pas, permettant ainsi de faire un maximum de dégâts !",
	u"\n \nLorsque cette munition frappe une cible avec une armure,\ncette dernière se dégradera très rapidement.\n \nCeci peut potentiellement retirer l'armure de la cible !",
	u"\n \nCette munition est exceptionnelle pour casser les serrures.\n \nTirez directement sur la serrure de la porte ou du\ncoffre pour faire de lourds dégâts sur le mécanisme.",
	u"\n \nCette armure est trois fois plus résistante contre les\nexplosifs que sa valeur indiquée.\n \nQuand une explosion heurte cette armure, la valeur de\nsa protection est considérée comme trois fois plus\nélevée que celle indiquée.",
	u"\n \nCet objet est imperméable à l'eau. Il ne recevra pas de\ndégâts causés par l'eau.\n \nLes objets SANS cette propriété vont progressivement se\ndétériorer, si la personne nage avec.",
	u"\n \nCet objet est de nature électronique et contient des\ncircuits complexes.\n \nLes objets électroniques sont intrinsèquement plus\ndifficiles à réparer, d'autant plus si vous n'avez pas\nles compétences nécessaires.",
	u"\n \nLorsque cet objet est porté sur le visage, il le protègera\nde tous les gaz nocifs.\n \nNotez que certains gaz sont corrosifs et pourrait bien\npénétrer à travers le masque...",
	u"\n \nCet objet requière des piles. Sans les piles, vous ne pouvez pas\nactiver ces principales caractéristiques.\n \nPour utiliser un jeu de piles, attachez-les à cette objet\ncomme si vous m'étiez une lunette de visée à votre arme.",
	u"\n \nCet objet peut être utilisé pour crocheter des portes\nou des containers verrouillés.\n \nLe crochetage est silencieux, mais nécessite des\ncompétences en mécanique. Il améliore\nla chance au crochetage de ", //JMich_SkillsModifiers: needs to be followed by a number",
	u"\n \nCet objet peut être utilisé pour couper les clôtures de fil.\n \nCela autorise le mercenaire a passé à travers des zones\nsécurisées, pour éventuellement surprendre l'ennemi !",
	u"\n \nCet objet peut être utilisé pour forcer des portes\nou des coffres verrouillés.\n \nForcer des serrures, requière une grande force,\ngénère beaucoup de bruits et peut facilement\nvous épuisez. Cependant, c'est une bonne façon\nd'ouvrir une serrure sans avoir des talents en\nmécanique ou des outils adéquates. Il améliore\nvotre chance de ", //JMich_SkillsModifiers: needs to be followed by a number
	u"\n \nCet objet peut être utilisé pour détecter des objets métalliques\nenfouis sous terre.\n \nNaturellement, sa fonction première est de détecter les mines\nsans que vous ayez les compétences nécessaires pour les repérer\nà l'œil nu.\n \nPeut-être trouverez-vous certains trésors cachés...",
	u"\n \nCet objet peut être utilisé pour faire exploser une bombe\nqui aura été amorcée par un détonateur.\n \nPlantez la bombe en 1er, puis utilisez votre déclencheur\nà distance pour l'activer quand c'est le bon moment.",
	u"\n \nQuand il est attaché à un dispositif explosif et positionné\ndans le bon sens, ce détonateur peut être déclenché par un\ndétonateur (séparé) à distance.\n \nLes détonateurs à distance sont excellents pour faire des\npièges, car ils se déclenchent quand vous le souhaitez.\n \nDe plus, vous avez tout le temps pour déguerpir !",
	u"\n \nQuand il est attaché à un dispositif explosif et positionné\ndans le bon sens, ce détonateur va lancer un compte à\nrebours défini et explosera quand le temps sera écoulé.\n \nCes détonateurs avec minuterie sont pas chers et faciles à\ninstaller, mais vous aurez besoin de temps pour pouvoir\ndéguerpir de là !",
	u"\n \nCet objet contient de l'essence.\n \nIl pourrait arriver à point nommé, si vous aviez besoin\nde remplir un réservoir d'essence...",
	u"\n \nCet objet contient divers outils qui peuvent être utilisés\npour réparer d'autres objets.\n \nUne caisse à outils est toujours nécessaire lorsque vous\nêtes en mission de réparation. Il améliore\nl'efficacité en réparation de ", //JMich_SkillsModifiers: need to be followed by a number
	u"\n \nQuand équipé sur le visage, cet objet donne la capacité de\nrepérer les ennemis à travers les murs, grâce à leur\nsignature thermique.",
	u"\n \nCe merveilleux dispositif peut être utilisé pour repérer\nles ennemis en utilisant les rayons X.\n \nCela révélera tous les ennemis à une certaine distance\npour une courte période de temps.\n \nGardez cela loin de vos organes reproductifs !",
	u"\n \nCet objet contient de l'eau potable bien fraiche.\nÀ boire lorsque vous êtes assoiffé.",
	u"\n \nCet objet contient du digestif, gnôle, eau-de-vie, liqueur,\nqu'importe comment vous appelez cela.\n \nÀ prendre avec modération. Boire ou conduire !\nPeut causer une cirrhose du foie.",
	u"\n \nIl s'agit d'un kit médical basic, contenant les ustensiles\nrequis pour faire une intervention médicale basic.\n \nIl peut être utilisé pour soigner un mercenaire blessé et\nempêcher le saignement.\n \nPour une guérison optimale, utilisez une véritable trousse\nde soins et/ou beaucoup de repos.",
	u"\n \nIl s'agit d'un kit médical complet, qui peut être utilisé\npour une opération chirurgicale ou autre cas sérieux.\n \nUne trousse de soins est toujours nécessaire lorsque vous\nêtes en mission de docteur.",
	u"\n \nCet objet peut être utilisé pour faire sauter les portes\nou coffres verrouillés.\n \nDes compétences en explosion sont nécessaires pour éviter\nune explosion prématurée.\n \nExploser les serrures, est relativement facile et rapide\nà faire. Cependant, c'est très bruyant et dangereux pour\nla plupart des mercenaires.",
	u"\n \nCette boisson étanchera votre soif\nsi vous la buvez.",
	u"\n \nCeci vous nourrira\nsi vous l'ingurgitez.",
	u"\n \nVous alimenterez une mitrailleuse\navec ces bandes de munitions.",
	u"\n \nVous nourrirez une mitrailleuse\navec ces munitions stockées dans\nce harnais.",
	u"\n \nCet objet améliore votre chance de désamorçage de ",
	u"\n \nCet objet est dissimulable,\ny compris ses accessoires.",
	u"\n \nCet objet ne peut pas être endommagé.",
	u"\n \nCet objet est en métal.\nIl prend moins de dégâts que les autres.",
	u"\n \nCet objet coule dans l'eau.",
	u"\n \nCet objet exige les deux mains pour être utilisé.",
	u"\n \nCet Objet bloquera votre viseur\nde ce fait vous ne pouvez pas l'utiliser.",
	u"\n \nThis ammo can destroy light walls\nand various other objects.",	// TODO.Translate
	u"\n \nIf worn on your face, this will lower\nthe chance to be infected by other people.",
	u"\n \nIf kept in your inventory, this will\nlower\nthe chance to be infected by other people.",
};

STR16 szUDBAdvStatsTooltipText[]=
{
	u"|F|a|c|t|e|u|r |d|e |p|r|é|c|i|s|i|o|n",
	u"|F|a|c|t|e|u|r |n|e|t |d|e |p|r|é|c|i|s|i|o|n |s|u|r |t|o|u|t |t|i|r",
	u"|F|a|c|t|e|u|r |e|n |p|o|u|r|c|e|n|t|a|g|e |s|u|r |t|o|u|t |t|i|r",
	u"|F|a|c|t|e|u|r |n|e|t |s|u|r |l|a |v|i|s|é|e",
	u"|F|a|c|t|e|u|r |p|o|u|r|c|e|n|t|a|g|e |d|e |v|i|s|é|e",
	u"|F|a|c|t|e|u|r |n|i|v|e|a|u |d|e |v|i|s|é|e |a|u|t|o|r|i|s|é|e",
	u"|F|a|c|t|e|u|r |d|e |p|r|é|c|i|s|i|o|n |m|a|x|i|m|a|l|e",
	u"|F|a|c|t|e|u|r |d|e |p|r|i|s|e |e|n |m|a|i|n |d|e |l|'|a|r|m|e",
	u"|F|a|c|t|e|u|r |c|o|m|p|e|n|s|a|t|i|o|n |d|e |c|h|u|t|e",
	u"|F|a|c|t|e|u|r |p|o|u|r|s|u|i|t|e |c|i|b|l|e",
	u"|F|a|c|t|e|u|r |d|e |d|é|g|â|t|s",
	u"|F|a|c|t|e|u|r |d|e |d|é|g|â|t|s |d|e |m|ê|l|é|e",
	u"|F|a|c|t|e|u|r |d|e |d|i|s|t|a|n|c|e",
	u"|F|a|c|t|e|u|r |a|g|g|r|a|n|d|i|s|e|m|e|n|t |d|e |l|a |p|o|r|t|é|e",
	u"|F|a|c|t|e|u|r |d|e |p|r|o|j|e|c|t|i|o|n",
	u"|F|a|c|t|e|u|r |d|e |r|e|c|u|l |h|o|r|i|z|o|n|t|a|l",
	u"|F|a|c|t|e|u|r |d|e |r|e|c|u|l |v|e|r|t|i|c|a|l",
	u"|F|a|c|t|e|u|r |d|e |c|o|n|t|r|e|-|f|o|r|c|e |m|a|x|i|m|u|m",
	u"|F|a|c|t|e|u|r |d|e |p|r|é|c|i|s|i|o|n |d|e |c|o|n|t|r|e|-|f|o|r|c|e",
	u"|F|a|c|t|e|u|r |d|e |f|r|é|q|u|e|n|c|e |d|e |c|o|n|t|r|e|-|f|o|r|c|e",
	u"|F|a|c|t|e|u|r |d|e |P|A |t|o|t|a|l",
	u"|F|a|c|t|e|u|r |d|e |P|A |m|i|s|e |e|n |j|o|u|e",
	u"|F|a|c|t|e|u|r |d|e |P|A |e|n |a|t|t|a|q|u|e |s|i|m|p|l|e",
	u"|F|a|c|t|e|u|r |d|e |P|A |e|n |r|a|f|a|l|e",
	u"|F|a|c|t|e|u|r |d|e |P|A |e|n |a|u|t|o",
	u"|F|a|c|t|e|u|r |d|e |P|A |p|o|u|r |r|e|c|h|a|r|g|e|r",
	u"|F|a|c|t|e|u|r |t|a|i|l|l|e |m|u|n|i|t|i|o|n",
	u"|F|a|c|t|e|u|r |t|a|i|l|l|e |r|a|f|a|l|e",
	u"|C|a|c|h|e|-|f|l|a|m|m|e",
	u"|F|a|c|t|e|u|r |i|n|t|e|n|s|i|t|é |s|o|n|o|r|e",
	u"|F|a|c|t|e|u|r |t|a|i|l|l|e |o|b|j|e|t",
	u"|F|a|c|t|e|u|r |d|e |f|i|a|b|i|l|i|t|é",
	u"|C|a|m|o|u|f|l|a|g|e |f|o|r|ê|t",
	u"|C|a|m|o|u|f|l|a|g|e |u|r|b|a|i|n ",
	u"|C|a|m|o|u|f|l|a|g|e |d|é|s|e|r|t",
	u"|C|a|m|o|u|f|l|a|g|e |n|e|i|g|e",
	u"|F|a|c|t|e|u|r |d|e |d|i|s|c|r|é|t|i|o|n",
	u"|F|a|c|t|e|u|r |d|i|s|t|a|n|c|e |a|u|d|i|t|i|v|e",
	u"|F|a|c|t|e|u|r |v|i|s|i|o|n |g|é|n|é|r|a|l|e",
	u"|F|a|c|t|e|u|r |v|i|s|i|o|n |n|o|c|t|u|r|n|e",
	u"|F|a|c|t|e|u|r |v|i|s|i|o|n |d|e |j|o|u|r",
	u"|F|a|c|t|e|u|r |v|i|s|i|o|n |l|u|m|i|è|r|e |i|n|t|e|n|s|e",
	u"|F|a|c|t|e|u|r |v|i|s|i|o|n |s|o|u|s|-|s|o|l",
	u"|V|i|s|i|o|n |e|n |t|u|n|n|e|l ",
	u"|C|o|n|t|r|e|-|f|o|r|c|e |m|a|x|i|m|u|m",
	u"|F|r|é|q|u|e|n|c|e |C|o|n|t|r|e|-|f|o|r|c|e",
	u"|B|o|n|u|s |c|h|a|n|c|e |d|e |t|o|u|c|h|e|r",
	u"|B|o|n|u|s |d|e |v|i|s|é|e",
	u"|T|e|m|p|é|r|a|t|u|r|e |t|i|r |u|n|i|q|u|e",
	u"|T|a|u|x |d|e |R|e|f|r|o|i|d|i|s|s|e|m|e|n|t",
	u"|S|e|u|i|l |d|'|e|n|r|a|y|e|m|e|n|t",
	u"|S|e|u|i|l |d|é|t|é|r|i|o|r|a|t|i|o|n",
	u"|F|a|c|t|e|u|r |d|e |t|e|m|p|é|r|a|t|u|r|e",
	u"|F|a|c|t|e|u|r |d|e |r|e|f|r|o|i|d|i|s|s|e|m|e|n|t",
	u"|F|a|c|t|e|u|r |d|u |S|e|u|i|l |d|'|e|n|r|a|y|e|m|e|n|t",
	u"|F|a|c|t|e|u|r |d|u |S|e|u|i|l |d|é|t|é|r|i|o|r|a|t|i|o|n",
	u"|T|a|u|x |d|e |p|o|i|s|o|n",
	u"|F|a|c|t|e|u|r |d|'|e|n|c|r|a|s|s|e|m|e|n|t",
	u"|F|a|c|t|e|u|r |d|e |P|o|i|s|o|n",
	u"|V|a|l|e|u|r |d|'|A|l|i|m|e|n|t|a|t|i|o|n",
	u"|V|a|l|e|u|r |d|'|H|y|d|r|a|t|a|t|i|o|n",
	u"|T|a|i|l|l|e |d|e|s |Po|r|t|i|o|n|s",
	u"|F|a|c|t|e|u|r |d|e |M|o|r|a|l",
	u"|F|a|c|t|e|u|r |d|e |P|é|r|e|m|p|t|i|o|n",
	u"|P|o|r|t|é|e |O|p|t|i|m|a|l|e |d|u |L|a|s|e|r",
	u"|F|a|c|t|e|u|r |d|u |R|e|c|u|l |P|o|u|r |c|e|n|t",	// 65	
};

// Alternate tooltip text for weapon Advanced Stats. Just different wording, nothing spectacular.
STR16 szUDBAdvStatsExplanationsTooltipText[]=
{
	u"\n \nLorsque attaché à une arme de distance, cet objet modifie la\nvaleur de sa précision.\n \nLe gain en précision permet à l'arme de pouvoir toucher une\ncible à des distances plus élevées et plus souvent.\n \nÉchelle : -100 à +100.\nValeur élevée recommandée.",
	u"\n \nCet objet modifie la précision du tireur pour n'importe quel tir avec\nune arme de distance de la valeur suivante.\n \nÉchelle : -100 à +100.\nValeur élevée recommandée.",
	u"\n \nCet objet modifie la précision du tireur pour n'importe quel tir avec\nune arme de distance avec un pourcentage calculé à partir\nde sa précision initiale.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie le gain de précision, pris à chaque\nniveau de visée supplémentaire, de la valeur suivante.\n \nÉchelle : -100 à +100.\nValeur élevée recommandée.",
	u"\n \nCet objet modifie le gain de précision, pris à chaque\nniveau de visée, d'un pourcentage calculé à partir\nde sa précision initiale.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie le nombre de niveau de visée que cette arme\npeut avoir.\n \nRéduire le nombre de niveau de visée signifie que chaque\nniveau ajoute proportionnellement plus de précision au tir.\nPar conséquent, même les bas niveaux de visée vous\npermettrons de garder une bonne précision avec une vitesse\nélevée pour viser !\n \nValeur faible recommandée.",
	u"\n \nCet objet modifie la précision maximale du tireur équipé d'une\narme de distance, avec un pourcentage basé sur sa précision\ninitiale.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet modifie sa\ndifficulté de manipulation.\n \nUne meilleure prise en main permet une meilleure précision\nde l'arme, avec ou sans niveaux de visée supplémentaires.\n \nNotez que c'est basé sur le facteur de prise en main des\narmes, qui est plus élevé pour les fusils et armes lourdes\nque les pistolets et armes légères.\n \nValeur faible recommandée.",
	u"\n \nCet objet modifie la difficulté des tirs hors de la portée de l'arme.\n \nUne valeur élevée peut augmenter la portée maximale de l'arme de\nquelques cases.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie la difficulté de toucher une cible en mouvement\navec une arme de distance.\n \nUne valeur élevée peut vous aider à toucher une cible en\nmouvement, même à distance.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie la puissance d'impact de votre arme\nde la valeur suivante.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie la puissance d'impact de votre arme de mêlée\nde la valeur suivante.\n \nCeci s'applique uniquement aux armes de mêlée, tranchantes\nou contondantes.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nmodifie sa portée effective.\n \nLa portée maximale dicte essentiellement dans quelle mesure une balle\ntirée par l'arme peut voler avant de commencer à tomber\nbrusquement vers le sol.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nfournit un grossissement supplémentaire, réussissant des coups\nplus facilement que la normale.\n \nNotez qu'un facteur de grossissement trop élevé est préjudiciable\nquand la cible est plus PROCHE que la distance optimale.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nprojette un point sur la cible, rendant le tir plus facile.\n \nCette projection est seulement utile à une certaine distance,\nau-delà elle diminue puis éventuellement disparaît.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance ayant\ndes modes rafale ou auto, cet objet modifie\nle recul horizontal de l'arme par le\npourcentage suivant.\n \nRéduire le recul permet de garder plus facilement le canon\npointé sur la cible pendant la salve.\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme de distance ayant\ndes modes rafale ou auto, cet objet modifie\nle recul vertical de l'arme par le\npourcentage suivant.\n \nRéduire le recul permet de garder plus facilement le canon\npointé sur la cible pendant la salve.\n \nValeur faible recommandée.",
	u"\n \nCet objet modifie la capacité du tireur à faire\nface au recul durant une salve en mode rafale ou auto.\n \nUne valeur élevée permet d'aider le tireur à contrôler une arme\navec un fort recul, même s'il a peu de force.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie la capacité du tireur à compenser\nle recul durant une salve en mode rafale ou auto.\n \nUne valeur élevée permet de corriger le recul pour garder le canon\nsur la cible, même à longue distance, rendant ainsi la salve\nplus précise.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie la capacité du tireur à adapter\nà chaque fréquence l'effort de compensation du recul durant une\nsalve en mode rafale ou auto.\n \nUne fréquence élevée de compensation permet une salve très précise\net ainsi permettre des tirs en rafale et auto à très longues portées.\n \nValeur élevée recommandée.",
	u"\n \nCet objet modifie directement le nombre de PA\nque le mercenaire a durant chaque début de tour.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nmodifie le coût en PA pour mettre en joue.\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme, cet objet\nmodifie le coût en PA pour faire une attaque simple.\n \nNotez que pour les armes ayant un mode auto/rafale, le\ncoût est directement influencé par ce facteur !\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme de distance ayant\nun mode rafale, cet objet modifie le coût en PA d'un tir en rafale.\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme de distance ayant\nun mode auto, cet objet modifie le coût en PA d'un tir en auto.\n \nNotez que cela ne modifie pas le coût supplémentaire\npour ajouter des balles à la salve, mais seulement\nle coût initiale d'une salve.\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nmodifie le coût en PA pour recharger.\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nchange la taille des munitions qui peuvent être\nchargées dans l'arme.\n \nCette arme peut maintenant accepter des tailles plus ou moins grandes de munitions\nayant un même calibre.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nmodifie le nombre de balles tiré\npar cette arme en rafale.\n \nSi cette arme n'a pas de mode rafale et que la\nvaleur est positive, alors cet objet donnera à l'arme la possibilité\nde tirer en mode rafale.\n \nInversement, s'il y a un mode rafale\net une valeur négative, cela peut retirer le mode rafale.\n \nValeur élevée généralement recommandée. Gardez bien à l'esprit\nque le mode rafale est là pour conserver les munitions...",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nva cacher le flash du canon.\n \nCela permettra au tireur de ne pas se faire repérer\net de rester à couvert, s'il l'est.\nChose importante de nuit...",
	u"\n \nLorsque attaché à une arme, cet objet\nmodifie la distance à laquelle un tir sera entendu par les\nennemis et les mercenaires.\n \nSi ce facteur modifie l'intensité sonore de l'arme à 0\n, elle deviendra alors indétectable.\n \nValeur faible recommandée.",
	u"\n \nCet objet modifie la taille de n'importe quel objet\npouvant être attaché.\n \nLa taille est importante dans le nouveau système d'inventaire,\noù les poches n'acceptent qu'une taille et des formes spécifiques.\n \nAugmenter la taille d'un objet peut le rendre trop gros pour des poches.\n \nInversement, réduire sa taille peut permettre de l'insérer dans plus de poches\net les poches seront à même de contenir plus d'objets.\n \nValeur faible généralement recommandée.",
	u"\n \nLorsque attaché à une arme, cet objet modifie la valeur\nde fiabilité de l'arme.\n \nSi positive, l'état de l'arme se détériore moins\nrapidement au combat. Mais hors combat elle se détériore\nplus rapidement.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet\nmodifie le camouflage en zone forestière du porteur.\n \nPour avoir un facteur de camouflage efficace en forêt,\nvous devez être près d'arbres ou d'herbes hautes.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet\nmodifie le camouflage en zone urbaine du porteur.\n \nPour avoir un facteur de camouflage efficace en zone urbaine,\nvous devez être près des bâtîments.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet\nmodifie le camouflage en zone désertique du porteur.\n \nPour avoir un facteur de camouflage efficace en zone désertique,\nvous devez être près du sable ou d'une végétation désertique.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet\nmodifie le camouflage en zone enneigée du porteur.\n \nPour avoir un facteur de camouflage efficace en zone enneigée,\nvous devez être près de cases enneigées.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet\nmodifie la discrétion du porteur en rendant le mercenaire\nplus difficile à entendre lorsqu'il se déplace en mode discrétion.\n \nNotez que cela ne change en rien sur la visibilité du mercenaire,\nmais seulement la quantité de sons émis lors d'un déplacement en silence.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet\nmodifie l'audition du porteur du pourcentage suivant.\n \nUne valeur positive rend possible l'écoute de sons\nprovenant de longues distances.\n \nInversement, une valeur négative détériore l'audition du porteur.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet modifie\nla vision du porteur.\n \nModification de la vision dans toutes les conditions.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet modifie\nla vision du porteur.\n \nModification de la vision lorsqu'il y a peu de lumière ambiante.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet modifie\nla vision du porteur.\n \nModification de la vision lorsque l'intensité de la lumière\nest normale ou forte.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet modifie\nla vision du porteur.\n \nModification de la vision lorsque l'intensité de la lumière est très forte.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet modifie\nla vision du porteur.\n \nModification de la vision lorsque vous êtes dans un sous-sol sombre.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché ou porté à un autre objet, cet objet modifie\nle champ de vision du porteur.\n \nRéduisant le champ de vision de chaque côté.\n \nValeur faible recommandée.",
	u"\n \nHabilité du tireur à faire face au recul\nlors d'un tir en mode rafale ou auto.\n \nValeur élevée recommandée.",
	u"\n \nFréquence de recalcule du tireur pour ajuster la force\nqu'il doit mettre pour contrer le recul de l'arme, lors d'un tir\nen mode rafale ou auto.\n \nUne fréquence faible rend la salve plus précise en supposant que\nle tireur puisse surmonter le recul correctement.\n \nValeur faible recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nmodifie sa chance de toucher la cible (CDT).\n \nAugmenter son CDT permet de toucher plus souvent\nune cible, en supposant que le tireur a bien visé.\n \nValeur élevée recommandée.",
	u"\n \nLorsque attaché à une arme de distance, cet objet\nmodifie ses bonus de visée.\n \nAugmenter les bonus de visée, permet de toucher\nune cible à longue distance plus souvent, en supposant\nque le tireur a bien visé.\n \nValeur élevée recommandée.",
	u"\n \nUn tir augmente la température de l'arme de cette valeur.\nLes munitions et certains accessoires peuvent\ninfluer sur cette valeur.\n \nValeur faible recommandée.",
	u"\n \nÀ chaque tour, la température de l'arme diminue\nde cette valeur.\n \nValeur élevée recommandée.",
	u"\n \nSi la température d'une arme dépasse cette valeur,\nelle s'enrayera plus souvent.\n \nValeur élevée recommandée.",
	u"\n \nSi la température d'un objet dépasse cette valeur,\nil se détériorera plus facilement.\n \nValeur élevée recommandée.",
	u"\n \nLa température d'un tir,\nest augmentée par ce pourcentage.\n \nValeur faible recommandée.",
	u"\n \nLe facteur de refroidissement d'une arme,\nest augmenté par ce pourcentage.\n \nValeur élevée recommandée.",
	u"\n \nLe seuil d'enrayement d'une arme,\nest augmenté par ce pourcentage.\n \nValeur élevée recommandée.",
	u"\n \nLe seuil de détérioration d'une arme,\nest augmenté par ce pourcentage.\n \nValeur élevée recommandée.",
	u"\n \nIl s'agit du pourcentage des dégâts infligés\npar cet objet qui sera empoisonné.\n\nL'efficacité dépend de la résistance ou\nde l'absorption du poison par l'ennemi.",
	u"\n \nUn tir salit l'arme de cette valeur. Le type\ndes munitions et les accessoires peuvent\ninfluer sur cette valeur.\n \nValeur faible recommandée.",
	u"\n \nLorsque cet aliment est mangé, il provoque un empoisonnement.\n \nValeur faible recommandée.",
	u"\n \nValeur énergétique en kcal.\n \nValeur élevée recommandée.",
	u"\n \nQuantité d'eau en litres.\n \nValeur élevée recommandée.",
	u"\n \nLe pourcentage d'aliment consommé par utilisation.\n \nValeur faible recommandée.",
	u"\n \nLe moral est modifié de cette valeur.\n \nValeur élevée recommandée.",
	u"\n \nCet aliment pourrit au fil du temps.\nAu-dessus de 50 pour cent, il devient\nun poison. Il s'agit de la vitesse à\nlaquelle la moisissure est générée.\n \nValeur faible recommandée.",
	u"\n \nLorsqu'il est attaché à une arme qui a le mode\nrafale ou auto, cet objet modifie le recul de\nl'arme par le pourcentage indiqué. Réduire le\nrecul permet de mieux garder la bouche de l'arme\npointée sur la cible lors d'une rafale.\n \nValeur faible recommandée.",
};

STR16 szUDBAdvStatsExplanationsTooltipTextForWeapons[]=
{
	u"\n \nLa précision de cette arme a été modifiée\npar une munition, un accessoire ou un attribut inhérent à l'arme.\n \nAugmenter la précision permet de toucher une cible\nà longue distance plus souvent.\n \nÉchelle : -100 à +100.\nValeur élevée recommandée.",
	u"\n \nCette arme modifie la précision du tireur,\nde n'importe quel mode de tir, de la valeur suivante.\n \nÉchelle : -100 à +100.\nValeur élevée recommandée.",
	u"\n \nCette arme modifie la précision du tireur,\nde n'importe quel mode de tir, du pourcentage suivant.\nPourcentage basé sur la précision initiale du tireur.\n \nValeur élevée recommandée.",
	u"\n \nCette arme modifie la quantité de précision gagnée\nà chaque niveau de visée de la valeur suivante.\n \nÉchelle : -100 à +100.\nValeur élevée recommandée.",
	u"\n \nCette arme modifie la quantité de précision gagnée\nà chaque niveau de visée du pourcentage suivant.\nPourcentage basé sur la précision initiale du tireur.\n \nValeur élevée recommandée.",
	u"\n \nLe nombre de niveaux de visée supplémentaires permis par\ncette arme, a été modifié par une munition, un accessoire\n ou bien intégré dans les attributs.\nSi le nombre de niveaux de visée a baissé, c'est que l'arme est\nplus rapide à viser sans perdre en précision.\n \nInversement, si le nombre de visée a augmenté, l'arme sera\nplus lente à viser sans perdre en précision.\n \nValeur faible recommandée.",
	u"\n \nCette arme modifie la précision maximum du tireur\nbasé sur un pourcentage de la précision initiale maximale.\n \nValeur élevée recommandée.",
	u"\n \nLes accessoires ou les caractéristiques de l'arme modifient\nsa difficulté de prise en main.\n \nUne meilleure prise en main, l'arme sera plus précise\navec ou sans niveaux de visée supplémentaires.\n \nNotez que c'est basé sur le facteur de prise en main des armes,\nqui est plus élevé pour les fusils et armes lourdes que\nles pistolets et armes légères.\n \nValeur faible recommandée.",
	u"\n \nL'habilité de l'arme à compenser les tirs\nqui sont hors de portée est modifié par un\naccessoire ou les caractéristiques de l'arme.\n \nUne valeur élevée peut augmenter la portée maximale\nde l'arme de quelques cases.\n \nValeur élevée recommandée.",
	u"\n \nL'habilité de l'arme à toucher une cible en mouvement\nà distance a été modifiée par un accessoire ou\nun attribut inhérent à l'arme.\n \nUne valeur élevée peut vous aider à toucher\nune cible en mouvement, même à distance.\n \nValeur élevée recommandée.",
	u"\n \nLa puissance d'impact de votre arme a été modifiée\npar une munition, un accessoire ou attribut inhérent à l'arme.\n \nValeur élevée recommandée.",
	u"\n \nLa puissance d'impact de votre arme de mêlée a été modifiée\npar un accessoire ou attribut inhérent à l'arme.\n \nCeci s'applique uniquement aux armes de mêlée, tranchantes\nou contondantes.\n \nValeur élevée recommandée.",
	u"\n \nLa portée maximum de votre arme a été augmentée ou diminuée\ngrâce à une munition, un accessoire ou attribut inhérent à l'arme.\n \nLa portée maximale dicte essentiellement dans quelle mesure une balle\ntirée par l'arme peut voler avant de commencer à tomber\nbrusquement vers le sol.\n \nValeur élevée recommandée.",
	u"\n \nCette arme est équipée d'une visée optique,\nrendant les tirs à distance plus facile à réaliser.\n \nNotez qu'un facteur de grossissement trop élevée est préjudiciable\nquand la cible est plus PROCHE que la distance optimale.\n \nValeur élevée recommandée.",
	u"\n \nCette arme est équipée d'un système de projection\n(tel qu'un laser), qui projette un point sur la\ncible, rendant le tir plus facile.\n \nCette projection est seulement utile à une certaine distance\n, au-delà elle diminue puis éventuellement disparaît.\n \nValeur élevée recommandée.",
	u"\n \nLe recul horizontal de cette arme a été modifié\npar une munition, un accessoire ou un attribut inhérent à l'arme.\n \nAucun effet, si l'arme ne possède pas de mode auto et/ou rafale.\n \nRéduire le recul permet de garder plus facilement le canon\npointé sur la cible pendant la salve.\n \nValeur faible recommandée.",
	u"\n \nLe recul vertical de cette arme a été modifié\npar une munition, un accessoire ou un attribut inhérent à l'arme.\n \nAucun effet, si l'arme ne possède pas de mode auto et/ou rafale.\n \nRéduire le recul permet de garder plus facilement le canon\npointé sur la cible pendant la salve.\n \nValeur faible recommandée.",
	u"\n \nCette arme modifie la capacité du tireur à faire face\nau recul durant une salve en mode auto ou rafale,\ngrâce à une munition, un accessoire ou un attribut inhérent à l'arme.\n \nUne valeur élevée permet d'aider le tireur a contrôler une arme\navec un fort recul, même s'il a peu de force.\n \nValeur élevée recommandée.",
	u"\n \nCette arme modifie la capacité du tireur à compenser\nle recul durant une salve en mode auto ou rafale,\ngrâce à une munition, un accessoire ou un attribut inhérent à l'arme.\n \nUne valeur élevée permet de corriger le recul pour garder le canon\nsur la cible, même à longue distance,\nrendant ainsi la salve plus précise.\n \nValeur élevée recommandée.",
	u"\n \nCette arme modifie la capacité du tireur à adapter à chaque\nà chaque fréquence l'effort de compensation du recul durant\nune salve en mode auto ou rafale,\ngrâce à une munition, un accessoire ou un attribut inhérent à l'arme.\n \nUne fréquence élevée de compensation permet une salve très précise\net ainsi permettre des tirs en rafale et auto à très longues portées,\nen supposant que le tireur puisse couvrir le recul correctement.\n \nValeur élevée recommandée.",
	u"\n \nLorsque tenue en main, cette arme modifie la quantité de\nPA que le mercenaire a au début de chaque tour.\n \nValeur élevée recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nle nombre de PA pour mettre en joue avec cette arme, a été\nmodifié.\n \nValeur faible recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nle nombre de PA pour faire une attaque simple avec cette arme,\na été modifié.\n \nNotez que les modes auto et rafale de l'arme,\nont leur coût directement influencé par ce facteur.\n \nValeur faible recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nle nombre de PA pour faire une rafale avec cette arme,\na été modifié.\n \nValeur faible recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nle nombre de PA pour faire une salve en auto avec cette arme,\na été modifié.\n \nNotez que cela ne modifie pas le coût supplémentaire en PA\nlorsque vous ajoutez des balles à la salve, mais\nseulement son coût initial.\n \nValeur faible recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nle nombre de PA pour recharger cette arme,\na été modifié.\n \nValeur faible recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nla taille des munitions qui peuvent être chargées sur cette arme,\na été modifiée.\n \nCette arme peut maintenant accepter des tailles plus ou moins grandes de munitions\nayant un même calibre.\n \nValeur élevée recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nla quantité de balles tirées par cette arme en mode rafale,\na été modifiée.\n \nSi cette arme n'a pas de mode rafale et que la\nvaleur est positive, alors cet objet donnera à l'arme la possibilité\nde tirer en mode rafale.\n \nInversement, s'il y a un mode rafale\net une valeur négative, cela peut retirer le mode rafale.\n \nValeur élevée généralement recommandée. Gardez bien à l'esprit\nque le mode rafale est là pour conserver les munitions...",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\ncette arme ne produira pas de flash lors du tir.\n \nCela permettra au tireur de ne pas se faire repérer\net de rester à couvert, s'il l'est.\nChose importante de nuit...",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nle bruit généré par l'arme, a été modifié. La distance\nà laquelle les ennemis et mercenaires peuvent entendre votre tir, a changé.\n \nSi ce facteur de l'intensité sonore de l'arme a 0\n, elle deviendra alors indédectable.\n \nValeur faible recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nla catégorie de la taille de cette arme a changé.\n \nLa taille est importante dans le nouveau système d'inventaire,\noù les poches n'acceptent qu'une taille et des formes spécifiques.\n \nAugmenter la taille d'un objet peut le rendre trop gros pour des poches.\n \nInversement, réduire sa taille peut permettre de l'insérer dans plus de poches\net les poches seront à même de contenir plus d'objets.\n \nValeur faible généralement recommandée.",
	u"\n \nGrâce à une munition, un accessoire ou un attribut inhérent à l'arme,\nla fiabilité de cette arme a changé.\n \nSi positive, l'état de l'arme se détériore\nmoins rapidement, si utilisé en combat. Mais hors combat\nelle se détériore plus rapidement.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette arme est tenue à la main, elle modifie\nle camouflage en zone forestière du porteur.\n \nPour avoir un facteur de camouflage efficace en forêt,\nvous devez être près d'arbres ou d'herbes hautes.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette arme est tenue à la main, elle modifie\nle camouflage en zone urbaine du porteur.\n \nPour avoir un facteur de camouflage efficace en zone urbaine,\nvous devez être près de bâtîments.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette arme est tenue à la main, elle modifie\nle camouflage en zone désertique du porteur.\n \nPour avoir un facteur de camouflage efficace en zone désertique,\nvous devez être près du sable ou d'une végétation désertique.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette arme est tenue à la main, elle modifie\nle camouflage en zone enneigée du porteur.\n \nPour avoir un facteur de camouflage efficace en zone enneigée,\nvous devez être près de cases enneigés.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette arme est tenue à la main, elle modifie\nla discrétion du porteur en rendant le mercenaire\nplus difficile à entendre lorsqu'il se déplace en mode discrétion.\n \nNotez que cela ne change en rien sur la visibilité du mercenaire,\nmais seulement la quantité de sons émis lors d'un déplacement en silence.\n \nValeur élevée recommandée.",
	u"\n \nQuand cette arme est tenue à la main, elle modifie\nl'audition du porteur du pourcentage suivant.\n \nUne valeur positive rend possible l'écoute de sons\nprovenant de longues distances.\n \nInversement, une valeur négative détériore l'audition du porteur.\n \nValeur élevée recommandée.",
	u"\n \nLorsque cette arme est prête à tirer,\nelle modifie la vision du porteur du pourcentage suivant,\ngrâce à un accessoire ou un attribut inhérent à l'arme.\n \nModification de la vision dans toutes les conditions.\n \nValeur élevée recommandée.",
	u"\n \nLorsque cette arme est prête à tirer,\nelle modifie la vision du porteur du pourcentage suivant,\ngrâce à un accessoire ou un attribut inhérent à l'arme.\n \nModification de la vision de nuit lorsqu'il y a peu de lumière ambiante.\n \nValeur élevée recommandée.",
	u"\n \nLorsque cette arme est prête à tirer,\nelle modifie la vision du porteur du pourcentage suivant,\ngrâce à un accessoire ou un attribut inhérent à l'arme.\n \nModification de la vision de jour lorsque l'intensité de la lumière\nest normale ou forte.\n \nValeur élevée recommandée.",
	u"\n \nLorsque cette arme est prête à tirer,\nelle modifie la vision du porteur du pourcentage suivant,\ngrâce à un accessoire ou un attribut inhérent à l'arme.\n \nModification de la vision lorsque l'intensité de la lumière est très forte.\n \nValeur élevée recommandée.",
	u"\n \nLorsque cette arme est prête à tirer,\nelle modifie la vision du porteur du pourcentage suivant,\ngrâce à un accessoire ou un attribut inhérent à l'arme.\n \nModification de la vision lorsque vous êtes dans un sous-sol sombre.\n \nValeur élevée recommandée.",
	u"\n \nLorsque cette arme est prête à tirer,\nelle modifie le champ de vision du porteur.\n \nRéduisant le champ de vision de chaque côté.\n \nValeur faible recommandée.",
	u"\n \nHabilité du tireur à faire face au recul\nlors d'un tir en mode rafale ou auto.\n \nValeur élevée recommandée.",
	u"\n \nFréquence de recalcule du tireur pour ajuster la force\nqu'il doit mettre pour contrer le recul de l'arme, lors d'un tir\nen mode rafale ou auto.\n \nUne fréquence faible rend la salve plus précise en supposant que\nle tireur puisse surmonter le recul correctement.\n \nValeur faible recommandée.",
	u"\n \nLa chance de toucher la cible avec cette arme,\na été modifiée par une munition, un accessoire ou\nun attribut inhérent à l'arme.\n \nAugmenter la chance de toucher permet de toucher plus souvent\nune cible, en supposant que le tireur a bien visé.\n \nValeur élevée recommandée.",
	u"\n \nLes bonus de visée de cette arme, ont été modifiés\npar une munition, un accessoire ou un attribut inhérent à l'arme.\n \nAugmenter les bonus de visée, permet de toucher\nune cible à longue distance plus souvent, en supposant\nque le tireur a bien visé.\n \nValeur élevée recommandée.",
	u"\n \nUn tir augmente la température de l'arme de cette valeur.\nLes munitions peuvent influer sur cette valeur.\n \nValeur faible recommandée.",
	u"\n \nÀ chaque tour, la température de l'arme diminue\nde cette valeur.\nLes accessoires des armes peuvent influer\nsur cette valeur.\n \nValeur élevée recommandée.",
	u"\n \nSi la température d'une arme dépasse cette valeur,\nelle s'enrayera plus souvent.",
	u"\n \nSi la température d'une arme dépasse cette valeur,\nelle se détériorera plus facilement.",
	u"\n \nLa force de recul de cette arme est modifiée par cette\nvaleur en pourcentage par ses munitions, ses objets attachés\nou ses caractéristiques. N'a aucun effet si l'arme n'a pas\nde mode rafale ni de mode automatique. Réduire le recul\npermet de mieux garder la bouche de l'arme pointée sur\nla cible lors d'une rafale.\n \nValeur faible recommandée.",
};

// HEADROCK HAM 4: Text for the new CTH indicator.
STR16 gzNCTHlabels[]=
{
	u"SIMPLE",
	u"PA",
};
//////////////////////////////////////////////////////
// HEADROCK HAM 4: End new UDB texts and tooltips
//////////////////////////////////////////////////////

// HEADROCK HAM 5: Screen messages for sector inventory sorting reports.
STR16 gzMapInventorySortingMessage[] =
{
	u"Fin du tri des munitions par caisses/boîtes au secteur %c%d.",
	u"Fin du démontage de tous les accessoires au secteur %c%d.",
	u"Fin du déchargement des armes au secteur %c%d.",
	u"Fin du classement et de l'empilage par type au secteur %c%d.",
};

STR16 gzMapInventoryFilterOptions[] =
{
	u"Tout voir",
	u"Armes",
	u"Munitions",
	u"Explosifs",
	u"Armes blanches",
	u"Protections",
	u"LBE",
	u"Kits",
	u"Objets divers",
	u"Cacher tout",
};

// Flugente: Temperature-based text similar to HAM 4's condition-based text.
STR16 gTemperatureDesc[] =
{
	u"Température ",
	u"très basse",
	u"basse",
	u"moyenne",
	u"haute",
	u"très haute",
	u"dangereuse",
	u"CRITIQUE",
	u"EXTRÊME",
	u"inconnue",
	u"."
};

// Flugente: food condition texts
STR16 gFoodDesc[] =
{
	u"C'est ",
	u"frais",
	u"assez frais",
	u"consommable",
	u"périmé",
	u"malsain",
	u"nocif",
	u"."
};

CHAR16* ranks[] = 
{	u"",			//ExpLevel 0
	u"Rc. ",		//ExpLevel 1
	u"Sdt ",		//ExpLevel 2
	u"Cpl ",		//ExpLevel 3
	u"Sgt ",		//ExpLevel 4
	u"Maj ",		//ExpLevel 5
	u"Lt ",		//ExpLevel 6
	u"Cne ",		//ExpLevel 7
	u"Cdt ",	//ExpLevel 8
	u"Col ",		//ExpLevel 9
	u"Gal "		//ExpLevel 10
};

STR16	gzNewLaptopMessages[]=
{
	u"Renseignez-vous sur notre offre spéciale !",
	u"Temporairement indisponible",
	u"Un bref aperçu sur Jagged Alliance 2 : Unfinished Businessn, il contient six secteurs de la carte. La version finale du jeu proposera beaucoup plus. Lisez le fichier readme inclus pour plus de détails.",
};

STR16	zNewTacticalMessages[]=
{
	//L"Distance cible: %d tiles, Brightness: %d/%d",
	u"Vous reliez l'antenne de ce portable au vôtre.",
	u"Vous n'avez pas les moyens d'engager %s",
	u"Pour une durée limitée, les frais ci-dessus couvrent la mission entière, paquetage ci-dessous compris.",
	u"Engagez %s et découvrez dès à présent notre prix \"tout compris\".  Aussi inclus dans cette incroyable offre, le paquetage personnel du mercenaire sans frais supplémentaires.",
	u"Frais",
	u"Il y a quelqu'un d'autre dans le secteur...",
	//L"Portée arme: %d tiles, de chances: %d pourcent",
	u"Afficher couverture",
	u"Champs de vision",
	u"Les nouvelles recrues ne peuvent arriver ici.",
	u"Comme votre portable n'a pas d'antenne, vous ne pouvez pas engager de nouvelles recrues. Revenez à une sauvegarde précédente et réessayez.",
	u"%s entend le son de métal broyé provenant d'en dessous du corps de Jerry. On dirait que l'antenne de votre portable ne sert plus à rien.",  //the %s is the name of a merc.  @@@  Modified
	u"Apres avoir scanné la note laissée par le commandant adjoint Morris, %s sent une oppurtinité. La note contient les coordonnées pour le lancement de missiles sur Arulco. Elle contient aussi l'emplacement de l'usine d'où les missiles proviennent.",
	u"En examinant le panneau de contrôle, %s s'aperçoît que les chiffres peuvent être inversés pour que les missiles détruisent cette même usine.  %s a besoin de trouver un chemin pour s'enfuir. L'ascenseur semble être la solution la plus rapide...",
	u"Ceci est un jeu IRON MAN et vous ne pouvez pas sauvegarder, s'il y a des ennemis dans les parages.",	//	@@@  new text
	u"(ne peut pas sauvegarder en plein combat)", //@@@@ new text
	u"Le nom de la campagne actuelle est supérieur à 30 lettres.",							// @@@ new text
	u"La campagne actuelle est introuvable.",																	// @@@ new text
	u"Campagne : Par défaut ( %S )",																							// @@@ new text
	u"Campagne : %S",																													// @@@ new text
	u"Vous avez choisi la campagne %S. Cette campagne est un mod d'Unfinished Business. Êtes-vous sûr de vouloir jouer la campagne %S ?",			// @@@ new text
	u"Pour pouvoir utiliser l'éditeur, veuillez choisir une autre campagne que celle par défaut.",		///@@new
	// anv: extra iron man modes
	u"This is a SOFT IRON MAN game and you cannot save during turn-based combat.",	// TODO.Translate	
	u"This is an EXTREME IRON MAN game and you can only save once per day, at %02d:00.",	// TODO.Translate
};

// The_bob : pocket popup text defs
STR16	gszPocketPopupText[]=
{
	u"Lance-grenades",	// POCKET_POPUP_GRENADE_LAUNCHERS,
	u"Lance-roquettes",	// POCKET_POPUP_ROCKET_LAUNCHERS
	u"Armes blanches",	// POCKET_POPUP_MEELE_AND_THROWN
	u"-Aucune munition-",	//POCKET_POPUP_NO_AMMO
	u"-Pas d'arme-",	//POCKET_POPUP_NO_GUNS
	u"plus...",		//POCKET_POPUP_MOAR
};

// Flugente: externalised texts for some features
STR16	szCovertTextStr[]=
{
	u"%s a du camouflage !",
	u"%s a un sac à dos !",
	u"%s est vu(e) en train de porter un corps !",
	u"%s a un(e) %s suspect(e) !",
	u"%s a un(e) %s considéré(e) comme du matériel militaire !",
	u"%s transporte trop d'armes !",
	u"%s a un(e) %s trop avancé(e) pour un soldat %s !",
	u"%s a un(e) %s avec trop d'accessoires !",
	u"%s a été repéré(e) en train de commettre des activités douteuses !",
	u"%s ne ressemble pas à un civil !",
	u"Le sang de %s, a été repéré !",
	u"%s est trop ivre pour se comporter comme un soldat !",
	u"Le déguisement de %s, ne tiendra pas la route à une inspection !",
	u"%s n'est pas supposé(e) être là !",
	u"%s n'est pas supposé(e) se trouver là à cette heure !",
	u"%s a été trouvé(e) près d'un cadavre !",
	u"L'équipement de %s, soulève quelques suspicions !",
	u"%s est vu(e) en train de viser %s !",
	u"%s a percé le déguisement : %s !",
	u"Aucun habit trouvé dans Items.xml !",
	u"Ça ne fonctionne pas avec l'ancien système de compétences !",
	u"Pas assez de PA !",
	u"Mauvaise palette trouvée !",
	u"Vous avez besoin de la compétence \"Déguisement\" ou \"Espion\" pour le faire !",
	u"Pas d'uniforme trouvé !",
	u"%s est maintenant déguisé(e) en civil.",
	u"%s est maintenant déguisé(e) en soldat.",
	u"%s porte un uniforme dépareillé !",
	u"En y repensant, demander une reddition avec un déguisement n'était pas la meilleure des idées...",
	u"%s a été découvert(e) !",
	u"Le déguisement de %s a l'air d'aller...",
	u"Le déguisement de %s ne marchera pas...",
	u"%s a été pris en train de voler !",
	u"%s a essayé d'accéder à l'inventaire de %s.",
	u"An elite soldier did not recognize %s!",	// TODO.Translate
	u"A officer knew %s was unfamiliar!",
};

STR16	szCorpseTextStr[]=
{
	u"Aucune tête trouvée dans items.xml !",
	u"Ce corps n'a plus de tête :",
	u"Aucune nourriture trouvée dans Items.xml !",
	u"Impossible, vous êtes malade ou une personne tordue !",
	u"Aucun habit à prendre !",
	u"%s ne peut pas prendre les habits du corps !",
	u"Ce corps ne peut être pris !",
	u"Pas de main libre pour le corps !",
	u"Aucun corps trouvé dans Items.xml !",
	u"Identité du corps invalide !",
};

STR16	szFoodTextStr[]=
{
	u"%s ne veut pas manger : %s",
	u"%s ne veut pas boire : %s",
	u"%s mange : %s",
	u"%s boit : %s",
	u"%s a sa force pénalisée par cause de suralimentation !",
	u"%s a sa force pénalisée par cause de sous-alimentation !",
	u"%s a sa santé pénalisée par cause de suralimentation !",
	u"%s a sa santé pénalisée par cause de sous-alimentation !",
	u"%s a sa force pénalisée par cause de hyperhydratation !",
	u"%s a sa force pénalisée par cause de déshydratation !",
	u"%s a sa santé pénalisée par cause de hyperhydratation !",
	u"%s a sa santé pénalisée par cause de déshydratation !",
	u"Le remplissage des gourdes n'est pas possible, si le système alimentaire n'est pas activé !"
};

STR16	szPrisonerTextStr[]=
{
	u"Prisonnier(s) ayant été interrogé(s) : %d officiers, %d élite(s), %d régulier(s) et %d administratif(s).",
	u"Prisonnier(s) ayant payé une rançon : %d.", 
	u"Prisonnier(s) ayant révélé les positions ennemies : %d.",
	u"Prisonnier(s) ayant rejoint notre cause : %d officiers, %d élite(s), %d régulier(s) et %d administratif(s).",
	u"Prisonnier(s) ayant commencé une émeute en %s !",
	u"%d prisonnier(s) envoyé(s) en %s !",
	u"Prisonnier(s) libéré(s) !",
	u"L'armée a délivré la prison en %s et les prisonniers ont été libérés !",
	u"L'ennemi refuse de se rendre !",
	u"L'ennemi refuse votre reddition... Ils veulent vos têtes !",
	u"Ce comportement est désactivé dans vos fichiers ini.",
	u"%s a libéré %s !",
	u"A prisoner revealed the location of a high-ranking army officer in %s!",	// TODO.Translate
};

STR16	szMTATextStr[]=
{
	u"rien, en fait.",
	u"la construction d'une fortification",
	u"le retrait d'une fortification",
	u"le remplissage des sacs de sable",
	u"%s a dû arrêter... %s",
	u"Cette sorte de barricade ne peut pas être construite dans ce secteur",
};

STR16	szInventoryArmTextStr[]=
{
	u"Faire exploser (%d PA)",
	u"Faire exploser",
	u"Armer (%d PA)",
	u"Armer",
	u"Désamorcer (%d PA)",
	u"Désamorcer",
};


STR16		szBackgroundText_Flags[]=
{
	u" peut consommer des drogues se trouvant dans son inventaire\n",
	u" ne tient pas compte des autres passifs\n",
	u" +1 Niveau dans les souterrains\n",
	u" peut voler des objets\n",

	u" +1 Niveau pour poser des pièges\n",
	u" répand la corruption aux mercenaires proches\n",
	u" femme seulement",							// won't show up, text exists for compatibility reasons
	u" homme seulement",								// won't show up, text exists for compatibility reasons

	u" huge loyality penalty in all towns if we die\n",		// TODO.Translate
};


STR16	szBackgroundText_Value[]=
{
	u" %s%d%% de PA dans les secteurs polaires\n",
	u" %s%d%% de PA dans les secteurs désertiques\n",	
	u" %s%d%% de PA dans les secteurs marécageux\n",
	u" %s%d%% de PA dans les secteurs urbains\n",
	u" %s%d%% de PA dans les secteurs fluviaux\n",
	u" %s%d%% de PA dans les secteurs tropicaux\n",
	u" %s%d%% de PA dans les secteurs côtiers\n",
	u" %s%d%% de PA dans les secteurs montagneux\n",

	u" %s%d%% en agilité\n",
	u" %s%d%% en dextérité\n",
	u" %s%d%% en force\n",
	u" %s%d%% en commandement\n",
	u" %s%d%% au tir\n",
	u" %s%d%% en mécanique\n",	
	u" %s%d%% en explosifs\n",
	u" %s%d%% en médecine\n",
	u" %s%d%% en sagesse\n",

	u" %s%d%% de PA sur les toits\n",
	u" %s%d%% de PA nécessaire pour nager\n",
	u" %s%d%% de PA nécessaire pour les actions de fortification\n",
	u" %s%d%% de PA nécessaire pour utiliser un mortier\n",
	u" %s%d%% de PA nécessaire pour utiliser l'inventaire\n",
	u" toujours opérationnel après un parachutage\n %s%d%% de PA après un parachutage\n",
	u" %s%d%% de PA au premier tour lors d'un assaut d'un secteur\n",
		
	u" %s%d%% de vitesse dans les voyages à pied\n",
	u" %s%d%% de vitesse dans les voyages en véhicule\n",
	u" %s%d%% de vitesse dans les voyages aériens\n",
	u" %s%d%% de vitesse dans les voyages sur l'eau\n",

	u" %s%d%% de résistance au poison\n",
	u" %s%d%% de résistance à la peur\n",
	u" %s%d%% de résistance au tir de couverture\n",
	u" %s%d%% de résistance physique\n",
	u" %s%d%% de résistance à l'alcool\n",
	u" %s%d%% disease resistance\n",	// TODO.Translate

	u" %s%d%% d'efficacité dans les interrogatoires\n",
	u" %s%d%% d'efficacité comme gardien de prison\n",
	u" %s%d%% meilleurs prix au marchandage d'armes et de munitions\n",
	u" %s%d%% meilleurs prix au marchandage d'armures, de LBE, d'armes blanches, kits etc.\n",
	u" %s%d%% à la force de capitulation de l'équipe, si nous menons les négociations\n",
	u" %s%d%% plus rapide à la marche\n",
	u" %s%d%% de vitesse de bandage\n",
	u" Boire restaure %s%d%% d'énergie\n",
	u" %s%d%% de force pour porter des objets\n",
	u" %s%d%% de besoins énergétiques (nourriture)\n",
	u" %s%d%% de réhydratation nécessaire (eau)\n",
	u" %s%d de besoin de sommeil\n",
	u" %s%d%% de dégâts avec une arme de mêlée\n",	
	u" %s%d%% de chance de toucher avec des armes blanches\n",
	u" %s%d%% d'efficacité dans le camouflage\n",
	u" %s%d%% en discrétion\n",
	u" %s%d%% de chance de toucher maximum\n",
	u" %s%d en audition pendant la nuit\n",
	u" %s%d en audition pendant la journée\n",
	u" %s%d d'efficacité à désamorcer les pièges\n",

	u" %s%d%% d'efficacité dans une approche amicale\n",
	u" %s%d%% d'efficacité dans une approche directe\n",
	u" %s%d%% d'efficacité dans une approche menaçante\n",
	u" %s%d%% d'efficacité dans une approche de recrutement\n",

	u" %s%d%% de chance de succès avec les explosifs d'ouverture de porte\n",
	u" %s%d%% de CDT avec des armes à feu contre les créatures\n",
	u" %s%d%% du coût de l'assurance\n",
	u" %s%d%% d'efficacité comme guetteur pour vos tireurs d'élite\n",
	u" %s%d%% effectiveness at diagnosing diseases\n",	// TODO.Translate
	u" %s%d%% effectiveness at treating population against diseases\n",

	u" dislikes some other backgrounds",	// TODO.Translate
};

STR16		szBackgroundTitleText[] =
{
	u"IMP : Passif",
};

// Flugente: personality
STR16		szPersonalityTitleText[] =
{
	u"IMP : Préjugés",
};

STR16		szPersonalityDisplayText[]=
{
	u"Vous êtes",
	u"et l'apparence est",
	u"importante pour vous.",
	u"Vos",
	u"sont",
	u"essentielles.",
	u"Vous êtes",
	u"vous haïssez tout",
	u".",
	u"raciste envers les non-",
	u".",
};

// texts showing up when hovering over the box, used to explain what a selection does. Do not use more than 200 characters!
STR16		szPersonalityHelpText[]=
{
	u"Comment vous voyez-vous ?",
	u"Quelle importance accordez-vous\nau regard des autres ?",
	u"Quels sont vos manières ?",
	u"Quelle est l'importance des manières des autres pour vous ?",
	u"Quelle est votre nationalité ?",
	u"Vous haïssez quelle nationalité ?",
	u"À quel point les haïssez-vous ?",
	u"À quel point êtes-vous raciste ?",
	u"Quelle est votre race ? Et vous serez\nraciste contre toutes les autres.",
	u"À quel point êtes-vous sexiste ?",
};

STR16		szRaceText[]=
{
	u"Blancs",
	u"Noirs",
	u"Asiatiques",
	u"Esquimaux",
	u"Hispaniques",
};

STR16		szAppearanceText[]=
{
	u"quelconque",
	u"laid",
	u"ordinaire",
	u"attirant",
	u"très beau",
};

STR16		szRefinementText[]=
{
	u"manières banales",
	u"manières de plouc",
	u"manières de snob",
};

STR16		szRefinementTextTypes[] =	// TODO.Translate
{
	u"normal people",
	u"slobs",
	u"snobs",
};

STR16		szNationalityText[]=
{
	u"Américain",		// 0
	u"Arabe",
	u"Australien",
	u"Anglais",
	u"Canadien",
	u"Cubain",			// 5
	u"Danois",
	u"Français",
	u"Russe",
	u"Nigérian",
	u"Suisse",			// 10
	u"Jamaïcain",
	u"Polonais",
	u"Chinois",
	u"Irlandais",
	u"Sud Africain",	// 15
	u"Hongrois",
	u"Écossais",
	u"Arulcain",
	u"Allemand",
	u"Africain",			// 20
	u"Italien",
	u"Néerlandais",
	u"Roumain",
	u"Métavirien",

	// newly added from here on
	u"Grec",			// 25
	u"Estonien",
	u"Vénézuélien",
	u"Japonais",
	u"Turc",
	u"Indien",			// 30
	u"Mexicain",
	u"Norvégien",
	u"Espagnol",
	u"Brésilien",
	u"Finlandais",			// 35
	u"Iranien",
	u"Israélien",
	u"Bulgare",
	u"Suédois",
	u"Irakien",			// 40
	u"Syrien",
	u"Belge",
	u"Portugais",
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
	u"et n'haïssez aucune autre nationalité.",		// used in personnel.cpp
	u"apatride",		// used in IMP generation
};

STR16		szCareLevelText[]=
{
	u"non",
	u"vaguement",
	u"bigrement",
};

STR16		szRacistText[]=
{
	u"pas",
	u"un peu",
	u"très",
};

STR16		szSexistText[]=
{
	u"pas sexiste",
	u"un peu sexiste",
	u"très sexiste",
	u"un gentleman",
};

// Flugente: power pack texts
STR16 gPowerPackDesc[] =
{
	u"État : ",
	u"Chargée",
	u"Bonne",
	u"À moitié chargée",
	u"Faible",
	u"Morte",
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
	u"Mercenaire",
	u"Milicien",
	u"Soldat",
	u"Vétéran",

	u"Civil",

	u"Administratif",
	u"Soldat régulier",
	u"Soldat d'élite",
	u"Char",

	u"Animal",
	u"Zombi",
};

STR16	szCampaignHistoryWebSite[]=
{
	u"%s : Conseil de presse",
	u"Ministère de l'information %s",
	u"Mouvement révolutionnaire à %s",
	u"The Times International",
	u"International Times",
	u"RIS (Renseignements Internationaux Spécialisés)",

	u"Recueille les articles de presse sur %s",
	u"Nous sommes une source d'information neutre. Nous collectons différents articles d'actualité venant d'%s. Nous ne jugeons pas ces sources, nous nous contentons de les publier, pour que vous puissiez vous faire votre avis. Nous faisons paraitre des articles de différentes sources, venant :",
	
	u"Bilan du conflit",
	u"Rapports",
	u"News",
	u"À propos de nous",
};

STR16	szCampaignHistoryDetail[]=
{
	u"%s, %s %s %s en %s.",

	u"la guérilla",
	u"l'armée",

	u"a attaqué",
	u"a pris en embuscade",
	u"héliportée a attaqué",

	u"L'attaque est venue %s.",
	u"%s a eu des renforts venant %s.",
	u"L'attaque est venue %s. %s a eu des renforts venant %s.",
	u"du nord",
	u"de l'est",
	u"du sud",
	u"de l'ouest",
	u"et",
	u"d'une direction inconnue",

	u"Des bâtiments ont été endommagés.",
	u"Dans les combats, des bâtiments ont été endommagés. Il y a eu %d civil(s) tué(s) et %d blessé(s).",
	u"Pendant l'attaque, %s et %s ont appelé des renforts.",
	u"Pendant l'attaque, %s a appelé des renforts.",
	u"Les témoins rapportent l'utilisation d'armes chimiques par les deux camps.",
	u"Des armes chimiques ont été utilisées par %s.",
	u"L'escalade du conflit s'aggrave ; les deux camps ont déployés des chars.",
	u"Il y avait %d chars pour renforcer %s. %d d'entre eux ont été détruits dans des combats acharnés.",
	u"Les deux camps avaient des tireurs d'élite.",
	u"Des sources non vérifiées indiquent que des tireurs d'élite de %s ont été impliqués dans le combat.",
	u"Ce secteur a une très grande importance stratégique, car il abrite l'une des rares batteries de missiles sol-air que l'armée %s possède. Des photographies aériennes montrent les dégâts du centre de commande. Ça laissera l'espace aérien %s sans défense pour le moment.",  // TODO.Translate //A voir fini (to see finished)
	u"La situation sur le terrain est devenue encore plus confuse, car il semble que le combat des rebelles a pris un nouveau virage. On a maintenant la confirmation qu'une milice rebelle s'est engagée activement avec les mercenaires étrangers.",
	u"La position des royalistes semble plus précaire qu'on ne le pensait. Des rapports d'une scission au sein de l'armée ont fait surface, impliquant des échanges de feu au sein même du personnel militaire.",
};

STR16	szCampaignHistoryTimeString[]=
{
	u"Tard dans la nuit",		// 23 - 3
	u"À l'aube",					// 3 - 6
	u"Tôt ce matin",	// 6 - 8
	u"Dans la matinée",	// 8 - 11
	u"À midi",					// 11 - 14
	u"Dans l'après-midi",		// 14 - 18
	u"Dans la soirée",			// 18 - 21
	u"Dans la nuit",		// 21 - 23
};

STR16	szCampaignHistoryMoneyTypeString[]=
{
	u"Fond initial",
	u"Revenu des mines",
	u"Commerce",
	u"Autres",
};

STR16	szCampaignHistoryConsumptionTypeString[]=
{
	u"Munition",
	u"Explosifs",
	u"Nourriture",
	u"Matériel médical",
	u"Maintenance",
};

STR16	szCampaignHistoryResultString[]=
{
	u"Dans une bataille extrêmement meurtrière et inégale, l'armée a été anéantie sans trop de résistance.",

	u"Les rebelles ont facilement vaincu l'armée, infligeant de lourdes pertes.",
	u"Sans trop d'effort, les rebelles ont infligé de lourdes pertes à l'armée et ont fait plusieurs prisonniers.",

	u"Dans un combat meurtrier, les rebelles ont réussi à écraser la partie adversaire. L'armée a subi des pertes sévères.",
	u"Les rebelles ont subi des pertes, mais ont vaincu les royalistes. Des sources non vérifiées disent que plusieurs soldats auraient été faits prisonniers.",

	u"Dans une victoire à la Pyrrhus, les rebelles ont vaincu les royalistes, mais ils ont subi de lourdes pertes. Il n'est pour l'instant pas possible de dire s'ils arriveront à tenir position face à des assauts répétés.",
	
	u"La supériorité numérique de l'armée a été l'élément déterminant de ce combat. Les rebelles n'avaient aucune chance et ont dû se replier pour ne pas être tués ou capturés.",
	u"Malgré le nombre élevé de rebelles dans ce secteur, l'armée les a facilement repoussés.",

	u"Les rebelles n'étaient clairement pas préparés à affronter la supériorité numérique de l'armée, ni son niveau d'équipement. Ils ont été aisément vaincus.",
	u"Même si les rebelles étaient plus nombreux sur le terrain, l'armée était mieux équipée. Les rebelles ont évidemment perdu.",

	u"La violence des combats a fait des pertes considérables dans les deux camps, mais à la fin, la supériorité numérique l'armée a fait pencher la balance en sa faveur. La force rebelle a été anéantie. Il pourrait y avoir des survivants, mais nous ne pouvons pas confirmer cette source pour le moment.",
	u"Lors d'une fusillade intense, l'entraînement supérieur de l'armée a fait pencher la balance en sa faveur. Les rebelles ont dû battre en retraite.",
	
	u"Aucun des deux camps n'était prêt à se soumettre. Alors que l'armée a finalement écarté la menace rebelle de la zone, leurs pertes conséquentes ont conduit l'unité à continuer d'exister uniquement de nom. Mais il est clair que les rebelles vont rapidement être à court d'hommes et de femmes si l'armée continue ce taux d'attrition.",
};

STR16	szCampaignHistoryImportanceString[]=
{
	u"Hors sujet",
	u"Fait mineur",
	u"Fait notable",
	u"Fait marquant",
	u"Fait significatif",
	u"Fait intéressant",
	u"Fait important",
	u"Fait très important",
	u"Fait grave",
	u"Fait majeur",
	u"Fait historique",
};

STR16	szCampaignHistoryWebpageString[]=
{
	u"Tué",
	u"Blessé",
	u"Prisonnier",
	u"Tir",

	u"Compte",
	u"Logistique",
	u"Pertes",
	u"Participant",

	u"Promotion",
	u"Bilan",
	u"Récit",
	u"Précédent",

	u"Suivant",
	u" :",
	u"Jour",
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
        u"Manipulations de l'inventaire",

        u"LVN",
        u"Recharger",
        u"Réunir o.",
        u"",

        u"Trier",
        u"Fusionner",
        u"Séparer",
        u"Classer",

        u"Caisses",
        u"Boîtes",
        u"Poser S/D",
		u"Mett. S/D",

        u"",
        u"",
        u"",
        u"",
};

STR16   szTacticalCoverDialogString[]=
{
        u"Afficher couverture",

        u"Fermer",
        u"Ennemi",
        u"Merc.",
        u"",

        u"Roles",	// TODO.Translate
        u"",
        u"",
        u"",

        u"Pièges",
        u"Réseau",
        u"Détecteur",
        u"",

        u"Réseau A",	    
        u"Réseau B",	    
        u"Réseau C",	    
        u"Réseau D",	    
};

STR16   szTacticalCoverDialogPrintString[]=
{
        
        u"Désactivation affichage couverture/pièges",
        u"Afficher les zones dangereuses",
        u"Afficher la vue du mercenaire",
        u"",

        u"",
        u"",
        u"",
        u"",

        u"Afficher réseau (piège)",
        u"Afficher les réseaux (pièges) par couleur",
        u"Afficher les pièges à proximité",
        u"",

        u"Afficher le réseau A",
        u"Afficher le réseau B",
        u"Afficher le réseau C",
        u"Afficher le réseau D",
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

#endif //FRENCH
