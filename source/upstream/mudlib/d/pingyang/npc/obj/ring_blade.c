// /d/pingyang/npc/obj/ring_blade.c — 平陽寨的環首刀（刀斧手、嘍囉）。NEW（設計見 docs/AREA_PINGYANG.md）。
// 非唯一；握法照「單握 -> 左握 -> 雙握」排列。
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name("環首刀", ({ "ring blade", "blade" }));
    set_weight(6000);
    init_damage(2, 14, 85, 2, "blade", "secondhand blade");

    if( !clonep() ) {
        set("wield_as", ({ "blade", "secondhand blade" }));
        set("unit", "把");
        set("value", 3000);
        set("long", "一把直背長刀，刀柄末端打成一個圓環，是軍中常見的制式佩刀。刀身磨得雪亮，刃口卻看得出補過好幾回。\n");
        set("apply_weapon/blade", ([
            "attack": 5,
        ]));
        set("apply_weapon/secondhand blade", ([
            "attack": 5,
        ]));
    }
    setup();
}
