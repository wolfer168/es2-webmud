// 虎賁護腿 — 武威軍營軍械（虎賁套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_LEG_EQ;

void create()
{
    set_name("虎賁護腿", ({ "tiger leggings", "leggings", "legs" }));
    set_weight(1000);
    setup_leg_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 24000);
        set("long",
            "以鋼片與皮革層層縫合的護腿，膝頭突出一塊虎頭護具，\n"
            "衝鋒時足以擋下迎面而來的一擊。\n");
        set("wear_as", "leg_eq");
        set("apply_armor/leg_eq", ([
            "armor": 15,
        ]));
    }

    setup();
}
