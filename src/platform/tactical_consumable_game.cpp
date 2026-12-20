#include "sgp.h"
#include "tactical_consumable_game.h"
#include "tactical_inventory_game.h"

#include "Drugs And Alcohol.h"
#include "Food.h"
#include "GameSettings.h"
#include "Handle UI.h"
#include "Interface.h"
#include "Items.h"
#include "Points.h"
#include "Smell.h"
#include "Soldier macros.h"
#include "faces.h"
#include "mapscreen.h"

namespace {
using Effect = TacticalConsumableEffect;

TacticalConsumable inspect(SOLDIERTYPE *actor, int8_t slot)
{
    auto &object = actor->inv[slot];
    if (!object.exists())
        return {};

    const unsigned id = object.usItem;
    const auto &item = Item[id];
    const auto food_type = item.foodtype;
    const bool uses_food = gGameOptions.fFoodSystem && food_type != 0;
    const FOODTYPE *food = uses_food && food_type < FOOD_TYPE_MAX ? &Food[food_type] : nullptr;
    const bool drink = food && food->bDrinkPoints > food->bFoodPoints;
    const unsigned quality = object[0]->data.objectStatus > 0 ? object[0]->data.objectStatus : 0;
    bool usable = quality > 0;
    bool needed = true;
    int ap = 0;
    Effect effect = Effect::None;

    if (HasItemFlag(id, CAMO_REMOVAL) && gGameExternalOptions.fCamoRemoving) {
        effect = Effect::RemoveCamo;
        ap = APBPConstants[AP_CAMOFLAGE] / 2;
        needed = actor->bCamo || actor->urbanCamo || actor->desertCamo || actor->snowCamo;
    } else if (item.camouflagekit || item.canteen) {
        return {};
    } else if (id == JAR_ELIXIR) {
        effect = Effect::Elixir;
        ap = APBPConstants[AP_CAMOFLAGE];
        usable = quality > 0 && TotalPoints(&object) >= 2;
        needed = actor->aiData.bMonsterSmell < NORMAL_HUMAN_SMELL_STRENGTH - 1;
    } else if (item.drugtype & (DRUG_ADRENALINE | DRUG_REGENERATION | DRUG_CUREPOISON)) {
        const auto drugs = item.drugtype;
        const bool stimulant = drugs & DRUG_ADRENALINE;
        const bool regen = drugs & DRUG_REGENERATION;
        const bool antidote = drugs & DRUG_CUREPOISON;
        const bool can_regenerate = actor->stats.bLife < actor->stats.bLifeMax &&
            actor->bRegenerationCounter < REGEN_POINTS_PER_BOOSTER &&
            actor->bRegenBoostersUsedToday < REGEN_POINTS_PER_BOOSTER;
        needed = stimulant || (regen && can_regenerate) || (antidote && actor->bPoisonSum > 0);
        effect = stimulant ? Effect::Stimulant : regen ? Effect::Regeneration :
            (drugs & DRUG_BLIND) ? Effect::AntidoteVision : Effect::Antidote;
        usable = usable && actor->ubProfile != NO_PROFILE && (!uses_food || (food && food->ubPortionSize));
        if (food)
            ap = APBPConstants[drink ? AP_DRINK : AP_EAT];
    } else if (!item.drugtype && drink && food->bDrinkPoints > 0) {
        const float condition = object[0]->data.bTemperature / OVERHEATING_MAX_TEMPERATURE;
        effect = condition < FOOD_BAD_THRESHOLD ? Effect::SpoiledDrink : Effect::Drink;
        const int threshold = FoodMoraleMods[FOOD_MERC_REFUSAL].bThreshold;
        needed = (food->bFoodPoints > 0 && actor->bFoodLevel <= threshold) ||
            (food->bDrinkPoints > 0 && actor->bDrinkLevel <= threshold);
        usable = usable && food->ubPortionSize;
        ap = APBPConstants[AP_DRINK];
    } else {
        return {};
    }

    return {id, slot, effect,
        ja2_tactical_gear_status({true, usable, ja2_tactical_slot_accessible(actor, slot), needed,
            !ap || EnoughPoints(actor, ap, 0, FALSE) != 0}),
        ap, object[0], quality};
}

bool prefer(Ja2TacticalGearStatus candidate, Ja2TacticalGearStatus previous)
{
    // Prefer a usable, reachable stack of the same named item to a blocked one.
    return candidate == JA2_GEAR_READY ||
        ((previous == JA2_GEAR_UNUSABLE || previous == JA2_GEAR_BLOCKED) &&
         (candidate == JA2_GEAR_NO_AP || candidate == JA2_GEAR_DONE));
}
}

TacticalConsumables ja2_tactical_consumables(SOLDIERTYPE *actor)
{
    TacticalConsumables list;
    if (!actor || AM_AN_EPC(actor))
        return list;
    for (int8_t slot = HANDPOS; slot < NUM_INV_SLOTS; ++slot) {
        const auto choice = inspect(actor, slot);
        if (!choice.item)
            continue;
        unsigned i = 0;
        while (i < list.count && list.items[i].item != choice.item)
            ++i;
        if (i == list.count)
            list.items[list.count++] = choice;
        else if (list.items[i].status != JA2_GEAR_READY && prefer(choice.status, list.items[i].status))
            list.items[i] = choice;
    }
    return list;
}

bool ja2_tactical_consumable_ready(SOLDIERTYPE *actor, const TacticalConsumable &choice)
{
    if (!actor || choice.status != JA2_GEAR_READY || !choice.entry ||
        choice.slot < HANDPOS || choice.slot >= NUM_INV_SLOTS)
        return false;
    const auto current = inspect(actor, choice.slot);
    return current.status == JA2_GEAR_READY && current.entry == choice.entry &&
        current.item == choice.item && current.effect == choice.effect &&
        current.ap == choice.ap && current.quality == choice.quality;
}

bool ja2_tactical_use_consumable(SOLDIERTYPE *actor, const TacticalConsumable &choice)
{
    if (!ja2_tactical_consumable_ready(actor, choice))
        return false;

    auto *object = &actor->inv[choice.slot];
    BOOLEAN good_ap = FALSE;
    switch (choice.effect) {
    case Effect::RemoveCamo:
        if (!ApplyCammo(actor, object, &good_ap) || !good_ap)
            return false;
        if (gGameExternalOptions.fShowCamouflageFaces) {
            SetCamoFace(actor);
            DeleteSoldierFace(actor);
            actor->iFaceIndex = InitSoldierFace(actor);
        }
        break;
    case Effect::Elixir:
        if (!ApplyElixir(actor, object, &good_ap) || !good_ap)
            return false;
        break;
    case Effect::Drink:
    case Effect::SpoiledDrink:
        if (!ApplyFood(actor, object, FALSE, FALSE))
            return false;
        break;
    case Effect::Stimulant:
    case Effect::Regeneration:
    case Effect::Antidote:
    case Effect::AntidoteVision:
        if (!ApplyDrugs(actor, object))
            return false;
        break;
    default:
        return false;
    }
    actor->DoMercBattleSound(BATTLE_SOUND_COOL1);
    fCharacterInfoPanelDirty = TRUE;
    gfUIForceReExamineCursorData = TRUE;
    DirtyMercPanelInterface(actor, DIRTYLEVEL2);
    return true;
}

#if defined(GERMAN)
static const char16_t *const labels[] = {u"Verbrauchsmittel", u"Zurück", u"<", u">"};
static const char16_t *const effects[] = {u"", u"Anregend, Einbruch möglich", u"Heilt, Folgedosen schwächer",
    u"Gegen Gift", u"Gegen Gift, Sehstörung möglich", u"Stellt Ausdauer wieder her", u"Tarnt vor Kreaturen",
    u"Entfernt aufgetragene Tarnung", u"Verdorben, Vergiftung möglich"};
#elif defined(FRENCH)
static const char16_t *const labels[] = {u"Consommables", u"Retour", u"<", u">"};
static const char16_t *const effects[] = {u"", u"Stimulant, contrecoup possible", u"Soigne, doses suivantes réduites",
    u"Contre le poison", u"Contre le poison, risque visuel", u"Restaure le souffle", u"Masque l'odeur",
    u"Retire le camouflage appliqué", u"Avarié, risque d'intoxication"};
#elif defined(POLISH)
static const char16_t *const labels[] = {u"Przedmioty zużywalne", u"Wstecz", u"<", u">"};
static const char16_t *const effects[] = {u"", u"Pobudza, możliwy spadek sił", u"Leczy, kolejne dawki słabsze",
    u"Przeciw zatruciu", u"Przeciw zatruciu, ryzyko dla wzroku", u"Przywraca wytrzymałość", u"Maskuje zapach",
    u"Usuwa nałożony kamuflaż", u"Zepsute, ryzyko zatrucia"};
#elif defined(RUSSIAN)
static const char16_t *const labels[] = {u"Расходники", u"Назад", u"<", u">"};
static const char16_t *const effects[] = {u"", u"Стимуляция, возможен упадок сил", u"Лечит, повторные дозы слабее",
    u"Против яда", u"Против яда, риск для зрения", u"Восстанавливает силы", u"Скрывает запах",
    u"Снимает нанесённый камуфляж", u"Испорчено, риск отравления"};
#else
static const char16_t *const labels[] = {u"Consumables", u"Back", u"<", u">"};
static const char16_t *const effects[] = {u"", u"Stimulant, crash possible", u"Heals, later doses are weaker",
    u"Poison relief", u"Poison relief, risk to vision", u"Restores breath", u"Masks scent from creatures",
    u"Removes applied camouflage", u"Spoiled, risk of poisoning"};
#endif

const char16_t *ja2_tactical_consumable_label(TacticalConsumableLabel label)
{
    return labels[static_cast<unsigned>(label)];
}

const char16_t *ja2_tactical_consumable_effect(TacticalConsumableEffect effect)
{
    return effects[static_cast<unsigned>(effect)];
}
