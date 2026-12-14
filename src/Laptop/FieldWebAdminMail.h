/* Modified 2026-12-12 by the JA2 Native Port contributors: original forum-admin and field correspondence. */
#ifndef JA2N_FIELD_WEB_ADMIN_MAIL_H
#define JA2N_FIELD_WEB_ADMIN_MAIL_H

#include "EmailReplies.h"

static constexpr const CHAR16 *fieldWebAdminSender =
    FW_TEXT("Forum Admin", "Forum-Admin", "Admin. forum", "Admin forum", "Админ форума");

static constexpr const CHAR16 *drassenAdminReplySubject =
    FW_TEXT("Re: Missed pickup in Drassen", "Re: Abholung in Drassen verpasst", "Re : Retrait manqué à Drassen",
            "Odp.: Pominięty odbiór w Drassen", "Ответ: Пропущенная выдача в Драссене");

struct FieldWebAdminMailText
{
    const CHAR16 *subject;
    const CHAR16 *body;
};

static constexpr FieldWebAdminMailText fieldWebAdminMail[] = {
    {
        FW_TEXT("A word about your post", "Dein Forumsbeitrag", "Ton message sur le forum", "W sprawie twojego wpisu", "О твоём сообщении"),
        FW_TEXT("I read your reply. Answer the question first next time. The board is out of spare patience, and Supply says it's on back order.",
                "Ich habe deine Antwort gelesen. Beantworte nächstes Mal zuerst die Frage. Unsere Geduld ist aus. Der Nachschub hat Lieferverzug gemeldet.",
                "J'ai lu ta réponse. La prochaine fois, réponds d'abord à la question. Le forum est à court de patience et le ravitaillement annonce du retard.",
                "Czytałem twój wpis. Następnym razem najpierw odpowiedz na pytanie. Cierpliwość na forum się skończyła, a magazyn odłożył dostawę.",
                "Я прочитал твой ответ. В следующий раз начни с ответа на вопрос. Терпение на форуме кончилось. Склад обещает, что оно будет позже.")
    },
    {
        FW_TEXT("About the casualty thread", "Zum Beitrag über die Verluste", "Au sujet du fil sur les pertes", "W sprawie wątku o stratach", "О ветке с потерями"),
        FW_TEXT("People read that thread to find out who is coming back. Give them a corner of the board where they can do that in peace. Save the jokes for the supply thread.",
                "Dort lesen Leute nach, wer zurückkommt. Lass ihnen auf dem Forum einen Ort, an dem sie das in Ruhe tun können. Heb dir die Witze für den Nachschub auf.",
                "Les gens lisent ce fil pour savoir qui rentrera. Laisse-leur un coin tranquille où trouver cette réponse. Garde tes plaisanteries pour le fil du ravitaillement.",
                "Ludzie czytają ten wątek, żeby się dowiedzieć, kto wróci. Daj im na forum miejsce, gdzie mogą to sprawdzić w spokoju. Żarty zachowaj na wątek o zaopatrzeniu.",
                "Люди читают ту ветку, чтобы узнать, кто вернётся. Оставь им уголок форума, где они могут узнать это спокойно. Шутки прибереги для ветки о снабжении.")
    },
    {
        FW_TEXT("A recommendation from the board", "Eine Empfehlung vom Forum", "Une recommandation du forum", "Polecenie od forum", "Рекомендация форума"),
        FW_TEXT("The regulars are backing your crew. You've earned a recommendation. When readers ask how they can help, I'll point them toward your support project.",
                "Die Stammleser stehen hinter deinem Team. Ihr habt euch eine Empfehlung verdient. Wenn jemand helfen möchte, verweise ich auf euer Unterstützerprojekt.",
                "Les habitués soutiennent ton équipe. Vous avez mérité une recommandation. Si des lecteurs veulent aider, je les dirigerai vers votre projet de soutien.",
                "Stali bywalcy są po stronie twojej ekipy. Zasłużyliście na polecenie. Gdy czytelnicy zapytają, jak pomóc, wskażę im waszą akcję wsparcia.",
                "Завсегдатаи за ваш отряд. Вы заслужили рекомендацию. Если читатели спросят, чем помочь, направлю их к вашему проекту поддержки.")
    },
    {
        FW_TEXT("Readers are asking questions", "Die Leser haben Fragen", "Les lecteurs posent des questions", "Czytelnicy zadają pytania", "У читателей вопросы"),
        FW_TEXT("Some readers who were ready to back your crew have started asking questions. Send a straight account of the last few jobs. Give me something I can tell them.",
                "Einige Leser, die euer Team unterstützen wollten, haben Fragen. Schick mir einen nüchternen Bericht über die letzten Einsätze. Dann kann ich ihnen antworten.",
                "Des lecteurs qui comptaient soutenir ton équipe commencent à poser des questions. Envoie un compte rendu franc de vos dernières missions. Je pourrai leur répondre.",
                "Niektórzy czytelnicy, którzy chcieli was wspierać, zaczęli zadawać pytania. Przyślij uczciwy opis ostatnich zleceń. Przyda mi się odpowiedź dla nich.",
                "Некоторые читатели собирались вас поддержать, а теперь задают вопросы. Пришли честный отчёт о последних заданиях. Мне нужно что-то им ответить.")
    },
    {
        FW_TEXT("Recommendation withdrawn", "Empfehlung zurückgezogen", "Recommandation retirée", "Cofnięcie polecenia", "Рекомендация отозвана"),
        FW_TEXT("I'm withdrawing the board's recommendation. People contribute to get crews back on their feet. Give them a reason to think it's worth another try.",
                "Ich ziehe die Empfehlung des Forums zurück. Die Leute helfen, damit Teams wieder auf die Beine kommen. Gib ihnen einen Grund für einen neuen Versuch.",
                "Je retire la recommandation du forum. Les gens donnent pour remettre les équipes sur pied. Donne-leur une raison de vous accorder une nouvelle chance.",
                "Cofam polecenie forum. Ludzie wpłacają, żeby ekipy wróciły do formy. Daj im powód, by spróbowali jeszcze raz.",
                "Я отзываю рекомендацию форума. Люди помогают, чтобы отряды встали на ноги. Дай им повод попробовать снова.")
    },
    {
        FW_TEXT("Missed pickup in Drassen", "Abholung in Drassen verpasst", "Retrait manqué à Drassen", "Pominięty odbiór w Drassen", "Пропущенная выдача в Драссене"),
        FW_TEXT("The courier waited until four. The kit is back with the volunteers. If a pickup won't work, tell them before they start charging the folding chair rent.",
                "Der Kurier hat bis vier gewartet. Der Verbandskasten ist wieder bei den Helfern. Sagt ihnen nächstes Mal früher Bescheid. Sonst stellen sie euch noch den Klappstuhl in Rechnung.",
                "Le coursier a attendu jusqu'à seize heures. La trousse est retournée aux bénévoles. Prévenez-les la prochaine fois, avant qu'ils vous facturent la chaise pliante.",
                "Kurier czekał do szesnastej. Apteczka wróciła do ochotników. Następnym razem dajcie znać wcześniej, zanim doliczą wam wynajem składanego krzesła.",
                "Курьер ждал до четырёх. Аптечка снова у добровольцев. Предупреждайте заранее, пока они не выставили вам счёт за складной стул.")
    },
    {
        drassenAdminReplySubject,
        FW_TEXT("I'll pass that along. The courier says an honest cancellation takes him less time than a cup of coffee.",
                "Richte ich aus. Der Kurier sagt, eine ehrliche Absage kostet ihn weniger Zeit als eine Tasse Kaffee.",
                "Je lui transmets. Le coursier dit qu'une annulation franche lui prend moins de temps qu'un café.",
                "Przekażę. Kurier mówi, że uczciwe odwołanie zajmuje mu mniej czasu niż wypicie kawy.",
                "Передам. Курьер говорит, что предупредить об отмене можно быстрее, чем выпить кофе.")
    },
    {
        drassenAdminReplySubject,
        FW_TEXT("The chair has declined a staff position. It prefers to fold at four.",
                "Der Klappstuhl hat die Festanstellung abgelehnt. Um vier klappt er lieber zu.",
                "La chaise a refusé le poste. Elle tient à plier bagage à seize heures.",
                "Krzesło odmówiło etatu. Woli się składać o szesnastej.",
                "Стул отказался от штатной должности. Предпочитает складываться ровно в четыре.")
    },
    {
        drassenAdminReplySubject,
        FW_TEXT("He's a volunteer. If you have orders for him, write them down, fold them up and keep them in your pocket.",
                "Er hilft freiwillig. Wenn du ihm Befehle geben willst, schreib sie auf, falte den Zettel und steck ihn ein.",
                "Il est bénévole. Si tu as des ordres à lui donner, écris-les, plie la feuille et garde-la dans ta poche.",
                "To ochotnik. Jeśli masz dla niego rozkazy, zapisz je, złóż kartkę i schowaj do kieszeni.",
                "Он доброволец. Хочешь отдать ему приказ, запиши, сложи бумажку и убери в карман.")
    },
    {
        drassenAdminReplySubject,
        FW_TEXT("I read him your note. He says the thermos kept him company. He'll keep the apology as well.",
                "Ich habe ihm deine Nachricht vorgelesen. Die Thermoskanne hat ihm Gesellschaft geleistet. Die Entschuldigung nimmt er auch.",
                "Je lui ai lu ton mot. Il dit que son thermos lui a tenu compagnie. Il accepte aussi tes excuses.",
                "Przeczytałem mu wiadomość. Mówi, że termos dotrzymał mu towarzystwa. Przeprosiny też przyjmuje.",
                "Я прочитал ему твою записку. Термос составил ему компанию. Извинения он тоже принимает.")
    },
    {
        FW_TEXT("Written contact in Tracona", "Schriftlicher Kontakt in Tracona", "Contact écrit en Tracona",
                "Kontakt pisemny w Traconie", "Письменная связь в Траконе"),
        FW_TEXT("The radio post asked me to forward this. Your report is on file. The advance was cancelled. Leave the next report in writing. The operator says paper has more patience than he does.",
                "Die Funkstelle hat mich gebeten, das weiterzuleiten. Euer Bericht liegt vor. Der Vorschuss ist gestrichen. Gebt den nächsten Bericht schriftlich ab. Laut Funker hält Papier mehr aus als er.",
                "Le poste radio m'a demandé de transmettre ceci. Votre rapport est classé. L'avance est annulée. Déposez le prochain rapport par écrit. Le papier a plus de patience que l'opérateur.",
                "Dyżurny poprosił, żebym to przekazał. Meldunek jest w aktach. Zaliczka odwołana. Następny meldunek złóżcie na piśmie. Papier, zdaniem radiowca, ma więcej cierpliwości.",
                "Радист просил передать. Ваш рапорт подшит. Аванс отменён. Следующий рапорт оставьте письменно. По словам радиста, бумага терпеливее его.")
    },
    {
        FW_TEXT("A note from the locksmiths", "Nachricht von den Schlossern", "Un mot des serruriers",
                "Wiadomość od ślusarzy", "Записка от слесарей"),
        FW_TEXT("The go-between withdrew the extra parcel. The short version is that a quiet delivery and a public argument are two different services. The original Doboos arrangement still stands.",
                "Der Vermittler hat das Zusatzpaket zurückgezogen. Kurzfassung. Eine diskrete Übergabe und ein öffentlicher Streit sind zwei verschiedene Dienstleistungen. Die Abmachung zu Doboos gilt weiterhin.",
                "L'intermédiaire retire le colis supplémentaire. En bref, une remise discrète et une dispute publique sont deux prestations différentes. L'accord sur Doboos tient toujours.",
                "Pośrednik wycofał dodatkową paczkę. W skrócie, dyskretna dostawa i publiczna awantura to dwie różne usługi. Umowa w sprawie Doboosa nadal obowiązuje.",
                "Посредник отменил дополнительную посылку. Тихая передача и публичная ссора, говорит он, это разные услуги. Договорённость по Дубусу в силе.")
    },
    {
        FW_TEXT("Field letter from the relay", "Feldbrief von der Funkstelle", "Lettre du relais",
                "List z placówki łączności", "Письмо с узла связи"),
        FW_TEXT("The radio operator asked me to pass this on. I've cancelled the extra pickup after reading your post about the casualties. Some of those people are still waiting for news. Leave them one place to look for it. Regular supplies go out as usual.",
                "Der Funker hat mich gebeten, euch das weiterzuleiten. Nach eurem Beitrag zu den Verlusten habe ich die zusätzliche Abholung gestrichen. Einige der Betroffenen warten noch auf Nachricht. Lasst ihnen einen Ort, an dem sie danach suchen können. Die reguläre Versorgung läuft weiter.",
                "Le radio m'a demandé de transmettre ceci. J'ai annulé le retrait supplémentaire après votre message sur les pertes. Des proches attendent toujours des nouvelles. Laissez-leur un endroit où en chercher. Le ravitaillement habituel continue.",
                "Radiotelegrafista prosił, żebym to przekazał. Po waszym wpisie o stratach odwołałem dodatkowy odbiór. Niektórzy wciąż czekają na wieści. Zostawcie im miejsce, w którym mogą ich szukać. Zwykłe dostawy idą jak zawsze.",
                "Радист просил передать. Прочитав ваш ответ о потерях, я отменил дополнительную выдачу. Некоторые всё ещё ждут вестей. Оставьте им место, где их можно искать. Обычное снабжение идёт своим чередом.")
    },
    {
        FW_TEXT("Correction from the field desk", "Korrektur aus der Redaktion", "Rectificatif de la rédaction",
                "Sprostowanie redakcji", "Поправка от редакции"),
        FW_TEXT("Your statement called the pickup point ready before anyone checked it for us. We pulled the notice and cancelled the extra collection. The notice can wait. The people who might have gone there on our word cannot.",
                "Ihr habt die Abholstelle für bereit erklärt, bevor jemand sie für uns geprüft hat. Wir haben die Meldung zurückgezogen und die Sonderabholung gestrichen. Die Meldung kann warten. Die Leute, die sich darauf verlassen hätten, können es nicht.",
                "Votre déclaration annonçait un point de retrait prêt avant toute vérification. Nous avons retiré l'avis et annulé la collecte supplémentaire. L'avis peut attendre. Les gens qui s'y seraient fiés, eux, n'ont pas ce luxe.",
                "Ogłosiliście gotowość punktu odbioru przed sprawdzeniem go na miejscu. Wycofaliśmy ogłoszenie i odwołaliśmy dodatkowy odbiór. Ogłoszenie może poczekać. Ludzie, którzy by mu uwierzyli, nie mogą.",
                "Вы объявили пункт выдачи готовым до проверки на месте. Мы сняли объявление и отменили дополнительную выдачу. Объявление подождёт. Люди, которые поверили бы нам, ждать не могут.")
    },
    {
        FW_TEXT("The collection notice was withdrawn", "Die Sammelmeldung wurde zurückgezogen",
                "L'avis de collecte a été retiré", "Wycofano ogłoszenie o zbiórce", "Объявление о сборе снято"),
        FW_TEXT("We took down the notice for your collection after your reply about the casualties. The families reading that thread are still waiting for names. We cancelled the extra pickup. Their own aid stays on the list.",
                "Nach eurer Antwort über die Gefallenen haben wir die Meldung zur Sammlung für euch zurückgezogen. Angehörige lesen den Faden und warten noch auf Namen. Die Sonderabholung ist gestrichen. Die Hilfe für die Familien bleibt auf der Liste.",
                "Nous avons retiré l'avis après votre réponse sur les victimes. Des familles lisent ce fil et attendent encore des noms. Le retrait supplémentaire est annulé. Leur aide reste inscrite.",
                "Wycofaliśmy ogłoszenie po waszej odpowiedzi o poległych. Rodziny czytają ten wątek i wciąż czekają na nazwiska. Dodatkowy odbiór odwołano. Pomoc dla rodzin zostaje na liście.",
                "Мы сняли объявление после вашего ответа о погибших. Семьи читают эту ветку и всё ещё ждут имён. Дополнительная выдача отменена. Помощь семьям остаётся в списке.")
    },
    {
        FW_TEXT("About the extra transport", "Wegen des Sondertransports", "À propos du transport spécial",
                "W sprawie dodatkowego transportu", "О дополнительном рейсе"),
        FW_TEXT("The return volunteers have withdrawn your extra transport slot. The families and their bags are still on the list. A duffel bag takes one seat and hasn't yet argued about who deserves it.",
                "Die Heimkehrhilfe hat euren Sondertransport gestrichen. Die Familien und ihr Gepäck bleiben auf der Liste. Ein Seesack braucht einen Platz und streitet bisher mit niemandem darum.",
                "Les bénévoles ont annulé votre place sur le transport spécial. Les familles et leurs bagages restent sur la liste. Un sac prend une place et ne discute avec personne pour l'avoir.",
                "Wolontariusze skreślili was z dodatkowego transportu. Rodziny i ich bagaż zostają na liście. Worek zajmuje jedno miejsce i jeszcze się z nikim o nie nie kłócił.",
                "Волонтёры сняли вашу бронь на дополнительный рейс. Семьи и их багаж остаются в списке. Вещмешок занимает одно место и пока ни с кем за него не спорил.")
    },
    {
        FW_TEXT("A note from the supplier", "Ein Zettel vom Zulieferer", "Un mot du fournisseur",
                "Kartka od dostawcy", "Записка от поставщика"),
        FW_TEXT("The broker has vouched for you. The supplier set aside a toolbox and a canteen for collection from tomorrow. The canteen has a name on it. Apparently the depot stamps anything that stays still long enough.",
                "Der Vermittler hat für euch gebürgt. Beim Zulieferer liegen ab morgen ein Werkzeugkasten und eine Feldflasche bereit. Auf der Feldflasche steht ein Name. Im Depot wird offenbar alles gestempelt, was lang genug stillhält.",
                "Le médiateur s'est porté garant. Le fournisseur a réservé une caisse à outils et une gourde pour demain. La gourde porte un nom. Au dépôt, on tamponne tout ce qui reste assez longtemps immobile.",
                "Pośrednik za was poręczył. Dostawca odłożył skrzynkę narzędziową i manierkę na jutro. Na manierce jest nazwisko. W magazynie stemplują wszystko, co dość długo stoi w miejscu.",
                "Посредник за вас поручился. Поставщик отложил ящик с инструментами и флягу до завтра. На фляге фамилия. На складе ставят штамп на всё, что достаточно долго лежит на месте.")
    },
    {
        FW_TEXT("The broker is pulling out", "Der Vermittler zieht sich zurück", "Le médiateur se retire",
                "Pośrednik się wycofuje", "Посредник отказывается от сделки"),
        FW_TEXT("The broker asked me to tell you why he ended the arrangement. He puts his own name on every order. From what he's seen of your dealings, he's keeping it off this one.",
                "Der Vermittler hat mich gebeten, euch den Grund für seinen Rückzug zu nennen. Er setzt seinen eigenen Namen unter jede Bestellung. Nach euren bisherigen Geschäften lässt er ihn bei dieser weg.",
                "Le médiateur m'a demandé de vous expliquer son retrait. Il signe chaque commande de son nom. Vu vos affaires jusqu'ici, il garde sa signature pour une autre.",
                "Pośrednik poprosił, żebym wyjaśnił, czemu się wycofał. Każde zamówienie podpisuje własnym nazwiskiem. Po tym, co widział, tego podpisywać nie zamierza.",
                "Посредник попросил объяснить, почему он отказался. Он подписывает каждый заказ своим именем. После ваших прежних сделок под этим заказом его подписи не будет.")
    },
    {
        FW_TEXT("The broker read your reply", "Der Vermittler hat eure Antwort gelesen", "Le médiateur a lu votre réponse",
                "Pośrednik przeczytał waszą odpowiedź", "Посредник прочитал ваш ответ"),
        FW_TEXT("Your reply about the casualties reached the broker. His people are waiting for names, and you told them to move on. He has withdrawn his guarantee and cancelled the pickup.",
                "Eure Antwort über die Gefallenen ist beim Vermittler angekommen. Seine Leute warten auf Namen, und ihr sagt ihnen, sie sollen zur Tagesordnung übergehen. Er hat seine Bürgschaft und die Abholung gestrichen.",
                "Votre réponse sur les victimes est arrivée au médiateur. Les siens attendent des noms et vous leur dites de passer à autre chose. Il retire sa garantie et annule le retrait.",
                "Wasza odpowiedź o poległych dotarła do pośrednika. Jego ludzie czekają na nazwiska, a wy każecie im już o tym zapomnieć. Wycofał poręczenie i odwołał odbiór.",
                "Ваш ответ о погибших дошёл до посредника. Его люди ещё ждут имён, а вы велите им забыть об этом. Он отозвал поручительство и отменил выдачу.")
    },
    {
        FW_TEXT("Recovery crew declined", "Der Bergungstrupp sagt ab", "L'équipe de récupération refuse",
                "Ekipa odmawia odzysku", "Поисковая группа отказалась"),
        FW_TEXT("The crew has seen how you handle people who do you favors. Before they send the truck, they want more than a promise over the radio. The gear stays where it is.",
                "Der Bergungstrupp hat gesehen, wie ihr mit Leuten umgeht, die euch einen Gefallen tun. Bevor der Laster losfährt, wollen sie mehr als ein Versprechen am Funk. Das Zeug bleibt liegen.",
                "L'équipe a vu comment vous traitez les gens qui vous rendent service. Un simple mot à la radio ne suffit pas pour faire partir leur camion. Le matériel reste sur place.",
                "Ekipa widziała, jak traktujecie ludzi, którzy wam pomagają. Przed wysłaniem ciężarówki chcą czegoś więcej niż obietnicy przez radio. Sprzęt zostaje na miejscu.",
                "Группа видела, как вы обходитесь с теми, кто вам помогает. Чтобы выслать грузовик, им нужно больше, чем обещание по рации. Снаряжение останется на месте.")
    },
    {
        FW_TEXT("Recovery called off", "Die Bergung wurde abgesagt", "Récupération annulée",
                "Odzysk odwołany", "Работы отменены"),
        FW_TEXT("The crew read your reply about the dead. They were making a list of names as well as a list of gear. After that reply they're keeping the truck parked. Your equipment is still where you left it.",
                "Der Bergungstrupp hat eure Antwort über die Gefallenen gelesen. Er führte eine Namensliste und eine Materialliste. Nach der Antwort bleibt der Laster stehen. Eure Ausrüstung liegt noch an Ort und Stelle.",
                "L'équipe a lu votre réponse sur les morts. Elle tenait une liste de noms en plus de celle du matériel. Après votre réponse, le camion restera au garage. Votre équipement est toujours sur place.",
                "Ekipa przeczytała waszą odpowiedź o poległych. Prowadzili spis nazwisk obok spisu sprzętu. Po tej odpowiedzi ciężarówka zostaje w garażu. Sprzęt nadal leży na miejscu.",
                "Группа прочла ваш ответ о погибших. Она записывала имена, а не только снаряжение. После этого грузовик останется в гараже. Ваше снаряжение всё ещё на месте.")
    },
    {
        FW_TEXT("Volunteers suspended the offer", "Freiwillige setzen Hilfe aus", "Les volontaires suspendent l'offre",
                "Ochotnicy wstrzymują pomoc", "Добровольцы приостановили помощь"),
        FW_TEXT("The volunteers have read your promises. They have a whole box for promises. What would help is a first aid kit at their stop or a completed course for the local militia.",
                "Die Freiwilligen haben eure Zusagen gelesen. Für Zusagen haben sie eine ganze Kiste. Helfen würde ein Verbandskasten am Treffpunkt oder eine abgeschlossene Milizausbildung.",
                "Les volontaires ont lu vos promesses. Ils en ont une caisse entière. Ce qui aiderait, c'est une trousse à leur relais ou une formation de milice menée à terme.",
                "Ochotnicy przeczytali wasze obietnice. Mają na nie całą skrzynię. Przyda się apteczka w punkcie spotkania albo ukończone szkolenie miejscowej milicji.",
                "Добровольцы прочли ваши обещания. Для них уже выделен целый ящик. Поможет аптечка в их секторе или завершённое обучение местных ополченцев.")
    },
    {
        FW_TEXT("Dispatch put on hold", "Fahrt vorerst abgesagt", "Le départ est suspendu",
                "Wysyłka wstrzymana", "Отправка отложена"),
        FW_TEXT("The volunteers read what you wrote about the casualties. Some of them knew the names. The driver has put the keys down. If you mean to make it right, help at their stop.",
                "Die Freiwilligen haben eure Antwort über die Gefallenen gelesen. Einige kannten die Namen. Der Fahrer hat den Schlüssel hingelegt. Wenn ihr das in Ordnung bringen wollt, helft am Treffpunkt.",
                "Les volontaires ont lu votre réponse sur les victimes. Certains connaissaient leurs noms. Le chauffeur a posé les clés. Pour réparer ça, aidez-les à leur relais.",
                "Ochotnicy przeczytali waszą odpowiedź o poległych. Niektórzy znali ich z imienia. Kierowca odłożył kluczyki. Jeśli chcecie to naprawić, pomóżcie na miejscu.",
                "Добровольцы прочли ваш ответ о погибших. Некоторые знали их по именам. Водитель положил ключи на стол. Чтобы исправить дело, помогите на месте.")
    },
    {
        FW_TEXT("Return desk closed the reservation", "Abholfrist abgelaufen", "Le bureau a clos la réservation",
                "Termin odbioru minął", "Пункт закрыл выдачу"),
        FW_TEXT("The pickup window passed. The desk held the shelf until four and put the parcel back. You can make a new agreement or bring a canteen to restore the old parcel.",
                "Die Abholfrist ist vorbei. Bis vier blieb das Fach für euch frei, dann ging das Paket zurück ins Lager. Ihr könnt neu vereinbaren oder das Paket mit einer Feldflasche zurückholen.",
                "Le délai est passé. Le bureau a gardé le colis jusqu'à seize heures, puis l'a rangé. Vous pouvez conclure un nouvel accord ou rapporter une gourde pour récupérer le colis.",
                "Termin minął. Punkt trzymał paczkę do szesnastej, potem odłożył ją do magazynu. Zawrzyjcie nową umowę albo przynieście manierkę po dawną paczkę.",
                "Срок прошёл. Пункт держал посылку до четырёх, потом вернул на склад. Можно заключить новое соглашение или принести флягу, чтобы вернуть полный набор.")
    },
    {
        FW_TEXT("Return desk revised the terms", "Rückkehrstelle ändert die Zusage", "Le bureau revoit les conditions",
                "Punkt zmienia warunki", "Пункт изменил условия"),
        FW_TEXT("The desk reads the same forum we do. It no longer puts a full parcel aside on your word alone. Ask for the smaller deal or bring a canteen to restore the full one.",
                "Die Rückkehrstelle liest im selben Forum mit. Auf euer Wort allein legt sie kein ganzes Paket mehr zurück. Fragt nach dem kleineren Paket oder bringt eine Feldflasche.",
                "Le bureau lit le même forum que nous. Votre parole seule ne suffit plus pour réserver le colis complet. Demandez le petit colis ou apportez une gourde.",
                "Punkt czyta to samo forum. Wasze słowo już nie wystarcza do odłożenia całej paczki. Poproście o mniejszą lub przynieście manierkę.",
                "Пункт читает тот же форум. Вашего слова больше не хватает для полного набора. Попросите малый набор или принесите флягу.")
    },
    {
        FW_TEXT("The desk read your casualty reply", "Rückkehrstelle hat eure Antwort gelesen", "Le bureau a lu votre réponse",
                "Punkt przeczytał waszą odpowiedź", "Пункт прочёл ваш ответ"),
        FW_TEXT("The people at the desk waited for that casualty list too. Your reply cost you the old arrangement. They will discuss new terms if you still need supplies.",
                "Auch die Leute am Schalter haben auf die Namen der Gefallenen gewartet. Eure Antwort hat euch die alte Zusage gekostet. Wenn ihr noch Vorräte braucht, besprecht neue Bedingungen.",
                "Les gens du bureau attendaient eux aussi la liste des victimes. Votre réponse vous a coûté l'ancien accord. Si vous avez besoin de matériel, ils discuteront de nouvelles conditions.",
                "Ludzie w punkcie też czekali na listę poległych. Wasza odpowiedź przekreśliła dawną umowę. Jeśli jeszcze chcecie zapasów, ustalcie nowe warunki.",
                "Люди в пункте тоже ждали имена погибших. Ваш ответ стоил вам старого соглашения. Если ещё нужны припасы, обсудите новые условия.")
    },
    {
        FW_TEXT("The shop closed in San Amaro", "Laden in San Amaro geschlossen", "Fermeture à San Amaro",
                "Sklep w San Amaro zamknięty", "Магазин в Сан-Амаро закрылся"),
        FW_TEXT("The shop waited until five. The cat said nothing, which the shop took as a vote to close. One item can be reserved again through the fund.",
                "Der Laden wartete bis fünf. Die Katze sagte nichts. Der Laden wertete das als Zustimmung zum Zusperren. Über den Fonds könnt ihr ein Stück neu vormerken.",
                "Le magasin a attendu jusqu'à dix-sept heures. Le chat n'a rien dit. Le patron a pris ça pour un vote en faveur de la fermeture. Le fonds peut faire remettre un article de côté.",
                "W sklepie czekali do siedemnastej. Kot nic nie powiedział, co uznano za głos za zamknięciem. Przez fundusz można znów odłożyć jeden przedmiot.",
                "В магазине ждали до пяти. Кот промолчал, и хозяин счёл это голосом за закрытие. Через фонд можно снова отложить один предмет.")
    },
    {
        FW_TEXT("No more shop credit in San Amaro", "Kein Anschreiben mehr in San Amaro", "Fini le crédit à San Amaro",
                "Koniec zakupów na kreskę w San Amaro", "В Сан-Амаро больше не дают в долг"),
        FW_TEXT("The shop has stopped setting stock aside on your word. Its regular trade hasn't changed. If you still need help, bring a usable canteen to the counter and start with one item.",
                "Der Laden legt auf euer Wort hin nichts mehr zurück. Regulärer Handel läuft weiter. Wenn ihr noch Hilfe braucht, bringt eine brauchbare Feldflasche zur Theke. Dann fangen wir mit einem Stück an.",
                "Le magasin ne réserve plus sur votre seule parole. Le commerce continue. Si vous avez encore besoin d'aide, apportez une gourde en bon état au comptoir. On recommencera avec un seul article.",
                "Sklep nie odkłada już towaru na słowo. Zwykły handel trwa. Jeśli wciąż potrzebujecie pomocy, zanieście do sklepu sprawną manierkę. Zaczniecie od jednego przedmiotu.",
                "Магазин больше не откладывает товар на слово. Обычная торговля продолжается. Если помощь ещё нужна, принесите исправную флягу к прилавку. Начнём с одного предмета.")
    },
    {
        FW_TEXT("Critical Edge pickup missed", "Abholung in Critical Edge verpasst",
            "Retrait manqué à Critical Edge", "Przegapiony odbiór w Critical Edge", "Выдача в Critical Edge пропущена"),
        FW_TEXT("Nobody signed for the supplies before the dispatch desk closed. Your priority slot went to the next team. The desk can reserve one kit at the same stop if you request a new slot.",
            "Bis Schichtende hat niemand den Empfang quittiert. Euer Platz ging an den nächsten Trupp. Wenn ihr neu bucht, hält die Nachschubstelle am selben Ort einen Verbandskasten bereit.",
            "Personne n'a signé le reçu avant la fermeture. Le créneau prioritaire est passé à l'équipe suivante. Demandez un nouveau créneau pour réserver une trousse au même relais.",
            "Do zamknięcia nikt nie podpisał odbioru. Wasz priorytet przejęła następna ekipa. Zgłoście się po nowy termin, a w tym samym punkcie odłożą apteczkę.",
            "До конца смены никто не расписался за груз. Ваше время передали следующему отряду. Запишитесь снова, и на том же пункте отложат одну аптечку.")
    },
};

static constexpr EmailReplyOptions criticalEdgeAdminReply{FIELD_WEB_CONDUCT_CONTRIBUTION, {
    FW_TEXT("Log it as missed. We'll ask for another slot when we can be there.",
        "Als verpasst eintragen. Wir buchen neu, sobald wir auch wirklich da sein können.",
        "Note le retrait manqué. On reprendra un créneau quand on pourra venir.",
        "Wpisz, że przepadło. Poprosimy o nowy termin, kiedy będziemy mogli przyjść.",
        "Отметь, что выдача пропущена. Запишемся снова, когда сможем прийти."),
    FW_TEXT("Our map had an ETA. The clock has filed a dissenting report.",
        "Auf der Karte stand eine Ankunftszeit. Die Uhr hat einen Gegenbericht eingereicht.",
        "Notre carte donnait une heure d'arrivée. L'horloge a déposé un rapport contraire.",
        "Mapa podawała godzinę przybycia. Zegar złożył odrębny raport.",
        "На карте стояло время прибытия. Часы подали особое мнение."),
    FW_TEXT("Tell the next team they can sign our forms as well.",
        "Sag dem nächsten Trupp, er kann unsere Formulare auch gleich unterschreiben.",
        "Dis à l'équipe suivante qu'elle peut aussi signer nos formulaires.",
        "Powiedz następnej ekipie, że mogą od razu podpisać i nasze formularze.",
        "Передай следующему отряду, что им заодно можно подписать и наши бумаги."),
    FW_TEXT("Sorry they waited. Give the next team our slot and thank the clerk.",
        "Tut mir leid, dass sie gewartet haben. Gebt unseren Platz dem nächsten Trupp und dankt der Schicht.",
        "Désolé de les avoir fait attendre. Remettez le créneau à l'équipe suivante et remerciez le guichet.",
        "Przepraszamy za czekanie. Oddajcie termin następnej ekipie i podziękujcie obsłudze.",
        "Прости, что им пришлось ждать. Отдайте наше время следующему отряду и поблагодарите дежурного.")
}};

static constexpr EmailReplyOptions drassenAdminReply{FIELD_WEB_CONDUCT_CONTRIBUTION, {
    FW_TEXT("We missed the pickup. Next time I'll let the courier know before the end of his shift.",
            "Wir haben die Abholung verpasst. Nächstes Mal gebe ich dem Kurier vor Schichtende Bescheid.",
            "On a raté le retrait. La prochaine fois, je préviendrai le coursier avant la fin de son service.",
            "Przegapiliśmy odbiór. Następnym razem uprzedzę kuriera przed końcem zmiany.",
            "Мы пропустили выдачу. В следующий раз предупрежу курьера до конца смены."),
    FW_TEXT("Put the chair on the roster. It turned up for the job and I could use that kind of discipline.",
            "Trag den Klappstuhl in die Liste ein. Er war pünktlich. Die Disziplin könnte ich im Team gebrauchen.",
            "Inscris la chaise dans l'équipe. Elle est venue à l'heure. Cette discipline nous ferait du bien.",
            "Dopisz krzesło do oddziału. Stawiło się w porę. Taka dyscyplina by nam się przydała.",
            "Запиши стул в отряд. Он явился вовремя. Нам бы пригодилась такая дисциплина."),
    FW_TEXT("If waiting was such a hardship, he could have carried the kit over himself.",
            "Wenn das Warten so anstrengend war, hätte er uns den Kasten auch selbst bringen können.",
            "Si c'était si dur d'attendre, il n'avait qu'à nous apporter sa trousse.",
            "Skoro czekanie było takie męczące, mógł sam przynieść tę apteczkę.",
            "Раз ему так тяжело ждать, мог бы сам принести аптечку."),
    FW_TEXT("Please tell him I'm sorry. He gave up an afternoon for us. That ought to count for something.",
            "Sag ihm bitte, dass es mir leidtut. Er hat einen Nachmittag für uns geopfert. Das sollte zählen.",
            "Dis-lui que je suis désolé. Il nous a donné son après-midi. Ça mérite au moins un merci.",
            "Przeproś go ode mnie. Poświęcił nam całe popołudnie. To coś znaczy.",
            "Передай ему мои извинения. Он потратил на нас полдня. Это чего-то стоит.")
}};

#endif
