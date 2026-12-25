// /d/clan/npc/clan_guard.c — 幫派護衛（幫派大門，兩名）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
#include <npc.h>

#include "/d/clan/npc/guard.h"

void create()
{
    set_name("幫派護衛", ({ "clan guard", "clan", "guard" }));
    set_race("human");
    set_class("fighter");
    set_level(15);
    set("age", 25);
    set("long", "一名身材精壯的年輕漢子﹐腰間束著寬皮帶﹐雙手抱胸守在門邊﹐眼神裡透著幾分躍躍欲試﹐似乎很樂意找人過上幾招。\n");
    set_power("C");
    setup();
}
