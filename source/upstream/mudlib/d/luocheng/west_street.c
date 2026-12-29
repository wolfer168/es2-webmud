// /d/luocheng/west_street.c — 羅城：西大街。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
街面寬闊﹐兩旁的店舖一間挨著一間﹐門板卻全都上著﹐招牌歪的歪、落的落。有一間布莊的門開了條縫﹐裡頭的布匹散了一地﹐蒙著厚厚的灰。簷下一串鐵馬偶爾叮噹一聲﹐響了半天也沒人出來看一眼。
LONG
    );
    set("exits", ([
        "west" : __DIR__"west_gate",
        "east" : __DIR__"square",
        "north" : __DIR__"ruined_temple",
        "south" : __DIR__"school",
    ]));
    set("objects", ([
        "/d/npc/ghost/plague_ghost" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
