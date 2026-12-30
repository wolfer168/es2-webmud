// /d/longan/road5.c — 龍安：望湖坡。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "望湖坡");
    set("long", @LONG
官道在這裡爬上一道緩坡，坡頂視野忽然開闊，一片青灰色的湖水靜靜鋪在東南，湖邊屋舍錯落，便是龍安鎮了。再往東看，荒坡上孤零零立著一座黑塔，塔影倒映在湖面上，看久了竟讓人心裡發寒。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"road4",
        "southeast" : __DIR__"longan_road",
    ]));
    set("map/area", "龍安官道");
    setup();
    replace_program(ROOM);
}
