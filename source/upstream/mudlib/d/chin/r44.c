// /d/chin/r44.c — 小攤子（R44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小攤子");
    set("long", @LONG
一個簡陋的小攤子倚著路邊搭起，竹棚下擺著幾張矮桌，茶香與炊餅的熱氣混在一起，引得趕路的人紛紛駐足。吆喝聲、討價聲此起彼落，擠在桌邊歇腳的江湖客一個挨著一個，熱鬧得很。
LONG
    );
    set("exits", ([
        "west" : __DIR__"p44",
        "east" : __DIR__"t44",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
