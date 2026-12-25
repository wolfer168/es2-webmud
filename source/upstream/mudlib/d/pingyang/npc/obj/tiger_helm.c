// /d/pingyang/npc/obj/tiger_helm.c — 平陽寨的虎頭鐵盔（郭烈、先鋒）。NEW（設計見 docs/AREA_PINGYANG.md）。
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("虎頭鐵盔", ({ "tiger head helm", "helm", "helmet" }));
    set_weight(2500);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 5000);
        set("long", "鐵打的頭盔，額前鑄著一個張口的虎頭，戴上之後瞪眼一看，倒真有幾分猛虎下山的氣勢。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "armor": 6,
            "intimidate": 10,
        ]));
    }
    setup();
}
