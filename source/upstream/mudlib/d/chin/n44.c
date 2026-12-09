// /d/chin/n44.c — 上山小路（N44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "上山小路");
    set("long", @LONG
這裡是通往青邪宮的路上，在你的兩邊有許多的林蔭擋著炙熱的陽光，讓你在這路上都覺得非常的清爽。向上望去你可以看到有一個拱門，在微風中亦夾雜了許多的人聲，傳入你的耳中，看來青邪宮裡應該是非常的熱鬧。你的西邊有一塊小小的空地。
LONG
    );
    set("exits", ([
        "westup" : __DIR__"l42",
        "northdown" : __DIR__"p42",
        "west" : __DIR__"l44",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
