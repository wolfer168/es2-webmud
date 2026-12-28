// /d/chin/t22.c — 大廚房（T22）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "大廚房");
    set("long", @LONG
這是間很大的廚房。據說青邪宮四門中以哭笑門門主劉乙忘玄最好美食，於是聘來天下所有客棧食館名滿天下的大廚來為自己解饞……你見到許多廚子正汗如雨下地殺雞、雕花、溫酒、嚐味。
LONG
    );
    set("exits", ([
        "west" : __DIR__"r22",
    ]));
    set("objects", ([
        "/d/chin/npc/mowen_cook" : 1,
        "/d/npc/ghost/hungry_ghost" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
