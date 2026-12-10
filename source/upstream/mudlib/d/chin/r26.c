// /d/chin/r26.c — 哭笑門側道（R26）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "哭笑門側道");
    set("long", @LONG
窄窄的過道被往來的腳步磨得發亮，牆根堆著幾只洗淨的木盆與竹籠，空氣裏混著蒸籠的熱氣與皂角的清味。遠處隱隱傳來碗碟碰撞的叮噹聲，一陣緊過一陣，想來前頭正忙著備膳。
LONG
    );
    set("exits", ([
        "north" : __DIR__"r24",
        "east" : __DIR__"t26",
        "south" : __DIR__"r28",
    ]));
    set("objects", ([
        "/d/chin/npc/blade_guard" : 2,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
