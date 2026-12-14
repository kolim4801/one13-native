#include "tactical_roster.h"

#include <assert.h>

static uint16_t compact[JA2_COMPACT_ROSTER_WIDTH * JA2_SHORT_ROSTER_HEIGHT];
static uint16_t wide[1028 * JA2_WIDE_ROSTER_HEIGHT];
static uint16_t campaign_wide[1024 * JA2_WIDE_ROSTER_HEIGHT];


int main(void)
{
    for (size_t y = 0; y < JA2_SHORT_ROSTER_HEIGHT; ++y)
        for (size_t x = 0; x < JA2_COMPACT_ROSTER_WIDTH; ++x)
            compact[y * JA2_COMPACT_ROSTER_WIDTH + x] = (uint16_t)(x + 1);
    wide[1027] = 9999;
    assert(ja2_tactical_compose_roster(compact, JA2_COMPACT_ROSTER_WIDTH, JA2_SHORT_ROSTER_HEIGHT, 6, wide, 1028, 1024, 10));
    assert(wide[35 * 1028 + 438] == 439);     /* Sixth portrait stays at its source position. */
    assert(wide[35 * 1028 + 501] == 87);      /* First extra column copies an interior slot. */
    assert(wide[35 * 1028 + 750] == 87);      /* The tenth slot uses the same native pitch. */
    assert(wide[35 * 1028 + 761] == 98);      /* Its portrait aligns with the original second portrait. */
    assert(wide[35 * 1028 + 900] == 517);     /* Right console is right-anchored. */
    assert(wide[35 * 1028 + 850] == 0);       /* Inert space between the roster and console. */
    assert(wide[1027] == 9999);              /* Surface padding is untouched. */

    assert(ja2_tactical_compose_roster(compact, JA2_COMPACT_ROSTER_WIDTH, JA2_SHORT_ROSTER_HEIGHT, 6, wide, 1028, 800, 8));
    assert(wide[35 * 1028 + 666] == 169);     /* Slot eight is intact before the cropped console lip. */
    assert(wide[35 * 1028 + 669] == 510);     /* Normal native control anchor. */
    assert(!ja2_tactical_compose_roster(compact, JA2_COMPACT_ROSTER_WIDTH, JA2_SHORT_ROSTER_HEIGHT, 6, wide, 1028, 800, 10));
    assert(!ja2_tactical_compose_roster(compact, JA2_COMPACT_ROSTER_WIDTH, JA2_SHORT_ROSTER_HEIGHT, 6, wide, 1028, 640, 6));
    assert(wide[35 * 1028 + 669] == 510);     /* Rejected geometry leaves output untouched. */

    for (size_t y = 0; y < JA2_WIDE_ROSTER_HEIGHT; ++y)
        for (size_t x = 0; x < 1024; ++x)
            campaign_wide[y * 1024 + x] = (uint16_t)(x + 1);
    assert(ja2_tactical_compose_roster(campaign_wide, 1024, 120, 6, wide, 1028, 1024, 10));
    assert(wide[35 * 1028 + 438] == 439);
    assert(wide[35 * 1028 + 761] == 98);
    assert(wide[35 * 1028 + 850] == 851);     /* Keep the native wide campaign texture. */
    assert(wide[35 * 1028 + 900] == 901);     /* Keep the native wide control bank. */
    assert(wide[119 * 1028 + 438] == 439);    /* Preserve complete-height donor art. */
    assert(ja2_tactical_compose_roster(campaign_wide, 1024, 120, 8, wide, 1028, 1024, 10));
    assert(wide[35 * 1028 + 665] == 666);    /* First eight authored columns stay intact. */
    assert(wide[35 * 1028 + 667] == 87);
    assert(!ja2_tactical_compose_roster(campaign_wide, 1024, 120, 8, wide, 1028, 800, 8));
    assert(!ja2_tactical_compose_roster(campaign_wide, 1024, 120, 8, wide, 1028, 1024, 6));
    for (int y = 9; y < 36; ++y)
        for (int x = 891; x < 918; ++x)
            campaign_wide[y * 1024 + x] = 0x07e0;
    campaign_wide[45 * 1024 + 891] = 0x07e0;
    campaign_wide[58 * 1024 + 947] = 0x07e0;
    ja2_tactical_clear_roster_button_key(campaign_wide, 1024, 0x07e0);
    assert(campaign_wide[12 * 1024 + 891] == campaign_wide[12 * 1024 + 890]);
    assert(campaign_wide[45 * 1024 + 891] == 0x07e0);  /* Keep accents in an authored button well. */
    assert(campaign_wide[58 * 1024 + 947] == 0x07e0);  /* Keep green in the minimap. */
    return 0;
}
