// /d/chin/npc/tiny_mouse.c — 青邪宮 NPC：小老鼠（Tiny mouse），F16 雜物倉。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("小老鼠", ({ "tiny mouse", "tiny", "mouse" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "隻");
    set("long", "一隻灰撲撲的小老鼠，在雜物堆裡鑽進鑽出，聽見腳步聲便吱吱叫著躲到箱子後頭去了。\n");
    set("beast_actions", ({
        ([ "action": "$N撲向$n的$l狠狠咬了一口", "damage_type": "咬傷" ]),
        ([ "action": "$N用爪子往$n的$l抓去", "damage_type": "抓傷" ]),
    }));
    set_beast(1);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
}
