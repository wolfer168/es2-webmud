// /d/longan/chang_gallery3.c — 龍安：張府側廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "張府側廊");
    set("long", @LONG
長廊在這裡分出一道小門，門上的銅環擦得發亮，門裡隱約傳來槍桿破風的呼呼聲，一下快過一下。廊的盡頭垂著一道門簾，簾縫裡透進亮光，看得見外頭的院落，院裡立著一根高高的旗杆。
LONG
    );
    set("exits", ([
        "east" : __DIR__"chang_gallery2",
        "north" : __DIR__"tianyun_room",
        "out" : __DIR__"chang_outer_yard",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
