// /d/chin/npc/herb_child.c — 青邪宮 NPC：採藥童（Herb child），H14 傳武廳旁的庭院。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("採藥童", ({ "herb child", "herb", "child" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 5);
    set("long", "一個背著小藥簍的童子，簍裡塞滿了剛採來的草藥，蹲在庭院角落一株一株地分揀，認真得連有人走近都沒發覺。\n");
    set_power("B");
    setup();
}
