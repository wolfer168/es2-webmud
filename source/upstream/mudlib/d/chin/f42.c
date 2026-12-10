// /d/chin/f42.c — 草原入口（F42）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "草原入口");
    set("long", @LONG
山路到這裡忽然開闊起來，腳下的碎石漸漸讓位給細密的青草，草浪此起彼伏，帶來泥土與野花混雜的氣息。遠處隱隱傳來牲口的嘶鳴與鳥雀的啼叫，一道被踩出來的小徑沒入了草叢深處。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f40",
        "southeast" : __DIR__"h44",
    ]));
    set("objects", ([
        "/d/chin/npc/yu_shao_me" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
