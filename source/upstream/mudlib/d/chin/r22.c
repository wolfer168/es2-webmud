// /d/chin/r22.c — 哭笑門側道（R22）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "哭笑門側道");
    set("long", @LONG
這是條人聲鼎沸，滿是油膩和薰煙的送菜道路，你見到許多上了年紀的粗野老婦正站在廚房門口嘰嘰喳喳地說些鄉俗小事。你的東邊是個廚房，裡面傳來陣陣的菜香！北邊是個倉庫，裡頭黑漆漆的。
LONG
    );
    set("exits", ([
        "north" : __DIR__"r20",
        "east" : __DIR__"t22",
        "south" : __DIR__"r24",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
