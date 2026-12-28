// /d/luocheng/peak_yin.c — 羅城（六甲山）：甲寅峰。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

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

    if( arg != "岩石" && arg != "rock" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在騰不出手來攀岩石。\n");
    message_vision("$N手腳並用﹐攀著凸出的岩石慢慢往下爬﹐回到了甲午峰。\n", me);
    me->move(__DIR__"peak_wu");
    message("vision", me->name() + "攀著岩石從甲寅峰爬了下來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "甲寅峰");
    set("long", @LONG
這裡是六甲山中的甲寅峰。據說當年六丁六甲奉天帝之命﹐前來這裡為羅城起山做險﹐以阻外族的入侵。但是六甲卻各不相讓﹐每人都想把對方壓到﹐最後甲寅只輸甲子一人﹐屈居第二峰。峰上已無路可走﹐你只是憑手攀爬著凸出的岩石而上﹐臨風而立﹐你不禁心中一凜。
LONG
    );
    set("exits", ([
        "up" : __DIR__"peak_zi",
    ]));
    set("detail/岩石", "峰身凸出一塊塊岩石﹐手腳並用的話﹐可以順著岩石攀 (climb) 回甲午峰去。");
    set("map/area", "六甲山");
    setup();
}
