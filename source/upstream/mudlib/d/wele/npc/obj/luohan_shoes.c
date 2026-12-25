// /d/wele/npc/obj/luohan_shoes.c — 羅漢鞋：無念大師拿不到六合玲瓏靴時穿的替代鞋（使用者指示，2026-12-24）。
// 數值：慧根 +1、防禦 +3。
#include <armor.h>

inherit F_FEET_EQ;

void create()
{
    set_name("羅漢鞋", ({ "luohan shoes", "shoes", "boots" }));
    set_weight(600);
    setup_feet_eq();

    if( !clonep() ) {
        set("unit", "雙");
        set("value", 1500);
        set("long", "一雙青布僧鞋，千層鞋底納得密密實實，鞋面縫著兩道暗紋，是白象寺高僧的腳下物。\n");
        set("wear_as", "feet_eq");
        set("apply_armor/feet_eq", ([
            "wis": 1,
            "armor": 3,
        ]));
    }
    setup();
}
