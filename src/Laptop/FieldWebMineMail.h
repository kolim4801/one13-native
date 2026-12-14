/* JA2 Native Port mine fund purpose names, payment receipts, and usage reports. */
#ifndef JA2N_FIELD_WEB_MINE_MAIL_H
#define JA2N_FIELD_WEB_MINE_MAIL_H

#include "FieldWebLocale.h"
#include "FieldWebMine.h"

static constexpr const char16_t *field_web_mine_purposes[] = {
    FW_TEXT("medical supplies", "Sanitätsmaterial", "du matériel médical", "środki medyczne", "медикаменты"),
    FW_TEXT("civil repairs", "zivile Reparaturen", "des réparations civiles", "naprawy cywilne", "ремонт для жителей"),
    FW_TEXT("local training", "örtliche Ausbildung", "la formation locale", "szkolenie miejscowych", "местное обучение")
};
static constexpr const char16_t *field_web_mine_receipt_lines[] = {
    FW_TEXT("The clinic sends its thanks. The cupboard can go back to holding bandages instead of a list of things we ran out of.",
            "Die Sanitätsstelle bedankt sich. In den Schrank kommen wieder Verbände statt einer Liste mit Dingen, die fehlen.",
            "Le dispensaire vous remercie. On pourra remettre des pansements dans l'armoire, à la place de la liste de ce qui manque.",
            "Punkt medyczny dziękuje. Do szafki znów trafią bandaże, zamiast listy rzeczy, których zabrakło.",
            "Медпункт благодарит. В шкафу снова будут бинты, а не список того, что закончилось."),
    FW_TEXT("The repair crew sends its thanks. It has agreed to buy parts before it buys another bucket to catch the leak.",
            "Die Werkstatt bedankt sich. Sie hat sich darauf geeinigt, erst Ersatzteile zu kaufen und dann über den nächsten Tropfeimer zu reden.",
            "L'atelier vous remercie. L'équipe achètera des pièces avant de commander un autre seau pour la fuite.",
            "Warsztat dziękuje. Ustalili, że najpierw kupią części, a dopiero potem następne wiadro pod przeciek.",
            "Мастерская благодарит. Договорились купить запчасти, прежде чем покупать ещё одно ведро для протечки."),
    FW_TEXT("The instructors send their thanks. For once the kit can arrive before the first lesson.",
            "Die Ausbilder bedanken sich. Zur Abwechslung kann die Ausrüstung diesmal vor der ersten Stunde eintreffen.",
            "Les instructeurs vous remercient. Pour une fois, le matériel pourra arriver avant le premier cours.",
            "Instruktorzy dziękują. Dla odmiany sprzęt może dotrzeć przed pierwszymi zajęciami.",
            "Инструкторы благодарят. На этот раз снаряжение может прибыть до первого занятия.")
};

static constexpr const char16_t *field_web_mine_usage_reports[3][4] = {
    {
        FW_TEXT("Clinic log: restocked dressings, antibiotics, and malaria pills; fewer miners working with dirty rags.",
                "Sanitätsbericht: Verbände, Antibiotika und Malariatabletten aufgefüllt; weniger Kumpel mit dreckigen Lappen.",
                "Dispensaire : pansements, antibiotiques et antipaludiques rachetés ; moins de mineurs avec des chiffons sales.",
                "Raport kliniki: uzupełniono opatrunki, antybiotyki i leki na malarię; mniej górników chodzi w brudnych szmatach.",
                "Отчет медпункта: пополнены бинты, антибиотики и таблетки от малярии; меньше шахтеров ходит в грязных тряпках."),
        FW_TEXT("Dispensary note: settled the nurse's back pay and bought cold packs plus burn salve for shaft crews.",
                "Praxisnotiz: Rückständigen Lohn der Schwester bezahlt und Kühlpacks samt Brandsalbe für die Grube geholt.",
                "Note du poste de soins : salaire de l'infirmière payé, poches froides et baume contre les brûlures livrés.",
                "Notatka ambulatorium: spłacono zaległą pensję pielęgniarki, kupiono okłady i maść na oparzenia dla szybów.",
                "Записка медсестры: закрыли долг по жалованью и купили охлаждающие пакеты с мазью от ожогов для смен."),
        FW_TEXT("Medical crate cleared: tetanus shots, iodine, and clean suture thread beat army customs this month.",
                "Kiste eingetroffen: Tetanusspritzen, Jod und sauberes Nahtgarn sind diesmal am Zoll vorbeigekommen.",
                "Caisse médicale reçue : vaccins antitétaniques, iode et fil de suture ont évité la douane ce mois-ci.",
                "Skrzynia dotarła: szczepionki na tężec, jodyna i czyste nici ominęły w tym miesiącu posterunki celne.",
                "Ящик доставлен: противостолбнячные уколы, йод и чистые нити в этом месяце миновали таможню."),
        FW_TEXT("Ward update: replaced rusted scalpels and stocked fever powder so gauze stops being rationed by the inch.",
                "Stationsbericht: Rostige Skalpelle ersetzt und Fieberpulver besorgt, damit Mull nicht zentimeterweise zählt.",
                "Bilan du service : scalpels rouillés remplacés et poudre fébrifuge en stock, fini les compresses rationnées.",
                "Raport oddziału: wymieniono zardzewiałe skalpele i kupiono proszki na gorączkę; koniec wydzielania gazy.",
                "Сводка палаты: заменили ржавые скальпели и взяли порошок от жара, чтобы бинты не резали по сантиметрам.")
    },
    {
        FW_TEXT("Works log: patched two leaking cisterns and timbered the pump shed before the rains washed it out.",
                "Bauprotokoll: Zwei lecke Zisternen geflickt und das Pumpenhaus vor dem nächsten Regen abgestützt.",
                "Journal des travaux : deux citernes colmatées et l'abri de pompe étayé avant les pluies.",
                "Dziennik robót: załatano dwie cieknące cysterny i podparto szopę pomp przed ulewami.",
                "Журнал ремонта: заделали две протекающие цистерны и укрепили насосную до начала дождей."),
        FW_TEXT("Smithy bill: bought sheet tin, pipe joints, and roof nails to close the hole above the bakery oven.",
                "Schmiederechnung: Blech, Rohrstücke und Dachnägel für das Loch über dem Backofen gekauft.",
                "Facture de la forge : tôle, raccords et clous de toiture pour boucher le trou sur le fournil.",
                "Rachunek kuźni: kupiono blachę, złączki i gwoździe dachowe na dziurę nad piekarnikiem.",
                "Счет кузницы: куплены жесть, муфты для труб и кровельные гвозди для дыры над пекарней."),
        FW_TEXT("Road sheet: filled axle-breaking craters between the pit gate and market square with crushed slag.",
                "Straßenbericht: Achsenbrecher-Schlaglöcher zwischen Grubentor und Marktplatz mit Schlacke verfüllt.",
                "Fiche voirie : nids-de-poule entre la grille de la mine et le marché comblés au mâchefer.",
                "Karta drogowa: zasypano tłuczniem wyrwy łamiące osie między bramą kopalni a rynkiem.",
                "Дорожный лист: засыпали шлаком ямы от ворот шахты до рынка, где ломались оси повозок."),
        FW_TEXT("Maintenance note: rewound the water pump motor and bolted loose planks on the creek bridge.",
                "Wartungsnotiz: Pumpenmotor neu gewickelt und lockere Bohlen auf der Bachbrücke verschraubt.",
                "Note d'entretien : moteur de pompe rebobiné et madriers du pont sur le ruisseau boulonnés.",
                "Notatka serwisu: przewinięto silnik pompy wody i przykręcono luźne deski mostku nad potokiem.",
                "Заметка механика: перемотали мотор водяного насоса и закрепили расшатанные доски мостика у ручья.")
    },
    {
        FW_TEXT("Militia roster: bought dry boots, cleaning rods, and slings so sentries stop sharing one rifle.",
                "Milizliste: Trockene Stiefel, Putzstöcke und Riemen besorgt, damit Wachen kein Gewehr mehr teilen müssen.",
                "Registre milice : bottes sèches, baguettes et bretelles achetées pour ne plus partager un seul fusil.",
                "Lista milicji: kupiono suche buty, wyciory i pasy, żeby wartownicy nie pożyczali sobie jednego karabinu.",
                "Список ополчения: куплены сухие сапоги, шомпола и ремни, чтобы часовые не делили одну винтовку."),
        FW_TEXT("Drill yard bill: paid veteran instructors to teach sight picture, jam clearing, and muzzle discipline.",
                "Übungsplatz: Erfahrene Ausbilder für Visierbild, Störungsbeseitigung und Mündungsdisziplin bezahlt.",
                "Terrain d'exercice : anciens payés pour enseigner visée, incidents de tir et contrôle du canon.",
                "Plac ćwiczeń: opłacono weteranów od nauki celowania, usuwania zacięć i panowania nad lufą.",
                "Счет стрельбища: оплатили бывалых инструкторов за обучение прицелу, устранению задержек и работе со стволом."),
        FW_TEXT("Training kit: picked up compasses, whistles, and slates; half the recruits now find north from the bar.",
                "Ausbildungspaket: Kompasse, Pfeifen und Tafeln; die Hälfte findet jetzt Norden ohne Kneipenschild.",
                "Lot instruction : boussoles, sifflets et ardoises ; la moitié distingue déjà le nord du bar.",
                "Zestaw szkoleniowy: kompasy, gwizdki i tabliczki; połowa rekrutów odróżnia już północ od baru.",
                "Учебный набор: взяли компасы, свистки и доски; половина новобранцев уже отличает север от кабака."),
        FW_TEXT("Watch update: issued ear protection, paper targets, and dummy rounds for warehouse reload drills.",
                "Wachbericht: Gehörschutz, Papierscheiben und Exerzierpatronen für Ladeübungen am Lagerhaus ausgegeben.",
                "Point garde : bouchons d'oreille, cibles papier et cartouches d'exercice distribués pour les rechargements.",
                "Raport warty: wydano ochronniki słuchu, tarcze i zbijaki do ćwiczeń przeładowania pod magazynem.",
                "Отчет караула: выдали защиту для ушей, мишени и учебные патроны для тренировки перезарядки у склада.")
    }
};

static inline const char16_t *field_web_mine_usage_report(unsigned goal, unsigned mine, uint32_t due)
{
    const unsigned bucket = goal <= FIELD_WEB_MINE_TRAINING ? goal : 0u;
    return field_web_mine_usage_reports[bucket][((due / 43200u) + mine) % 4u];
}

#endif
