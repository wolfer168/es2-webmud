// /d/longan/villa_corridor.c — 龍安：迴廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "迴廊");
    set("long", @LONG
一條曲折的迴廊繞著小天井，廊柱上的朱漆斑駁剝落，天井裡的芭蕉長得比人還高，葉片寬大，把廊下遮得一片陰涼。廊下掛著幾個鳥籠，籠門都開著，籠裡空空的，只剩幾根散落的羽毛。
LONG
    );
    set("exits", ([
        "south" : __DIR__"villa_hall",
        "north" : __DIR__"villa_corridor2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
