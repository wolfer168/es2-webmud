/* 雨師妾袍（rainner robe）：雨師妾專用，悟性、靈性、慧根各+3、咒文能力+50、法術能力值+50、防禦力+50（使用者定案，2026-12-28）。
 * 2026-12-29 使用者指示：由「祀蛇鱗鎧」（鎧甲）改為「雨師妾袍」（衣袍），數值不變，敘述重寫。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_CLOTH;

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
    set_name("雨師妾袍", ({ "rainner robe", "robe", "cloth" }));
    set_weight(1500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 60000);
        set("long", "一件青黑色的長袍﹐料子摸上去涼涼滑滑﹐細看織著一層層蛇鱗似的暗紋﹐襯著淡淡的水光。兩邊袖口各用銀線繡了一條小蛇﹐昂首吐信﹐像是捧著什麼祭品。穿上之後耳邊隱隱有雨聲﹐心頭一片清明。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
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
