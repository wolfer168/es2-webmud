// /d/chin/n14.c — 後院（N14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
院中的石板縫隙爬滿青苔，幾棵枯樹歪歪斜斜地立著，枝椏上掛著殘葉，彷彿隨時都會掉下來，更添了幾分荒涼。
LONG
    );
    set("exits", ([
        "west" : __DIR__"l14",
        "east" : __DIR__"p14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
