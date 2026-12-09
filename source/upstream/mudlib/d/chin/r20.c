// /d/chin/r20.c — 黑暗的貨倉（R20）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "黑暗的貨倉");
    set("long", @LONG
你走進一間黑漆漆的倉庫，靠著南邊傳來的微弱燈火，才能稍稍地看見地面那些高高堆起的貨物。你隱約看見貨倉的中央有個暗澄澄的梯子通往下方的房間。
LONG
    );
    set("exits", ([
        "south" : __DIR__"r22",
        "down" : __DIR__"f16",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
