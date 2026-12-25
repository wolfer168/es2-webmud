// /d/chin/npc/old_woman.c — 青邪宮 NPC：老婆婆（Old woman），L44 舊貨商（當鋪）。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("老婆婆", ({ "old woman", "old", "woman" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "female");
    set("age", 70);
    set("long", "一個駝著背的老婆婆，滿頭銀絲挽成小髻，守著一鋪琳瑯滿目的舊貨，瞇著眼慢慢估價。
");
    set_power("C");
    setup();
}
