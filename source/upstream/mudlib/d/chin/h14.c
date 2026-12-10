// /d/chin/h14.c — 傳武廳旁的庭院（H14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "傳武廳旁的庭院");
    set("long", @LONG
一個很普通的小庭院，幾棵小小的盆栽放置在庭院的一角，偶爾一陣微風吹來，令你神清氣爽。北邊是庭院的盡頭。
LONG
    );
    set("exits", ([
        "north" : __DIR__"h12",
        "west" : __DIR__"f14",
        "east" : __DIR__"j14",
    ]));
    set("objects", ([
        "/d/chin/npc/herb_child" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
