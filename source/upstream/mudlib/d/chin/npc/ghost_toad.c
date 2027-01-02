// /d/chin/npc/ghost_toad.c — 青邪宮 NPC：鬼臉蟾（Ghost toad），J48 綠沼，摸綠沼會爬出來。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("鬼臉蟾", ({ "ghost toad", "toad" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "隻");
    set("long", "一隻臉盆大的蟾蜍，背上的疙瘩密密麻麻地排成一張猙獰的鬼臉，皮上滲著黏膩的毒液，光是看著就讓人頭皮發麻。\n");
    set("beast_actions", ({
        ([ "action": "$N伸出長舌往$n的$l捲去", "damage_type": "瘀傷" ]),
        ([ "action": "$N鼓起肚子朝$n的$l噴出一口毒涎", "damage_type": "灼傷" ]),
    }));
    set_beast(5);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    set("hunt_msg", "$N背上那張鬼臉猛地鼓脹起來﹐毒液滲了一身﹐朝$n一躍而至！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    carry_object("/d/chin/npc/obj/poison_frog_meat");   // 毒蛤肉（擊殺後留在屍體上）
}
