/* 杞庸靈玉（human jade）：人類（human）專用，八項屬性各+1、內功+10、防禦力+20（使用者定案，2026-12-28）。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_WAIST_EQ;

// 種族裝備：只有人類能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "human" )
        return notify_fail("只有人類才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("杞庸靈玉", ({ "human jade", "jade", "belt" }));
    set_weight(400);
    setup_waist_eq();

    if( !clonep() ) {
        set("unit", "塊");
        set("value", 40000);
        set("long", "一塊溫潤的白玉﹐用絲絛繫成腰墜﹐玉面上刻著一個披髮少年﹐手中握著一卷兵書。佩在腰間﹐只覺一股溫和的暖意從丹田緩緩升起。\n");
        set("wear_as", "waist_eq");
        set("apply_armor/waist_eq", ([
            "str": 1,
            "cor": 1,
            "int": 1,
            "spi": 1,
            "cps": 1,
            "dex": 1,
            "con": 1,
            "wis": 1,
            "force": 10,
            "armor": 20,
        ]));
    }
    setup();
}
