// /d/snow/clan_arena.c — 幫派演武場（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
// 每個幫派四間（大廳東邊一間，它的北、東、南各一間），各放四具木樁供練功；
// 要能打木樁，所以這裡不禁止戰鬥。出口由 /daemon/misc/clan_d.c 接上。

#include <room.h>

inherit ROOM;

#include "/d/snow/clan_room.h"

void create()
{
    set("short", "演武場");
    set("long", @LONG
演武場四周圍著一圈青石矮牆，場中黃土被踩得平平實實，處處是腳步磨出的淺坑。幾具粗麻木樁深深釘入地裏，樁身刀痕累累，幾處已被打得凹陷下去。場邊兵器架上刀槍劍戟一字排開，隱約還聞得到汗水與塵土的氣味。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/custom/zhenwu/npc/target_stake" : 4 ]));
    setup();
}
