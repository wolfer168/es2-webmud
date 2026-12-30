// /d/longan/west_street6.c — 龍安：西大街盡頭。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街盡頭");
    set("long", @LONG
西大街到這裡便是盡頭，迎面是一道高牆，牆頭覆著青瓦，南邊一座朱漆大門氣派非凡，門前的石鼓上雕著盤龍，雕工細膩，鱗爪分明。鎮上的人說起這一家，都要客客氣氣地稱一聲「龍府」。
LONG
    );
    set("exits", ([
        "east" : __DIR__"west_street5",
        "south" : __DIR__"long_gate",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
