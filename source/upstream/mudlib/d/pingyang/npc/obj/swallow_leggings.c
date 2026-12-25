// /d/pingyang/npc/obj/swallow_leggings.c — 平陽寨的燕尾綁腿（三寨主任輕飛）。NEW（設計見 docs/AREA_PINGYANG.md）。
#include <armor.h>

inherit F_LEG_EQ;

void create()
{
    set_name("燕尾綁腿", ({ "swallowtail leggings", "leggings", "legs" }));
    set_weight(600);
    setup_leg_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 4000);
        set("long", "細麻布條一圈圈纏在小腿上，末端剪成燕尾的樣子，紮緊了走起山路來又輕又穩。\n");
        set("wear_as", "leg_eq");
        set("apply_armor/leg_eq", ([
            "armor": 5,
            "move": 20,
            "dodge": 5,
        ]));
    }
    setup();
}
