// /d/chin/l30.c — 青邪宮哭笑門通道（L30）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
這條通道比正廊窄了許多，兩側壁上的壁畫只畫到一半便斷了，剩下的牆面空著，留著刷子掃過的淡淡痕跡。燈火稀疏，油煙味裏夾著一股顏料的氣味，像是不久前有人在附近作過畫。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"n28",
        "south" : __DIR__"l32",
    ]));
    set("objects", ([
        "/d/chin/npc/blade_man" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
