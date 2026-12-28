/* 夜叉華服（yaksa cloth）：夜叉專用，慧根+2、膽識+2、防禦力+30（使用者定案，2026-12-28）。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_CLOTH;

// 種族裝備：只有夜叉能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "yaksa" )
        return notify_fail("只有夜叉才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("夜叉華服", ({ "yaksa cloth", "cloth" }));
    set_weight(1500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 30000);
        set("long", "一件墨綠底子的錦袍﹐用金線繡滿了纏枝蓮﹐袖口與衣襬卻滾著一圈獸皮﹐華貴裡透著幾分野氣。料子看似輕薄﹐刀劍劃上去竟只留下淺淺一道白痕。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "wis": 2,
            "cor": 2,
            "armor": 30,
        ]));
    }
    setup();
}
