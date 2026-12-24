// /d/pingyang/npc/obj/mountain_axe.c — 平陽寨的開山斧（先鋒）。NEW（設計見 docs/AREA_PINGYANG.md）。
// 非唯一；握法照「單握 -> 左握 -> 雙握」排列。
#include <weapon.h>

inherit F_AXE;

void create()
{
    set_name("開山斧", ({ "mountain axe", "axe" }));
    set_weight(16000);
    init_damage(3, 18, 120, 3, "twohanded axe");

    if( !clonep() ) {
        set("wield_as", "twohanded axe");
        set("unit", "把");
        set("value", 6000);
        set("long", "一柄長柄大斧，斧刃足有一尺多寬，掄圓了劈下去，碗口粗的木樁應聲而斷。\n");
        set("apply_weapon/twohanded axe", ([
            "str": 1,
            "damage": 10,
        ]));
    }
    setup();
}
