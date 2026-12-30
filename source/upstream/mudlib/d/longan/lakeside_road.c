// /d/longan/lakeside_road.c — 龍安：官道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "官道");
    set("long", @LONG
一條寬闊平坦的黃土官道從北邊的山坳裡蜿蜒而來，路面被車輪碾出兩道深溝，溝裡積著湖邊特有的濕泥。路旁立著一根歪斜的里程樁，上頭刻著「龍安」二字，字跡被往來行人摸得光滑。
LONG
    );
    set("exits", ([
        "south" : __DIR__"lakeside_path7",
        "north" : __DIR__"longan_road",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
