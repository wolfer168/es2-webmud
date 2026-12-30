// /d/longan/lakeside_path3.c — 龍安：廢漁寮。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廢漁寮");
    set("long", @LONG
路旁有一間廢棄的漁寮，茅草屋頂塌了半邊，屋裡的灶台冷了不知多久，牆上還掛著一頂破斗笠。漁寮門口插著一塊木牌，上頭的字早被風雨蝕得模糊，只認得出「莫近湖心」四個字。
LONG
    );
    set("exits", ([
        "north" : __DIR__"lakeside_path2",
        "south" : __DIR__"lakeside_path4",
    ]));
    set("objects", ([
        "/d/npc/ghost/wronged_ghost" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
