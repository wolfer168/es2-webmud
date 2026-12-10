// /d/chin/p32.c — 青邪宮哭笑門通道（P32）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
左方看起來像是一個屯貨用的石室，通道四周燈火通明，使整個哭笑門像一個絕美的不夜大城。
LONG
    );
    set("exits", ([
        "north" : __DIR__"p30",
        "west" : __DIR__"n32",
        "southwest" : __DIR__"n34",
    ]));
    set("objects", ([
        "/d/chin/npc/blade_guard" : 2,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
