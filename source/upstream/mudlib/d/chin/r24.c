// /d/chin/r24.c — 哭笑門側道（R24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "哭笑門側道");
    set("long", @LONG
這是一條哭笑門的僕人和婢女經常穿梭其間的小通道，你得小心地閃過來來往往，手中捧著大魚大肉的下人們，否則被雕花烏骨雞潑了一身可不是好受的……
LONG
    );
    set("exits", ([
        "north" : __DIR__"r22",
        "west" : __DIR__"p24",
        "east" : __DIR__"t24",
        "south" : __DIR__"r26",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
