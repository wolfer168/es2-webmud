// /d/taiyi/trail3.c — 小路（L62）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小路");
    set("long", @LONG
你現在站在小路上，向西邊望去，視野很寬闊，可以看到山腳下的景色，在東面的山壁上長了許多雜草跟植物，地面上依然有著一行足跡通往後山去。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "north" : __DIR__"fork",
        "south" : __DIR__"trail2",
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
