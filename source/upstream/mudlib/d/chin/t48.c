// /d/chin/t48.c — 泥土路（T48）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "泥土路");
    set("long", @LONG
黃土路在這裡拐了個彎，路面被往來的馬蹄踏得鬆軟，空氣裏帶著牲口的氣味與乾草的微香。路邊的野草長得比膝蓋還高，草尖低垂，一點聲息也沒有，只有遠處隱約傳來車輪的轆轆聲。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"r46",
        "east" : __DIR__"v48",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
