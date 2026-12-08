// /d/chin/l14.c — 後院（L14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
牆角堆著幾口朽壞的木箱，箱縫裏鑽出野草，蜘蛛網從簷下一路垂到地面，四下靜得連自己的腳步聲都聽得清清楚楚。
LONG
    );
    set("exits", ([
        "west" : __DIR__"j14",
        "east" : __DIR__"n14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
