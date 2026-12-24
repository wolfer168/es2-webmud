// /d/pingyang/npc/obj/chain_armor.c — 平陽寨的山紋鎖子甲（二寨主郭烈）。NEW（設計見 docs/AREA_PINGYANG.md）。
#include <armor.h>

inherit F_ARMOR;

void create()
{
    set_name("山紋鎖子甲", ({ "mountain chain armor", "armor" }));
    set_weight(14000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 20000);
        set("long", "鐵環一個扣一個，密密地織成一件鎖子甲，甲片上壓出層層山紋。穿在身上沉甸甸的，刀砍上去只濺得起幾點火星。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "armor": 20,
            "wittiness": 15,
            "dodge": -5,
        ]));
    }
    setup();
}
