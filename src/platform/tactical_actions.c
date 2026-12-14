#include "tactical_actions.h"
#include "tactical_roster.h"

static Ja2TacticalRect rect(int x, int y, int width, int height)
{
    return (Ja2TacticalRect){x, y, width, height};
}

static int split_aim_and_fire(int available, int aim, int fire)
{
    if (aim + fire > available)
        return 0;
    int aim_width = available / 2;
    if (aim_width < aim)
        aim_width = aim;
    if (available - aim_width < fire)
        aim_width = available - fire;
    return aim_width;
}

void ja2_tactical_fit_aim_buttons(Ja2TacticalLayout *layout, int aim_label_width, int fire_label_width)
{
    Ja2TacticalRect *aim = &layout->buttons[JA2_TACTICAL_AIM];
    Ja2TacticalRect *fire = &layout->buttons[JA2_TACTICAL_FIRE];
    if (!aim->w || !fire->w || aim->y != fire->y ||
        (aim->w >= aim_label_width && fire->w >= fire_label_width))
        return;
    const int available = aim->w + fire->w;
    const int adjusted = split_aim_and_fire(available, aim_label_width, fire_label_width);
    if (!adjusted)
        return;
    fire->x += adjusted - aim->w;
    aim->w = adjusted;
    fire->w = available - adjusted;
}

void ja2_tactical_fit_magazine(Ja2TacticalRect *status, Ja2TacticalRect *magazine, int count_width)
{
    const int padding = 6;
    if (magazine->w <= 0 || count_width + padding <= magazine->w ||
        status->y != magazine->y || status->x + status->w > magazine->x || status->w <= padding)
        return;

    int extra = count_width + padding - magazine->w;
    if (extra > status->w - padding)
        extra = status->w - padding;
    status->w -= extra;
    magazine->x -= extra;
    magazine->w += extra;
}

Ja2TacticalLayout ja2_tactical_layout(int width, int height, int hud_x, int hud_y)
{
    Ja2TacticalLayout layout = {0};
    const int left_width = 220;
    const int right_width = 240;
    const int status_height = 18;
    const int button_height = 30;
    const int strip_height = button_height + status_height + 6;

    if (width < left_width + right_width + 116 || hud_y < strip_height || hud_y >= height)
        return layout;

    if (hud_x >= 116 && hud_x < right_width && height - hud_y >= 82) {
        const int left = hud_x - 116;
        const int right = width - hud_x;
        layout.left = rect(left, hud_y, 116, 82);
        layout.right = rect(right, hud_y, 116, 82);
        layout.reload_status = rect(left + 4, hud_y + 3, 108, 16);
        layout.target = rect(right + 4, hud_y + 3, 108, 16);
        for (int i = JA2_TACTICAL_STAND; i <= JA2_TACTICAL_STEALTH; i++)
            layout.buttons[i] = rect(left + 4 + (i - JA2_TACTICAL_STAND) * 27, hud_y + 21, 26, 28);
        layout.buttons[JA2_TACTICAL_RELOAD] = rect(left + 4, hud_y + 51, 72, 27);
        layout.magazine = rect(left + 79, hud_y + 51, 33, 27);
        layout.buttons[JA2_TACTICAL_NEXT] = rect(right + 4, hud_y + 21, 108, 28);
        layout.buttons[JA2_TACTICAL_AIM] = rect(right + 4, hud_y + 51, 53, 27);
        layout.buttons[JA2_TACTICAL_FIRE] = rect(right + 59, hud_y + 51, 53, 27);
        if (height - hud_y >= 104)
            layout.shot_passage = rect(right + 4, hud_y + 82, 108, 18);
        if (height - hud_y >= 113)
            layout.buttons[JA2_TACTICAL_GEAR] = rect(left + 4, hud_y + 86, 108, 27);
        return layout;
    }

    int left_x = 6;
    int right_x = left_x + left_width + 4;
    int y = hud_y - strip_height;
    if (hud_x >= right_width && height - hud_y >= strip_height + 4) {
        left_x = hud_x - left_width;
        right_x = width - hud_x;
        y = hud_y;
    }

    layout.left = rect(left_x, y, left_width, strip_height);
    layout.right = rect(right_x, y, right_width, strip_height);
    const int button_y = y + status_height + 3;
    for (int i = JA2_TACTICAL_STAND; i <= JA2_TACTICAL_STEALTH; i++)
        layout.buttons[i] = rect(left_x + 4 + (i - JA2_TACTICAL_STAND) * 32, button_y, 30, button_height);
    layout.buttons[JA2_TACTICAL_RELOAD] = rect(left_x + 134, button_y, 82, button_height);
    layout.magazine = rect(left_x + 134, y + 3, 82, status_height - 2);
    layout.reload_status = rect(left_x + 4, y + 3, 127, status_height - 2);

    const int target_y = y + 2;
    const int target_height = 20;
    const int combat_y = target_y + target_height + 2;
    for (int i = JA2_TACTICAL_NEXT; i <= JA2_TACTICAL_FIRE; i++)
        layout.buttons[i] = rect(right_x + 4 + (i - JA2_TACTICAL_NEXT) * 78,
                                 combat_y, 76, y + strip_height - combat_y - 3);
    layout.target = rect(right_x + 4, target_y, right_width - 8, target_height);
    layout.shot_passage = rect(right_x + right_width - 100, target_y, 96, target_height);
    const bool side = y == hud_y;
    if (!side || height - y >= strip_height + 31)
        layout.buttons[JA2_TACTICAL_GEAR] = side ?
            rect(left_x + 4, y + strip_height + 4, 104, 27) :
            rect(right_x + right_width + 4, button_y, 104, 27);
    if (side && left_x >= 213 && height - y >= 110) {
        const int compass_width = 134;
        const int details_width = left_x - compass_width;
        const int details_height = height - y < 120 ? height - y : 120;
        layout.field_details = rect(compass_width, y, details_width, details_height);
        const int available = (details_width - 8) / 3;
        const int posture_width = available < 28 ? available : 28;
        const int posture_x = compass_width + (details_width - (3 * posture_width + 4)) / 2;
        const int posture_y = y + details_height - 44;
        for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_PRONE; ++action)
            layout.buttons[action] = rect(posture_x + (action - JA2_TACTICAL_STAND) * (posture_width + 2),
                                          posture_y, posture_width, 27);
        layout.buttons[JA2_TACTICAL_STEALTH].x = left_x + 4;
        layout.buttons[JA2_TACTICAL_RELOAD] = rect(left_x + 44, button_y, left_width - 48, button_height);
        layout.buttons[JA2_TACTICAL_NEXT_MERC] = rect(left_x + 112, y + strip_height + 4, 104, 27);
        layout.buttons[JA2_TACTICAL_FIRE_MODE] = rect(right_x + 4, y + strip_height + 4, 104, 27);
    } else if (side && height - y >= JA2_WIDE_ROSTER_HEIGHT) {
        const int compass_width = 134;
        const int controls_width = hud_x - compass_width;
        const int inner = controls_width - 8;
        const int x = compass_width + 4;
        const int pitch = inner / 4;
        const int posture_x = x + (inner % 4) / 2;
        layout.field = rect(0, y, compass_width, JA2_WIDE_ROSTER_HEIGHT);
        layout.left = rect(compass_width, y, controls_width, JA2_WIDE_ROSTER_HEIGHT);
        layout.reload_status = rect(x, y + 3, inner - 36, 16);
        layout.magazine = rect(x + inner - 34, y + 3, 34, 16);
        for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_STEALTH; ++action)
            layout.buttons[action] = rect(posture_x + (action - JA2_TACTICAL_STAND) * pitch,
                                          y + 32, pitch - 2, 27);
        layout.buttons[JA2_TACTICAL_RELOAD] = rect(x, y + 62, inner, 25);
        layout.buttons[JA2_TACTICAL_GEAR] = rect(x, y + 90, inner, 25);
    }
    return layout;
}

Ja2TacticalRect ja2_tactical_roster_gap(int width, int slots)
{
    if ((width != 800 && width != 1024) || (slots != 6 && slots != 8 && slots != 10))
        return (Ja2TacticalRect){0};
    const int x = JA2_ROSTER_LEFT_EDGE + slots * JA2_ROSTER_SLOT_PITCH + 4;
    const int end = width - JA2_ROSTER_CONTROL_WIDTH - 4;
    // Keep the artwork's top and bottom lips outside the interactive field.
    return end > x ? rect(x, 6, end - x, JA2_WIDE_ROSTER_HEIGHT - 12) : rect(0, 0, 0, 0);
}

Ja2TacticalLayout ja2_tactical_gap_layout(Ja2TacticalRect gap, int aim_label_width, int fire_label_width)
{
    Ja2TacticalLayout layout = {0};
    if (gap.w < 200 || gap.h < 108)
        return layout;
    const int margin = 4;
    const int field_width = gap.w >= 360 ? 116 : 0;
    const int left = gap.x + margin + (field_width ? field_width + margin : 0);
    const int end = gap.x + gap.w - margin;
    const int left_width = (end - left - margin) / 2;
    const int right = left + left_width + margin;
    const int right_width = end - right;
    const int y = gap.y;
    const int first = y + 29;
    const int second = y + 56;
    const int third = y + 82;
    layout.roster_gap = gap;
    if (field_width)
        layout.field = rect(gap.x + margin, y, field_width, gap.h);
    layout.left = rect(left, y, left_width, gap.h);
    layout.right = rect(right, y, right_width, gap.h);
    const int posture_pitch = left_width / 4;
    const int posture_start = left + (left_width - 4 * posture_pitch) / 2;
    for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_STEALTH; ++action)
        layout.buttons[action] = rect(posture_start + (action - JA2_TACTICAL_STAND) * posture_pitch,
            first, posture_pitch - 2, 25);
    layout.reload_status = rect(left, y + 3, left_width - 36, 13);
    layout.magazine = rect(left + left_width - 34, y + 3, 34, 13);
    layout.target = rect(right, y + 3, right_width, 24);
    layout.shot_passage = rect(right, third, right_width, 24);
    layout.buttons[JA2_TACTICAL_RELOAD] = rect(left, second, left_width, 24);
    layout.buttons[JA2_TACTICAL_GEAR] = rect(left, third, left_width, 24);
    layout.buttons[JA2_TACTICAL_NEXT] = rect(right, first, right_width, 25);
    const int aim_width = (right_width - margin) / 2;
    layout.buttons[JA2_TACTICAL_AIM] = rect(right, second, aim_width, 24);
    layout.buttons[JA2_TACTICAL_FIRE] = rect(right + aim_width + margin, second, right_width - aim_width - margin, 24);
    ja2_tactical_fit_aim_buttons(&layout, aim_label_width, fire_label_width);
    return layout;
}

bool ja2_tactical_place_roster_target(Ja2TacticalLayout *layout, Ja2TacticalRect gap,
                                      int aim_label_width, int fire_label_width)
{
    const int margin = 4;
    const int width = gap.w - 2 * margin;
    if (width < 108 || gap.h < 108)
        return false;

    const int next_width = width >= 272 ? width / 3 : width;
    const int pair_width = width - margin - (next_width < width ? next_width + margin : 0);
    const int aim_width = split_aim_and_fire(pair_width, aim_label_width, fire_label_width);
    if (!aim_width)
        return false;

    const int x = gap.x + margin;
    const int y = gap.y;
    const bool single_row = next_width < width;
    const int aim_x = single_row ? x + next_width + margin : x;
    const int aim_y = y + (single_row ? 29 : 56);
    const int button_height = single_row ? 30 : 24;
    layout->roster_gap = gap;
    layout->target_in_roster = true;
    layout->target = rect(x, y + 3, width, 24);
    layout->shot_passage = rect(x, y + 82, width, 24);
    layout->buttons[JA2_TACTICAL_NEXT] = rect(x, y + 29, next_width, button_height);
    layout->buttons[JA2_TACTICAL_AIM] = rect(aim_x, aim_y, aim_width, button_height);
    layout->buttons[JA2_TACTICAL_FIRE] = rect(aim_x + aim_width + margin, aim_y,
                                            pair_width - aim_width, button_height);
    if (layout->buttons[JA2_TACTICAL_FIRE_MODE].w) {
        const int mode_width = single_row ? next_width : (width - margin) / 2;
        layout->buttons[JA2_TACTICAL_FIRE_MODE] = rect(x, y + 82, mode_width, 24);
        layout->shot_passage.x += mode_width + margin;
        layout->shot_passage.w -= mode_width + margin;
    }
    return true;
}

static Ja2TacticalLayout sidebar_controls(int width, Ja2TacticalSidebarWidths labels, bool target_docked)
{
    Ja2TacticalLayout layout = {0};
    if (width < 90)
        return layout;

    const int inset = 5;
    const int inner = width - 2 * inset;
    const int gap = 3;
    int stance_width = (inner - 3 * gap) / 4;
    if (stance_width > 28)
        stance_width = 28;
    const int stance_x = (width - 4 * stance_width - 3 * gap) / 2;
    const int field_height = 124;
    const int weapon_y = field_height + 4;
    const int stance_y = weapon_y + 16;
    const int reload_y = stance_y + 44;
    const int weapon_bottom = reload_y + 25 + inset;
    layout.field_details = rect(0, 0, width, field_height);
    layout.sidebar_weapon = rect(0, weapon_y, width, weapon_bottom - weapon_y);
    for (int action = JA2_TACTICAL_STAND; action <= JA2_TACTICAL_STEALTH; ++action)
        layout.buttons[action] = rect(stance_x + (action - JA2_TACTICAL_STAND) * (stance_width + gap),
                                      stance_y, stance_width, 24);
    layout.reload_status = rect(inset, stance_y + 26, inner - 35, 16);
    layout.magazine = rect(inset + inner - 34, stance_y + 26, 34, 16);
    layout.buttons[JA2_TACTICAL_RELOAD] = rect(inset, reload_y, inner, 25);

    if (target_docked) {
        layout.left = rect(0, 0, width, weapon_bottom);
        return layout;
    }

    const int target_panel_y = weapon_bottom + 4;
    const int target_y = target_panel_y + inset;
    layout.target = rect(inset, target_y, inner, 26);
    layout.shot_passage = rect(inset, target_y + 26, inner, 13);
    layout.buttons[JA2_TACTICAL_NEXT] = rect(inset, target_y + 42, inner, 23);
    const int aim_y = target_y + 68;
    const int aim_width = split_aim_and_fire(inner - gap, labels.aim, labels.fire);
    if (aim_width) {
        layout.buttons[JA2_TACTICAL_AIM] = rect(inset, aim_y, aim_width, 24);
        layout.buttons[JA2_TACTICAL_FIRE] = rect(inset + aim_width + gap, aim_y, inner - aim_width - gap, 24);
    } else {
        layout.buttons[JA2_TACTICAL_AIM] = rect(inset, aim_y, inner, 24);
        layout.buttons[JA2_TACTICAL_FIRE] = rect(inset, aim_y + 27, inner, 24);
    }
    const Ja2TacticalRect fire = layout.buttons[JA2_TACTICAL_FIRE];
    const int target_bottom = fire.y + fire.h + inset;
    layout.sidebar_target = rect(0, target_panel_y, width, target_bottom - target_panel_y);
    layout.left = rect(0, 0, width, target_bottom);
    return layout;
}

int ja2_tactical_sidebar_min_height(int width, Ja2TacticalSidebarWidths labels, bool target_docked)
{
    return sidebar_controls(width, labels, target_docked).left.h;
}

Ja2TacticalLayout ja2_tactical_sidebar_layout(int width, int height, Ja2TacticalSidebarWidths labels, bool target_docked)
{
    Ja2TacticalLayout layout = sidebar_controls(width, labels, target_docked);
    if (!layout.left.w || height < layout.left.h)
        return (Ja2TacticalLayout){0};
    layout.left.h = height;
    return layout;
}

void ja2_tactical_sidebar_extras(Ja2TacticalLayout *layout, uint32_t offered)
{
    const Ja2TacticalAction order[] = {
        JA2_TACTICAL_AID_SELF, JA2_TACTICAL_AID_ALLY, JA2_TACTICAL_DRINK, JA2_TACTICAL_PERSONAL,
        JA2_TACTICAL_FIRE_MODE, JA2_TACTICAL_NEXT_MERC, JA2_TACTICAL_OPTICS, JA2_TACTICAL_BINOCULARS, JA2_TACTICAL_CAMO
    };
    if (!layout->left.w)
        return;
    const int inset = 5;
    if (layout->sidebar_target.w && !layout->buttons[JA2_TACTICAL_NEXT].w &&
        !layout->buttons[JA2_TACTICAL_SELECT_ENEMY].w) {
        const Ja2TacticalRect status = layout->target;
        layout->sidebar_target.h = status.y + status.h + inset - layout->sidebar_target.y;
        layout->shot_passage = (Ja2TacticalRect){0};
    }
    const Ja2TacticalRect last = layout->sidebar_target.w ? layout->sidebar_target : layout->sidebar_weapon;
    const int top = last.y + last.h + 4;
    int y = top + inset;
    for (unsigned i = 0; i < sizeof(order) / sizeof(*order); ++i) {
        const Ja2TacticalAction action = order[i];
        if ((offered & JA2_TACTICAL_BUTTON(action)) && y + 24 + inset <= layout->left.h) {
            layout->buttons[action] = rect(inset, y, layout->left.w - 2 * inset, 24);
            y += 27;
        } else {
            layout->buttons[action] = (Ja2TacticalRect){0};
        }
    }
    layout->sidebar_extras = y > top + inset ?
        rect(0, top, layout->left.w, y - 3 + inset - top) : (Ja2TacticalRect){0};
}

static void split_navigation(Ja2TacticalLayout *layout, Ja2TacticalRect row, unsigned count,
                             Ja2TacticalAction previous, Ja2TacticalAction next, Ja2TacticalAction select)
{
    if (count > 1 && row.w > 4) {
        const int half = (row.w - 3) / 2;
        layout->buttons[previous] = rect(row.x, row.y, half, row.h);
        layout->buttons[next] = rect(row.x + half + 3, row.y, row.w - half - 3, row.h);
    } else if (count == 1) {
        layout->buttons[select] = row;
    }
}

void ja2_tactical_show_targets(Ja2TacticalLayout *layout, unsigned count)
{
    const Ja2TacticalRect row = layout->buttons[JA2_TACTICAL_NEXT];
    layout->buttons[JA2_TACTICAL_NEXT] = rect(0, 0, 0, 0);
    if (row.w) {
        split_navigation(layout, row, count, JA2_TACTICAL_PREV_ENEMY,
                         JA2_TACTICAL_NEXT, JA2_TACTICAL_SELECT_ENEMY);
        if (!count) {
            layout->buttons[JA2_TACTICAL_AIM] = rect(0, 0, 0, 0);
            layout->buttons[JA2_TACTICAL_FIRE] = rect(0, 0, 0, 0);
        }
    }
}

Ja2TacticalLayout ja2_tactical_crew_layout(Ja2TacticalRect space, unsigned count, bool inventory_open)
{
    Ja2TacticalLayout layout = {0};
    const int height = inventory_open ? 54 : 81;
    if ((!count && !inventory_open) || space.w < 96 || space.h < height)
        return layout;
    layout.left = space;
    const int width = space.w > 258 ? 250 : space.w - 8;
    const int x = space.x + (space.w - width) / 2;
    const int y = space.y + (space.h - height) / 2 + 4;
    layout.target = rect(x, y, width, 18);
    if (!inventory_open) {
        split_navigation(&layout, rect(x, y + 20, width, 24), count, JA2_TACTICAL_PREV_MERC,
                         JA2_TACTICAL_NEXT_MERC, JA2_TACTICAL_SELECT_MERC);
    }
    layout.buttons[inventory_open ? JA2_TACTICAL_CLOSE_INVENTORY : JA2_TACTICAL_OPEN_INVENTORY] =
        rect(x, y + (inventory_open ? 20 : 47), width, 25);
    return layout;
}

static bool contains(Ja2TacticalRect r, int x, int y)
{
    return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}

Ja2TacticalCommands ja2_tactical_commands(Ja2TacticalRect viewport, int toggle_label,
                                         int command_label, bool open, bool inventory, bool consumables,
                                         unsigned visible_enemies, uint32_t gear_controls, bool give)
{
    Ja2TacticalCommands menu = {0};
    const int inset = 6, gap = 4, subject_height = 20;
    const int toggle_width = toggle_label + 16 > 86 ? toggle_label + 16 : 86;
    const int column_width = command_label + 16 > 90 ? command_label + 16 : 90;
    const int panel_width = 2 * column_width + 2 * inset + gap;
    const bool optics = gear_controls & JA2_TACTICAL_BUTTON(JA2_TACTICAL_OPTICS);
    const bool binoculars = gear_controls & JA2_TACTICAL_BUTTON(JA2_TACTICAL_BINOCULARS);
    const bool camo = gear_controls & JA2_TACTICAL_BUTTON(JA2_TACTICAL_CAMO);
    const int first_extra = (inventory ? 3 : 2);
    const int regular_rows = first_extra + consumables + optics + binoculars + camo;
    const int rows = regular_rows + (visible_enemies ? 3 : 0);
    const int preferred_height = subject_height + (rows + 1) * 26 + 2 * inset + rows * gap;
    const int button_height = open && viewport.h < preferred_height + 2 * inset ? 24 : 26;
    const int panel_height = subject_height + (rows + 1) * button_height + 2 * inset + rows * gap;
    if (viewport.w < panel_width + 2 * inset || panel_width < toggle_width + 2 * inset ||
        viewport.h < panel_height + 2 * inset)
        return menu;

    const int right = viewport.x + viewport.w - inset;
    const int bottom = viewport.y + viewport.h - inset;
    if (!open) {
        menu.toggle = rect(right - toggle_width, bottom - button_height, toggle_width, button_height);
        return menu;
    }

    menu.panel = rect(right - panel_width, bottom - panel_height, panel_width, panel_height);
    menu.toggle = rect(right - inset - toggle_width, bottom - inset - button_height, toggle_width, button_height);
    menu.subject = rect(menu.panel.x + inset, menu.panel.y + inset, panel_width - 2 * inset, subject_height);
    const int first = inventory ? JA2_COMMAND_ITEM_DETAILS : JA2_COMMAND_RUN;
    const int last = inventory ? (give ? JA2_COMMAND_ITEM_GIVE : JA2_COMMAND_ITEM_DROP) : JA2_COMMAND_STOP;
    for (int action = first; action <= last; ++action) {
        const int index = action - first;
        menu.buttons[action] = rect(menu.subject.x + (index % 2) * (column_width + gap),
            menu.subject.y + subject_height + (index / 2) * (button_height + gap),
            action == JA2_COMMAND_ITEM_DROP && !give ? menu.subject.w : column_width, button_height);
    }
    int extra_y = menu.subject.y + subject_height + first_extra * (button_height + gap);
    if (consumables) {
        menu.buttons[JA2_COMMAND_CONSUMABLES] = rect(menu.subject.x, extra_y, menu.subject.w, button_height);
        extra_y += button_height + gap;
    }
    if (optics) {
        menu.buttons[JA2_COMMAND_OPTICS] = rect(menu.subject.x, extra_y, menu.subject.w, button_height);
        extra_y += button_height + gap;
    }
    if (binoculars) {
        menu.buttons[JA2_COMMAND_BINOCULARS] = rect(menu.subject.x, extra_y, menu.subject.w, button_height);
        extra_y += button_height + gap;
    }
    if (camo)
        menu.buttons[JA2_COMMAND_CAMO] = rect(menu.subject.x, extra_y, menu.subject.w, button_height);
    if (visible_enemies) {
        const int x = menu.subject.x;
        const int right_column = x + column_width + gap;
        const int target_y = menu.subject.y + subject_height + regular_rows * (button_height + gap);
        const int navigation_y = target_y + button_height + gap;
        const int aim_y = navigation_y + button_height + gap;
        menu.target = rect(x, target_y, menu.subject.w, button_height);
        if (visible_enemies == 1) {
            menu.buttons[JA2_COMMAND_SELECT_ENEMY] = rect(x, navigation_y, menu.subject.w, button_height);
        } else {
            menu.buttons[JA2_COMMAND_PREV_ENEMY] = rect(x, navigation_y, column_width, button_height);
            menu.buttons[JA2_COMMAND_NEXT_ENEMY] = rect(right_column, navigation_y, column_width, button_height);
        }
        menu.buttons[JA2_COMMAND_AIM] = rect(x, aim_y, column_width, button_height);
        menu.buttons[JA2_COMMAND_FIRE] = rect(right_column, aim_y, column_width, button_height);
    }
    return menu;
}

Ja2TacticalCommands ja2_tactical_inventory_dock(Ja2TacticalRect space, int label_width, bool give)
{
    Ja2TacticalCommands menu = {0};
    const int inset = 6, gap = 4, title = 18;
    const int required = label_width + 16 > 68 ? label_width + 16 : 68;
    const int usable = space.w - 2 * inset;
    const int columns = (usable - 2 * gap) / 3 >= required ? 3 : 2;
    const int rows = 6 / columns;
    const int panel_trim = title + (rows - 1) * gap + 2 * inset;
    const int available_height = (space.h - panel_trim) / rows;
    const int button = available_height > 32 ? 32 : available_height;
    const int column_width = (usable - (columns - 1) * gap) / columns;
    if (button < 24 || column_width < required)
        return menu;
    const int height = panel_trim + rows * button;

    menu.panel = space;
    const int width = columns * column_width + (columns - 1) * gap;
    const int x = space.x + (space.w - width) / 2;
    const int y = space.y + (space.h - height) / 2 + inset;
    menu.subject = rect(x, y, width, title);
    for (int action = JA2_COMMAND_ITEM_DETAILS; action <= JA2_COMMAND_CLOSE_INVENTORY; ++action) {
        if (action == JA2_COMMAND_ITEM_GIVE && !give)
            continue;
        if (action == JA2_COMMAND_CLOSE_INVENTORY && give) {
            menu.buttons[action] = rect(x + width - column_width, y - 3, column_width, title + 3);
            menu.subject.w -= column_width + gap;
            continue;
        }
        const int index = action - JA2_COMMAND_ITEM_DETAILS - (action == JA2_COMMAND_CLOSE_INVENTORY);
        menu.buttons[action] = rect(x + (index % columns) * (column_width + gap),
            y + title + (index / columns) * (button + gap), column_width, button);
    }
    return menu;
}

Ja2TacticalCommand ja2_tactical_command_hit(const Ja2TacticalCommands *menu, int x, int y)
{
    if (contains(menu->toggle, x, y))
        return JA2_COMMAND_TOGGLE;
    if (!menu->panel.w)
        return JA2_COMMAND_NONE;
    for (int action = JA2_COMMAND_RUN; action <= JA2_COMMAND_CAMO; ++action)
        if (contains(menu->buttons[action], x, y))
            return (Ja2TacticalCommand)action;
    return contains(menu->panel, x, y) ? JA2_COMMAND_FRAME : JA2_COMMAND_DISMISS;
}

Ja2TacticalAction ja2_tactical_hit(const Ja2TacticalLayout *layout, int x, int y)
{
    for (int i = JA2_TACTICAL_STAND; i < JA2_TACTICAL_ACTIONS; i++) {
        if (contains(layout->buttons[i], x, y))
            return (Ja2TacticalAction)i;
    }
    if (contains(layout->left, x, y) || (!layout->target_in_roster && contains(layout->right, x, y)) ||
        contains(layout->gear, x, y) || contains(layout->shot_passage, x, y) ||
        contains(layout->field, x, y) || contains(layout->field_details, x, y) || contains(layout->roster_gap, x, y))
        return JA2_TACTICAL_BACKGROUND;
    return JA2_TACTICAL_NONE;
}

static int popup_bottom_for(Ja2TacticalRect overlay, int x, int width, int bottom)
{
    const bool overlaps = overlay.w > 0 && overlay.h > 0 && x < overlay.x + overlay.w && overlay.x < x + width;
    return overlaps && overlay.y < bottom ? overlay.y : bottom;
}

int ja2_tactical_popup_bottom(const Ja2TacticalLayout *layout, int x, int width, int bottom)
{
    const Ja2TacticalRect panels[] = {layout->left, layout->right, layout->gear, layout->field_details};
    for (unsigned i = 0; i < sizeof panels / sizeof *panels; ++i)
        bottom = popup_bottom_for(panels[i], x, width, bottom);
    for (int action = JA2_TACTICAL_STAND; action < JA2_TACTICAL_ACTIONS; ++action)
        bottom = popup_bottom_for(layout->buttons[action], x, width, bottom);
    return bottom;
}

int ja2_tactical_popup_clear_y(Ja2TacticalRect popup, Ja2TacticalRect obstacle, int bottom)
{
    if (obstacle.w <= 0 || obstacle.h <= 0 || popup.x >= obstacle.x + obstacle.w ||
        obstacle.x >= popup.x + popup.w || popup.y >= obstacle.y + obstacle.h ||
        obstacle.y >= popup.y + popup.h)
        return popup.y;
    const int above = obstacle.y - popup.h;
    const int below = obstacle.y + obstacle.h;
    const bool fits_below = below + popup.h <= bottom;
    if (above >= 0 && (!fits_below || popup.y - above <= below - popup.y))
        return above;
    return fits_below ? below : popup.y;
}

Ja2TacticalRelease ja2_tactical_press(Ja2TacticalPress *press, Ja2TacticalPointer phase,
                                    Ja2TacticalAction hit, uintptr_t device)
{
    if (!press->captured) {
        if (phase != JA2_TACTICAL_DOWN || hit == JA2_TACTICAL_NONE)
            return (Ja2TacticalRelease){false, JA2_TACTICAL_NONE};
        *press = (Ja2TacticalPress){device, hit, true};
        return (Ja2TacticalRelease){true, JA2_TACTICAL_NONE};
    }
    if (press->device != device)
        return (Ja2TacticalRelease){false, JA2_TACTICAL_NONE};

    if (hit != press->held)
        press->held = JA2_TACTICAL_NONE;
    Ja2TacticalAction action = JA2_TACTICAL_NONE;
    if (phase == JA2_TACTICAL_UP) {
        action = press->held;
        *press = (Ja2TacticalPress){0};
    }
    return (Ja2TacticalRelease){true, action};
}

static bool same_identity(const Ja2TacticalIdentity *a, const Ja2TacticalIdentity *b)
{
    return a->actor == b->actor && a->target == b->target && a->weapon == b->weapon &&
           a->item == b->item && a->mode == b->mode && a->scope == b->scope &&
           a->level == b->level;
}

void ja2_tactical_select(Ja2TacticalAim *aim, const Ja2TacticalIdentity *identity)
{
    *aim = (Ja2TacticalAim){.identity = *identity, .have_target = true};
}

void ja2_tactical_sync(Ja2TacticalAim *aim, const Ja2TacticalIdentity *identity, bool visible)
{
    if (aim->have_target && (!visible || !same_identity(&aim->identity, identity)))
        *aim = (Ja2TacticalAim){0};
}

void ja2_tactical_confirm(Ja2TacticalAim *aim, unsigned step)
{
    if (aim->have_target) {
        aim->step = step;
        aim->confirmed = true;
    }
}

bool ja2_tactical_fire_ready(const Ja2TacticalAim *aim, const Ja2TacticalIdentity *identity,
                             bool visible, bool can_attack)
{
    return aim->have_target && aim->confirmed && visible && can_attack &&
           same_identity(&aim->identity, identity);
}

void ja2_tactical_consume_fire(Ja2TacticalAim *aim)
{
    aim->step = 0;
    aim->confirmed = false;
}

enum { PERSONAL_MENU_WIDTH = 270, GEAR_ROW_HEIGHT = 27 };

static void personal_choices(Ja2TacticalLayout *layout, unsigned visible, bool paginated)
{
    const Ja2TacticalRect panel = layout->gear;
    const int x = panel.x + 4, y = panel.y + 4;
    const int footer = y + visible * GEAR_ROW_HEIGHT;
    const int height = GEAR_ROW_HEIGHT - 3;
    for (unsigned i = 0; i < visible; ++i)
        layout->buttons[JA2_TACTICAL_PERSONAL_FIRST + i] = rect(x, y + i * GEAR_ROW_HEIGHT, panel.w - 8, height);
    if (paginated) {
        layout->buttons[JA2_TACTICAL_PERSONAL_PREV] = rect(x, footer, 56, height);
        layout->buttons[JA2_TACTICAL_PERSONAL_BACK] = rect(x + 60, footer, panel.w - 128, height);
        layout->buttons[JA2_TACTICAL_PERSONAL_NEXT] = rect(x + panel.w - 64, footer, 56, height);
    } else {
        layout->buttons[JA2_TACTICAL_PERSONAL_BACK] = rect(x, footer, panel.w - 8, height);
    }
}

Ja2TacticalLayout ja2_tactical_compact_consumables(Ja2TacticalRect viewport, bool right,
                                                    unsigned available, unsigned page)
{
    Ja2TacticalLayout layout = {0};
    const unsigned per_page = JA2_TACTICAL_PERSONAL_LAST - JA2_TACTICAL_PERSONAL_FIRST + 1;
    const unsigned offset = page * per_page;
    if (offset >= available)
        return layout;
    const unsigned visible = available - offset < per_page ? available - offset : per_page;
    const int height = GEAR_ROW_HEIGHT * (visible + 1) + 8;
    if (viewport.w < PERSONAL_MENU_WIDTH + 16 || viewport.h < height + 8)
        return layout;
    const int x = right ? viewport.x + viewport.w - PERSONAL_MENU_WIDTH - 8 : viewport.x + 8;
    layout.gear = rect(x, viewport.y + viewport.h - height - 4, PERSONAL_MENU_WIDTH, height);
    personal_choices(&layout, visible, available > per_page);
    return layout;
}

void ja2_tactical_gear_menu(Ja2TacticalLayout *layout, uint32_t offered, bool open, bool choices)
{
    const int row_height = GEAR_ROW_HEIGHT;
    const bool fire = (offered & JA2_TACTICAL_BUTTON(JA2_TACTICAL_FIRE_MODE)) &&
        !layout->buttons[JA2_TACTICAL_FIRE_MODE].w;
    const bool next = (offered & JA2_TACTICAL_BUTTON(JA2_TACTICAL_NEXT_MERC)) &&
        !layout->buttons[JA2_TACTICAL_NEXT_MERC].w;
    const bool personal = offered & JA2_TACTICAL_BUTTON(JA2_TACTICAL_PERSONAL);
    int item_rows = 0;
    for (int action = JA2_TACTICAL_DRINK; action <= JA2_TACTICAL_CAMO; ++action)
        item_rows += (offered & JA2_TACTICAL_BUTTON(action)) != 0;
    const int menu_rows = item_rows + (fire || next) + personal;
    if (!menu_rows) {
        layout->buttons[JA2_TACTICAL_GEAR] = (Ja2TacticalRect){0};
        return;
    }
    if (!open || !layout->buttons[JA2_TACTICAL_GEAR].w)
        return;

    choices = choices && personal;
    const int rows = choices ? JA2_TACTICAL_PERSONAL_LAST - JA2_TACTICAL_PERSONAL_FIRST + 2 : menu_rows;
    const int height = row_height * rows + 8;
    if (layout->left.y < height + 4) {
        layout->buttons[JA2_TACTICAL_GEAR] = (Ja2TacticalRect){0};
        return;
    }

    layout->gear = rect(layout->left.x, layout->left.y - height - 4, PERSONAL_MENU_WIDTH, height);
    const int x = layout->gear.x + 4;
    const int y = layout->gear.y + 4;
    const int footer = y + (rows - 1) * row_height;
    if (choices) {
        personal_choices(layout, rows - 1, true);
        return;
    }

    int row = y;
    for (int action = JA2_TACTICAL_DRINK; action <= JA2_TACTICAL_CAMO; ++action) {
        if (offered & JA2_TACTICAL_BUTTON(action)) {
            layout->buttons[action] = rect(x, row, 100, row_height - 3);
            row += row_height;
        }
    }
    if (fire)
        layout->buttons[JA2_TACTICAL_FIRE_MODE] = rect(x, row, next ? 128 : 262, row_height - 3);
    if (next)
        layout->buttons[JA2_TACTICAL_NEXT_MERC] = rect(x + (fire ? 132 : 0), row, fire ? 130 : 262, row_height - 3);
    if (personal)
        layout->buttons[JA2_TACTICAL_PERSONAL] = rect(x, footer, 262, row_height - 3);
}

Ja2TacticalGearStatus ja2_tactical_gear_status(Ja2TacticalGearFacts facts)
{
    if (!facts.present)
        return JA2_GEAR_MISSING;
    if (!facts.usable)
        return JA2_GEAR_UNUSABLE;
    if (!facts.compatible)
        return JA2_GEAR_BLOCKED;
    if (!facts.needed)
        return JA2_GEAR_DONE;
    if (!facts.enough_ap)
        return JA2_GEAR_NO_AP;
    return JA2_GEAR_READY;
}

bool ja2_tactical_camo_will_add(const int strength[4], const int current[4], int capacity,
                                int points, bool can_replace)
{
    if (capacity <= 0 || points <= 0)
        return false;

    if (!can_replace) {
        const int room = capacity - current[0] - current[1] - current[2] - current[3];
        const int spent = points < room ? points : room;
        if (spent <= 0)
            return false;
        for (int i = 0; i < 4; ++i) {
            if (strength[i] * spent >= 100)
                return true;
        }
        return false;
    }

    int main = 0;
    for (int i = 1; i < 4; ++i) {
        if (strength[i] > strength[main])
            main = i;
    }
    for (int i = 0; i < 4; ++i) {
        if (i != main && strength[i] == strength[main])
            return false;
    }
    const int room = capacity - current[main];
    if (room <= 0 || strength[main] <= 0)
        return false;
    const int max_points = room * 100 / strength[main];
    const int spent = points < max_points ? points : max_points;
    return strength[main] * spent >= 100;
}

void ja2_tactical_show_aid(Ja2TacticalLayout *layout, bool self, bool ally)
{
    const Ja2TacticalRect right = layout->right;
    const int height = 28;
    const int gap = 4;
    const bool two_columns = right.w >= 216;
    const int width = two_columns ? (right.w - 3 * gap) / 2 : right.w - 2 * gap;
    const int x = right.x + gap;
    const int top = layout->roster_gap.w && !layout->target_in_roster && layout->gear.w ?
        layout->gear.y : right.y;
    const int y = top - height - gap;
    const int self_y = ally && !two_columns ? y - height - gap : y;
    if (width <= 0 || y < 0)
        return;

    if (self && self_y >= 0)
        layout->buttons[JA2_TACTICAL_AID_SELF] = rect(x, self_y, width, height);
    if (ally)
        layout->buttons[JA2_TACTICAL_AID_ALLY] = rect(two_columns ? x + width + gap : x, y, width, height);
}
