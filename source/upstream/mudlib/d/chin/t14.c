// /d/chin/t14.c — 後院（T14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
破舊的石磨斜倚在牆邊，磨盤上積著厚厚的塵土，一旁的雜草被踩出一道淺淺的痕跡，不知是人還是野獸走過。
LONG
    );
    set("exits", ([
        "west" : __DIR__"r14",
        "east" : __DIR__"v14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
