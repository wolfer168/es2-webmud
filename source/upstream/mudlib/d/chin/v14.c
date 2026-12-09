// /d/chin/v14.c — 後院（V14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
此地荒涼得出奇，地上散落著斷裂的瓦片與鏽蝕的鐵器，幾叢不知名的野草在牆根下瘋長，散發著淡淡的苦味。
LONG
    );
    set("exits", ([
        "west" : __DIR__"t14",
        "east" : __DIR__"x14",
    ]));
    set("objects", ([
        "/d/chin/obj/sunwolf_herb" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
