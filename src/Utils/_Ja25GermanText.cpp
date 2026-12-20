// Modified 2026-12-16 by the JA2 Native Port contributors: separate radio operator help entries and correct the teaching format specifier.
// Modified 2026-10-30 by the JA2 Native Port contributors: wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("GERMAN")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
	#include "_Ja25GermanText.h"
#else
	#include "Language Defines.h"
	#ifdef GERMAN
		#include "Text.h"
		#include "FileMan.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_Ja25GermanText_public_symbol(void){;}

#ifdef GERMAN

// VERY TRUNCATED FILE COPIED FROM JA2.5 FOR ITS FEATURES FOR JA2 GOLD

//these strings match up with the defines in IMP Skill trait.cpp
STR16 gzIMPSkillTraitsText[]=
{
	u"Schlösser knacken",
	u"Nahkampf",
	u"Elektronik",
	u"Nachteinsatz",
	u"Werfen",
	u"Lehren",
	u"Schwere Waffen",
	u"Autom. Waffen",
	u"Schleichen",
	u"Beidhändig geschickt",
	u"Messer",
	u"Dach-Treffer Bonus",
	u"Getarnt",
	u"Kampfsport",

	u"Keine",
	u"B.S.E. - Spezialisierungen",
	u"(Experte)",
};

//added another set of skill texts for new major traits
//Da es mittlerweile einen beruflichen Background für Söldner gibt, habe ich die "Tätigkeitsbezeichnungen" der Traits wieder an das ursprüngliche System angeglichen.
//Die Traits sagen nun aus, in welchem Bereich ein Söldner besondere Fertigkeiten erworben hat. Sie stellen kein Berufsbild dar. Das bleibt dem Background überlassen.
//Vorschläge in alten Kommentaren berücksichtigt. [Leonidas]
STR16 gzIMPSkillTraitsTextNewMajor[]=
{
	u"Automatische Waffen",			//
	u"Granatwaffen",			// Vanilla: Schwere Waffen/Heavy Weapons [Leonidas]
	u"Scharfschützengewehre",		// (Schlechte) Alternative: Präzisionsgewehre [Leonidas]
	u"Jagd",				// Alternative: Überlebenstraining [Leonidas] – Die Mischung aus/von Flintenboni, Bewegungsboni und Tarnboni ist ungünstig [Leonidas]
	u"Pistolen",				//
	u"Faustkampf",				//
	u"Teamführung",				//
	u"Feinmechanik",			//
	u"Erste Hilfe",				// Alternativen: Sanitätsausbildung; Medizin. Versorgung [Leonidas]
	u"Verdeckte Operationen",		//

	u"Nichts",
	u"B.S.E. Hauptfertigkeiten",

	// second names
	u"Automatische Waffen\n(Experte)",	// (Schlechte) Alternative: Maschinengewehre [Leonidas]
	u"Granatwaffen (Experte)",		//
	u"Scharfschützengewehre\n(Experte)",	//
	u"Jagd (Experte)",			// Alternative: Jagd – Die Mischung aus/von Flintenboni, Bewegungsboni und Tarnboni ist ungünstig [Leonidas]
	u"Pistolen (Experte)",			//
	u"Kampfsport",				//
	u"Truppenführung",			//
	u"Feinwerktechnik",			// Alternative: Mechatronik [Leonidas]
	u"Notfallmedizin",			//
	u"Geheimoperationen",			//
};

//added another set of skill texts for new minor traits
STR16 gzIMPSkillTraitsTextNewMinor[]=
{
	u"Beidhändigkeit",			// alt. "Beidhändig geschickt"
	u"Bewaffneter Nahkampf",		// alt. "Hieb- und Stichwaffen"
	u"Wurfwaffen",				// alt. "Wurfwaffen"
	u"Nachteinsätze",			// alt. "Nachteinsatz"
	u"Schleichen",				// alt. "Schleichen"
	u"Leichtathletik",			// alt. "Athletisch"
	u"Kraftsport",				// alt. "Bodybuilding"
	u"Sprengtechnik",			// alt. "Kampfmittel"
	u"Ausbilden",				// alt. "Lehren"
	u"Aufklären",				// alt. "Spähen"
	u"Funktechnik",				// Alternative: Funk, Funkkommunikation [Leonidas]

	u"Keine",
	u"B.S.E. Nebenfertigkeiten",
};

//these texts are for help popup windows, describing trait properties
STR16 gzIMPMajorTraitsHelpTextsAutoWeapons[]=
{
	u"+%d%s Trefferchance mit Sturmgewehren\n",
	u"+%d%s Trefferchance mit Maschinenpistolen\n",
	u"+%d%s Trefferchance mit Maschinengewehren\n",
	u"-%d%s APs benötigt für MG-Feuerstöße (Burst/Auto) abzugeben\n",
	u"-%d%s APs benötigt um Maschinengewehre auszurichten\n",
	u"Trefferratenabzug bei Feuerstößen um %d%s reduziert\n",
	u"Geringere Wahrscheinlichkeit bei Feuerstößen ungewollt mehr Schüsse abzugeben\n",
};

STR16 gzIMPMajorTraitsHelpTextsHeavyWeapons[]=
{
	u"-%d%s APs benötigt um Granatwerfer abzufeuern\n",
	u"-%d%s APs benötigt um Raketenwaffen abzufeuern\n",
	u"+%d%s Trefferchance mit Granatwerfern\n",
	u"+%d%s Trefferchance mit Raketenwaffen\n",
	u"-%d%s APs für den Abschuss von Mörsergranaten benötigt\n",
	u"Trefferchancenreduktion für Mörser gesenkt um %d%s\n",
	u"+%d%s Schaden an Panzern mit Granatwaffen, Granaten und Bomben\n",
	u"+%d%s Schaden an allen anderen Zielen mit Granatwaffen\n",
};

STR16 gzIMPMajorTraitsHelpTextsSniper[]=
{
	u"+%d%s Trefferchance mit Büchsen\n",
	u"+%d%s Trefferchance mit Scharfschützengewehren\n",
	u"-%d%s effektive Reichweite zum Ziel mit allen Waffen\n",
	u"+%d%s Zielbonus pro Zielerfassungs-Klick (außer für Faustfeuerwaffen)\n",
	u"+%d%s Schaden pro Schuss",
	u" plus",
	u" für jeden Zielerfassungs-Klick",
	u" nach dem ersten",
	u" nach dem zweiten",
	u" nach dem dritten",
	u" nach dem vierten",
	u" nach dem fünften",
	u" nach dem sechsten",
	u" nach dem siebenten",
	u"-%d%s APs benötigt um ein Repetiergewehr erneut fertigzuladen.\n",
	u"Gibt einen weiteren Ziel-Klick für gewehrartige Waffen\n",
	u"Gibt weitere %d Ziel-Klicks für gewehrartige Waffen\n",
	u"Schnelleres Zielen mit Gewehren bei genau einem Zielgenauigkeit-Klick\n",
	u"Schnelleres Zielen mit Gewehren bei %d Zielgenauigkeit-Klicks\n",

};
STR16 gzIMPMajorTraitsHelpTextsRanger[]=
{
	u"+%d%s Trefferchance mit Büchsen\n",
	u"+%d%s Trefferchance mit Flinten\n",
	u"-%d%s APs benötigt um Flinten zu repetieren\n",
	u"-%d%s APs benötigt um Flinten abzufeuern\n",
	u"Gibt Flinten einen weiteren Zielklick\n",
	u"%d weitere Zielklicks für Flinten\n",
	u"+%d%s Marschgeschwindigkeit der Gruppe zwischen Sektoren zu Fuß\n",
	u"+%d%s Marschgeschwindigkeit der Gruppe zwischen Sektoren bei Benutzung von Fahrzeugen (außer dem Helikopter)\n",
	u"-%d%s weniger Energieverlust beim Reisen zwischen Sektoren\n",
	u"-%d%s Einfluss durch schlechtes Wetter\n",
	u"+%d%s Tarnungs-Effektivität\n",
	u"-%d%s Abnutzung von Tarnfarbe durch Wasser oder Zeit\n",
};

STR16 gzIMPMajorTraitsHelpTextsGunslinger[]=
{
	u"-%d%s APs benötigt um mit Pistolen oder Revolvern zu schießen\n",
	u"+%d%s effektive Reichweite mit Pistolen und Revolvern\n",
	u"+%d%s Trefferchance mit  mit halbautomatischen Pistolen und Revolvern\n",
	u"+%d%s Trefferchance mit vollautomatischen Pistolen",
	u" (nur bei Einzelfeuer)",
	u"+%d%s Zielbonus pro Klick mit halb- und vollautomatischen Pistolen sowie Revolvern\n",
	u"-%d%s APs benötigt um Pistolen und Revolver in Vorhalte zu bringe\n",
	u"-%d%s APs benötigt um halb- und vollautomatische Pistolen sowie Revolver nachzuladen\n",
	u"Gibt für halb- und vollautomatische Pistolen sowie Revolver einen weiteren Zielklick\n",
	u"%d weiteren Zielklick für halb- und vollautomatische Pistolen sowie Revolver\n",
};

STR16 gzIMPMajorTraitsHelpTextsMartialArts[]=
{
	u"-%d%s AP-Kosten für den Nahkampf (bloße Hände oder mit Schlagring)\n",
	u"+%d%s Trefferchance im Nahkampf mit bloßen Händen\n",
	u"+%d%s Trefferchance im Nahkampf mit dem Schlagring\n",
	u"+%d%s Schaden im Nahkampf (bloße Hände oder mit Schlagring)\n",
	u"+%d%s Ausdauerschaden im Nahkampf (bloße Hände oder mit Schlagring)\n",
	u"Ein im Nahkampf niedergestreckter Gegner braucht etwas länger um sich zu erholen\n",
	u"Ein im Nahkampf niedergestreckter Gegner braucht länger um sich zu erholen\n",
	u"Ein im Nahkampf niedergestreckter Gegner braucht deutlich länger um sich zu erholen\n",
	u"Ein im Nahkampf niedergestreckter Gegner braucht viel länger um sich zu erholen\n",
	u"Ein im Nahkampf niedergestreckter Gegner braucht sehr viel länger um sich zu erholen\n",
	u"Ein im Nahkampf niedergestreckter Gegner schläft wie ein Baby bevor er sich erholt\n",
	u"Ein im Nahkampf niedergestreckter Gegner steht vermutlich erstmal gar nicht mehr auf\n",
	u"Ein gezielter Schlag richtet +%d%s mehr Schaden an\n",
	u"Ein gezielter Tritt richtet +%d%s mehr Schaden an\n",
	u"+%d%s Chance, Schlägen und Tritten auszuweichen\n",
	u"Dazu +%d%s Chance mit freien Händen",
	u" oder nur mit Schlagring",
	u" (+%d%s mit Schlagring)",
	u"+Dazu %d%s Chance, Schlägen und Tritten mit ausgerüstetem Schlagring auszuweichen\n",
	u"+%d%s Chance einem Angriff mit einer beliebigen Nahkampfwaffe auszuweichen\n",
	u"-%d%s APs benötigt um einen Gegner zu entwaffnen\n",
	u"-%d%s APs benötigt um die Körperhaltung zu ändern, sich umzudrehen, auf oder von Dächern zu klettern und Hindernisse zu überspringen\n",
	u"-%d%s APs benötigt um die Körperhaltung zu ändern (stehen, ducken, liegen)\n",
	u"-%d%s APs benötigt um sich umzudrehen\n",
	u"-%d%s APs benötigt um auf oder von Dächern zu klettern und Hindernisse zu überspringen\n",
	u"+%d%s Chance eine Tür erfolgreich einzutreten\n",
	u"Besondere Animationen für den Nahkampf\n",
	u"-%d%s Wahrscheinlichkeit bei einem Nahkampfangriff unterbrochen zu werden\n",
};

STR16 gzIMPMajorTraitsHelpTextsSquadleader[]=
{
	u"+%d%s APs pro Runde für andere Söldner im Einflussbereich\n",
	u"+%d Erfahrung für umgebende Söldner im Einflussbereich mit weniger Erfahrung als der %s\n",
	u"+%d Erfahrung beim Berechnen des Gruppeneffekts auf Unterdrückungsfeuer\n",
	u"+%d%s Resistenz gegen Unterdrückungsfeuer für den %s und andere Söldner im Einflussbereich\n",
	u"+%d Moralgewinn für andere Söldner im Einflussbereich\n",
	u"-%d Moralverlust für andere Söldner im Einflussbereich\n",
	u"Der Einflussbereich hat einen Radius von %d Feldern",
	u"(%d Felder mit Kopfhörer-Funkgerät)",
	u"(Gleichzeitig wirksame Boni für einen Söldner begrenzt auf: %d)\n",
	u"+%d%s Widerstand gegen Furcht für den %s\n",
	u"Nachteil: %dx Moralverlust bei Tod des %ss für alle anderen Söldner\n",
	u"+%d%s Wahrscheinlichkeit für gemeinsame Unterbrechungen\n",
};

STR16 gzIMPMajorTraitsHelpTextsTechnician[]=
{
	u"+%d%s schnellere Reparaturen\n",
	u"+%d%s mehr Erfolg beim Knacken normaler und elektronischer Schlösser\n",
	u"+%d%s mehr Erfolg beim Entschärfen elektronischer Fallen\n",
	u"+%d%s mehr Erfolg beim Anbringen besonderer Gegenstände und beim Zusammenbau von Einzelteilen\n",
	u"+%d%s mehr Erfolg beim Beheben von Waffenstörungen im Gefecht\n",
	u"Der Malus beim Reparieren elektronischer Gegenstände wird um %d%s gesenkt\n",
	u"Erhöhte Chance, Fallen und Minen zu entdecken (+%d zum Erkennungslevel)\n",
	u"+%d%s Trefferchance des Roboters, wenn vom %s gesteuert\n",
	u"Der %s kann den Roboter reparieren\n",
	u"%d%s Reduzierung des Geschwindigkeitsabzugs beim Reparieren des Roboters\n",
};

STR16 gzIMPMajorTraitsHelpTextsDoctor[]=
{
	u"Kann Patienten operieren (bei Verwendung eines Arztkoffers)\n",
	u"Die Operation stellt sofort %d%s der verlorenen Lebenspunkte wieder her.",
	u" (Dieser Vorgang verbraucht einen Großteil des Arztkoffers.)",
	u"Kann verlorene Attributpunkte (durch kritische Treffer) mittels",
	u" einer sofortigen Operation oder",
	u" der Einteilung als Arzt (Sektorübersicht) wiederherstellen.\n",
	u"+%d%s bessere Heilungsrate der Patienten\n",
	u"+%d%s schnelleres Anlegen von Wundverbänden\n",
	u"+%d%s natürliche Regenerationsrate aller Söldner im selben Sektor",
	u" (maximal %d Instanzen dieses Bonus pro Sektor)",
};

STR16 gzIMPMajorTraitsHelpTextsCovertOps[]=
{
	u"Kann sich als Zivilist oder feindlicher Soldat ausgeben, um hinter die feindlichen Linien zu gelangen\n",
	u"Wird bei verdächtigen Aktionen, verdächtiger Ausrüstung oder in der Nähe frischer Leichen immer erkannt\n",
	u"Wird in feindlicher Uniform erkannt, wenn der Feind näher als %d Felder entfernt ist\n",
	u"Wird in feindlicher Uniform erkannt, wenn eine frische Leiche näher als %d Felder entfernt ist.\n",
	u"+%d%s Trefferwahrscheinlichkeit mit verdeckten Nahkampfwaffen (z.B. Garotte)\n",
	u"+%d%s Wahrscheinlichkeit für einen tödlichen Angriff mit verdeckten Nahkampfwaffen (z.B. Garotte)\n",
	u"Um %d%s verringerte AP-Kosten zum Verkleiden\n",
};

STR16 gzIMPMajorTraitsHelpTextsRadioOperator[]=
{
	u"Kann Funkausrüstung nutzen\n", 
	u"Kann Artillerieunterstützung von Verbündeten in Nachbarsektoren anfordern\n",
	u"Kann Funkfrequenzen abhören und feindliche Truppen aufspüren\n",
	u"Kann den Funkverkehr im ganzen Sektor stören\n",
	u"Kann nach feindlichen Störsendern suchen, wenn solche aktiv sind\n",
	u"Kann Unterstützung durch Milizen aus Nachbarsektoren anfordern\n",
};

STR16 gzIMPMajorTraitsHelpTextsNone[]=
{
	u"Keine Boni",
};

STR16 gzIMPMinorTraitsHelpTextsAmbidextrous[]=
{
	u"Die Ungenauigkeit beim Schießen mit zwei Waffen wird um %d%s reduziert\n",
	u"+%d%s schnelleres Nachladen mit Magazinen\n",
	u"+%d%s schnelleres Nachladen mit einzelnen Patronen\n",
	u"-%d%s APs benötigt um Gegenstände aufzuheben\n",
	u"-%d%s APs benötigt für die Handhabe des Rucksacks\n",
	u"-%d%s APs benötigt um mit Türen zu interagieren\n",
	u"-%d%s APs benötigt um Bomben und Minen zu legen oder zu entschärfen\n",
	u"-%d%s APs needed to attach items\n",
};

STR16 gzIMPMinorTraitsHelpTextsMelee[]=
{
	u"-%d%s APs benötigt für den Angriff mit Klingenwaffen\n",
	u"+%d%s Trefferchance mit Klingenwaffen\n",
	u"+%d%s Trefferchance mit Schlagwaffen\n",
	u"+%d%s Schaden mit Klingenwaffen\n",
	u"+%d%s Schaden mit Schlagwaffen\n",
	u"Angriffe mit Nahkampfwaffen richten %d%s mehr Schaden an\n",
	u"+%d%s Chance Angriffen durch Klingenwaffen auszuweichen\n",
	u"Dazu +%d%s Chance Klingenwaffen auszuweichen wenn man selber eine in der Hand hat\n",
	u"+%d%s Chance Angriffen durch Schlagwaffen auszuweichen\n",
	u"Dazu +%d%s Chance Schlagwaffen auszuweichen wenn man eine Klingenwaffe führt\n",
};

STR16 gzIMPMinorTraitsHelpTextsThrowing[]=
{
	u"-%d%s Basis-APs benötigt für den Angriff mit Wurfwaffen\n",
	u"+%d%s maximale Reichweite beim Einsatz von Wurfwaffen\n",
	u"+%d%s Trefferchance mit Wurfwaffen\n",
	u"+%d%s Trefferchance mit Wurfwaffen für jeden Ziel-Klick\n",
	u"+%d%s Schaden geworfener Klingen\n",
	u"+%d%s Schaden geworfener Klingen für jeden Ziel-Klick\n",
	u"+%d%s Chance auf kritischen Treffer beim Angriff mit Wurfwaffen, falls das Ziel den Werfer nicht bemerkt hat\n",
	u"+%d Multiplikator für kritische Treffer durch Wurfwaffen\n",
	u"Gibt einen weiteren Zielklick beim Einsatz von Wurfwaffen\n",
	u"Gibt %d weitere Zielklicks beim Einsatz von Wurfwaffen\n",
};

STR16 gzIMPMinorTraitsHelpTextsNightOps[]=
{
	u"+%d zur effektiven Sichtweite im Dunkeln\n",
	u"+%d zum allgemeinen effektiven Hörweite\n",
	u"Dazu +%d zum effektive Hörweite in der Dunkelheit\n",
	u"+%d zum Unterbrechungs-Modifikator in der Dunkelheit\n",
	u"-%d weniger Schlafbedarf\n",
};

STR16 gzIMPMinorTraitsHelpTextsStealthy[]=
{
	u"-%d%s APs zum Schleichen nötig\n",
	u"+%d%s Chance beim Schleichen kein Geräusch zu erzeugen zu sein\n",
	u"+%d%s Chance, 'unsichtbar' zu sein wenn man sich nicht verrät (schleichen)\n",
	u"Der Abzug der berechneten Sichtdeckung beim Bewegen ist %d%s geringer\n",
	u"-%d%s Wahrscheinlichkeit um unterbrochen zu werden\n",
};

STR16 gzIMPMinorTraitsHelpTextsAthletics[]=
{
	u"-%d%s APs benötigt für Bewegung (rennen, aufrecht oder geduckt gehen, gleiten, schwimmen, usw.)\n",
	u"-%d%s weniger Ausdauerverbrauch für für Bewegung, Dachklettern, Hindernisse Überwinden, usw.\n",
};

STR16 gzIMPMinorTraitsHelpTextsBodybuilding[]=
{
	u"Hat eine Schadensresistenz von %d%s\n",
	u"+%d%s effektive Stärke für das Berechnen der maximalen Traglast\n",
	u"%d%s weniger Energieverlust beim Erleiden von Schlägen und Tritten\n",
	u"Fällt bei Beintreffern weniger leicht um durch um %d%s erhöhte Schadenstoleranz\n",
};

STR16 gzIMPMinorTraitsHelpTextsDemolitions[]=
{
	u"-%d%s APs benötigt um Handgranaten (und ähnliche Objekte) zu werfen\n",
	u"+%d%s höhere Reichweite beim Werfen von Handgranaten (und ähnliche Objekten)\n",
	u"+%d%s höhere Trefferwahrscheinlichkeit beim Werfen von Handgranaten (und ähnlichen Objekten)\n",
	u"+%d%s höherer Schaden für gelegte Bomben und Minen\n",
	u"+%d%s mehr Erfolg beim Anbringen von Zündern\n",
	u"+%d%s mehr Erfolg beim Legen und Entschärfen von Bomben\n",
	u"Geringere Wahrscheinlichkeit, dass Gegner gelegte Bomben und Minen entdecken (%d zum Bombenlevel)\n",
	u"Höhere Wahrscheinlichkeit Türen mit einer Sprengladung öffnen zu können (Schaden wird mit %d multipliziert)\n",
};

STR16 gzIMPMinorTraitsHelpTextsTeaching[]=
{
	u"Bei der Ausbildung von Milizen +%d%s schneller\n",
	u"Bei der Ausbildung von Milizen +%d%s Bonus zur effektiven Führungsfähigkeit\n",
	u"Beim Ausbilden von Söldnern +%d%s schneller\n",
	u"Beim Ausbilden von Söldnern +%d zum effektiven Fähigkeitslevel des Ausbilders\n",
	u"Beim eigenständigen Lernen +%d%s schneller\n",
};

STR16 gzIMPMinorTraitsHelpTextsScouting[]=
{
	u"+%d zur effektiven Sichtweite mit Zielfernrohren an Waffen\n",
	u"+%d zur effektiven Sichtweite mit Doppelfernrohren und losen Zielfernrohren\n",
	u"-%d Tunnelblick mit Doppelfernrohren und losen Zielfernrohren\n",
	u"Auf der Weltkarte wird in angrenzenden Sektoren die genaue Feindstärke (Anzahl) bestimmt\n",
	u"Auf der Weltkarte wird in angrenzenden Sektoren die Präsenz von vorhandenem Feind enthüllt\n",
	u"Verhindert, dass der Feind die Gruppe in den Hinterhalt lockt\n",
	u"Verhindert, das Umzingeln der Gruppe durch Bloodcats\n",
};

STR16 gzIMPMinorTraitsHelpTextsSnitch[]=
{
	u"Informiert täglich über die Ansichten der Teammitglieder\n",
	u"Verhindert mögliches Fehlverhalten der Teammitglieder (Alkohol- und Drogenkonsum, Diebstahl)\n",
	u"Kann in Städten Propaganda verbreiten\n",
	u"Kann in Städten Gerüchten nachgehen\n",
	u"Kann als Informant in Gefängnisse eingeschleust werden\n",
	u"Kann bei guter Moral den allgemeinen Ruf jeden Tag um %d verbessern\n",
	u"Erhält +%d auf die Hörweite",
};

STR16 gzIMPMinorTraitsHelpTextsNone[]=
{
	u"Keine Boni",
};

STR16 gzIMPOldSkillTraitsHelpTexts[]=
{
	u"+%d%s Bonus zum Schlösser Knacken\n",		// 0
	u"+%d%s Trefferchance im Faustkampf\n",
	u"+%d%s Schaden im Faustkampf\n",
	u"+%d%s Chance Schlägen auszuweichen\n",
	u"Bei der Reparatur und Bedienung von Elektrotechnik\n(Schlösser, Fallen, Fernzünder, Roboter...) kein Abzug\n",
	u"+%d zur effektiven Sichtweite im Dunkeln\n",
	u"+%d zur allgemeinen effektiven Hörweite\n",
	u"Dazu +%d zur effektiven Hörweite in der Dunkelheit\n",
	u"+%d zum Unterbrechungsmodifikator in der Dunkelheit\n",
	u"-%d weniger Schlafbedarf\n",
	u"+%d%s maximale Reichweite beim Werfen\n",	// 10
	u"+%d%s Trefferchance beim Werfen\n",
	u"+%d%s Chance auf sofortige Tötung mit Wurfmesser wenn unbemerkt\n",
	u"+%d%s Bonus zum Trainieren von Milizen und anderen Söldnern\n",
	u"+%d%s effektive Führungsfertigkeit beim Ausbilden von Milizen\n",
	u"+%d%s Trefferchance mit Raketen-/Granatwerfern und Mörsern\n",
	u"Trefferchancenabzug bei Dauerfeuer und Feuerstoß wird durch %d geteilt\n",
	u"Das Verschießen von zu viel Munition bei Dauerfeuer wird unwahrscheinlicher\n",
	u"+%d%s Chance sich leise zu bewegen\n",
	u"+%d%s stealth (unsichtbar sein, wenn man sich nicht verrät)\n",
	u"Beim Schießen mit zwei Waffen mit jeder so präzise wie mit nur einer\n",	// 20
	u"+%d%s Trefferchance mit Stichwaffen\n",
	u"+%d%s Chance, Stichwaffen auszuweichen, wenn man selber eine führt\n",
	u"+%d%s Chance, Stichwaffen auszuweichen, wenn man etwas anderes in der Hand hat\n",
	u"+%d%s Chance Schlägen auszuweichen, wenn man eine Stichwaffe hält\n",
	u"-%d%s effektive Reichweite zum Ziel mit allen Waffen\n",
	u"+%d%s Bonus zum Zielen pro Mausklick\n",
	u"Immer vollständig getarnt sein\n",
	u"+%d%s Trefferchance im Faustkampf\n",
	u"+%d%s Schaden im Faustkampf\n",
	u"+%d%s Chance, Schläge mit leeren Händen zu blocken\n",	// 30
	u"+%d%s Chance, Schläge mit etwas in der Hand zu blocken\n",
	u"+%d%s Chance, Stichwaffenangriffen auszuweichen\n",
	u"Kann angeschlagenen Gegnern einen Tornadotritt verpassen, der doppelten Schaden anrichtet\n",
	u"Sie erhalten besondere Animationen für den Faustkampf (etwas fernöstlicher)\n",
	u"Keine Boni",
};

STR16 gzIMPNewCharacterTraitsHelpTexts[]=
{
	u"V: Keine Vorteile.\nN: Keine Nachteile.",
	u"V: Ist leistungsfähiger, wenn andere Söldner in der Nähe sind.\nN: Erhält keinen Moralzuwachs, wenn niemand in der Nähe ist.",
	u"V: Ist leistungsfähiger, wenn niemand in der Nähe ist.\nN: Erhält keinen Moralzuwachs, wenn andere Söldner in der Nähe sind.",
	u"V: Die Moral sinkt etwas langsamer und steigt schneller als normal.\nN: Hat eine geringere Chance, Fallen und Minen zu entdecken.",
	u"V: Erhält Boni beim Ausbilden von Milizen und kann besser mit Menschen reden.\nN: Erhält keinen Moralzuwachs für Aktionen anderer Söldner.",
	u"V: Lernt durch eigenes Training und Ausbildung etwas schneller.\nN: Hat weniger Unterdrückungs- und Angstresistenz.",
	u"V: Verbraucht etwas weniger Energie, außer bei medizinischen und technischen Aufgaben sowie einer anspruchsvollen Ausbildung.\nN: Weisheit, Führungskraft, Sprengstoff-, Mechanik- und Medizinkenntnisse entwickeln sich langsamer.",
	u"V: Hat eine leicht erhöhte Trefferchance bei Feuerstößen und richtet etwas mehr Schaden im Nahkampf an.\n   Erhält ein wenig mehr Moralzuwachs beim Töten.\nN: Erledigt Aufgaben, die Geduld erfordern schlechter (Reparatur, Schlösser knacken, Fallen entschärfen, Patientenversorgung und Milizausbildung).",
	u"V: Erhält Boni für Aufgaben, die Geduld erfordern (Reparatur, Schlösser knacken, Fallen entschärfen, Patientenversorgung und Milizausbildung).\nN: Erhält seltener Unterbrechungen im Kampf.",
	u"V: Erhöhte Resistenz gegenüber Unterdrückungsfeuer und Panikanfällen.\nVerliert weniger Moral durch Verwundung oder Todesfälle im Team.\nN: Wird leichter getroffen, und kann seltener Feindfeuer durch schnelle Bewegung ausweichen.",
	u"V: Erhält Moralzuwachs für nichtkämpferische Tätigkeiten (Außnahme: Milizausbildung).\nN: Erhält keinen Moralzuwachs für das Töten von Gegnern.",
	u"V: Hat eine höhere Chance, Statusschäden anzurichten, und kann besonders fiese Wunden verursachen.\n   Erhält mehr Moral für erfolgreiche Statusschäden.\nN: Kann schlechter mit Leuten reden. Die Moral sinkt ohne Kampf schneller.",
	u"V: Ist leistungsfähiger, wenn Söldner des anderen Geschlechts in der Nähe sind.\nN: Die Moral anderer naher Söldner des gleichen Geschlechts steigt langsamer.",
};

STR16 gzIMPDisabilitiesHelpTexts[]=
{
	u"Keine besonderen Einschränkungen.",
	u"Leidet an Atemproblemen und zeigt allgemein schlechtere Leistung in tropischen und Wüstensektoren.",
	u"Erleidet allein in schwierigen Situationen Panikattacken.",
	u"Zeigt schlechtere Leistung unter Tage.",
	u"Kann bei Schwimmversuchen leicht ertrinken.",
	u"Erträgt den Anblick großer Insekten nicht und\nzeigt etwas schlechtere Leistung in Wüsten- oder tropischen oder Sektoren.",
	u"Vergisst manchmal seine Befehle und verliert dadurch im Kampf einen Teil seiner APs.",
	u"Dreht manchmal durch und schießt dabei hin und wieder wild um sich.\nVerliert Moral, wenn das mit der ausgerüsteten Waffe nicht möglich ist.",
	u"Deutlich geringere Hörweite.",
	u"Geringere Sichtweite.",
};

STR16 gzIMPProfileCostText[]=
{
	u"Ein Profil kostet $%d. Genehmigen Sie die Zahlung?",
};

STR16 zGioNewTraitsImpossibleText[]=
{
	u"Sie können das neue Fertigkeitensystem nicht ohne aktiviertem PROFEX-Utility benutzen. Suchen Sie in Ihrer ja2_options.ini den Eintrag: READ_PROFILE_DATA_FROM_XML.",
};
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//@@@:  New string as of March 3, 2000.
STR16	gzIronManModeWarningText[]=
{
	u"Sie haben sich für den Ironman-Modus entschieden. Mit dieser Einstellung können Sie das Spiel nicht speichern, wenn Feinde im Sektor sind. Sind Sie sicher, dass Sie im Ironman-Modus spielen wollen?",
	u"You have chosen SOFT IRON MAN mode. This setting makes the game slightly more challenging as you will not be able to save your game during turn-based combat. This setting will affect the entire course of the game.  Are you sure want to play in SOFT IRON MAN mode?",// TODO.Translate
	u"You have chosen EXTREME IRON MAN mode. This setting makes the game way more challenging as you will be able to save your progress only once per day - at %02d:00. This setting will affect the entire course of the game.  Do you seriously want to play in EXTREME IRON MAN mode?",// TODO.Translate
};

STR16 gzDisplayCoverText[]=
{
	u"Deckung: %d/100 %s, Helligkeit: %d/100",
	u"Waffen-Reichweite: %d/%d Felder, Trefferwahrscheinlichkeit: %d/100",
	u"Waffen-Reichweite: %d/%d Felder, Lauf-Genauigkeit: %d/100",
	u"Deckungsanzeige ausschalten",
	u"Zeige Ansicht für Söldner",
	u"Zeige Gefahrenbereich für Söldner",
	u"Wald", // wanted to use jungle , but wood is shorter in german too (dschungel vs wald)
	u"Stadt",
	u"Wüste",
	u"Schnee", // NOT USED!!!
	u"Wald und Wüste",
	u"Wald und Stadt",
	u"Wald und Schnee",
	u"Wüste und Stadt",
	u"Wüste und Schnee",
	u"Stadt und Schnee",
	u"-", // yes empty for now
	u"Deckung: %d/100, Helligkeit: %d/100",
	u"Footstep volume",// TODO.Translate
	u"Stealth difficulty",// TODO.Translate
	u"Trap level",// TODO.Translate
};


#endif
