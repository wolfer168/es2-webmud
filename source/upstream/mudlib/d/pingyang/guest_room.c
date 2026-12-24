// /d/pingyang/guest_room.c — 平陽山：客房。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "客房");
    set("long", @LONG
客房只容得下一張木床和一張小几，床上的被褥疊得整整齊齊，卻連一絲壓痕也沒有。窗紙糊得很新，推開來正對著北邊的平陽山，山腰上的木柵屋簷看得一清二楚，像有人特意挑了這個位置。
LONG
    );
    set("exits", ([
        "out" : __DIR__"shop",
    ]));
    set("map/area", "平陽山");
    set("map/layer", "室內");
    setup();
    replace_program(ROOM);
}
