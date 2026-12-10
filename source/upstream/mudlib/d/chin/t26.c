// /d/chin/t26.c — 賓客室側房（T26）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "賓客室側房");
    set("long", @LONG
這是間較簡陋的客房，在客房的靠壁處鋪了四張破舊的大蒲團，左右兩側各燃了兩個檀香，正徐徐地冒著清煙……中央的小桌旁插著一面小旗，上寫著：上清觀宿房。
LONG
    );
    set("exits", ([
        "west" : __DIR__"r26",
    ]));
    set("objects", ([
        "/d/chin/npc/taoist_master" : 1,
        "/d/chin/npc/sonchin_taoist" : 2,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
