/* 天地沉珠（avatar jewel）：人類族（avatar）專用，膂力、膽識、悟性、慧根、定力各+2、傷害力+20、防禦力+20（使用者定案，2026-12-28）。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_WAIST_EQ;

// 種族裝備：只有人類族能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "avatar" )
        return notify_fail("只有人類族才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("天地沉珠", ({ "avatar jewel", "jewel", "belt" }));
    set_weight(400);
    setup_waist_eq();

    if( !clonep() ) {
        set("unit", "顆");
        set("value", 40000);
        set("long", "一顆鴿蛋大小的黑珠﹐用一條細鍊繫在腰上﹐沉得出奇。珠子裡像是封著一片天地﹐上半截澄澈如天﹐下半截渾濁如土﹐怎麼轉也轉不亂。\n");
        set("wear_as", "waist_eq");
        set("apply_armor/waist_eq", ([
            "str": 2,
            "cor": 2,
            "int": 2,
            "wis": 2,
            "cps": 2,
            "damage": 20,
            "armor": 20,
        ]));
    }
    setup();
}
