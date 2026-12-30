// /d/longan/villa_yard.c — 龍安：別院前院。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "別院前院");
    set("long", @LONG
院子不大，卻收拾得十分雅緻，青磚鋪地，牆角種著幾叢翠竹，一口石缸裡養著幾尾紅鯉。正對著的廳門開著，門簾低垂，隱約飄出一股淡淡的檀香，與院外的荒涼恍如兩個天地。
LONG
    );
    set("exits", ([
        "out" : __DIR__"villa_gate",
        "enter" : __DIR__"villa_hall",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
