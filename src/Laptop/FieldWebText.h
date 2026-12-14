/* Modified 2026-12-11 by the JA2 Native Port contributors: share the field web language selector. */
#ifndef JA2N_FIELD_WEB_TEXT_H
#define JA2N_FIELD_WEB_TEXT_H

#include "FieldWebLocale.h"

static const CHAR16 *const site_names[] = {
    FW_TEXT("Web Directory", "Webverzeichnis", "Annuaire Web", "Katalog stron", "Каталог сайтов"),
    FW_TEXT("Arulco Courier", "Arulco Kurier", "Courrier d'Arulco", "Kurier Arulco", "Курьер Арулько"),
    FW_TEXT("Motor Pool", "Werkstatt & Fuhrpark", "Atelier et parc", "Warsztat i pojazdy", "Гараж и мастерская"),
    FW_TEXT("Field Depot", "Felddepot", "Dépôt de campagne", "Magazyn polowy", "Полевой склад"),
    FW_TEXT("Signal Room", "Funkzentrale", "Centre radio", "Łączność", "Радиорубка"),
    FW_TEXT("Notice Board", "Schwarzes Brett", "Panneau d'annonces", "Tablica ogłoszeń", "Доска объявлений"),
    FW_TEXT("Skyrider Flights", "Flugdienst Skyrider", "Vols Skyrider", "Loty Skyridera", "Рейсы Скайрайдера"),
    FW_TEXT("Mercenary Forum", "Söldnerforum", "Forum des mercenaires", "Forum najemników", "Форум наёмников"),
    FW_TEXT("Support Fund", "Unterstützerfonds", "Fonds de soutien", "Fundusz wsparcia", "Фонд поддержки")
};

static const CHAR16 *const site_notes[] = {
    u"",
    FW_TEXT("Dispatches from the field", "Meldungen aus dem Einsatz", "Dépêches du terrain", "Wieści z terenu", "Вести с фронта"),
    FW_TEXT("Fleet register and condition", "Fahrzeugregister und Zustand", "Registre et état des véhicules", "Wykaz i stan pojazdów", "Список и состояние машин"),
    FW_TEXT("Search your sector stock", "Bestände im Sektor durchsuchen", "Chercher dans les stocks", "Przeszukaj zapasy sektorów", "Поиск по запасам"),
    FW_TEXT("Reports from the team", "Meldungen des Teams", "Rapports de l'équipe", "Raporty drużyny", "Донесения отряда"),
    FW_TEXT("Local notices and known jobs", "Hinweise und bekannte Aufträge", "Avis et missions connues", "Ogłoszenia i znane zadania", "Объявления и задания"),
    FW_TEXT("Aircraft status and range", "Flugstatus und Reichweite", "Autonomie et état", "Stan i zasięg śmigłowca", "Состояние и дальность"),
    FW_TEXT("Round-table discussion", "Gespräche unter Söldnern", "Discussions entre mercenaires", "Rozmowy najemników", "Разговоры наёмников"),
    FW_TEXT("Projects and supporters", "Projekte und Unterstützer", "Projets et soutiens", "Projekty i darczyńcy", "Проекты и сторонники")
};

static const CHAR16 *const goals[] = {
    FW_TEXT("Medical supplies", "Sanitätsmaterial", "Matériel médical", "Środki medyczne", "Медикаменты"),
    FW_TEXT("Transport repairs", "Fahrzeugreparaturen", "Réparer les véhicules", "Naprawa pojazdów", "Ремонт транспорта"),
    FW_TEXT("Field supplies", "Nachschub", "Ravitaillement", "Zaopatrzenie", "Снабжение")
};

static const CHAR16 *const reply_text[] = {
    FW_TEXT("We'll post a proper update as soon as the team has checked the facts.",
        "Wir melden uns wieder, sobald das Team die Fakten geprüft hat.",
        "On vous tient au courant dès que l'équipe a vérifié les faits.",
        "Damy znać, gdy zespół sprawdzi fakty.",
        "Мы сообщим подробности, как только отряд проверит сведения."),
    FW_TEXT("The paperwork survived. It usually does.",
        "Der Papierkram hat überlebt. Wie immer.",
        "La paperasse a survécu. Comme toujours.",
        "Papierologia przetrwała. Jak zwykle.",
        "Бумаги уцелели. Как всегда."),
    FW_TEXT("I was in charge of the checklist. That explains the missing checklist.",
        "Ich war für die Checkliste zuständig. Deshalb fehlt sie.",
        "J'étais responsable de la liste de contrôle. Ça explique sa disparition.",
        "Odpowiadałem za listę kontrolną. To tłumaczy, czemu jej nie ma.",
        "За список отвечал я. Вот почему списка нет."),
    FW_TEXT("Thanks for looking out for the team. It means a lot right now.",
        "Danke, dass ihr ans Team denkt. Das bedeutet uns gerade viel.",
        "Merci de penser à l'équipe. Ça compte beaucoup en ce moment.",
        "Dzięki, że myślicie o drużynie. To teraz wiele dla nas znaczy.",
        "Спасибо, что думаете об отряде. Сейчас это особенно важно.")
};

static const CHAR16 *const sensitive_text[] = {
    FW_TEXT("We're checking on the team and recording what happened.",
        "Wir kümmern uns ums Team und halten fest, was passiert ist.",
        "On prend soin de l'équipe et on note ce qui s'est passé.",
        "Zajmujemy się drużyną i spisujemy przebieg zdarzeń.",
        "Мы помогаем отряду и записываем, что произошло."),
    FW_TEXT("The rumour mill seems to work even when nothing else does.",
        "Die Gerüchteküche läuft. Wenigstens etwas.",
        "La machine à rumeurs tourne encore. C'est déjà ça.",
        "Plotki działają. Chociaż tyle.",
        "Слухи распространяются. Хоть что-то работает."),
    FW_TEXT("I should have asked more questions before the team went in.",
        "Ich hätte vorher genauer nachfragen sollen.",
        "J'aurais dû poser plus de questions avant l'intervention.",
        "Trzeba było zadać więcej pytań przed akcją.",
        "Стоило задать больше вопросов до начала операции."),
    FW_TEXT("We're thinking of everyone who took a hit out there. We'll make sure their people hear from us.",
        "Wir denken an alle, die es getroffen hat. Ihre Angehörigen hören von uns.",
        "On pense à tous ceux qui ont été touchés. On préviendra leurs proches.",
        "Myślimy o wszystkich poszkodowanych. Odeślemy wiadomość ich bliskim.",
        "Мы помним обо всех, кто пострадал. Мы свяжемся с их близкими.")
};

static const CHAR16 *const update_text[] = {
    FW_TEXT("Here is the latest confirmed report from the team. Our supply project is still open.",
        "Hier ist der letzte bestätigte Einsatzbericht. Unser Nachschubprojekt läuft weiter.",
        "Voici le dernier rapport confirmé. Le projet de ravitaillement continue.",
        "Oto najnowszy potwierdzony raport. Projekt zaopatrzenia trwa.",
        "Вот последнее подтверждённое донесение. Сбор на снабжение продолжается."),
    FW_TEXT("The latest report is in. The equipment has put in its request for a holiday.",
        "Der Bericht ist da. Die Ausrüstung hat Urlaub beantragt.",
        "Le rapport est arrivé. Le matériel demande des vacances.",
        "Raport dotarł. Sprzęt złożył wniosek o urlop.",
        "Донесение получено. Снаряжение подало заявку на отпуск."),
    FW_TEXT("I said I would keep this update short. The team has asked for that in writing.",
        "Ich wollte mich kurz fassen. Das Team hätte das gern schriftlich.",
        "J'avais promis de faire court. L'équipe le veut par écrit.",
        "Miało być krótko. Drużyna poprosiła o to na piśmie.",
        "Я обещал говорить кратко. Отряд попросил подтвердить это письменно."),
    FW_TEXT("Thanks to everyone who has checked in. Your support helps us get the team back on its feet.",
        "Danke fürs Nachfragen. Eure Unterstützung hilft dem Team wieder auf die Beine.",
        "Merci pour vos messages. Votre soutien aide l'équipe à se relever.",
        "Dziękujemy za wiadomości. Wasze wsparcie pomaga drużynie stanąć na nogi.",
        "Спасибо за ваши сообщения. Ваша поддержка помогает отряду встать на ноги.")
};

#endif
