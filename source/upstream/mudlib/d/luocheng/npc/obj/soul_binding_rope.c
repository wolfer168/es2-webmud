/* 縛魂索 — 鬼王散殃的腰帶：根骨+2、膂力+2、靈性-5、悟性-5、防禦力+5（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/san_yang.c）掉落；不是唯一物品。 */
#include <ansi.h>
#include <armor.h>

inherit F_WAIST_EQ;

void create()
{
    set_name(RED "縛魂索" NOR, ({ "soul-binding rope", "rope", "belt" }));
    set_weight(600);
    setup_waist_eq();

    if( !clonep() ) {
        set("unit", "條");
        set("value", 30000);
        set("long", "一條用死人頭髮搓成的粗索﹐勒在腰上越收越緊。渾身氣力跟著漲了起來﹐腦子卻昏昏沉沉的﹐什麼都想不清楚。\n");
        set("wear_as", "waist_eq");
        set("apply_armor/waist_eq", ([
            "con": 2,
            "str": 2,
            "spi": -5,
            "int": -5,
            "armor": 5,
        ]));
    }
    setup();
}
