// /d/longan/southeast_road.c — 龍安：東南黃土路。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東南黃土路");
    set("long", @LONG
出了東街，路面從青石板換成了黃土，兩旁是長滿蘆葦的窪地，偶爾有水鳥撲棱棱地飛起。路邊立著一塊半埋在土裡的石碑，碑上的字被人鑿去大半，只看得出一個「塔」字和半個「禁」字。
LONG
    );
    set("exits", ([
        "north" : __DIR__"east_street3",
        "east" : __DIR__"southeast_road2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
