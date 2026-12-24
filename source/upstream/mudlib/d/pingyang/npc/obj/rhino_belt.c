// /d/pingyang/npc/obj/rhino_belt.c — 平陽寨的犀皮束腰（郭烈、任輕飛）。NEW（設計見 docs/AREA_PINGYANG.md）。
#include <armor.h>

inherit F_WAIST_EQ;

void create()
{
    set_name("犀皮束腰", ({ "rhino hide belt", "belt" }));
    set_weight(900);
    setup_waist_eq();

    if( !clonep() ) {
        set("unit", "條");
        set("value", 6000);
        set("long", "用整張犀牛皮裁成的寬束腰，硬得像一塊鐵板，繫上之後腰桿一挺，渾身的力氣好像都聚了起來。\n");
        set("wear_as", "waist_eq");
        set("apply_armor/waist_eq", ([
            "armor": 4,
            "str": 1,
        ]));
    }
    setup();
}
