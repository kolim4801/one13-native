/* JA2 Native Port responses for individually reviewed campaign mail. */
#ifndef JA2N_EMAIL_REPLIES_H
#define JA2N_EMAIL_REPLIES_H

#include "FieldWebLocale.h"
#include "FieldWebConduct.h"
#include "EmailOriginalFollowups.h"

struct EmailReplyOptions {
    int conduct;
    const char16_t *choice[FIELD_WEB_CONDUCT_TONE_COUNT];
};

struct OriginalEmailReply {
    uint16_t offset;
    uint16_t length;
    uint64_t signature;
    uint64_t alternateSignature;
    OriginalFollowupId followup;
    EmailReplyOptions options;
};

#ifndef JA2UB
static constexpr OriginalEmailReply originalEmailReplies[] = {
    {ENRICO_CONGRATS, ENRICO_CONGRATS_LENGTH, UINT64_C(0x5b436d2266ea5ca8), UINT64_C(0xc6d963d14e131284), ORIGINAL_FOLLOWUP_ARRIVAL,
     {FIELD_WEB_CONDUCT_CONTACT, {
        FW_TEXT("I'll find Miguel and put the letter in his hands. You'll hear from me once he has it.",
                "Ich suche Miguel und gebe ihm den Brief persönlich. Sobald er ihn hat, melde ich mich.",
                "Je trouverai Miguel et lui remettrai la lettre en main propre. Je vous tiendrai au courant.",
                "Znajdę Miguela i wręczę mu list osobiście. Odezwę się, kiedy go dostanie.",
                "Найду Мигеля и передам письмо лично. Как только оно будет у него, сообщу."),
        FW_TEXT("I'll get it to Miguel. I assume this is the sort of delivery where nobody signs for the parcel.",
                "Ich bringe ihn zu Miguel. Ich nehme an, bei dieser Zustellung besteht keiner auf einer Unterschrift.",
                "Je la remettrai à Miguel. J'imagine que la livraison se fait sans signature.",
                "Dostarczę list Miguelowi. Rozumiem, że tym razem obędzie się bez pokwitowania.",
                "Письмо доставлю. Как я понимаю, расписка о вручении в данном случае не требуется."),
        FW_TEXT("It's in my inside pocket. I told the squad it's the only part of the plan we can't afford to lose.",
                "Er steckt in meiner Innentasche. Ich habe der Truppe gesagt, dass wir uns den Verlust dieses Teils vom Plan nicht leisten können.",
                "Elle est dans ma poche intérieure. J'ai dit à l'équipe que c'était la seule partie du plan qu'on ne pouvait pas se permettre de perdre.",
                "List mam w wewnętrznej kieszeni. Oddział wie, że to jedyna część planu, której nie wolno nam zgubić.",
                "Письмо во внутреннем кармане. Отряд знает, что это единственная часть плана, которую нам нельзя потерять."),
        FW_TEXT("Thank you, Enrico. I'll make sure Miguel knows who it came from before I ask him for anything.",
                "Danke, Enrico. Miguel soll erst erfahren, von wem der Brief kommt. Dann bitte ich ihn um Hilfe.",
                "Merci, Enrico. Je dirai à Miguel de qui vient la lettre avant de lui demander quoi que ce soit.",
                "Dziękuję, Enrico. Zanim o cokolwiek poproszę Miguela, powiem mu, od kogo jest list.",
                "Спасибо, Энрико. Прежде чем о чём-то просить Мигеля, скажу ему, от кого письмо.")
    }}},
    {ENRICO_MIGUEL, ENRICO_MIGUEL_LENGTH, UINT64_C(0xcc0d64700bea79b5), UINT64_C(0x07efe190bd4a3253), ORIGINAL_FOLLOWUP_MIGUEL,
     {FIELD_WEB_CONDUCT_VICTORY, {
        FW_TEXT("I'll pass that on to Miguel in person. I'll leave the rest of the report for the next dispatch.",
                "Ich richte Miguel das persönlich aus. Den restlichen Bericht schicke ich mit der nächsten Meldung.",
                "Je transmettrai votre message à Miguel en personne. Le reste attendra le prochain rapport.",
                "Przekażę to Miguelowi osobiście. Resztę opiszę w następnym raporcie.",
                "Передам Мигелю ваши слова лично. Остальное оставлю для следующего донесения."),
        FW_TEXT("I'll tell him. At this rate, I'm going to owe myself back pay as a postman.",
                "Richte ich aus. Wenn das so weitergeht, muss ich mir rückwirkend Postbotenlohn zahlen.",
                "Je lui dirai. À ce rythme, je vais finir par me devoir des arriérés de facteur.",
                "Powiem mu. W tym tempie sam sobie będę musiał wypłacić zaległą pensję listonosza.",
                "Передам. Такими темпами скоро придётся самому себе платить за работу почтальоном."),
        FW_TEXT("I'll do my best. That man can make me feel underdressed just by standing in his own basement.",
                "Ich geb mir Mühe. Der Mann steht im eigenen Keller und schafft es trotzdem, dass ich mich falsch angezogen fühle.",
                "Je ferai de mon mieux. Même debout dans sa cave, cet homme arrive à me faire regretter de ne pas avoir mis une cravate.",
                "Zrobię, co mogę. Wystarczy, że stanie we własnej piwnicy, a ja już żałuję, że nie włożyłem krawata.",
                "Постараюсь. Ему достаточно встать посреди собственного подвала, и я уже жалею, что не надел галстук."),
        FW_TEXT("Of course. Some things ought to come from an old friend. I'll make sure he hears your words as you meant them.",
                "Natürlich. Manches muss man von einem alten Freund hören. Ich richte es ihm so aus, wie Sie es gemeint haben.",
                "Bien sûr. Certaines choses doivent venir d'un vieil ami. Je veillerai à lui transmettre vos mots dans le bon esprit.",
                "Oczywiście. Pewne rzeczy trzeba usłyszeć od starego przyjaciela. Przekażę mu dokładnie to, co chciał Pan powiedzieć.",
                "Конечно. Некоторые вещи важно услышать от старого друга. Я передам ваши слова как следует.")
    }}},
    {ENRICO_SETBACK, ENRICO_SETBACK_LENGTH, UINT64_C(0xc1995cb373feb7e6), UINT64_C(0xcebb6ce6205ee9b4), ORIGINAL_FOLLOWUP_SETBACK,
     {FIELD_WEB_CONDUCT_LOSS, {
        FW_TEXT("We're reviewing what went wrong. I'll send you a verified report after I've spoken to the squad.",
                "Wir klären, was schiefgelaufen ist. Sobald ich mit der Truppe gesprochen habe, schicke ich einen geprüften Bericht.",
                "Nous cherchons où ça a dérapé. Je vous enverrai un rapport vérifié après avoir parlé à l'équipe.",
                "Sprawdzamy, co poszło źle. Wyślę sprawdzony raport, gdy porozmawiam z oddziałem.",
                "Разбираемся, что пошло не так. Как поговорю с отрядом, пришлю проверенные сведения."),
        FW_TEXT("Understood. I'll ask the quartermaster if resolve comes in crates. We're out of the small tins.",
                "Verstanden. Ich frage den Quartiermeister, ob es Entschlossenheit auch kistenweise gibt. Die kleinen Dosen sind aus.",
                "Compris. Je vais demander à l'intendant si le courage se livre par caisses. On a fini les petites boîtes.",
                "Rozumiem. Zapytam kwatermistrza, czy odwaga jest na skrzynki. Małe puszki już wyszły.",
                "Принято. Спрошу у завхоза, выдают ли решимость ящиками. Мелкие банки кончились."),
        FW_TEXT("I can replace the equipment. The people will take a little longer. I'll send you the figures.",
                "Die Ausrüstung kann ich ersetzen. Bei den Leuten dauert's etwas länger. Ich schicke Ihnen die Zahlen.",
                "Le matériel, je peux le remplacer. Les gens, ça prendra un peu plus de temps. Je vous enverrai les chiffres.",
                "Sprzęt da się zastąpić. Z ludźmi potrwa to trochę dłużej. Podeślę liczby.",
                "Снаряжение заменим. С людьми чуть дольше. Цифры пришлю."),
        FW_TEXT("Thank you. I'll check in with everyone before we talk about going back. They deserve that much.",
                "Danke. Bevor wir über den Rückweg reden, frage ich jeden, wie es ihm geht. Das haben sie verdient.",
                "Merci. Avant de parler d'y retourner, je prendrai des nouvelles de chacun. Ils méritent bien ça.",
                "Dziękuję. Zanim zaczniemy mówić o powrocie, dowiem się, jak się wszyscy trzymają. Tyle im się należy.",
                "Спасибо. Прежде чем обсуждать возвращение, поговорю с каждым и узнаю, как они. Они это заслужили.")
    }}}
};
#endif

#endif
