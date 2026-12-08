// /d/chin/n24.c — 青邪宮哭笑門通道（N24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
這是哭笑門中一條主要的通道，通道的兩壁全是令人驚嘆的巨大壁畫！你隱約聽到北方的大廳傳來陣陣笑聲和哭聲……
LONG
    );
    set("exits", ([
        "north" : __DIR__"n22",
        "east" : __DIR__"p24",
        "south" : __DIR__"n26",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
