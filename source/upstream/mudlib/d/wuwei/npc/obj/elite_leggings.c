// 銳士護腿 — 武威軍營軍械（銳士套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_LEG_EQ;

void create()
{
    set_name("銳士護腿", ({ "elite leggings", "leggings", "legs" }));
    set_weight(1000);
    setup_leg_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 10000);
        set("long",
            "外裹熟皮、內夾鐵條的護腿，膝頭另加一塊圓護，跪地擰身都不礙事。\n");
        set("wear_as", "leg_eq");
        set("apply_armor/leg_eq", ([
            "armor": 10,
        ]));
    }

    setup();
}
