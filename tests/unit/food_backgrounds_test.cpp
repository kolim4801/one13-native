#include "Food.h"
#include <cstdio>

struct Case { const char *name; unsigned first, last; KitchenFixtureKind expected; };

int main()
{
    const Case cases[] = {
        {"furn_6.sti",19,22,KITCHEN_FIXTURE_FRIDGE}, {"furn_6.sti",7,18,KITCHEN_FIXTURE_CUPBOARD},
        {"furn_6.sti",3,6,KITCHEN_FIXTURE_NONE}, {"furn_6.sti",23,24,KITCHEN_FIXTURE_STOVE},
        {"furn_6.sti",1,2,KITCHEN_FIXTURE_TABLE}, {"furn_6.sti",0,0,KITCHEN_FIXTURE_NONE},
        {"furn_6.sti",25,25,KITCHEN_FIXTURE_NONE}, {"0\\FURN_6.STI",19,22,KITCHEN_FIXTURE_FRIDGE},
        {"tilesets/12/Furn_4.Sti",14,15,KITCHEN_FIXTURE_STOVE},
        {nullptr,1,1,KITCHEN_FIXTURE_NONE}, {"",1,1,KITCHEN_FIXTURE_NONE},
        {"m-furn1.sti",1,4,KITCHEN_FIXTURE_MESS_HALL}, {"m-furn1.sti",15,20,KITCHEN_FIXTURE_MESS_HALL},
        {"m-furn1.sti",5,12,KITCHEN_FIXTURE_OUTPOST_CRATE}, {"m-furn1.sti",13,13,KITCHEN_FIXTURE_NONE},
        {"h-cafe.sti",1,2,KITCHEN_FIXTURE_MESS_HALL}, {"h-cafe.sti",5,10,KITCHEN_FIXTURE_MESS_HALL},
        {"h-cafe.sti",3,3,KITCHEN_FIXTURE_NONE}, {"lawless.sti",1,1,KITCHEN_FIXTURE_STOVE},
        {"lawless.sti",8,8,KITCHEN_FIXTURE_BAR}, {"lawless.sti",13,24,KITCHEN_FIXTURE_BAR},
        {"lawless.sti",4,4,KITCHEN_FIXTURE_NONE}, {"lawless2.sti",4,6,KITCHEN_FIXTURE_BAR},
        {"lawless2.sti",15,24,KITCHEN_FIXTURE_BAR}, {"lawless4.sti",8,9,KITCHEN_FIXTURE_SHOP_SHELF},
        {"lawless4.sti",16,18,KITCHEN_FIXTURE_SHOP_SHELF}, {"shop.sti",7,10,KITCHEN_FIXTURE_SHOP_COOLER},
        {"shop.sti",1,2,KITCHEN_FIXTURE_SHOP_SHELF}, {"hilfurn1.sti",1,2,KITCHEN_FIXTURE_TABLE},
        {"hilfurn1.sti",19,20,KITCHEN_FIXTURE_TABLE}, {"p-furn4.sti",9,10,KITCHEN_FIXTURE_TABLE},
        {"basefrn1.sti",16,19,KITCHEN_FIXTURE_OUTPOST_CRATE}, {"basefrn1.sti",7,8,KITCHEN_FIXTURE_TABLE},
        {"furn_7.sti",0,65535,KITCHEN_FIXTURE_NONE}, {"furn_8.sti",0,65535,KITCHEN_FIXTURE_NONE},
        {"furn_9.sti",0,65535,KITCHEN_FIXTURE_NONE}, {"o_furn.sti",0,65535,KITCHEN_FIXTURE_NONE},
    };
    for (const auto &c : cases) for (unsigned n = c.first; n <= c.last; ++n) {
        const auto actual = ClassifyKitchenTile(c.name, static_cast<UINT16>(n));
        if (actual != c.expected) {
            std::fprintf(stderr, "%s index %u: got %d, expected %d\n", c.name ? c.name : "(null)", n, actual, c.expected);
            return 1;
        }
    }
    return 0;
}
