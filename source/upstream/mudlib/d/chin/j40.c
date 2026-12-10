// /d/chin/j40.c — 草原（J40）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "草原");
    set("long", @LONG
你站在一片充滿了生機的大草原上，四周濃厚的青草味令你感到神清氣爽。你似乎聽見許多動物的鳴叫聲，伴著呼呼的山風，遠遠送向草原的彼端……
LONG
    );
    set("exits", ([
        "north" : __DIR__"j38",
        "west" : __DIR__"h40",
    ]));
    set("objects", ([
        "/d/chin/npc/golden_rat" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
