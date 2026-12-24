// /d/pingyang/cliff_top.c — 平陽山：崖頂。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_climb", "climb");
}

int do_climb(string arg)
{
    object me = this_player();

    if( arg && arg != "鋼索" && arg != "rope" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在騰不出手來攀鋼索。\n");
    message_vision("$N握住鋼索，一把一把地往崖下攀了下去。\n", me);
    me->move(__DIR__"cliff_foot");
    message("vision", me->name() + "順著鋼索攀了下來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "崖頂");
    set("long", @LONG
崖頂只有一小片光禿禿的岩台，四面都是風，站得稍不穩便會被吹個踉蹌。整座平陽寨盡在腳下，一層一層的屋頂像是疊起來的棋盤。岩台背後的山壁上，開著一個黑黝黝的洞口。
LONG
    );
    set("exits", ([
        "enter" : __DIR__"cave1",
    ]));
    set("detail/洞口", "洞口黑黝黝的，裡頭隱約有火光，彎著腰鑽進 (enter) 去便是。");
    set("detail/鋼索", "鋼索一頭牢牢繫在崖頂的石樁上，順著它攀 (climb) 下去，便回到斷崖下。");
    set("map/area", "平陽寨");
    set("map/layer", "崖頂");
    setup();
}
