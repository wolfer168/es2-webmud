// /d/chin/p30.c — 青邪宮哭笑門通道（P30）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門通道");
    set("long", @LONG
你的左方是哭笑門門主的內書房，壁上的燈火映在內書房門角，反射出淡淡的鵝黃顏色，投影在另一邊的紅杉木牆上，顯得十分迷人。你聽見人群的喧鬧聲從北邊傳來。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"n28",
        "west" : __DIR__"n30",
        "south" : __DIR__"p32",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
