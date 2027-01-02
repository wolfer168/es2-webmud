// /d/chin/npc/ghost_crow.c — 青邪宮後花園 NPC：鬼鴉（Ghost crow），哭笑門外小徑（/d/chin/garden/path）四隻。
// 舊站小徑的紀錄有四隻鬼鴉（使用者提供的舊站紀錄，2027-01-03）；強度沿用一般野鳥。設計見 docs/AREA_CHIN_WAR.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("鬼鴉", ({ "ghost crow", "crow" }));
    set_race("beast");
    set_class("commoner");
    set_level(3);
    set("long", "一隻瘦得只剩骨架的黑鴉﹐羽毛東禿一塊西禿一塊﹐兩眼泛著灰白﹐蹲在枯枝上直勾勾地盯著過路的人。\n");
    set("unit", "隻");
    set("chat_chance", 4);
    set("chat_msg", ({
        (: command, "emote 嘎嘎亂啼了幾聲﹐聲音又啞又澀。" :),
        (: command, "emote 撲著禿翅膀跳到另一根枯枝上﹐歪頭看著你。" :),
        (: command, "emote 低頭在草叢裡啄著什麼﹐啄出一截發黑的碎布。" :),
    }));
    set("beast_actions", ({
        ([ "action": "$N嘎地一聲撲下來﹐往$n的$l狠狠啄了一口", "damage_type": "啄傷" ]),
        ([ "action": "$N拍著禿翅膀亂撲﹐爪子往$n的$l一抓", "damage_type": "抓傷" ]),
    }));
    set_beast(2);
    setup();
}
