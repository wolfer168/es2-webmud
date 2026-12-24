// /d/pingyang/npc/obj/willow_blade.c — 平陽寨的柳葉快刀（三寨主任輕飛）。NEW（設計見 docs/AREA_PINGYANG.md）。
// 非唯一；握法照「單握 -> 左握 -> 雙握」排列。
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name("柳葉快刀", ({ "willow quick blade", "blade" }));
    set_weight(3500);
    init_damage(2, 12, 75, 2, "blade", "secondhand blade");

    if( !clonep() ) {
        set("wield_as", ({ "blade", "secondhand blade" }));
        set("unit", "把");
        set("value", 4500);
        set("long", "刀身窄長微彎，形如柳葉，拿在手裡輕得像沒有分量，出刀收刀都快得很。\n");
        set("apply_weapon/blade", ([
            "dex": 1,
        ]));
        set("apply_weapon/secondhand blade", ([
            "dex": 1,
        ]));
    }
    setup();
}
