// /d/chin/x14.c — 後院（X14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
高聳的土牆擋住了視線，牆面被歲月剝蝕得斑斑駁駁，牆根下積著厚厚一層枯葉，踩上去沙沙作響，荒涼得讓人心裏發毛。
LONG
    );
    set("exits", ([
        "west" : __DIR__"v14",
        "east" : __DIR__"z14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
