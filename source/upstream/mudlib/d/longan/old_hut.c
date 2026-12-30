// /d/longan/old_hut.c — 龍安：土屋。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "土屋");
    set("long", @LONG
一間低矮的土屋，屋裡除了一張竹床、一張瘸腿的方桌，幾乎沒有像樣的家當，牆角卻排著十來個空酒罈，大小高低不一，罈上還貼著各家酒坊的紅紙。屋裡酒氣濃得嗆人，倒把湖邊的腥味全壓了下去。
LONG
    );
    set("exits", ([
        "west" : __DIR__"lane2",
    ]));
    set("objects", ([
        __DIR__"npc/old_man" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
