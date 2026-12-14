#include "tracona_sector_names.h"

#include <stddef.h>
#include <string.h>

enum Locale { EN, DE, FR, PL, RU, NL, IT, ZH, LOCALE_COUNT };
enum Place { SNOW, CRASH, SNOWY_FOREST, PASS, GUARD_POST, FOOTHILLS, VARREZ };

static const char *const locale_codes[LOCALE_COUNT] = {
    "en", "de", "fr", "pl", "ru", "nl", "it", "zh"
};

static const Ja2SectorChar *const names[][LOCALE_COUNT] = {
    [SNOW] = {u"Snow", u"Schnee", u"Neige", u"Śnieg", u"Снег", u"Sneeuw", u"Neve", u"雪地"},
    [CRASH] = {u"Crash Site", u"Absturzort", u"Épave", u"Wrakowisko",
        u"Крушение", u"Wrak", u"Relitto", u"坠机地点"},
    [SNOWY_FOREST] = {u"Snowy Forest", u"Schneewald", u"Bois enneigé", u"Las w śniegu",
        u"Лес в снегу", u"Sneeuwbos", u"Bosco nevoso", u"雪林"},
    [PASS] = {u"Snowy Pass", u"Schneepass", u"Col enneigé", u"Przełęcz",
        u"Перевал", u"Sneeuwpas", u"Valico nevoso", u"雪山隘口"},
    [GUARD_POST] = {u"Guard Post", u"Wachposten", u"La guérite", u"Posterunek",
        u"Застава", u"Wachtpost", u"Avamposto", u"警戒哨"},
    [FOOTHILLS] = {u"Snowy Hills", u"Schneehügel", u"Collines", u"Wzgórza",
        u"Холмы", u"Sneeuwheuvels", u"Colline", u"雪丘"},
    [VARREZ] = {u"Varrez", u"Varrez", u"Varrez", u"Varrez", u"Варрез", u"Varrez", u"Varrez", u"瓦雷兹"}
};

struct SectorName {
    unsigned sector;
    enum Place unexplored, explored;
    const Ja2SectorChar *inherited_en, *inherited_de;
};

#define SECTOR(row, column) (((row) - 'A') * 16u + (column) - 1u)
static const struct SectorName route[] = {
    {SECTOR('H', 7), SNOW, CRASH, u"Plains", u"Ebene"},
    {SECTOR('H', 8), SNOWY_FOREST, SNOWY_FOREST, u"Cambria Mine", u"Cambria Miene"},
    {SECTOR('H', 9), PASS, GUARD_POST, u"Plains", u"Ebene"},
    {SECTOR('H', 10), FOOTHILLS, FOOTHILLS, u"Desert", u"Wüste"},
    {SECTOR('I', 9), FOOTHILLS, FOOTHILLS, u"Desert", u"Wüste"},
    {SECTOR('I', 10), VARREZ, VARREZ, u"Desert", u"Wüste"},
    {SECTOR('I', 11), VARREZ, VARREZ, u"Plains", u"Ebene"}
};
#undef SECTOR

static bool same_name(const Ja2SectorChar *a, const Ja2SectorChar *b)
{
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

const Ja2SectorChar *ja2_tracona_sector_name(const char *campaign, const char *language,
    unsigned sector, bool explored, const Ja2SectorChar *current)
{
    if (!campaign || !current ||
        (strcmp(campaign, "tracona-ub") != 0 && strcmp(campaign, "tracona-expanded") != 0))
        return NULL;

    for (size_t i = 0; i < sizeof(route) / sizeof(*route); ++i) {
        const struct SectorName *entry = &route[i];
        if (entry->sector != sector)
            continue;
        if (!same_name(current, entry->inherited_en) && !same_name(current, entry->inherited_de))
            return NULL;
        enum Locale locale = EN;
        for (size_t j = 0; language && j < LOCALE_COUNT; ++j) {
            if (strcmp(language, locale_codes[j]) == 0) {
                locale = (enum Locale)j;
                break;
            }
        }
        return names[explored ? entry->explored : entry->unexplored][locale];
    }
    return NULL;
}
