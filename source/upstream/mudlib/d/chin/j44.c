// /d/chin/j44.c — 小路（J44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小路");
    set("long", @LONG
路旁立著一塊被歲月磨得發白的界石，字跡早已模糊不清。幾株野菊從石縫裏鑽出來，細細小小的黃花擠成一團，在這荒僻的路邊顯得格外倔強；偶有一兩聲吆喝，隨風從遠處飄來。
LONG
    );
    set("exits", ([
        "west" : __DIR__"h44",
        "east" : __DIR__"l44",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
