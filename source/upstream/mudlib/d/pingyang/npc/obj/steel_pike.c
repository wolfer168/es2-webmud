// /d/pingyang/npc/obj/steel_pike.c — 平陽寨的點鋼槍（教頭曹守義）。NEW（設計見 docs/AREA_PINGYANG.md）。
// 非唯一；握法照「單握 -> 左握 -> 雙握」排列。
#include <weapon.h>

inherit F_PIKE;

void create()
{
    set_name("點鋼槍", ({ "steel-tipped pike", "pike" }));
    set_weight(11000);
    init_damage(3, 15, 100, 3, "pike", "twohanded pike");

    if( !clonep() ) {
        set("wield_as", ({ "pike", "twohanded pike" }));
        set("unit", "桿");
        set("value", 5500);
        set("long", "白蠟木的槍桿，槍頭用好鋼打成，寒光點點，槍纓紮得整整齊齊，是軍中教頭慣用的長槍。\n");
        set("apply_weapon/pike", ([
            "attack": 8,
            "intimidate": 10,
        ]));
        set("apply_weapon/twohanded pike", ([
            "attack": 8,
            "intimidate": 10,
        ]));
    }
    setup();
}
