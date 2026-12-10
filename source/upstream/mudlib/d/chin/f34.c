// /d/chin/f34.c — 草原（F34）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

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
        "north" : __DIR__"f32",
        "west" : __DIR__"d34",
        "east" : __DIR__"h34",
        "south" : __DIR__"f36",
    ]));
    set("objects", ([
        "/d/chin/npc/nightmare_tiger" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
