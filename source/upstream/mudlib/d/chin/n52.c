// /d/chin/n52.c — 山洞內（N52）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山洞內");
    set("long", @LONG
你彎身走進這個窄窄的小山洞中，往前一看，前頭黑漆漆的，什麼都看不清楚。一陣風從洞口吹了進來，帶著洞中濃烈的青霉味，襲上你因冷而微微顫抖的軀體。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"l50",
        "north" : __DIR__"n50",
        "south" : __DIR__"n54",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
