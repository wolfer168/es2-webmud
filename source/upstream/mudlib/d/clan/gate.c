// /d/clan/gate.c — 幫派大門（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：north 幫派大廳、out 雪亭鎮廣場中央。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "幫派大門");
    set("long", @LONG
一座青磚門樓巍然矗立，兩扇朱漆大門包著銅釘，門環擦得晶亮，門楣上懸著黑底金字的匾額。石階前一對石獅蹲踞左右，神態威猛。穿過門洞望進去，正對著一座軒昂的大廳，兩側院牆後不時傳來呼喝與兵刃相交之聲。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/npc/clan_guard" : 2 ]));
    setup();
}
