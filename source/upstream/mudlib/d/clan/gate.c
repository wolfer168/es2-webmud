// /d/clan/gate.c — 幫派大門（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：north 幫派大廳、out 雪亭鎮廣場中央。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "幫派大門");
    set("long", @LONG
一座青磚門樓巍然矗立，兩扇朱漆大門包著銅釘，門楣上懸著黑底金字的匾額，門前蹲著一對石獅。門旁鑿了一方小池塘，池水清澈，幾尾魚兒在青萍間悠游。穿過門洞望進去，正對著一座軒昂的大廳，院牆後隱約傳來兵刃相交之聲。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    // 門旁的小池塘可以釣魚（使用者指示，2026-12-07；釣魚系統見 docs/FISHING_DESIGN.md）。
    set("fishing", 1);
    set("detail/池塘", "門旁這方小池塘不大，池水清澈見底，幾尾魚兒在青萍間悠然游動，若有釣竿，坐在池邊垂釣 (fish) 倒也愜意。");
    set("detail/池水", query("detail/池塘"));
    set("objects", ([ "/d/clan/npc/clan_guard" : 2 ]));
    setup();
}
