// /d/taiyi/courtyard.c — 太乙觀前庭（N74）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "太乙觀前庭");
    set("long", @LONG
這裡是太乙觀的前庭，向前直走可以通往太乙觀觀內，東邊通過拱門通往小空地去，西邊通往太乙觀的觀景亭去，前庭中栽種著許多的花草，前面有一個階梯，可以進到觀內。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "west" : __DIR__"pavilion",
        "east" : __DIR__"cell",
        "north" : __DIR__"main_hall",
        "south" : __DIR__"gate",
    ]));
    set("objects", ([
        __DIR__"obj/golden_body" : 1,
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
