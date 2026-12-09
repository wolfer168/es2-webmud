// /d/chin/n34.c — 門內通道（N34）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "門內通道");
    set("long", @LONG
一條由硬紅杉鋪成的大走道。四周的燈火明亮異常，令你睜不開眼。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"l32",
        "northeast" : __DIR__"p32",
        "south" : __DIR__"n36",
    ]));
    set("objects", ([
        "/d/npc/swordman" : 4,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
