// /d/chin/f24.c — 賓客宿房（F24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "賓客宿房");
    set("long", @LONG
這是一間淡雅的素房，整個房間有一種說不出來的寧靜和無慾。中央的小桌上一面小旗寫著：太乙觀宿房。
LONG
    );
    set("exits", ([
        "east" : __DIR__"h24",
    ]));
    set("objects", ([
        "/d/chin/npc/taoist_leader" : 1,
        "/d/chin/npc/taiyi_taoist" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "二樓");
    setup();
    replace_program(ROOM);
}
