/* 祀蛇鱗鎧（rainner plate）：雨師妾專用，悟性、靈性、慧根各+3、咒文能力+50、法術能力值+50、防禦力+50（使用者定案，2026-12-28；名稱取山海經雨師妾「兩手各操一蛇」）。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_ARMOR;

// 種族裝備：只有雨師妾能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "rainner" )
        return notify_fail("只有雨師妾才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("祀蛇鱗鎧", ({ "rainner plate", "plate", "armor" }));
    set_weight(9000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 60000);
        set("long", "一副用青黑色蛇鱗綴成的鎧甲﹐鱗片一層壓著一層﹐襯著淡淡的水光。兩肩各盤著一條銀鑄的小蛇﹐昂首吐信﹐像是捧著什麼祭品。穿上之後耳邊隱隱有雨聲﹐心頭一片清明。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "int": 3,
            "spi": 3,
            "wis": 3,
            "spell": 50,
            "magic_ability": 50,
            "armor": 50,
        ]));
    }
    setup();
}
