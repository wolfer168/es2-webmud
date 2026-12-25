// /d/chin/npc/wild_horse.c — 青邪宮 NPC：野馬（Wild horse），草原 H32。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野馬", ({ "wild horse", "wild", "horse" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "匹");
    set("long", "一匹在草原上奔馳慣了的野馬，鬃毛被風吹得蓬亂，四蹄修長有力，一有人靠近便打著響鼻往後退開。\n");
    set("beast_actions", ({
        ([ "action": "$N揚起前蹄往$n的$l踏下", "damage_type": "瘀傷" ]),
        ([ "action": "$N轉過身子，後蹄往$n的$l猛踢過去", "damage_type": "瘀傷" ]),
    }));
    set_beast(4);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
}
