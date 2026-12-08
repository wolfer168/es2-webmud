// /d/chin/p14.c — 後院（P14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後院");
    set("long", @LONG
一堵坍了半邊的矮牆橫在院裏，磚石散落一地，縫隙間長出倔強的野蒿，這裡像是被人遺忘了許久，什麼聲息也沒有。
LONG
    );
    set("exits", ([
        "west" : __DIR__"n14",
        "east" : __DIR__"r14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
