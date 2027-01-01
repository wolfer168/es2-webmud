// /d/xueshan/npc/snow_wolf.c — 雪山的野獸：雪狼。野獸強度 4，在上山雪道遊蕩。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

#include <npc.h>

void create()
{
    set_name("雪狼", ({ "snow wolf", "snow", "wolf" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", "一頭灰白毛色的野狼，肋骨在毛皮底下一根根凸著，綠幽幽的眼睛盯著來人，喉頭發出低低的嗚嚕聲。\n");
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低吼一聲撲上來﹐一口咬向$n的$l", "damage_type": "咬傷" ]),
        ([ "action": "$N前爪一揮﹐抓向$n的$l", "damage_type": "抓傷" ]),
    }));
    set_beast(4);
    setup();
}
