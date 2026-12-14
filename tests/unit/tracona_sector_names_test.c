#include "tracona_sector_names.h"

#include <assert.h>
#include <stddef.h>

static void check(const char *campaign, const char *language, unsigned sector,
                  bool explored, const Ja2SectorChar *current, const Ja2SectorChar *expected)
{
    const Ja2SectorChar *actual = ja2_tracona_sector_name(campaign, language, sector, explored, current);
    assert(actual);
    while (*expected)
        assert(*actual++ == *expected++);
    assert(*actual == 0);
}

int main(void)
{
    enum { H7 = 118, H8, H9, H10, I9 = 136, I10, I11 };
    check("tracona-ub", "en", H7, false, u"Plains", u"Snow");
    check("tracona-expanded", "en", H7, true, u"Plains", u"Crash Site");
    check("tracona-ub", "fr", H8, true, u"Cambria Mine", u"Bois enneigé");
    check("tracona-expanded", "de", H8, false, u"Cambria Miene", u"Schneewald");
    check("tracona-ub", "de", H9, false, u"Ebene", u"Schneepass");
    check("tracona-ub", "de", H9, true, u"Plains", u"Wachposten");
    check("tracona-expanded", "de", H10, true, u"Desert", u"Schneehügel");
    check("tracona-expanded", "pl", H10, true, u"Desert", u"Wzgórza");
    check("tracona-ub", "ru", I9, false, u"Desert", u"Холмы");
    check("tracona-ub", "nl", I9, true, u"Desert", u"Sneeuwheuvels");
    check("tracona-expanded", "it", I10, true, u"Desert", u"Varrez");
    check("tracona-ub", "zh", I10, false, u"Desert", u"瓦雷兹");
    check("tracona-expanded", "ru", I11, true, u"Plains", u"Варрез");
    assert(!ja2_tracona_sector_name("ub-rubicon", "en", H7, true, u"Plains"));
    assert(!ja2_tracona_sector_name("ja2-113", "en", H8, true, u"Cambria Mine"));
    assert(!ja2_tracona_sector_name("tracona-expanded", "de", H10, true, u"Nordpfad"));
    assert(!ja2_tracona_sector_name("tracona-ub", "en", H10 + 1, true, u"Desert"));
    assert(!ja2_tracona_sector_name(NULL, "en", H10, true, u"Desert"));
}
