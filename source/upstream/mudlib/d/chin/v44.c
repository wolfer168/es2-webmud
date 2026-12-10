// /d/chin/v44.c — 驛馬車內（V44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "驛馬車內");
    set("long", @LONG
你走進驛馬車的內部，發現車內竟空空如也，只有幾件打包好的行李。車上並沒有什麼值錢的東西，你不禁大失所望……
LONG
    );
    set("exits", ([
        "south" : __DIR__"v46",
    ]));
    set("objects", ([
        "/d/chin/npc/liu_kai_zhi" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
