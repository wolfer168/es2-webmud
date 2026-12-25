// /d/pingyang/npc/obj/iron_bracers.c — 平陽寨的鐵葉護臂（先鋒）。NEW（設計見 docs/AREA_PINGYANG.md）。
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("鐵葉護臂", ({ "iron leaf bracers", "bracers", "gloves" }));
    set_weight(1200);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 3000);
        set("long", "一副用鐵葉片串成的護臂，從手腕一直護到肘彎，架刀擋槍都用得上。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "armor": 3,
            "parry": 5,
        ]));
    }
    setup();
}
