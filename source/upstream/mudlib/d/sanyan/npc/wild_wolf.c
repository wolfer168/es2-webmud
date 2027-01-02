// /d/sanyan/npc/wild_wolf.c — 三煙谷的野獸：野狼。谷底山道二、三各 3 隻，山道四（狼窩）5 隻。
// 野獸強度 5，看到人就攻擊（使用者定案，2027-01-02）。設計見專案設計頁 sanyan/design/index.html。

#include <npc.h>

void create()
{
    set_name("野狼", ({ "wild wolf", "wild", "wolf" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", "一頭灰褐色的野狼，毛皮上沾著泥土與乾掉的血跡，兩眼閃著綠光，齜著一口黃牙，喉嚨裡發出低沉的嗚嚕聲。\n");
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低吼一聲撲上來﹐一口咬向$n的$l", "damage_type": "咬傷" ]),
        ([ "action": "$N前爪一揮﹐抓向$n的$l", "damage_type": "抓傷" ]),
        ([ "action": "$N繞到$n身後﹐冷不防朝$n的$l狠狠咬落", "damage_type": "咬傷" ]),
    }));
    set_beast(5);
    set("attitude", "aggressive");   // 看到玩家就下殺手（戰鬥程式處理，見 combatd.c 的 start_aggressive）
    setup();
}
