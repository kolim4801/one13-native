/* JA2 Native Port original forum text. Keep post IDs stable across releases. */
#ifndef JA2N_FIELD_WEB_FORUM_H
#define JA2N_FIELD_WEB_FORUM_H

#include "FieldWebLocale.h"
#include <cstdint>

struct FieldWebForumPost {
    int id;
    unsigned voice;
    const CHAR16 *subject;
    const CHAR16 *body;
};

struct FieldWebForumLocalPost {
    const char *campaign;
    unsigned voice;
    const CHAR16 *subject;
    const CHAR16 *body;
    uint16_t reply_content = 0;
};

static const FieldWebForumPost forum_posts[] = {
#include "FieldWebForumAmbient.inc"
    {1035, 0,
     FW_TEXT("Protective envelope", "Schutzumschlag", "Enveloppe de protection", "Koperta ochronna", "Защитный конверт"),
     FW_TEXT("The return envelope is waterproof. If the kit goes under, we can still tell headquarters it was issued.",
             "Der Rückumschlag ist wasserdicht. Falls die Ausrüstung absäuft, können wir der Zentrale noch melden, dass sie ausgegeben wurde.",
             "L'enveloppe de retour est étanche. Si le matériel coule, on pourra encore dire au QG qu'il a bien été distribué.",
             "Koperta zwrotna jest wodoodporna. Jeśli sprzęt utonie, nadal możemy zameldować, że został wydany.",
             "Конверт для отчёта водонепроницаемый. Если снаряжение утонет, штаб всё равно узнает, что мы его выдали.")},
    {1036, 1,
     FW_TEXT("Two spare bolts", "Zwei Schrauben übrig", "Deux boulons en trop", "Dwie śruby w zapasie", "Два лишних болта"),
     FW_TEXT("It runs better and I have two bolts left. One of those statements is going into the maintenance book.",
             "Er läuft besser und ich habe zwei Schrauben übrig. Eine der beiden Aussagen kommt ins Wartungsbuch.",
             "Ça tourne mieux et il me reste deux boulons. Une seule des deux nouvelles ira dans le carnet d'entretien.",
             "Chodzi lepiej i zostały mi dwie śruby. Tylko jedna z tych informacji trafi do książki serwisowej.",
             "Работает лучше, и осталось два болта. В журнал я запишу только одну из этих новостей.")},
    {1037, 2,
     FW_TEXT("Emergency frequency", "Notfrequenz", "Fréquence de secours", "Częstotliwość alarmowa", "Аварийная частота"),
     FW_TEXT("The emergency frequency is for emergencies. If the kettle is empty, do what the rest of us do and swear off air.",
             "Die Notfrequenz ist für Notfälle. Ist der Kessel leer, flucht wie alle anderen bei ausgeschaltetem Funk.",
             "La fréquence de secours est réservée aux urgences. Si la bouilloire est vide, jurez comme nous, hors antenne.",
             "Częstotliwość alarmowa jest na wypadek zagrożenia. Pusty czajnik można przekląć poza anteną.",
             "Аварийная частота для аварий. Если чайник пуст, ругайтесь, как все, при выключенной рации.")},
    {1038, 3,
     FW_TEXT("One clean towel", "Ein sauberes Handtuch", "Une serviette propre", "Jeden czysty ręcznik", "Одно чистое полотенце"),
     FW_TEXT("The towel in my kit is clean. I need everyone who read that as an invitation to reread the first four words.",
             "Das Handtuch in meiner Tasche ist sauber. Wer darin eine Einladung sieht, liest den Satz bitte von vorne.",
             "La serviette dans ma trousse est propre. Ceux qui y voient une invitation peuvent relire le début de la phrase.",
             "Ręcznik w mojej torbie jest czysty. Kto uważa to za zaproszenie, niech jeszcze raz przeczyta początek zdania.",
             "Полотенце в моей сумке чистое. Кто прочёл это как приглашение, перечитайте начало предложения.")},
    {1039, 0,
     FW_TEXT("Invoice for the rain", "Rechnung für Regen", "Facture pour la pluie", "Faktura za deszcz", "Счёт за дождь"),
     FW_TEXT("Someone listed the rain as hired transport. Put down how many people it delivered before accounts reads it.",
             "Jemand hat den Regen als Miettransport eingetragen. Schreibt dazu, wie viele Leute er gebracht hat, bevor es die Buchhaltung liest.",
             "Quelqu'un a déclaré la pluie en transport loué. Notez le nombre de passagers avant que la compta ne lise ça.",
             "Ktoś rozliczył deszcz jako wynajęty transport. Dopiszcie liczbę pasażerów, zanim zobaczy to księgowość.",
             "Кто-то провёл дождь как наёмный транспорт. Укажите число пассажиров, пока это не прочла бухгалтерия.")},
    {1040, 1,
     FW_TEXT("The vice is ours", "Schraubstock gefunden", "Notre étau est revenu", "Imadło wróciło", "Тиски вернулись"),
     FW_TEXT("Got our vice back from the yard. I could tell it was ours by the jaw somebody filed flat to fix the other jaw.",
             "Der Schraubstock ist wieder da. Ich hab ihn an der Backe erkannt, die jemand für die andere Backe flach gefeilt hat.",
             "J'ai récupéré notre étau. Reconnaissable au mors que quelqu'un a limé pour réparer l'autre mors.",
             "Odzyskałem imadło. Poznałem je po szczęce, którą ktoś spiłował na płasko, żeby naprawić drugą.",
             "Нашёл наши тиски. Узнал по губке, которую кто-то спилил начисто, чтобы починить другую.")},
    {1041, 2,
     FW_TEXT("Test message #3", "Testmeldung Nr. 3", "Message d'essai no 3", "Wiadomość próbna nr 3", "Пробное сообщение № 3"),
     FW_TEXT("The test message worked. The angry reply telling me to try the other frequency worked even better.",
             "Die Testmeldung kam an. Noch besser kam die wütende Antwort durch, ich soll die andere Frequenz nehmen.",
             "Le message d'essai est passé. La réponse furieuse me disant de changer de fréquence est encore mieux passée.",
             "Wiadomość próbna dotarła. Jeszcze lepiej dotarła wściekła odpowiedź, żebym spróbował innej częstotliwości.",
             "Пробное сообщение прошло. Возмущённый совет перейти на другую частоту прошёл ещё лучше.")},
    {1042, 3,
     FW_TEXT("No, it's the same thumb", "Doch, derselbe Daumen", "Si, c'est le même pouce", "To ten sam kciuk", "Да, это тот же палец"),
     FW_TEXT("If you have to think about which thumb I told you to rest, put the hammer down while you're thinking.",
             "Wenn du überlegen musst, welchen Daumen ich dir zu schonen geraten habe, leg beim Nachdenken den Hammer weg.",
             "Si tu hésites sur le pouce que je t'ai dit de ménager, pose le marteau le temps d'y réfléchir.",
             "Jeśli się zastanawiasz, który kciuk kazałem ci oszczędzać, odłóż młotek na czas namysłu.",
             "Если думаешь, какой палец я велел поберечь, положи молоток, пока думаешь.")},
};

static const FieldWebForumLocalPost forum_local_posts[] = {
#include "FieldWebForumLocal.inc"
};

static const CHAR16 *const forum_authors[] = {u"SpareChange", u"HalfInch", u"NineVolt", u"ColdCoffee"};
enum { FIELD_WEB_LOCAL_POST = 2000 };
static_assert(sizeof forum_posts / sizeof *forum_posts >= 40, "ten full forum rotations");

#endif
