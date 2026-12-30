// /d/longan/south_street.c — 龍安：南街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "南街");
    set("long", @LONG
南街往湖的方向微微傾斜，青石板上總是濕濕的，帶著一股水氣。街兩旁開著幾家賣漁具與蓑衣的舖子，門口晾著一張張漁網，網眼裡還卡著細碎的水草，是靠湖吃飯的人家才有的光景。
LONG
    );
    set("exits", ([
        "north" : __DIR__"square",
        "south" : __DIR__"south_street2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
