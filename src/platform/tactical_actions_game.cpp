// JA2 native port: bridge the action strip to the original tactical UI and its VFS resources.
#include "tactical_actions_game.h"
#include "tactical_aid_game.h"
#include "tactical_consumable_game.h"
#include "tactical_field_game.h"
#include "tactical_inventory_game.h"
#include "tactical_equipment_game.h"
#include "tactical_roster.h"
#include "hud_art.h"
#include "hud_log_game.h"
#include "strategy_side_game.h"
#include "strategy_actions_game.h"

#include "sgp.h"
#include "Animation Control.h"
#include "Button System.h"
#include "Font.h"
#include "Font Control.h"
#include "GameSettings.h"
#include "DisplayCover.h"
#include "Handle UI.h"
#include "Interface.h"
#include "Interface Control.h"
#include "Interface Items.h"
#include "Isometric Utils.h"
#include "Interface Panels.h"
#include "Items.h"
#include "Auto Reload.h"
#include "LOS.h"
#include "PATHAI.H"
#include "Map Information.h"
#include "Overhead.h"
#include "Points.h"
#include "Radar Screen.h"
#include "Soldier Functions.h"
#include "Soldier macros.h"
#include "Timer Control.h"
#include "Text.h"
#include "UI Cursors.h"
#include "Utilities.h"
#include "Vehicles.h"
#include "Weapons.h"
#include "WordWrap.h"
#include "coop.h"
#include "hud_cover.h"
#include "english.h"
#include "input.h"
#include "ja2_etrle.h"
#include "ja2n_lang.h"
#include "lighting.h"
#include "overhead map.h"
#include "opplist.h"
#include "renderworld.h"
#include "scale_ini.h"
#include "screenids.h"
#include "strategicmap.h"
#include "vobject.h"
#include "vobject_blitters.h"
#include "vsurface.h"
#include "worlddef.h"
#include "worldman.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <exception>
#include <string>

extern UINT32 guiCurrentScreen, guiSMPanel;
extern int SM_DONE_X;
extern int LOCATION_NAME_TM_X, LOCATION_NAME_TM_Y;
extern INT32 giSMStealthButton;
extern BOOLEAN gfDisplayFullCountRing;
extern BOOLEAN gfInItemPickupMenu;
extern void HandleTBToggleStealth();
extern void HandleTBSoldierRun();
extern void TacticalLookAtPoint(INT16, INT16);
extern void HandleStanceChangeFromUIKeys(UINT8);
extern BOOLEAN SoldierCanAffordNewStance(SOLDIERTYPE *, UINT8, BOOLEAN);
extern void UIHandleMercAttackFromActionStrip(SOLDIERTYPE *, SOLDIERTYPE *, INT8);
extern INT8 gbStanceButPos[2][3][3];
extern CHAR16 *GetTerrainName(const UINT8 &);
ja2n::coop::Arbiter *ja2n_coop_arbiter();

namespace {
Ja2TacticalLayout layout{};
Ja2TacticalPress press{};
Ja2TacticalLayout portrait_layout{};
Ja2TacticalPress portrait_press{};
struct EnemyPress {
    Ja2TacticalIdentity subject{};
    unsigned aim_step = 0;
    int holder = 0;
    bool confirmed = false, valid = false;
    uintptr_t device = 0;
    bool has_device = false;

    bool operator==(const EnemyPress &other) const
    {
        const auto &a = subject;
        const auto &b = other.subject;
        return valid && other.valid && holder == other.holder && aim_step == other.aim_step &&
            confirmed == other.confirmed && a.actor == b.actor && a.target == b.target &&
            a.weapon == b.weapon && a.item == b.item && a.mode == b.mode &&
            a.scope == b.scope && a.level == b.level;
    }
};
EnemyPress enemy_press{}, portrait_enemy_press{}, command_enemy_press{};
struct EquipmentPress {
    TacticalEquipment gear{};
    const void *previous_hand = nullptr;
    unsigned actor = 0;
    int holder = 0;
    uintptr_t device = 0;
    bool has_device = false;

    bool operator==(const EquipmentPress &other) const
    {
        return gear.source_entry && gear.source_entry == other.gear.source_entry && gear.source == other.gear.source &&
            gear.item == other.gear.item && gear.equipped == other.gear.equipped && gear.ap == other.gear.ap &&
            gear.source_condition == other.gear.source_condition &&
            previous_hand == other.previous_hand && actor == other.actor && holder == other.holder;
    }
};
EquipmentPress equipment_press{}, command_equipment_press{};
Ja2TacticalLayout crew_layout{};
Ja2TacticalPress crew_press{};
unsigned crew_subject = NOBODY;
Ja2TacticalAim aim{};
UINT32 stance_objects = 0;
bool tried_stance_objects = false;
bool drawn = false;
bool physical_sidebar_drawn = false;
Ja2TacticalRect blank_team_gap{};
bool gear_open = false;
bool personal_open = false;
uint32_t offered_gear = 0;
TacticalEquipment equipment_rows[JA2_TACTICAL_CAMO - JA2_TACTICAL_DRINK + 1]{};
unsigned personal_actor = NOBODY, personal_page = 0;
TacticalConsumables personal_inventory;
struct PersonalPress {
    unsigned actor = NOBODY;
    unsigned instance = 0;
    int holder = 0;
    TacticalConsumable choice{};
    uintptr_t device = 0;
    bool has_device = false;
} personal_press;
PersonalPress compact_personal_choice{};
constexpr unsigned personal_rows = JA2_TACTICAL_PERSONAL_LAST - JA2_TACTICAL_PERSONAL_FIRST + 1;
Ja2TacticalLayout compact_personal{};
Ja2TacticalPress compact_personal_press{};
unsigned compact_personal_actor = 0;
bool compact_personal_from_sidebar = false;

int aim_target = NOBODY;
unsigned aid_actor = NOBODY;
unsigned aid_ally = NOBODY;
struct AidPress { unsigned actor = NOBODY; unsigned patient = NOBODY; unsigned actor_instance = 0; unsigned patient_instance = 0; uintptr_t device = 0; bool has_device = false; };
AidPress aid_press{};
struct FieldChip {
    TacticalField view;
    Ja2FieldPosition position{};
    INT16 center_x = 0, center_y = 0;
    bool touch = false;
};
FieldChip field_chip;
FieldChip pending_touch_field;
Ja2FieldIdentity context_target{}, context_pressed{}, context_preferred{};
uintptr_t context_pressed_device = 0;
bool has_context_pressed_device = false;
bool pending_context = false;
Ja2TacticalRect context_button{};
Ja2TacticalPress context_press{};
Ja2TacticalCommands command_layout{};
Ja2TacticalPress command_press{};
struct CommandSubject {
    unsigned id = NOBODY, generation = 0;
    int x = 0, y = 0, z = 0;
    bool operator==(const CommandSubject &other) const
    {
        return id == other.id && generation == other.generation && x == other.x && y == other.y && z == other.z;
    }
};
CommandSubject command_subject{}, pressed_command_subject{};
struct CommandLook {
    CommandSubject subject;
    int x, y, center_x, center_y, level;
} command_look{};
bool commands_open = false, command_inventory = false, commands_docked = false;
TacticalInventorySelection command_item{}, pressed_inventory_item{};
TacticalInventoryAttach pressed_inventory_attach{};
UINT16 pressed_attach_item = NOTHING;
Ja2TacticalPress field_press{};
Ja2TacticalPress touch_field_press{};
Ja2FieldIdentity field_pressed{};
const INT8 stances[] = {ANIM_STAND, ANIM_CROUCH, ANIM_PRONE};

struct CoverSample {
    Ja2HudCover cover;
    INT32 grid = NOWHERE;
    unsigned actor = NOBODY;
    INT16 level = 0;
    UINT32 measured = 0;
};
CoverSample cover_sample;
struct ShotPassageSample {
    unsigned actor = NOBODY;
    unsigned target = NOBODY;
    INT32 grid = NOWHERE;
    INT16 level = 0;
    INT32 target_grid = NOWHERE;
    INT16 target_level = 0;
    int passage = -1;
};
ShotPassageSample shot_passage_sample;

#if defined(GERMAN)
constexpr CHAR16 route_cost[] = u"Weg %d %s", route_left[] = u"Übrig %d %s";
constexpr CHAR16 route_blocked[] = u"Kein Weg", route_level[] = u"Andere Ebene", route_short[] = u"AP fehlen";
constexpr CHAR16 route_list_label[] = u"Gruppenwege", route_title[] = u"Wege zu Kachel %d, %d";
constexpr CHAR16 route_close[] = u"Schließen";
constexpr CHAR16 route_noise[] = u"Lärm";
#elif defined(FRENCH)
constexpr CHAR16 route_cost[] = u"Trajet %d %s", route_left[] = u"Reste %d %s";
constexpr CHAR16 route_blocked[] = u"Pas de chemin", route_level[] = u"Autre niveau", route_short[] = u"PA insuffisants";
constexpr CHAR16 route_list_label[] = u"Trajets", route_title[] = u"Trajets vers la case %d, %d";
constexpr CHAR16 route_close[] = u"Fermer";
constexpr CHAR16 route_noise[] = u"Bruit";
#elif defined(POLISH)
constexpr CHAR16 route_cost[] = u"Droga %d %s", route_left[] = u"Zostaje %d %s";
constexpr CHAR16 route_blocked[] = u"Brak drogi", route_level[] = u"Inny poziom", route_short[] = u"Brak PA";
constexpr CHAR16 route_list_label[] = u"Trasy", route_title[] = u"Trasy na pole %d, %d";
constexpr CHAR16 route_close[] = u"Zamknij";
constexpr CHAR16 route_noise[] = u"Hałas";
#elif defined(RUSSIAN)
constexpr CHAR16 route_cost[] = u"Путь %d %s", route_left[] = u"Остаток %d %s";
constexpr CHAR16 route_blocked[] = u"Нет пути", route_level[] = u"Другой этаж", route_short[] = u"Мало ОД";
constexpr CHAR16 route_list_label[] = u"Маршруты", route_title[] = u"Маршруты к клетке %d, %d";
constexpr CHAR16 route_close[] = u"Закрыть";
constexpr CHAR16 route_noise[] = u"Шум";
#else
constexpr CHAR16 route_cost[] = u"Path %d %s", route_left[] = u"Left %d %s";
constexpr CHAR16 route_blocked[] = u"No path", route_level[] = u"Other level", route_short[] = u"Not enough AP";
constexpr CHAR16 route_list_label[] = u"Group paths", route_title[] = u"Paths to tile %d, %d";
constexpr CHAR16 route_close[] = u"Close";
constexpr CHAR16 route_noise[] = u"Noise";
#endif

#if defined(GERMAN)
constexpr CHAR16 passage_format[] = u"Durchgang %d%%";
constexpr const CHAR16 *ballistic_tier_labels[4] = {u"Offen", u"Leicht", u"Mittel", u"Schwer"};
#elif defined(FRENCH)
constexpr CHAR16 passage_format[] = u"Passage %d%%";
constexpr const CHAR16 *ballistic_tier_labels[4] = {u"Dégagé", u"Faible", u"Moyen", u"Lourd"};
#elif defined(POLISH)
constexpr CHAR16 passage_format[] = u"Przelot %d%%";
constexpr const CHAR16 *ballistic_tier_labels[4] = {u"Czysto", u"Lekka", u"Śred.", u"Ciężka"};
#elif defined(RUSSIAN)
constexpr CHAR16 passage_format[] = u"Пробитие %d%%";
constexpr const CHAR16 *ballistic_tier_labels[4] = {u"Открыто", u"Легк.", u"Средн.", u"Тяж."};
#else
constexpr CHAR16 passage_format[] = u"Through %d%%";
constexpr const CHAR16 *ballistic_tier_labels[4] = {u"Open", u"Light", u"Medium", u"Heavy"};
#endif

#if defined(GERMAN)
constexpr CHAR16 field_title[] = u"Sichtschutz";
constexpr CHAR16 east[] = u"O";
constexpr CHAR16 field_format[] = u"Kachel %d, %d";
constexpr CHAR16 crew_format[] = u"%d ausgewählt";
constexpr CHAR16 roof[] = u"Dach";
constexpr CHAR16 ap_format[] = u"%s / %d AP";
constexpr CHAR16 ap_unit[] = u"AP";
constexpr CHAR16 terrain_title[] = u"Gelände";
constexpr const CHAR16 *water_terrain[] = {u"Flachwasser", u"Mitteltiefes Wasser", u"Tiefwasser"};
constexpr CHAR16 light_format[] = u"Licht %d%%";
constexpr CHAR16 cover_legend[] = u"3 verdeckt";
constexpr CHAR16 full_magazine[] = u"Voll";
#elif defined(FRENCH)
constexpr CHAR16 field_title[] = u"Visibilité";
constexpr CHAR16 east[] = u"E";
constexpr CHAR16 field_format[] = u"Case %d, %d";
constexpr CHAR16 crew_format[] = u"%d sélectionnés";
constexpr CHAR16 roof[] = u"Toit";
constexpr CHAR16 ap_format[] = u"%s / %d PA";
constexpr CHAR16 ap_unit[] = u"PA";
constexpr CHAR16 terrain_title[] = u"Terrain";
constexpr const CHAR16 *water_terrain[] = {u"Eau peu profonde", u"Profondeur moyenne", u"Eau profonde"};
constexpr CHAR16 light_format[] = u"Lumière %d%%";
constexpr CHAR16 cover_legend[] = u"3 à couvert";
constexpr CHAR16 full_magazine[] = u"Plein";
#elif defined(POLISH)
constexpr CHAR16 field_title[] = u"Widoczność";
constexpr CHAR16 east[] = u"E";
constexpr CHAR16 field_format[] = u"Pole %d, %d";
constexpr CHAR16 crew_format[] = u"%d wybranych";
constexpr CHAR16 roof[] = u"Dach";
constexpr CHAR16 ap_format[] = u"%s / %d PA";
constexpr CHAR16 ap_unit[] = u"PA";
constexpr CHAR16 terrain_title[] = u"Teren";
constexpr const CHAR16 *water_terrain[] = {u"Płytka woda", u"Średnia głębokość", u"Głęboka woda"};
constexpr CHAR16 light_format[] = u"Światło %d%%";
constexpr CHAR16 cover_legend[] = u"3 ukryty";
constexpr CHAR16 full_magazine[] = u"Pełny";
#elif defined(RUSSIAN)
constexpr CHAR16 field_title[] = u"Скрытность";
constexpr CHAR16 east[] = u"В";
constexpr CHAR16 field_format[] = u"Клетка %d, %d";
constexpr CHAR16 crew_format[] = u"Выбрано: %d";
constexpr CHAR16 roof[] = u"Крыша";
constexpr CHAR16 ap_format[] = u"%s / %d ОД";
constexpr CHAR16 ap_unit[] = u"ОД";
constexpr CHAR16 terrain_title[] = u"Местность";
constexpr const CHAR16 *water_terrain[] = {u"Мелководье", u"Средняя глубина", u"Глубокая вода"};
constexpr CHAR16 light_format[] = u"Свет %d%%";
constexpr CHAR16 cover_legend[] = u"3 скрыт";
constexpr CHAR16 full_magazine[] = u"Полон";
#else
constexpr const CHAR16 *water_terrain[] = {u"Shallow water", u"Medium depth", u"Deep water"};
constexpr CHAR16 field_title[] = u"Visual cover";
constexpr CHAR16 east[] = u"E";
constexpr CHAR16 field_format[] = u"Tile %d, %d";
constexpr CHAR16 crew_format[] = u"%d selected";
constexpr CHAR16 roof[] = u"Roof";
constexpr CHAR16 ap_format[] = u"%s / %d AP";
constexpr CHAR16 ap_unit[] = u"AP";
constexpr CHAR16 terrain_title[] = u"Terrain";
constexpr CHAR16 light_format[] = u"Light %d%%";
constexpr CHAR16 cover_legend[] = u"3 hidden";
constexpr CHAR16 full_magazine[] = u"Full";
#endif

#if defined(RUSSIAN)
const CHAR16 *const bearings[] = {u"С", east, u"Ю", u"З"};
#elif defined(FRENCH)
const CHAR16 *const bearings[] = {u"N", east, u"S", u"O"};
#else
const CHAR16 *const bearings[] = {u"N", east, u"S", u"W"};
#endif

#if defined(GERMAN)
constexpr const CHAR16 *navigation_text[] = {u"Voriger Feind", u"Feind wählen", u"Voriger Söldner",
    u"Söldner wählen", u"Inventar öffnen", u"Inventar schließen", u"Nächster Feind", u"Nächster Söldner"};
const CHAR16 *const action_text[] = {u"", u"Stehen", u"Knien", u"Liegen", u"Leise",
    u"Nachladen", u"Nächster Feind", u"Zielen", u"Schießen",
    u"Ausrüstung", u"Trinken", u"Nachtsicht", u"Fernglas", u"Tarnung", u"Feuerart", u"Nächster Söldner", u"Selbst verbinden", u"Kamerad verbinden"};
const CHAR16 *const fire_mode_text[] = {u"Einzelschuss", u"Salve", u"Automatik", u"Werfer", u"Werfersalve",
    u"Werferautomatik", u"Unterlauf", u"Unterlaufsalve", u"Unterlaufautomatik", u"Bajonett"};
constexpr CHAR16 unjam_text[] = u"Ladehemmung beheben";
constexpr CHAR16 chamber_text[] = u"Durchladen";
const CHAR16 *const aid_text[] = {u"", u"Beschäftigt", u"Kein Patient", u"Keine Blutung", u"Medizin fehlt", u"Zu weit",
    u"Kein Verbandzeug", u"Ausrüsten nicht möglich", u"Zu wenig AP"};
const CHAR16 *const gear_text[] = {u"", u"Fehlt", u"Nicht nutzbar", u"Nicht zugänglich", u"Kein Wechsel nötig", u"Zu wenig AP"};
const CHAR16 *const equipped_text = u"Ausgerüstet";
const CHAR16 *const status_text[] = {u"Ziel wählen", u"Zielen bestätigen", u"Zielstufe", u"Kein Feind in Sicht",
    u"Keine Waffe", u"Magazin voll", u"Keine Munition", u"Zu wenig AP", u"Ladehemmung", u"Schuss gesperrt"};
const CHAR16 *const reload_short[] = {u"Waffenlos", full_magazine, u"Muni fehlt", u"AP fehlen", u"Klemmt"};
#elif defined(FRENCH)
constexpr const CHAR16 *navigation_text[] = {u"Ennemi précéd.", u"Choisir ennemi", u"Merc. précédent",
    u"Choisir merc.", u"Ouvrir inventaire", u"Fermer inventaire", u"Ennemi suivant", u"Merc. suivant"};
const CHAR16 *const action_text[] = {u"", u"Debout", u"Accroupi", u"Couché", u"Discret",
    u"Recharger", u"Ennemi suivant", u"Viser", u"Tirer",
    u"Équipement", u"Boire", u"Vision nocturne", u"Jumelles", u"Camouflage", u"Mode de tir", u"Mercenaire suiv.", u"Se bander", u"Soigner allié"};
const CHAR16 *const fire_mode_text[] = {u"Coup par coup", u"Rafale", u"Automatique", u"Lance-grenades", u"Rafale lance-grenades",
    u"Lance-grenades auto", u"Arme sous canon", u"Rafale sous canon", u"Auto sous canon", u"Baïonnette"};
constexpr CHAR16 unjam_text[] = u"Désenrayer";
constexpr CHAR16 chamber_text[] = u"Chambrer";
const CHAR16 *const aid_text[] = {u"", u"Occupé", u"Sans patient", u"Ne saigne pas", u"Soins insuffisants", u"Trop loin",
    u"Sans trousse", u"Équipement bloqué", u"PA insuffisants"};
const CHAR16 *const gear_text[] = {u"", u"Absent", u"Inutilisable", u"Inaccessible", u"Aucun changement", u"PA insuffisants"};
const CHAR16 *const equipped_text = u"Équipé";
const CHAR16 *const status_text[] = {u"Choisir une cible", u"Confirmer la visée", u"Visée", u"Aucun ennemi visible",
    u"Sans arme", u"Chargeur plein", u"Sans munitions", u"PA insuffisants", u"Arme enrayée", u"Tir impossible"};
const CHAR16 *const reload_short[] = {u"Sans arme", full_magazine, u"Sans mun.", u"Peu de PA", u"Enrayé"};
#elif defined(POLISH)
constexpr const CHAR16 *navigation_text[] = {u"Poprz. wróg", u"Wybierz wroga", u"Poprz. najemnik",
    u"Wybierz najemnika", u"Otwórz ekwipunek", u"Zamknij ekwipunek", u"Nast. wróg", u"Nast. najemnik"};
const CHAR16 *const action_text[] = {u"", u"Stój", u"Kucnij", u"Leż", u"Cicho",
    u"Przeładuj", u"Nast. wróg", u"Celuj", u"Strzel",
    u"Sprzęt", u"Pij", u"Noktowizja", u"Lornetka", u"Kamuflaż", u"Tryb ognia", u"Nast. najemnik", u"Opatrz siebie", u"Opatrz sojusznika"};
const CHAR16 *const fire_mode_text[] = {u"Pojedynczy", u"Seria", u"Automatyczny", u"Granatnik", u"Seria z granatnika",
    u"Granatnik auto", u"Broń podlufowa", u"Seria podlufowa", u"Podlufowa auto", u"Bagnet"};
constexpr CHAR16 unjam_text[] = u"Usuń zacięcie";
constexpr CHAR16 chamber_text[] = u"Przeładuj nabój";
const CHAR16 *const aid_text[] = {u"", u"Zajęty", u"Brak pacjenta", u"Brak krwawienia", u"Brak medycyny", u"Za daleko",
    u"Brak apteczki", u"Brak miejsca", u"Za mało PA"};
const CHAR16 *const gear_text[] = {u"", u"Brak", u"Nie nadaje się", u"Niedostępny", u"Bez zmiany", u"Za mało PA"};
const CHAR16 *const equipped_text = u"Wyposażono";
const CHAR16 *const status_text[] = {u"Wybierz cel", u"Potwierdź cel", u"Celowanie", u"Nie widać wroga",
    u"Bez broni", u"Pełny magazynek", u"Brak amunicji", u"Za mało PA", u"Zacięta broń", u"Strzał niemożliwy"};
const CHAR16 *const reload_short[] = {u"Bez broni", full_magazine, u"Brak am.", u"Mało PA", u"Zacięta"};
#elif defined(RUSSIAN)
constexpr const CHAR16 *navigation_text[] = {u"Пред. враг", u"Выбрать врага", u"Пред. наёмник",
    u"Выбрать наёмника", u"Открыть инвентарь", u"Закрыть инвентарь", u"След. враг", u"След. наёмник"};
const CHAR16 *const action_text[] = {u"", u"Стоя", u"Сидя", u"Лёжа", u"Тихо",
    u"Зарядить", u"След. враг", u"Прицел", u"Огонь",
    u"Снаряжение", u"Пить", u"Ночное зрение", u"Бинокль", u"Камуфляж", u"Режим огня", u"След. наёмник", u"Перевязать себя", u"Перевязать бойца"};
const CHAR16 *const fire_mode_text[] = {u"Одиночный", u"Очередь", u"Автоматический", u"Гранатомёт", u"Очередь гранатомёта",
    u"Гранатомёт авто", u"Подствольное оружие", u"Очередь подствольного", u"Подствольный авто", u"Штык"};
constexpr CHAR16 unjam_text[] = u"Устранить затор";
constexpr CHAR16 chamber_text[] = u"Дослать патрон";
const CHAR16 *const aid_text[] = {u"", u"Занят", u"Нет пациента", u"Нет кровотечения", u"Нет навыка", u"Далеко",
    u"Нет аптечки", u"Нет места", u"Мало ОД"};
const CHAR16 *const gear_text[] = {u"", u"Нет предмета", u"Непригодно", u"Нет доступа", u"Без изменений", u"Мало ОД"};
const CHAR16 *const equipped_text = u"Используется";
const CHAR16 *const status_text[] = {u"Выберите цель", u"Подтвердите цель", u"Прицел", u"Врагов не видно",
    u"Нет оружия", u"Полный магазин", u"Нет патронов", u"Мало ОД", u"Оружие заклинило", u"Выстрел невозможен"};
const CHAR16 *const reload_short[] = {u"Без оруж.", full_magazine, u"Нет патр.", u"Мало ОД", u"Затор"};
#else
constexpr const CHAR16 *navigation_text[] = {u"Prev enemy", u"Select enemy", u"Prev merc",
    u"Select merc", u"Open inventory", u"Close inventory", u"Next enemy", u"Next merc"};
const CHAR16 *const action_text[] = {u"", u"Stand", u"Crouch", u"Prone", u"Quiet",
    u"Reload", u"Next enemy", u"Aim", u"Fire",
    u"Equipment", u"Drink", u"Night optics", u"Binoculars", u"Camouflage", u"Fire mode", u"Next merc", u"Bandage self", u"Bandage ally"};
const CHAR16 *const fire_mode_text[] = {u"Single", u"Burst", u"Automatic", u"Launcher", u"Launcher burst",
    u"Launcher auto", u"Underbarrel", u"Underbarrel burst", u"Underbarrel auto", u"Bayonet"};
constexpr CHAR16 unjam_text[] = u"Clear jam";
constexpr CHAR16 chamber_text[] = u"Chamber";
const CHAR16 *const aid_text[] = {u"", u"Busy", u"No patient", u"Not bleeding", u"No medical skill", u"Too far",
    u"No first aid kit", u"Cannot equip kit", u"Not enough AP"};
const CHAR16 *const gear_text[] = {u"", u"Missing", u"Unusable", u"Inaccessible", u"No change needed", u"Not enough AP"};
const CHAR16 *const equipped_text = u"Equipped";
const CHAR16 *const status_text[] = {u"Select a target", u"Confirm aim", u"Aim level", u"No visible enemy",
    u"No weapon", u"Magazine full", u"No ammunition", u"Not enough AP", u"Weapon jammed", u"Cannot fire"};
const CHAR16 *const reload_short[] = {u"Unarmed", full_magazine, u"No ammo", u"Low AP", u"Jammed"};
#endif

#if defined(GERMAN)
const CHAR16 *const field_actions[] = {u"", u"Öffnen", u"Schließen", u"Schloss", u"Draht kappen",
    u"Aufheben", u"Gegenstände", u"Hochklettern", u"Hinabklettern",
    u"Über den Zaun", u"Mauer hoch", u"Durchs Fenster", u"Durchs Glas", u"Ansprechen", u"Öffnen", u"Schließen", u"Einsteigen", u"Aussteigen", u"Selbsthilfe", u"Trinken", u"Verbinden"};
const CHAR16 *const field_status[] = {u"", u"", u"Blockiert", u"Zuerst herangehen", u"Drahtschere nicht nutzbar", u"Zu wenig AP",
    u"Rucksack blockiert"};
#elif defined(FRENCH)
const CHAR16 *const field_actions[] = {u"", u"Ouvrir", u"Fermer", u"Verrouillée", u"Couper le fil",
    u"Ramasser", u"Objets", u"Monter", u"Descendre",
    u"Franchir la clôture", u"Escalader", u"Passer par la fenêtre", u"Sauter à travers la vitre", u"Parler", u"Ouvrir", u"Fermer", u"Embarquer", u"Descendre", u"Se panser", u"Boire", u"Soigner"};
const CHAR16 *const field_status[] = {u"", u"", u"Bloqué", u"Approchez", u"Pince indisponible", u"PA insuffisants", u"Sac encombrant"};
#elif defined(POLISH)
const CHAR16 *const field_actions[] = {u"", u"Otwórz", u"Zamknij", u"Zamek", u"Przetnij drut",
    u"Podnieś", u"Przedmioty", u"Na dach", u"Zejdź",
    u"Przeskocz płot", u"Na mur", u"Przeskocz przez okno", u"Skocz przez szybę", u"Porozmawiaj", u"Otwórz", u"Zamknij", u"Wsiądź", u"Wysiądź", u"Opatrz się", u"Napij się", u"Opatrz"};
const CHAR16 *const field_status[] = {u"", u"", u"Zablokowane", u"Podejdź", u"Nożyce niedostępne", u"Za mało PA", u"Plecak przeszkadza"};
#elif defined(RUSSIAN)
const CHAR16 *const field_actions[] = {u"", u"Открыть", u"Закрыть", u"Заперто", u"Резать",
    u"Поднять", u"Предметы", u"Подняться", u"Спуститься",
    u"Через забор", u"На стену", u"Прыгнуть в окно", u"Прыгнуть сквозь стекло", u"Поговорить", u"Открыть", u"Закрыть", u"Сесть", u"Выйти", u"Перевязка", u"Попить", u"Перевязать"};
const CHAR16 *const field_status[] = {u"", u"", u"Заблокировано", u"Подойдите", u"Кусачки недоступны", u"Мало ОД", u"Мешает рюкзак"};
#else
const CHAR16 *const field_actions[] = {u"", u"Open door", u"Close door", u"Door lock", u"Cut wire",
    u"Pick up item", u"Choose items", u"Climb up", u"Climb down",
    u"Vault fence", u"Climb wall", u"Jump through window", u"Jump through glass", u"Talk", u"Open", u"Close", u"Get in", u"Get out", u"Bandage self", u"Drink", u"Treat ally"};
const CHAR16 *const field_status[] = {u"", u"", u"Blocked", u"Move closer", u"Cutters unavailable", u"Not enough AP", u"Backpack blocks climb"};
#endif

static_assert(sizeof(field_actions) / sizeof(field_actions[0]) == JA2_FIELD_AID_ALLY + 1, "Each field action needs a label");
static_assert(sizeof(field_status) / sizeof(field_status[0]) == JA2_FIELD_BACKPACK + 1, "Each field status needs a label");
static_assert(sizeof(action_text) / sizeof(action_text[0]) == JA2_TACTICAL_PERSONAL, "Each fixed action needs a label");
static_assert(sizeof(fire_mode_text) / sizeof(fire_mode_text[0]) == NUM_WEAPON_MODES, "Each native fire mode needs a label");
static_assert(sizeof(gear_text) / sizeof(gear_text[0]) == JA2_GEAR_NO_AP + 1, "Each equipment status needs a label");

static_assert(sizeof(aid_text) / sizeof(aid_text[0]) == JA2_AID_NO_AP + 1, "Each aid status needs a label");

enum StatusText { SELECT_TARGET, CONFIRM_AIM, AIM_LEVEL, NO_ENEMY, NO_WEAPON, MAGAZINE_FULL,
                  NO_AMMO, NO_AP, JAMMED, CANNOT_FIRE, READY };
static_assert(sizeof(reload_short) / sizeof(*reload_short) == JAMMED - NO_WEAPON + 1,
    "Each reload status needs a compact label");

int text_width(const CHAR16 *label)
{
    return StringPixLength(const_cast<CHAR16 *>(label), TINYFONT1);
}

const CHAR16 *reload_label(StatusText status, int interior_width)
{
    const auto *label = status_text[status];
    if (status >= NO_WEAPON && status <= JAMMED && text_width(label) > interior_width)
        return reload_short[status - NO_WEAPON];
    return label;
}

Ja2TacticalSidebarWidths button_label_widths()
{
    static HVOBJECT previous_font = nullptr;
    static Ja2TacticalSidebarWidths widths{};
    const auto font = GetFontObject(TINYFONT1);
    if (font && font != previous_font) {
        previous_font = font;
        // Leave six pixels for the frame and one for the native pressed offset.
        widths = {text_width(action_text[JA2_TACTICAL_AIM]) + 7, text_width(action_text[JA2_TACTICAL_FIRE]) + 7};
    }
    return widths;
}

bool turn_based()
{
    return (gTacticalStatus.uiFlags & (TURNBASED | INCOMBAT)) == (TURNBASED | INCOMBAT);
}

const std::string &tactical_setting()
{
    static const std::string setting = [] {
        const char *env = std::getenv("JA2N_TACTICAL_ACTIONS");
        return env && *env ? std::string(env) : ja2n_native_ini("tactical_actions", "auto");
    }();
    return setting;
}

bool tactical_surface_allowed()
{
    return tactical_setting() != "0" && guiCurrentScreen == GAME_SCREEN && gfWorldLoaded && !InOverheadMap() &&
        !(guiTacticalInterfaceFlags & INTERFACE_SHOPKEEP_INTERFACE) &&
        !(gTacticalStatus.uiFlags & (ENGAGED_IN_CONV | LOADING_SAVED_GAME)) &&
        !gfInItemPickupMenu;
}

bool modal_inventory_popup()
{
    return InItemDescriptionBox() || InItemStackPopup() || InSectorStackPopup() || InKeyRingPopup();
}

Ja2TacticalRect team_gap_on_screen()
{
    if (gsCurInterfacePanel != TEAM_PANEL || !blank_team_gap.w)
        return {};
    return {INTERFACE_START_X + blank_team_gap.x, INTERFACE_START_Y + blank_team_gap.y,
        blank_team_gap.w, blank_team_gap.h};
}

std::array<Ja2TacticalRect, 2> panel_wings()
{
    const int left = INTERFACE_START_X;
    int right = left + INTERFACE_WIDTH;
    int y = INTERFACE_START_Y;
    if (gsCurInterfacePanel == SM_PANEL) {
        ETRLEObject frame{};
        if (!guiSMPanel || !GetVideoObjectETRLEPropertiesFromIndex(guiSMPanel, &frame, UsingNewInventorySystem()))
            return {};
        right = left + frame.usWidth;
        y = INV_INTERFACE_START_Y;
    }
    if (y >= SCREEN_HEIGHT || right > SCREEN_WIDTH)
        return {};
    return {{{0, y, left, SCREEN_HEIGHT - y}, {right, y, SCREEN_WIDTH - right, SCREEN_HEIGHT - y}}};
}

Ja2TacticalLayout portrait_dock()
{
    if (gsCurInterfacePanel != TEAM_PANEL)
        return {};
    const auto wings = panel_wings();
    const auto &right = wings[1];
    const auto labels = button_label_widths();
    Ja2TacticalLayout dock{};
    ja2_tactical_place_roster_target(&dock, {right.x + 4, right.y + 6, right.w - 8, right.h - 12},
                                    labels.aim, labels.fire);
    return dock;
}

SOLDIERTYPE *active_soldier();
unsigned visible_enemy_count(const SOLDIERTYPE *actor);
Ja2TacticalRect inventory_gap_on_screen();

void hide_inventory_duplicates(Ja2TacticalLayout &view)
{
    if (gsCurInterfacePanel != SM_PANEL)
        return;
    for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_STEALTH; ++action)
        view.buttons[action] = {};
    view.buttons[JA2_TACTICAL_FIRE_MODE] = {};
}

Ja2TacticalLayout active_layout(bool apply_gear = true)
{
    if (physical_sidebar_drawn || !tactical_surface_allowed())
        return {};

    const int hud_y = gsCurInterfacePanel == SM_PANEL ? INV_INTERFACE_START_Y : INTERFACE_START_Y;
    Ja2TacticalLayout current = ja2_tactical_layout(SCREEN_WIDTH, SCREEN_HEIGHT, INTERFACE_START_X, hud_y);
    auto gap = team_gap_on_screen();
    const auto labels = button_label_widths();
    if (gap.w && current.left.y != hud_y) {
        if (gap.w >= 330)
            gap.w -= 126;
        const auto dock = ja2_tactical_gap_layout(gap, labels.aim, labels.fire);
        if (dock.left.w)
            current = dock;
    } else if (gap.w && ja2_hud_log_layout(SCREEN_WIDTH, SCREEN_HEIGHT, hud_y, current.right, true).panel.w) {
        if (gap.w >= 96 && !visible_enemy_count(active_soldier())) {
            current.target_in_roster = true;
            current.target = {};
            current.shot_passage = {};
            for (auto action : {JA2_TACTICAL_NEXT, JA2_TACTICAL_AIM, JA2_TACTICAL_FIRE})
                current.buttons[action] = {};
        } else {
            if (gap.w >= std::max(108, labels.aim + labels.fire + 16) + 126)
                gap.w -= 126;
            ja2_tactical_place_roster_target(&current, gap, labels.aim, labels.fire);
        }
    } else if (gsCurInterfacePanel == SM_PANEL && current.right.w &&
               !visible_enemy_count(active_soldier()) &&
               ja2_hud_log_layout(SCREEN_WIDTH, SCREEN_HEIGHT, hud_y, current.right, true).panel.w) {
        current.target_in_roster = true;
        current.target = {};
        current.shot_passage = {};
        for (auto action : {JA2_TACTICAL_NEXT, JA2_TACTICAL_AIM, JA2_TACTICAL_FIRE})
            current.buttons[action] = {};
    }
    if (tactical_setting() != "1" && current.left.y != hud_y && !current.roster_gap.w)
        return {};
    ja2_tactical_fit_aim_buttons(&current, labels.aim, labels.fire);
    const bool modal = modal_inventory_popup();
    const bool drawer_blocked = modal || gpItemPointer || gfDisableTacticalPanelButtons;
    if (apply_gear)
        ja2_tactical_gear_menu(&current, offered_gear, !drawer_blocked && gear_open, !drawer_blocked && personal_open);
    hide_inventory_duplicates(current);
    if (modal && current.left.w && current.left.y < hud_y)
        return {};
    if ((gfScrollPending || gfScrollInertia) && current.left.w && current.left.y < gsVIEWPORT_WINDOW_END_Y)
        return {};
    return current;
}

bool actionable_mode()
{
    switch (gCurrentUIMode) {
    case IDLE_MODE:
    case MOVE_MODE:
    case ACTION_MODE:
    case CONFIRM_MOVE_MODE:
    case CONFIRM_ACTION_MODE:
    case HANDCURSOR_MODE:
    case LOOKCURSOR_MODE:
    case TALKCURSOR_MODE:
        return true;
    default:
        return false;
    }
}

bool controllable(const SOLDIERTYPE *soldier)
{
    return soldier && soldier->bActive && soldier->bInSector && soldier->bTeam == gbPlayerNum &&
        soldier->stats.bLife >= OKLIFE && !soldier->bCollapsed && !soldier->flags.fMercAsleep &&
        !(soldier->flags.uiStatusFlags &
          (SOLDIER_DEAD | SOLDIER_OFF_MAP | SOLDIER_VEHICLE | SOLDIER_DRIVER | SOLDIER_PASSENGER | SOLDIER_ROBOT)) &&
        !TileIsOutOfBounds(soldier->sGridNo);
}

SOLDIERTYPE *active_soldier()
{
    if (gusSelectedSoldier >= TOTAL_SOLDIERS || gusSelectedSoldier == NOBODY)
        return nullptr;
    SOLDIERTYPE *soldier = MercPtrs[gusSelectedSoldier];
    return controllable(soldier) ? soldier : nullptr;
}

bool available(const SOLDIERTYPE *soldier)
{
    return soldier && !gpItemPointer && actionable_mode() &&
        !InItemDescriptionBox() && !InItemStackPopup() && !InKeyRingPopup() && !gfDisableTacticalPanelButtons &&
        (!turn_based() || gTacticalStatus.ubCurrentTeam == gbPlayerNum) &&
        gTacticalStatus.ubAttackBusyCount == 0 &&
        !(gAnimControl[soldier->usAnimState].uiFlags & ANIM_FIRE);
}

struct Crew {
    std::array<SOLDIERTYPE *, NUM_TEAM_SLOTS> members{};
    unsigned count = 0;
};

Ja2TacticalLayout find_crew_dock(const Ja2TacticalLayout &occupied);

Crew selectable_crew()
{
    Crew crew;
    for (unsigned slot = 0; slot < std::min<unsigned>(gGameOptions.ubSquadSize, crew.members.size()); ++slot) {
        UINT8 id = NOBODY;
        if (!GetPlayerIDFromInterfaceTeamSlot(slot, &id) || id >= TOTAL_SOLDIERS || id == NOBODY)
            continue;
        auto *soldier = MercPtrs[id];
        if (controllable(soldier) && OK_INTERRUPT_MERC(soldier))
            crew.members[crew.count++] = soldier;
    }
    return crew;
}

bool crew_input_allowed()
{
    return tactical_surface_allowed() && !gpItemPointer && !InItemDescriptionBox() &&
        !InItemStackPopup() && !InKeyRingPopup() &&
        !gfDisableTacticalPanelButtons && actionable_mode() &&
        (!turn_based() || gTacticalStatus.ubCurrentTeam == gbPlayerNum) && gTacticalStatus.ubAttackBusyCount == 0;
}

bool inventory_allowed(const SOLDIERTYPE *actor)
{
    return crew_input_allowed() && actor && IS_MERC_BODY_TYPE(actor) && !AM_AN_EPC(actor);
}

void select_crew_member(Ja2TacticalAction action, const SOLDIERTYPE *actor)
{
    if (!crew_input_allowed())
        return;
    const auto crew = selectable_crew();
    if (action == JA2_TACTICAL_SELECT_MERC && crew.count == 1) {
        SelectSoldier(crew.members[0]->ubID, FALSE, TRUE);
        LocateSoldier(crew.members[0]->ubID, TRUE);
    } else if (action != JA2_TACTICAL_SELECT_MERC && crew.count > 1) {
        const auto end = crew.members.begin() + crew.count;
        const auto current = std::find(crew.members.begin(), end, actor);
        const bool backwards = action == JA2_TACTICAL_PREV_MERC;
        const auto next = backwards
            ? (current == end || current == crew.members.begin() ? end - 1 : current - 1)
            : (current == end || current + 1 == end ? crew.members.begin() : current + 1);
        SelectSoldier((*next)->ubID, FALSE, FALSE);
        if (gusSelectedSoldier == (*next)->ubID)
            LocateSoldier((*next)->ubID, TRUE);
    } else {
        return;
    }
    aim_target = NOBODY;
    aim = {};
}

bool can_stealth()
{
    if (gsCurInterfacePanel != SM_PANEL)
        return true;
    const GUI_BUTTON *button = GetButtonPtr(giSMStealthButton);
    return button && (button->uiFlags & BUTTON_ENABLED);
}

bool group_selection()
{
    return gTacticalStatus.fAtLeastOneGuyOnMultiSelect && !(gTacticalStatus.uiFlags & INCOMBAT);
}

struct FieldRoutes {
    Ja2RouteQuote active{};
    Ja2RouteGroup group{};
    Ja2StepNoiseRange noise{-1, -1};
};

struct RouteListMember {
    unsigned id, identity;
    INT32 origin;
    int level, stance;
    Ja2RouteQuote quote;
};

struct RouteList {
    std::array<RouteListMember, TOTAL_SOLDIERS> members{};
    std::array<int, 3> sector{};
    Ja2TacticalRect toggle[2]{};
    bool hover[2]{};
    Ja2RouteListLayout panel{};
    Ja2TacticalPress press{};
    INT32 grid = NOWHERE;
    int count = 0, page = 0;
    UINT32 last_preview = 0;
    bool open = false, side_pressed = false;
};
RouteList route_list;

std::array<int, 3> route_sector()
{
    return {gWorldSectorX, gWorldSectorY, gbWorldSectorZ};
}

bool group_route_member(const SOLDIERTYPE *merc)
{
    return controllable(merc) && (merc->flags.uiStatusFlags & SOLDIER_MULTI_SELECTED);
}

bool route_list_available()
{
    return route_list.count > 1 && route_list.sector == route_sector() && group_selection() &&
        (route_list.open || route_list.hover[0] || route_list.hover[1] ||
         GetJA2Clock() - route_list.last_preview < 1500);
}

bool route_list_matches_selection()
{
    if (!route_list_available())
        return false;
    int row = 0;
    for (unsigned id = gTacticalStatus.Team[gbPlayerNum].bFirstID;
         id <= gTacticalStatus.Team[gbPlayerNum].bLastID; ++id) {
        const auto *merc = MercPtrs[id];
        if (!group_route_member(merc))
            continue;
        if (row >= route_list.count)
            return false;
        const auto &entry = route_list.members[row++];
        if (id != entry.id || merc->uiUniqueSoldierIdValue != entry.identity || merc->sGridNo != entry.origin ||
            merc->pathing.bLevel != entry.level || gAnimControl[merc->usAnimState].ubEndHeight != entry.stance)
            return false;
    }
    return row == route_list.count;
}

struct CachedRoute {
    std::array<int, 9> input{};
    Ja2RouteQuote quote{};
    Ja2StepNoiseRange noise{-1, -1};
    UINT32 destination = 0, measured = 0;
};

FieldRoutes field_routes(SOLDIERTYPE *actor, bool hovered, INT32 grid, INT8 level)
{
    static std::array<CachedRoute, TOTAL_SOLDIERS> cache{};
    static std::array<int, 5> last_destination{};
    static UINT32 destination = 0, changed = 0;

    FieldRoutes result{};
    const bool movement_cursor = gCurrentUIMode == MOVE_MODE || gCurrentUIMode == CONFIRM_MOVE_MODE;
    if (route_list.open || route_list.press.captured || !hovered || !movement_cursor ||
        !available(actor) || !GridNoOnVisibleWorldTile(grid) ||
        (!level && IsRoofVisible(grid) && !(gpWorldLevelData[grid].uiFlags & MAPELEMENT_REVEALED))) {
        last_destination = {};
        return result;
    }

    const UINT32 now = GetJA2Clock();
    const std::array<int, 5> key = {gWorldSectorX, gWorldSectorY, gbWorldSectorZ, grid, level};
    if (key != last_destination) {
        last_destination = key;
        ++destination;
        changed = now;
    }
    if (now - changed < 95)
        return result;

    const bool in_turn = turn_based();
    const bool multiple = group_selection();
    const bool direct = _KeyDown(SHIFT);
    const bool revealed = gpWorldLevelData[grid].uiFlags &
        (level ? MAPELEMENT_REVEALED_ROOF : MAPELEMENT_REVEALED);
    bool searched = false;
    const auto quote = [&](SOLDIERTYPE *merc) -> Ja2RouteQuote {
        if (merc->pathing.bLevel != level)
            return {JA2_ROUTE_OTHER_LEVEL, 0, -1};
        if (in_turn && UsingNewInventorySystem() && merc->flags.ZipperFlag)
            return {JA2_ROUTE_BLOCKED, 0, -1};
        if (grid == merc->sGridNo)
            return {JA2_ROUTE_READY, 0, in_turn ? merc->bActionPoints : -1};

        const auto stance = gAnimControl[merc->usAnimState].ubEndHeight;
        const auto mode = in_turn ? merc->usUIMovementMode : merc->GetMoveStateBasedOnStance(stance);
        const int movement_start = merc->usAnimState == RUNNING ? -1 : stance;
        const std::array<int, 9> input = {int(merc->uiUniqueSoldierIdValue), merc->sGridNo, movement_start,
            mode, merc->bActionPoints, merc->bStealthMode, gUIUseReverse || merc->bReverse, direct, in_turn};
        auto &entry = cache[merc->ubID];
        const bool forecast = !multiple && merc == actor && revealed;
        const bool same = entry.destination == destination && entry.input == input;
        // On large maps, spread the group search over several frames.
        const UINT32 refresh_interval = multiple ? 1800 : 550;
        if (!searched && (!same || now - entry.measured >= refresh_interval)) {
            searched = true;
            const int cost = PreviewMovementAPCost(merc, grid, level, mode);
            Ja2RouteQuote current{JA2_ROUTE_BLOCKED, 0, -1};
            Ja2StepNoiseRange noise{-1, -1};
            if (cost >= 0) {
                const bool enough = !in_turn || EnoughPoints(merc, cost, 0, FALSE);
                current = {enough ? JA2_ROUTE_READY : JA2_ROUTE_NO_AP, cost,
                    in_turn && enough ? merc->bActionPoints - cost : -1};
                if (enough && forecast) {
                    UINT8 minimum, maximum;
                    PreviewMovementNoise(merc, grid, level, mode, minimum, maximum);
                    noise = {minimum, maximum};
                }
            }
            entry = {input, current, noise, destination, now};
            return current;
        }
        return same ? entry.quote : Ja2RouteQuote{};
    };

    result.active = quote(actor);
    if (!multiple && revealed && grid != actor->sGridNo && result.active.status == JA2_ROUTE_READY)
        result.noise = cache[actor->ubID].noise;
    if (multiple) {
        RouteListMember members[TOTAL_SOLDIERS];
        for (unsigned id = gTacticalStatus.Team[gbPlayerNum].bFirstID;
             id <= gTacticalStatus.Team[gbPlayerNum].bLastID; ++id) {
            auto *merc = MercPtrs[id];
            if (!group_route_member(merc))
                continue;
            const auto view = quote(merc);
            members[result.group.total] = {id, merc->uiUniqueSoldierIdValue, merc->sGridNo,
                merc->pathing.bLevel, gAnimControl[merc->usAnimState].ubEndHeight, view};
            ja2_field_add_route(&result.group, view);
        }
        if (result.group.total > 1 && result.group.total == result.group.measured) {
            std::copy_n(members, result.group.total, route_list.members.begin());
            route_list.count = result.group.total;
            route_list.grid = grid;
            route_list.sector = route_sector();
            route_list.last_preview = now;
        }
    }
    return result;
}

int stealth_state(const SOLDIERTYPE *actor)
{
    if (!group_selection())
        return actor && actor->bStealthMode;
    bool quiet = false, regular = false;
    for (unsigned id = gTacticalStatus.Team[gbPlayerNum].bFirstID;
         id <= gTacticalStatus.Team[gbPlayerNum].bLastID; ++id) {
        const SOLDIERTYPE *soldier = MercPtrs[id];
        if (!controllable(soldier) || !(soldier->flags.uiStatusFlags & SOLDIER_MULTI_SELECTED))
            continue;
        if (soldier->bStealthMode)
            quiet = true;
        else
            regular = true;
    }
    return quiet && regular ? 2 : quiet;
}

bool can_stance(SOLDIERTYPE *soldier, INT8 stance)
{
    return IsValidStance(soldier, stance) && (!turn_based() || SoldierCanAffordNewStance(soldier, stance, FALSE));
}

bool group_can_stance(SOLDIERTYPE *actor, INT8 stance)
{
    if (!group_selection())
        return can_stance(actor, stance);
    for (unsigned id = gTacticalStatus.Team[gbPlayerNum].bFirstID;
         id <= gTacticalStatus.Team[gbPlayerNum].bLastID; ++id) {
        SOLDIERTYPE *soldier = MercPtrs[id];
        if (controllable(soldier) && (soldier->flags.uiStatusFlags & SOLDIER_MULTI_SELECTED) &&
            can_stance(soldier, stance))
            return true;
    }
    return false;
}

bool attached_launcher(const SOLDIERTYPE *actor)
{
    return actor->bWeaponMode == WM_ATTACHED_GL || actor->bWeaponMode == WM_ATTACHED_GL_BURST ||
        actor->bWeaponMode == WM_ATTACHED_GL_AUTO;
}

bool aid_action(Ja2TacticalAction action)
{
    return action == JA2_TACTICAL_AID_SELF || action == JA2_TACTICAL_AID_ALLY;
}

SOLDIERTYPE *aid_patient(SOLDIERTYPE *actor, Ja2TacticalAction action)
{
    if (action == JA2_TACTICAL_AID_SELF)
        return actor;
    return aid_ally < TOTAL_SOLDIERS && aid_ally != NOBODY ? MercPtrs[aid_ally] : nullptr;
}

void update_aid_hover(SOLDIERTYPE *actor, bool over_ally_button)
{
    const unsigned id = actor ? actor->ubID : NOBODY;
    if (id != aid_actor) {
        aid_actor = id;
        aid_ally = NOBODY;
    }

    if (over_ally_button)
        return;

    const auto consider = [&](unsigned candidate) {
        if (candidate == NOBODY || candidate >= TOTAL_SOLDIERS || candidate == id ||
            !ja2_tactical_aid_bleeding(actor, MercPtrs[candidate]))
            return false;
        aid_ally = candidate;
        return true;
    };

    INT32 grid = NOWHERE;
    if (actor && gusMouseYPos >= gsVIEWPORT_WINDOW_START_Y && gusMouseYPos < gsVIEWPORT_WINDOW_END_Y &&
        !(gfUIFullTargetFound && consider(gusUIFullTargetID)) &&
        GetMouseMapPos(&grid) && !TileIsOutOfBounds(grid))
        consider(WhoIsThere2(grid, gsInterfaceLevel));

    if (!ja2_tactical_aid_bleeding(actor, aid_patient(actor, JA2_TACTICAL_AID_ALLY)))
        aid_ally = NOBODY;
}

OBJECTTYPE *used_weapon(SOLDIERTYPE *actor)
{
    if (!actor || AM_AN_EPC(actor) || !actor->inv[HANDPOS].exists())
        return nullptr;
    OBJECTTYPE *weapon = actor->GetUsedWeapon(&actor->inv[HANDPOS]);
    if (attached_launcher(actor))
        weapon = FindAttachment_GrenadeLauncher(&actor->inv[HANDPOS]);
    if (!weapon || !weapon->exists())
        return nullptr;
    const UINT32 kind = Item[weapon->usItem].usItemClass;
    return (kind == IC_GUN || kind == IC_LAUNCHER) ? weapon : nullptr;
}

enum class ReloadMode { magazine, offhand, chamber };

struct Reload {
    StatusText status;
    int rounds, capacity, ap;
    bool can_unjam, has_action;
    ReloadMode mode = ReloadMode::magazine;
    int offhand_rounds = 0, offhand_capacity = 0;
    INT8 offhand_ammo = NO_SLOT;
    INT8 jam_slot = NO_SLOT;
};

OBJECTTYPE *reload_offhand(SOLDIERTYPE *actor)
{
    if (!actor || !actor->inv[SECONDHANDPOS].exists() || !actor->IsValidSecondHandShotForReloadingPurposes())
        return nullptr;
    return actor->GetUsedWeapon(&actor->inv[SECONDHANDPOS]);
}

Reload reload_state(SOLDIERTYPE *actor, OBJECTTYPE *weapon)
{
    if (!weapon || attached_launcher(actor))
        return {NO_WEAPON, 0, 0, 0};
    const auto &gun = (*weapon)[0]->data.gun;
    const int capacity = GetMagSize(weapon);
    Reload state = {READY, gun.ubGunShotsLeft, capacity, 0};
    auto *offhand = reload_offhand(actor);
    if (offhand) {
        state.offhand_rounds = (*offhand)[0]->data.gun.ubGunShotsLeft;
        state.offhand_capacity = GetMagSize(offhand);
    }

    state.jam_slot = FindJammedHeldGun(actor);
    if (state.jam_slot != NO_SLOT) {
        state.status = JAMMED;
        state.has_action = true;
        state.ap = APBPConstants[AP_UNJAM];
        state.can_unjam = EnoughPoints(actor, state.ap, APBPConstants[BP_UNJAM], FALSE) != 0;
        if (!state.can_unjam)
            state.status = NO_AP;
        return state;
    }
    if (gun.bGunAmmoStatus < 0) {
        state.status = JAMMED;
        return state;
    }
    if (FindAutoReloadChamberingSlot(actor) != NO_SLOT) {
        state.mode = ReloadMode::chamber;
        state.ap = GetAPsToAutoReload(actor);
    } else {
        const bool full = capacity && state.rounds >= capacity;
        const INT8 ammo = FindAmmoToReload(actor, HANDPOS, NO_SLOT);
        if ((full || ammo == NO_SLOT) && offhand && (*offhand)[0]->data.gun.bGunAmmoStatus >= 0 &&
            state.offhand_rounds < state.offhand_capacity)
            state.offhand_ammo = FindAmmoToReload(actor, SECONDHANDPOS, NO_SLOT);
        if (state.offhand_ammo != NO_SLOT) {
            state.mode = ReloadMode::offhand;
            state.ap = GetAPsToReloadGunWithAmmo(actor, offhand, &actor->inv[state.offhand_ammo]);
        } else if (full || ammo == NO_SLOT) {
            state.status = full ? MAGAZINE_FULL : NO_AMMO;
            state.has_action = ammo != NO_SLOT;
            return state;
        } else {
            state.ap = GetAPsToAutoReload(actor);
        }
    }
    state.has_action = true;
    if (!EnoughPoints(actor, state.ap, 0, FALSE))
        state.status = NO_AP;
    return state;
}

const CHAR16 *reload_caption(const Reload &reload)
{
    if (reload.jam_slot != NO_SLOT || reload.status == JAMMED)
        return unjam_text;
    return reload.mode == ReloadMode::chamber ? chamber_text : nullptr;
}

bool sees(const SOLDIERTYPE *actor, const SOLDIERTYPE *target)
{
    return actor && target && target->bActive && target->bInSector && !target->aiData.bNeutral &&
        target->bSide != gbPlayerNum && target->stats.bLife > 0 &&
        !(target->flags.uiStatusFlags & (SOLDIER_DEAD | SOLDIER_OFF_MAP)) &&
        !TileIsOutOfBounds(target->sGridNo) && actor->aiData.bOppList[target->ubID] == SEEN_CURRENTLY;
}

unsigned visible_enemy_count(const SOLDIERTYPE *actor)
{
    if (!actor || actor->aiData.bOppCnt <= 0)
        return 0;
    unsigned count = 0;
    for (int id = gTacticalStatus.Team[gbPlayerNum].bLastID + 1; id < TOTAL_SOLDIERS; ++id) {
        if (sees(actor, MercPtrs[id]) && ++count == 2)
            break;
    }
    return count;
}

Ja2TacticalIdentity identity(SOLDIERTYPE *actor, SOLDIERTYPE *target, OBJECTTYPE *weapon)
{
    if (!actor || !target)
        return {};
    return {weapon ? reinterpret_cast<uintptr_t>((*weapon)[0]) : 0,
            actor->uiUniqueSoldierIdValue, target->uiUniqueSoldierIdValue,
            weapon ? static_cast<unsigned>(weapon->usItem) : 0, actor->bWeaponMode,
            static_cast<unsigned>(actor->bScopeMode), static_cast<unsigned>(target->pathing.bLevel)};
}

SOLDIERTYPE *selected_target(SOLDIERTYPE *actor, OBJECTTYPE *weapon)
{
    SOLDIERTYPE *target = aim_target < TOTAL_SOLDIERS && aim_target != NOBODY ? MercPtrs[aim_target] : nullptr;
    const Ja2TacticalIdentity current = identity(actor, target, weapon);
    ja2_tactical_sync(&aim, &current, sees(actor, target));
    if (aim.have_target)
        return target;
    aim_target = NOBODY;
    return nullptr;
}

int shown_step(SOLDIERTYPE *actor, SOLDIERTYPE *target)
{
    if (!turn_based())
        return AllowedAimingLevels(actor, target->sGridNo);
    return aim.step;
}

struct Shot {
    StatusText status;
    INT16 ap;
    int passage = -1;
};

Shot shot_state(SOLDIERTYPE *actor, SOLDIERTYPE *target, OBJECTTYPE *weapon)
{
    if (!target)
        return {visible_enemy_count(actor) ? SELECT_TARGET : NO_ENEMY, 0};
    if (!weapon || GetActionModeCursor(actor) != TARGETCURS)
        return {NO_WEAPON, 0};
    if ((*weapon)[0]->data.gun.bGunStatus < USABLE)
        return {CANNOT_FIRE, 0};
    if ((*weapon)[0]->data.gun.bGunAmmoStatus < 0)
        return {JAMMED, 0};
    if (!EnoughAmmo(actor, FALSE, HANDPOS))
        return {NO_AMMO, 0};
    if (actor->flags.fReloading)
        return {CANNOT_FIRE, 0};
    const INT16 ap = CalcTotalAPsToAttack(actor, target->sGridNo, TRUE, shown_step(actor, target));
    if (!EnoughPoints(actor, ap, 0, FALSE))
        return {NO_AP, ap};
    return {READY, ap};
}

Shot preview_shot(SOLDIERTYPE *actor, SOLDIERTYPE *target, OBJECTTYPE *weapon, bool can_act)
{
    Shot shot = shot_state(actor, target, weapon);
    if (!can_act || !aim.confirmed || shot.status != READY)
        return shot;

    // Doors and other scenery can change while both soldiers stay in place.
    // Refresh on those changes within a short interval, and immediately on a new shot line.
    static std::array<int, 10> last_key{};
    static UINT32 measured = 0;
    static int last_passage = -1;
    const std::array<int, 10> key = {
        int(actor->uiUniqueSoldierIdValue), int(target->uiUniqueSoldierIdValue),
        actor->sGridNo, target->sGridNo, actor->usAnimState, target->usAnimState,
        actor->pathing.bLevel, target->pathing.bLevel, weapon->usItem, (*weapon)[0]->data.gun.ubGunAmmoType
    };
    const UINT32 now = GetJA2Clock();
    if (key != last_key || now - measured >= 125) {
        last_passage = TacticalTorsoShotPassage(actor, target);
        last_key = key;
        measured = now;
    }
    shot.passage = last_passage;
    shot_passage_sample = {
        unsigned(actor->ubID), unsigned(target->ubID),
        actor->sGridNo, actor->pathing.bLevel,
        target->sGridNo, target->pathing.bLevel,
        last_passage
    };
    return shot;
}

void advance_aim(SOLDIERTYPE *actor, SOLDIERTYPE *target)
{
    if (!turn_based() || !aim.confirmed || actor->bDoAutofire) {
        ja2_tactical_confirm(&aim, shown_step(actor, target));
        return;
    }
    const auto previous_aim = actor->aiData.bShownAimTime;
    const auto previous_target = gusUIFullTargetID;
    const auto previous_found = gfUIFullTargetFound;
    const auto previous_ring = gfDisplayFullCountRing;
    actor->aiData.bShownAimTime = aim.step;
    gusUIFullTargetID = target->ubID;
    gfUIFullTargetFound = TRUE;
    gfDisplayFullCountRing = TRUE; // A tap at the limit returns immediately to the base level.
    HandleRightClickAdjustCursor(actor, target->sGridNo);
    ja2_tactical_confirm(&aim, actor->aiData.bShownAimTime);
    actor->aiData.bShownAimTime = previous_aim;
    gusUIFullTargetID = previous_target;
    gfUIFullTargetFound = previous_found;
    gfDisplayFullCountRing = previous_ring;
}

bool can_change_fire_mode(SOLDIERTYPE *actor)
{
    if (!actor || !actor->inv[HANDPOS].exists() || Item[actor->inv[HANDPOS].usItem].usItemClass != IC_GUN)
        return false;
    for (int mode = WM_NORMAL; mode < NUM_WEAPON_MODES; ++mode) {
        if (mode != actor->bWeaponMode &&
            IsGunWeaponModeCapable(&actor->inv[HANDPOS], static_cast<WeaponMode>(mode), actor))
            return true;
    }
    return false;
}

SOLDIERTYPE *cycle_enemy(SOLDIERTYPE *actor, bool backwards)
{
    SOLDIERTYPE *first = nullptr;
    const int boundary = gTacticalStatus.Team[gbPlayerNum].bLastID;
    const int stop = backwards ? boundary : TOTAL_SOLDIERS;
    for (int id = backwards ? TOTAL_SOLDIERS - 1 : boundary + 1; id != stop; id += backwards ? -1 : 1) {
        auto *enemy = MercPtrs[id];
        if (!sees(actor, enemy))
            continue;
        if (!first)
            first = enemy;
        if (backwards ? id < actor->ubLastEnemyCycledID : id > actor->ubLastEnemyCycledID)
            return enemy;
    }
    return first;
}

bool enemy_navigation(Ja2TacticalAction action)
{
    return action == JA2_TACTICAL_NEXT || action == JA2_TACTICAL_PREV_ENEMY ||
        action == JA2_TACTICAL_SELECT_ENEMY;
}

bool enemy_action(Ja2TacticalAction action)
{
    return enemy_navigation(action) || action == JA2_TACTICAL_AIM || action == JA2_TACTICAL_FIRE;
}

SOLDIERTYPE *navigation_target(SOLDIERTYPE *actor, Ja2TacticalAction action)
{
    const unsigned wanted = action == JA2_TACTICAL_SELECT_ENEMY ? 1 : 2;
    return visible_enemy_count(actor) == wanted ? cycle_enemy(actor, action == JA2_TACTICAL_PREV_ENEMY) : nullptr;
}

EnemyPress offered_enemy_action(Ja2TacticalAction action, SOLDIERTYPE *actor)
{
    if (!enemy_action(action) || !crew_input_allowed() || !available(actor))
        return {};
    const auto *coop = ja2n_coop_arbiter();
    const int holder = coop ? coop->holder() : 0;
    const int owner = coop ? coop->owner(actor->ubProfile) : 0;
    if (coop && !coop->pass_through() && owner && owner != holder)
        return {};

    auto *weapon = used_weapon(actor);
    if (enemy_navigation(action)) {
        auto *candidate = navigation_target(actor, action);
        return candidate ? EnemyPress{identity(actor, candidate, weapon), 0, holder, false, true} : EnemyPress{};
    }
    auto *target = selected_target(actor, weapon);
    const auto subject = identity(actor, target, weapon);
    if (shot_state(actor, target, weapon).status != READY ||
        (action == JA2_TACTICAL_FIRE && !ja2_tactical_fire_ready(&aim, &subject, true, true)))
        return {};
    return {subject, aim.step, holder, aim.confirmed, true};
}

bool captured_equipment_action(Ja2TacticalAction action)
{
    return action == JA2_TACTICAL_OPTICS || action == JA2_TACTICAL_BINOCULARS || action == JA2_TACTICAL_CAMO;
}

EquipmentPress offered_equipment_action(Ja2TacticalAction action, SOLDIERTYPE *actor)
{
    if (!captured_equipment_action(action) || !crew_input_allowed() || !available(actor))
        return {};
    const auto *coop = ja2n_coop_arbiter();
    const int holder = coop ? coop->holder() : 0;
    const int owner = coop ? coop->owner(actor->ubProfile) : 0;
    if (coop && !coop->pass_through() && owner && owner != holder)
        return {};
    const auto gear = ja2_tactical_equipment(actor, action);
    if (gear.status != JA2_GEAR_READY)
        return {};
    auto &hand = actor->inv[HANDPOS];
    const void *previous_hand = action == JA2_TACTICAL_BINOCULARS && hand.exists() ? hand[0] : nullptr;
    return {gear, previous_hand, actor->uiUniqueSoldierIdValue, holder};
}

bool personal_choice(Ja2TacticalAction action)
{
    return action >= JA2_TACTICAL_PERSONAL_FIRST && action <= JA2_TACTICAL_PERSONAL_LAST;
}

unsigned personal_index(Ja2TacticalAction action)
{
    return personal_page * personal_rows + action - JA2_TACTICAL_PERSONAL_FIRST;
}

void close_compact_personal()
{
    if (compact_personal.gear.w)
        SetRenderFlags(RENDER_FLAG_FULL);
    compact_personal = {};
    compact_personal_press = {};
    compact_personal_choice = {};
    compact_personal_actor = 0;
}

bool personal_ready(const SOLDIERTYPE *actor)
{
    return crew_input_allowed() && available(actor) &&
        !(gAnimControl[actor->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE)) &&
        actor->aiData.ubPendingAction == NO_PENDING_ACTION && actor->ubServicePartner == NOBODY &&
        actor->ubServiceCount == 0;
}

bool compact_personal_ready(const SOLDIERTYPE *actor)
{
    return personal_ready(actor) && actor->uiUniqueSoldierIdValue == compact_personal_actor &&
        (!compact_personal_from_sidebar || physical_sidebar_drawn);
}

void refresh_compact_personal(SOLDIERTYPE *actor)
{
    if (!compact_personal_ready(actor)) {
        close_compact_personal();
        return;
    }
    personal_inventory = ja2_tactical_consumables(actor);
    if (!personal_inventory.count) {
        close_compact_personal();
        return;
    }
    personal_page = std::min(personal_page, (personal_inventory.count - 1) / personal_rows);
    const Ja2TacticalRect viewport{gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_START_Y,
        gsVIEWPORT_END_X - gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_END_Y - gsVIEWPORT_WINDOW_START_Y};
    const auto fresh = ja2_tactical_compact_consumables(viewport, !compact_personal_from_sidebar,
        personal_inventory.count, personal_page);
    if (fresh.gear.y != compact_personal.gear.y || fresh.gear.h != compact_personal.gear.h)
        SetRenderFlags(RENDER_FLAG_FULL);
    compact_personal = fresh;
    if (!compact_personal.gear.w)
        close_compact_personal();
}

void open_compact_personal(SOLDIERTYPE *actor, bool from_sidebar)
{
    if (!personal_ready(actor))
        return;
    personal_actor = actor->ubID;
    personal_page = 0;
    compact_personal_actor = actor->uiUniqueSoldierIdValue;
    compact_personal_from_sidebar = from_sidebar;
    refresh_compact_personal(actor);
}

bool canteen_shortcut(SOLDIERTYPE *actor, const TacticalEquipment &gear)
{
    return context_target.action != JA2_FIELD_DRINK && actor->bBreath < 50 && gear.status == JA2_GEAR_READY;
}

void capture_personal_choice(Ja2TacticalAction action, uintptr_t device, PersonalPress *target)
{
    *target = {};
    auto *actor = active_soldier();
    const unsigned index = personal_index(action);
    if (!personal_ready(actor) || actor->ubID != personal_actor || index >= personal_inventory.count)
        return;
    const auto *coop = ja2n_coop_arbiter();
    const int holder = coop ? coop->holder() : 0;
    const int owner = coop ? coop->owner(actor->ubProfile) : 0;
    if (coop && !coop->pass_through() && owner && owner != holder)
        return;
    const auto &choice = personal_inventory.items[index];
    if (ja2_tactical_consumable_ready(actor, choice))
        *target = {personal_actor, actor->uiUniqueSoldierIdValue, holder, choice, device, true};
}

void dispatch(Ja2TacticalAction action, bool physical = false, const AidPress &aid_snapshot = aid_press, const PersonalPress &personal_snapshot = personal_press, uintptr_t dispatch_device = 0)
{
    if (modal_inventory_popup())
        return;
    if (((action >= JA2_TACTICAL_GEAR && action <= JA2_TACTICAL_CAMO) ||
         (action >= JA2_TACTICAL_PERSONAL && action <= JA2_TACTICAL_PERSONAL_NEXT)) &&
        (modal_inventory_popup() || gpItemPointer || gfDisableTacticalPanelButtons))
        return;

    if (physical && action == JA2_TACTICAL_PERSONAL) {
        open_compact_personal(active_soldier(), true);
        return;
    }

    if (action == JA2_TACTICAL_GEAR && actionable_mode()) {
        gear_open = !gear_open;
        personal_open = false;
        personal_page = 0;
        if (!gear_open)
            SetRenderFlags(RENDER_FLAG_FULL);
        return;
    }
    if (action >= JA2_TACTICAL_PERSONAL && action <= JA2_TACTICAL_PERSONAL_NEXT &&
        (gear_open || compact_personal.gear.w) && actionable_mode()) {
        if (action == JA2_TACTICAL_PERSONAL) {
            personal_open = personal_inventory.count != 0;
            personal_page = 0;
        } else if (action == JA2_TACTICAL_PERSONAL_BACK) {
            if (compact_personal.gear.w)
                close_compact_personal();
            else
                personal_open = false;
        } else if (action == JA2_TACTICAL_PERSONAL_PREV && personal_page) {
            --personal_page;
        } else if (action == JA2_TACTICAL_PERSONAL_NEXT &&
                   (personal_page + 1) * personal_rows < personal_inventory.count) {
            ++personal_page;
        } else if ((personal_open || compact_personal.gear.w) && personal_choice(action)) {
            if (!personal_snapshot.has_device || personal_snapshot.device != dispatch_device)
                return;
            SOLDIERTYPE *actor = active_soldier();
            const unsigned index = personal_index(action);
            if (!personal_ready(actor) || actor->ubID != personal_snapshot.actor ||
                actor->uiUniqueSoldierIdValue != personal_snapshot.instance || index >= personal_inventory.count)
                return;
            const auto &shown = personal_inventory.items[index];
            const auto *coop = ja2n_coop_arbiter();
            const int holder = coop ? coop->holder() : 0;
            const int owner = coop ? coop->owner(actor->ubProfile) : 0;
            if ((!coop || coop->pass_through() || !owner || owner == holder) &&
                holder == personal_snapshot.holder && shown.slot == personal_snapshot.choice.slot &&
                shown.entry == personal_snapshot.choice.entry &&
                ja2_tactical_use_consumable(actor, personal_snapshot.choice))
                ja2_tactical_consume_fire(&aim);
        }
        return;
    }
    SOLDIERTYPE *actor = active_soldier();
    switch (action) {
    case JA2_TACTICAL_PREV_MERC:
    case JA2_TACTICAL_SELECT_MERC:
    case JA2_TACTICAL_NEXT_MERC:
        select_crew_member(action, actor);
        return;
    case JA2_TACTICAL_OPEN_INVENTORY:
        if (gsCurInterfacePanel == TEAM_PANEL && inventory_allowed(actor))
            ToggleTacticalPanels();
        return;
    case JA2_TACTICAL_CLOSE_INVENTORY:
        if (gsCurInterfacePanel == SM_PANEL && crew_input_allowed())
            ToggleTacticalPanels();
        return;
    default:
        break;
    }
    if (!available(actor))
        return;
    OBJECTTYPE *weapon = used_weapon(actor);
    SOLDIERTYPE *target = selected_target(actor, weapon);
    switch (action) {
    case JA2_TACTICAL_AID_SELF:
    case JA2_TACTICAL_AID_ALLY: {
        SOLDIERTYPE *patient = aid_patient(actor, action);
        if (patient && actor->ubID == aid_snapshot.actor && actor->uiUniqueSoldierIdValue == aid_snapshot.actor_instance && patient->ubID == aid_snapshot.patient && patient->uiUniqueSoldierIdValue == aid_snapshot.patient_instance &&
            ja2_tactical_start_aid(actor, patient))
            ja2_tactical_consume_fire(&aim);
        break;
    }
    case JA2_TACTICAL_DRINK:
    case JA2_TACTICAL_OPTICS:
    case JA2_TACTICAL_BINOCULARS:
    case JA2_TACTICAL_CAMO:
        if (action == JA2_TACTICAL_DRINK && !canteen_shortcut(actor, ja2_tactical_equipment(actor, action)))
            break;
        if ((gear_open || physical) && ja2_tactical_use_equipment(actor, action)) {
            ja2_tactical_consume_fire(&aim);
            if (action == JA2_TACTICAL_BINOCULARS) {
                gear_open = false;
                SetRenderFlags(RENDER_FLAG_FULL);
            }
        }
        break;
    case JA2_TACTICAL_STAND:
    case JA2_TACTICAL_CROUCH:
    case JA2_TACTICAL_PRONE:
        if (group_can_stance(actor, stances[action - JA2_TACTICAL_STAND]))
            HandleStanceChangeFromUIKeys(stances[action - JA2_TACTICAL_STAND]);
        break;
    case JA2_TACTICAL_STEALTH:
        if (can_stealth())
            HandleTBToggleStealth();
        break;
    case JA2_TACTICAL_FIRE_MODE:
        if (gsCurInterfacePanel != SM_PANEL && can_change_fire_mode(actor)) {
            ChangeWeaponMode(actor);
            ja2_tactical_consume_fire(&aim);
        }
        break;
    case JA2_TACTICAL_RELOAD: {
        const Reload reload = reload_state(actor, weapon);
        if (reload.can_unjam) {
            TryUnjamHeldGun(actor, reload.jam_slot);
            ja2_tactical_consume_fire(&aim);
        } else if (reload.status == READY && EnoughPoints(actor, reload.ap, 0, TRUE)) {
            const bool reloaded = reload.mode == ReloadMode::offhand
                ? ReloadGun(actor, reload_offhand(actor), &actor->inv[reload.offhand_ammo])
                : AutoReload(actor);
            if (reloaded) {
                DirtyMercPanelInterface(actor, DIRTYLEVEL2);
                gfUIForceReExamineCursorData = TRUE;
                ja2_tactical_consume_fire(&aim);
            }
        }
        break;
    }
    case JA2_TACTICAL_NEXT:
    case JA2_TACTICAL_PREV_ENEMY:
    case JA2_TACTICAL_SELECT_ENEMY: {
        if (auto *enemy = navigation_target(actor, action)) {
            actor->ubLastEnemyCycledID = enemy->ubID;
            SlideTo(0, enemy->ubID, 0, SETANDREMOVEPREVIOUSLOCATOR);
            ChangeInterfaceLevel(enemy->pathing.bLevel);
            aim_target = enemy->ubID;
            const Ja2TacticalIdentity current = identity(actor, enemy, weapon);
            ja2_tactical_select(&aim, &current);
        }
        break;
    }
    case JA2_TACTICAL_AIM:
        if (shot_state(actor, target, weapon).status == READY)
            advance_aim(actor, target);
        break;
    case JA2_TACTICAL_FIRE: {
        const Ja2TacticalIdentity current = identity(actor, target, weapon);
        const Shot shot = shot_state(actor, target, weapon);
        if (ja2_tactical_fire_ready(&aim, &current, sees(actor, target), shot.status == READY)) {
            const INT8 step = shown_step(actor, target);
            ja2_tactical_consume_fire(&aim);
            UIHandleMercAttackFromActionStrip(actor, target, step);
        }
        break;
    }
    default:
        break;
    }
}

struct Sample {
    UINT32 source;
    unsigned frame;
    int width, height;
    UINT16 pixels[140][112];
};

Sample native_rim[8]{};
Sample native_button[2]{}, native_climb[2]{};
Sample strategic_button[2]{}, tactical_button[2]{}, inventory_button[2]{};
Sample native_minimap{}, native_item_pocket{}, native_inventory_pocket{};
Sample inventory_material{}, team_material{}, map_material{};
UINT32 background_surface = 0;
UINT16 background_width = 0, background_height = 0;
const char popup_background_path[] = "INTERFACE\\TactPopupBackgroundMain.pcx";
std::string team_material_path;
bool team_material_composed = false;
UINT32 team_material_surface = 0;
UINT16 team_material_color = 0;
UINT32 inventory_material_surface = 0;
UINT32 map_material_surface = 0;
UINT16 map_material_color = 0;
bool native_hud_loaded = false;

void sample_from(Sample &sample, UINT32 source, unsigned frame, int x, int y, int width = 112, int height = 140)
{
    if (sample.source == source && sample.frame == frame)
        return;
    sample = {};
    sample.source = source;
    sample.frame = frame;
    HVOBJECT image = nullptr;
    ETRLEObject dimensions{};
    if (!source || !GetVideoObject(&image, source) || !GetVideoObjectETRLEProperties(image, &dimensions, frame))
        return;
    const int w = std::min<int>(width, dimensions.usWidth - x);
    const int h = std::min<int>(height, dimensions.usHeight - y);
    if (w <= 0 || h <= 0)
        return;
    sample.width = w;
    sample.height = h;
    const auto *pixels = reinterpret_cast<const uint8_t *>(image->pPixData) + dimensions.uiDataOffset;
    ja2_etrle_walk(pixels, y, x, w, h, [&](int row, int col, int index) {
        sample.pixels[row][col] = image->p16BPPPalette[index];
    });
}

UINT32 load_hud_sprite(const char *file)
{
    VOBJECT_DESC desc{};
    desc.fCreateFlags = VOBJECT_CREATE_FROMFILE;
    FilenameForBPP(const_cast<char *>(file), desc.ImageFile);
    UINT32 handle = 0;
    AddVideoObject(&desc, &handle);
    return handle;
}

void load_hud_background()
{
    VSURFACE_DESC file{};
    file.fCreateFlags = VSURFACE_CREATE_FROMFILE | VSURFACE_SYSTEM_MEM_USAGE;
    strcpy(file.ImageFile, popup_background_path);
    UINT32 source = 0;
    HVSURFACE image = nullptr;
    UINT8 bits = 0;
    if (!AddVideoSurface(&file, &source))
        return;
    if (GetVideoSurface(&image, source) &&
        GetVideoSurfaceDescription(source, &background_width, &background_height, &bits)) {
        if (bits == 16) {
            background_surface = source;
            return;
        }
        VSURFACE_DESC converted{};
        converted.fCreateFlags = VSURFACE_CREATE_DEFAULT | VSURFACE_SYSTEM_MEM_USAGE;
        converted.usWidth = background_width;
        converted.usHeight = background_height;
        converted.ubBitDepth = 16;
        if (bits == 8 && background_width && background_height &&
            AddVideoSurface(&converted, &background_surface)) {
            UINT32 source_pitch = 0, target_pitch = 0;
            auto *pixels = LockVideoSurface(source, &source_pitch);
            auto *target = reinterpret_cast<UINT16 *>(LockVideoSurface(background_surface, &target_pitch));
            SGPRect bounds{0, 0, background_width, background_height};
            const bool copied = pixels && target &&
                Blt8BPPDataSubTo16BPPBuffer(target, target_pitch, image, pixels, source_pitch, 0, 0, &bounds);
            if (target)
                UnLockVideoSurface(background_surface);
            if (pixels)
                UnLockVideoSurface(source);
            if (!copied) {
                DeleteVideoSurfaceFromIndex(background_surface);
                background_surface = 0;
            }
        }
    }
    DeleteVideoSurfaceFromIndex(source);
}

void load_native_hud()
{
    if (native_hud_loaded)
        return;
    native_hud_loaded = true;
    load_hud_background();
    // The compact original HUD also preserves a campaign's texture when its
    // widescreen squad art falls back to the base game's larger roster.
    const UINT32 team = load_hud_sprite("INTERFACE\\Bottom_Bar.sti");
    if (team) {
        ETRLEObject size{};
        if (GetVideoObjectETRLEPropertiesFromIndex(team, &size, 0) && size.usWidth >= 640 && size.usHeight >= 115) {
            sample_from(native_minimap, team, 0, size.usWidth - 105, 0, 105);
            sample_from(native_item_pocket, team, 0, 3, 63, 65, 27);
        }
        DeleteVideoObjectFromIndex(team);
    }
    const UINT32 rim = load_hud_sprite("INTERFACE\\TactPopUpMain.sti");
    if (rim) {
        for (unsigned i = 0; i < 8; ++i)
            sample_from(native_rim[i], rim, i, 0, 0);
        DeleteVideoObjectFromIndex(rim);
    }
    const UINT32 buttons = load_hud_sprite("INTERFACE\\popupbuttons.sti");
    if (buttons) {
        for (unsigned i = 0; i < 2; ++i)
            sample_from(native_button[i], buttons, i, 0, 0);
        DeleteVideoObjectFromIndex(buttons);
    }
    const UINT32 inventory_buttons = load_hud_sprite("INTERFACE\\inventory_buttons.sti");
    if (inventory_buttons) {
        sample_from(native_climb[0], inventory_buttons, 3, 0, 0);
        sample_from(native_climb[1], inventory_buttons, 13, 0, 0);
        DeleteVideoObjectFromIndex(inventory_buttons);
    }
}

UINT32 themed_background(UINT16 material, bool match_inventory = false)
{
    if (!material || !background_surface || (!match_inventory && !ja2_base_interface_art(popup_background_path, true)))
        return 0;
    VSURFACE_DESC desc{};
    desc.fCreateFlags = VSURFACE_CREATE_DEFAULT | VSURFACE_SYSTEM_MEM_USAGE;
    desc.usWidth = background_width;
    desc.usHeight = background_height;
    desc.ubBitDepth = 16;
    UINT32 themed_surface = 0;
    if (!AddVideoSurface(&desc, &themed_surface))
        return 0;
    UINT32 source_pitch = 0, target_pitch = 0;
    auto *source = LockVideoSurface(background_surface, &source_pitch);
    auto *target = LockVideoSurface(themed_surface, &target_pitch);
    const Ja2HudArtSurface old{reinterpret_cast<UINT16 *>(source), source_pitch / sizeof(UINT16),
        background_width, background_height};
    const Ja2HudArtSurface themed{reinterpret_cast<UINT16 *>(target), target_pitch / sizeof(UINT16),
        background_width, background_height};
    const bool ok = ja2_hud_art_tint_material(&old, &themed, material);
    if (target)
        UnLockVideoSurface(themed_surface);
    if (source)
        UnLockVideoSurface(background_surface);
    if (!ok) {
        DeleteVideoSurfaceFromIndex(themed_surface);
        return 0;
    }
    return themed_surface;
}

void theme_buttons(Sample (&buttons)[2], UINT16 material, bool match_inventory = false)
{
    buttons[0].width = buttons[1].width = 0;
    if (!material || (!match_inventory && !ja2_base_interface_art("INTERFACE\\popupbuttons.sti", true)))
        return;
    for (unsigned i = 0; i < 2; ++i) {
        auto &old = native_button[i];
        auto &themed = buttons[i];
        const auto width = static_cast<unsigned>(old.width);
        const auto height = static_cast<unsigned>(old.height);
        const Ja2HudArtSurface source{&old.pixels[0][0], 112, width, height};
        const Ja2HudArtSurface dest{&themed.pixels[0][0], 112, width, height};
        if (ja2_hud_art_tint_material(&source, &dest, material)) {
            themed.width = old.width;
            themed.height = old.height;
        }
    }
}

UINT32 current_hud_backing()
{
    const UINT32 themed = guiCurrentScreen == MAP_SCREEN ? map_material_surface :
        gsCurInterfacePanel == SM_PANEL ? inventory_material_surface : team_material_surface;
    return themed ? themed : background_surface;
}

void load_inventory_art()
{
    const unsigned frame = UsingNewInventorySystem();
    if (!guiSMPanel || (inventory_material.source == guiSMPanel && inventory_material.frame == frame))
        return;
    if (inventory_material_surface)
        DeleteVideoSurfaceFromIndex(inventory_material_surface);
    inventory_material_surface = 0;
    sample_from(inventory_material, guiSMPanel, frame, frame ? 299 : 474, frame ? 119 : 82, 30, 12);
    INT16 x, y, width, height;
    GetSlotInvXY(BIGPOCK1POS, &x, &y);
    GetSlotInvHeightWidth(BIGPOCK1POS, &width, &height);
    if (x >= INTERFACE_START_X + 2 && y >= INV_INTERFACE_START_Y + 2 && width > 0 && height > 0)
        sample_from(native_inventory_pocket, guiSMPanel, frame, x - INTERFACE_START_X - 2,
            y - INV_INTERFACE_START_Y - 2, width + 4, height + 4);
    const Ja2HudArtSurface patch{&inventory_material.pixels[0][0], 112,
        static_cast<unsigned>(inventory_material.width), static_cast<unsigned>(inventory_material.height)};
    const UINT16 material = ja2_hud_art_material_color(&patch);
    inventory_material_surface = themed_background(material, true);
    theme_buttons(inventory_button, material, true);
}

const Sample &active_pocket_rim()
{
    return guiCurrentScreen == GAME_SCREEN && gsCurInterfacePanel == SM_PANEL && native_inventory_pocket.width
        ? native_inventory_pocket : native_item_pocket;
}

const uint8_t *hud_frame_pixels(UINT32 sprite, unsigned frame_index, Ja2TacticalRect gap, HVOBJECT &image)
{
    ETRLEObject frame{};
    if (!GetVideoObject(&image, sprite) || !image->pPixData || !image->p16BPPPalette ||
        !GetVideoObjectETRLEProperties(image, &frame, frame_index) || frame.uiDataOffset >= image->uiSizePixData ||
        frame.sOffsetX || frame.sOffsetY || frame.usWidth < gap.x + gap.w || frame.usHeight < gap.y + gap.h)
        return nullptr;
    return reinterpret_cast<const uint8_t *>(image->pPixData) + frame.uiDataOffset;
}

bool hud_gap_is_blank(UINT32 sprite, UINT32 backing, Ja2TacticalRect gap)
{
    if (backing) {
        UINT32 pitch = 0;
        const auto *pixels = LockVideoSurface(backing, &pitch);
        if (!pixels)
            return false;
        bool blank = true;
        for (int y = gap.y; y < gap.y + gap.h && blank; ++y) {
            const auto *row = reinterpret_cast<const UINT16 *>(pixels + y * pitch);
            blank = std::all_of(row + gap.x, row + gap.x + gap.w, [](UINT16 pixel) { return pixel == 0; });
        }
        UnLockVideoSurface(backing);
        return blank;
    }

    HVOBJECT image = nullptr;
    const auto *pixels = hud_frame_pixels(sprite, 0, gap, image);
    if (!pixels)
        return false;
    bool blank = true;
    ja2_etrle_walk(pixels, gap.y, gap.x, gap.w, gap.h, [&](int, int, int index) {
        blank &= image->p16BPPPalette[index] == 0;
    });
    return blank;
}

void load_team_art(const char *path, UINT32 sprite, UINT32 backing)
{
    const auto gap = ja2_tactical_roster_gap(INTERFACE_WIDTH, gGameOptions.ubSquadSize);
    blank_team_gap = gap.w && hud_gap_is_blank(sprite, backing, gap) ? gap : Ja2TacticalRect{};
    if (team_material_path == path && team_material_composed == (backing != 0))
        return;
    if (team_material_surface)
        DeleteVideoSurfaceFromIndex(team_material_surface);
    team_material_surface = 0;
    team_material_color = 0;
    tactical_button[0].width = tactical_button[1].width = 0;
    try {
        team_material_path = path;
        team_material_composed = backing != 0;
        if (!backing && ja2_base_interface_art(path))
            return;

        // Take an uninterrupted section inside the second inventory pocket.
        // The extra roster columns have the same material as the original six.
        constexpr int x = 95, y = 70, width = 60, height = 18;
        team_material = {};
        auto &material = team_material;
        if (backing) {
            UINT16 full_width = 0, full_height = 0;
            UINT8 bits = 0;
            if (!GetVideoSurfaceDescription(backing, &full_width, &full_height, &bits) ||
                bits != 16 || full_width < x + width || full_height < y + height)
                return;
            UINT32 pitch = 0;
            const auto *pixels = LockVideoSurface(backing, &pitch);
            if (!pixels)
                return;
            for (int row = 0; row < height; ++row)
                memcpy(material.pixels[row], pixels + (y + row) * pitch + x * sizeof(UINT16), width * sizeof(UINT16));
            UnLockVideoSurface(backing);
            material.width = width;
            material.height = height;
        } else {
            sample_from(material, sprite, 0, x, y, width, height);
        }
        const Ja2HudArtSurface patch{&material.pixels[0][0], 112,
            static_cast<unsigned>(material.width), static_cast<unsigned>(material.height)};
        team_material_color = ja2_hud_art_material_color(&patch);
        load_native_hud();
        team_material_surface = themed_background(team_material_color);
        theme_buttons(tactical_button, team_material_color);
    } catch (const std::exception &) {
        // A missing theme resource leaves the stock window material available.
    }
}

void draw_material(Ja2TacticalRect box, bool well, UINT32 destination = FRAME_BUFFER)
{
    load_native_hud();
    const UINT32 surface = current_hud_backing();
    if (!surface) {
        ColorFillVideoSurfaceArea(destination, box.x, box.y, box.x + box.w, box.y + box.h, well ? 0x18C3 : 0x3186);
        return;
    }
    SGPRect source{0, 0, std::min<int>(box.w, background_width), std::min<int>(box.h, background_height)};
    SGPRect dest{box.x, box.y, box.x + box.w, box.y + box.h};
    BltStretchVideoSurface(destination, surface, 0, 0, 0, &source, &dest);
    if (well)
        ShadowVideoSurfaceRect(destination, box.x, box.y, box.x + box.w, box.y + box.h);
}

void fill(Ja2TacticalRect box, UINT16 rgb, UINT32 destination = FRAME_BUFFER)
{
    ColorFillVideoSurfaceArea(destination, box.x, box.y, box.x + box.w, box.y + box.h, rgb);
}

void bevel(Ja2TacticalRect box, UINT16 top, UINT16 bottom, UINT32 destination = FRAME_BUFFER)
{
    fill({box.x, box.y, box.w, 1}, top, destination);
    fill({box.x, box.y, 1, box.h}, top, destination);
    fill({box.x, box.y + box.h - 1, box.w, 1}, bottom, destination);
    fill({box.x + box.w - 1, box.y, 1, box.h}, bottom, destination);
}

void text(Ja2TacticalRect box, const CHAR16 *label, unsigned color, UINT32 destination = FRAME_BUFFER)
{
    if (box.w < 7 || box.h <= 0)
        return;
    SetFont(TINYFONT1);
    if (color <= 0xff)
        SetFontForeground(color);
    else
        SetRGBFontForeground((color >> 16) & 255, (color >> 8) & 255, color & 255);
    SetFontBackground(FONT_MCOLOR_BLACK);
    SetFontShadow(DEFAULT_SHADOW);
    CHAR16 shortened[96]{};
    int width = text_width(label);
    if (width > box.w - 6) {
        swprintf(shortened, sizeof(shortened) / sizeof(shortened[0]), u"%s", label);
        ReduceStringLength(shortened, box.w - 6, TINYFONT1);
        label = shortened;
        width = text_width(shortened);
    }
    const int height = GetFontHeight(TINYFONT1);
    SetFontDestBuffer(destination, box.x + 2, box.y, box.x + box.w - 2, box.y + box.h, FALSE);
    mprintf(box.x + std::max(2, (box.w - width) / 2), box.y + (box.h - height) / 2, u"%s", label);
}

void wrapped_text(Ja2TacticalRect box, const CHAR16 *label, unsigned color, UINT32 destination = FRAME_BUFFER)
{
    const int width = box.w - 6;
    const int line_height = GetFontHeight(TINYFONT1);
    if (width > 0 && box.h >= 2 * line_height && text_width(label) > width) {
        CHAR16 lines[96]{};
        const size_t count = wcslen(label);
        if (count < sizeof(lines) / sizeof(*lines)) {
            std::copy_n(label, count, lines);
            for (size_t split = count; split > 0; --split) {
                if (lines[split] != u' ')
                    continue;
                lines[split] = 0;
                const CHAR16 *lower = lines + split + 1;
                if (text_width(lines) <= width && text_width(lower) <= width) {
                    const int half = box.h / 2;
                    text({box.x, box.y, box.w, half}, lines, color, destination);
                    text({box.x, box.y + half, box.w, box.h - half}, lower, color, destination);
                    return;
                }
                lines[split] = u' ';
            }
        }
    }
    text(box, label, color, destination);
}

bool sprites()
{
    if (!tried_stance_objects) {
        tried_stance_objects = true;
        VOBJECT_DESC desc{};
        desc.fCreateFlags = VOBJECT_CREATE_FROMFILE;
        FilenameForBPP("INTERFACE\\invadd-ons.sti", desc.ImageFile);
        AddVideoObject(&desc, &stance_objects);
    }
    return stance_objects != 0;
}

void stance_button(Ja2TacticalAction action, Ja2TacticalRect box, const SOLDIERTYPE *actor, bool enabled,
                   Ja2TacticalAction held = press.held, UINT32 destination = FRAME_BUFFER)
{
    if (!box.w || !box.h)
        return;
    const bool stealth = action == JA2_TACTICAL_STEALTH;
    const int selected_stance = actor && actor->ubDesiredHeight != NO_DESIRED_HEIGHT ?
        actor->ubDesiredHeight : actor ? gAnimControl[actor->usAnimState].ubEndHeight : ANIM_STAND;
    const int index = stealth ? 0 : action - JA2_TACTICAL_STAND;
    const int quiet = stealth ? stealth_state(actor) : 0;
    const bool selected = stealth ? quiet == 1 : actor && selected_stance == stances[index];
    const int style = !enabled ? 0 : held == action ? 2 : 1;
    const int frame = gbStanceButPos[stealth && selected][index][style];
    ETRLEObject dimensions{};
    if (sprites() && GetVideoObjectETRLEPropertiesFromIndex(stance_objects, &dimensions, frame)) {
        BltVideoObjectFromIndex(destination, stance_objects, frame,
            box.x + (box.w - dimensions.usWidth) / 2 - dimensions.sOffsetX,
            box.y + (box.h - dimensions.usHeight) / 2 - dimensions.sOffsetY,
            VO_BLT_SRCTRANSPARENCY, nullptr);
        if (selected && !stealth)
            bevel(box, 0xB588, 0x6306, destination);
    } else {
        text(box, action_text[action], selected ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE, destination);
    }
    if (quiet == 2)
        text({box.x, box.y, box.w, 9}, u"~", FONT_MCOLOR_LTYELLOW, destination);
}

void draw_piece(UINT16 *screen, size_t stride, Ja2TacticalRect box, const Sample &piece,
                int lip = 0, bool dim = false, bool rim_only = false)
{
    if (box.w <= 0 || box.h <= 0 || !piece.width || !piece.height)
        return;
    const auto source_pos = [lip](int at, int output, int input) {
        if (input <= 2 * lip || output <= 2 * lip)
            return at * input / output;
        if (at < lip)
            return at;
        if (at >= output - lip)
            return input - (output - at);
        return lip + (at - lip) * (input - 2 * lip) / (output - 2 * lip);
    };
    for (int y = 0; y < box.h; ++y) {
        UINT16 *row = screen + (box.y + y) * stride + box.x;
        const auto *pixels = piece.pixels[source_pos(y, box.h, piece.height)];
        for (int x = 0; x < box.w; ++x) {
            if (rim_only && x >= lip && x < box.w - lip && y >= lip && y < box.h - lip)
                continue;
            const unsigned pixel = pixels[source_pos(x, box.w, piece.width)];
            if (pixel)
                row[x] = static_cast<UINT16>(dim ? ((pixel >> 1) & 0x7BEF) : pixel);
        }
    }
}

bool draw_native_section(Ja2TacticalRect box, const Sample &section, int lip = 0, bool rim_only = false,
                         UINT32 destination = FRAME_BUFFER)
{
    if (!section.width || !section.height)
        return false;
    UINT32 pitch = 0;
    auto *framebuf = reinterpret_cast<UINT16 *>(LockVideoSurface(destination, &pitch));
    if (!framebuf)
        return false;
    draw_piece(framebuf, pitch / sizeof(UINT16), box, section, lip, false, rim_only);
    UnLockVideoSurface(destination);
    return true;
}

void draw_posture_numbers()
{
    for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_PRONE; ++action) {
        const auto &button = layout.buttons[action];
        const CHAR16 number[] = {static_cast<CHAR16>(u'2' - (action - JA2_TACTICAL_STAND)), 0};
        text({button.x, button.y - 11, button.w, 10}, number, FONT_MCOLOR_WHITE);
    }
}

bool draw_native_rim(Ja2TacticalRect box, UINT32 destination = FRAME_BUFFER)
{
    load_native_hud();
    const auto &rim = native_rim;
    if (!rim[0].width || !rim[2].width || !rim[5].width || !rim[7].width ||
        box.w < rim[0].width + rim[2].width || box.h < rim[0].height + rim[5].height)
        return false;
    UINT32 pitch = 0;
    auto *framebuf = reinterpret_cast<UINT16 *>(LockVideoSurface(destination, &pitch));
    if (!framebuf)
        return false;
    const size_t stride = pitch / sizeof(UINT16);
    const int right = box.x + box.w, bottom = box.y + box.h;
    draw_piece(framebuf, stride, {box.x, box.y, rim[0].width, rim[0].height}, rim[0]);
    draw_piece(framebuf, stride, {box.x + rim[0].width, box.y, box.w - rim[0].width - rim[2].width, rim[1].height}, rim[1]);
    draw_piece(framebuf, stride, {right - rim[2].width, box.y, rim[2].width, rim[2].height}, rim[2]);
    draw_piece(framebuf, stride, {box.x, box.y + rim[0].height, rim[3].width, box.h - rim[0].height - rim[5].height}, rim[3]);
    draw_piece(framebuf, stride, {right - rim[4].width, box.y + rim[2].height, rim[4].width, box.h - rim[2].height - rim[7].height}, rim[4]);
    draw_piece(framebuf, stride, {box.x, bottom - rim[5].height, rim[5].width, rim[5].height}, rim[5]);
    draw_piece(framebuf, stride, {box.x + rim[5].width, bottom - rim[6].height, box.w - rim[5].width - rim[7].width, rim[6].height}, rim[6]);
    draw_piece(framebuf, stride, {right - rim[7].width, bottom - rim[7].height, rim[7].width, rim[7].height}, rim[7]);
    UnLockVideoSurface(destination);
    return true;
}

bool draw_native_button(Ja2TacticalRect box, bool pressed, bool enabled, UINT32 destination = FRAME_BUFFER,
                        bool use_map_theme = false)
{
    load_native_hud();
    const unsigned frame = pressed && native_button[1].width;
    const auto &themed = (use_map_theme || guiCurrentScreen == MAP_SCREEN ? strategic_button :
        gsCurInterfacePanel == SM_PANEL ? inventory_button : tactical_button)[frame];
    const auto &piece = themed.width ? themed : native_button[frame];
    if (!piece.width || !piece.height)
        return false;
    UINT32 pitch = 0;
    auto *framebuf = reinterpret_cast<UINT16 *>(LockVideoSurface(destination, &pitch));
    if (!framebuf)
        return false;
    draw_piece(framebuf, pitch / sizeof(UINT16), box, piece, 5, !enabled);
    UnLockVideoSurface(destination);
    return true;
}

bool draw_button_frame(Ja2TacticalRect box, bool pressed)
{
    return draw_native_button(box, pressed, true);
}

const CHAR16 *button_caption(Ja2TacticalAction action, int width)
{
    const CHAR16 *label = action >= JA2_TACTICAL_PREV_ENEMY ? navigation_text[action - JA2_TACTICAL_PREV_ENEMY] :
        action == JA2_TACTICAL_NEXT ? navigation_text[6] :
        action == JA2_TACTICAL_NEXT_MERC ? navigation_text[7] : action_text[action];
    if (text_width(label) > width - 7) {
        if (action == JA2_TACTICAL_NEXT || action == JA2_TACTICAL_NEXT_MERC)
            return u">>";
        if (action == JA2_TACTICAL_PREV_ENEMY || action == JA2_TACTICAL_PREV_MERC)
            return u"<<";
    }
    return label;
}

void action_button_at(Ja2TacticalRect box, Ja2TacticalAction action, bool enabled, const CHAR16 *state,
                      const CHAR16 *caption, Ja2TacticalAction held, UINT32 destination)
{
    if (!box.w || !box.h)
        return;
    const bool down = enabled && held == action;
    if (!draw_native_button(box, down, enabled, destination)) {
        draw_material(box, !enabled || down, destination);
        bevel(box, down ? 0x2104 : 0x9471, down ? 0x9471 : 0x2104, destination);
    }
    const unsigned color = enabled ? FONT_MCOLOR_WHITE : FONT_MCOLOR_DKGRAY;
    if (!caption)
        caption = button_caption(action, box.w);
    if (state) {
        const int half = box.h / 2;
        text({box.x + down, box.y + down, box.w - down, half}, caption, color, destination);
        text({box.x + down, box.y + half, box.w - down, box.h - half}, state, color, destination);
    } else {
        wrapped_text({box.x + down, box.y + down, box.w - down, box.h - down}, caption, color, destination);
    }
}

void action_button(Ja2TacticalAction action, bool enabled, const CHAR16 *state = nullptr, const CHAR16 *caption = nullptr)
{
    action_button_at(layout.buttons[action], action, enabled, state, caption, press.held, FRAME_BUFFER);
}

void clear_field_chip()
{
    if (field_chip.position.chip.w)
        SetRenderFlags(RENDER_FLAG_FULL);
    field_chip = {};
}

void hide_context_control()
{
    if (context_button.w)
        fInterfacePanelDirty = DIRTYLEVEL2;
    context_button = {};
    context_target = {};
}

void disarm_blocked_context_press()
{
    if (context_press.captured)
        context_press.held = JA2_TACTICAL_NONE;
    context_pressed = {};
    context_pressed_device = 0;
    has_context_pressed_device = false;
    hide_context_control();
}

void disarm_blocked_touch_field_press()
{
    if (touch_field_press.captured)
        touch_field_press.held = JA2_TACTICAL_NONE;
    pending_touch_field = {};
    pending_context = false;
}

void disarm_blocked_field_press()
{
    if (field_press.captured)
        field_press.held = JA2_TACTICAL_NONE;
    field_pressed = {};
    clear_field_chip();
}

Ja2TacticalRect context_location()
{
    if (!fRenderRadarScreen)
        return {};
    const bool inventory = gsCurInterfacePanel == SM_PANEL;
    const int x = inventory ? LOCATION_NAME_X : LOCATION_NAME_TM_X;
    const int y = inventory ? LOCATION_NAME_Y : LOCATION_NAME_TM_Y;
    const int hud_y = inventory ? INV_INTERFACE_START_Y : INTERFACE_START_Y;
    // The sector label has space below the radar and above the clock.
    const int height = 26;
    if (x < 2 || x + 82 > SCREEN_WIDTH || y < hud_y || y + height > SCREEN_HEIGHT)
        return {};
    return {x - 2, y, 84, height};
}

SOLDIERTYPE *context_soldier()
{
    auto *actor = active_soldier();
    if (actor)
        return actor;
    if (gusSelectedSoldier >= TOTAL_SOLDIERS || gusSelectedSoldier == NOBODY)
        return nullptr;
    actor = MercPtrs[gusSelectedSoldier];
    if (actor && (actor->flags.uiStatusFlags & SOLDIER_VEHICLE) && VehicleIdIsValid(actor->bVehicleID))
        actor = GetDriver(actor->bVehicleID);
    return actor && actor->bTeam == gbPlayerNum && actor->bActive && actor->bInSector &&
        actor->stats.bLife >= OKLIFE && !actor->bCollapsed && !actor->flags.fMercAsleep &&
        (actor->flags.uiStatusFlags & (SOLDIER_PASSENGER | SOLDIER_DRIVER)) ? actor : nullptr;
}

bool context_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    if (modal_inventory_popup()) {
        context_press = {};
        context_pressed = {};
        context_pressed_device = 0;
        has_context_pressed_device = false;
        hide_context_control();
        return false;
    }
    const bool blocked = gpItemPointer != nullptr || gfDisableTacticalPanelButtons;
    if (blocked)
        disarm_blocked_context_press();
    const bool over = allowed && !blocked && ja2_field_chip_at({context_button, 0, 0}, x, y);
    if (over && !context_press.captured && phase == JA2_TACTICAL_DOWN) {
        context_pressed = context_target;
        context_pressed_device = device;
        has_context_pressed_device = (context_pressed.action != JA2_FIELD_NONE);
    }
    const auto hit = over ? JA2_TACTICAL_BACKGROUND : JA2_TACTICAL_NONE;
    const auto release = ja2_tactical_press(&context_press, phase, hit, device);
    if (release.action != JA2_TACTICAL_NONE && ja2_field_same(&context_pressed, &context_target)) {
        auto *actor = context_soldier();
        const auto live = ja2_tactical_field_context(actor, available(actor), context_preferred);
        if (ja2_field_same(&context_pressed, &live.identity) && ja2_tactical_field_use(actor, context_pressed)) {
            ja2_tactical_consume_fire(&aim);
            context_preferred = {};
            hide_context_control();
        }
    }
    if (!context_press.captured) {
        context_pressed = {};
        context_pressed_device = 0;
        has_context_pressed_device = false;
    }
    return release.consumed;
}

Ja2FieldPosition field_position(int x, int y)
{
    Ja2TacticalRect viewport = {gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_START_Y,
        gsVIEWPORT_END_X - gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_END_Y - gsVIEWPORT_WINDOW_START_Y};
    const auto box = ja2_field_position(viewport, x, y).chip;
    if (!box.w) return {};
    const int bottom = ja2_tactical_popup_bottom(&layout, box.x, box.w, box.y + box.h);
    if (bottom < box.y + box.h) viewport.h = bottom - viewport.y;
    return ja2_field_position(viewport, x, y);
}

void refresh_field_chip(SOLDIERTYPE *actor, bool can_act)
{
    const int x = gusMouseXPos;
    const int y = gusMouseYPos;
    if (actor && actor->ubID == field_chip.view.identity.actor &&
        field_chip.center_x == gsRenderCenterX && field_chip.center_y == gsRenderCenterY &&
        (field_chip.touch || ja2_field_keep(field_chip.position, x, y))) {
        const auto view = ja2_tactical_field_inspect(actor, can_act, field_chip.view.identity);
        if (view.status != JA2_FIELD_HIDDEN) {
            field_chip.view = view;
            return;
        }
    }

    clear_field_chip();
    if (modal_inventory_popup() || gpItemPointer != nullptr || gfDisableTacticalPanelButtons ||
        !actor || !actionable_mode() || gCurrentUIMode == LOOKCURSOR_MODE || commands_open ||
        ja2_tactical_hit(&layout, x, y) != JA2_TACTICAL_NONE)
        return;

    const auto position = field_position(x, y);
    if (!position.chip.w) return;
    const auto view = ja2_tactical_field_hover(actor, can_act);
    if (view.status != JA2_FIELD_HIDDEN)
        field_chip = {view, position, gsRenderCenterX, gsRenderCenterY};
}

bool touch_field_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    if (device != JA2_TACTICAL_TOUCH_POINTER) return false;
    if (modal_inventory_popup()) {
        touch_field_press = {};
        pending_touch_field = {};
        pending_context = false;
        return false;
    }
    if (gpItemPointer != nullptr || gfDisableTacticalPanelButtons) {
        disarm_blocked_touch_field_press();
        if (!touch_field_press.captured)
            return false;
        return ja2_tactical_press(&touch_field_press, phase, JA2_TACTICAL_NONE, device).consumed;
    }
    if (!touch_field_press.captured && phase == JA2_TACTICAL_DOWN) {
        if (!allowed || ja2_field_chip_at(field_chip.position, x, y) || gpItemPointer ||
            (gCurrentUIMode != IDLE_MODE && gCurrentUIMode != MOVE_MODE))
            return false;
        const auto position = field_position(x, y);
        auto *actor = active_soldier();
        if (!position.chip.w || !actor) return false;
        INT16 world_x, world_y;
        // The native tactical cursor adds ten pixels before converting to the grid.
        GetScreenXYWorldCoords(x, y + 10, &world_x, &world_y);
        if (world_x < 0 || world_x >= WORLD_COORD_COLS || world_y < 0 || world_y >= WORLD_COORD_ROWS)
            return false;
        const auto grid = MAPROWCOLTOPOS(world_y / CELL_Y_SIZE, world_x / CELL_X_SIZE);
        const bool can_act = available(actor);
        auto view = TacticalField{};
        if (context_location().w) {
            view = ja2_tactical_field_talk_at(actor, can_act, grid, x, y);
            if (view.status != JA2_FIELD_READY &&
                ja2_tactical_field_nearest_talk(actor, can_act).status != JA2_FIELD_READY)
                view = ja2_tactical_field_context_at(actor, can_act, grid);
        }
        pending_context = view.status == JA2_FIELD_READY;
        if (!pending_context)
            view = ja2_tactical_field_traversal(actor, can_act, grid);
        if (view.status == JA2_FIELD_HIDDEN)
            return false;
        pending_touch_field = {view, position, gsRenderCenterX, gsRenderCenterY, true};
        return ja2_tactical_press(&touch_field_press, phase, JA2_TACTICAL_BACKGROUND, device).consumed;
    }
    if (!touch_field_press.captured) return false;
    const auto &position = pending_touch_field.position;
    const bool tap = allowed && std::abs(x - position.x) <= 10 && std::abs(y - position.y) <= 10 &&
        pending_touch_field.center_x == gsRenderCenterX && pending_touch_field.center_y == gsRenderCenterY;
    const auto release = ja2_tactical_press(&touch_field_press, phase,
        tap ? JA2_TACTICAL_BACKGROUND : JA2_TACTICAL_NONE, device);
    if (release.action != JA2_TACTICAL_NONE) {
        auto *actor = active_soldier();
        const auto view = ja2_tactical_field_inspect(actor, available(actor), pending_touch_field.view.identity);
        if (view.status != JA2_FIELD_HIDDEN && ja2_field_same(&view.identity, &pending_touch_field.view.identity)) {
            clear_field_chip();
            if (pending_context)
                context_preferred = view.identity;
            else {
                field_chip = pending_touch_field;
                field_chip.view = view;
            }
        }
    }
    return release.consumed;
}

bool field_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    if (modal_inventory_popup()) {
        field_press = {};
        field_pressed = {};
        clear_field_chip();
        return false;
    }
    const bool blocked = gpItemPointer != nullptr || gfDisableTacticalPanelButtons;
    if (blocked)
        disarm_blocked_field_press();
    const bool over = allowed && !blocked && ja2_field_chip_at(field_chip.position, x, y);
    if (!field_press.captured && phase == JA2_TACTICAL_DOWN) {
        if (over)
            field_pressed = field_chip.view.identity;
        else
            clear_field_chip();
    }
    const auto hit = over ? JA2_TACTICAL_BACKGROUND : JA2_TACTICAL_NONE;
    const auto release = ja2_tactical_press(&field_press, phase, hit, device);
    if (release.action != JA2_TACTICAL_NONE && ja2_field_same(&field_pressed, &field_chip.view.identity)) {
        SOLDIERTYPE *actor = active_soldier();
        if (available(actor) && ja2_tactical_field_use(actor, field_pressed)) {
            ja2_tactical_consume_fire(&aim);
            clear_field_chip();
        }
    }
    if (!field_press.captured)
        field_pressed = {};
    return release.consumed;
}

int draw_climb_icon(Ja2TacticalRect box, bool down, bool enabled)
{
    load_native_hud();
    const auto &icon = native_climb[down];
    if (!icon.width || !icon.height)
        return 0;
    UINT32 pitch = 0;
    auto *framebuf = reinterpret_cast<UINT16 *>(LockVideoSurface(FRAME_BUFFER, &pitch));
    if (!framebuf)
        return 0;
    const int width = std::min(icon.width, 25);
    const int height = std::min(icon.height, box.h - 4);
    draw_piece(framebuf, pitch / sizeof(UINT16), {box.x + 4, box.y + (box.h - height) / 2, width, height},
        icon, 0, !enabled);
    UnLockVideoSurface(FRAME_BUFFER);
    return width + 6;
}

void draw_field_chip()
{
    const auto box = field_chip.position.chip;
    if (!box.w)
        return;
    const auto view = field_chip.view;
    const bool enabled = view.status == JA2_FIELD_READY;
    const bool down = enabled && field_press.held == JA2_TACTICAL_BACKGROUND;
    if (!draw_native_button(box, down, enabled)) {
        draw_material(box, !enabled || down);
        bevel(box, down ? 0x2104 : 0x9471, down ? 0x9471 : 0x2104);
    }

    const auto action = view.identity.action;
    const int icon_width = action == JA2_FIELD_CLIMB_UP || action == JA2_FIELD_CLIMB_DOWN ?
        draw_climb_icon(box, down, enabled) : 0;
    const Ja2TacticalRect caption_box = {box.x + icon_width, box.y, box.w - icon_width, box.h};
    const CHAR16 *caption = field_actions[action];
    if (enabled && (!turn_based() || !view.ap)) {
        text(caption_box, caption, FONT_MCOLOR_LTYELLOW);
    } else {
        text({caption_box.x + down, box.y + 2 + down, caption_box.w, 12}, caption,
            enabled ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
        CHAR16 cost[24]{};
        swprintf(cost, sizeof(cost) / sizeof(cost[0]), u"%d %s", view.ap, ap_unit);
        text({caption_box.x + down, box.y + 14 + down, caption_box.w, 12},
            enabled ? cost : field_status[view.status], FONT_MCOLOR_WHITE);
    }
    InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
}

void draw_context_control(SOLDIERTYPE *actor, const TacticalField &view)
{
    const auto box = context_button;
    if (!box.w)
        return;
    const bool down = context_press.held == JA2_TACTICAL_BACKGROUND && ja2_field_same(&context_pressed, &context_target);
    if (!draw_native_button(box, down, true)) {
        draw_material(box, down);
        bevel(box, down ? 0x2104 : 0x9471, down ? 0x9471 : 0x2104);
    }

    const Ja2TacticalRect content{box.x + 2 + down, box.y + down, box.w - 5, box.h - 1};
    CHAR16 cost[24]{};
    CHAR16 named_status[64]{};
    const bool treat_ally = view.identity.action == JA2_FIELD_AID_ALLY;
    const CHAR16 *status = u"";
    if (treat_ally) {
        status = MercPtrs[view.identity.structure]->GetName();
    } else if (view.identity.action == JA2_FIELD_TALK) {
        auto *recipient = MercPtrs[view.identity.structure];
        if (recipient->ubProfile != NO_PROFILE && !zHiddenNames[recipient->ubProfile].Hidden)
            status = recipient->GetName();
    } else if (view.identity.action == JA2_FIELD_EXIT_VEHICLE) {
        status = actor->GetName();
    }
    if (turn_based() && view.ap) {
        swprintf(cost, sizeof(cost) / sizeof(*cost), u"%d %s", view.ap, ap_unit);
        if (*status && (treat_ally || view.identity.action == JA2_FIELD_TALK)) {
            CHAR16 name[32]{};
            swprintf(name, sizeof(name) / sizeof(*name), u"%s", status);
            const int room = content.w - 6 - text_width(cost) - text_width(u" ");
            if (room > 0) {
                ReduceStringLength(name, room, TINYFONT1);
                swprintf(named_status, sizeof(named_status) / sizeof(*named_status), u"%s %s", name, cost);
            }
        }
        status = named_status[0] ? named_status : cost;
    }
    const auto *caption = field_actions[view.identity.action];
    if (*status) {
        text({content.x, content.y + 2, content.w, 11}, caption, FONT_MCOLOR_LTYELLOW);
        text({content.x, content.y + 13, content.w, 11}, status, FONT_MCOLOR_WHITE);
    } else {
        text(content, caption, FONT_MCOLOR_LTYELLOW);
    }
    InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
}

void draw_aid(SOLDIERTYPE *actor, bool can_act)
{
    for (Ja2TacticalAction action : {JA2_TACTICAL_AID_SELF, JA2_TACTICAL_AID_ALLY}) {
        const auto box = layout.buttons[action];
        if (!box.w)
            continue;
        SOLDIERTYPE *patient = aid_patient(actor, action);
        const auto aid = ja2_tactical_aid(actor, patient, can_act);
        const bool enabled = aid.status == JA2_AID_READY;
        const bool down = enabled && press.held == action;
        if (!draw_native_button(box, down, enabled)) {
            draw_material(box, !enabled || down);
            bevel(box, down ? 0x2104 : 0x9471, down ? 0x9471 : 0x2104);
        }
        text({box.x + down, box.y + 2 + down, box.w, 12}, action_text[action],
            enabled ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
        CHAR16 detail[80]{};
        if (enabled && turn_based())
            swprintf(detail, sizeof(detail) / sizeof(detail[0]), ap_format, patient->GetName(), aid.ap);
        else if (enabled)
            swprintf(detail, sizeof(detail) / sizeof(detail[0]), u"%s", patient->GetName());
        else if (patient && action == JA2_TACTICAL_AID_ALLY)
            swprintf(detail, sizeof(detail) / sizeof(detail[0]), u"%s / %s", patient->GetName(), aid_text[aid.status]);
        else
            swprintf(detail, sizeof(detail) / sizeof(detail[0]), u"%s", aid_text[aid.status]);
        text({box.x + down, box.y + 14 + down, box.w, 12}, detail, FONT_MCOLOR_WHITE);
        InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
    }
}

void body(const Ja2TacticalRect box)
{
    draw_material(box, false);
    if (!draw_native_section(box, active_pocket_rim(), 4, true) && !draw_native_rim(box))
        bevel(box, 0x632C, 0x2104);
    InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
}

const Ja2HudCover &cover_for(SOLDIERTYPE *actor, INT32 grid, INT16 level, INT16 x, INT16 y)
{
    const UINT32 now = GetJA2Clock();
    const unsigned id = actor ? actor->ubID : NOBODY;
    if (actor && cover_sample.grid == grid && cover_sample.level == level && cover_sample.actor == id &&
        now - cover_sample.measured < 120)
        return cover_sample.cover;
    ja2_hud_cover_reset(&cover_sample.cover);
    cover_sample.grid = grid;
    cover_sample.level = level;
    cover_sample.actor = id;
    cover_sample.measured = now;
    if (!actor || TileIsOutOfBounds(grid))
        return cover_sample.cover;
    for (unsigned index = 0; index < guiNumMercSlots; ++index) {
        SOLDIERTYPE *opponent = MercSlots[index];
        if (!opponent || opponent->stats.bLife < OKLIFE || CONSIDERED_NEUTRAL(actor, opponent) ||
            actor->bSide == opponent->bSide || TileIsOutOfBounds(opponent->sGridNo) ||
            (actor->aiData.bOppList[opponent->ubID] != SEEN_CURRENTLY &&
             gbPublicOpplist[gbPlayerNum][opponent->ubID] != SEEN_CURRENTLY))
            continue;
        INT16 enemy_x, enemy_y;
        ConvertGridNoToXY(opponent->sGridNo, &enemy_x, &enemy_y);
        if (shot_passage_sample.passage >= 0 && shot_passage_sample.actor == id &&
            shot_passage_sample.grid == grid && shot_passage_sample.level == level &&
            shot_passage_sample.target == opponent->ubID &&
            shot_passage_sample.target_grid == opponent->sGridNo &&
            shot_passage_sample.target_level == opponent->pathing.bLevel) {
            ja2_hud_cover_observe_ballistic(&cover_sample.cover, enemy_x - x, enemy_y - y, shot_passage_sample.passage);
        }
        const unsigned directions = ja2_hud_cover_bearings(enemy_x - x, enemy_y - y);
        bool needed = false;
        for (int direction = 0; direction < JA2_HUD_COVER_DIRECTIONS; ++direction)
            needed |= (directions & (1u << direction)) && cover_sample.cover.level[direction] != 0;
        if (!needed)
            continue;
        INT8 value = JA2_HUD_COVER_MAX;
        CalculateCoverFromSoldier(opponent, grid, level != 0, value, actor);
        ja2_hud_cover_observe(&cover_sample.cover, enemy_x - x, enemy_y - y, value);
    }
    return cover_sample.cover;
}

void cover_diamond(Ja2TacticalRect well, const Ja2HudCover &cover, UINT32 destination = FRAME_BUFFER)
{
    fill(well, 0x0000, destination);
    constexpr const CHAR16 *values[] = {u"?", u"0", u"1", u"2", u"3"};
    int bearing_width = 0, value_width = 0;
    for (const auto *bearing : bearings)
        bearing_width = std::max(bearing_width, text_width(bearing));
    for (const auto *value : values)
        value_width = std::max(value_width, text_width(value));
    const auto compass = ja2_hud_cover_layout(well.w, well.h, bearing_width, value_width, GetFontHeight(TINYFONT1));
    if (!compass.half_width)
        return;

    const int x = well.x + compass.center_x;
    const int y = well.y + compass.center_y;
    const int half_width = compass.half_width;
    constexpr int dx[] = {1, -1, -1, 1};
    constexpr int dy[] = {1, 1, -1, -1};
    const int start_x[] = {0, half_width, 0, -half_width};
    const int start_y[] = {-half_width / 2, 0, half_width / 2, 0};
    constexpr UINT16 colors[] = {0x9CCF, 0xCBAE, 0xCD48, 0xB690, 0x75EC};
    UINT32 pitch = 0;
    if (auto *framebuf = reinterpret_cast<UINT16 *>(LockVideoSurface(destination, &pitch))) {
        const size_t stride = pitch / sizeof(UINT16);
        for (int dir = 0; dir < JA2_HUD_COVER_DIRECTIONS; ++dir) {
            for (int i = 0; i <= half_width; ++i)
                framebuf[(y + start_y[dir] + dy[dir] * (i / 2)) * stride + x + start_x[dir] + dx[dir] * i] =
                    colors[cover.level[dir] + 1];
        }
        UnLockVideoSurface(destination);
    }
    SetFont(TINYFONT1);
    SetFontBackground(FONT_MCOLOR_BLACK);
    SetFontShadow(DEFAULT_SHADOW);
    SetFontDestBuffer(destination, well.x, well.y, well.x + well.w, well.y + well.h, FALSE);
    for (int dir = 0; dir < JA2_HUD_COVER_DIRECTIONS; ++dir) {
        const auto *bearing = bearings[dir];
        const auto *value = values[cover.level[dir] + 1];
        const int left = well.x + compass.label_x[dir];
        const int row = well.y + compass.label_y[dir];
        SetRGBFontForeground(0x91, 0xCE, 0xCC);
        mprintf(left + (bearing_width - text_width(bearing)) / 2, row, u"%s", bearing);
        SetFontForeground(FONT_MCOLOR_WHITE);
        mprintf(left + compass.value_offset + (value_width - text_width(value)) / 2, row, u"%s", value);
    }
}

bool draw_field_routes(Ja2TacticalRect box, const FieldRoutes &routes, UINT32 surface = FRAME_BUFFER)
{
    const auto &active = routes.active;
    const bool side = surface != FRAME_BUFFER;
    const bool button = route_list_available();
    if (active.status == JA2_ROUTE_UNKNOWN && !button)
        return false;

    CHAR16 line[64]{}, noise[40]{}, remaining_with_noise[64]{};
    const int row = box.h / 2;
    const Ja2TacticalRect first{box.x, box.y, box.w, row};
    const Ja2TacticalRect last{box.x, box.y + row, box.w, box.h - row};
    if (routes.noise.minimum >= 0) {
        if (routes.noise.minimum == routes.noise.maximum)
            swprintf(noise, sizeof(noise) / sizeof(*noise), u"%s %d", route_noise, routes.noise.minimum);
        else
            swprintf(noise, sizeof(noise) / sizeof(*noise), u"%s %d-%d",
                route_noise, routes.noise.minimum, routes.noise.maximum);
        if (active.remaining >= 0)
            swprintf(remaining_with_noise, sizeof(remaining_with_noise) / sizeof(*remaining_with_noise),
                u"%d %s / %s", active.remaining, ap_unit, noise);
    }
    const bool compact = *remaining_with_noise && text_width(remaining_with_noise) > last.w - 6;
    if (button) {
        route_list.toggle[side] = box;
        const bool pressed = route_list.side_pressed == side &&
            route_list.press.held == static_cast<Ja2TacticalAction>(JA2_ROUTE_LIST_TOGGLE);
        ja2_tactical_hud_button(surface, box, pressed);
    } else {
        fill(box, 0x0000, surface);
    }

    if (active.status == JA2_ROUTE_READY || active.status == JA2_ROUTE_NO_AP) {
        if (compact)
            swprintf(line, sizeof(line) / sizeof(*line), u"%d %s (-%d)", active.remaining, ap_unit, active.ap);
        else
            swprintf(line, sizeof(line) / sizeof(*line), route_cost, active.ap, ap_unit);
        text(first, line, FONT_MCOLOR_WHITE, surface);
    } else if (active.status != JA2_ROUTE_UNKNOWN) {
        text(first, active.status == JA2_ROUTE_OTHER_LEVEL ? route_level : route_blocked, FONT_MCOLOR_LTYELLOW, surface);
    } else if (!TileIsOutOfBounds(route_list.grid)) {
        INT16 x, y;
        ConvertGridNoToXY(route_list.grid, &x, &y);
        swprintf(line, sizeof(line) / sizeof(*line), field_format, x, y);
        text(first, line, FONT_MCOLOR_WHITE, surface);
    }

    const auto &group = routes.group;
    if (route_list.open) {
        text(last, route_close, FONT_MCOLOR_LTYELLOW, surface);
    } else if (group.total > 1 && group.measured == group.total) {
        if (!group.reachable)
            swprintf(line, sizeof(line) / sizeof(*line), u"%d/%d", group.reachable, group.total);
        else if (group.minimum_ap == group.maximum_ap)
            swprintf(line, sizeof(line) / sizeof(*line), u"%d/%d | %d %s",
                group.reachable, group.total, group.minimum_ap, ap_unit);
        else
            swprintf(line, sizeof(line) / sizeof(*line), u"%d/%d | %d-%d %s",
                group.reachable, group.total, group.minimum_ap, group.maximum_ap, ap_unit);
        text(last, line, FONT_MCOLOR_LTYELLOW, surface);
    } else if (button) {
        text(last, route_list_label, FONT_MCOLOR_LTYELLOW, surface);
    } else if (active.status == JA2_ROUTE_NO_AP) {
        text(last, route_short, FONT_MCOLOR_LTYELLOW, surface);
    } else if (*noise) {
        text(last, *remaining_with_noise && !compact ? remaining_with_noise : noise, FONT_MCOLOR_WHITE, surface);
    } else if (active.remaining >= 0) {
        swprintf(line, sizeof(line) / sizeof(*line), route_left, active.remaining, ap_unit);
        text(last, line, FONT_MCOLOR_WHITE, surface);
    }
    return true;
}

void close_route_list()
{
    if (route_list.open)
        SetRenderFlags(RENDER_FLAG_FULL);
    route_list.open = false;
    route_list.panel = {};
}

struct CommandLabels {
    const CHAR16 *open, *close, *run, *look, *center, *stop, *cancel;
};
#if defined(GERMAN)
constexpr CommandLabels command_labels{u"Aktionen", u"Schließen", u"Laufen", u"Blickrichtung",
    u"Kamera zentrieren", u"Anhalten", u"Abbrechen"};
#elif defined(FRENCH)
constexpr CommandLabels command_labels{u"Actions", u"Fermer", u"Courir", u"Regarder",
    u"Centrer la vue", u"Arrêter", u"Annuler"};
#elif defined(POLISH)
constexpr CommandLabels command_labels{u"Akcje", u"Zamknij", u"Biegnij", u"Spójrz",
    u"Wyśrodkuj widok", u"Zatrzymaj", u"Anuluj"};
#elif defined(RUSSIAN)
constexpr CommandLabels command_labels{u"Действия", u"Закрыть", u"Бежать", u"Смотреть",
    u"Центрировать", u"Остановить", u"Отменить"};
#else
constexpr CommandLabels command_labels{u"Actions", u"Close", u"Run", u"Look",
    u"Center camera", u"Stop", u"Cancel"};
#endif

struct InventoryCommandLabels {
    const CHAR16 *prompt;
    std::array<const CHAR16 *, JA2_COMMAND_ITEM_GIVE - JA2_COMMAND_ITEM_DETAILS + 1> actions;
};
#if defined(GERMAN)
constexpr InventoryCommandLabels inventory_labels{u"Gegenstand antippen",
    {u"Details", u"Stapel teilen", u"Magazin entnehmen", u"Verschieben", u"Ablegen", u"Übergeben"}};
constexpr CHAR16 attach_label[] = u"Anbringen";
#elif defined(FRENCH)
constexpr InventoryCommandLabels inventory_labels{u"Choisir un objet",
    {u"Détails", u"Scinder la pile", u"Retirer le chargeur", u"Déplacer", u"Déposer", u"Donner"}};
constexpr CHAR16 attach_label[] = u"Fixer";
#elif defined(POLISH)
constexpr InventoryCommandLabels inventory_labels{u"Wybierz przedmiot",
    {u"Szczegóły", u"Podziel stos", u"Wyjmij magazynek", u"Przenieś", u"Upuść", u"Przekaż"}};
constexpr CHAR16 attach_label[] = u"Zamontuj";
#elif defined(RUSSIAN)
constexpr InventoryCommandLabels inventory_labels{u"Выберите предмет",
    {u"Описание", u"Разделить стопку", u"Вынуть магазин", u"Переместить", u"Бросить", u"Передать"}};
constexpr CHAR16 attach_label[] = u"Прикрепить";
#else
constexpr InventoryCommandLabels inventory_labels{u"Select an item",
    {u"Details", u"Split stack", u"Eject magazine", u"Move item", u"Drop item", u"Give item"}};
constexpr CHAR16 attach_label[] = u"Attach";
#endif

CommandSubject command_actor(const SOLDIERTYPE *actor)
{
    return actor ? CommandSubject{actor->ubID, actor->uiUniqueSoldierIdValue, actor->sSectorX,
        actor->sSectorY, actor->bSectorZ} : CommandSubject{};
}

void close_commands()
{
    if (commands_open || command_item.entry) {
        SetRenderFlags(RENDER_FLAG_FULL);
        fInterfacePanelDirty = DIRTYLEVEL2;
    }
    commands_open = false;
    command_item = {};
    pressed_inventory_attach = {};
    pressed_attach_item = NOTHING;
    command_layout.panel = {};
}

bool command_moving(const SOLDIERTYPE *actor)
{
    return gAnimControl[actor->usAnimState].uiFlags & ANIM_MOVING;
}

bool action_in_sidebar(Ja2TacticalAction action);

bool command_available(Ja2TacticalCommand action, SOLDIERTYPE *actor)
{
    if (!crew_input_allowed() || !available(actor))
        return false;
    const auto flags = gAnimControl[actor->usAnimState].uiFlags;
    const bool ready = !(flags & (ANIM_MOVING | ANIM_SPECIALMOVE)) &&
        actor->aiData.ubPendingAction == NO_PENDING_ACTION && actor->ubServicePartner == NOBODY &&
        actor->ubServiceCount == 0;
    switch (action) {
    case JA2_COMMAND_CONSUMABLES:
        return ready && !layout.left.w && !action_in_sidebar(JA2_TACTICAL_PERSONAL) && ja2_tactical_consumables(actor).count;
    case JA2_COMMAND_ITEM_SELECT:
    case JA2_COMMAND_ITEM_DETAILS:
    case JA2_COMMAND_ITEM_SPLIT:
    case JA2_COMMAND_ITEM_UNLOAD:
    case JA2_COMMAND_ITEM_MOVE:
    case JA2_COMMAND_ITEM_DROP:
        return ready && gsCurInterfacePanel == SM_PANEL;
    case JA2_COMMAND_RUN:
        return ready && !actor->MercInWater() && IsValidStance(actor, ANIM_STAND) &&
            SoldierCanAffordNewStance(actor, ANIM_STAND, FALSE);
    case JA2_COMMAND_LOOK:
    case JA2_COMMAND_LOOK_POINT:
        return ready && actor->pathing.bLevel == gsInterfaceLevel;
    case JA2_COMMAND_STOP:
        return !(flags & ANIM_SPECIALMOVE) &&
            (command_moving(actor) || actor->ubServicePartner != NOBODY ||
             gCurrentUIMode == CONFIRM_MOVE_MODE || gCurrentUIMode == CONFIRM_ACTION_MODE ||
             gCurrentUIMode == LOOKCURSOR_MODE || gCurrentUIMode == ACTION_MODE);
    case JA2_COMMAND_TOGGLE:
    case JA2_COMMAND_CENTER:
        return true;
    default:
        return false;
    }
}

TacticalInventoryAttach attach_cursor_mode(SOLDIERTYPE *actor)
{
    if (gsCurInterfacePanel != SM_PANEL || !actor || !gpItemPointer || gpItemPointerSoldier != actor ||
        !tactical_surface_allowed() || !actionable_mode() ||
        InItemDescriptionBox() || InItemStackPopup() || InKeyRingPopup() ||
        (turn_based() && gTacticalStatus.ubCurrentTeam != gbPlayerNum) || gTacticalStatus.ubAttackBusyCount != 0 ||
        (gAnimControl[actor->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE | ANIM_FIRE)) ||
        actor->aiData.ubPendingAction != NO_PENDING_ACTION || actor->ubServicePartner != NOBODY ||
        actor->ubServiceCount != 0)
        return {};
    return ja2_tactical_attach_quote(actor, command_item);
}

bool give_cursor_mode(SOLDIERTYPE *actor)
{
    return gsCurInterfacePanel == SM_PANEL && actor && gpItemPointer && gpItemPointerSoldier == actor &&
        tactical_surface_allowed() && actionable_mode() &&
        !InItemDescriptionBox() && !InItemStackPopup() && !InKeyRingPopup() &&
        (!turn_based() || gTacticalStatus.ubCurrentTeam == gbPlayerNum) && gTacticalStatus.ubAttackBusyCount == 0 &&
        !(gAnimControl[actor->usAnimState].uiFlags & (ANIM_MOVING | ANIM_SPECIALMOVE | ANIM_FIRE)) &&
        actor->aiData.ubPendingAction == NO_PENDING_ACTION && actor->ubServicePartner == NOBODY &&
        actor->ubServiceCount == 0;
}

TacticalInventoryGive pressed_give{};
OBJECTTYPE pressed_give_object{};
const void *pressed_give_entry = nullptr;

TacticalInventoryGive inventory_give(SOLDIERTYPE *actor)
{
    if (!command_available(JA2_COMMAND_ITEM_SELECT, actor) && !give_cursor_mode(actor))
        return {};
    return ja2_tactical_give_quote(actor, command_item);
}

void capture_inventory_give(SOLDIERTYPE *actor)
{
    pressed_give = inventory_give(actor);
    auto *object = pressed_give.ready ? ja2_tactical_give_object(actor, command_item) : nullptr;
    pressed_give_entry = object ? (*object)[0] : nullptr;
    if (object)
        pressed_give_object = *object;
}

void execute_inventory_give(SOLDIERTYPE *actor)
{
    const auto *object = ja2_tactical_give_object(actor, command_item);
    if (!object || (*object)[0] != pressed_give_entry || !(*object == pressed_give_object) ||
        !(pressed_inventory_item == command_item) || !(pressed_give == inventory_give(actor)))
        return;
    if (ja2_tactical_give_item(actor, command_item, pressed_give)) {
        close_commands();
        ja2_tactical_consume_fire(&aim);
    }
}

bool item_command_available(Ja2TacticalCommand action, const TacticalInventoryOptions &options)
{
    switch (action) {
    case JA2_COMMAND_ITEM_DETAILS: return options.details;
    case JA2_COMMAND_ITEM_SPLIT: return options.split;
    case JA2_COMMAND_ITEM_UNLOAD: return options.unload;
    case JA2_COMMAND_ITEM_MOVE: return options.move;
    case JA2_COMMAND_ITEM_DROP: return options.drop;
    default: return false;
    }
}

void execute_inventory_command(Ja2TacticalCommand action, SOLDIERTYPE *actor)
{
    if (!(pressed_inventory_item == command_item) ||
        !item_command_available(action, ja2_tactical_inventory_options(actor, command_item)))
        return;

    const auto slot = command_item.slot;
    close_commands();
    switch (action) {
    case JA2_COMMAND_ITEM_DETAILS:
        TacticalInventoryShowDetails(actor, slot);
        break;
    case JA2_COMMAND_ITEM_SPLIT:
        TacticalInventoryShowStack(actor, slot);
        break;
    case JA2_COMMAND_ITEM_UNLOAD:
        TacticalInventoryUnload(actor, slot);
        break;
    case JA2_COMMAND_ITEM_MOVE:
        TacticalInventoryTake(actor, slot);
        break;
    case JA2_COMMAND_ITEM_DROP:
        if (TacticalInventoryTake(actor, slot) && !TacticalInventoryDropHeld(actor))
            CancelItemPointer();
        break;
    default:
        return;
    }
    ja2_tactical_consume_fire(&aim);
}

void execute_command(Ja2TacticalCommand action, SOLDIERTYPE *actor)
{
    close_commands();
    switch (action) {
    case JA2_COMMAND_RUN:
        HandleTBSoldierRun();
        guiPendingOverrideEvent = A_CHANGE_TO_MOVE;
        break;
    case JA2_COMMAND_LOOK:
        clear_field_chip();
        context_preferred = {};
        command_look.subject = command_actor(actor);
        guiPendingOverrideEvent = LC_CHANGE_TO_LOOK;
        break;
    case JA2_COMMAND_CENTER:
        ChangeInterfaceLevel(actor->pathing.bLevel);
        LocateSoldier(actor->ubID, 10);
        break;
    case JA2_COMMAND_STOP:
        actor->StopSoldier();
        if (group_selection())
            StopRubberBandedMercFromMoving();
        command_look = {};
        guiPendingOverrideEvent = A_CHANGE_TO_MOVE;
        break;
    default:
        return;
    }
    ja2_tactical_consume_fire(&aim);
}

Ja2TacticalAction enemy_command_action(Ja2TacticalCommand command)
{
    const Ja2TacticalAction enemy_commands[]{JA2_TACTICAL_SELECT_ENEMY, JA2_TACTICAL_PREV_ENEMY,
        JA2_TACTICAL_NEXT, JA2_TACTICAL_AIM, JA2_TACTICAL_FIRE};
    return command >= JA2_COMMAND_SELECT_ENEMY && command <= JA2_COMMAND_FIRE ?
        enemy_commands[command - JA2_COMMAND_SELECT_ENEMY] : JA2_TACTICAL_NONE;
}

Ja2TacticalAction equipment_command_action(Ja2TacticalCommand command)
{
    if (command == JA2_COMMAND_OPTICS)
        return JA2_TACTICAL_OPTICS;
    if (command == JA2_COMMAND_BINOCULARS)
        return JA2_TACTICAL_BINOCULARS;
    if (command == JA2_COMMAND_CAMO)
        return JA2_TACTICAL_CAMO;
    return JA2_TACTICAL_NONE;
}

bool command_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    if (modal_inventory_popup()) {
        close_commands();
        command_layout = {};
        command_press = {};
        command_look = {};
        return false;
    }
    if (!command_layout.toggle.w && !command_layout.panel.w && !command_press.captured && !commands_open)
        return false;
    auto *actor = active_soldier();
    const bool usable = allowed && (command_available(JA2_COMMAND_TOGGLE, actor) || give_cursor_mode(actor) || attach_cursor_mode(actor).valid);
    auto hit = usable ? ja2_tactical_command_hit(&command_layout, x, y) : JA2_COMMAND_NONE;
    const auto subject = command_actor(actor);
    const bool inventory_open = (commands_open || commands_docked) && command_inventory &&
        command_subject == subject && command_available(JA2_COMMAND_ITEM_SELECT, actor);
    TacticalInventorySelection hover{};
    if (commands_docked && hit == JA2_COMMAND_DISMISS)
        hit = JA2_COMMAND_NONE;
    if (usable && inventory_open && (hit == JA2_COMMAND_DISMISS ||
            (commands_docked && hit == JA2_COMMAND_NONE && y >= INV_INTERFACE_START_Y))) {
        const auto slot = ja2_tactical_inventory_slot_at(actor, x, y);
        hover = ja2_tactical_inventory_selection(actor, slot);
        if (hover.entry) {
            if (commands_docked && device != JA2_TACTICAL_TOUCH_POINTER) {
                if (phase == JA2_TACTICAL_MOVE && !command_press.captured && !(hover == command_item)) {
                    command_item = hover;
                    fInterfacePanelDirty = DIRTYLEVEL2;
                }
            } else {
                hit = JA2_COMMAND_ITEM_SELECT;
            }
        }
    }
    if (usable && hit == JA2_COMMAND_NONE && device == JA2_TACTICAL_TOUCH_POINTER &&
        gCurrentUIMode == LOOKCURSOR_MODE && command_look.subject == subject &&
        x >= gsVIEWPORT_START_X && x < gsVIEWPORT_END_X && y >= gsVIEWPORT_WINDOW_START_Y &&
        y < gsVIEWPORT_WINDOW_END_Y && command_available(JA2_COMMAND_LOOK_POINT, actor)) {
        hit = JA2_COMMAND_LOOK_POINT;
        if (phase == JA2_TACTICAL_DOWN && !command_press.captured)
            command_look = {subject, x, y, gsRenderCenterX, gsRenderCenterY, gsInterfaceLevel};
        if (std::abs(x - command_look.x) > 10 || std::abs(y - command_look.y) > 10 ||
            command_look.center_x != gsRenderCenterX || command_look.center_y != gsRenderCenterY ||
            command_look.level != gsInterfaceLevel)
            hit = JA2_COMMAND_NONE;
    }
    const auto attach = attach_cursor_mode(actor);
    if (phase == JA2_TACTICAL_DOWN && !command_press.captured && hit != JA2_COMMAND_NONE) {
        pressed_command_subject = subject;
        pressed_inventory_item = hit == JA2_COMMAND_ITEM_SELECT ? hover : command_item;
        if (hit == JA2_COMMAND_ITEM_GIVE)
            capture_inventory_give(actor);
        if (hit == JA2_COMMAND_ITEM_DETAILS && attach.valid) {
            pressed_inventory_attach = attach;
            pressed_attach_item = gpItemPointer ? gpItemPointer->usItem : NOTHING;
        } else {
            pressed_inventory_attach = {};
            pressed_attach_item = NOTHING;
        }
        command_enemy_press = offered_enemy_action(enemy_command_action(hit), actor);
        command_equipment_press = offered_equipment_action(equipment_command_action(hit), actor);
    }
    const bool modal = allowed && (commands_open ||
        (commands_docked && hit == JA2_COMMAND_FRAME));
    const auto event = ja2_tactical_press(&command_press, phase, static_cast<Ja2TacticalAction>(hit), device);
    const auto released = static_cast<Ja2TacticalCommand>(event.action);
    const auto enemy = enemy_command_action(released);
    const auto gear = equipment_command_action(released);
    if (released == JA2_COMMAND_NONE || !(pressed_command_subject == subject))
        return event.consumed || (modal && phase != JA2_TACTICAL_UP);
    if (released == JA2_COMMAND_LOOK_POINT) {
        INT16 world_x, world_y;
        GetScreenXYWorldCoords(x, y + 10, &world_x, &world_y);
        if (world_x >= 0 && world_x < WORLD_COORD_COLS && world_y >= 0 && world_y < WORLD_COORD_ROWS) {
            TacticalLookAtPoint(world_x / CELL_X_SIZE, world_y / CELL_Y_SIZE);
            command_look = {};
            guiPendingOverrideEvent = A_CHANGE_TO_MOVE;
        }
    } else if (released == JA2_COMMAND_TOGGLE) {
        if (commands_open) {
            close_commands();
        } else {
            close_route_list();
            gear_open = personal_open = false;
            clear_field_chip();
            command_subject = subject;
            command_inventory = gsCurInterfacePanel == SM_PANEL;
            commands_open = true;
            SetRenderFlags(RENDER_FLAG_FULL);
        }
    } else if (released == JA2_COMMAND_DISMISS) {
        close_commands();
    } else if (enemy != JA2_TACTICAL_NONE) {
        if (commands_open && command_enemy_press == offered_enemy_action(enemy, actor))
            dispatch(enemy);
    } else if (gear != JA2_TACTICAL_NONE) {
        if (commands_open && command_equipment_press == offered_equipment_action(gear, actor)) {
            if (gear == JA2_TACTICAL_BINOCULARS)
                close_commands();
            dispatch(gear, true);
        }
    } else if (released == JA2_COMMAND_CONSUMABLES && commands_open && command_available(released, actor)) {
        close_commands();
        open_compact_personal(actor, false);
    } else if ((inventory_open || give_cursor_mode(actor)) && released == JA2_COMMAND_ITEM_GIVE) {
        execute_inventory_give(actor);
    } else if ((commands_open || commands_docked) && released == JA2_COMMAND_ITEM_DETAILS && attach.valid) {
        if (pressed_inventory_attach.valid && gpItemPointer &&
            gpItemPointer->usItem == pressed_attach_item &&
            attach.slot == pressed_inventory_attach.slot &&
            attach.host_item == pressed_inventory_attach.host_item &&
            pressed_inventory_item == command_item &&
            ja2_tactical_attach_held(actor, command_item)) {
            ja2_tactical_consume_fire(&aim);
        }
    } else if (inventory_open && released == JA2_COMMAND_ITEM_SELECT) {
        if (hover == pressed_inventory_item) {
            command_item = hover;
            fInterfacePanelDirty = DIRTYLEVEL2;
            SetRenderFlags(RENDER_FLAG_FULL);
        }
    } else if (commands_docked && released == JA2_COMMAND_CLOSE_INVENTORY && crew_input_allowed()) {
        close_commands();
        ToggleTacticalPanels();
    } else if ((commands_open || commands_docked) && command_available(released, actor)) {
        if (inventory_open)
            execute_inventory_command(released, actor);
        else if (!command_inventory)
            execute_command(released, actor);
    }
    return true;
}

void draw_sector_actions(Ja2TacticalRect hit_box)
{
    // Match the native town-name opening. The rest of the slot is part of the touch target.
    const Ja2TacticalRect field{hit_box.x + 2, hit_box.y, hit_box.w - 4, 16};
    const bool down = command_press.held == static_cast<Ja2TacticalAction>(JA2_COMMAND_TOGGLE);
    fill(field, 0x0000);
    if (!draw_native_button(field, down, true)) {
        draw_material(field, down);
        bevel(field, down ? 0x2104 : 0x9471, down ? 0x9471 : 0x2104);
    }
    text(field, command_labels.open, down ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
    InvalidateRegion(field.x, field.y, field.x + field.w, field.y + field.h);
}

void split_target_status(Ja2TacticalRect box, SOLDIERTYPE *actor, SOLDIERTYPE *target, Shot shot, UINT32 surface);

void draw_commands()
{
    auto *actor = active_soldier();
    if (command_look.subject.id != NOBODY && !(command_look.subject == command_actor(actor))) {
        command_look = {};
        if (gCurrentUIMode == LOOKCURSOR_MODE)
            guiPendingOverrideEvent = A_CHANGE_TO_MOVE;
    } else if (gCurrentUIMode != LOOKCURSOR_MODE && guiPendingOverrideEvent != LC_CHANGE_TO_LOOK) {
        command_look = {};
    }
    const bool inventory = gsCurInterfacePanel == SM_PANEL;
    const auto give = inventory ? inventory_give(actor) : TacticalInventoryGive{};
    int command_width = 0;
    if (inventory) {
        for (const auto *label : inventory_labels.actions)
            command_width = std::max(command_width, text_width(label));
        command_width = std::max(command_width, text_width(attach_label));
    }
    const auto *inventory_close = button_caption(JA2_TACTICAL_CLOSE_INVENTORY, SCREEN_WIDTH);
    const auto dock = inventory && actor && tactical_surface_allowed() &&
        !InItemDescriptionBox() && !InItemStackPopup() && !InKeyRingPopup()
        ? ja2_tactical_inventory_dock(inventory_gap_on_screen(),
            std::max(command_width, text_width(inventory_close)), give.recipient != nullptr)
        : Ja2TacticalCommands{};
    const bool docked = dock.panel.w != 0;
    if (!(command_subject == command_actor(actor)) || command_inventory != inventory || commands_docked != docked) {
        close_commands();
        command_subject = command_actor(actor);
        command_inventory = inventory;
    }
    commands_docked = docked;
    const auto host = !docked && !context_button.w ? context_location() : Ja2TacticalRect{};
    if (modal_inventory_popup()) {
        if (commands_open || command_layout.toggle.w || command_layout.panel.w) {
            SetRenderFlags(RENDER_FLAG_FULL);
            fInterfacePanelDirty = DIRTYLEVEL2;
        }
        close_commands();
        command_layout = {};
        command_press = {};
        command_look = {};
        return;
    }
    if (gfScrollPending || gfScrollInertia) {
        if (commands_open) {
            close_commands();
            command_press = {};
            command_look = {};
        }
        if (!docked && (!host.w || host.y < gsVIEWPORT_WINDOW_END_Y)) {
            if (command_layout.toggle.w) {
                SetRenderFlags(RENDER_FLAG_FULL);
                fInterfacePanelDirty = DIRTYLEVEL2;
            }
            close_commands();
            command_layout = {};
            command_press = {};
            return;
        }
    }
    const auto attach = attach_cursor_mode(actor);
    if (!docked && !command_available(JA2_COMMAND_TOGGLE, actor) && !give.recipient && !attach.valid) {
        if (command_layout.toggle.w) {
            SetRenderFlags(RENDER_FLAG_FULL);
            fInterfacePanelDirty = DIRTYLEVEL2;
        }
        close_commands();
        command_layout = {};
        return;
    }
    const Ja2TacticalRect viewport{gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_START_Y,
        gsVIEWPORT_END_X - gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_END_Y - gsVIEWPORT_WINDOW_START_Y};
    const int toggle_width = std::max(text_width(command_labels.open), text_width(command_labels.close));
    if (!inventory) {
        command_width = std::max({text_width(command_labels.run), text_width(command_labels.look),
            text_width(command_labels.center), text_width(command_labels.stop), text_width(command_labels.cancel)});
    }
    const auto previous_toggle = command_layout.toggle;
    const auto previous_panel = command_layout.panel;
    const bool consumables = commands_open && command_available(JA2_COMMAND_CONSUMABLES, actor);
    const unsigned enemies = commands_open && !docked && !physical_sidebar_drawn && !layout.left.w ?
        visible_enemy_count(actor) : 0;
    uint32_t gear_controls = 0;
    TacticalEquipment command_gear[JA2_TACTICAL_CAMO - JA2_TACTICAL_OPTICS + 1]{};
    if (commands_open && !docked && actor && !layout.buttons[JA2_TACTICAL_GEAR].w) {
        for (auto action : {JA2_TACTICAL_OPTICS, JA2_TACTICAL_BINOCULARS, JA2_TACTICAL_CAMO}) {
            if (action_in_sidebar(action))
                continue;
            const auto view = ja2_tactical_equipment(actor, action);
            command_gear[action - JA2_TACTICAL_OPTICS] = view;
            if (view.item || view.equipped)
                gear_controls |= JA2_TACTICAL_BUTTON(action);
        }
    }
    if (docked) {
        command_layout = dock;
    } else {
        auto above_radar = viewport;
        if (host.w)
            above_radar.w = std::min(viewport.w, host.x + host.w - viewport.x + 6);
        command_layout = ja2_tactical_commands(above_radar, toggle_width, command_width, commands_open, inventory, consumables, enemies, gear_controls, give.recipient != nullptr);
        if (!command_layout.toggle.w && above_radar.w != viewport.w)
            command_layout = ja2_tactical_commands(viewport, toggle_width, command_width, commands_open, inventory, consumables, enemies, gear_controls, give.recipient != nullptr);
        if (!commands_open && host.w)
            command_layout.toggle = host;
    }
    if ((previous_toggle.w && (previous_toggle.x != command_layout.toggle.x ||
            previous_toggle.y != command_layout.toggle.y || previous_toggle.w != command_layout.toggle.w)) ||
        (previous_panel.w && previous_panel.y != command_layout.panel.y)) {
        SetRenderFlags(RENDER_FLAG_FULL);
        fInterfacePanelDirty = DIRTYLEVEL2;
    }
    if (!command_layout.toggle.w && !docked) {
        close_commands();
        return;
    }

    SaveFontSettings();
    const auto button = [](Ja2TacticalRect box, Ja2TacticalCommand action, bool enabled, const CHAR16 *label) {
        action_button_at(box, static_cast<Ja2TacticalAction>(action), enabled, nullptr, label,
            command_press.held, FRAME_BUFFER);
        InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
    };
    if (commands_open || docked) {
        body(command_layout.panel);
        if (docked)
            button(command_layout.buttons[JA2_COMMAND_CLOSE_INVENTORY], JA2_COMMAND_CLOSE_INVENTORY,
                crew_input_allowed(), inventory_close);
        else
            button(command_layout.toggle, JA2_COMMAND_TOGGLE, true, command_labels.close);
        if (inventory) {
            if (!(command_item == ja2_tactical_inventory_selection(actor, command_item.slot))) {
                command_item = {};
                fInterfacePanelDirty = DIRTYLEVEL2;
            }
            const auto *name = inventory_labels.prompt;
            if (command_item.entry) {
                const auto item = command_item.item;
                name = ShortItemNames[item][0] ? ShortItemNames[item] : Item[item].szItemName;
                INT16 x, y, width, height;
                GetSlotInvXY(command_item.slot, &x, &y);
                GetSlotInvHeightWidth(command_item.slot, &width, &height);
                bevel({x, y, width, height}, Get16BPPColor(FROMRGB(216, 195, 106)),
                    Get16BPPColor(FROMRGB(148, 123, 56)));
                InvalidateRegion(x, y, x + width, y + height);
            }
            if (gpItemPointer && gpItemPointerSoldier == actor) {
                const auto item = gpItemPointer->usItem;
                name = ShortItemNames[item][0] ? ShortItemNames[item] : Item[item].szItemName;
            }
            text(command_layout.subject, name, FONT_MCOLOR_LTYELLOW);
            const auto options = command_available(JA2_COMMAND_ITEM_SELECT, actor)
                ? ja2_tactical_inventory_options(actor, command_item) : TacticalInventoryOptions{};
            for (int i = JA2_COMMAND_ITEM_DETAILS; i <= JA2_COMMAND_ITEM_DROP; ++i) {
                const auto action = static_cast<Ja2TacticalCommand>(i);
                if (action == JA2_COMMAND_ITEM_DETAILS && attach.valid) {
                    const auto box = command_layout.buttons[i];
                    const auto *host = ShortItemNames[attach.host_item][0] ?
                        ShortItemNames[attach.host_item] : Item[attach.host_item].szItemName;
                    action_button_at(box, static_cast<Ja2TacticalAction>(action), attach.ready,
                        host, attach_label, command_press.held, FRAME_BUFFER);
                    InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
                } else {
                    button(command_layout.buttons[i], action, item_command_available(action, options),
                        inventory_labels.actions[i - JA2_COMMAND_ITEM_DETAILS]);
                }
            }
            if (give.recipient) {
                const auto box = command_layout.buttons[JA2_COMMAND_ITEM_GIVE];
                action_button_at(box, static_cast<Ja2TacticalAction>(JA2_COMMAND_ITEM_GIVE), give.ready,
                    give.recipient->GetName(), inventory_labels.actions.back(), command_press.held, FRAME_BUFFER);
            }
        } else {
            text(command_layout.subject, actor->GetName(), FONT_MCOLOR_LTYELLOW);
            const auto *stop = command_moving(actor) || actor->ubServicePartner != NOBODY
                ? command_labels.stop : command_labels.cancel;
            const CHAR16 *const labels[] = {command_labels.run, command_labels.look, command_labels.center, stop};
            for (auto action : {JA2_COMMAND_RUN, JA2_COMMAND_LOOK, JA2_COMMAND_CENTER, JA2_COMMAND_STOP})
                button(command_layout.buttons[action], action, command_available(action, actor),
                    labels[action - JA2_COMMAND_RUN]);
        }
        if (consumables)
            button(command_layout.buttons[JA2_COMMAND_CONSUMABLES], JA2_COMMAND_CONSUMABLES, true,
                ja2_tactical_consumable_label(TacticalConsumableLabel::Menu));
        for (auto action : {JA2_COMMAND_OPTICS, JA2_COMMAND_BINOCULARS, JA2_COMMAND_CAMO}) {
            const auto box = command_layout.buttons[action];
            if (!box.w)
                continue;
            const auto gear_action = equipment_command_action(action);
            const auto &gear = command_gear[gear_action - JA2_TACTICAL_OPTICS];
            const unsigned id = gear.item ? gear.item : gear.equipped;
            const auto *name = ShortItemNames[id][0] ? ShortItemNames[id] : Item[id].szItemName;
            CHAR16 status[60]{};
            const CHAR16 *detail = gear.status == JA2_GEAR_READY ? name : gear_text[gear.status];
            if (gear.status == JA2_GEAR_READY && turn_based() && gear.ap) {
                swprintf(status, sizeof(status) / sizeof(status[0]), ap_format, name, gear.ap);
                detail = status;
            }
            action_button_at(box, static_cast<Ja2TacticalAction>(action), gear.status == JA2_GEAR_READY,
                detail, button_caption(gear_action, box.w), command_press.held, FRAME_BUFFER);
        }
        if (command_layout.target.w) {
            auto *weapon = used_weapon(actor);
            auto *target = selected_target(actor, weapon);
            split_target_status(command_layout.target, actor, target, shot_state(actor, target, weapon), FRAME_BUFFER);
            for (int i = JA2_COMMAND_SELECT_ENEMY; i <= JA2_COMMAND_FIRE; ++i) {
                const auto action = static_cast<Ja2TacticalCommand>(i);
                const auto target_button = command_layout.buttons[action];
                if (!target_button.w)
                    continue;
                const auto tactical_action = enemy_command_action(action);
                button(target_button, action, offered_enemy_action(tactical_action, actor).valid,
                    button_caption(tactical_action, target_button.w));
            }
        }
        const auto box = command_layout.panel;
        InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
    } else if (host.w) {
        draw_sector_actions(host);
    } else {
        button(command_layout.toggle, JA2_COMMAND_TOGGLE, true, command_labels.open);
    }
    RestoreFontSettings();
}

void draw_route_list()
{
    if (!route_list.open)
        return;
    if (modal_inventory_popup() || !tactical_surface_allowed() || !route_list_matches_selection()) {
        close_route_list();
        route_list.count = 0;
        return;
    }

    const Ja2TacticalRect viewport{gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_START_Y,
        gsVIEWPORT_END_X - gsVIEWPORT_START_X, gsVIEWPORT_WINDOW_END_Y - gsVIEWPORT_WINDOW_START_Y};
    route_list.panel = ja2_field_route_list(viewport, route_list.count, route_list.page);
    const auto &view = route_list.panel;
    if (!view.panel.w) {
        close_route_list();
        return;
    }
    SaveFontSettings();
    body(view.panel);
    INT16 x, y;
    ConvertGridNoToXY(route_list.grid, &x, &y);
    CHAR16 line[64]{};
    swprintf(line, sizeof(line) / sizeof(*line), route_title, x, y);
    text({view.panel.x + 5, view.panel.y + 3, view.panel.w - 10, 17}, line, FONT_MCOLOR_LTYELLOW);
    for (int i = 0; i < view.count; ++i) {
        const auto &member = route_list.members[view.first + i];
        const int row = view.rows.y + i * view.row_height;
        const Ja2TacticalRect strip{view.rows.x, row, view.rows.w, view.row_height - 1};
        draw_material(strip, true);
        const int status_width = 103;
        text({strip.x, strip.y, strip.w - status_width, strip.h}, MercPtrs[member.id]->GetName(),
            member.id == gusSelectedSoldier ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
        const auto &quote = member.quote;
        const CHAR16 *status = route_blocked;
        if (quote.status == JA2_ROUTE_READY) {
            swprintf(line, sizeof(line) / sizeof(*line), u"%d %s", quote.ap, ap_unit);
            status = line;
        } else if (quote.status == JA2_ROUTE_OTHER_LEVEL) {
            status = route_level;
        } else if (quote.status == JA2_ROUTE_NO_AP) {
            status = route_short;
        }
        text({strip.x + strip.w - status_width, strip.y, status_width, strip.h}, status,
            quote.status == JA2_ROUTE_READY ? FONT_MCOLOR_WHITE : FONT_MCOLOR_DKGRAY);
    }
    const auto button = [&](Ja2TacticalRect box, Ja2RouteListHit action, const CHAR16 *label, bool enabled) {
        const bool down = enabled && !route_list.side_pressed &&
            route_list.press.held == static_cast<Ja2TacticalAction>(action);
        draw_native_button(box, down, enabled);
        text({box.x + down, box.y + down, box.w, box.h}, label,
            enabled ? FONT_MCOLOR_WHITE : FONT_MCOLOR_DKGRAY);
    };
    button(view.close, JA2_ROUTE_LIST_CLOSE, route_close, true);
    if (view.pages > 1) {
        button(view.previous, JA2_ROUTE_LIST_PREVIOUS, u"<<", view.page > 0);
        button(view.next, JA2_ROUTE_LIST_NEXT, u">>", view.page + 1 < view.pages);
        swprintf(line, sizeof(line) / sizeof(*line), u"%d / %d", view.page + 1, view.pages);
        const int left = view.next.x + view.next.w;
        text({left, view.close.y, view.close.x - left, view.close.h}, line, FONT_MCOLOR_WHITE);
    }
    RestoreFontSettings();
}

bool route_list_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed, bool side)
{
    const Ja2RouteListLayout empty{};
    const auto &panel = !side && route_list.open ? route_list.panel : empty;
    const bool usable = allowed && !modal_inventory_popup() && tactical_surface_allowed() && route_list_available();
    auto hit = usable ? ja2_field_route_list_hit(&panel, route_list.toggle[side], x, y) : JA2_ROUTE_LIST_NONE;
    route_list.hover[side] = hit == JA2_ROUTE_LIST_TOGGLE;
    if (route_list.press.captured && route_list.side_pressed != side)
        return false;
    if (usable && route_list.open && hit == JA2_ROUTE_LIST_NONE)
        hit = JA2_ROUTE_LIST_CLOSE;

    const bool already_held = route_list.press.captured;
    const auto event = ja2_tactical_press(&route_list.press, phase, static_cast<Ja2TacticalAction>(hit), device);
    if (route_list.press.captured && !already_held)
        route_list.side_pressed = side;
    switch (static_cast<Ja2RouteListHit>(event.action)) {
    case JA2_ROUTE_LIST_TOGGLE:
        if (route_list.open) {
            close_route_list();
        } else if (route_list_matches_selection()) {
            route_list.open = true;
            route_list.page = 0;
            gear_open = personal_open = false;
            clear_field_chip();
            SetRenderFlags(RENDER_FLAG_FULL);
        } else {
            route_list.count = 0;
        }
        break;
    case JA2_ROUTE_LIST_CLOSE:
        close_route_list();
        break;
    case JA2_ROUTE_LIST_PREVIOUS:
        --route_list.page;
        SetRenderFlags(RENDER_FLAG_FULL);
        break;
    case JA2_ROUTE_LIST_NEXT:
        ++route_list.page;
        SetRenderFlags(RENDER_FLAG_FULL);
        break;
    default:
        break;
    }
    return event.consumed;
}

const CHAR16 *terrain_caption(UINT8 terrain, INT16 level)
{
    if (level)
        return roof;
    switch (terrain) {
    case LOW_WATER: return water_terrain[0];
    case MED_WATER: return water_terrain[1];
    case DEEP_WATER: return water_terrain[2];
    default: return GetTerrainName(terrain);
    }
}

void draw_field(SOLDIERTYPE *actor)
{
    const int hud_y = gsCurInterfacePanel == SM_PANEL ? INV_INTERFACE_START_Y : INTERFACE_START_Y;
    if (!layout.field.w && ((layout.roster_gap.w && !layout.target_in_roster) || layout.left.y != hud_y ||
        layout.left.x < 136 || SCREEN_HEIGHT - hud_y < 110))
        return;
    const int available = layout.left.x;
    const Ja2TacticalRect details = layout.field_details;
    const bool show_details = details.w != 0;
    const int map_width = show_details ? details.x : std::min(available, 176);
    const Ja2TacticalRect box = layout.field.w ? layout.field :
        Ja2TacticalRect{0, hud_y, map_width, std::min(SCREEN_HEIGHT - hud_y, 120)};
    const int center = box.x + box.w / 2;
    fill(box, 0x0000);
    const bool native_map = draw_native_section(box, native_minimap, 4);
    if (!native_map)
        body(box);
    InvalidateRegion(box.x, box.y, box.x + box.w, box.y + box.h);
    if (show_details) {
        body(details);
        text({details.x + 4, details.y + 6, details.w - 8, 13}, terrain_title, FONT_MCOLOR_LTYELLOW);
        draw_posture_numbers();
        text({details.x + 4, details.y + details.h - 16, details.w - 8, 12}, cover_legend, FONT_MCOLOR_WHITE);
    }
    text({center - 58, box.y + 6, 116, 13}, field_title, FONT_MCOLOR_LTYELLOW);

    INT32 grid = NOWHERE;
    INT16 level = gsInterfaceLevel;
    const bool hovered = !route_list.open && gusMouseYPos >= gsVIEWPORT_WINDOW_START_Y && gusMouseYPos < hud_y &&
        ja2_tactical_hit(&layout, gusMouseXPos, gusMouseYPos) == JA2_TACTICAL_NONE &&
        GetMouseMapPos(&grid) && !TileIsOutOfBounds(grid);
    if (!hovered) {
        grid = actor ? actor->sGridNo : NOWHERE;
        level = actor ? actor->pathing.bLevel : 0;
    }
    level = level != 0;
    INT16 x = 0, y = 0;
    CHAR16 line[72]{};
    if (!TileIsOutOfBounds(grid)) {
        ConvertGridNoToXY(grid, &x, &y);
        swprintf(line, field_format, x, y);
        const int coordinate_row = show_details ? 66 : 61;
        text({center - 58, box.y + coordinate_row, 116, 12}, line, FONT_MCOLOR_WHITE);
        const UINT8 terrain = GetTerrainTypeForGrid(grid, level);
        const auto *label = terrain_caption(terrain, level);
        if (show_details) {
            wrapped_text({details.x + 5, details.y + 19, details.w - 10, 22}, label, FONT_MCOLOR_LTGRAY);
            const int light = std::min<int>(SHADE_MIN, std::max<int>(SHADE_MAX, LightTrueLevel(grid, level)));
            const int brightness = 100 - 100 * (light - SHADE_MAX) / (SHADE_MIN - SHADE_MAX);
            swprintf(line, light_format, brightness);
            text({details.x + 4, details.y + 42, details.w - 8, 11}, line, FONT_MCOLOR_WHITE);
        } else {
            const int height = std::min(22, box.h - 23 - 74);
            wrapped_text({center - 58, box.y + 74, 116, height}, label, FONT_MCOLOR_LTGRAY);
        }
    }
    if (!native_map) {
        const Ja2TacticalRect compass{center - 65, box.y + 19, 130, 38};
        fill(compass, 0x0000);
        if (!draw_native_rim(compass))
            bevel(compass, 0x2104, 0x632C);
    }
    const int compass_width = std::min(122, box.w - 18);
    cover_diamond({center - compass_width / 2, box.y + 20, compass_width, 39}, cover_for(actor, grid, level, x, y));
    if (!actor)
        return;
    const auto routes = field_routes(actor, hovered, grid, level);
    if (draw_field_routes({center - 58, box.y + box.h - 23, 116, 20}, routes))
        return;
    if (group_selection()) {
        int selected = 0;
        for (unsigned id = gTacticalStatus.Team[gbPlayerNum].bFirstID;
             id <= gTacticalStatus.Team[gbPlayerNum].bLastID; ++id) {
            const auto *soldier = MercPtrs[id];
            selected += controllable(soldier) && (soldier->flags.uiStatusFlags & SOLDIER_MULTI_SELECTED);
        }
        swprintf(line, crew_format, selected);
    } else if (turn_based()) {
        swprintf(line, ap_format, actor->GetName(), actor->bActionPoints);
    } else {
        swprintf(line, u"%s", actor->GetName());
    }
    text({center - 58, box.y + std::min(98, box.h - 14), 116, 12}, line, FONT_MCOLOR_WHITE);
}

void draw_personal_choices(const Ja2TacticalLayout &view, bool can_act, Ja2TacticalAction held,
                           const CHAR16 *close = nullptr)
{
    using Label = TacticalConsumableLabel;
    const auto button = [&](Ja2TacticalAction action, bool enabled, const CHAR16 *state, const CHAR16 *caption) {
        action_button_at(view.buttons[action], action, enabled, state, caption, held, FRAME_BUFFER);
    };
    for (int i = JA2_TACTICAL_PERSONAL_FIRST; i <= JA2_TACTICAL_PERSONAL_LAST; ++i) {
        const auto action = static_cast<Ja2TacticalAction>(i);
        const unsigned index = personal_index(action);
        if (index >= personal_inventory.count)
            break;
        const auto &item = personal_inventory.items[index];
        const auto &definition = Item[item.item];
        const auto *name = definition.szLongItemName[0] ? definition.szLongItemName : ShortItemNames[item.item];
        const auto *detail = item.status == JA2_GEAR_READY ?
            ja2_tactical_consumable_effect(item.effect) : gear_text[item.status];
        CHAR16 status[96];
        if (turn_based() && (item.status == JA2_GEAR_READY || item.status == JA2_GEAR_NO_AP))
            swprintf(status, sizeof(status) / sizeof(status[0]), ap_format, detail, item.ap);
        else
            swprintf(status, sizeof(status) / sizeof(status[0]), u"%s", detail);
        button(action, can_act && item.status == JA2_GEAR_READY, status, name);
    }
    button(JA2_TACTICAL_PERSONAL_PREV, personal_page > 0, nullptr, ja2_tactical_consumable_label(Label::Previous));
    button(JA2_TACTICAL_PERSONAL_BACK, true, nullptr, close ? close : ja2_tactical_consumable_label(Label::Back));
    button(JA2_TACTICAL_PERSONAL_NEXT, (personal_page + 1) * personal_rows < personal_inventory.count,
        nullptr, ja2_tactical_consumable_label(Label::Next));
}

void draw_equipment(bool can_act)
{
    if (!layout.buttons[JA2_TACTICAL_GEAR].w)
        return;
    action_button(JA2_TACTICAL_GEAR,
        actionable_mode() && !modal_inventory_popup() && !gpItemPointer && !gfDisableTacticalPanelButtons);
    const auto gear_button = layout.buttons[JA2_TACTICAL_GEAR];
    InvalidateRegion(gear_button.x, gear_button.y, gear_button.x + gear_button.w, gear_button.y + gear_button.h);
    if (!layout.gear.w)
        return;
    bevel(gear_button, 0xB588, 0x6306);
    body(layout.gear);
    using Label = TacticalConsumableLabel;
    if (personal_open) {
        draw_personal_choices(layout, can_act, press.held);
        return;
    }
    if (layout.buttons[JA2_TACTICAL_PERSONAL].w)
        action_button(JA2_TACTICAL_PERSONAL, personal_inventory.count > 0, nullptr, ja2_tactical_consumable_label(Label::Menu));
    for (int i = JA2_TACTICAL_DRINK; i <= JA2_TACTICAL_CAMO; ++i) {
        const auto action = static_cast<Ja2TacticalAction>(i);
        const auto button = layout.buttons[action];
        if (!button.w)
            continue;
        const auto &item = equipment_rows[i - JA2_TACTICAL_DRINK];
        action_button(action, can_act && item.status == JA2_GEAR_READY);
        const Ja2TacticalRect detail = {button.x + button.w + 4, button.y, 158, button.h};
        draw_material(detail, true);
        const auto name_of = [](unsigned id) -> const CHAR16 * {
            if (!id)
                return u"";
            return ShortItemNames[id][0] ? ShortItemNames[id] : Item[id].szItemName;
        };
        const auto color = item.equipped ? FONT_MCOLOR_LTYELLOW :
            item.status == JA2_GEAR_READY ? FONT_MCOLOR_WHITE : FONT_MCOLOR_DKGRAY;
        const CHAR16 *name = name_of(item.equipped ? item.equipped : item.item);
        const Ja2TacticalRect first_line = {detail.x, detail.y + 1, detail.w, 11};
        const Ja2TacticalRect second_line = {detail.x, detail.y + 12, detail.w, 11};
        CHAR16 description[96]{};
        constexpr size_t length = sizeof(description) / sizeof(description[0]);
        if (item.equipped) {
            text(first_line, name, color);
            if (item.item && item.item != item.equipped) {
                swprintf(description, length, u"> %s", name_of(item.item));
                text(second_line, description, FONT_MCOLOR_WHITE);
            } else {
                text(second_line, equipped_text, color);
            }
        } else if (item.status != JA2_GEAR_READY) {
            if (*name) {
                text(first_line, name, color);
                if (item.amount >= 0) {
                    swprintf(description, length, u"%d / %s", item.amount, gear_text[item.status]);
                    text(second_line, description, FONT_MCOLOR_DKGRAY);
                } else {
                    text(second_line, gear_text[item.status], FONT_MCOLOR_DKGRAY);
                }
            } else {
                text(detail, gear_text[item.status], FONT_MCOLOR_DKGRAY);
            }
        } else if (item.amount >= 0) {
            text(first_line, name, color);
            if (turn_based())
                swprintf(description, length, u"%d / %d %s", item.amount, item.ap, ap_unit);
            else
                swprintf(description, length, u"%d", item.amount);
            text(second_line, description, color);
        } else if (item.ap > 0) {
            text(first_line, name, color);
            swprintf(description, length, u"%d %s", item.ap, ap_unit);
            text(second_line, description, color);
        } else {
            text(detail, name, color);
        }
    }
}
struct ReloadPress {
    uintptr_t primary, offhand;
    unsigned soldier;
    UINT16 primary_item, offhand_item;
    int action, ap;
    uintptr_t device = 0;
    bool has_device = false;
    bool operator==(const ReloadPress &other) const
    {
        return action && action == other.action && soldier == other.soldier &&
            primary == other.primary && offhand == other.offhand && primary_item == other.primary_item &&
            offhand_item == other.offhand_item && ap == other.ap;
    }
};
ReloadPress reload_press{};

struct TacticalSidebar {
    Ja2TacticalLayout boxes{};
    Ja2TacticalPress press{};
    std::array<int, 63> key{};
    Ja2HudCover cover{};
    FieldRoutes routes{};
    Reload reload{};
    Shot shot{};
    TacticalAid aids[2]{};
    TacticalEquipment equipment[4]{};
    INT32 grid = NOWHERE;
    INT16 x = 0, y = 0, level = 0;
    int width = 0, height = 0;
    int brightness = 0;
    UINT8 terrain = 0;
    UINT32 enabled = 0, refreshed = 0;
    unsigned revision = 0;
    unsigned actor = 0;
    EnemyPress enemy_pressed{};
    EquipmentPress equipment_pressed{};
    ReloadPress reload_pressed{};
    AidPress aid_target{};
    bool hover_game = false;
};
TacticalSidebar sidebar;

bool gear_or_personal_action(Ja2TacticalAction action)
{
    return (action >= JA2_TACTICAL_GEAR && action <= JA2_TACTICAL_CAMO) ||
           (action >= JA2_TACTICAL_PERSONAL && action <= JA2_TACTICAL_PERSONAL_NEXT);
}

void disarm_blocked_gear_presses()
{
    disarm_blocked_context_press();
    disarm_blocked_touch_field_press();
    disarm_blocked_field_press();
    if (press.captured && gear_or_personal_action(press.held)) {
        press.held = JA2_TACTICAL_NONE;
        equipment_press = {};
        personal_press = {};
    }
    if (compact_personal_press.captured) {
        compact_personal_press.held = JA2_TACTICAL_NONE;
        compact_personal_choice = {};
    }
    if (sidebar.press.captured && gear_or_personal_action(sidebar.press.held)) {
        sidebar.press.held = JA2_TACTICAL_NONE;
        sidebar.equipment_pressed = {};
        sidebar.actor = 0;
        ++sidebar.revision;
    }
}

bool action_in_sidebar(Ja2TacticalAction action)
{
    return sidebar.boxes.buttons[action].w != 0;
}

uintptr_t weapon_key(OBJECTTYPE *weapon)
{
    return weapon ? reinterpret_cast<uintptr_t>((*weapon)[0]) : 0;
}

unsigned soldier_key(const SOLDIERTYPE *soldier)
{
    return soldier ? soldier->uiUniqueSoldierIdValue : 0;
}

ReloadPress current_reload_press(SOLDIERTYPE *actor, OBJECTTYPE *weapon)
{
    if (!available(actor) || !weapon)
        return {};
    const auto reload = reload_state(actor, weapon);
    if (reload.status != READY && !reload.can_unjam)
        return {};
    const int action = reload.can_unjam ? -1 - reload.jam_slot : 1 + static_cast<int>(reload.mode);
    auto *offhand = reload_offhand(actor);
    return {weapon_key(weapon), weapon_key(offhand), soldier_key(actor),
        weapon->usItem, offhand ? offhand->usItem : UINT16(0), action, reload.ap};
}

void sidebar_cursor(bool in_game)
{
    if (sidebar.hover_game != in_game) {
        sidebar.hover_game = in_game;
        sidebar.refreshed = 0;
    }
}

void sidebar_clear()
{
    const unsigned revision = sidebar.revision + (sidebar.boxes.left.w != 0 || sidebar.press.captured);
    sidebar = {};
    sidebar.revision = revision;
    physical_sidebar_drawn = false;
    route_list.toggle[true] = {};
    route_list.hover[true] = false;
    if (route_list.side_pressed)
        route_list.press = {};
}

unsigned sample_sidebar(int width, int height)
{
    const UINT32 now = GetJA2Clock();
    const bool resized = width != sidebar.width || height != sidebar.height;
    if (!resized && sidebar.refreshed && now - sidebar.refreshed < 100)
        return sidebar.revision;
    sidebar.refreshed = now;
    const auto dock = portrait_dock();
    auto boxes = ja2_tactical_sidebar_layout(width, height, button_label_widths(), dock.target_in_roster);
    if (!boxes.left.w || !tactical_surface_allowed()) {
        sidebar_clear();
        return sidebar.revision;
    }
    if (gpItemPointer || gfDisableTacticalPanelButtons) disarm_blocked_gear_presses();
    physical_sidebar_drawn = true;
    hide_inventory_duplicates(boxes);
    if (resized) {
        sidebar.press = {};
        sidebar.width = width;
        sidebar.height = height;
    }

    SOLDIERTYPE *actor = active_soldier();
    OBJECTTYPE *weapon = used_weapon(actor);
    SOLDIERTYPE *target = selected_target(actor, weapon);
    const bool can_act = available(actor);
    const bool hud_hover = sidebar.hover_game && gusMouseYPos >= gsVIEWPORT_WINDOW_START_Y &&
        gusMouseYPos < gsVIEWPORT_WINDOW_END_Y && ja2_tactical_hit(&layout, gusMouseXPos, gusMouseYPos) == JA2_TACTICAL_NONE;
    update_aid_hover(actor, !hud_hover);

    INT32 grid = NOWHERE;
    INT16 level = gsInterfaceLevel;
    const bool field_hover = hud_hover && GetMouseMapPos(&grid) && !TileIsOutOfBounds(grid);
    if (!field_hover) {
        grid = actor ? actor->sGridNo : NOWHERE;
        level = actor ? actor->pathing.bLevel : 0;
    }
    level = level != 0;
    sidebar.grid = grid;
    sidebar.level = level;
    if (!TileIsOutOfBounds(grid)) {
        ConvertGridNoToXY(grid, &sidebar.x, &sidebar.y);
        sidebar.terrain = GetTerrainTypeForGrid(grid, level);
        const int light = std::min<int>(SHADE_MIN, std::max<int>(SHADE_MAX, LightTrueLevel(grid, level)));
        sidebar.brightness = 100 - 100 * (light - SHADE_MAX) / (SHADE_MIN - SHADE_MAX);
    }
    sidebar.cover = cover_for(actor, grid, level, sidebar.x, sidebar.y);
    sidebar.routes = field_routes(actor, field_hover, grid, level);

    sidebar.reload = reload_state(actor, weapon);
    sidebar.shot = preview_shot(actor, target, weapon, can_act && boxes.shot_passage.w);
    if (!sidebar.reload.has_action)
        boxes.buttons[JA2_TACTICAL_RELOAD] = {};
    UINT32 enabled = 0, offered = 0;
    const auto set = [&](Ja2TacticalAction action, bool ready) {
        if (can_act && ready)
            enabled |= JA2_TACTICAL_BUTTON(action);
    };
    for (auto action : {JA2_TACTICAL_STAND, JA2_TACTICAL_CROUCH, JA2_TACTICAL_PRONE})
        set(action, can_act && group_can_stance(actor, stances[action - JA2_TACTICAL_STAND]));
    set(JA2_TACTICAL_STEALTH, can_stealth());
    set(JA2_TACTICAL_RELOAD, sidebar.reload.has_action && (sidebar.reload.status == READY || sidebar.reload.can_unjam));
    ja2_tactical_show_targets(&boxes, visible_enemy_count(actor));
    for (auto action : {JA2_TACTICAL_NEXT, JA2_TACTICAL_PREV_ENEMY, JA2_TACTICAL_SELECT_ENEMY})
        set(action, boxes.buttons[action].w != 0);
    set(JA2_TACTICAL_AIM, sidebar.shot.status == READY);
    const Ja2TacticalIdentity current = identity(actor, target, weapon);
    set(JA2_TACTICAL_FIRE, ja2_tactical_fire_ready(&aim, &current, target != nullptr, sidebar.shot.status == READY));

    if (actor && ja2_tactical_aid_has_kit(actor)) {
        for (auto action : {JA2_TACTICAL_AID_SELF, JA2_TACTICAL_AID_ALLY}) {
            SOLDIERTYPE *patient = aid_patient(actor, action);
            if (patient && ja2_hud_log_has_ready_aid(patient->ubID, patient->uiUniqueSoldierIdValue))
                continue;
            if (patient && context_target.actor == actor->ubID && context_target.structure == patient->ubID &&
                (context_target.action == JA2_FIELD_FIRST_AID || context_target.action == JA2_FIELD_AID_ALLY))
                continue;
            if (!ja2_tactical_aid_bleeding(actor, patient))
                continue;
            const auto aid = ja2_tactical_aid(actor, patient, can_act);
            sidebar.aids[action - JA2_TACTICAL_AID_SELF] = aid;
            offered |= JA2_TACTICAL_BUTTON(action);
            set(action, aid.status == JA2_AID_READY);
        }
    }
    if (actor && gsCurInterfacePanel != SM_PANEL && can_change_fire_mode(actor)) {
        offered |= JA2_TACTICAL_BUTTON(JA2_TACTICAL_FIRE_MODE);
        set(JA2_TACTICAL_FIRE_MODE, true);
    }
    if (actor) {
        if (ja2_tactical_consumables(actor).count) {
            offered |= JA2_TACTICAL_BUTTON(JA2_TACTICAL_PERSONAL);
            set(JA2_TACTICAL_PERSONAL, personal_ready(actor));
        }
        for (auto action : {JA2_TACTICAL_DRINK, JA2_TACTICAL_OPTICS, JA2_TACTICAL_BINOCULARS, JA2_TACTICAL_CAMO}) {
            const auto gear = ja2_tactical_equipment(actor, action);
            sidebar.equipment[action - JA2_TACTICAL_DRINK] = gear;
            if (action == JA2_TACTICAL_DRINK && !canteen_shortcut(actor, gear))
                continue;
            if (gear.item || gear.equipped) {
                offered |= JA2_TACTICAL_BUTTON(action);
                set(action, gear.status == JA2_GEAR_READY);
            }
        }
    }
    ja2_tactical_sidebar_extras(&boxes, offered);
    const unsigned crew = gsCurInterfacePanel == TEAM_PANEL ? selectable_crew().count : 0;
    const bool inventory = gsCurInterfacePanel == SM_PANEL;
    const auto &last = boxes.sidebar_extras.w ? boxes.sidebar_extras :
        boxes.sidebar_target.w ? boxes.sidebar_target : boxes.sidebar_weapon;
    const int crew_top = last.y + last.h + 4;
    const auto inside = !inventory && !find_crew_dock({}).left.w
        ? ja2_tactical_crew_layout({0, crew_top, width, std::min(height - crew_top, 93)}, crew, inventory)
        : Ja2TacticalLayout{};
    if (inside.left.w) {
        boxes.roster_gap = inside.left;
        boxes.gear = inside.target;
        for (auto action : {JA2_TACTICAL_PREV_MERC, JA2_TACTICAL_SELECT_MERC, JA2_TACTICAL_NEXT_MERC,
                            JA2_TACTICAL_OPEN_INVENTORY, JA2_TACTICAL_CLOSE_INVENTORY}) {
            boxes.buttons[action] = inside.buttons[action];
            if (inside.buttons[action].w && (action == JA2_TACTICAL_OPEN_INVENTORY
                    ? inventory_allowed(actor) : crew_input_allowed()))
                enabled |= JA2_TACTICAL_BUTTON(action);
        }
    }
    sidebar.boxes = boxes;
    sidebar.enabled = enabled;
    const int stance = actor && actor->ubDesiredHeight != NO_DESIRED_HEIGHT ? actor->ubDesiredHeight :
        actor ? gAnimControl[actor->usAnimState].ubEndHeight : 0;
    const std::array<int, 63> key = {grid, level, sidebar.terrain, sidebar.brightness,
        sidebar.cover.level[0], sidebar.cover.level[1], sidebar.cover.level[2], sidebar.cover.level[3],
        int(soldier_key(actor)), actor ? actor->bActionPoints : 0, stance, stealth_state(actor),
        int(soldier_key(target)), int(aim.step), aim.confirmed, int(aim_target), sidebar.shot.status, sidebar.shot.ap,
        sidebar.shot.passage,
        sidebar.reload.status, sidebar.reload.ap, sidebar.reload.rounds, sidebar.reload.capacity,
        sidebar.reload.offhand_rounds, sidebar.reload.offhand_capacity, int(sidebar.reload.mode),
        sidebar.reload.jam_slot, sidebar.reload.has_action, int(offered), int(enabled),
        actor ? actor->bWeaponMode : 0, int(aid_ally), sidebar.aids[0].status, sidebar.aids[0].ap,
        sidebar.aids[1].status, sidebar.aids[1].ap, turn_based(), group_selection(), weapon != nullptr,
        sidebar.equipment[0].status, sidebar.equipment[1].status, sidebar.equipment[2].status, sidebar.equipment[3].status,
        int(sidebar.equipment[JA2_TACTICAL_OPTICS - JA2_TACTICAL_DRINK].equipped),
        sidebar.equipment[JA2_TACTICAL_OPTICS - JA2_TACTICAL_DRINK].ap,
        int(sidebar.equipment[JA2_TACTICAL_BINOCULARS - JA2_TACTICAL_DRINK].equipped),
        sidebar.equipment[JA2_TACTICAL_BINOCULARS - JA2_TACTICAL_DRINK].ap,
        sidebar.routes.active.status, sidebar.routes.active.ap, sidebar.routes.active.remaining,
        sidebar.routes.noise.minimum, sidebar.routes.noise.maximum,
        sidebar.routes.group.total, sidebar.routes.group.measured, sidebar.routes.group.reachable,
        sidebar.routes.group.minimum_ap, sidebar.routes.group.maximum_ap,
        route_list_available(), route_list.open, dock.target_in_roster, inside.left.y, int(crew), inventory};
    if (resized || key != sidebar.key) {
        sidebar.key = key;
        ++sidebar.revision;
    }
    return sidebar.revision;
}

void sidebar_field(UINT32 surface, SOLDIERTYPE *actor)
{
    auto box = sidebar.boxes.field_details;
    fill(box, 0x0000, surface);
    if (!draw_native_section(box, native_minimap, 4, true, surface))
        draw_native_rim(box, surface);
    box.y += 4;
    text({box.x + 3, box.y + 3, box.w - 6, 12}, field_title, FONT_MCOLOR_LTYELLOW, surface);
    cover_diamond({box.x + 5, box.y + 15, box.w - 10, 34}, sidebar.cover, surface);
    CHAR16 line[96]{};
    if (!TileIsOutOfBounds(sidebar.grid)) {
        swprintf(line, sizeof(line) / sizeof(*line), field_format, sidebar.x, sidebar.y);
        const Ja2TacticalRect coords{box.x + 3, box.y + 50, box.w - 6, 12};
        if (text_width(line) > coords.w - 6)
            swprintf(line, sizeof(line) / sizeof(*line), u"%d, %d", sidebar.x, sidebar.y);
        text(coords, line, FONT_MCOLOR_WHITE, surface);
        const auto *terrain = terrain_caption(sidebar.terrain, sidebar.level);
        wrapped_text({box.x + 3, box.y + 62, box.w - 6, 21}, terrain, FONT_MCOLOR_LTGRAY, surface);
        if (actor && turn_based())
            swprintf(line, sizeof(line) / sizeof(*line), u"%d%% / %d %s", sidebar.brightness, actor->bActionPoints, ap_unit);
        else
            swprintf(line, sizeof(line) / sizeof(*line), light_format, sidebar.brightness);
        text({box.x + 3, box.y + 84, box.w - 6, 11}, line, FONT_MCOLOR_WHITE, surface);
        draw_field_routes({box.x + 4, box.y + 96, box.w - 8, 20}, sidebar.routes, surface);
    }
    for (auto action : {JA2_TACTICAL_STAND, JA2_TACTICAL_CROUCH, JA2_TACTICAL_PRONE}) {
        const auto button = sidebar.boxes.buttons[action];
        const CHAR16 number[] = {static_cast<CHAR16>(u'2' - (action - JA2_TACTICAL_STAND)), 0};
        text({button.x, button.y - 11, button.w, 10}, number, FONT_MCOLOR_WHITE, surface);
        stance_button(action, button, actor, sidebar.enabled & JA2_TACTICAL_BUTTON(action), sidebar.press.held, surface);
    }
    stance_button(JA2_TACTICAL_STEALTH, sidebar.boxes.buttons[JA2_TACTICAL_STEALTH], actor,
        sidebar.enabled & JA2_TACTICAL_BUTTON(JA2_TACTICAL_STEALTH), sidebar.press.held, surface);
}

void split_target_status(Ja2TacticalRect box, SOLDIERTYPE *actor, SOLDIERTYPE *target, Shot shot, UINT32 surface = FRAME_BUFFER)
{
    draw_material(box, true, surface);
    if (!target) {
        wrapped_text(box, status_text[shot.status], FONT_MCOLOR_WHITE, surface);
        return;
    }

    const int top_height = box.h / 2;
    text({box.x, box.y, box.w, top_height}, target->GetName(), FONT_MCOLOR_WHITE, surface);

    CHAR16 step[32]{}, cost[64]{};
    const auto *state = status_text[shot.status != READY ? shot.status : CONFIRM_AIM];
    if (shot.status == READY && aim.confirmed) {
        const int level = shown_step(actor, target);
        swprintf(step, sizeof(step) / sizeof(*step), u"%s %d", status_text[AIM_LEVEL], level);
        state = step;
        if (turn_based()) {
            swprintf(cost, sizeof(cost) / sizeof(*cost), ap_format, step, shot.ap);
            if (StringPixLength(cost, TINYFONT1) > box.w - 6) {
                swprintf(step, sizeof(step) / sizeof(*step), u"%d", level);
                swprintf(cost, sizeof(cost) / sizeof(*cost), ap_format, step, shot.ap);
            }
            state = cost;
        }
    } else if (shot.status == READY && StringPixLength(const_cast<CHAR16 *>(state), TINYFONT1) > box.w - 6) {
        state = action_text[JA2_TACTICAL_AIM];
    }
    text({box.x, box.y + top_height, box.w, box.h - top_height}, state,
        aim.confirmed ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE, surface);
}

void draw_shot_passage(Ja2TacticalRect box, Shot shot, UINT32 surface = FRAME_BUFFER)
{
    if (!box.w || shot.passage < 0)
        return;
    const int tier = ja2_hud_ballistic_cover_tier(shot.passage);
    UINT8 color = FONT_MCOLOR_WHITE;
    switch (tier) {
    case JA2_HUD_BALLISTIC_OPEN:
        color = FONT_MCOLOR_LTGREEN;
        break;
    case JA2_HUD_BALLISTIC_LIGHT:
        color = FONT_MCOLOR_LTYELLOW;
        break;
    case JA2_HUD_BALLISTIC_MEDIUM:
        color = FONT_ORANGE;
        break;
    case JA2_HUD_BALLISTIC_HEAVY:
        color = FONT_MCOLOR_LTRED;
        break;
    default:
        break;
    }
    CHAR16 pct[32]{};
    swprintf(pct, sizeof(pct) / sizeof(*pct), passage_format, shot.passage);
    CHAR16 full[48]{};
    const CHAR16 *shown = pct;
    if (tier >= 0 && tier < 4) {
        swprintf(full, sizeof(full) / sizeof(*full), u"%s - %s", pct, ballistic_tier_labels[tier]);
        if (text_width(full) <= box.w - 4)
            shown = full;
    }
    draw_material(box, true, surface);
    text(box, shown, color, surface);
}

Ja2TacticalRect draw_magazine(Ja2TacticalRect box, Ja2TacticalRect status, const Reload &reload,
                              bool has_weapon, UINT32 surface = FRAME_BUFFER)
{
    if (!has_weapon) {
        if (box.w && status.w && box.y == status.y && box.h == status.h)
            status.w = box.x + box.w - status.x;
        return status;
    }

    CHAR16 count[32]{}, primary[16]{}, offhand[16]{};
    const bool paired = reload.offhand_capacity > 0;
    swprintf(primary, sizeof(primary) / sizeof(*primary), u"%d/%d", reload.rounds, reload.capacity);
    if (paired) {
        swprintf(offhand, sizeof(offhand) / sizeof(*offhand), u"%d/%d", reload.offhand_rounds, reload.offhand_capacity);
        swprintf(count, sizeof(count) / sizeof(*count), u"%s | %s", primary, offhand);
    }
    const CHAR16 *label = paired ? count : primary;
    constexpr int min_status_width = 32;
    if (paired && status.y == box.y && text_width(label) + 6 + min_status_width > status.w + box.w)
        swprintf(count, sizeof(count) / sizeof(*count), u"%d|%d", reload.rounds, reload.offhand_rounds);
    const int count_width = text_width(label);
    ja2_tactical_fit_magazine(&status, &box, count_width);
    draw_material(box, true, surface);
    const int half = box.h / 2;
    if (paired && count_width > box.w - 6) {
        if (half >= GetFontHeight(TINYFONT1)) {
            text({box.x, box.y, box.w, half}, primary, FONT_MCOLOR_WHITE, surface);
            text({box.x, box.y + half, box.w, box.h - half}, offhand, FONT_MCOLOR_WHITE, surface);
        } else {
            text(box, reload.mode == ReloadMode::offhand ? offhand : primary, FONT_MCOLOR_WHITE, surface);
        }
    } else if (count_width > box.w - 6 && half >= GetFontHeight(TINYFONT1)) {
        CHAR16 capacity[24]{};
        swprintf(count, sizeof(count) / sizeof(*count), u"%d/", reload.rounds);
        swprintf(capacity, sizeof(capacity) / sizeof(*capacity), u"%d", reload.capacity);
        text({box.x, box.y, box.w, half}, count, FONT_MCOLOR_WHITE, surface);
        text({box.x, box.y + half, box.w, box.h - half}, capacity, FONT_MCOLOR_WHITE, surface);
    } else {
        text(box, label, FONT_MCOLOR_WHITE, surface);
    }
    return status;
}

void sidebar_status(UINT32 surface, SOLDIERTYPE *actor, SOLDIERTYPE *target, OBJECTTYPE *weapon)
{
    const auto &boxes = sidebar.boxes;
    const auto status = draw_magazine(boxes.magazine, boxes.reload_status, sidebar.reload, weapon != nullptr, surface);
    draw_material(status, true, surface);
    CHAR16 line[96]{};
    if (sidebar.reload.status != READY && !(sidebar.reload.can_unjam && turn_based()))
        text(status, reload_label(sidebar.reload.status, status.w - 6), FONT_MCOLOR_LTGRAY, surface);
    else if (turn_based()) {
        swprintf(line, sizeof(line) / sizeof(*line), u"%d %s", sidebar.reload.ap, ap_unit);
        text(status, line, FONT_MCOLOR_WHITE, surface);
    } else if (actor) {
        text(status, actor->GetName(), FONT_MCOLOR_WHITE, surface);
    }
    if (boxes.sidebar_target.w) {
        auto target_box = boxes.target;
        if (sidebar.shot.passage < 0)
            target_box.h += boxes.shot_passage.h;
        split_target_status(target_box, actor, target, sidebar.shot, surface);
        draw_shot_passage(boxes.shot_passage, sidebar.shot, surface);
    }
}

void draw_portrait_dock()
{
    portrait_layout = portrait_dock();
    if (!portrait_layout.target_in_roster)
        return;
    auto *actor = active_soldier();
    auto *weapon = used_weapon(actor);
    auto *target = selected_target(actor, weapon);
    const bool ready = available(actor);
    const auto shot = preview_shot(actor, target, weapon, ready);
    const auto subject = identity(actor, target, weapon);
    const auto count = visible_enemy_count(actor);
    ja2_tactical_show_targets(&portrait_layout, count);
    if (!count) {
        portrait_layout = {};
        return;
    }
    SaveFontSettings();
    split_target_status(portrait_layout.target, actor, target, shot);
    draw_shot_passage(portrait_layout.shot_passage, shot);
    for (auto action : {JA2_TACTICAL_NEXT, JA2_TACTICAL_PREV_ENEMY, JA2_TACTICAL_SELECT_ENEMY})
        action_button_at(portrait_layout.buttons[action], action, ready, nullptr, nullptr, portrait_press.held, FRAME_BUFFER);
    action_button_at(portrait_layout.buttons[JA2_TACTICAL_AIM], JA2_TACTICAL_AIM,
        ready && shot.status == READY, nullptr, nullptr, portrait_press.held, FRAME_BUFFER);
    action_button_at(portrait_layout.buttons[JA2_TACTICAL_FIRE], JA2_TACTICAL_FIRE,
        ready && ja2_tactical_fire_ready(&aim, &subject, target != nullptr, shot.status == READY),
        nullptr, nullptr, portrait_press.held, FRAME_BUFFER);
    RestoreFontSettings();
}

Ja2TacticalRect inventory_gap_on_screen()
{
    const int inset = 12;
    const int height = SCREEN_HEIGHT - INV_INTERFACE_START_Y - 2 * inset;
    int last_pocket = INTERFACE_START_X;
    for (unsigned slot = 0; slot < NUM_INV_SLOTS; ++slot) {
        INT16 x, y, width, slot_height;
        GetSlotInvXY(slot, &x, &y);
        GetSlotInvHeightWidth(slot, &width, &slot_height);
        if (width > 0 && x >= INTERFACE_START_X && y >= INV_INTERFACE_START_Y)
            last_pocket = std::max(last_pocket, int(x) + width);
    }
    const int x = last_pocket + 4;
    const int width = SM_DONE_X - x - 5;
    const Ja2TacticalRect candidate{x - INTERFACE_START_X, inset, width, height};
    static UINT32 previous_panel = 0;
    static Ja2TacticalRect previous{};
    static Ja2TacticalRect free_space{};
    if (previous_panel != guiSMPanel || previous.x != candidate.x ||
        previous.w != candidate.w || previous.h != candidate.h) {
        previous_panel = guiSMPanel;
        previous = candidate;
        free_space = {};
        HVOBJECT image = nullptr;
        std::array<bool, 1024> occupied{};
        if (last_pocket <= INTERFACE_START_X || width < 96 || height < 54 || width > int(occupied.size()))
            return {};
        const auto *pixels = hud_frame_pixels(guiSMPanel, UsingNewInventorySystem(), candidate, image);
        if (!pixels)
            return {};
        ja2_etrle_walk(pixels, candidate.y, candidate.x, width, height, [&](int, int column, int index) {
            occupied[column] |= image->p16BPPPalette[index] != 0;
        });
        for (int first = 0; first < width;) {
            int end = first;
            while (end < width && !occupied[end])
                ++end;
            if (end - first > free_space.w)
                free_space = {candidate.x + first, inset, end - first, height};
            first = end + 1;
        }
    }
    if (free_space.w)
        return {INTERFACE_START_X + free_space.x, INV_INTERFACE_START_Y + free_space.y, free_space.w, free_space.h};
    return {};
}

Ja2TacticalLayout find_crew_dock(const Ja2TacticalLayout &occupied)
{
    if (gsCurInterfacePanel == SM_PANEL)
        return {};
    const unsigned count = selectable_crew().count;
    auto gap = team_gap_on_screen();
    if (gap.w) {
        if (occupied.roster_gap.w) {
            const int taken = occupied.roster_gap.x + occupied.roster_gap.w + 4 - gap.x;
            gap.x += taken;
            gap.w -= taken;
        }
        const auto crew = ja2_tactical_crew_layout(gap, count, false);
        if (crew.left.w)
            return crew;
    }

    const auto wings = panel_wings();
    const bool right_target = physical_sidebar_drawn && portrait_dock().target_in_roster &&
        visible_enemy_count(active_soldier());
    for (unsigned side = 0; side < wings.size(); ++side) {
        if (side == 1 && right_target)
            continue;
        auto wing = wings[side];
        const auto panel = side ? occupied.right : occupied.left;
        if (panel.w && panel.y + panel.h > wing.y && panel.y < wing.y + wing.h) {
            if (side) {
                wing.w = std::min(wing.w, panel.x - wing.x);
            } else {
                const int start = std::max(wing.x, panel.x + panel.w);
                wing.w -= start - wing.x;
                wing.x = start;
            }
        }
        if (side && ja2_hud_log_layout(SCREEN_WIDTH, SCREEN_HEIGHT, wing.y,
                occupied.right, occupied.target_in_roster).panel.w)
            continue;
        if (!side && occupied.field.w && occupied.field.y + occupied.field.h > wing.y) {
            const int start = std::max(wing.x, occupied.field.x + occupied.field.w);
            wing.w -= start - wing.x;
            wing.x = start;
        }
        const auto crew = ja2_tactical_crew_layout({wing.x + 4, wing.y + 4, wing.w - 8, wing.h - 8},
                                                    count, false);
        if (crew.left.w)
            return crew;
    }
    return {};
}

void draw_crew_dock()
{
    crew_layout = tactical_surface_allowed() ? find_crew_dock(layout) : Ja2TacticalLayout{};
    if (!crew_layout.left.w)
        return;
    SaveFontSettings();
    body(crew_layout.left);
    auto *actor = active_soldier();
    if (actor)
        text(crew_layout.target, actor->GetName(), FONT_MCOLOR_LTYELLOW);
    const bool ready = crew_input_allowed();
    for (auto action : {JA2_TACTICAL_PREV_MERC, JA2_TACTICAL_NEXT_MERC, JA2_TACTICAL_SELECT_MERC,
                        JA2_TACTICAL_OPEN_INVENTORY, JA2_TACTICAL_CLOSE_INVENTORY}) {
        action_button_at(crew_layout.buttons[action], action,
            action == JA2_TACTICAL_OPEN_INVENTORY ? inventory_allowed(actor) : ready,
            nullptr, nullptr, crew_press.held, FRAME_BUFFER);
    }
    RestoreFontSettings();
}

bool crew_dock_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    const auto hit = allowed && tactical_surface_allowed()
        ? ja2_tactical_hit(&crew_layout, x, y) : JA2_TACTICAL_NONE;
    if (hit == JA2_TACTICAL_NONE && !crew_press.captured)
        return false;
    if (phase == JA2_TACTICAL_DOWN && hit != JA2_TACTICAL_NONE && !crew_press.captured)
        crew_subject = gusSelectedSoldier;
    const auto event = ja2_tactical_press(&crew_press, phase, hit, device);
    if (event.action > JA2_TACTICAL_NONE && event.action < JA2_TACTICAL_ACTIONS && crew_subject == gusSelectedSoldier)
        dispatch(event.action);
    return event.consumed;
}

bool portrait_dock_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    const auto hit = allowed && physical_sidebar_drawn && tactical_surface_allowed() ?
        ja2_tactical_hit(&portrait_layout, x, y) : JA2_TACTICAL_NONE;
    if (hit == JA2_TACTICAL_NONE && !portrait_press.captured)
        return false;
    if (phase == JA2_TACTICAL_DOWN && !portrait_press.captured)
        portrait_enemy_press = offered_enemy_action(hit, active_soldier());
    const auto event = ja2_tactical_press(&portrait_press, phase, hit, device);
    if (enemy_action(event.action) && portrait_enemy_press == offered_enemy_action(event.action, active_soldier()))
        dispatch(event.action, true);
    return event.consumed;
}

bool is_valid_pointer_device(uintptr_t device)
{
    return device >= static_cast<uintptr_t>(JA2_TACTICAL_TOUCH_POINTER) &&
           device <= static_cast<uintptr_t>(JA2_TACTICAL_POINTER_DEVICE_COUNT);
}

struct AbandonedSlot {
    bool active = false;
    bool release_only = false;
};
std::array<AbandonedSlot, JA2_TACTICAL_POINTER_DEVICE_COUNT> modal_abandoned_devices{};

void record_abandoned_device(uintptr_t device, bool release_only = false)
{
    if (!is_valid_pointer_device(device))
        return;
    AbandonedSlot &slot = modal_abandoned_devices[static_cast<size_t>(device) - 1];
    if (slot.active) {
        if (!release_only)
            slot.release_only = false;
        return;
    }
    slot.active = true;
    slot.release_only = release_only;
}

void mark_abandoned_devices_release_only()
{
    for (AbandonedSlot &slot : modal_abandoned_devices) {
        if (slot.active)
            slot.release_only = true;
    }
}

bool consume_abandoned_device(Ja2TacticalPointer phase, uintptr_t device)
{
    if (!is_valid_pointer_device(device))
        return false;
    AbandonedSlot &slot = modal_abandoned_devices[static_cast<size_t>(device) - 1];
    if (!slot.active)
        return false;
    if (phase == JA2_TACTICAL_MOVE)
        return !slot.release_only;
    slot = {};
    return phase != JA2_TACTICAL_DOWN;
}

void cancel_pointer_state(bool cancel_sidebar = false)
{
    ja2_tactical_cancel_lock_pointer();
    close_commands();
    close_compact_personal();
    command_press = {};
    command_look = {};
    close_route_list();
    if (cancel_sidebar || !route_list.side_pressed) {
        route_list.press = {};
        if (cancel_sidebar)
            route_list.side_pressed = false;
    }
    route_list.hover[0] = false;
    press = {};
    crew_press = {};
    portrait_press = {};
    aid_press = {};
    personal_press = {};
    field_press = {};
    touch_field_press = {};
    context_press = {};
    context_preferred = {};
    hide_context_control();
    field_pressed = {};
    clear_field_chip();
    ja2_hud_log_cancel_pointer();
    reload_press = {};
    enemy_press = {};
    equipment_press = {};
    pending_touch_field = {};
    pending_context = false;
    context_pressed = {};
    context_pressed_device = 0;
    has_context_pressed_device = false;
}

void abandon_modal_captures()
{
    uintptr_t captured_device = 0;
    if (ja2_tactical_lock_pointer_captured_device(&captured_device))
        record_abandoned_device(captured_device);
    if (ja2_hud_log_pointer_captured_device(&captured_device))
        record_abandoned_device(captured_device);
    if (ja2_hud_log_side_pointer_captured_device(&captured_device))
        record_abandoned_device(captured_device);
    if (ja2_strategy_field_pointer_captured_device(&captured_device))
        record_abandoned_device(captured_device);
    if (ja2_strategy_touch_pointer_captured_device(&captured_device))
        record_abandoned_device(captured_device);
    for (const Ja2TacticalPress *p : {&compact_personal_press, &command_press, &context_press,
                                      &crew_press, &portrait_press, &touch_field_press,
                                      &field_press, &press})
        if (p->captured)
            record_abandoned_device(p->device);
    if (route_list.press.captured)
        record_abandoned_device(route_list.press.device);
    if (sidebar.press.captured)
        record_abandoned_device(sidebar.press.device);
    ja2_tactical_sidebar_cancel_pointer();
    ja2_hud_log_side_cancel_pointer();
    ja2_strategy_field_cancel_pointer();
    ja2_strategy_touch_cancel_pointer();
    cancel_pointer_state(true);
}

} // namespace

bool ja2_tactical_modal_popup_open() { return modal_inventory_popup(); }

bool ja2_tactical_modal_abandon_pointer(Ja2TacticalPointer phase, Ja2TacticalPointerDevice device)
{
    const uintptr_t device_id = static_cast<uintptr_t>(device);
    if (!is_valid_pointer_device(device_id))
        return false;
    abandon_modal_captures();
    return consume_abandoned_device(phase, device_id);
}

bool ja2_tactical_consume_abandoned_pointer(Ja2TacticalPointer phase, Ja2TacticalPointerDevice device)
{
    const uintptr_t device_id = static_cast<uintptr_t>(device);
    if (!is_valid_pointer_device(device_id))
        return false;
    return consume_abandoned_device(phase, device_id);
}

void ja2_tactical_modal_popup_opened()
{
    abandon_modal_captures();
}

void ja2_tactical_modal_popup_closed()
{
    if (!modal_inventory_popup())
        mark_abandoned_devices_release_only();
}

void ja2_tactical_cancel_reload_for(unsigned soldier_instance)
{
    if (reload_press.soldier == soldier_instance)
        reload_press = {};
    if (sidebar.reload_pressed.soldier == soldier_instance)
        sidebar.reload_pressed = {};
}

void ja2_tactical_focus_soldier(unsigned id, unsigned instance)
{
    if (!instance || id >= TOTAL_SOLDIERS || !crew_input_allowed())
        return;
    const auto *soldier = MercPtrs[id];
    if (!soldier || soldier->uiUniqueSoldierIdValue != instance ||
        !soldier->bActive || !soldier->bInSector || soldier->bTeam != gbPlayerNum ||
        !soldier->stats.bLife || soldier->bVisible == -1 ||
        (soldier->flags.uiStatusFlags & (SOLDIER_DEAD | SOLDIER_OFF_MAP)) ||
        TileIsOutOfBounds(soldier->sGridNo))
        return;
    if (controllable(soldier))
        SelectSoldier(id, FALSE, FALSE);
    LocateSoldier(id, 10);
}

Ja2TacticalLogAid ja2_tactical_log_aid(unsigned id, unsigned instance)
{
    if (!instance || id >= TOTAL_SOLDIERS || !tactical_surface_allowed())
        return {};
    auto *actor = active_soldier();
    auto *patient = MercPtrs[id];
    if (!patient || patient->uiUniqueSoldierIdValue != instance || patient->bVisible == -1 ||
        !ja2_tactical_aid_bleeding(actor, patient) || !ja2_tactical_aid_has_kit(actor))
        return {};
    const auto aid = ja2_tactical_aid(actor, patient, crew_input_allowed() && available(actor));
    const bool ready = aid.status == JA2_AID_READY;
    const bool approach = aid.status == JA2_AID_TOO_FAR && ja2_tactical_aid_route_candidate(actor, patient);
    return {actor->uiUniqueSoldierIdValue, ready && turn_based() ? aid.ap : 0,
        ready ? nullptr : aid_text[aid.status], approach};
}

bool ja2_tactical_start_log_aid(unsigned id, unsigned instance, const Ja2TacticalLogAid &shown)
{
    if (!shown.ready() || !(ja2_tactical_log_aid(id, instance) == shown) ||
        !ja2_tactical_start_aid(active_soldier(), MercPtrs[id]))
        return false;
    ja2_tactical_consume_fire(&aim);
    return true;
}

TacticalAidRoute ja2_tactical_quote_log_aid(unsigned id, unsigned instance)
{
    if (!ja2_tactical_log_aid(id, instance).approach)
        return {};
    return ja2_tactical_aid_route(active_soldier(), MercPtrs[id], true);
}

bool ja2_tactical_confirm_log_aid(const TacticalAidRoute &route)
{
    if (route.status != JA2_AID_READY || !(ja2_tactical_quote_log_aid(route.patient, route.patient_instance) == route) ||
        !ja2_tactical_aid_route_start(active_soldier(), route))
        return false;
    ja2_tactical_consume_fire(&aim);
    return true;
}

int ja2_tactical_actions_popup_bottom(int x, int width, int bottom)
{
    const auto current = active_layout();
    return ja2_tactical_popup_bottom(&current, x, width, bottom);
}

bool ja2_tactical_hud_skin_ready()
{
    return native_hud_loaded;
}

void ja2_tactical_hud_team_art(const char *path, uint32_t sprite, uint32_t backing)
{
    load_team_art(path, sprite, backing);
}

uint16_t ja2_tactical_hud_team_color()
{
    return team_material_color;
}

uint16_t ja2_tactical_hud_map_color()
{
    return map_material_color;
}

void ja2_tactical_hud_map_theme(uint32_t sprite)
{
    map_material = {};
    auto &sample = map_material;
    sample_from(sample, sprite, 0, 6, 4, 30, 12);
    const Ja2HudArtSurface patch{&sample.pixels[0][0], 112,
        static_cast<unsigned>(sample.width), static_cast<unsigned>(sample.height)};
    const UINT16 material = ja2_hud_art_material_color(&patch);
    if (map_material_color == material)
        return;
    map_material_color = material;
    if (map_material_surface)
        DeleteVideoSurfaceFromIndex(map_material_surface);
    map_material_surface = 0;
    try {
        load_native_hud();
        theme_buttons(strategic_button, material);
        map_material_surface = themed_background(material);
    } catch (const std::exception &) {
        // The active campaign can omit the shared popup art.
    }
}

void ja2_tactical_hud_panel(uint32_t surface, Ja2TacticalRect box)
{
    draw_material(box, false, surface);
    if (!draw_native_section(box, active_pocket_rim(), JA2_HUD_PANEL_RIM, true, surface))
        draw_native_rim(box, surface);
}

bool ja2_tactical_hud_panel_rim(uint16_t *pixels, std::size_t stride, Ja2TacticalRect box)
{
    load_native_hud();
    const auto &rim = active_pocket_rim();
    if (!rim.width || !rim.height)
        return false;
    draw_piece(pixels, stride, box, rim, JA2_HUD_PANEL_RIM, false, true);
    return true;
}

void ja2_tactical_hud_side_backing(const Ja2HudArtSurface &target)
{
    load_native_hud();
    const UINT32 background = current_hud_backing();
    UINT32 pitch = 0;
    if (background) {
        if (auto *pixels = LockVideoSurface(background, &pitch)) {
            const Ja2HudArtSurface source{reinterpret_cast<UINT16 *>(pixels), pitch / sizeof(UINT16),
                                           background_width, background_height};
            ja2_hud_art_shaded_backing(&source, &target);
            UnLockVideoSurface(background);
            return;
        }
    }
    auto &material = guiCurrentScreen == MAP_SCREEN ? map_material :
        gsCurInterfacePanel == SM_PANEL ? inventory_material : team_material;
    const Ja2HudArtSurface source{&material.pixels[0][0], 112,
        static_cast<unsigned>(material.width), static_cast<unsigned>(material.height)};
    ja2_hud_art_shaded_backing(&source, &target);
}

bool ja2_tactical_hud_button(uint32_t surface, Ja2TacticalRect box, bool pressed, bool use_map_theme)
{
    if (draw_native_button(box, pressed, true, surface, use_map_theme))
        return true;
    draw_material(box, pressed, surface);
    return false;
}

unsigned ja2_tactical_sidebar_update(int width, int height)
{
    return sample_sidebar(width, height);
}

int ja2_tactical_sidebar_height(int width)
{
    return ja2_tactical_sidebar_min_height(width, button_label_widths(), portrait_dock().target_in_roster);
}

bool ja2_tactical_sidebar_render(uint32_t surface)
{
    route_list.toggle[true] = {};
    if (!sidebar.boxes.left.w)
        return false;
    SOLDIERTYPE *actor = active_soldier();
    OBJECTTYPE *weapon = used_weapon(actor);
    SOLDIERTYPE *target = selected_target(actor, weapon);
    SaveFontSettings();
    UINT32 pitch = 0;
    if (auto *pixels = LockVideoSurface(surface, &pitch)) {
        const auto &box = sidebar.boxes.left;
        const Ja2HudArtSurface backing{reinterpret_cast<UINT16 *>(pixels), pitch / sizeof(UINT16),
                                        static_cast<unsigned>(box.w), static_cast<unsigned>(box.h)};
        for (int y = 0; y < box.h; ++y)
            std::fill_n(backing.pixels + y * backing.stride, box.w, 0x1082);
        ja2_tactical_hud_side_backing(backing);
        UnLockVideoSurface(surface);
    }
    ja2_tactical_hud_panel(surface, sidebar.boxes.sidebar_weapon);
    if (sidebar.boxes.sidebar_target.w)
        ja2_tactical_hud_panel(surface, sidebar.boxes.sidebar_target);
    if (sidebar.boxes.sidebar_extras.w)
        ja2_tactical_hud_panel(surface, sidebar.boxes.sidebar_extras);
    if (sidebar.boxes.roster_gap.w) {
        ja2_tactical_hud_panel(surface, sidebar.boxes.roster_gap);
        if (actor)
            text(sidebar.boxes.gear, actor->GetName(), FONT_MCOLOR_LTYELLOW, surface);
    }
    sidebar_field(surface, actor);
    sidebar_status(surface, actor, target, weapon);
    for (int i = JA2_TACTICAL_RELOAD; i < JA2_TACTICAL_ACTIONS; ++i) {
        const auto action = static_cast<Ja2TacticalAction>(i);
        const auto box = sidebar.boxes.buttons[action];
        if (!box.w)
            continue;
        const CHAR16 *caption = nullptr, *status = nullptr;
        CHAR16 value[32]{};
        if (action == JA2_TACTICAL_RELOAD)
            caption = reload_caption(sidebar.reload);
        else if (action == JA2_TACTICAL_PERSONAL)
            caption = ja2_tactical_consumable_label(TacticalConsumableLabel::Menu);
        else if (action == JA2_TACTICAL_FIRE_MODE && actor && actor->bWeaponMode < NUM_WEAPON_MODES)
            status = fire_mode_text[actor->bWeaponMode];
        else if (aid_action(action)) {
            const auto aid = sidebar.aids[action - JA2_TACTICAL_AID_SELF];
            if (aid.status == JA2_AID_READY && turn_based()) {
                swprintf(value, sizeof(value) / sizeof(*value), u"%d %s", aid.ap, ap_unit);
                status = value;
            } else if (aid.status != JA2_AID_READY) {
                status = aid_text[aid.status];
            }
        } else if (action >= JA2_TACTICAL_DRINK && action <= JA2_TACTICAL_CAMO) {
            const auto gear = sidebar.equipment[action - JA2_TACTICAL_DRINK];
            if (gear.status != JA2_GEAR_READY)
                status = gear_text[gear.status];
            else if (action == JA2_TACTICAL_CAMO && gear.item)
                status = ShortItemNames[gear.item][0] ? ShortItemNames[gear.item] : Item[gear.item].szItemName;
            else if (captured_equipment_action(action) && gear.equipped)
                status = ShortItemNames[gear.equipped][0] ? ShortItemNames[gear.equipped] : equipped_text;
            else if (captured_equipment_action(action) && turn_based() && gear.ap) {
                swprintf(value, sizeof(value) / sizeof(*value), u"%d %s", gear.ap, ap_unit);
                status = value;
            }
        }
        action_button_at(box, action, sidebar.enabled & JA2_TACTICAL_BUTTON(action), status,
            caption, sidebar.press.held, surface);
    }
    RestoreFontSettings();
    return true;
}

bool ja2_tactical_sidebar_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed, bool over_game)
{
    sidebar_cursor(over_game);
    const uintptr_t device_id = static_cast<uintptr_t>(device);
    if (!is_valid_pointer_device(device_id))
        return false;
    if (modal_inventory_popup()) {
        abandon_modal_captures();
        return consume_abandoned_device(phase, device_id);
    }
    if (consume_abandoned_device(phase, device_id))
        return true;
    if (route_list_pointer(phase, x, y, device_id, allowed, true)) {
        ++sidebar.revision;
        sidebar.refreshed = 0;
        return true;
    }
    if (!sidebar.boxes.left.w && !sidebar.press.captured)
        return false;
    const bool gear_blocked = gpItemPointer != nullptr || gfDisableTacticalPanelButtons;
    if (gear_blocked)
        disarm_blocked_gear_presses();
    auto hit = allowed && tactical_surface_allowed() ? ja2_tactical_hit(&sidebar.boxes, x, y) : JA2_TACTICAL_NONE;
    if (gear_blocked && gear_or_personal_action(hit))
        hit = JA2_TACTICAL_BACKGROUND;
    const auto held = sidebar.press.held;
    if (phase == JA2_TACTICAL_DOWN && !sidebar.press.captured) {
        SOLDIERTYPE *actor = active_soldier();
        OBJECTTYPE *weapon = used_weapon(actor);
        const bool enabled = hit > JA2_TACTICAL_NONE && hit < JA2_TACTICAL_ACTIONS &&
            (sidebar.enabled & JA2_TACTICAL_BUTTON(hit)) &&
            ((hit == JA2_TACTICAL_NEXT_MERC || hit >= JA2_TACTICAL_PREV_MERC) ? crew_input_allowed() : available(actor));
        if (hit > JA2_TACTICAL_NONE && hit < JA2_TACTICAL_ACTIONS && !enabled)
            hit = JA2_TACTICAL_BACKGROUND;
        sidebar.actor = enabled ? soldier_key(actor) + 1 : 0;
        if (hit == JA2_TACTICAL_RELOAD)
            sidebar.reload_pressed = enabled ? current_reload_press(actor, weapon) : ReloadPress{};
        sidebar.enemy_pressed = enabled ? offered_enemy_action(hit, actor) : EnemyPress{};
        sidebar.equipment_pressed = enabled ? offered_equipment_action(hit, actor) : EquipmentPress{};
        const SOLDIERTYPE *patient = aid_action(hit) ? aid_patient(actor, hit) : nullptr;
        sidebar.aid_target = {actor ? unsigned(actor->ubID) : NOBODY, patient ? unsigned(patient->ubID) : NOBODY, actor ? unsigned(actor->uiUniqueSoldierIdValue) : 0, patient ? unsigned(patient->uiUniqueSoldierIdValue) : 0, device_id, enabled && aid_action(hit)};
    }
    const auto event = ja2_tactical_press(&sidebar.press, phase, hit, device_id);
    if (held != sidebar.press.held)
        ++sidebar.revision;
    if (event.action > JA2_TACTICAL_NONE && event.action < JA2_TACTICAL_ACTIONS && sidebar.actor) {
        SOLDIERTYPE *actor = active_soldier();
        OBJECTTYPE *weapon = used_weapon(actor);
        const auto action = event.action;
        if (soldier_key(actor) + 1 == sidebar.actor &&
            (action != JA2_TACTICAL_RELOAD || sidebar.reload_pressed == current_reload_press(actor, weapon)) &&
            (!enemy_action(action) || sidebar.enemy_pressed == offered_enemy_action(action, actor)) &&
            (!captured_equipment_action(action) || sidebar.equipment_pressed == offered_equipment_action(action, actor))) {
            dispatch(action, true, sidebar.aid_target);
        }
        sidebar.refreshed = 0;
    }
    if (!sidebar.press.captured) {
        sidebar.actor = 0;
        sidebar.reload_pressed = {};
        sidebar.enemy_pressed = {};
        sidebar.equipment_pressed = {};
        sidebar.aid_target = {};
    }
    return event.consumed;
}

void ja2_tactical_sidebar_hide()
{
    const bool shown = sidebar.boxes.left.w;
    sidebar_clear();
    if (shown && !drawn) {
        aim = {};
        aim_target = NOBODY;
    }
}

void ja2_tactical_sidebar_cancel_pointer()
{
    if (sidebar.press.captured || sidebar.press.held != JA2_TACTICAL_NONE ||
        (route_list.side_pressed && (route_list.press.captured || route_list.press.held != JA2_TACTICAL_NONE)))
        ++sidebar.revision;
    sidebar.press = {};
    sidebar.actor = 0;
    sidebar.reload_pressed = {};
    sidebar.enemy_pressed = {};
    sidebar.equipment_pressed = {};
    sidebar.aid_target = {};
    route_list.hover[true] = false;
    if (route_list.side_pressed) {
        route_list.press = {};
        route_list.side_pressed = false;
    }
}

bool ja2_tactical_command_sidebar_pointer(Ja2TacticalPointer phase, Ja2TacticalPointerDevice device)
{
    const uintptr_t device_id = static_cast<uintptr_t>(device);
    if (!is_valid_pointer_device(device_id))
        return false;
    if (modal_inventory_popup()) {
        abandon_modal_captures();
        return consume_abandoned_device(phase, device_id);
    }
    if (consume_abandoned_device(phase, device_id))
        return true;
    if (compact_personal.gear.w) {
        if (!compact_personal_ready(active_soldier())) {
            const bool had_capture = compact_personal_press.captured &&
                compact_personal_press.device == device_id && phase != JA2_TACTICAL_DOWN;
            if (compact_personal_press.captured &&
                (compact_personal_press.device != device_id || phase == JA2_TACTICAL_MOVE))
                record_abandoned_device(compact_personal_press.device, true);
            close_compact_personal();
            if (had_capture)
                return true;
            if (gpItemPointer || gfDisableTacticalPanelButtons)
                return false;
            return phase == JA2_TACTICAL_DOWN;
        }
        if (phase == JA2_TACTICAL_DOWN && !compact_personal_press.captured) {
            close_compact_personal();
            return true;
        }
        if (compact_personal_press.captured && compact_personal_press.device == device_id) {
            if (phase == JA2_TACTICAL_UP) {
                compact_personal_press = {};
            } else if (phase == JA2_TACTICAL_MOVE) {
                compact_personal_press.held = JA2_TACTICAL_NONE;
            }
            return true;
        }
        return phase == JA2_TACTICAL_DOWN;
    }
    if (!commands_open)
        return false;
    if (phase == JA2_TACTICAL_DOWN && !command_press.captured) {
        close_commands();
        return true;
    }
    if (command_press.captured && command_press.device == device_id) {
        if (phase == JA2_TACTICAL_UP) {
            command_press = {};
        } else if (phase == JA2_TACTICAL_MOVE) {
            command_press.held = JA2_TACTICAL_NONE;
        }
        return true;
    }
    return phase == JA2_TACTICAL_DOWN;
}

bool ja2_tactical_actions_pointer(Ja2TacticalPointer phase, int x, int y, Ja2TacticalPointerDevice device, bool allowed)
{
    const uintptr_t device_id = static_cast<uintptr_t>(device);
    if (!is_valid_pointer_device(device_id))
        return false;
    if (modal_inventory_popup()) {
        abandon_modal_captures();
        return consume_abandoned_device(phase, device_id);
    }
    if (consume_abandoned_device(phase, device_id))
        return true;
    if (ja2_tactical_lock_pointer(phase, x, y, device, allowed))
        return true;

    if (compact_personal.gear.w) {
        auto *actor = active_soldier();
        if (!compact_personal_ready(actor)) {
            const bool had_capture = compact_personal_press.captured &&
                compact_personal_press.device == device_id && phase != JA2_TACTICAL_DOWN;
            if (compact_personal_press.captured &&
                (compact_personal_press.device != device_id || phase == JA2_TACTICAL_MOVE))
                record_abandoned_device(compact_personal_press.device, true);
            close_compact_personal();
            if (had_capture || (allowed && phase != JA2_TACTICAL_UP && !gpItemPointer && !gfDisableTacticalPanelButtons))
                return true;
        } else {
            const auto hit = allowed ? ja2_tactical_hit(&compact_personal, x, y) : JA2_TACTICAL_NONE;
            if (allowed && phase == JA2_TACTICAL_DOWN && !compact_personal_press.captured) {
                if (hit == JA2_TACTICAL_NONE) {
                    close_compact_personal();
                    return true;
                }
                if (personal_choice(hit))
                    capture_personal_choice(hit, device_id, &compact_personal_choice);
            }
            const auto event = ja2_tactical_press(&compact_personal_press, phase, hit, device_id);
            if (event.action != JA2_TACTICAL_NONE)
                dispatch(event.action, false, aid_press, compact_personal_choice, device_id);
            if (!compact_personal_press.captured)
                compact_personal_choice = {};
            if (event.consumed || (allowed && phase != JA2_TACTICAL_UP))
                return true;
        }
    }
    if (compact_personal.gear.w)
        allowed = false;

    if (allowed)
        sidebar_cursor(x >= 0 && x < SCREEN_WIDTH && y >= gsVIEWPORT_WINDOW_START_Y && y < gsVIEWPORT_WINDOW_END_Y);
    if (command_pointer(phase, x, y, device_id, allowed))
        return true;
    if (commands_open)
        allowed = false;
    // The preview replaces this part of the HUD, including inactive tactical hit targets.
    if (ja2_hud_log_aid_preview_pointer(phase, x, y, device_id, allowed && !modal_inventory_popup() && tactical_surface_allowed()))
        return true;
    if (context_pointer(phase, x, y, device_id, allowed && tactical_surface_allowed()))
        return true;
    if (crew_dock_pointer(phase, x, y, device_id, allowed))
        return true;
    if (route_list_pointer(phase, x, y, device_id, allowed, false))
        return true;
    if ((portrait_layout.target_in_roster || portrait_press.captured) &&
        portrait_dock_pointer(phase, x, y, device_id, allowed))
        return true;
    Ja2TacticalLayout current = allowed && drawn ? active_layout() : Ja2TacticalLayout{};
    if (current.buttons[JA2_TACTICAL_NEXT].w)
        ja2_tactical_show_targets(&current, visible_enemy_count(active_soldier()));
    if (!layout.buttons[JA2_TACTICAL_RELOAD].w)
        current.buttons[JA2_TACTICAL_RELOAD] = {};
    if (current.right.w)
        ja2_tactical_show_aid(&current, layout.buttons[JA2_TACTICAL_AID_SELF].w != 0,
            layout.buttons[JA2_TACTICAL_AID_ALLY].w != 0);
    const bool gear_blocked = gpItemPointer != nullptr || gfDisableTacticalPanelButtons;
    if (gear_blocked)
        disarm_blocked_gear_presses();
    Ja2TacticalAction hit = ja2_tactical_hit(&current, x, y);
    if (gear_blocked && gear_or_personal_action(hit))
        hit = JA2_TACTICAL_BACKGROUND;
    const bool field_allowed = allowed && hit == JA2_TACTICAL_NONE && tactical_surface_allowed();
    if (context_preferred.action != JA2_FIELD_NONE && field_allowed && phase == JA2_TACTICAL_DOWN && field_position(x, y).chip.w)
        context_preferred = {};
    if ((!press.captured || (touch_field_press.captured && touch_field_press.device == device_id)) &&
        touch_field_pointer(phase, x, y, device_id, field_allowed))
        return true;
    if ((!press.captured || (field_press.captured && field_press.device == device_id)) &&
        field_pointer(phase, x, y, device_id, field_allowed))
        return true;
    if ((!press.captured || ja2_hud_log_pointer_captured(device_id)) &&
        ja2_hud_log_pointer(phase, x, y, device_id, current.right.w != 0 && hit == JA2_TACTICAL_NONE))
        return true;
    if (!press.captured && phase == JA2_TACTICAL_DOWN && aid_action(hit)) {
        SOLDIERTYPE *actor = active_soldier();
        SOLDIERTYPE *patient = aid_patient(actor, hit);
        aid_press = {actor ? unsigned(actor->ubID) : NOBODY, patient ? unsigned(patient->ubID) : NOBODY, actor ? unsigned(actor->uiUniqueSoldierIdValue) : 0, patient ? unsigned(patient->uiUniqueSoldierIdValue) : 0, device_id, true};
    }
    if (!press.captured && phase == JA2_TACTICAL_DOWN && hit == JA2_TACTICAL_RELOAD) {
        auto *actor = active_soldier();
        reload_press = current_reload_press(actor, used_weapon(actor));
        if (reload_press.action) { reload_press.device = device_id; reload_press.has_device = true; }
    }
    if (!press.captured && phase == JA2_TACTICAL_DOWN && personal_choice(hit))
        capture_personal_choice(hit, device_id, &personal_press);
    if (!press.captured && phase == JA2_TACTICAL_DOWN && enemy_action(hit)) {
        enemy_press = offered_enemy_action(hit, active_soldier());
        if (enemy_press.valid) { enemy_press.device = device_id; enemy_press.has_device = true; }
    }
    if (!press.captured && phase == JA2_TACTICAL_DOWN && captured_equipment_action(hit)) {
        equipment_press = offered_equipment_action(hit, active_soldier());
        if (equipment_press.gear.source_entry) { equipment_press.device = device_id; equipment_press.has_device = true; }
    }
    const Ja2TacticalRelease event = ja2_tactical_press(&press, phase, hit, device_id);
    if (event.action == JA2_TACTICAL_RELOAD) {
        auto *actor = active_soldier();
        if (reload_press == current_reload_press(actor, used_weapon(actor)))
            dispatch(event.action);
    } else if (event.action != JA2_TACTICAL_NONE &&
               (!enemy_action(event.action) || enemy_press == offered_enemy_action(event.action, active_soldier())) &&
               (!captured_equipment_action(event.action) || equipment_press == offered_equipment_action(event.action, active_soldier()))) {
        dispatch(event.action, false, aid_press, personal_press, device_id);
    }
    if (!press.captured) {
        aid_press = {};
        reload_press = {};
        enemy_press = {};
        equipment_press = {};
        personal_press = {};
    }
    return event.consumed;
}

void ja2_tactical_actions_cancel_pointer()
{
    mark_abandoned_devices_release_only();
    cancel_pointer_state();
}

void ja2_tactical_actions_leave()
{
    mark_abandoned_devices_release_only();
    if (command_layout.toggle.w) {
        SetRenderFlags(RENDER_FLAG_FULL);
        fInterfacePanelDirty = DIRTYLEVEL2;
    }
    close_commands();
    close_compact_personal();
    command_layout = {};
    command_press = {};
    command_look = {};
    sidebar_clear();
    crew_layout = {};
    crew_press = {};
    portrait_layout = {};
    portrait_press = {};
    close_route_list();
    route_list.press = {};
    route_list.toggle[0] = {};
    route_list.hover[0] = false;
    route_list.count = 0;
    drawn = false;
    gear_open = false;
    offered_gear = 0;
    personal_open = false;
    personal_actor = NOBODY;
    personal_page = 0;
    personal_inventory = {};
    personal_press = {};
    cover_sample = {};
    aid_actor = aid_ally = NOBODY;
    aid_press = {};
    reload_press = {};
    enemy_press = {};
    equipment_press = {};
    field_press = {};
    touch_field_press = {};
    context_press = {};
    context_pressed = {};
    context_pressed_device = 0;
    has_context_pressed_device = false;
    pending_touch_field = {};
    pending_context = false;
    context_preferred = {};
    hide_context_control();
    field_pressed = {};
    clear_field_chip();
    ja2_hud_log_leave();
    press.held = JA2_TACTICAL_NONE;
    aim = {};
    aim_target = NOBODY;
}

static void abandon_press_release_only(Ja2TacticalPress &target)
{
    if (target.captured)
        record_abandoned_device(target.device, true);
    target = {};
}

static void clear_strip_press()
{
    abandon_press_release_only(press);
    aid_press = {};
    reload_press = {};
    enemy_press = {};
    equipment_press = {};
    personal_press = {};
}

void ja2_tactical_actions_clear_for_scroll()
{
    if (field_chip.position.chip.w || field_press.captured) {
        clear_field_chip();
        abandon_press_release_only(field_press);
        field_pressed = {};
    }
    if (touch_field_press.captured || pending_touch_field.position.chip.w || pending_context) {
        abandon_press_release_only(touch_field_press);
        pending_touch_field = {};
        pending_context = false;
    }
    if (route_list.open)
        close_route_list();
    if (!route_list.side_pressed && (route_list.press.captured || route_list.hover[0])) {
        abandon_press_release_only(route_list.press);
        route_list.hover[0] = false;
    }
    if (compact_personal.gear.w) {
        if (compact_personal_press.captured) record_abandoned_device(compact_personal_press.device, true);
        close_compact_personal();
    }
    if (commands_open) {
        close_commands();
        abandon_press_release_only(command_press);
        command_look = {};
    }
    if (!commands_docked && command_layout.toggle.w && command_layout.toggle.y < gsVIEWPORT_WINDOW_END_Y) {
        command_layout.toggle = {};
        abandon_press_release_only(command_press);
        SetRenderFlags(RENDER_FLAG_FULL);
    }
    if (gear_open || personal_open || (layout.gear.w && layout.gear.y < gsVIEWPORT_WINDOW_END_Y)) {
        gear_open = personal_open = false;
        layout.gear = {};
        clear_strip_press();
        SetRenderFlags(RENDER_FLAG_FULL);
    }
    const auto self_aid = layout.buttons[JA2_TACTICAL_AID_SELF];
    const auto ally_aid = layout.buttons[JA2_TACTICAL_AID_ALLY];
    if ((self_aid.w && self_aid.y < gsVIEWPORT_WINDOW_END_Y) ||
        (ally_aid.w && ally_aid.y < gsVIEWPORT_WINDOW_END_Y)) {
        layout.buttons[JA2_TACTICAL_AID_SELF] = {};
        layout.buttons[JA2_TACTICAL_AID_ALLY] = {};
        clear_strip_press();
        SetRenderFlags(RENDER_FLAG_FULL);
    }
    if (drawn && layout.left.w && layout.left.y < gsVIEWPORT_WINDOW_END_Y) {
        drawn = false;
        layout = {};
        clear_strip_press();
        SetRenderFlags(RENDER_FLAG_FULL);
        fInterfacePanelDirty = DIRTYLEVEL2;
    }
    if (context_button.w && context_button.y < gsVIEWPORT_WINDOW_END_Y) {
        hide_context_control();
        abandon_press_release_only(context_press);
        context_pressed = {};
        context_pressed_device = 0;
        has_context_pressed_device = false;
        SetRenderFlags(RENDER_FLAG_FULL);
    }
}

void ja2_tactical_actions_render()
{
    const bool scrolling = (gfScrollPending || gfScrollInertia);
    const bool modal = modal_inventory_popup();
    if (modal)
        abandon_modal_captures();
    if (gpItemPointer || gfDisableTacticalPanelButtons)
        disarm_blocked_gear_presses();
    if (scrolling)
        ja2_tactical_actions_clear_for_scroll();
    route_list.toggle[false] = {};
    static const bool side_log = ja2n_want_crt(std::getenv("JA2N_SIDE_FIELDS"), ja2n_native_ini("side_fields").c_str());
    if (side_log && !native_hud_loaded && guiCurrentScreen == GAME_SCREEN && gfWorldLoaded)
        load_native_hud();
    if (guiCurrentScreen == GAME_SCREEN && gfWorldLoaded && gsCurInterfacePanel == SM_PANEL) {
        load_native_hud();
        load_inventory_art();
    }
    const Ja2TacticalLayout previous = layout;
    layout = active_layout(false);
    const auto context_box = !modal && !gpItemPointer && !gfDisableTacticalPanelButtons && tactical_surface_allowed() ? context_location() : Ja2TacticalRect{};
    auto *context_actor = context_box.w && (!scrolling || context_box.y >= gsVIEWPORT_WINDOW_END_Y)
        ? context_soldier() : nullptr;
    const auto context = context_actor ? ja2_tactical_field_context(context_actor, available(context_actor), context_preferred) : TacticalField{};
    if (context.status == JA2_FIELD_READY) {
        context_button = context_box;
        context_target = context.identity;
    } else {
        hide_context_control();
    }
    portrait_layout = {};
    if (guiCurrentScreen == GAME_SCREEN && gfWorldLoaded && !InOverheadMap() &&
        !(guiTacticalInterfaceFlags & INTERFACE_SHOPKEEP_INTERFACE)) {
        for (const auto wing : panel_wings()) {
            if (wing.w > 0 && wing.h > 0)
                body(wing);
        }
    }
    if (!layout.roster_gap.w && tactical_surface_allowed()) {
        const auto gap = team_gap_on_screen();
        if (gap.w)
            body(gap);
    }
    if (!layout.left.w) {
        if (drawn) {
            SetRenderFlags(RENDER_FLAG_FULL);
            fInterfacePanelDirty = DIRTYLEVEL2;
        }
        if (!tactical_surface_allowed())
            ja2_tactical_actions_leave();
        else if (drawn) {
            drawn = false;
            gear_open = personal_open = false;
            clear_field_chip();
            ja2_hud_log_leave();
        }
        if (physical_sidebar_drawn)
            draw_portrait_dock();
        draw_crew_dock();
        if (modal) {
            clear_field_chip();
            close_compact_personal();
            close_route_list();
            route_list.count = 0;
        }
        if (tactical_surface_allowed()) {
            SaveFontSettings();
            if (!scrolling && !modal) {
                auto *actor = active_soldier();
                refresh_field_chip(actor, available(actor));
                draw_field_chip();
            }
            draw_context_control(context_actor, context);
            if (!scrolling && !modal && compact_personal.gear.w) {
                if (compact_personal_press.captured && !compact_personal_ready(active_soldier())) record_abandoned_device(compact_personal_press.device, true);
                refresh_compact_personal(active_soldier());
                if (compact_personal.gear.w) {
                    body(compact_personal.gear);
                    draw_personal_choices(compact_personal, true, compact_personal_press.held, command_labels.close);
                }
            }
            RestoreFontSettings();
        }
        if (!scrolling && !modal)
            draw_route_list();
        draw_commands();
        return;
    }

    if (compact_personal_press.captured) record_abandoned_device(compact_personal_press.device, true);
    close_compact_personal();
    SOLDIERTYPE *actor = active_soldier();
    const unsigned selected = actor ? unsigned(actor->ubID) : NOBODY;
    if (personal_actor != selected) {
        personal_actor = selected;
        personal_open = false;
        personal_page = 0;
    }
    offered_gear = 0;
    personal_inventory = {};
    if (actor) {
        personal_inventory = ja2_tactical_consumables(actor);
        for (int i = JA2_TACTICAL_DRINK; i <= JA2_TACTICAL_CAMO; ++i) {
            const auto view = ja2_tactical_equipment(actor, static_cast<Ja2TacticalAction>(i));
            equipment_rows[i - JA2_TACTICAL_DRINK] = view;
            if (i == JA2_TACTICAL_DRINK && !canteen_shortcut(actor, view))
                continue;
            if (view.item || view.equipped || view.status != JA2_GEAR_MISSING)
                offered_gear |= JA2_TACTICAL_BUTTON(i);
        }
        if (personal_inventory.count)
            offered_gear |= JA2_TACTICAL_BUTTON(JA2_TACTICAL_PERSONAL);
        if (gsCurInterfacePanel != SM_PANEL && can_change_fire_mode(actor))
            offered_gear |= JA2_TACTICAL_BUTTON(JA2_TACTICAL_FIRE_MODE);
    }
    if (!personal_inventory.count)
        personal_open = false;
    const unsigned final_page = personal_inventory.count ? (personal_inventory.count - 1) / personal_rows : 0;
    personal_page = std::min(personal_page, final_page);
    const bool drawer_blocked = scrolling || modal || gpItemPointer || gfDisableTacticalPanelButtons;
    ja2_tactical_gear_menu(&layout, offered_gear,
        !drawer_blocked && gear_open, !drawer_blocked && personal_open);
    drawn = true;
    if (!layout.buttons[JA2_TACTICAL_GEAR].w)
        gear_open = personal_open = false;
    if (previous.gear.w && (!layout.gear.w || previous.gear.y != layout.gear.y || previous.gear.x != layout.gear.x))
        SetRenderFlags(RENDER_FLAG_FULL);
    const auto hover = actor && actor->ubID == aid_actor ?
        ja2_tactical_hit(&previous, gusMouseXPos, gusMouseYPos) : JA2_TACTICAL_NONE;
    update_aid_hover(actor, hover == JA2_TACTICAL_AID_ALLY);
    // Keep the finished action disabled under the pointer so a second tap cannot move the merc.
    const bool self_aid = context_target.action != JA2_FIELD_FIRST_AID &&
        !(actor && ja2_hud_log_has_ready_aid(actor->ubID, actor->uiUniqueSoldierIdValue)) &&
        (hover == JA2_TACTICAL_AID_SELF || ja2_tactical_aid_bleeding(actor, actor));
    const auto *ally = aid_patient(actor, JA2_TACTICAL_AID_ALLY);
    const bool ally_aid = ally && !ja2_hud_log_has_ready_aid(ally->ubID, ally->uiUniqueSoldierIdValue) &&
        (context_target.action != JA2_FIELD_AID_ALLY || context_target.structure != aid_ally);
    // ja2_tactical_show_aid places one or two 32-pixel rows above the right strip.
    const int aid_top = layout.right.y - (self_aid && ally_aid && layout.right.w < 216 ? 64 : 32);
    if ((!scrolling || aid_top >= gsVIEWPORT_WINDOW_END_Y) && !modal &&
        (self_aid || ally_aid) && ja2_tactical_aid_has_kit(actor))
        ja2_tactical_show_aid(&layout, self_aid, ally_aid);
    for (Ja2TacticalAction action : {JA2_TACTICAL_AID_SELF, JA2_TACTICAL_AID_ALLY}) {
        const auto old = previous.buttons[action];
        const auto now = layout.buttons[action];
        if (old.w && (old.x != now.x || old.y != now.y || old.w != now.w || old.h != now.h))
            SetRenderFlags(RENDER_FLAG_FULL);
    }
    OBJECTTYPE *weapon = used_weapon(actor);
    SOLDIERTYPE *target = selected_target(actor, weapon);
    const bool can_act = available(actor);
    if (!scrolling && !modal)
        refresh_field_chip(actor, can_act);
    else
        clear_field_chip();
    const Reload reload = reload_state(actor, weapon);
    if (!reload.has_action)
        layout.buttons[JA2_TACTICAL_RELOAD] = {};
    const Shot shot = preview_shot(actor, target, weapon, can_act && layout.shot_passage.w);

    SaveFontSettings();
    const int hud_y = gsCurInterfacePanel == SM_PANEL ? INV_INTERFACE_START_Y : INTERFACE_START_Y;
    if (layout.roster_gap.w)
        body(layout.roster_gap);
    if (layout.left.y == hud_y) {
        draw_material({0, hud_y, INTERFACE_START_X, SCREEN_HEIGHT - hud_y}, false);
        body({layout.left.x, hud_y, layout.left.w, SCREEN_HEIGHT - hud_y});
        if (!layout.target_in_roster)
            body({layout.right.x, hud_y, SCREEN_WIDTH - layout.right.x, SCREEN_HEIGHT - hud_y});
    } else if (!layout.roster_gap.w) {
        body(layout.left);
        body(layout.right);
    }
    draw_field(actor);
    if (layout.field.w || (layout.roster_gap.w && !layout.target_in_roster))
        draw_posture_numbers();
    for (int i = JA2_TACTICAL_STAND; i <= JA2_TACTICAL_STEALTH; ++i) {
        auto action = static_cast<Ja2TacticalAction>(i);
        const bool enabled = can_act && (action == JA2_TACTICAL_STEALTH ? can_stealth() :
            group_can_stance(actor, stances[action - JA2_TACTICAL_STAND]));
        stance_button(action, layout.buttons[action], actor, enabled);
    }
    action_button(JA2_TACTICAL_RELOAD, can_act && (reload.status == READY || reload.can_unjam),
        nullptr, reload_caption(reload));
    const auto enemies = visible_enemy_count(actor);
    ja2_tactical_show_targets(&layout, enemies);
    const bool inventory_log = gsCurInterfacePanel == SM_PANEL && !enemies &&
        ja2_hud_log_layout(SCREEN_WIDTH, SCREEN_HEIGHT, hud_y, layout.right, true).panel.w;
    if (inventory_log) {
        layout.target = {};
        layout.shot_passage = {};
    }
    for (auto action : {JA2_TACTICAL_NEXT, JA2_TACTICAL_PREV_ENEMY, JA2_TACTICAL_SELECT_ENEMY})
        action_button(action, can_act);
    action_button(JA2_TACTICAL_AIM, can_act && shot.status == READY);
    const Ja2TacticalIdentity current = identity(actor, target, weapon);
    action_button(JA2_TACTICAL_FIRE, can_act && ja2_tactical_fire_ready(&aim, &current, target != nullptr, shot.status == READY));

    const auto status = draw_magazine(layout.magazine, layout.reload_status, reload, weapon != nullptr);
    CHAR16 digits[96]{};
    if (reload.status != READY && !(reload.can_unjam && turn_based())) {
        text(status, reload_label(reload.status, status.w - 6), FONT_MCOLOR_DKGRAY);
    } else if (actor) {
        if (turn_based()) {
            swprintf(digits, sizeof(digits) / sizeof(digits[0]), ap_format, actor->GetName(), reload.ap);
            text(status, digits, FONT_MCOLOR_WHITE);
        } else {
            text(status, actor->GetName(), FONT_MCOLOR_WHITE);
        }
    }

    if (layout.target.w && layout.roster_gap.w) {
        split_target_status(layout.target, actor, target, shot);
    } else if (layout.target.w && shot.passage >= 0 && layout.target.y == layout.shot_passage.y) {
        const auto box = layout.target;
        const int room = layout.shot_passage.x - box.x - 3;
        if (turn_based())
            swprintf(digits, sizeof(digits) / sizeof(*digits), u"%d / %d %s", shown_step(actor, target), shot.ap, ap_unit);
        else
            swprintf(digits, sizeof(digits) / sizeof(*digits), u"%s %d", status_text[AIM_LEVEL], shown_step(actor, target));
        draw_material({box.x, box.y, room, box.h}, true);
        const int row = box.h / 2;
        text({box.x, box.y, room, row}, target->GetName(), FONT_MCOLOR_WHITE);
        text({box.x, box.y + row, room, box.h - row}, digits, FONT_MCOLOR_LTYELLOW);
    } else if (layout.target.w) {
        draw_material(layout.target, true);
        if (target && shot.status == READY && aim.confirmed && turn_based())
            swprintf(digits, sizeof(digits) / sizeof(*digits), u"%s / %s %d / %d %s", target->GetName(), status_text[AIM_LEVEL], shown_step(actor, target), shot.ap, ap_unit);
        else if (target && shot.status == READY && aim.confirmed)
            swprintf(digits, sizeof(digits) / sizeof(*digits), u"%s / %s %d", target->GetName(), status_text[AIM_LEVEL], shown_step(actor, target));
        else if (target)
            swprintf(digits, sizeof(digits) / sizeof(*digits), u"%s / %s", target->GetName(),
                status_text[shot.status != READY ? shot.status : CONFIRM_AIM]);
        else
            swprintf(digits, sizeof(digits) / sizeof(*digits), u"%s", status_text[shot.status]);
        text(layout.target, digits, aim.confirmed ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
    }
    draw_shot_passage(layout.shot_passage, shot);
    if (!scrolling && !modal)
        draw_field_chip();
    draw_aid(actor, can_act);
    draw_equipment(can_act);
    if (layout.buttons[JA2_TACTICAL_FIRE_MODE].w) {
        const CHAR16 *mode = actor && weapon && actor->bWeaponMode < NUM_WEAPON_MODES ?
            fire_mode_text[actor->bWeaponMode] : nullptr;
        action_button(JA2_TACTICAL_FIRE_MODE, can_act && can_change_fire_mode(actor), mode);
    }
    ja2_hud_log_render(layout.roster_gap.w && !layout.target_in_roster ? Ja2TacticalRect{} : layout.right,
        hud_y, layout.target_in_roster || inventory_log, body, draw_button_frame);
    draw_context_control(context_actor, context);
    RestoreFontSettings();
    draw_crew_dock();
    if (modal) {
        close_route_list();
        route_list.count = 0;
    } else if (!scrolling) {
        draw_route_list();
    }
    draw_commands();
}
