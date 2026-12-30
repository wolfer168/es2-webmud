// /d/longan/road4.c — 龍安：柳林官道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "柳林官道");
    set("long", @LONG
路兩旁種著兩排老柳，枝條垂到肩頭，走在其間，一股潮氣迎面撲來，空氣裡已隱隱帶著水腥味。柳樹的樹幹上刻著不少字，有的記著某年某月路過此地，有的只刻了一句「湖中有龍」，刀痕新舊不一。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"road3",
        "southeast" : __DIR__"road5",
    ]));
    set("map/area", "龍安官道");
    setup();
    replace_program(ROOM);
}
