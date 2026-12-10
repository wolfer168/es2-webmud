// /d/chin/t24.c — 賓客室側房（T24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "賓客室側房");
    set("long", @LONG
這是間不起眼的客房，燈光昏暗但談話聲此起彼落，中央是一張小桌，上插著一面小小的布旗子，寫著：滄盲派宿房。
LONG
    );
    set("exits", ([
        "west" : __DIR__"r24",
    ]));
    set("objects", ([
        "/d/chin/npc/blindman" : 5,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
