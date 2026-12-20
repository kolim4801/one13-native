#include "tactical_field.h"

void ja2_field_add_route(Ja2RouteGroup *group, Ja2RouteQuote quote)
{
    ++group->total;
    if (quote.status == JA2_ROUTE_UNKNOWN)
        return;
    ++group->measured;
    if (quote.status != JA2_ROUTE_READY)
        return;
    if (!group->reachable || quote.ap < group->minimum_ap)
        group->minimum_ap = quote.ap;
    if (!group->reachable || quote.ap > group->maximum_ap)
        group->maximum_ap = quote.ap;
    ++group->reachable;
}

static int noise_volume(int volume)
{
    if (volume < 0)
        return 0;
    return volume > UINT8_MAX ? UINT8_MAX : volume;
}

int ja2_step_sneak_volume(Ja2StepNoise step, int roll)
{
    if (roll < step.quiet_below)
        return 0;
    return noise_volume(1 + (roll - step.quiet_below + 1) / 16 + step.posture);
}

Ja2StepNoiseRange ja2_step_noise_range(Ja2StepNoise step)
{
    const int maximum = noise_volume(step.volume);
    switch (step.kind) {
    case JA2_STEP_FIXED:
        return (Ja2StepNoiseRange){maximum, maximum};
    case JA2_STEP_HOSTILE:
        return (Ja2StepNoiseRange){noise_volume(step.volume - 1), maximum};
    case JA2_STEP_WALK:
        return (Ja2StepNoiseRange){maximum > 1 ? 1 : maximum, maximum};
    case JA2_STEP_SNEAK:
        return (Ja2StepNoiseRange){ja2_step_sneak_volume(step, 0), ja2_step_sneak_volume(step, 99)};
    }
    return (Ja2StepNoiseRange){0};
}

Ja2FieldAction ja2_field_pickup_action(unsigned visible_items)
{
    if (!visible_items)
        return JA2_FIELD_NONE;
    return visible_items == 1 ? JA2_FIELD_PICK_UP : JA2_FIELD_PICK_FROM_PILE;
}

Ja2FieldAction ja2_field_climb_action(unsigned level, bool legitimate)
{
    if (!legitimate || level > 1)
        return JA2_FIELD_NONE;
    return level == 0 ? JA2_FIELD_CLIMB_UP : JA2_FIELD_CLIMB_DOWN;
}

uint64_t ja2_field_add_item(uint64_t contents, uint32_t world_index, unsigned item, unsigned quantity)
{
    const uint64_t factor = UINT64_C(1099511628211);
    uint64_t identity = contents ? contents : UINT64_C(14695981039346656037);
    identity = (identity ^ world_index) * factor;
    identity = (identity ^ item) * factor;
    return (identity ^ quantity) * factor;
}

Ja2FieldStatus ja2_field_status(Ja2FieldFacts facts)
{
    if (!facts.known || facts.action == JA2_FIELD_NONE ||
        (facts.action == JA2_FIELD_CUT_FENCE && !facts.tool_present))
        return JA2_FIELD_HIDDEN;
    if (!facts.can_act || !facts.can_reach)
        return JA2_FIELD_BLOCKED;
    if (!facts.adjacent && facts.action != JA2_FIELD_PICK_UP && facts.action != JA2_FIELD_PICK_FROM_PILE)
        return JA2_FIELD_APPROACH;
    if (facts.action == JA2_FIELD_CUT_FENCE && !facts.has_tool)
        return JA2_FIELD_MISSING_TOOL;
    if (!facts.enough_ap)
        return JA2_FIELD_NO_AP;
    return JA2_FIELD_READY;
}

Ja2FieldStatus ja2_field_vault_status(Ja2FieldFacts facts, bool backpack_blocks_roof_climb)
{
    const Ja2FieldStatus status = ja2_field_status(facts);
    if (backpack_blocks_roof_climb && facts.action == JA2_FIELD_CLIMB_WALL &&
        (status == JA2_FIELD_READY || status == JA2_FIELD_NO_AP))
        return JA2_FIELD_BACKPACK;
    return status;
}

bool ja2_field_same(const Ja2FieldIdentity *first, const Ja2FieldIdentity *second)
{
    return first->grid == second->grid && first->sector == second->sector &&
        first->actor == second->actor && first->structure == second->structure &&
        first->level == second->level && first->action == second->action &&
        first->origin == second->origin && first->item_height == second->item_height &&
        first->contents == second->contents;
}

static bool contains(Ja2TacticalRect box, int x, int y)
{
    return box.w > 0 && box.h > 0 &&
        x >= box.x && x < box.x + box.w && y >= box.y && y < box.y + box.h;
}

Ja2RouteListLayout ja2_field_route_list(Ja2TacticalRect viewport, int members, int page)
{
    Ja2RouteListLayout list = {0};
    const int margin = 6;
    const int header = 24;
    const int footer = 32;
    const int row = 19;
    int capacity = (viewport.h - 2 * margin - header - footer) / row;
    if (members < 2 || viewport.w < 216 || capacity < 1)
        return list;
    if (capacity > 10)
        capacity = 10;

    list.pages = 1 + (members - 1) / capacity;
    list.page = page < 0 ? 0 : page >= list.pages ? list.pages - 1 : page;
    list.first = capacity * list.page;
    list.count = members - list.first < capacity ? members - list.first : capacity;
    list.row_height = row;
    const int width = viewport.w - 2 * margin < 302 ? viewport.w - 2 * margin : 302;
    const int height = header + list.count * row + footer;
    const int x = viewport.x + margin;
    const int y = viewport.y + viewport.h - margin - height;
    const int buttons_y = y + height - footer + 4;
    list.panel = (Ja2TacticalRect){x, y, width, height};
    list.rows = (Ja2TacticalRect){x + 5, y + header, width - 10, list.count * row};
    list.close = (Ja2TacticalRect){x + width - 104, buttons_y, 98, 22};
    if (list.pages > 1) {
        list.previous = (Ja2TacticalRect){x + 6, buttons_y, 38, 22};
        list.next = (Ja2TacticalRect){x + 46, buttons_y, 38, 22};
    }
    return list;
}

Ja2RouteListHit ja2_field_route_list_hit(const Ja2RouteListLayout *list, Ja2TacticalRect toggle, int x, int y)
{
    if (contains(toggle, x, y))
        return JA2_ROUTE_LIST_TOGGLE;
    if (contains(list->close, x, y))
        return JA2_ROUTE_LIST_CLOSE;
    if (list->page > 0 && contains(list->previous, x, y))
        return JA2_ROUTE_LIST_PREVIOUS;
    if (list->page + 1 < list->pages && contains(list->next, x, y))
        return JA2_ROUTE_LIST_NEXT;
    return contains(list->panel, x, y) ? JA2_ROUTE_LIST_BODY : JA2_ROUTE_LIST_NONE;
}

Ja2FieldPosition ja2_field_position(Ja2TacticalRect viewport, int x, int y)
{
    const int width = 144;
    const int height = 28;
    const int margin = 4;
    const int gap = 12;
    if (!contains(viewport, x, y) || viewport.h < height + 2 * margin)
        return (Ja2FieldPosition){0};

    const int right = viewport.x + viewport.w - margin;
    const int bottom = viewport.y + viewport.h - margin;
    const int left = x + gap + width <= right ? x + gap : x - gap - width;
    if (left < viewport.x + margin)
        return (Ja2FieldPosition){0};

    int top = y - height / 2;
    if (top < viewport.y + margin)
        top = viewport.y + margin;
    if (top + height > bottom)
        top = bottom - height;
    return (Ja2FieldPosition){{left, top, width, height}, x, y};
}

bool ja2_field_chip_at(Ja2FieldPosition position, int x, int y)
{
    return contains(position.chip, x, y);
}

bool ja2_field_keep(Ja2FieldPosition position, int x, int y)
{
    if (!position.chip.w || y < position.y - 12 || y > position.y + 12)
        return ja2_field_chip_at(position, x, y);

    const int left = position.chip.x < position.x ? position.chip.x : position.x - 4;
    const int right = position.chip.x < position.x ? position.x + 5 :
        position.chip.x + position.chip.w;
    return (x >= left && x < right) || ja2_field_chip_at(position, x, y);
}
