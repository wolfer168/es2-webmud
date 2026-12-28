// /d/chin/j12.c — 枯井底（J12）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "枯井底");
    set("long", @LONG
這是這口枯井的底部，你發現這裡除了四壁的青苔和深稠的爛泥外實在沒什麼值得你注意的。往上就能回去庭院中。
LONG
    );
    set("exits", ([
        "up" : __DIR__"h12",
    ]));
    set("objects", ([
        "/d/chin/npc/fool_girl" : 1,
        "/d/npc/ghost/wronged_ghost" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "井底");
    setup();
    replace_program(ROOM);
}
