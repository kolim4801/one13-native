/* JA2 Native Port posts from campaign contacts after their native encounter. */
#ifndef JA2N_FIELD_WEB_CONTACTS_H
#define JA2N_FIELD_WEB_CONTACTS_H

enum FieldWebContactRole { CONTACT_LOCAL, CONTACT_RELAY, CONTACT_TRADER, CONTACT_MEDIC,
                           CONTACT_GUIDE, CONTACT_VETERAN };

struct FieldWebContact {
    const char *campaign;
    UINT8 profile;
    const CHAR16 *nickname;
    const CHAR16 *localized_nickname;
    FieldWebContactRole role;
};

bool FieldWebContactMet(const FieldWebContact &contact);

static const FieldWebContact forum_contacts[] = {
    {"arulco-revisited", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"ja2-113", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tracona-expanded", 73, u"Betty", u"Бетти", CONTACT_TRADER},
    {"tracona-ub", 73, u"Betty", u"Бетти", CONTACT_TRADER},
    {"ub-b2b", 66, u"Dynamo", u"Динамо", CONTACT_LOCAL},
    {"ub-shady-job", 76, u"Sergei", u"Сергей", CONTACT_LOCAL},
    {"ub-sierra-gorda", 69, u"Vince", u"Винс", CONTACT_MEDIC},
    {"ub-sog69", 66, u"Taylor", u"Тейлор", CONTACT_VETERAN},
    {"tc-urban-chaos", 59, u"Rosebud", u"Роузбад", CONTACT_GUIDE},
    {"tc-vengeance", 59, u"Sparky", u"Спарки", CONTACT_LOCAL},
    {"tc-wildfire", 89, u"Angel", u"Ангел", CONTACT_TRADER},
    {"tc-deidranna-lives", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tc-arulco-vacations", 65, u"Betty", u"Бетти", CONTACT_TRADER},
    {"tc-night-ops", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tc-aimnas", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tc-afs", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tc-renegade-republic", 60, u"Dimitri", u"Димитрий", CONTACT_LOCAL},
    {"tc-biohazard", 118, u"John", u"Джон", CONTACT_LOCAL},
    {"tc-bloody-grounds", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tc-fight-for-freedom", 138, u"Waldo", u"Вальдо", CONTACT_TRADER},
    {"tc-sweet-revenge", 60, u"Dimitri", u"Димитрий", CONTACT_LOCAL},
    {"tc-san-amaro", 57, u"Miguel", u"Мигель", CONTACT_LOCAL},
    {"ub-hard-to-die", 76, u"Jerry", u"Джерри", CONTACT_LOCAL},
    {"ub-rubicon", 79, u"Oskar", u"Оскар", CONTACT_LOCAL},
    {"tc-legion2", 101, u"Fatima", u"Фатима", CONTACT_LOCAL},
    {"tc-metavira", 137, u"Brenda", u"Бренда", CONTACT_LOCAL},
    {"ub-critical-edge", 76, u"Jerry", u"Джерри", CONTACT_RELAY},
    {"arulco-revisited", 57, u"Miguel", u"Мигель", CONTACT_LOCAL},
    {"arulco-revisited", 59, u"Ira", u"Ира", CONTACT_MEDIC},
    {"tc-metavira", 136, u"Jack", u"Джек", CONTACT_LOCAL},
    {"tc-urban-chaos", 57, u"Rude Dog", u"Руд Дог", CONTACT_VETERAN},
    {"tc-urban-chaos", 66, u"Skitz", u"Скитц", CONTACT_VETERAN},
    {"tc-renegade-republic", 101, u"Galya", u"Галя", CONTACT_TRADER},
};

struct FieldWebContactPost {
    const CHAR16 *subject;
    const CHAR16 *message;
};

static const FieldWebContactPost contact_posts[] = {
    {FW_TEXT("A word after our meeting", "Noch ein Wort zu unserem Treffen", "Un mot après notre rencontre", "Słowo po spotkaniu", "Пара слов после встречи"),
     FW_TEXT("We spoke in person. If you have word for our people, leave it here without names. I can make sure it reaches someone.",
             "Wir haben persönlich gesprochen. Wenn ihr etwas für unsere Leute habt, schreibt es hier ohne Namen. Ich gebe es weiter.",
             "On s'est parlé de vive voix. Si vous avez un mot pour les nôtres, laissez-le ici sans noms. Je le ferai passer.",
             "Rozmawialiśmy osobiście. Jeśli macie wiadomość dla naszych ludzi, zostawcie ją tu bez nazwisk. Przekażę ją dalej.",
             "Мы говорили лично. Если есть весть для наших, оставьте её здесь без имён. Я передам.")},
    {FW_TEXT("Keep the lines clear", "Haltet die Leitung frei", "Laissez la ligne libre", "Zostawcie wolną linię", "Держите линию свободной"),
     FW_TEXT("Use this board for the long version. On the radio, give me the facts and leave room for the next person.",
             "Die lange Fassung könnt ihr hier schreiben. Über Funk brauche ich die Fakten und Platz für die nächste Meldung.",
             "Gardez la version longue pour ce forum. À la radio, donnez-moi les faits et laissez la place au suivant.",
             "Dłuższą wersję zostawcie tutaj. Przez radio podawajcie fakty i zostawcie czas następnej osobie.",
             "Подробности пишите здесь. По радио давайте факты и оставляйте эфир следующему.")},
    {FW_TEXT("Ask before you send a truck", "Fragt, bevor der Laster losfährt", "Demandez avant d'envoyer le camion", "Zapytajcie, zanim ruszy wóz", "Спросите, прежде чем слать грузовик"),
     FW_TEXT("I can check what's on hand. Write what you actually need before you pay someone to bring the wrong thing.",
             "Ich kann nachsehen, was da ist. Schreibt euren Bedarf, bevor ihr jemanden für die falsche Kiste bezahlt.",
             "Je peux vérifier les stocks. Dites ce qu'il vous faut avant de payer quelqu'un pour livrer la mauvaise caisse.",
             "Sprawdzę, co mamy. Napiszcie, czego potrzeba, zanim zapłacicie za przywiezienie złej skrzyni.",
             "Могу проверить запасы. Напишите, что нужно, пока не заплатили за доставку не того ящика.")},
    {FW_TEXT("Make room for supplies", "Platz für Sanitätsmaterial", "De la place pour les soins", "Miejsce na zapasy medyczne", "Освободите место для медикаментов"),
     FW_TEXT("Keep medical requests in one thread and spare the names. I'll tell you which supplies we should put first.",
             "Sammelt die Sanitätsanfragen hier und lasst die Namen weg. Ich sage euch, welches Material Vorrang hat.",
             "Regroupez les demandes médicales ici, sans noms. Je dirai quelles fournitures passent en premier.",
             "Zbierajcie prośby medyczne w tym wątku, bez nazwisk. Powiem, które zapasy są najpilniejsze.",
             "Собирайте медицинские заявки здесь, без имён. Скажу, какие запасы нужны в первую очередь.")},
    {FW_TEXT("Describe what you saw", "Beschreibt, was ihr gesehen habt", "Décrivez ce que vous avez vu", "Opiszcie, co widzieliście", "Опишите, что видели"),
     FW_TEXT("Tell me what you saw on the ground, not what the old map promises. I'll use that the next time we talk routes.",
             "Sagt mir, was ihr draußen gesehen habt. Beim nächsten Gespräch über die Route nehme ich lieber das als die alte Karte.",
             "Dites-moi ce que vous avez vu sur le terrain. J'en tiendrai compte la prochaine fois qu'on parlera du trajet.",
             "Powiedzcie, co widzieliście na miejscu. Przy następnej rozmowie o trasie wezmę to pod uwagę.",
             "Расскажите, что видели на месте. Учту это, когда в следующий раз будем обсуждать маршрут.")},
    {FW_TEXT("For the next team", "Für das nächste Team", "Pour la prochaine équipe", "Dla następnej drużyny", "Для следующего отряда"),
     FW_TEXT("Keep a short account of what worked. The next team needs that more than it needs the part where we looked good.",
             "Schreibt kurz auf, was funktioniert hat. Das hilft dem nächsten Team mehr als der Teil, in dem wir gut aussehen.",
             "Notez brièvement ce qui a marché. La prochaine équipe en a plus besoin que du passage où on a fière allure.",
             "Zapiszcie krótko, co zadziałało. Następnej drużynie przyda się to bardziej niż fragment, w którym dobrze wypadliśmy.",
             "Коротко запишите, что сработало. Следующему отряду это нужнее той части, где мы хорошо выглядим.")},
};

#endif
