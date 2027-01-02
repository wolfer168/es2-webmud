// /d/chin/garden/bamboo.c — 竹林（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "竹林");
    set("long", @LONG
一片竹林長得密不透風，竹竿上到處是深深淺淺的刀痕，有好幾處被人齊腰削斷，斷口早已發黑。林間小路被倒下的竹子橫七豎八地擋住，腳下積著厚厚一層竹葉，底下不時硌到一截生鏽的鐵器。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"banquet_ruin",
        "north" : __DIR__"stone_yard",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
