// Native rendering and input bridge for the tactical message log.
#include "hud_log_game.h"
#include "strategy_actions_game.h"
#include "tactical_actions_game.h"
#include "tactical_aid_game.h"

#include "sgp.h"
#include "Font.h"
#include "Font Control.h"
#include "Game Clock.h"
#include "Handle UI.h"
#include "Isometric Utils.h"
#include "Interface.h"
#include "Map Information.h"
#include "Overhead.h"
#include "Render Dirty.h"
#include "renderworld.h"
#include "Soldier Find.h"
#include "strategicmap.h"
#include "worlddef.h"
#include "Soldier Control.h"
#include "Timer Control.h"
#include "WordWrap.h"
#include "message.h"
#include "vsurface.h"

#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace {
Ja2HudLog log_state{};
struct LogAid {
    uint64_t sequence = 0;
    Ja2TacticalLogAid offer{};

    bool operator==(const LogAid &other) const
    {
        return sequence == other.sequence && offer == other.offer;
    }
};
struct LogView {
    Ja2HudLogLayout layout{};
    Ja2TacticalPress press{};
    Ja2TacticalRect text{};
    std::vector<uint64_t> rows;
    int pitch = 0;
    uint64_t pressed_row = 0;
    bool strategic = false;
    Ja2TacticalRect aid_button{}, confirm_button{}, cancel_button{};
    unsigned pressed_route = 0;
    bool pressed_aid_preview = false;
    LogAid aid{}, shown_aid{};
    Ja2TacticalLogAid pressed_aid{};
    unsigned aid_checked = 0, aid_log_revision = 0, aid_revision = 0;
};
LogView current, side;
constexpr int log_aid_action = JA2_HUD_LOG_BACKGROUND + 1;
constexpr int aid_rows = 3;
constexpr int log_confirm_aid = log_aid_action + 1;
constexpr int log_cancel_aid = log_confirm_aid + 1;
struct RoutePreview {
    LogView *view = nullptr;
    TacticalAidRoute route{};
    unsigned revision = 0;
};
RoutePreview route_preview;

void close_route_preview()
{
    if (!route_preview.view)
        return;
    ++route_preview.view->aid_revision;
    route_preview.view->confirm_button = route_preview.view->cancel_button = {};
    route_preview.view = nullptr;
    ++route_preview.revision;
}

bool inside(Ja2TacticalRect box, int x, int y)
{
    return x >= box.x && x < box.x + box.w && y >= box.y && y < box.y + box.h;
}
struct LogNavigation {
    uint64_t anchor, unread_after;
    Ja2HudLogFilter filter;
};
LogNavigation strategy_navigation{0, 0, JA2_HUD_LOG_STRATEGY};

LogNavigation navigation()
{
    return {log_state.anchor, log_state.unread_after, log_state.filter};
}

void set_navigation(LogNavigation view)
{
    log_state.anchor = view.anchor;
    log_state.unread_after = view.unread_after;
    log_state.filter = view.filter;
}

// Both panels read the same native message ring. Keep their filters and scroll positions independent.
struct SideNavigation {
    const bool strategic;
    const LogNavigation saved;

    explicit SideNavigation(bool map) : strategic(map), saved(navigation())
    {
        if (strategic)
            set_navigation(strategy_navigation);
    }

    ~SideNavigation()
    {
        if (strategic) {
            strategy_navigation = navigation();
            set_navigation(saved);
        }
    }
};

#if defined(GERMAN)
const CHAR16 *const filters[] = {u"Alle", u"Kampf", u"Strategie", u"Dringend"};
const CHAR16 *const latest = u"Neueste";
constexpr CHAR16 shot_interrupted[] = u"Schuss unterbrochen (%s).";
constexpr CHAR16 bleeding[] = u"%s blutet.";
constexpr CHAR16 aid_caption[] = u"Verbinden", aid_cost[] = u"%d AP";
constexpr CHAR16 route_offer[] = u"Weg prüfen", route_header[] = u"Zum Patienten", route_ap[] = u"AP bis Verband", route_go[] = u"Los", route_cancel[] = u"Abbruch", route_blocked[] = u"Kein Weg", route_kit[] = u"Kein Verband", route_no_ap[] = u"Zu wenig AP";
constexpr CHAR16 route_compact[] = u"Weg";
#elif defined(FRENCH)
const CHAR16 *const filters[] = {u"Tout", u"Combat", u"Stratégie", u"Urgent"};
const CHAR16 *const latest = u"Derniers";
constexpr CHAR16 shot_interrupted[] = u"Tir interrompu (%s).";
constexpr CHAR16 bleeding[] = u"%s saigne.";
constexpr CHAR16 aid_caption[] = u"Soigner", aid_cost[] = u"%d PA";
constexpr CHAR16 route_offer[] = u"Voir le trajet", route_header[] = u"Vers le blessé", route_ap[] = u"PA avant le soin", route_go[] = u"Aller", route_cancel[] = u"Annuler", route_blocked[] = u"Pas de trajet", route_kit[] = u"Sans trousse", route_no_ap[] = u"Peu de PA";
constexpr CHAR16 route_compact[] = u"Trajet";
#elif defined(POLISH)
const CHAR16 *const filters[] = {u"Wszystkie", u"Walka", u"Strategia", u"Pilne"};
const CHAR16 *const latest = u"Najnowsze";
constexpr CHAR16 shot_interrupted[] = u"Strzał przerwany (%s).";
constexpr CHAR16 bleeding[] = u"%s krwawi.";
constexpr CHAR16 aid_caption[] = u"Opatrz", aid_cost[] = u"%d PA";
constexpr CHAR16 route_offer[] = u"Pokaż trasę", route_header[] = u"Do rannego", route_ap[] = u"PA do opatrzenia", route_go[] = u"Idź", route_cancel[] = u"Anuluj", route_blocked[] = u"Brak trasy", route_kit[] = u"Bez apteczki", route_no_ap[] = u"Za mało PA";
constexpr CHAR16 route_compact[] = u"Trasa";
#elif defined(RUSSIAN)
const CHAR16 *const filters[] = {u"Все", u"Бой", u"Стратегия", u"Срочно"};
const CHAR16 *const latest = u"Последние";
constexpr CHAR16 shot_interrupted[] = u"Выстрел прерван (%s).";
constexpr CHAR16 bleeding[] = u"%s теряет кровь.";
constexpr CHAR16 aid_caption[] = u"Перевязать", aid_cost[] = u"%d ОД";
constexpr CHAR16 route_offer[] = u"Показать путь", route_header[] = u"К раненому", route_ap[] = u"ОД до перевязки", route_go[] = u"Идти", route_cancel[] = u"Отмена", route_blocked[] = u"Нет пути", route_kit[] = u"Нет аптечки", route_no_ap[] = u"Мало ОД";
constexpr CHAR16 route_compact[] = u"Маршрут";
#else
const CHAR16 *const filters[] = {u"All", u"Combat", u"Strategy", u"Urgent"};
const CHAR16 *const latest = u"Latest";
constexpr CHAR16 shot_interrupted[] = u"Shot interrupted (%s).";
constexpr CHAR16 bleeding[] = u"%s is bleeding.";
constexpr CHAR16 aid_caption[] = u"First aid", aid_cost[] = u"%d AP";
constexpr CHAR16 route_offer[] = u"Preview route", route_header[] = u"Approach patient", route_ap[] = u"AP to start aid", route_go[] = u"Go", route_cancel[] = u"Cancel", route_blocked[] = u"No route", route_kit[] = u"No kit", route_no_ap[] = u"Too few AP";
constexpr CHAR16 route_compact[] = u"Route";
#endif

struct Line { std::u16string text; unsigned color; uint64_t focus; };
std::vector<Line> lines;
unsigned rendered_revision = unsigned(-1);
int rendered_width = 0, rendered_rows = 0;
Ja2HudLogFilter rendered_filter = JA2_HUD_LOG_ALL;
uint64_t rendered_anchor;
bool rendered_strategic;

void prepare_lines(int width, int rows, bool strategic)
{
    const bool fresh = rendered_revision == log_state.revision && rendered_width == width && rendered_rows == rows &&
        rendered_filter == log_state.filter && rendered_anchor == log_state.anchor && rendered_strategic == strategic;
    if (fresh)
        return;

    lines.clear();
    rendered_revision = log_state.revision;
    rendered_width = width;
    rendered_rows = rows;
    rendered_filter = log_state.filter;
    rendered_anchor = log_state.anchor;
    rendered_strategic = strategic;

    for (unsigned offset = 0; lines.size() < static_cast<size_t>(rows); ++offset) {
        const Ja2HudLogEntry *entry = ja2_hud_log_read(&log_state, offset);
        if (!entry)
            break;
        CHAR16 message[JA2_HUD_LOG_TEXT + 16]{};
        const bool linked = strategic ? ja2_hud_log_sector_valid(entry->sector) : entry->soldier.instance != 0;
        const uint64_t focus = linked ? entry->sequence : 0;
        if (entry->minute == JA2_HUD_LOG_UNKNOWN_MINUTE) {
            swprintf(message, sizeof(message) / sizeof(message[0]), u"%s", entry->text);
        } else {
            const unsigned local_minute = entry->minute % 1440;
            swprintf(message, sizeof(message) / sizeof(message[0]), focus ? u"%02d:%02d  > %s" : u"%02d:%02d  %s",
                int(local_minute / 60), int(local_minute % 60), entry->text);
        }
        UINT16 measured_width = 0;
        WRAPPED_STRING *wrapped = LineWrap(TINYFONT1, width - 2, &measured_width, u"%s", message);
        std::array<WRAPPED_STRING *, 32> visible{};
        size_t used = 0;
        const size_t room = rows - lines.size();
        auto *remaining = wrapped;
        for (; remaining && used < std::min(room, visible.size()); remaining = remaining->pNextWrappedString)
            visible[used++] = remaining;
        const unsigned color = entry->urgent ? FONT_MCOLOR_RED :
            (entry->color ? entry->color : FONT_MCOLOR_WHITE);
        if (remaining) {
            CHAR16 last_line[JA2_HUD_LOG_TEXT + 20]{};
            swprintf(last_line, sizeof(last_line) / sizeof(*last_line), u"%s...", visible[--used]->sString);
            ReduceStringLength(last_line, width - 2, TINYFONT1);
            lines.push_back({last_line, color, focus});
        }
        while (used)
            lines.push_back({visible[--used]->sString, color, focus});
        DeleteWrappedString(wrapped);
    }
}

void refresh_aid(LogView &view, bool force = false)
{
    const unsigned now = GetJA2Clock();
    if (!force && view.aid_log_revision == log_state.revision && now - view.aid_checked < 100)
        return;
    view.aid_checked = now;
    view.aid_log_revision = log_state.revision;

    LogAid choice;
    if (!view.strategic && view.layout.panel.w && view.pitch > 0) {
        const int rows = view.text.h / view.pitch;
        prepare_lines(view.text.w, std::max(0, rows), false);
        const auto limit = std::min(lines.size(), static_cast<size_t>(std::max(0, rows - aid_rows)));
        uint64_t previous = 0;
        for (size_t i = 0; i < limit; ++i) {
            const auto sequence = lines[i].focus;
            if (!sequence || sequence == previous)
                continue;
            previous = sequence;
            const auto *entry = ja2_hud_log_find(&log_state, sequence);
            if (!entry)
                continue;
            const auto offer = ja2_tactical_log_aid(entry->soldier.id, entry->soldier.instance);
            if (offer.helper && (!choice.sequence || offer.ready() || (offer.approach && !choice.offer.approach)))
                choice = {sequence, offer};
            if (offer.ready())
                break;
        }
    }
    if (!(choice == view.aid)) {
        view.aid = choice;
        ++view.aid_revision;
    }
}

void label(UINT32 surface, Ja2TacticalRect box, const CHAR16 *caption, unsigned color)
{
    SetFontDestBuffer(surface, box.x + 2, box.y, box.x + box.w - 2, box.y + box.h, FALSE);
    SetFontForeground(color);
    CHAR16 text[48]{};
    swprintf(text, sizeof(text) / sizeof(text[0]), u"%s", caption);
    if (StringPixLength(text, TINYFONT1) > box.w - 6)
        ReduceStringLength(text, box.w - 6, TINYFONT1);
    const INT32 text_width = StringPixLength(text, TINYFONT1);
    mprintf(box.x + std::max(2, (box.w - text_width) / 2), box.y + (box.h - GetFontHeight(TINYFONT1)) / 2,
        u"%s", text);
}
bool log_pointer(LogView &view, Ja2TacticalPointer phase,
                 int x, int y, uintptr_t device, bool allowed)
{
    int hit = allowed ? ja2_hud_log_hit(&view.layout, x, y) : -1;
    const auto &box = view.aid_button;
    if (hit == JA2_HUD_LOG_BACKGROUND && route_preview.view == &view) {
        if (inside(view.confirm_button, x, y))
            hit = log_confirm_aid;
        else if (inside(view.cancel_button, x, y))
            hit = log_cancel_aid;
    } else if (hit == JA2_HUD_LOG_BACKGROUND && inside(box, x, y)) {
        hit = log_aid_action;
    }
    uint64_t row = 0;
    if (hit == log_aid_action)
        row = view.shown_aid.sequence;
    else if (hit == JA2_HUD_LOG_BACKGROUND)
        row = ja2_hud_log_row_hit(view.text, view.pitch, view.rows.data(), view.rows.size(), x, y);
    auto &held = view.press;
    if (!held.captured && phase == JA2_TACTICAL_DOWN) {
        view.pressed_row = row;
        view.pressed_route = route_preview.revision;
        view.pressed_aid_preview = (hit == log_confirm_aid || hit == log_cancel_aid);
        view.pressed_aid = hit == log_aid_action ? view.shown_aid.offer : Ja2TacticalLogAid{};
    } else if (held.captured && held.device == device && row != view.pressed_row) {
        view.pressed_row = 0;
    }

    const auto action = hit < 0 ? JA2_TACTICAL_NONE : static_cast<Ja2TacticalAction>(hit + 1);
    const auto event = ja2_tactical_press(&held, phase, action, device);
    if (!held.captured)
        view.pressed_aid_preview = false;
    if (event.action == JA2_TACTICAL_NONE)
        return event.consumed;
    const int button = event.action - 1;
    if (button == log_confirm_aid || button == log_cancel_aid) {
        if (route_preview.view != &view || view.pressed_route != route_preview.revision)
            return event.consumed;
        if (button == log_cancel_aid) {
            close_route_preview();
        } else if (route_preview.route.status == JA2_AID_READY) {
            const auto &route = route_preview.route;
            if (ja2_tactical_confirm_log_aid(route)) {
                close_route_preview();
            } else {
                const auto updated = ja2_tactical_quote_log_aid(route.patient, route.patient_instance);
                if (updated == route || !updated.helper_instance) {
                    close_route_preview();
                } else {
                    route_preview.route = updated;
                    ++route_preview.revision;
                    ++view.aid_revision;
                }
            }
        }
        return event.consumed;
    }
    if (route_preview.view == &view)
        close_route_preview();
    if (button < JA2_HUD_LOG_FILTERS)
        ja2_hud_log_filter(&log_state, static_cast<Ja2HudLogFilter>(button));
    else if (button == JA2_HUD_LOG_LATEST)
        ja2_hud_log_latest(&log_state);
    else if (button == JA2_HUD_LOG_OLDER || button == JA2_HUD_LOG_NEWER)
        ja2_hud_log_scroll(&log_state, button == JA2_HUD_LOG_OLDER);
    else if ((button == JA2_HUD_LOG_BACKGROUND || button == log_aid_action) && view.pressed_row) {
        const auto *entry = ja2_hud_log_find(&log_state, view.pressed_row);
        if (entry) {
            if (button == log_aid_action) {
                if (view.pressed_aid == view.shown_aid.offer) {
                    if (view.pressed_aid.approach) {
                        auto quote = ja2_tactical_quote_log_aid(entry->soldier.id, entry->soldier.instance);
                        if (quote.helper_instance == view.pressed_aid.helper) {
                            close_route_preview();
                            route_preview.view = &view;
                            route_preview.route = quote;
                            ++route_preview.revision;
                            ++view.aid_revision;
                        }
                    } else {
                        ja2_tactical_start_log_aid(entry->soldier.id, entry->soldier.instance, view.pressed_aid);
                    }
                }
                refresh_aid(view, true);
            } else if (view.strategic) {
                const auto sector = entry->sector;
                if (ja2_hud_log_sector_valid(sector))
                    ja2_strategy_focus_log_sector(sector.x, sector.y, sector.z);
            } else {
                ja2_tactical_focus_soldier(entry->soldier.id, entry->soldier.instance);
            }
        }
    }
    return event.consumed;
}

void set_layout(LogView &view, const Ja2HudLogLayout &layout)
{
    const auto &old = view.layout.panel;
    const auto &next = layout.panel;
    if (old.x != next.x || old.y != next.y || old.w != next.w || old.h != next.h) {
        if (route_preview.view == &view)
            close_route_preview();
        view.pressed_row = 0;
        view.press.held = JA2_TACTICAL_NONE;
        view.aid = view.shown_aid = {};
        view.aid_button = {};
        view.pitch = 0;
    }
    view.layout = layout;
}

template <typename DrawButton>
void draw_content(UINT32 surface, LogView &view, DrawButton draw_button,
                  int text_padding = 0, bool strategic = false)
{
    SetFont(TINYFONT1);
    SetFontBackground(FONT_MCOLOR_BLACK);
    SetFontShadow(DEFAULT_SHADOW);

    const int pitch = GetFontHeight(TINYFONT1) + 2;
    auto text = view.layout.text;
    text.x += text_padding;
    text.y += text_padding;
    text.w -= 2 * text_padding;
    text.h -= 2 * text_padding;
    const bool changed = view.pitch != pitch || view.text.w != text.w || view.text.h != text.h ||
        view.strategic != strategic;
    view.text = text;
    view.pitch = pitch;
    view.strategic = strategic;
    refresh_aid(view, changed);
    const int rows = std::max(0, text.h / pitch - (view.aid.sequence ? aid_rows : 0));
    prepare_lines(text.w, rows, strategic);
    if (strategic && route_preview.view == &view)
        close_route_preview();
    const bool show_route = route_preview.view == &view;
    const size_t count = show_route ? 0 : lines.size();
    view.rows.clear();
    view.aid_button = {};
    view.shown_aid = {};
    SetFontDestBuffer(surface, text.x, text.y, text.x + text.w, text.y + text.h, FALSE);
    int y = text.y;
    for (size_t i = count; i > 0; --i) {
        const auto &line = lines[i - 1];
        view.rows.push_back(line.focus);
        SetFontForeground(line.color);
        mprintf(text.x, y, u"%s", line.text.c_str());
        y += pitch;
        if (view.aid.sequence && view.aid.sequence == line.focus && (i == 1 || lines[i - 2].focus != line.focus)) {
            view.aid_button = {text.x, y, text.w, aid_rows * pitch - 1};
            view.shown_aid = view.aid;
            for (int row = 0; row < aid_rows; ++row)
                view.rows.push_back(0);
            y += aid_rows * pitch;
        }
    }
    if (view.aid_button.w) {
        const auto box = view.aid_button;
        const auto offer = view.shown_aid.offer;
        draw_button(box, view.press.held == log_aid_action + 1 && (offer.ready() || offer.approach));
        if (!offer.ready() && !offer.approach)
            ShadowVideoSurfaceRect(surface, box.x + 1, box.y + 1, box.x + box.w - 1, box.y + box.h - 1);
        CHAR16 cost[24]{};
        const CHAR16 *detail = offer.approach ? nullptr : offer.problem;
        if (offer.ap) {
            swprintf(cost, sizeof(cost) / sizeof(*cost), aid_cost, offer.ap);
            detail = cost;
        }
        if (detail) {
            const int top = box.y + (box.h - 2 * pitch) / 2;
            label(surface, {box.x, top, box.w, pitch}, aid_caption,
                offer.ready() ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
            label(surface, {box.x, top + pitch, box.w, pitch}, detail, FONT_MCOLOR_WHITE);
        } else {
            const auto *caption = aid_caption;
            if (offer.approach)
                caption = StringPixLength(const_cast<CHAR16 *>(route_offer), TINYFONT1) <= box.w - 6
                    ? route_offer : route_compact;
            label(surface, box, caption, FONT_MCOLOR_LTYELLOW);
        }
    }

    if (show_route) {
        const auto &route = route_preview.route;
        const bool ready = route.status == JA2_AID_READY;
        const int gap = 3;
        const int half = (text.w - gap) / 2;
        const int button_height = std::max(pitch + 3, 20);
        const int widest_caption = std::max(StringPixLength(const_cast<CHAR16 *>(route_go), TINYFONT1),
            StringPixLength(const_cast<CHAR16 *>(route_cancel), TINYFONT1));
        const bool stack = ready && half < widest_caption + 6 && text.h >= 3 * pitch + 2 * button_height + gap;
        const int controls_height = stack ? 2 * button_height + gap : button_height;
        const int summary_height = std::min(3 * pitch, text.h - controls_height);
        const int top = text.y + std::max(0, (text.h - summary_height - controls_height) / 2);
        const int caption_pitch = std::max<int>(GetFontHeight(TINYFONT1), summary_height / 3);
        const auto *heading = StringPixLength(const_cast<CHAR16 *>(route_header), TINYFONT1) <= text.w - 6
            ? route_header : route_compact;
        label(surface, {text.x, top, text.w, caption_pitch}, heading, FONT_MCOLOR_LTYELLOW);
        auto *patient = MercPtrs[route.patient];
        if (patient && patient->uiUniqueSoldierIdValue == route.patient_instance)
            label(surface, {text.x, top + caption_pitch, text.w, caption_pitch}, patient->GetName(), FONT_MCOLOR_WHITE);
        const CHAR16 *detail = route_blocked;
        CHAR16 cost[40]{};
        if (route.status == JA2_AID_NO_AP)
            detail = route_no_ap;
        else if (route.status == JA2_AID_NO_KIT || route.status == JA2_AID_CANNOT_EQUIP)
            detail = route_kit;
        else if (ready && route.in_turn) {
            swprintf(cost, sizeof(cost) / sizeof(*cost), u"%s %d", route_ap, route.ap());
            if (StringPixLength(cost, TINYFONT1) > text.w - 6)
                swprintf(cost, sizeof(cost) / sizeof(*cost), aid_cost, route.ap());
            detail = cost;
        } else if (ready)
            detail = u"";
        label(surface, {text.x, top + 2 * caption_pitch, text.w, caption_pitch}, detail, FONT_MCOLOR_WHITE);
        const int button_y = top + summary_height;
        view.confirm_button = ready ? Ja2TacticalRect{text.x, button_y, stack ? text.w : half, button_height}
            : Ja2TacticalRect{};
        view.cancel_button = ready && !stack
            ? Ja2TacticalRect{text.x + half + gap, button_y, text.w - half - gap, button_height}
            : Ja2TacticalRect{text.x, button_y + (stack ? button_height + gap : 0), text.w, button_height};
        if (ready) {
            draw_button(view.confirm_button, view.press.held == log_confirm_aid + 1);
            label(surface, view.confirm_button, route_go, FONT_MCOLOR_LTYELLOW);
        }
        draw_button(view.cancel_button, view.press.held == log_cancel_aid + 1);
        label(surface, view.cancel_button, route_cancel, FONT_MCOLOR_WHITE);
    }

    CHAR16 jump[48]{};
    const unsigned unread = ja2_hud_log_unread(&log_state);
    if (unread) {
        swprintf(jump, sizeof(jump) / sizeof(jump[0]), u"%s +%d", latest, int(unread));
        if (StringPixLength(jump, TINYFONT1) > view.layout.buttons[JA2_HUD_LOG_LATEST].w - 6)
            swprintf(jump, sizeof(jump) / sizeof(jump[0]), u"+%d", int(unread));
    }
    const CHAR16 *footer[] = {u"<<", u">>", unread ? jump : latest};
    for (int i = 0; i < JA2_HUD_LOG_CONTROLS; ++i) {
        const auto box = view.layout.buttons[i];
        if (!box.w)
            continue;
        const bool selected = i == log_state.filter || (i == JA2_HUD_LOG_LATEST && unread);
        draw_button(box, view.press.held == i + 1);
        label(surface, box, i < JA2_HUD_LOG_FILTERS ? filters[i] : footer[i - JA2_HUD_LOG_FILTERS],
              selected ? FONT_MCOLOR_LTYELLOW : FONT_MCOLOR_WHITE);
    }
}
} // namespace

static void add_native_message(const char16_t *text, unsigned color, unsigned priority,
                              unsigned minute, bool strategic, Ja2HudLogSector sector)
{
    switch (priority) {
    case MSG_INTERFACE:
    case MSG_DIALOG:
    case MSG_UI_FEEDBACK:
    case MSG_SKULL_UI_FEEDBACK:
    case MSG_MAP_UI_POSITION_MIDDLE:
    case MSG_MAP_UI_POSITION_UPPER:
    case MSG_MAP_UI_POSITION_LOWER:
        break;
    default:
        return;
    }
    const bool typed = ja2_hud_log_sector_valid(sector);
    const bool urgent = priority == MSG_SKULL_UI_FEEDBACK ||
        (priority == MSG_INTERFACE && (color == FONT_MCOLOR_RED || (typed && color == FONT_MCOLOR_DKRED)));
    if (typed)
        ja2_hud_log_add_at_sector(&log_state, urgent, minute, color, text, sector);
    else
        ja2_hud_log_add(&log_state, strategic ? JA2_HUD_LOG_STRATEGY : JA2_HUD_LOG_COMBAT,
            urgent, minute, color, text, {});
}

void ja2_hud_log_native(const char16_t *text, unsigned color, unsigned priority, bool strategic, Ja2HudLogSector sector)
{
    add_native_message(text, color, priority, GetWorldTotalMin(), strategic, sector);
}

void ja2_hud_log_native_history(const char16_t *text, unsigned color, unsigned priority)
{
    // The legacy map message records have priority and color but no in-game time or target.
    add_native_message(text, color, priority, JA2_HUD_LOG_UNKNOWN_MINUTE, true, {});
}

void ja2_hud_log_native_clear()
{
    close_route_preview();
    ja2_tactical_aid_route_cancel();
    ja2_hud_log_clear(&log_state);
    strategy_navigation = {0, 0, JA2_HUD_LOG_STRATEGY};
}

void ja2_hud_log_shot_interrupted(const char16_t *merc)
{
    CHAR16 text[96]{};
    swprintf(text, sizeof(text) / sizeof(*text), shot_interrupted, merc);
    ja2_hud_log_native(text, FONT_MCOLOR_LTYELLOW, MSG_UI_FEEDBACK, false);
}

void ja2_hud_log_bleeding(SOLDIERTYPE &soldier)
{
    CHAR16 text[96]{};
    swprintf(text, sizeof(text) / sizeof(*text), bleeding, soldier.GetName());
    const Ja2HudLogSoldier subject{
        soldier.ubID, soldier.bVisible != -1 ? soldier.uiUniqueSoldierIdValue : 0
    };
    ja2_hud_log_add(&log_state, JA2_HUD_LOG_COMBAT, true, GetWorldTotalMin(), FONT_MCOLOR_RED, text, subject);
}

void ja2_hud_log_side_cancel_pointer()
{
    if (route_preview.view == &side)
        close_route_preview();
    side.press = {};
    side.pressed_row = 0;
    side.pressed_aid_preview = false;
}

void ja2_hud_log_cancel_pointer()
{
    if (route_preview.view == &current)
        close_route_preview();
    current.press = {};
    current.pressed_row = 0;
    current.pressed_aid_preview = false;
}

void ja2_hud_log_render_aid_path()
{
    if (gfScrollPending || gfScrollInertia)
        return;
    if (!route_preview.view)
        return;
    const auto &route = route_preview.route;
    const auto *actor = MercPtrs[route.helper];
    if (!actor || !gfWorldLoaded || gWorldSectorX != route.x || gWorldSectorY != route.y || gbWorldSectorZ != route.z ||
        gsInterfaceLevel != route.level || gusSelectedSoldier != route.helper ||
        actor->uiUniqueSoldierIdValue != route.helper_instance ||
        !ja2_tactical_log_aid(route.patient, route.patient_instance).approach ||
        actor->sGridNo != route.start || MercPtrs[route.patient]->sGridNo != route.target ||
        (route.in_turn && gTacticalStatus.ubCurrentTeam != gbPlayerNum)) {
        close_route_preview();
        return;
    }

    int grid = route.start;
    for (unsigned step = 0; step < route.length; ++step) {
        grid = NewGridNo(grid, DirectionInc(route.steps[step]));
        INT16 x, y;
        GetGridNoScreenPos(grid, route.level, &x, &y);
        x -= WORLD_TILE_X / 2;
        y += WORLD_TILE_Y / 2;
        const int radius = grid == route.destination ? 4 : 2;
        if (x - radius < gsVIEWPORT_START_X || y - radius < gsVIEWPORT_WINDOW_START_Y ||
            x + radius + 1 >= gsVIEWPORT_END_X || y + radius + 1 >= gsVIEWPORT_WINDOW_END_Y)
            continue;
        const auto background = RegisterBackgroundRect(BGND_FLAG_SINGLE, nullptr,
            x - radius, y - radius, x + radius + 1, y + radius + 1);
        if (background < 0)
            continue;
        SetBackgroundRectFilled(background);
        ColorFillVideoSurfaceArea(FRAME_BUFFER, x - radius, y - radius, x + radius + 1, y + radius + 1, 0x2104);
        ColorFillVideoSurfaceArea(FRAME_BUFFER, x - radius + 1, y - radius + 1, x + radius, y + radius,
            route.status == JA2_AID_READY ? 0xffbd : 0xe9a4);
    }
}

void ja2_hud_log_leave()
{
    set_layout(current, {});
}

bool ja2_hud_log_aid_preview_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    if (route_preview.view != &current)
        return false;
    const bool hit = allowed &&
        (inside(current.confirm_button, x, y) || inside(current.cancel_button, x, y));
    if (current.press.captured) {
        if (current.press.device == device)
            return current.pressed_aid_preview && log_pointer(current, phase, x, y, device, hit);
        return hit && phase != JA2_TACTICAL_UP;
    }
    return hit && log_pointer(current, phase, x, y, device, true);
}

bool ja2_hud_log_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed)
{
    return log_pointer(current, phase, x, y, device, allowed);
}

bool ja2_hud_log_pointer_captured(uintptr_t device)
{
    return current.press.captured && current.press.device == device;
}

bool ja2_hud_log_pointer_captured_device(uintptr_t *device)
{
    if (!current.press.captured)
        return false;
    if (device)
        *device = current.press.device;
    return true;
}

bool ja2_hud_log_side_pointer_captured_device(uintptr_t *device)
{
    if (!side.press.captured)
        return false;
    if (device)
        *device = side.press.device;
    return true;
}

bool ja2_hud_log_side_pointer(Ja2TacticalPointer phase, int x, int y, uintptr_t device, bool allowed, bool strategic)
{
    SideNavigation nav(strategic);
    return log_pointer(side, phase, x, y, device, allowed);
}

uint64_t ja2_hud_log_side_revision()
{
    refresh_aid(side);
    return (uint64_t(log_state.revision + side.aid_revision) << 8) | unsigned(side.press.held);
}

bool ja2_hud_log_has_ready_aid(unsigned id, unsigned instance)
{
    for (const auto *view : {&current, &side}) {
        if (!view->aid_button.w || !view->shown_aid.offer.ready())
            continue;
        const auto *entry = ja2_hud_log_find(&log_state, view->shown_aid.sequence);
        if (entry && entry->soldier.id == id && entry->soldier.instance == instance)
            return true;
    }
    return false;
}

void ja2_hud_log_side_hide()
{
    set_layout(side, {});
    side.press = {};
    side.pressed_aid_preview = false;
}

void ja2_hud_log_side_render(uint32_t surface, const Ja2HudLogLayout &layout, bool strategic)
{
    SideNavigation nav(strategic);
    set_layout(side, layout);
    SaveFontSettings();
    ja2_tactical_hud_panel(surface, layout.panel);
    ColorFillVideoSurfaceArea(surface, layout.text.x, layout.text.y,
                             layout.text.x + layout.text.w, layout.text.y + layout.text.h, 0x0841);
    draw_content(surface, side, [surface](Ja2TacticalRect box, bool down) {
        ja2_tactical_hud_button(surface, box, down);
    }, 5, strategic);
    RestoreFontSettings();
}

void ja2_hud_log_render(Ja2TacticalRect controls, int hud_y, bool full_wing,
                        void (*draw_panel)(Ja2TacticalRect), bool (*draw_button)(Ja2TacticalRect, bool))
{
    set_layout(current, ja2_hud_log_layout(SCREEN_WIDTH, SCREEN_HEIGHT, hud_y, controls, full_wing));
    if (!current.layout.panel.w)
        return;

    draw_panel(current.layout.panel);
    draw_content(FRAME_BUFFER, current, draw_button);
}
