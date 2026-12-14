#include "tactical_actions.h"

#include <assert.h>

int main(void)
{
    const Ja2TacticalRect viewport = {14, 8, 612, 352};
    const Ja2TacticalCommands closed_commands = ja2_tactical_commands(viewport, 52, 121, false, false, false, 0, 0, false);
    const Ja2TacticalCommands commands = ja2_tactical_commands(viewport, 52, 121, true, false, false, 0, 0, false);
    assert(closed_commands.toggle.w && !closed_commands.panel.w);
    assert(commands.toggle.y + commands.toggle.h < viewport.y + viewport.h);
    assert(commands.panel.y >= viewport.y && commands.panel.x >= viewport.x);
    assert(commands.toggle.x > commands.panel.x);
    assert(commands.toggle.x + commands.toggle.w < commands.panel.x + commands.panel.w);
    assert(commands.toggle.y > commands.buttons[JA2_COMMAND_STOP].y + commands.buttons[JA2_COMMAND_STOP].h);
    assert(commands.toggle.y + commands.toggle.h < commands.panel.y + commands.panel.h);
    assert(ja2_tactical_command_hit(&commands, commands.toggle.x + 2,
        commands.panel.y + commands.panel.h + 1) == JA2_COMMAND_DISMISS);
    assert(ja2_tactical_command_hit(&closed_commands, 28, 12) == JA2_COMMAND_NONE);
    assert(ja2_tactical_command_hit(&commands, 28, 12) == JA2_COMMAND_DISMISS);
    assert(ja2_tactical_command_hit(&commands, commands.toggle.x + 2, commands.toggle.y + 2) == JA2_COMMAND_TOGGLE);
    assert(ja2_tactical_command_hit(&commands, commands.subject.x + 1, commands.subject.y + 1) == JA2_COMMAND_FRAME);
    for (int action = JA2_COMMAND_RUN; action <= JA2_COMMAND_STOP; ++action) {
        const Ja2TacticalRect button = commands.buttons[action];
        assert(button.w >= 121 + 16);
        assert(ja2_tactical_command_hit(&commands, button.x + 4, button.y + 4) == (Ja2TacticalCommand)action);
    }
    const Ja2TacticalCommands inventory = ja2_tactical_commands(viewport, 52, 121, true, true, false, 0, 0, false);
    assert(inventory.buttons[JA2_COMMAND_RUN].w == 0);
    assert(inventory.buttons[JA2_COMMAND_ITEM_DROP].w == inventory.subject.w);
    assert(inventory.toggle.y + inventory.toggle.h < inventory.panel.y + inventory.panel.h);
    assert(inventory.toggle.y > inventory.buttons[JA2_COMMAND_ITEM_DROP].y + inventory.buttons[JA2_COMMAND_ITEM_DROP].h);
    assert(ja2_tactical_command_hit(&inventory, inventory.toggle.x + 5, inventory.toggle.y + 5) == JA2_COMMAND_TOGGLE);
    for (int action = JA2_COMMAND_ITEM_DETAILS; action <= JA2_COMMAND_ITEM_DROP; ++action) {
        const Ja2TacticalRect button = inventory.buttons[action];
        assert(button.w >= 121 + 16);
        assert(ja2_tactical_command_hit(&inventory, button.x + button.w - 1, button.y + 3) == (Ja2TacticalCommand)action);
    }

    for (int inv = 0; inv <= 1; ++inv) {
        const Ja2TacticalCommands with_consumables = ja2_tactical_commands(viewport, 52, 121, true, inv, true, 0, 0, false);
        const Ja2TacticalRect consumables = with_consumables.buttons[JA2_COMMAND_CONSUMABLES];
        const Ja2TacticalRect prior = with_consumables.buttons[inv ? JA2_COMMAND_ITEM_DROP : JA2_COMMAND_STOP];
        assert(consumables.w && consumables.y > prior.y + prior.h);
        assert(consumables.y + consumables.h < with_consumables.toggle.y);
        assert(ja2_tactical_command_hit(&with_consumables, consumables.x + 3, consumables.y + 3)
            == JA2_COMMAND_CONSUMABLES);
    }
    const Ja2TacticalCommands single_target = ja2_tactical_commands(viewport, 52, 121, true, true, true, 1, 0, false);
    assert(!commands.target.w && !commands.buttons[JA2_COMMAND_FIRE].w);
    assert(single_target.target.y > single_target.buttons[JA2_COMMAND_CONSUMABLES].y);
    assert(single_target.buttons[JA2_COMMAND_SELECT_ENEMY].w == single_target.target.w);
    assert(!single_target.buttons[JA2_COMMAND_NEXT_ENEMY].w && !single_target.buttons[JA2_COMMAND_PREV_ENEMY].w);
    assert(single_target.buttons[JA2_COMMAND_FIRE].y + single_target.buttons[JA2_COMMAND_FIRE].h < single_target.toggle.y);
    const Ja2TacticalCommands many_targets = ja2_tactical_commands(viewport, 52, 121, true, false, false, 3, 0, false);
    assert(!many_targets.buttons[JA2_COMMAND_SELECT_ENEMY].w);
    for (int action = JA2_COMMAND_PREV_ENEMY; action <= JA2_COMMAND_FIRE; ++action) {
        const Ja2TacticalRect target_button = many_targets.buttons[action];
        assert(target_button.w && ja2_tactical_command_hit(&many_targets, target_button.x + 1,
            target_button.y + 1) == (Ja2TacticalCommand)action);
    }

    const Ja2TacticalCommands gear_commands = ja2_tactical_commands(viewport, 52, 121, true, true, true, 3,
        JA2_TACTICAL_BUTTON(JA2_TACTICAL_OPTICS) | JA2_TACTICAL_BUTTON(JA2_TACTICAL_BINOCULARS) |
        JA2_TACTICAL_BUTTON(JA2_TACTICAL_CAMO), false);
    const Ja2TacticalRect goggles = gear_commands.buttons[JA2_COMMAND_OPTICS];
    const Ja2TacticalRect binoculars = gear_commands.buttons[JA2_COMMAND_BINOCULARS];
    const Ja2TacticalRect camo = gear_commands.buttons[JA2_COMMAND_CAMO];
    assert(goggles.w && binoculars.y > goggles.y + goggles.h && camo.y > binoculars.y + binoculars.h);
    assert(gear_commands.target.y > camo.y + camo.h && gear_commands.panel.y >= viewport.y);
    assert(ja2_tactical_command_hit(&gear_commands, goggles.x + 1, goggles.y + 1) == JA2_COMMAND_OPTICS);
    assert(ja2_tactical_command_hit(&gear_commands, binoculars.x + 1, binoculars.y + 1) == JA2_COMMAND_BINOCULARS);
    assert(ja2_tactical_command_hit(&gear_commands, camo.x + 1, camo.y + 1) == JA2_COMMAND_CAMO);
    assert(!commands.buttons[JA2_COMMAND_CAMO].w);

    const Ja2TacticalLayout single = ja2_tactical_compact_consumables(viewport, false, 1, 0);
    assert(single.gear.x == viewport.x + 8 && single.gear.h);
    assert(single.buttons[JA2_TACTICAL_PERSONAL_FIRST].w &&
        !single.buttons[JA2_TACTICAL_PERSONAL_FIRST + 1].w && !single.buttons[JA2_TACTICAL_PERSONAL_NEXT].w);
    assert(single.buttons[JA2_TACTICAL_PERSONAL_BACK].w == single.buttons[JA2_TACTICAL_PERSONAL_FIRST].w);
    const Ja2TacticalLayout paged = ja2_tactical_compact_consumables(viewport, true, 6, 1);
    assert(paged.gear.x + paged.gear.w == viewport.x + viewport.w - 8);
    assert(paged.buttons[JA2_TACTICAL_PERSONAL_FIRST + 1].w &&
        !paged.buttons[JA2_TACTICAL_PERSONAL_FIRST + 2].w && paged.buttons[JA2_TACTICAL_PERSONAL_PREV].w);
    assert(!ja2_tactical_compact_consumables(viewport, true, 0, 0).gear.w);

    const Ja2TacticalRect empty_inventory = {980, 950, 380, 118};
    const Ja2TacticalCommands inventory_dock = ja2_tactical_inventory_dock(empty_inventory, 103, false);
    assert(inventory_dock.panel.w && !inventory_dock.toggle.w);
    assert(inventory_dock.buttons[JA2_COMMAND_ITEM_DETAILS].y == inventory_dock.buttons[JA2_COMMAND_ITEM_UNLOAD].y);
    for (int action = JA2_COMMAND_ITEM_DETAILS; action <= JA2_COMMAND_CLOSE_INVENTORY; ++action) {
        if (action == JA2_COMMAND_ITEM_GIVE) {
            assert(!inventory_dock.buttons[action].w);
            continue;
        }
        const Ja2TacticalRect button = inventory_dock.buttons[action];
        assert(button.w >= 119 && button.h >= 24);
        assert(button.x >= empty_inventory.x && button.x + button.w <= empty_inventory.x + empty_inventory.w);
        assert(button.y >= empty_inventory.y && button.y + button.h <= empty_inventory.y + empty_inventory.h);
        assert(ja2_tactical_command_hit(&inventory_dock, button.x + 2, button.y + 2) == (Ja2TacticalCommand)action);
    }
    const Ja2TacticalCommands compact_dock = ja2_tactical_inventory_dock((Ja2TacticalRect){980, 950, 254, 118}, 103, false);
    assert(compact_dock.panel.w && !compact_dock.toggle.w);
    assert(compact_dock.buttons[JA2_COMMAND_ITEM_DETAILS].y < compact_dock.buttons[JA2_COMMAND_ITEM_UNLOAD].y);
    assert(!ja2_tactical_inventory_dock((Ja2TacticalRect){980, 950, 200, 118}, 103, false).panel.w);
    assert(!ja2_tactical_inventory_dock((Ja2TacticalRect){980, 950, 380, 60}, 103, false).panel.w);

    const Ja2TacticalCommands give_dock = ja2_tactical_inventory_dock(empty_inventory, 103, true);
    const Ja2TacticalRect give_button = give_dock.buttons[JA2_COMMAND_ITEM_GIVE];
    assert(give_button.w && give_dock.subject.x + give_dock.subject.w <
        give_dock.buttons[JA2_COMMAND_CLOSE_INVENTORY].x);
    assert(ja2_tactical_command_hit(&give_dock, give_button.x + 2, give_button.y + 2) == JA2_COMMAND_ITEM_GIVE);
    const Ja2TacticalCommands give_menu = ja2_tactical_commands(viewport, 52, 121, true, true, false, 0, 0, true);
    assert(give_menu.buttons[JA2_COMMAND_ITEM_DROP].x + give_menu.buttons[JA2_COMMAND_ITEM_DROP].w <
        give_menu.buttons[JA2_COMMAND_ITEM_GIVE].x);

    Ja2TacticalRect free_roster = ja2_tactical_roster_gap(1024, 6);
    assert(free_roster.x > 501 && free_roster.x + free_roster.w < 886);
    assert(free_roster.y >= 0 && free_roster.y + free_roster.h <= 120);
    free_roster.y += 648;
    const Ja2TacticalLayout dock = ja2_tactical_gap_layout(free_roster, 32, 54);
    assert(dock.left.w && dock.right.w);
    assert(ja2_tactical_hit(&dock, free_roster.x - 1, free_roster.y + 40) == JA2_TACTICAL_NONE);
    assert(ja2_tactical_hit(&dock, free_roster.x + free_roster.w, free_roster.y + 40) == JA2_TACTICAL_NONE);
    for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_GEAR; ++action) {
        const Ja2TacticalRect button = dock.buttons[action];
        assert(button.w && button.h);
        assert(button.x >= free_roster.x && button.x + button.w <= free_roster.x + free_roster.w);
        assert(button.y >= free_roster.y && button.y + button.h <= free_roster.y + free_roster.h);
        assert(ja2_tactical_hit(&dock, button.x + button.w / 2, button.y + button.h / 2) == (Ja2TacticalAction)action);
    }
    const Ja2TacticalRect narrow_roster = ja2_tactical_roster_gap(1024, 8);
    const Ja2TacticalLayout eight_slots = ja2_tactical_gap_layout(narrow_roster, 32, 54);
    assert(eight_slots.roster_gap.w && !eight_slots.field.w);
    assert(eight_slots.buttons[JA2_TACTICAL_GEAR].w > 0);
    // Keep room for the name and shot cost above the next-enemy button.
    assert(eight_slots.target.h >= 24);
    assert(eight_slots.target.y + eight_slots.target.h + 2 <= eight_slots.buttons[JA2_TACTICAL_NEXT].y);
    assert(eight_slots.buttons[JA2_TACTICAL_FIRE].w >= 54);
    const Ja2TacticalLayout long_aim = ja2_tactical_gap_layout(narrow_roster, 54, 32);
    assert(long_aim.buttons[JA2_TACTICAL_AIM].w >= 54);
    const Ja2TacticalRect ten_slot_gap = ja2_tactical_roster_gap(1024, 10);
    assert(ten_slot_gap.w > 0 && ten_slot_gap.x > 3 + 10 * 83);
    assert(ja2_tactical_roster_gap(800, 8).w == 0);
    for (unsigned count = 0; count <= 2; ++count) {
        Ja2TacticalLayout targets = dock;
        const Ja2TacticalRect original = targets.buttons[JA2_TACTICAL_NEXT];
        ja2_tactical_show_targets(&targets, count);
        assert((targets.buttons[JA2_TACTICAL_AIM].w != 0) == (count != 0));
        assert((targets.buttons[JA2_TACTICAL_FIRE].w != 0) == (count != 0));
        assert((targets.buttons[JA2_TACTICAL_SELECT_ENEMY].w == original.w) == (count == 1));
        const Ja2TacticalRect prev = targets.buttons[JA2_TACTICAL_PREV_ENEMY];
        const Ja2TacticalRect next = targets.buttons[JA2_TACTICAL_NEXT];
        assert((prev.w > 0 && next.w > 0) == (count > 1));
        if (count > 1)
            assert(prev.x + prev.w < next.x && next.x + next.w == original.x + original.w);
    }
    const Ja2TacticalRect wing = {10, 20, 200, 128};
    assert(!ja2_tactical_crew_layout(wing, 0, false).left.w);
    assert(!ja2_tactical_crew_layout(ten_slot_gap, 10, false).left.w);
    for (unsigned count = 1; count <= 10; ++count) {
        const Ja2TacticalLayout crew = ja2_tactical_crew_layout(wing, count, false);
        assert((crew.buttons[JA2_TACTICAL_SELECT_MERC].w != 0) == (count == 1));
        assert((crew.buttons[JA2_TACTICAL_PREV_MERC].w != 0) == (count > 1));
        assert((crew.buttons[JA2_TACTICAL_NEXT_MERC].w != 0) == (count > 1));
        assert(crew.buttons[JA2_TACTICAL_OPEN_INVENTORY].w > 0);
        assert(!crew.buttons[JA2_TACTICAL_CLOSE_INVENTORY].w);
        const Ja2TacticalLayout inventory = ja2_tactical_crew_layout(wing, count, true);
        const Ja2TacticalRect close = inventory.buttons[JA2_TACTICAL_CLOSE_INVENTORY];
        assert(!inventory.buttons[JA2_TACTICAL_OPEN_INVENTORY].w);
        assert(!inventory.buttons[JA2_TACTICAL_NEXT_MERC].w);
        assert(ja2_tactical_hit(&inventory, close.x, close.y) == JA2_TACTICAL_CLOSE_INVENTORY);
    }
    for (int slots = 6; slots <= 10; slots += 2) {
        Ja2TacticalLayout wide = ja2_tactical_layout(1920, 1080, 448, 960);
        const Ja2TacticalRect original = wide.buttons[JA2_TACTICAL_NEXT];
        const Ja2TacticalRect stance = wide.buttons[JA2_TACTICAL_STAND];
        Ja2TacticalRect gap = ja2_tactical_roster_gap(1024, slots);
        gap.x += 448;
        gap.y += 960;
        assert(ja2_tactical_place_roster_target(&wide, gap, 64, 51) == (slots < 10));
        if (slots == 10) {
            assert(ja2_tactical_hit(&wide, original.x, original.y) == JA2_TACTICAL_NEXT);
            assert(ja2_tactical_hit(&wide, gap.x, gap.y) == JA2_TACTICAL_NONE);
            continue;
        }
        assert(wide.buttons[JA2_TACTICAL_AIM].w >= 64 && wide.buttons[JA2_TACTICAL_FIRE].w >= 51);
        for (int action = JA2_TACTICAL_NEXT; action <= JA2_TACTICAL_FIRE; ++action) {
            const Ja2TacticalRect button = wide.buttons[action];
            assert(button.x >= gap.x && button.x + button.w <= gap.x + gap.w);
            assert(button.y >= gap.y && button.y + button.h <= gap.y + gap.h);
            assert(ja2_tactical_hit(&wide, button.x, button.y) == (Ja2TacticalAction)action);
        }
        assert(wide.shot_passage.x >= wide.buttons[JA2_TACTICAL_FIRE_MODE].x +
                                      wide.buttons[JA2_TACTICAL_FIRE_MODE].w);
        assert(wide.shot_passage.x + wide.shot_passage.w <= gap.x + gap.w);
        assert(wide.shot_passage.y > wide.buttons[JA2_TACTICAL_FIRE].y);
        assert(ja2_tactical_hit(&wide, wide.shot_passage.x, wide.shot_passage.y) == JA2_TACTICAL_BACKGROUND);
        assert(ja2_tactical_hit(&wide, original.x, original.y) == JA2_TACTICAL_NONE);
        assert(ja2_tactical_hit(&wide, stance.x, stance.y) == JA2_TACTICAL_STAND);
        assert(ja2_tactical_hit(&wide, gap.x - 1, gap.y + 40) == JA2_TACTICAL_NONE);
        assert(ja2_tactical_hit(&wide, gap.x + gap.w, gap.y + 40) == JA2_TACTICAL_NONE);
    }
    Ja2TacticalLayout hd = ja2_tactical_layout(1280, 720, 240, 600);
    assert(hd.target.h == 20 && hd.target.y == hd.shot_passage.y);
    assert(hd.target.y + hd.target.h < hd.buttons[JA2_TACTICAL_NEXT].y);
    assert(hd.field.w && hd.field.x + hd.field.w == hd.left.x);
    assert(ja2_tactical_hit(&hd, hd.field.x, hd.field.y) == JA2_TACTICAL_BACKGROUND);
    assert(hd.buttons[JA2_TACTICAL_RELOAD].w >= 90);
    assert(hd.buttons[JA2_TACTICAL_GEAR].y + hd.buttons[JA2_TACTICAL_GEAR].h <= 720);
    assert(ja2_tactical_place_roster_target(&hd, ja2_tactical_roster_gap(800, 6), 64, 51));
    assert(hd.buttons[JA2_TACTICAL_AIM].y > hd.buttons[JA2_TACTICAL_NEXT].y);
    Ja2TacticalLayout with_gear = dock;
    ja2_tactical_gear_menu(&with_gear, JA2_TACTICAL_BUTTON(JA2_TACTICAL_DRINK), true, false);
    assert(with_gear.gear.w > 0);
    ja2_tactical_show_aid(&with_gear, true, true);
    const Ja2TacticalRect bandage = with_gear.buttons[JA2_TACTICAL_AID_ALLY];
    assert(bandage.w > 0 && bandage.y + bandage.h < with_gear.gear.y);
    const Ja2TacticalSidebarWidths short_labels = {30, 31};
    Ja2TacticalLayout side = ja2_tactical_sidebar_layout(96, 362, short_labels, false);
    assert(side.field_details.w == side.left.w);
    for (Ja2TacticalAction action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_FIRE; ++action) {
        const Ja2TacticalRect button = side.buttons[action];
        assert(button.w > 0 && button.x + button.w <= side.left.w && button.y + button.h <= side.left.h);
        assert(ja2_tactical_hit(&side, button.x + button.w / 2, button.y + button.h / 2) == action);
    }
    assert(side.buttons[JA2_TACTICAL_STEALTH].y == side.buttons[JA2_TACTICAL_PRONE].y);
    assert(side.buttons[JA2_TACTICAL_STEALTH].y + side.buttons[JA2_TACTICAL_STEALTH].h <
           side.buttons[JA2_TACTICAL_RELOAD].y);
    assert(side.target.y + side.target.h == side.shot_passage.y);
    assert(side.shot_passage.y + side.shot_passage.h < side.buttons[JA2_TACTICAL_NEXT].y);
    Ja2TacticalRect status = side.reload_status;
    Ja2TacticalRect magazine = side.magazine;
    ja2_tactical_fit_magazine(&status, &magazine, 37);
    assert(magazine.w == 43 && magazine.x + magazine.w == side.magazine.x + side.magazine.w);
    assert(status.x + status.w < magazine.x);
    assert(ja2_tactical_hit(&side, side.shot_passage.x, side.shot_passage.y) == JA2_TACTICAL_BACKGROUND);
    ja2_tactical_sidebar_extras(&side, JA2_TACTICAL_BUTTON(JA2_TACTICAL_AID_SELF) | JA2_TACTICAL_BUTTON(JA2_TACTICAL_DRINK));
    assert(side.buttons[JA2_TACTICAL_AID_SELF].w && !side.buttons[JA2_TACTICAL_DRINK].w);
    assert(side.buttons[JA2_TACTICAL_AID_SELF].y > side.buttons[JA2_TACTICAL_FIRE].y);
    const int min_height = ja2_tactical_sidebar_min_height(96, short_labels, false);
    Ja2TacticalLayout peaceful = ja2_tactical_sidebar_layout(96, min_height, short_labels, false);
    ja2_tactical_show_targets(&peaceful, 0);
    ja2_tactical_sidebar_extras(&peaceful, JA2_TACTICAL_BUTTON(JA2_TACTICAL_PERSONAL));
    const Ja2TacticalRect personal_button = peaceful.buttons[JA2_TACTICAL_PERSONAL];
    assert(personal_button.w && personal_button.y + personal_button.h <= min_height);
    assert(personal_button.y >= peaceful.target.y + peaceful.target.h);
    assert(ja2_tactical_hit(&peaceful, personal_button.x + 3, personal_button.y + 3) == JA2_TACTICAL_PERSONAL);

    const Ja2TacticalLayout narrow = ja2_tactical_sidebar_layout(70, 296, short_labels, false);
    assert(narrow.left.w == 0);

    const Ja2TacticalSidebarWidths long_labels = {43, 48};
    const int tall_rail = ja2_tactical_sidebar_min_height(96, long_labels, false);
    assert(tall_rail > JA2_TACTICAL_SIDEBAR_MIN_HEIGHT);
    assert(!ja2_tactical_sidebar_layout(96, tall_rail - 1, long_labels, false).left.w);
    Ja2TacticalLayout stacked = ja2_tactical_sidebar_layout(96, tall_rail + 38, long_labels, false);
    const Ja2TacticalRect loud = stacked.buttons[JA2_TACTICAL_STEALTH];
    const Ja2TacticalRect reload = stacked.buttons[JA2_TACTICAL_RELOAD];
    const Ja2TacticalRect aim_button = stacked.buttons[JA2_TACTICAL_AIM];
    const Ja2TacticalRect fire = stacked.buttons[JA2_TACTICAL_FIRE];
    assert(loud.y + loud.h <= reload.y && reload.w >= 72);
    assert(aim_button.y + aim_button.h <= fire.y && aim_button.w >= long_labels.aim && fire.w >= long_labels.fire);
    assert(ja2_tactical_hit(&stacked, reload.x + reload.w / 2, reload.y + reload.h / 2) == JA2_TACTICAL_RELOAD);
    assert(ja2_tactical_hit(&stacked, fire.x + fire.w / 2, fire.y + fire.h / 2) == JA2_TACTICAL_FIRE);
    ja2_tactical_sidebar_extras(&stacked, JA2_TACTICAL_BUTTON(JA2_TACTICAL_AID_SELF));
    assert(stacked.buttons[JA2_TACTICAL_AID_SELF].w && stacked.buttons[JA2_TACTICAL_AID_SELF].y > fire.y + fire.h);
    const Ja2TacticalLayout roomier = ja2_tactical_sidebar_layout(120, tall_rail, long_labels, false);
    assert(roomier.buttons[JA2_TACTICAL_RELOAD].y > roomier.buttons[JA2_TACTICAL_STEALTH].y);
    assert(roomier.buttons[JA2_TACTICAL_AIM].y == roomier.buttons[JA2_TACTICAL_FIRE].y);
    assert(roomier.buttons[JA2_TACTICAL_FIRE].w >= long_labels.fire);
    Ja2TacticalLayout docked = ja2_tactical_sidebar_layout(96, 300, long_labels, true);
    assert(docked.left.w && !docked.sidebar_target.w);
    assert(!docked.buttons[JA2_TACTICAL_NEXT].w && !docked.buttons[JA2_TACTICAL_FIRE].w);
    ja2_tactical_sidebar_extras(&docked, JA2_TACTICAL_BUTTON(JA2_TACTICAL_AID_SELF));
    assert(docked.buttons[JA2_TACTICAL_AID_SELF].w && docked.sidebar_extras.y > docked.sidebar_weapon.y);

    Ja2TacticalLayout layout = ja2_tactical_layout(640, 480, 0, 360);
    assert(layout.buttons[JA2_TACTICAL_STAND].x >= 0);
    assert(layout.buttons[JA2_TACTICAL_FIRE].x + layout.buttons[JA2_TACTICAL_FIRE].w <= 640);
    assert(layout.buttons[JA2_TACTICAL_FIRE].y + layout.buttons[JA2_TACTICAL_FIRE].h <= 360);
    assert(ja2_tactical_popup_bottom(&layout, 270, 78, 360) == layout.right.y);
    assert(ja2_tactical_popup_bottom(&layout, 582, 50, 360) == 360);
    const Ja2TacticalRect feedback = {194, 150, 252, 56};
    assert(ja2_tactical_popup_clear_y((Ja2TacticalRect){262, 126, 78, 76}, feedback, 306) == 74);
    assert(ja2_tactical_popup_clear_y((Ja2TacticalRect){262, 186, 78, 76}, feedback, 306) == 206);
    assert(ja2_tactical_popup_clear_y((Ja2TacticalRect){492, 126, 78, 76}, feedback, 306) == 126);
    assert(ja2_tactical_popup_clear_y((Ja2TacticalRect){262, 42, 78, 76},
        (Ja2TacticalRect){194, 40, 252, 56}, 306) == 96);
    Ja2TacticalLayout mid = ja2_tactical_layout(1280, 720, 128, 600);
    assert(mid.left.x + mid.left.w == 128 && mid.left.y == 600);
    assert(mid.buttons[JA2_TACTICAL_AIM].y > mid.buttons[JA2_TACTICAL_NEXT].y);
    assert(mid.buttons[JA2_TACTICAL_RELOAD].x + mid.buttons[JA2_TACTICAL_RELOAD].w <= mid.magazine.x);
    Ja2TacticalLayout closed = ja2_tactical_layout(640, 480, 0, 360);
    assert(closed.buttons[JA2_TACTICAL_GEAR].w > 0);
    assert(closed.buttons[JA2_TACTICAL_DRINK].w == 0);
    Ja2TacticalLayout tools = closed;
    ja2_tactical_gear_menu(&tools, JA2_TACTICAL_BUTTON(JA2_TACTICAL_DRINK), true, false);
    assert(tools.gear.y + tools.gear.h <= closed.left.y);
    assert(ja2_tactical_popup_bottom(&tools, tools.gear.x, 78, 360) == tools.gear.y);
    assert(ja2_tactical_hit(&tools, tools.buttons[JA2_TACTICAL_DRINK].x, tools.buttons[JA2_TACTICAL_DRINK].y) == JA2_TACTICAL_DRINK);
    assert(ja2_tactical_hit(&closed, tools.buttons[JA2_TACTICAL_DRINK].x, tools.buttons[JA2_TACTICAL_DRINK].y) == JA2_TACTICAL_NONE);

    Ja2TacticalLayout empty = closed;
    ja2_tactical_gear_menu(&empty, 0, false, false);
    assert(empty.buttons[JA2_TACTICAL_GEAR].w == 0);

    const uint32_t owned = JA2_TACTICAL_BUTTON(JA2_TACTICAL_DRINK) |
        JA2_TACTICAL_BUTTON(JA2_TACTICAL_CAMO) | JA2_TACTICAL_BUTTON(JA2_TACTICAL_PERSONAL);
    Ja2TacticalLayout equipped = closed;
    ja2_tactical_gear_menu(&equipped, owned, true, false);
    Ja2TacticalRect more = equipped.buttons[JA2_TACTICAL_PERSONAL];
    assert(more.y >= equipped.gear.y && more.y + more.h <= equipped.gear.y + equipped.gear.h);
    assert(ja2_tactical_hit(&equipped, more.x + 1, more.y + 1) == JA2_TACTICAL_PERSONAL);
    assert(equipped.buttons[JA2_TACTICAL_DRINK].w > 0);
    assert(equipped.buttons[JA2_TACTICAL_OPTICS].w == 0);
    assert(equipped.buttons[JA2_TACTICAL_CAMO].y == equipped.buttons[JA2_TACTICAL_DRINK].y + 27);
    assert(equipped.buttons[JA2_TACTICAL_PERSONAL_FIRST].w == 0);

    Ja2TacticalLayout personal = closed;
    ja2_tactical_gear_menu(&personal, owned, true, true);
    assert(personal.buttons[JA2_TACTICAL_DRINK].w == 0);
    assert(personal.buttons[JA2_TACTICAL_NEXT_MERC].w == 0);
    assert(personal.gear.x == equipped.gear.x && personal.gear.y + personal.gear.h == equipped.gear.y + equipped.gear.h);
    for (int i = JA2_TACTICAL_PERSONAL_FIRST; i <= JA2_TACTICAL_PERSONAL_LAST; ++i) {
        const Ja2TacticalRect choice = personal.buttons[i];
        assert(choice.x + choice.w <= personal.gear.x + personal.gear.w);
        assert(ja2_tactical_hit(&personal, choice.x + 1, choice.y + 1) == (Ja2TacticalAction)i);
    }
    const Ja2TacticalRect back = personal.buttons[JA2_TACTICAL_PERSONAL_BACK];
    const Ja2TacticalRect prev = personal.buttons[JA2_TACTICAL_PERSONAL_PREV];
    const Ja2TacticalRect more_choices = personal.buttons[JA2_TACTICAL_PERSONAL_NEXT];
    assert(ja2_tactical_hit(&personal, back.x + 1, back.y + 1) == JA2_TACTICAL_PERSONAL_BACK);
    assert(ja2_tactical_hit(&personal, prev.x + 1, prev.y + 1) == JA2_TACTICAL_PERSONAL_PREV);
    assert(ja2_tactical_hit(&personal, more_choices.x + 1, more_choices.y + 1) == JA2_TACTICAL_PERSONAL_NEXT);

    Ja2TacticalGearFacts gear = {0};
    assert(ja2_tactical_gear_status(gear) == JA2_GEAR_MISSING);
    gear.present = true;
    assert(ja2_tactical_gear_status(gear) == JA2_GEAR_UNUSABLE);
    gear.usable = true;
    assert(ja2_tactical_gear_status(gear) == JA2_GEAR_BLOCKED);
    gear.compatible = true;
    assert(ja2_tactical_gear_status(gear) == JA2_GEAR_DONE);
    gear.needed = true;
    assert(ja2_tactical_gear_status(gear) == JA2_GEAR_NO_AP);
    gear.enough_ap = true;
    assert(ja2_tactical_gear_status(gear) == JA2_GEAR_READY);
    const int normal[4] = {100, 0, 0, 0};
    const int mixed[4] = {50, 50, 0, 0};
    const int covered[4] = {0, 20, 0, 0};
    assert(ja2_tactical_camo_will_add(normal, covered, 20, 10, true));
    assert(!ja2_tactical_camo_will_add(normal, covered, 20, 10, false));
    assert(!ja2_tactical_camo_will_add(mixed, covered, 20, 10, true));
    assert(!ja2_tactical_camo_will_add(mixed, covered, 30, 1, false));
    const int concentrated[4] = {200, 0, 0, 0};
    assert(!ja2_tactical_camo_will_add(concentrated, covered, 1, 10, true));
    Ja2TacticalLayout wide = ja2_tactical_layout(1920, 1080, 448, 960);
    assert(wide.buttons[JA2_TACTICAL_RELOAD].x + wide.buttons[JA2_TACTICAL_RELOAD].w <= 448);
    assert(wide.buttons[JA2_TACTICAL_NEXT].x >= 1472);
    assert(wide.buttons[JA2_TACTICAL_NEXT].y >= 960);
    assert(wide.buttons[JA2_TACTICAL_FIRE_MODE].w > 0);
    assert(wide.buttons[JA2_TACTICAL_NEXT_MERC].w > 0);
    Ja2TacticalLayout wide_command = wide;
    ja2_tactical_gear_menu(&wide_command, JA2_TACTICAL_BUTTON(JA2_TACTICAL_NEXT_MERC), true, false);
    assert(wide_command.buttons[JA2_TACTICAL_GEAR].w == 0);
    assert(wide_command.buttons[JA2_TACTICAL_NEXT_MERC].w > 0);
    assert(mid.buttons[JA2_TACTICAL_FIRE_MODE].w == 0);
    ja2_tactical_gear_menu(&mid, JA2_TACTICAL_BUTTON(JA2_TACTICAL_NEXT_MERC), true, false);
    assert(mid.buttons[JA2_TACTICAL_FIRE_MODE].w == 0);
    mid = ja2_tactical_layout(1280, 720, 128, 600);
    ja2_tactical_gear_menu(&mid, JA2_TACTICAL_BUTTON(JA2_TACTICAL_FIRE_MODE) |
        JA2_TACTICAL_BUTTON(JA2_TACTICAL_NEXT_MERC), true, false);
    assert(mid.buttons[JA2_TACTICAL_FIRE_MODE].w > 0);
    const Ja2TacticalRect next_merc = mid.buttons[JA2_TACTICAL_NEXT_MERC];
    assert(ja2_tactical_hit(&mid, next_merc.x, next_merc.y) == JA2_TACTICAL_NEXT_MERC);
    for (int i = JA2_TACTICAL_STAND; i <= JA2_TACTICAL_PRONE; ++i) {
        const Ja2TacticalRect posture = wide.buttons[i];
        assert(posture.x + posture.w <= wide.left.x && posture.y > wide.left.y);
        assert(ja2_tactical_hit(&wide, posture.x + posture.w / 2, posture.y + posture.h / 2) == (Ja2TacticalAction)i);
        const Ja2TacticalAction old = ja2_tactical_hit(&wide, wide.left.x + 19 + (i - JA2_TACTICAL_STAND) * 32, 996);
        assert(old < JA2_TACTICAL_STAND || old > JA2_TACTICAL_PRONE);
        assert(mid.buttons[i].x >= mid.left.x);
    }
    assert(wide.buttons[JA2_TACTICAL_AID_SELF].w == 0);
    ja2_tactical_show_aid(&wide, true, true);
    Ja2TacticalRect self = wide.buttons[JA2_TACTICAL_AID_SELF];
    Ja2TacticalRect ally = wide.buttons[JA2_TACTICAL_AID_ALLY];
    assert(self.y + self.h <= wide.right.y);
    assert(self.x >= wide.right.x && self.x + self.w <= ally.x);
    assert(ja2_tactical_hit(&wide, ally.x, ally.y) == JA2_TACTICAL_AID_ALLY);
    ja2_tactical_show_aid(&mid, true, true);
    self = mid.buttons[JA2_TACTICAL_AID_SELF];
    ally = mid.buttons[JA2_TACTICAL_AID_ALLY];
    assert(self.w >= 100 && ally.w >= 100);
    assert(self.y + self.h <= ally.y && ally.y + ally.h <= mid.right.y);
    ja2_tactical_show_aid(&closed, false, true);
    assert(closed.buttons[JA2_TACTICAL_AID_SELF].w == 0);
    ally = closed.buttons[JA2_TACTICAL_AID_ALLY];
    assert(ja2_tactical_hit(&closed, ally.x, ally.y) == JA2_TACTICAL_AID_ALLY);

    Ja2TacticalPress press = {0};
    Ja2TacticalRect quiet = layout.buttons[JA2_TACTICAL_STEALTH];
    assert(ja2_tactical_press(&press, JA2_TACTICAL_DOWN, JA2_TACTICAL_STEALTH, 7).consumed);
    assert(ja2_tactical_press(&press, JA2_TACTICAL_MOVE, JA2_TACTICAL_NONE, 7).consumed);
    assert(ja2_tactical_press(&press, JA2_TACTICAL_UP, JA2_TACTICAL_STEALTH, 7).action == JA2_TACTICAL_NONE);
    assert(ja2_tactical_press(&press, JA2_TACTICAL_DOWN, JA2_TACTICAL_STEALTH, 7).consumed);
    assert(!ja2_tactical_press(&press, JA2_TACTICAL_UP, JA2_TACTICAL_STEALTH, 8).consumed);
    assert(ja2_tactical_press(&press, JA2_TACTICAL_UP, JA2_TACTICAL_STEALTH, 7).action == JA2_TACTICAL_STEALTH);
    assert(ja2_tactical_press(&press, JA2_TACTICAL_UP, JA2_TACTICAL_STEALTH, 7).action == JA2_TACTICAL_NONE);
    assert(ja2_tactical_hit(&layout, quiet.x, quiet.y) == JA2_TACTICAL_STEALTH);
    assert(ja2_tactical_hit(&layout, quiet.x, quiet.y - 1) == JA2_TACTICAL_BACKGROUND);

    Ja2TacticalAim aim = {0};
    Ja2TacticalIdentity identity = { .actor = 7, .target = 12, .weapon = 42, .item = 123 };
    assert(!ja2_tactical_fire_ready(&aim, &identity, true, true));
    ja2_tactical_select(&aim, &identity);
    assert(!ja2_tactical_fire_ready(&aim, &identity, true, true));
    ja2_tactical_confirm(&aim, 2);
    assert(ja2_tactical_fire_ready(&aim, &identity, true, true));
    assert(!ja2_tactical_fire_ready(&aim, &identity, true, false));
    assert(!ja2_tactical_fire_ready(&aim, &identity, false, true));
    Ja2TacticalIdentity changed = identity;
    changed.weapon = 53;
    assert(!ja2_tactical_fire_ready(&aim, &changed, true, true));
    ja2_tactical_consume_fire(&aim);
    assert(!ja2_tactical_fire_ready(&aim, &identity, true, true));
    assert(aim.have_target);
    ja2_tactical_confirm(&aim, 0);
    changed = identity;
    changed.target = 9;
    ja2_tactical_select(&aim, &changed);
    assert(!ja2_tactical_fire_ready(&aim, &changed, true, true));
    ja2_tactical_confirm(&aim, 0);
    ja2_tactical_sync(&aim, &changed, false);
    assert(!aim.have_target);
    return 0;
}
