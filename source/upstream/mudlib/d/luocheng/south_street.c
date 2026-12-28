// /d/luocheng/south_street.c — 羅城：南大街。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "南大街");
    set("long", @LONG
一條死靜的大街﹐別說是人﹐就連家禽飛鳥也沒一隻。不知道是你的心理作用﹐還是這裡真的是陰風陣陣﹐你不自覺地打了個寒顫。也許是沒人住﹐還是家家戶戶都把門窗關上了﹐你竟感受不到一絲人氣。你的腳步不自覺地提高了。南邊是一條小小的窄巷。
LONG
    );
    set("exits", ([
        "north" : __DIR__"square",
        "south" : __DIR__"alley",
    ]));
    set("objects", ([
        "/d/npc/ghost/plague_ghost" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
