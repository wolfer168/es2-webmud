// /d/longan/road2.c — 龍安：南下官道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "南下官道");
    set("long", @LONG
官道往東南斜斜而下，田地漸漸稀了，換成一片片亂草與矮樹。西邊遠遠望得見平陽山的山影，山腰上隱約有幾處木寨，路上的旅人到了這一段，多半加快腳步，不肯在此多作停留。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"road",
        "southeast" : __DIR__"road3",
    ]));
    set("map/area", "龍安官道");
    setup();
    replace_program(ROOM);
}
