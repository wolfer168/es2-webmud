// /d/chin/npc/old_ox.c — 青邪宮 NPC：踏天神牛（Old ox），R14 爛泥塘，吹口哨會被叫出來。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("踏天神牛", ({ "old ox", "ox" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "頭");
    set("long", "一頭體型壯碩的老牛，渾身沾滿乾掉的泥巴，在這爛泥塘裡已經休息了許多年，向來與人相安無事。牠慢吞吞地嚼著草，一對彎角卻粗得像兩截老樹根。\n");
    set("beast_actions", ({
        ([ "action": "$N低下頭，挺著彎角往$n的$l頂去", "damage_type": "瘀傷" ]),
        ([ "action": "$N後蹄一揚，往$n的$l踢去", "damage_type": "瘀傷" ]),
    }));
    set_beast(5);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    set("hunt_msg", "$N一改慢吞吞的模樣﹐低頭亮出雙角﹐四蹄刨地朝$n衝撞過來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    carry_object("/d/chin/npc/obj/ox_tendon");   // 老牛筋（擊殺後留在屍體上）
}
