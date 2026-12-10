// /d/chin/npc/duck.c — 青邪宮 NPC：鴨子（Duck），中注房百里七寒養的。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("鴨子", ({ "duck" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "隻");
    set("long", "一隻羽毛灰白的肥鴨子，搖搖擺擺地在桌腳邊踱步，時不時伸長脖子呱呱叫上兩聲，大概是那老叫化留著打牙祭的。\n");
    set("beast_actions", ({
        ([ "action": "$N伸長脖子往$n的$l啄去", "damage_type": "啄傷" ]),
        ([ "action": "$N拍著翅膀往$n的$l撲過去", "damage_type": "瘀傷" ]),
    }));
    set_beast(1);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
}
