// /d/longan/long_loft.c — 龍安：小閣樓。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小閣樓");
    set("long", @LONG
閣樓不大，四面開窗，窗櫺上糊著薄薄的綃紗，屋裡擺著妝台、繡架與一張雕花小床，處處透著女兒家的細心。妝台上的銅鏡擦得明亮，鏡旁一隻錦盒敞著口，盒裡的絨布上還壓著一圈細細的印子。
LONG
    );
    set("exits", ([
        "north" : __DIR__"long_garden",
    ]));
    set("objects", ([
        __DIR__"npc/long_yi" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
