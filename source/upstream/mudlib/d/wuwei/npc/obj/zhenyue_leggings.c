// 鎮嶽護腿 — 武威軍營軍械（鎮嶽套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_LEG_EQ;

void create()
{
    set_name("鎮嶽護腿", ({ "zhenyue leggings", "leggings", "legs" }));
    set_weight(1000);
    setup_leg_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 42000);
        set("long",
            "整塊玄鐵打成的護腿，內襯厚軟皮，膝與脛處各有加固，\n"
            "站定之後，任誰也撼動不了。\n");
        set("wear_as", "leg_eq");
        set("apply_armor/leg_eq", ([
            "armor": 22,
        ]));
    }

    setup();
}
