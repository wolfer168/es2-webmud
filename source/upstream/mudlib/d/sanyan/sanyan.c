// /d/sanyan/sanyan.c — 三煙谷：三煙谷。敘述：舊站原文（「西南」改「東南」、刪一個「的」防標點凸出）。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

// 舊站是 enter 山縫（es2_pal〈ES2-Quest〉）；出口表也留 enter，直接打 enter 一樣進得去。
int do_enter(string arg)
{
    object me = this_player();

    if( arg != "山縫" && arg != "crack" ) return 0;
    if( me->is_busy() ) return notify_fail("你現在沒有辦法這麼做。\n");
    message_vision("$N攀住山壁上突出的岩石﹐往山縫中爬了進去。\n", me);
    if( !me->move("/d/sanyan/smoke_vent") ) return 0;
    message("vision", me->name() + "從山縫外攀了進來。\n", environment(me), me);
    return 1;
}

void init()
{
    ::init();
    add_action("do_enter", "enter");
}

void create()
{
    set("short", "三煙谷");
    set("long", @LONG
你現在正走在三煙谷底的山道上，從這裡往你的西北邊看過去，有一個五、六丈長，三、四尺寬的山縫，縫中不時漫出陣陣白煙，夾雜著淡淡的硫磺味道，這是三煙谷三處煙口中最大的一處，山縫離山道約有三丈多高，裡面黑漆漆的看不見底。山道從這裡往西北變成階梯，再過去便是謠傳發現金礦的石穴，往東南則通往谷底。
LONG
    );
    set("exits", ([
        "southeast" : "/d/sanyan/valley_bottom",
        "northwest" : "/d/sanyan/stone_steps",
        "enter" : "/d/sanyan/smoke_vent",
    ]));
    set("detail/山縫", "山縫離山道約有三丈多高﹐縫口的岩壁上有幾塊突出的岩石﹐攀著它們應該爬得進去。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
}
