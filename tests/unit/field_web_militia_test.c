/* JA2 Native Port tests for the local militia agreement stored in a sector. */
#include "FieldWebMilitia.h"
#include <assert.h>

int main(void)
{
    uint8_t bytes[FIELD_WEB_MILITIA_SIZE] = {0};
    struct FieldWebMilitia event = field_web_militia_load(bytes);
    field_web_militia_begin(&event, 50, FIELD_WEB_CONDUCT_PROFESSIONAL, false);
    assert(field_web_militia_progress(&event, 500, false) == 500);

    assert(field_web_militia_promise(&event, 100));
    assert(!field_web_militia_promise(&event, 101));
    assert(field_web_militia_deliver(&event, event.due - 1));
    assert(!field_web_militia_deliver(&event, event.due - 1));
    field_web_militia_begin(&event, event.due, FIELD_WEB_CONDUCT_PROFESSIONAL, false);
    assert(field_web_militia_progress(&event, 5, false) == 5);
    field_web_militia_save(bytes, event);
    event = field_web_militia_load(bytes);
    assert(field_web_militia_progress(&event, 5, false) == 6);
    assert(field_web_militia_progress(&event, 500, false) == 550);
    field_web_militia_begin(&event, event.due, FIELD_WEB_CONDUCT_PROFESSIONAL, false);
    assert(field_web_militia_progress(&event, 500, false) == 500);

    struct FieldWebMilitia late = {0};
    assert(field_web_militia_promise(&late, 100));
    field_web_militia_begin(&late, late.due, FIELD_WEB_CONDUCT_RUTHLESS, false);
    assert(field_web_militia_progress(&late, 500, false) == 450);
    assert(field_web_militia_deliver(&late, late.due + 1));
    assert(late.pledge == FIELD_WEB_MILITIA_REPAIRED);
    assert(field_web_militia_progress(&late, 500, false) == 450);
    field_web_militia_begin(&late, late.due + 1, FIELD_WEB_CONDUCT_RUTHLESS, false);
    assert(field_web_militia_progress(&late, 500, false) == 500);

    struct FieldWebMilitia mixed = {0};
    assert(field_web_militia_promise(&mixed, 100));
    assert(field_web_militia_deliver(&mixed, 200));
    field_web_militia_begin(&mixed, 200, FIELD_WEB_CONDUCT_MIXED, false);
    assert(field_web_militia_progress(&mixed, 500, false) == 500 && !mixed.used);
    bytes[2] = 0xff;
    event = field_web_militia_load(bytes);
    assert(field_web_militia_progress(&event, 500, false) == 500);

    uint8_t legacy[FIELD_WEB_MILITIA_SIZE] = {0xd3, FIELD_WEB_MILITIA_DELIVERED, 11, 0x10, 4};
    legacy[8] = 123;
    event = field_web_militia_load(legacy);
    assert(event.pledge == FIELD_WEB_MILITIA_DELIVERED && event.rate == 11 && event.due == 4);
    assert(event.appeal == FIELD_WEB_MILITIA_NO_APPEAL && event.posted == 0);

    struct FieldWebMilitia early = {0};
    assert(field_web_militia_book(&early, 100, false));
    assert(!field_web_militia_book(&early, 100, true));
    assert(!field_web_militia_post(&early, 220, false));
    assert(field_web_militia_post(&early, 100, false));
    assert(!field_web_militia_post(&early, 101, false));
    assert(field_web_militia_ready(early) == 220);
    assert(field_web_militia_material(early, 219) == 0 && field_web_militia_material(early, 220) == 1);
    assert(field_web_militia_material(early, 339) == 1 && field_web_militia_material(early, 340) == 0);
    field_web_militia_end(&early, false);
    assert(early.appeal == FIELD_WEB_MILITIA_EXPIRED && field_web_militia_material(early, 230) == 0);

    struct FieldWebMilitia second_slot = {0};
    assert(field_web_militia_book(&second_slot, 100, true));
    field_web_militia_begin(&second_slot, 100, FIELD_WEB_CONDUCT_UNPREDICTABLE, false);
    assert(field_web_militia_progress(&second_slot, 500, false) == 500);
    assert(field_web_militia_post(&second_slot, 1490, false));
    field_web_militia_save(bytes, second_slot);
    second_slot = field_web_militia_load(bytes);
    assert(second_slot.appeal == FIELD_WEB_MILITIA_POSTED && second_slot.posted == 1490);
    assert(field_web_militia_closes(second_slot) == 1900);
    assert(field_web_militia_material(second_slot, 1609) == 0 && field_web_militia_material(second_slot, 1610) == 2);
    second_slot.appeal = FIELD_WEB_MILITIA_COLLECTED;
    field_web_militia_end(&second_slot, false);
    assert(second_slot.appeal == FIELD_WEB_MILITIA_COLLECTED && field_web_militia_material(second_slot, 1611) == 0);

    uint8_t prior_appeal[FIELD_WEB_MILITIA_SIZE] = {0xd4, FIELD_WEB_MILITIA_LATE, 0,
                                                FIELD_WEB_MILITIA_POSTED << 5, 250, 7};
    prior_appeal[8] = 100;
    event = field_web_militia_load(prior_appeal);
    assert(event.pledge == FIELD_WEB_MILITIA_LATE && event.appeal == FIELD_WEB_MILITIA_POSTED &&
           event.posted == 100 && !event.mobile_appeal);
    field_web_militia_end(&event, true);
    assert(event.appeal == FIELD_WEB_MILITIA_POSTED);

    struct FieldWebMilitia mobile = {0};
    assert(field_web_militia_promise(&mobile, 100));
    assert(field_web_militia_deliver(&mobile, 200));
    field_web_militia_begin(&mobile, 200, FIELD_WEB_CONDUCT_PROFESSIONAL, true);
    assert(field_web_militia_post(&mobile, 200, true));
    assert(!field_web_militia_post(&mobile, 200, false));
    assert(field_web_militia_progress(&mobile, 5, true) == 5);
    field_web_militia_save(bytes, mobile);
    mobile = field_web_militia_load(bytes);
    assert(mobile.mobile_appeal && mobile.posted == 200);
    assert(field_web_militia_progress(&mobile, 5, true) == 6);
    field_web_militia_begin(&mobile, 321, FIELD_WEB_CONDUCT_PROFESSIONAL, false);
    assert(field_web_militia_progress(&mobile, 500, false) == 500);
    assert(field_web_militia_progress(&mobile, 500, true) == 550);
    field_web_militia_end(&mobile, false);
    assert(field_web_militia_material(mobile, 321) == 1);
    field_web_militia_end(&mobile, true);
    assert(mobile.appeal == FIELD_WEB_MILITIA_EXPIRED);
    return 0;
}
