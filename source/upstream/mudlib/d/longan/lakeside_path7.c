// /d/longan/lakeside_path7.c — 龍安：石亭。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石亭");
    set("long", @LONG
路旁有一座小小的石亭，亭裡的石桌上刻著一副棋盤，棋子早已不知去向，石凳上落滿了鳥糞。亭柱上題著幾句歪歪斜斜的詩，說的是湖光山色，落款處卻被人用刀刮花了，看不出是誰的手筆。
LONG
    );
    set("exits", ([
        "east" : __DIR__"lakeside_path6",
        "north" : __DIR__"lakeside_road",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
