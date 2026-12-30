// /d/longan/longan_road.c — 龍安：龍安道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "龍安道");
    set("long", @LONG
官道到這裡分出岔路，路口搭著一個茶棚，竹竿撐著一塊破油布，底下擺著兩條長凳，供趕路的人歇腳。遠遠望去，龍安鎮的屋頂高高低低地錯落在湖邊，看著倒是一派安寧，與湖那頭的傳說渾不相干。
LONG
    );
    set("exits", ([
        "south" : __DIR__"lakeside_road",
        "northwest" : __DIR__"road5",
    ]));
    set("objects", ([
        __DIR__"npc/a_liang" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
