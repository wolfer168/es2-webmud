// /d/longan/tower/f3_drag_marks.c — 妖塔三層：拖痕廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "拖痕廊");
    set("long", @LONG
石板上有兩道長長的拖痕，深淺不一，從廊頭一路拖到廊尾，痕裡嵌著碎指甲、斷髮與幾顆牙齒。拖痕盡頭的牆上沒有門，卻有一塊石面顏色淺些，伸手一摸竟是溫的，彷彿另一邊有什麼正貼著它。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f3_soul_hook_hall",
        "south" : __DIR__"f3_handprint_gallery",
    ]));
    set("objects", ([
        "/d/npc/ghost/kyoukotu" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "三層");
    setup();
}
