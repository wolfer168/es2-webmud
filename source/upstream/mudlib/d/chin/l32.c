// /d/chin/l32.c — 青邪宮哭笑門通道（L32）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
通道由硬紅杉木鋪成，踩上去發出沉沉的聲響，頭頂懸著一盞盞銅燈，把牆上的青龍壁畫映得鱗甲分明。比起正廊的氣派，這裡人跡少了許多，只剩燈芯燃燒時偶爾爆出的輕響。
LONG
    );
    set("exits", ([
        "north" : __DIR__"l30",
        "southeast" : __DIR__"n34",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
