// /d/wele/path.c — 白象寺：青石小徑。敘述新寫（使用者確認，2026-12-24）。
// 青石小徑：「怒目低眉」第二關，竹林裡的白鹿。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青石小徑");
    set("long", @LONG
一條青石鋪成的小徑在丘陵間蜿蜒，石板被往來香客踩得光滑。路旁蹲著一塊灰白色的巨岩，頂上渾圓，前端長長地垂向地面，遠看活像一頭低頭飲水的白象。南面山坡林木蓊鬱，隱約傳來一聲聲悠長的鐘鳴。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"zroad",
        "south" : __DIR__"gate",
    ]));
    set("objects", ([
        __DIR__"npc/pilgrim" : 1,
    ]));
    set("detail/巨岩", "一塊灰白色的大石，頂上渾圓，前端長長地垂到地面，活像一頭低頭飲水的白象。附近的人都說，白象寺就是因這塊石頭得名的。");
    set("map/area", "兆隱縣");
    setup();
    replace_program(ROOM);
}
