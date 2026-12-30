// /d/longan/villa_hall.c — 龍安：別院正廳。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "別院正廳");
    set("long", @LONG
廳裡擺著一套紫檀桌椅，牆上掛著山水與花鳥，几上的香爐還溫著，看得出主人家十分講究。只是廳中靜得出奇，不見有人招呼，桌上一盞茶早已涼透，茶面浮著一層薄薄的灰。
LONG
    );
    set("exits", ([
        "out" : __DIR__"villa_yard",
        "north" : __DIR__"villa_corridor",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
