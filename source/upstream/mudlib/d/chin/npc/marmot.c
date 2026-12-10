// /d/chin/npc/marmot.c — 青邪宮 NPC：土撥鼠（Marmot），草原 D38。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("土撥鼠", ({ "marmot" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "隻");
    set("long", "一隻圓滾滾的土撥鼠，從土洞裡探出半個身子，兩隻前爪縮在胸前，好奇地東張西望。\n");
    set("beast_actions", ({
        ([ "action": "$N撲向$n的$l狠狠咬了一口", "damage_type": "咬傷" ]),
        ([ "action": "$N用爪子往$n的$l抓去", "damage_type": "抓傷" ]),
    }));
    set_beast(2);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
}
