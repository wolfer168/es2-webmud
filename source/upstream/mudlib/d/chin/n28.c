// /d/chin/n28.c — 青邪宮哭笑門通道（N28）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
這是青邪宮四門中最令人嘆為觀止的巨大通道！往北直去，是哭笑門門主的守衛鎮心，西邊是間擺滿各家名畫的龐大畫廊……
LONG
    );
    set("exits", ([
        "north" : __DIR__"n26",
        "west" : __DIR__"l28",
        "southwest" : __DIR__"l30",
        "southeast" : __DIR__"p30",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
