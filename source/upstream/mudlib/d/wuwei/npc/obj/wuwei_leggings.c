// 武威護腿 — 武威軍營軍械（武威套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_LEG_EQ;

void create()
{
    set_name("武威護腿", ({ "wuwei leggings", "leggings", "legs" }));
    set_weight(600);
    setup_leg_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 2500);
        set("long",
            "皮革包著竹片的護腿，綁帶勒得緊緊的，行軍時不至於鬆脫。\n");
        set("wear_as", "leg_eq");
        set("apply_armor/leg_eq", ([
            "armor": 4,
        ]));
    }

    setup();
}
