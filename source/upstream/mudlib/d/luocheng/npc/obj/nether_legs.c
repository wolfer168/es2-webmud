/* 踏冥護腿 — 鬼王散殃的護腿：傷害力+10、定力-3（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/san_yang.c）掉落；不是唯一物品。 */
#include <ansi.h>
#include <armor.h>

inherit F_LEG_EQ;

void create()
{
    set_name(BLU "踏冥護腿" NOR, ({ "nether legs", "legs" }));
    set_weight(2500);
    setup_leg_eq();

    if( !clonep() ) {
        set("unit", "雙");
        set("value", 30000);
        set("long", "一雙墨藍色的鐵護腿﹐內側結著一層薄霜。穿上之後腳底發虛﹐走起路來像踩在死人堆裡﹐心神總也定不下來。\n");
        set("wear_as", "leg_eq");
        set("apply_armor/leg_eq", ([
            "damage": 10,
            "cps": -3,
        ]));
    }
    setup();
}
