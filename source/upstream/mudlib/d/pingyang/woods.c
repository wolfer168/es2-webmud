// /d/pingyang/woods.c — 平陽山：雜樹林。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "雜樹林");
    set("long", @LONG
林子長得毫無章法，雜樹、荊棘和野藤糾纏成一片，腳下的落葉積了厚厚一層。地上散著幾堆新鮮的鹿糞，枝頭不時撲稜稜驚起一兩隻山雀，叫聲在林子裡來回盪個不停。
LONG
    );
    set("exits", ([
        "northdown" : __DIR__"gully_bend",
        "southwest" : __DIR__"forest_path",
    ]));
    set("objects", ([
        __DIR__"npc/deer" : 3,
    ]));
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
