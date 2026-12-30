// /d/longan/west_street3.c — 龍安：西大街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
街旁一座小小的土地廟，廟門不過半人高，裡頭的土地公被香火燻得黝黑，供桌上卻擺著一尾新鮮的湖魚。廟門兩側貼著一副對聯，上聯寫著「湖中有龍莫驚擾」，下聯的紅紙已經被人撕去了。
LONG
    );
    set("exits", ([
        "east" : __DIR__"west_street2",
        "west" : __DIR__"west_street4",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
