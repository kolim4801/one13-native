#ifndef JA2_TACTICAL_ACTIONS_H
#define JA2_TACTICAL_ACTIONS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    JA2_TACTICAL_NONE,
    JA2_TACTICAL_STAND,
    JA2_TACTICAL_CROUCH,
    JA2_TACTICAL_PRONE,
    JA2_TACTICAL_STEALTH,
    JA2_TACTICAL_RELOAD,
    JA2_TACTICAL_NEXT,
    JA2_TACTICAL_AIM,
    JA2_TACTICAL_FIRE,
    JA2_TACTICAL_GEAR,
    JA2_TACTICAL_DRINK,
    JA2_TACTICAL_OPTICS,
    JA2_TACTICAL_BINOCULARS,
    JA2_TACTICAL_CAMO,
    JA2_TACTICAL_FIRE_MODE,
    JA2_TACTICAL_NEXT_MERC,
    JA2_TACTICAL_AID_SELF,
    JA2_TACTICAL_AID_ALLY,
    JA2_TACTICAL_PERSONAL,
    JA2_TACTICAL_PERSONAL_FIRST,
    JA2_TACTICAL_PERSONAL_LAST = JA2_TACTICAL_PERSONAL_FIRST + 3,
    JA2_TACTICAL_PERSONAL_BACK,
    JA2_TACTICAL_PERSONAL_PREV,
    JA2_TACTICAL_PERSONAL_NEXT,
    JA2_TACTICAL_PREV_ENEMY,
    JA2_TACTICAL_SELECT_ENEMY,
    JA2_TACTICAL_PREV_MERC,
    JA2_TACTICAL_SELECT_MERC,
    JA2_TACTICAL_OPEN_INVENTORY,
    JA2_TACTICAL_CLOSE_INVENTORY,
    JA2_TACTICAL_ACTIONS,
    JA2_TACTICAL_BACKGROUND = JA2_TACTICAL_ACTIONS
} Ja2TacticalAction;

typedef struct {
    int x, y, w, h;
} Ja2TacticalRect;

typedef struct {
    Ja2TacticalRect left, right, gear, field_details;
    Ja2TacticalRect roster_gap, field;
    Ja2TacticalRect buttons[JA2_TACTICAL_ACTIONS];
    Ja2TacticalRect reload_status, magazine, target, shot_passage;
    Ja2TacticalRect sidebar_weapon, sidebar_target, sidebar_extras;
    bool target_in_roster;
} Ja2TacticalLayout;

Ja2TacticalLayout ja2_tactical_layout(int width, int height, int hud_x, int hud_y);
Ja2TacticalRect ja2_tactical_roster_gap(int width, int slots);
Ja2TacticalLayout ja2_tactical_gap_layout(Ja2TacticalRect gap, int aim_label_width, int fire_label_width);
bool ja2_tactical_place_roster_target(Ja2TacticalLayout *layout, Ja2TacticalRect gap,
                                      int aim_label_width, int fire_label_width);
enum { JA2_TACTICAL_SIDEBAR_MIN_HEIGHT = 306 };
typedef struct {
    int aim, fire; /* Minimum button widths, including text padding. */
} Ja2TacticalSidebarWidths;

int ja2_tactical_sidebar_min_height(int width, Ja2TacticalSidebarWidths labels, bool target_docked);
Ja2TacticalLayout ja2_tactical_sidebar_layout(int width, int height, Ja2TacticalSidebarWidths labels, bool target_docked);
void ja2_tactical_fit_aim_buttons(Ja2TacticalLayout *layout, int aim_label_width, int fire_label_width);
void ja2_tactical_show_targets(Ja2TacticalLayout *layout, unsigned count);
Ja2TacticalLayout ja2_tactical_crew_layout(Ja2TacticalRect space, unsigned count, bool inventory_open);
void ja2_tactical_fit_magazine(Ja2TacticalRect *status, Ja2TacticalRect *magazine, int count_width);
#define JA2_TACTICAL_BUTTON(action) (UINT32_C(1) << (action))
void ja2_tactical_sidebar_extras(Ja2TacticalLayout *layout, uint32_t offered);
void ja2_tactical_gear_menu(Ja2TacticalLayout *layout, uint32_t offered, bool open, bool choices);
Ja2TacticalLayout ja2_tactical_compact_consumables(Ja2TacticalRect viewport, bool right,
                                                    unsigned available, unsigned page);
void ja2_tactical_show_aid(Ja2TacticalLayout *layout, bool self, bool ally);
Ja2TacticalAction ja2_tactical_hit(const Ja2TacticalLayout *layout, int x, int y);
int ja2_tactical_popup_bottom(const Ja2TacticalLayout *layout, int x, int width, int bottom);
int ja2_tactical_popup_clear_y(Ja2TacticalRect popup, Ja2TacticalRect obstacle, int bottom);

typedef enum {
    JA2_GEAR_READY, JA2_GEAR_MISSING, JA2_GEAR_UNUSABLE, JA2_GEAR_BLOCKED,
    JA2_GEAR_DONE, JA2_GEAR_NO_AP
} Ja2TacticalGearStatus;

typedef struct {
    bool present, usable, compatible, needed, enough_ap;
} Ja2TacticalGearFacts;

Ja2TacticalGearStatus ja2_tactical_gear_status(Ja2TacticalGearFacts facts);
bool ja2_tactical_camo_will_add(const int strength[4], const int current[4], int capacity,
                                int points, bool can_replace);

typedef enum { JA2_TACTICAL_DOWN, JA2_TACTICAL_MOVE, JA2_TACTICAL_UP } Ja2TacticalPointer;
typedef enum {
    JA2_TACTICAL_POINTER_NONE = 0,
    JA2_TACTICAL_TOUCH_POINTER = 1,
    JA2_TACTICAL_MOUSE_POINTER = 2,
    JA2_TACTICAL_PAD_POINTER = 3,
    JA2_TACTICAL_SIDE_TOUCH_POINTER = 4,
    JA2_TACTICAL_TOUCH_SYNTH_POINTER = 5,
    JA2_TACTICAL_POINTER_DEVICE_COUNT = 5
} Ja2TacticalPointerDevice;
typedef struct {
    uintptr_t device;
    Ja2TacticalAction held;
    bool captured;
} Ja2TacticalPress;
typedef struct {
    bool consumed;
    Ja2TacticalAction action;
} Ja2TacticalRelease;

Ja2TacticalRelease ja2_tactical_press(Ja2TacticalPress *press, Ja2TacticalPointer phase,
                                    Ja2TacticalAction hit, uintptr_t device);

typedef enum {
    JA2_COMMAND_NONE, JA2_COMMAND_TOGGLE, JA2_COMMAND_RUN, JA2_COMMAND_LOOK,
    JA2_COMMAND_CENTER, JA2_COMMAND_STOP,
    JA2_COMMAND_ITEM_DETAILS, JA2_COMMAND_ITEM_SPLIT, JA2_COMMAND_ITEM_UNLOAD,
    JA2_COMMAND_ITEM_MOVE, JA2_COMMAND_ITEM_DROP, JA2_COMMAND_ITEM_GIVE, JA2_COMMAND_CLOSE_INVENTORY,
    JA2_COMMAND_CONSUMABLES, JA2_COMMAND_SELECT_ENEMY, JA2_COMMAND_PREV_ENEMY, JA2_COMMAND_NEXT_ENEMY,
    JA2_COMMAND_AIM, JA2_COMMAND_FIRE, JA2_COMMAND_OPTICS, JA2_COMMAND_BINOCULARS, JA2_COMMAND_CAMO,
    JA2_COMMAND_DISMISS, JA2_COMMAND_FRAME, JA2_COMMAND_LOOK_POINT,
    JA2_COMMAND_ITEM_SELECT
} Ja2TacticalCommand;

typedef struct {
    Ja2TacticalRect toggle, panel, subject, target;
    Ja2TacticalRect buttons[JA2_COMMAND_DISMISS];
} Ja2TacticalCommands;

Ja2TacticalCommands ja2_tactical_commands(Ja2TacticalRect viewport, int toggle_label,
                                         int command_label, bool open, bool inventory, bool consumables,
                                         unsigned visible_enemies, uint32_t gear_controls, bool give);
Ja2TacticalCommands ja2_tactical_inventory_dock(Ja2TacticalRect space, int label_width, bool give);
Ja2TacticalCommand ja2_tactical_command_hit(const Ja2TacticalCommands *menu, int x, int y);

typedef struct {
    uintptr_t weapon;
    unsigned actor, target, item, mode, scope, level;
} Ja2TacticalIdentity;
typedef struct {
    Ja2TacticalIdentity identity;
    unsigned step;
    bool have_target, confirmed;
} Ja2TacticalAim;

void ja2_tactical_select(Ja2TacticalAim *aim, const Ja2TacticalIdentity *identity);
void ja2_tactical_sync(Ja2TacticalAim *aim, const Ja2TacticalIdentity *identity, bool visible);
void ja2_tactical_confirm(Ja2TacticalAim *aim, unsigned step);
bool ja2_tactical_fire_ready(const Ja2TacticalAim *aim, const Ja2TacticalIdentity *identity,
                             bool visible, bool can_attack);
void ja2_tactical_consume_fire(Ja2TacticalAim *aim);

#ifdef __cplusplus
}
#endif

#endif
