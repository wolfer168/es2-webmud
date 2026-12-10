// /d/taiyi/guest1.c — 廂房（J68）。房間敘述：新寫（2026-12-10）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廂房");
    set("long", @LONG
這間廂房緊挨著後山，窗外便是蒼翠的林木，山風從窗櫺間鑽進來，帶著松針的清香。房裡陳設簡單，一張木榻、一方矮几，几上擱著一只粗陶茶壺，牆上掛著一幅褪了色的山水，是專給遠道而來的進香客歇腳的地方。
LONG
    );
    set("exits", ([
        "east" : __DIR__"corridor3",
    ]));
    set("objects", ([
        __DIR__"npc/pilgrim" : 1,
    ]));
    create_door("east", "廂房木門", "west", DOOR_CLOSED);
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
