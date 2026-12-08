// /d/chin/n50.c — 山洞內（N50）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山洞內");
    set("long", @LONG
這是一個陰濕幽暗的狹窄山洞內部，往北邊看去是一片詭異的黑暗……
LONG
    );
    set("exits", ([
        "north" : __DIR__"n48",
        "south" : __DIR__"n52",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
