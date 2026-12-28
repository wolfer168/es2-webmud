/* 怨咒符鍊 — 羅城收魂傘任務的獎品（交出 50～62 隻；d/luocheng/npc/soul_umbrella.h）。
 * 靈性+3、防禦力+10、法術能力值+10、定力-5，敘述寫符咒與怨氣（使用者定案，2026-12-28）。 */
#include <ansi.h>
#include <armor.h>

inherit F_NECK_EQ;

void create()
{
    set_name("怨咒符鍊", ({ "curse necklace", "necklace" }));
    set_weight(150);
    setup_neck_eq();

    if( !clonep() ) {
        set("unit", "串");
        set("value", 20000);
        set("long", "收魂傘上拆下來的符紙﹐一張張摺成小三角﹐用紅線串成一串。符上的硃砂褪成了暗褐色﹐摸上去冰涼﹐湊到耳邊﹐好像還聽得見細細的哭聲。戴在頸上﹐心頭靈台一片清明﹐只是那股怨氣也跟著鑽進來﹐叫人怎麼都定不下心。\n");
        set("wear_as", "neck_eq");
        set("apply_armor/neck_eq", ([
            "spi": 3,
            "armor": 10,
            "magic_ability": 10,
            "cps": -5,
        ]));
    }
    setup();
}
