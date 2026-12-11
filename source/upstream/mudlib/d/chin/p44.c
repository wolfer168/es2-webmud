// /d/chin/p44.c — 上山小路（P44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "上山小路");
    set("long", @LONG
你現在在一條小路上，向北走可以通往青邪宮去，路上也有許多的人向著山上走去，向南就可以通到大廣場，可以看到有很多的人聚集在那裡，顯得非常熱鬧。兩旁有許多的大樹聳立，茂密的枝蔭使人走在小路上絲毫沒有炙熱的感覺。你的東邊有個小攤子。
LONG
    );
    set("exits", ([
        "northup" : __DIR__"p42",
        "east" : __DIR__"r44",
        "southdown" : __DIR__"p46",
    ]));
    set("objects", ([
        "/d/chin/obj/water_bamboo" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
