/* JA2 Native Port correspondence after a booked mine contribution. */
#ifndef JA2N_FIELD_WEB_MINE_REPLIES_H
#define JA2N_FIELD_WEB_MINE_REPLIES_H

#include "EmailReplies.h"
#include "FieldWebMine.h"

struct MineEmailConversation {
    EmailReplyOptions options;
    const char16_t *followup[FIELD_WEB_CONDUCT_TONE_COUNT];
};

static constexpr MineEmailConversation mineEmailConversations[] = {
    {{FIELD_WEB_CONDUCT_CONTRIBUTION, {
        FW_TEXT("Please put the money toward bandages and disinfectant. Send us the figures when you have them.",
                "Bitte nehmt das Geld für Verbände und Desinfektionsmittel. Schickt uns die Zahlen, sobald ihr sie habt.",
                "Achetez des pansements et du désinfectant. Envoyez-nous les chiffres quand vous les aurez.",
                "Kupcie bandaże i środki odkażające. Podeślijcie nam zestawienie, kiedy będzie gotowe.",
                "Купите бинты и антисептик. Как будут цифры, пришлите нам отчёт."),
        FW_TEXT("Put a label on that cupboard. Last time I asked for a bandage, they handed me a mop.",
                "Beschriftet den Schrank. Als ich zuletzt nach einer Binde fragte, drückte man mir einen Wischmopp in die Hand.",
                "Mettez une étiquette sur l'armoire. La dernière fois que j'ai demandé un bandage, on m'a tendu une serpillière.",
                "Podpiszcie szafkę. Ostatnim razem prosiłem o bandaż, a dostałem mopa.",
                "Подпишите шкаф. В прошлый раз вместо бинта мне вручили швабру."),
        FW_TEXT("Put our team at the front of the clinic queue. We did just pay for the bandages.",
                "Setzt unsere Truppe auf der Warteliste ganz nach oben. Wir haben die Verbände schließlich gerade bezahlt.",
                "Faites passer notre équipe en premier. Après tout, c'est nous qui venons de payer les pansements.",
                "Wpuśćcie nasz oddział bez kolejki. W końcu to my właśnie zapłaciliśmy za bandaże.",
                "Пропускайте наш отряд без очереди. Бинты ведь только что оплатили мы."),
        FW_TEXT("Give the clinic our thanks. I hope the new bandages spend a long time in that cupboard.",
                "Richtet der Sanitätsstelle unseren Dank aus. Hoffentlich bleiben die neuen Verbände lange im Schrank.",
                "Remerciez le dispensaire de notre part. Pourvu que les pansements restent longtemps dans l'armoire.",
                "Podziękujcie przychodni w naszym imieniu. Oby nowe bandaże długo poleżały w szafce.",
                "Передайте медпункту нашу благодарность. Пусть новые бинты подольше полежат в шкафу.")
    }}, {
        nullptr,
        FW_TEXT("The cupboard says MEDICAL. The mop says ALSO MEDICAL. The nurse has asked us to stop helping.",
                "Auf dem Schrank steht SANITÄT. Auf dem Mopp steht AUCH SANITÄT. Die Schwester bittet uns, mit dem Helfen aufzuhören.",
                "L'armoire dit SOINS. La serpillière dit SOINS AUSSI. L'infirmière nous a priés de ne plus donner de coups de main.",
                "Na szafce jest MEDYCYNA, na mopie TEŻ MEDYCYNA. Pielęgniarka prosi, żebyśmy już nie pomagali.",
                "На шкафу написали МЕДИЦИНА. На швабре написали ТОЖЕ МЕДИЦИНА. Медсестра просит больше не помогать."),
        FW_TEXT("The nurse puts bleeding people first. You can ask her to change that. I recommend asking from the doorway.",
                "Die Schwester nimmt zuerst die dran, die bluten. Ihr könnt sie umstimmen. Ich empfehle, dabei in der Tür zu bleiben.",
                "L'infirmière fait passer d'abord ceux qui saignent. Vous pouvez lui en parler. Je vous conseille de rester sur le seuil.",
                "Pielęgniarka zaczyna od tych, którzy krwawią. Możecie z nią pogadać. Radzę nie wychodzić zza progu.",
                "Медсестра сначала принимает тех, кто истекает кровью. Можете с ней поспорить. Советую стоять в дверях."),
        nullptr
    }},
    {{FIELD_WEB_CONDUCT_CONTRIBUTION, {
        FW_TEXT("Start with the leaking pump. Please put the parts and labor on separate lines in the ledger.",
                "Fangt mit der undichten Pumpe an. Schreibt Teile und Arbeitszeit bitte getrennt ins Kassenbuch.",
                "Commencez par la pompe qui fuit. Notez séparément le prix des pièces et celui de la pose.",
                "Zacznijcie od cieknącej pompy. Części i robociznę wpiszcie w osobnych rubrykach.",
                "Начните с протекающего насоса. Запчасти и работу внесите в книгу отдельными строками."),
        FW_TEXT("Ask the crew to price a second bucket. I want to know what they were going to call the first one.",
                "Lasst euch auch den zweiten Eimer vorrechnen. Ich will wissen, unter welchem Posten der erste steht.",
                "Demandez aussi le prix du deuxième seau. Je veux savoir sous quelle rubrique ils ont mis le premier.",
                "Poproście też o wycenę drugiego wiadra. Ciekawi mnie, w której rubryce zapisali pierwsze.",
                "Попросите смету на второе ведро. Хочу знать, под какой статьёй провели первое."),
        FW_TEXT("Fix our truck first. The people with the leak can wait another week.",
                "Repariert zuerst unseren Laster. Die Leute mit der undichten Pumpe können noch eine Woche warten.",
                "Réparez notre camion d'abord. Les gens qui ont la fuite peuvent attendre une semaine de plus.",
                "Najpierw naprawcie naszą ciężarówkę. Ludzie z przeciekiem mogą poczekać jeszcze tydzień.",
                "Сначала почините наш грузовик. Те, у кого течёт насос, могут подождать ещё неделю."),
        FW_TEXT("Thank the crew. With any luck, the neighbors will soon have water where they need it.",
                "Danke an die Werkstatt. Hoffentlich haben die Nachbarn das Wasser bald wieder dort, wo sie es brauchen.",
                "Remerciez l'équipe. Avec un peu de chance, les voisins auront bientôt de l'eau là où il faut.",
                "Podziękujcie warsztatowi. Oby woda wkrótce docierała tam, gdzie jest ludziom potrzebna.",
                "Поблагодарите мастеров. Надеюсь, у соседей скоро будет вода там, где она нужна.")
    }}, {
        nullptr,
        FW_TEXT("The first bucket is listed as temporary plumbing. The second would be a capital improvement.",
                "Der erste Eimer steht unter provisorischer Installation. Der zweite wäre eine Investition.",
                "Le premier seau figure en plomberie provisoire. Le deuxième passerait en investissement.",
                "Pierwsze wiadro to hydraulika tymczasowa. Drugie byłoby już inwestycją.",
                "Первое ведро записали как временный водопровод. Второе пойдёт на капитальные вложения."),
        FW_TEXT("The repair order says pump. If the truck starts providing water to the neighborhood, we can reconsider.",
                "Auf dem Auftrag steht Pumpe. Sobald euer Laster die Nachbarschaft mit Wasser versorgt, reden wir noch mal.",
                "Le bon de réparation dit pompe. Si votre camion alimente un jour le quartier en eau, on en reparlera.",
                "Na zleceniu jest pompa. Jeśli ciężarówka zacznie dostarczać wodę całej okolicy, wrócimy do rozmowy.",
                "В наряде указан насос. Если грузовик начнёт снабжать район водой, вернёмся к разговору."),
        nullptr
    }},
    {{FIELD_WEB_CONDUCT_CONTRIBUTION, {
        FW_TEXT("Let the instructors pick the kit they need. Please keep a note of what stays with the training office.",
                "Lasst die Ausbilder die Ausrüstung aussuchen. Haltet fest, was beim Ausbildungsbüro bleibt.",
                "Laissez les instructeurs choisir leur matériel. Notez ce qui restera au bureau de formation.",
                "Niech instruktorzy wybiorą sprzęt. Zapiszcie, co zostanie w biurze szkoleniowym.",
                "Пусть инструкторы сами выберут снаряжение. Запишите, что останется в учебной части."),
        FW_TEXT("If a box turns up marked CLASSROOM, check whether it's a room or just where they keep the chalk.",
                "Wenn ein Kasten mit KLASSENZIMMER ankommt, prüft, ob ein Zimmer drin ist oder nur die Kreide.",
                "Si une caisse porte la mention SALLE DE CLASSE, vérifiez si c'est la salle ou juste la boîte à craies.",
                "Jeśli przyjdzie skrzynia z napisem SALA, sprawdźcie, czy w środku jest sala, czy tylko kreda.",
                "Если привезут ящик с надписью КЛАСС, проверьте, внутри сам класс или просто мел."),
        FW_TEXT("Take what our squad needs out of the crate first. The recruits can train with what's left.",
                "Nehmt zuerst raus, was unser Trupp braucht. Die Rekruten können mit dem Rest üben.",
                "Prenez d'abord ce dont notre équipe a besoin. Les recrues s'entraîneront avec ce qui restera.",
                "Najpierw wyjmijcie to, czego potrzebuje nasz oddział. Rekruci mogą ćwiczyć na reszcie.",
                "Сначала заберите из ящика всё нужное нашему отряду. Новобранцам хватит остатков."),
        FW_TEXT("Thank the instructors for taking the time. Tell the recruits somebody is glad they're showing up.",
                "Danke an die Ausbilder für ihre Zeit. Sagt den Rekruten, dass sich jemand freut, dass sie kommen.",
                "Remerciez les instructeurs pour leur temps. Dites aux recrues qu'on est contents de les voir venir.",
                "Podziękujcie instruktorom za poświęcony czas. Powiedzcie rekrutom, że ktoś się cieszy, że przychodzą.",
                "Поблагодарите инструкторов за время. Скажите новобранцам, что кое-кто рад их видеть.")
    }}, {
        nullptr,
        FW_TEXT("There was chalk and a seating plan. The class is still outside. It has voted to stay there.",
                "Drin waren Kreide und eine Sitzordnung. Die Klasse ist noch draußen. Sie hat beschlossen, dort zu bleiben.",
                "Il y avait de la craie et un plan de classe. Les élèves sont dehors. Ils ont voté pour y rester.",
                "Była kreda i plan miejsc. Klasa dalej jest na dworze. Przegłosowała, że tam zostaje.",
                "Внутри мел и схема рассадки. Ученики всё ещё на улице. Проголосовали там и остаться."),
        FW_TEXT("The instructors counted the kit and signed for it. You'll need to make that request to their faces.",
                "Die Ausbilder haben nachgezählt und unterschrieben. Wenn ihr etwas davon wollt, fragt sie persönlich.",
                "Les instructeurs ont compté le matériel et signé. Il faudra leur faire cette demande en personne.",
                "Instruktorzy przeliczyli sprzęt i pokwitowali odbiór. O to będziecie musieli poprosić ich osobiście.",
                "Инструкторы пересчитали снаряжение и расписались. С этой просьбой лучше обратиться к ним лично."),
        nullptr
    }}
};
static_assert(sizeof mineEmailConversations / sizeof *mineEmailConversations == FIELD_WEB_MINE_TRAINING + 1,
              "mine correspondence for every purpose");

#endif
