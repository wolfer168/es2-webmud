// /d/wele/pavilion.c — 白象寺：小涼亭。敘述新寫（使用者確認，2026-12-24）。
// 小涼亭：enter 撥開竹林到方丈室（不是一般出口）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小涼亭");
    set("long", @LONG
一座小涼亭半隱在竹林之中，亭頂鋪著青瓦，四角微微翹起。亭中石桌上擺著一局下到一半的棋，黑白子落得稀疏，旁邊卻不見下棋的人。亭子後頭的竹林裡似乎還有一條小徑，被竹枝遮得嚴嚴實實，不仔細看根本瞧不出來。
LONG
    );
    set("exits", ([
        "west" : __DIR__"backyard",
    ]));
    set("detail/棋局", "石桌上的棋下到一半，黑白子落得稀疏，黑棋卻在角上做活了一塊，看得出下棋的人頗有功力。");
    set("detail/竹林", "亭子後頭的竹林裡隱約有條小徑，竹枝遮得嚴嚴實實，撥開竹枝似乎鑽得進去 (enter)。");
    set("map/area", "白象寺");
    setup();
}

void init()
{
    add_action("do_enter", "enter");
}

// 撥開竹林到方丈室：不是一般出口，看竹林才知道（使用者確認的平面，2026-12-22）。
int do_enter(string arg)
{
    object me = this_player();

    if( arg && arg != "竹林" && arg != "bamboo" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒空鑽竹林。\n");
    message_vision("$N撥開亭後的竹枝﹐側身鑽進了竹林。\n", me);
    if( me->move(__DIR__"abbot") )
        message("vision", me->name() + "從竹林裡鑽了出來。\n", environment(me), me);
    return 1;
}
