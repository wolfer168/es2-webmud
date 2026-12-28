// /d/luocheng/npc/crow.c — 羅城 NPC：烏鴉，在廣場（d/luocheng/square.c）。
// 舊站廣場敘述：「陰風陣陣就只有些飛鳥和走禽」。區域文件見 docs/AREA_LUOCHENG.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("烏鴉", ({ "crow" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", "一隻羽毛油亮的烏鴉﹐歪著頭打量你﹐一雙小眼睛黑得發亮。\n");
    set("unit", "隻");
    set("chat_chance", 4);
    set("chat_msg", ({
        (: command, "emote 呱呱叫了兩聲﹐撲著翅膀飛上屋簷。" :),
        (: command, "emote 在井邊跳來跳去﹐不時低頭往井裡看。" :),
    }));
    set("beast_actions", ({
        ([ "action": "$N撲著翅膀往$n的$l啄了過去", "damage_type": "啄傷" ]),
        ([ "action": "$N俯衝下來﹐用爪子往$n的$l一抓", "damage_type": "抓傷" ])
    }));
    set_beast(1);
    setup();
}
