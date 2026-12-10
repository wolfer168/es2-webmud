// /d/chin/n32.c — 小庫房（N32）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小庫房");
    set("long", @LONG
這裡堆滿了一個接一個的大木箱子，有些上面甚至貼上了封條，上了火漆，這裡和內書房相鄰，不知什麼緣故，小庫房並沒有上門，整個房間一塵不染，非常乾淨。
LONG
    );
    set("exits", ([
        "east" : __DIR__"p32",
    ]));
    set("objects", ([
        "/d/chin/npc/pan_chao" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
