// /d/chin/npc/old_woman.c — 青邪宮 NPC：老婆婆（Old woman），L44 舊貨商（當鋪）。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("老婆婆", ({ "old woman", "woman" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "female");
    set("age", 70);
    set("long", "一個駝著背的老婆婆，滿頭銀絲挽成一個小髻，守著這間堆滿破銅爛鐵的舊貨鋪，誰拿東西來都瞇起眼睛翻來覆去地估上半天價。\n");
    set_power("C");
    setup();
}
