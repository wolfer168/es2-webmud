// /d/chin/j14.c — 後院（J14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
荒廢的後院雜草長得比人還高，斷了半截的磚牆圍著一口早已乾涸的水缸，缸底積滿了枯葉與碎瓦，連蟲鳴都稀稀落落。
LONG
    );
    set("exits", ([
        "west" : __DIR__"h14",
        "east" : __DIR__"l14",
    ]));
    set("objects", ([
        "/d/chin/obj/saffron" : 2,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
