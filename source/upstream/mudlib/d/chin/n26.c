// /d/chin/n26.c — 青邪宮哭笑門通道（N26）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
你走在一條金光耀眼寶氣四色的龐大通道裡，據說青邪宮四門中，以劉乙忘玄的哭笑門最是巨大奢靡……你的兩旁是連著全道的壁畫，上面畫的是條威風凜凜的青色巨龍。
LONG
    );
    set("exits", ([
        "north" : __DIR__"n24",
        "south" : __DIR__"n28",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
