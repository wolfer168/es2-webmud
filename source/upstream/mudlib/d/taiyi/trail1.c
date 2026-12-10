// /d/taiyi/trail1.c — 羊腸小徑（N66）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "羊腸小徑");
    set("long", @LONG
走在羊腸小徑上，清風微送，參天古木的枝蔭提供了陰涼的樹影，小徑的石階很乾淨，山壁上長滿了許多的小草，往小徑的旁邊望去，可以看到有一些道士正在下面練習的。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "northwest" : __DIR__"trail2",
        "southwest" : __DIR__"corridor3",
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
