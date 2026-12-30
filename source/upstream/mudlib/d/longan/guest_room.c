// /d/longan/guest_room.c — 龍安：客房。敘述：舊站原文（es2_pal/ES2-Quest.txt 星光指環段）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "客房");
    set("long", @LONG
這間客房的擺設透露著少許古雅之氣﹐不僅房內的擺設都有古典的風格﹐就連牆壁上懸掛著的字畫也都是古香古色﹐只不過是真品還是偽品就無法考證了。
LONG
    );
    set("exits", ([
        "east" : __DIR__"villa_corridor2",
    ]));
    set("objects", ([
        __DIR__"npc/ying_xiao_tian" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
