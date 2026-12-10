// /d/chin/t28.c — 賓客室側房（T28）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "賓客室側房");
    set("long", @LONG
這是間不起眼的普通客房，最底的牆上貼著一張巨大的布帳！上頭寫著一個大大的「猿」字，中央是一張小桌，上插著一面小小的布旗子，寫著：陷空島宿房。
LONG
    );
    set("exits", ([
        "west" : __DIR__"r28",
    ]));
    set("objects", ([
        "/d/chin/npc/huge_monkey" : 2,
        "/d/chin/npc/island_master" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
