#include "tactical_field.h"

#include <assert.h>

int main(void)
{
    Ja2StepNoiseRange noise = ja2_step_noise_range((Ja2StepNoise){JA2_STEP_FIXED, 25, 0, 0});
    assert(noise.minimum == 25 && noise.maximum == 25);
    noise = ja2_step_noise_range((Ja2StepNoise){JA2_STEP_HOSTILE, 9, 0, 0});
    assert(noise.minimum == 8 && noise.maximum == 9);
    noise = ja2_step_noise_range((Ja2StepNoise){JA2_STEP_WALK, 6, 0, 0});
    assert(noise.minimum == 1 && noise.maximum == 6);
    noise = ja2_step_noise_range((Ja2StepNoise){JA2_STEP_WALK, 0, 0, 0});
    assert(noise.minimum == 0 && noise.maximum == 0);

    const Ja2StepNoise prone = {JA2_STEP_SNEAK, 0, 50, -2};
    assert(ja2_step_sneak_volume(prone, 49) == 0);
    assert(ja2_step_sneak_volume(prone, 50) == 0);
    assert(ja2_step_sneak_volume(prone, 99) == 2);
    noise = ja2_step_noise_range(prone);
    assert(noise.minimum == 0 && noise.maximum == 2);
    noise = ja2_step_noise_range((Ja2StepNoise){JA2_STEP_SNEAK, 0, 100, 3});
    assert(noise.minimum == 0 && noise.maximum == 0);

    Ja2RouteGroup group = {0};
    ja2_field_add_route(&group, (Ja2RouteQuote){JA2_ROUTE_UNKNOWN, 0, -1});
    ja2_field_add_route(&group, (Ja2RouteQuote){JA2_ROUTE_READY, 9, 15});
    ja2_field_add_route(&group, (Ja2RouteQuote){JA2_ROUTE_READY, 5, 20});
    ja2_field_add_route(&group, (Ja2RouteQuote){JA2_ROUTE_BLOCKED, 0, -1});
    ja2_field_add_route(&group, (Ja2RouteQuote){JA2_ROUTE_OTHER_LEVEL, 0, -1});
    ja2_field_add_route(&group, (Ja2RouteQuote){JA2_ROUTE_NO_AP, 30, -1});
    assert(group.total == 6 && group.measured == 5 && group.reachable == 2);
    assert(group.minimum_ap == 5 && group.maximum_ap == 9);
    Ja2RouteGroup here = {0};
    ja2_field_add_route(&here, (Ja2RouteQuote){JA2_ROUTE_READY, 0, 23});
    assert(here.reachable == 1 && here.minimum_ap == 0 && here.maximum_ap == 0);

    const Ja2TacticalRect route_viewport = {8, 24, 640, 350};
    const Ja2TacticalRect toggle = {10, 390, 116, 20};
    Ja2RouteListLayout routes = ja2_field_route_list(route_viewport, 23, 0);
    assert(routes.pages == 3 && routes.first == 0 && routes.count == 10);
    assert(routes.panel.x >= route_viewport.x && routes.panel.y >= route_viewport.y);
    assert(routes.panel.y + routes.panel.h <= route_viewport.y + route_viewport.h);
    assert(ja2_field_route_list_hit(&routes, toggle, 13, 394) == JA2_ROUTE_LIST_TOGGLE);
    assert(ja2_field_route_list_hit(&routes, toggle, routes.next.x, routes.next.y) == JA2_ROUTE_LIST_NEXT);
    assert(ja2_field_route_list_hit(&routes, toggle, routes.previous.x, routes.previous.y) == JA2_ROUTE_LIST_BODY);
    const int footer = routes.close.y;
    const int first_page_height = routes.panel.h;
    routes = ja2_field_route_list(route_viewport, 23, 12);
    assert(routes.page == 2 && routes.first == 20 && routes.count == 3);
    assert(routes.close.y == footer && routes.panel.h < first_page_height);
    assert(ja2_field_route_list_hit(&routes, toggle, routes.previous.x, routes.previous.y) == JA2_ROUTE_LIST_PREVIOUS);
    assert(ja2_field_route_list_hit(&routes, toggle, routes.next.x, routes.next.y) == JA2_ROUTE_LIST_BODY);
    assert(ja2_field_route_list_hit(&routes, toggle, routes.close.x, routes.close.y) == JA2_ROUTE_LIST_CLOSE);
    assert(ja2_field_route_list_hit(&routes, toggle, 8, 24) == JA2_ROUTE_LIST_NONE);
    routes = ja2_field_route_list((Ja2TacticalRect){0, 0, 280, 145}, 10, 1);
    assert(routes.pages == 3 && routes.count == 4);
    assert(!ja2_field_route_list(route_viewport, 1, 0).panel.w);

    const Ja2FieldFacts ready = {JA2_FIELD_OPEN_DOOR, true, true, true, true, false, true, false};
    Ja2FieldFacts facts = ready;
    assert(ja2_field_status(facts) == JA2_FIELD_READY);
    facts.action = JA2_FIELD_CUT_FENCE;
    assert(ja2_field_status(facts) == JA2_FIELD_HIDDEN);
    facts.tool_present = true;
    assert(ja2_field_status(facts) == JA2_FIELD_MISSING_TOOL);
    facts.has_tool = true;
    facts.enough_ap = false;
    assert(ja2_field_status(facts) == JA2_FIELD_NO_AP);
    facts.enough_ap = true;
    facts.adjacent = false;
    assert(ja2_field_status(facts) == JA2_FIELD_APPROACH);
    facts.can_reach = false;
    assert(ja2_field_status(facts) == JA2_FIELD_BLOCKED);
    facts.known = false;
    assert(ja2_field_status(facts) == JA2_FIELD_HIDDEN);
    facts = ready;
    facts.action = JA2_FIELD_LOCKED_DOOR;
    assert(ja2_field_status(facts) == JA2_FIELD_READY);

assert(ja2_field_pickup_action(0) == JA2_FIELD_NONE);
assert(ja2_field_pickup_action(1) == JA2_FIELD_PICK_UP);
assert(ja2_field_pickup_action(2) == JA2_FIELD_PICK_FROM_PILE);
assert(ja2_field_climb_action(0, true) == JA2_FIELD_CLIMB_UP);
assert(ja2_field_climb_action(1, true) == JA2_FIELD_CLIMB_DOWN);
assert(ja2_field_climb_action(0, false) == JA2_FIELD_NONE);
assert(ja2_field_climb_action(2, true) == JA2_FIELD_NONE);

facts = ready;
facts.action = JA2_FIELD_PICK_UP;
facts.adjacent = false;
assert(ja2_field_status(facts) == JA2_FIELD_READY);
facts.can_reach = false;
assert(ja2_field_status(facts) == JA2_FIELD_BLOCKED);
facts = ready;
facts.action = JA2_FIELD_CLIMB_DOWN;
facts.enough_ap = false;
assert(ja2_field_status(facts) == JA2_FIELD_NO_AP);

const Ja2FieldAction climb_actions[] = {
    JA2_FIELD_CLIMB_UP, JA2_FIELD_CLIMB_DOWN, JA2_FIELD_CLIMB_WALL
};
for (unsigned i = 0; i < 3u; ++i) {
    facts = ready;
    facts.action = climb_actions[i];
    assert(ja2_field_status(facts) == JA2_FIELD_READY);
    facts.enough_ap = false;
    assert(ja2_field_status(facts) == JA2_FIELD_NO_AP);
    facts.enough_ap = true;
    facts.adjacent = false;
    assert(ja2_field_status(facts) == JA2_FIELD_APPROACH);
    facts.can_reach = false;
    assert(ja2_field_status(facts) == JA2_FIELD_BLOCKED);
    facts.can_reach = true;
    facts.adjacent = true;
    facts.can_act = false;
    assert(ja2_field_status(facts) == JA2_FIELD_BLOCKED);
    facts.known = false;
    assert(ja2_field_status(facts) == JA2_FIELD_HIDDEN);
}

facts = ready;
facts.action = JA2_FIELD_CLIMB_WALL;
assert(ja2_field_vault_status(facts, true) == JA2_FIELD_BACKPACK);
assert(ja2_field_vault_status(facts, false) == JA2_FIELD_READY);
facts.enough_ap = false;
assert(ja2_field_vault_status(facts, true) == JA2_FIELD_BACKPACK);
facts = ready;
facts.action = JA2_FIELD_VAULT_FENCE;
assert(ja2_field_vault_status(facts, true) == JA2_FIELD_READY);
facts.action = JA2_FIELD_VAULT_WINDOW;
assert(ja2_field_vault_status(facts, true) == JA2_FIELD_READY);
facts.action = JA2_FIELD_BREAK_WINDOW;
assert(ja2_field_vault_status(facts, true) == JA2_FIELD_READY);

const uint64_t first_item = ja2_field_add_item(0, 5, 32, 1);
const uint64_t more_items = ja2_field_add_item(first_item, 6, 12, 2);
assert(first_item != ja2_field_add_item(0, 5, 32, 2));
assert(first_item != ja2_field_add_item(0, 7, 32, 1));
assert(more_items != ja2_field_add_item(first_item, 6, 14, 2));
assert(first_item != more_items);

const Ja2FieldIdentity door = {105, 12, 0, 94, 0, JA2_FIELD_OPEN_DOOR, 0, 0, 0};
    Ja2FieldIdentity same = door;
    assert(ja2_field_same(&door, &same));
    same.structure = 95;
    assert(!ja2_field_same(&door, &same));
    same = door;
    same.level = 1;
    assert(!ja2_field_same(&door, &same));
    same = door;
    same.action = JA2_FIELD_CLOSE_DOOR;
    assert(!ja2_field_same(&door, &same));
    same = door;
    same.sector = 13;
    assert(!ja2_field_same(&door, &same));
    same = door;
    same.actor = 1;
    assert(!ja2_field_same(&door, &same));

const Ja2FieldIdentity item = {11, 12, 0, 0, 1, JA2_FIELD_PICK_FROM_PILE, 7, 1, more_items};
same = item;
assert(ja2_field_same(&item, &same));
same.contents = first_item;
assert(!ja2_field_same(&item, &same));
same = item;
same.item_height = 0;
assert(!ja2_field_same(&item, &same));
same = item;
same.origin = 6;
assert(!ja2_field_same(&item, &same));

    const Ja2TacticalRect viewport = {0, 0, 640, 360};
    const Ja2FieldPosition east = ja2_field_position(viewport, 280, 160);
    assert(east.chip.x > 280 && east.chip.w > 0);
    assert(!ja2_field_chip_at(east, 280, 160) && ja2_field_keep(east, 280, 160));
    assert(!ja2_field_chip_at(east, 286, 160) && ja2_field_keep(east, 286, 160));
    assert(ja2_field_chip_at(east, east.chip.x, 160));
    assert(!ja2_field_keep(east, 280, 199));
    const Ja2FieldPosition west = ja2_field_position(viewport, 631, 356);
    assert(west.chip.x + west.chip.w < 631);
    assert(west.chip.y + west.chip.h <= 360);
    assert(!ja2_field_chip_at(west, 631, 356) && ja2_field_keep(west, 631, 356));
    const Ja2FieldPosition hidden = ja2_field_position(viewport, -1, 200);
    assert(!ja2_field_chip_at(hidden, 0, 0) && !ja2_field_keep(hidden, 0, 0));
}
