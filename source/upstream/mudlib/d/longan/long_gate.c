// /d/longan/long_gate.c — 龍安：龍府大門。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "龍府大門");
    set("long", @LONG
龍府的大門足有兩人多高，門釘擦得錚亮，門楣上一塊黑底金字的匾額，寫著「龍威鎮湖」四個大字。門前左右各立一根石柱，柱上纏著石雕的龍身，柱腳卻有幾道深深的刻痕，像是被什麼利器狠狠劈過。
LONG
    );
    set("exits", ([
        "north" : __DIR__"west_street6",
        "south" : __DIR__"long_yard",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
