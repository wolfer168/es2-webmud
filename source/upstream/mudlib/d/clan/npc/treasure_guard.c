// /d/clan/npc/treasure_guard.c — 寶閣護衛（珍寶閣，兩名）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
#include <npc.h>

#include "/d/clan/npc/guard.h"

void create()
{
    set_name("寶閣護衛", ({ "treasure guard", "treasure", "guard" }));
    set_race("human");
    set_class("fighter");
    set_level(25);
    set("age", 30);
    set("long", "一名三十來歲的武師﹐背脊挺得筆直﹐目光不時掃過架上的貨物﹐誰想在珍寶閣裡撒野﹐得先過他這一關。\n");
    set_power("C");
    setup();
}
