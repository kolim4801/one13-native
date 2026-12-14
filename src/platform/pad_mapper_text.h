#pragma once

#include "pad_mapper.h"

struct PadMapperText {
  const char16_t *title, *base, *rb, *unsaved, *input, *binding, *offline;
  const char16_t *buttons[JA2N_MAPPER_BUTTONS - 1];
  const char16_t *status[static_cast<unsigned>(Ja2nPadMapperStatus::Count)];
  const char16_t *none, *left_click, *right_click, *wheel_up, *wheel_down, *handover, *hold;
  const char16_t *dpad[4];
};

struct PadTeamText {
  const char16_t *team, *mapping, *title, *merc, *owner, *unowned, *destination;
  const char16_t *assign, *unassign, *instructions;
};

struct PadReconnectText {
  const char16_t *title, *player, *choose, *cancel, *waiting, *candidate, *hint, *dismiss;
};

#if defined(GERMAN)
static constexpr PadReconnectText kPadReconnect = {
  u"Controller wieder verbinden", u"Spieler P%d", u"Steuerkreuz wählt. %s bestätigt.",
  u"%s bricht ab.", u"Taste am getrennten Pad drücken.", u"Wählbar", u"Controller-Zuordnung bestätigen. %s öffnet PAD.", u"Abbruch"
};
static constexpr PadTeamText kPadTeam = {
  u"Team", u"Belegung", u"Koop-Team", u"Söldner", u"Spieler", u"Ohne Spieler", u"Ziel P%d",
  u"Zuordnen", u"Freigeben", u"Söldner und verbundenen Spieler wählen."
};
static constexpr PadMapperText kPadText = {
  u"Controller-Belegung", u"Grundebene", u"RB-Ebene", u"Ungespeichert", u"Eingabe", u"Belegung", u"Controller getrennt",
  {u"Ebene", u"Controller", u"Speichern", u"Laden", u"Standard", u"Seite zurück", u"Seite weiter", u"Belegung -", u"Belegung +", u"Taste wählen"},
  {u"", u"Vor dem Wechsel speichern oder laden.", u"Belegung gespeichert.", u"Speichern fehlgeschlagen.",
   u"Belegung geladen.", u"Laden fehlgeschlagen.", u"Standard geladen. Zum Übernehmen speichern.",
   u"Taste unbekannt. Andere Taste oder Esc.", u"Taste drücken. Esc bricht ab.",
   u"Controller-Eingabe deaktiviert.", u"Zum Beitreten eine Controllertaste drücken.", u"Controller zum Bearbeiten anschließen.",
   u"Söldner zugeordnet.", u"Söldner freigegeben.", u"Verbundenen Spieler wählen.", u"Zuordnung momentan gesperrt.",
   u"Controller verbunden."},
  u"Unbelegt", u"Linksklick", u"Rechtsklick", u"Rad nach oben", u"Rad nach unten", u"Steuerung übergeben", u"Halten",
  {u"Kreuz oben", u"Kreuz unten", u"Kreuz links", u"Kreuz rechts"}
};
#elif defined(FRENCH)
static constexpr PadReconnectText kPadReconnect = {
  u"Reconnecter la manette", u"Joueur P%d", u"Sélection avec la croix. Validez avec %s.",
  u"%s annule.", u"Appuyez sur la manette à relier.", u"À choisir", u"Confirmez la place de la manette. %s ouvre PAD.", u"Annuler"
};
static constexpr PadTeamText kPadTeam = {
  u"Équipe", u"Commandes", u"Équipe coopérative", u"Mercenaire", u"Joueur", u"Sans joueur", u"Joueur visé P%d",
  u"Attribuer", u"Libérer", u"Choisissez un mercenaire et un joueur connecté."
};
static constexpr PadMapperText kPadText = {
  u"Configuration de la manette", u"Couche de base", u"Couche RB", u"Non enregistré", u"Commande", u"Affectation", u"Manette déconnectée",
  {u"Couche", u"Manette", u"Enregistrer", u"Charger", u"Par défaut", u"Page préc.", u"Page suiv.", u"Affectation -", u"Affectation +", u"Choisir touche"},
  {u"", u"Enregistrez ou rechargez avant de changer.", u"Affectations enregistrées.", u"Échec de l'enregistrement.",
   u"Affectations rechargées.", u"Échec du chargement.", u"Valeurs par défaut chargées. Enregistrez.",
   u"Touche inconnue. Réessayez ou faites Échap.", u"Appuyez sur une touche. Échap annule.",
   u"Commandes de la manette désactivées.", u"Appuyez sur la manette pour rejoindre.", u"Connectez une manette pour la configurer.",
   u"Mercenaire attribué.", u"Mercenaire libéré.", u"Choisissez un joueur connecté.", u"Attribution indisponible pour le moment.",
   u"Manette reconnectée."},
  u"Non attribué", u"Clic gauche", u"Clic droit", u"Molette haut", u"Molette bas", u"Passer le contrôle", u"Maintenir",
  {u"Croix haut", u"Croix bas", u"Croix gauche", u"Croix droite"}
};
#elif defined(POLISH)
static constexpr PadReconnectText kPadReconnect = {
  u"Podłącz ponownie kontroler", u"Gracz P%d", u"Krzyżak wybiera. %s potwierdza.",
  u"%s anuluje.", u"Naciśnij przycisk na padzie.", u"Do wyboru", u"Potwierdź miejsce kontrolera. %s otwiera PAD.", u"Anuluj"
};
static constexpr PadTeamText kPadTeam = {
  u"Drużyna", u"Sterowanie", u"Drużyna współpracy", u"Najemnik", u"Gracz", u"Bez gracza", u"Wybrano P%d",
  u"Przypisz", u"Zwolnij", u"Wybierz najemnika i połączonego gracza."
};
static constexpr PadMapperText kPadText = {
  u"Konfiguracja kontrolera", u"Warstwa podstawowa", u"Warstwa RB", u"Niezapisane zmiany", u"Wejście", u"Przypisanie", u"Kontroler odłączony",
  {u"Warstwa", u"Kontroler", u"Zapisz", u"Wczytaj", u"Domyślne", u"Poprz. strona", u"Nast. strona", u"Przypisanie -", u"Przypisanie +", u"Wybierz klawisz"},
  {u"", u"Zapisz lub wczytaj przed zmianą pada.", u"Przypisania zapisane.", u"Nie udało się zapisać.",
   u"Przypisania wczytane.", u"Nie udało się wczytać.", u"Wczytano domyślne. Zapisz, by zastosować.",
   u"Nieznany klawisz. Spróbuj innego lub Esc.", u"Naciśnij klawisz. Esc anuluje.",
   u"Obsługa kontrolera wyłączona.", u"Naciśnij przycisk pada, by dołączyć.", u"Podłącz pad, aby zmienić przypisania.",
   u"Najemnik przypisany.", u"Usunięto przypisanie.", u"Wybierz połączonego gracza.", u"Przypisanie jest teraz niedostępne.",
   u"Kontroler połączony."},
  u"Brak", u"Klik lewym", u"Klik prawym", u"Rolka w górę", u"Rolka w dół", u"Przekaż sterowanie", u"Przytrzymaj",
  {u"Krzyżak góra", u"Krzyżak dół", u"Krzyżak lewo", u"Krzyżak prawo"}
};
#elif defined(RUSSIAN)
static constexpr PadReconnectText kPadReconnect = {
  u"Подключение геймпада", u"Игрок P%d", u"Крестовина выбирает. %s подтверждает.",
  u"%s отменяет выбор.", u"Нажмите кнопку на геймпаде.", u"Выбор", u"Подтвердите место игрока. %s открывает PAD.", u"Отмена"
};
static constexpr PadTeamText kPadTeam = {
  u"Отряд", u"Кнопки", u"Отряд в кооперативе", u"Наёмник", u"Игрок", u"Без игрока", u"Выбран P%d",
  u"Назначить", u"Освободить", u"Выберите наёмника и подключённого игрока."
};
static constexpr PadMapperText kPadText = {
  u"Настройка геймпада", u"Основной слой", u"Слой RB", u"Есть изменения", u"Кнопка", u"Назначение", u"Геймпад отключён",
  {u"Слой", u"Геймпад", u"Сохранить", u"Загрузить", u"По умолчанию", u"Пред. стр.", u"След. стр.", u"Назначение -", u"Назначение +", u"Выбор клавиши"},
  {u"", u"Перед сменой геймпада сохраните или загрузите.", u"Назначения сохранены.", u"Не удалось сохранить.",
   u"Назначения загружены.", u"Не удалось загрузить.", u"Восстановлены настройки. Сохраните их.",
   u"Неизвестная клавиша. Выберите другую или Esc.", u"Нажмите клавишу. Esc отменяет.",
   u"Управление с геймпада выключено.", u"Нажмите кнопку геймпада, чтобы войти.", u"Подключите геймпад для настройки.",
   u"Наёмник назначен.", u"Назначение снято.", u"Выберите подключённого игрока.", u"Назначение сейчас недоступно.",
   u"Геймпад подключён."},
  u"Нет", u"Левый клик", u"Правый клик", u"Колесо вверх", u"Колесо вниз", u"Передать управление", u"Удерживать",
  {u"Крестовина вверх", u"Крестовина вниз", u"Крестовина влево", u"Крестовина вправо"}
};
#else
static constexpr PadReconnectText kPadReconnect = {
  u"Reconnect controller", u"Player P%d", u"D-pad selects. %s confirms.",
  u"%s cancels.", u"Press a button on the returning pad.", u"Available", u"Confirm your controller slot. %s opens PAD.", u"Cancel"
};
static constexpr PadTeamText kPadTeam = {
  u"Team", u"Bindings", u"Co-op team", u"Mercenary", u"Player", u"Unassigned", u"Recipient P%d",
  u"Assign", u"Unassign", u"Select a mercenary and a connected player."
};
static constexpr PadMapperText kPadText = {
  u"Controller Mapping", u"Base layer", u"RB layer", u"Unsaved changes", u"Input", u"Binding", u"Controller offline",
  {u"Layer", u"Controller", u"Save", u"Reload", u"Defaults", u"Prev. page", u"Next page", u"Binding -", u"Binding +", u"Choose key"},
  {u"", u"Save or reload before switching controllers.", u"Bindings saved.", u"Could not save bindings.",
   u"Bindings reloaded.", u"Could not reload bindings.", u"Defaults restored. Save to apply.",
   u"Unsupported key. Try another or press Esc.", u"Press a key. Esc cancels.",
   u"Controller input is disabled.", u"Press a controller button to join.", u"Connect a controller to edit bindings.",
   u"Mercenary assigned.", u"Mercenary unassigned.", u"Select a connected player.", u"Assignment is unavailable right now.",
   u"Controller reconnected."},
  u"Unbound", u"Left click", u"Right click", u"Wheel up", u"Wheel down", u"Hand over control", u"Hold",
  {u"D-pad up", u"D-pad down", u"D-pad left", u"D-pad right"}
};
#endif
