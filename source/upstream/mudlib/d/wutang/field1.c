// /d/wutang/field1.c — 五堂鎮（D6）。房間敘述依設計表需求擴寫。
// 北邊籬笆的破洞（enter 破洞）通往雪山荒坡 /d/xueshan/wild_slope（使用者指示，2027-01-01）。

#include <room.h>

inherit ROOM;

void init()
{
    add_action("do_enter", "enter");
}

int do_enter(string arg)
{
    object me = this_player();

    if( arg != "破洞" ) return 0;
    // 打鬥中也能鑽過去逃走，不攔（使用者指示，2027-01-01）。
    if( me->is_busy() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    message_vision("$N彎下身子，從竹籬笆的破洞鑽了出去。\n", me);
    if( !me->move("/d/xueshan/wild_slope") ) return 0;
    message("vision", replace_string("$N從籬笆的破洞裡鑽了出來，拍掉身上的泥土。", "$N", me->name()) + "\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "菜田");
    set("long", @LONG
一大片菜田，田裡種著白菜、蘿蔔與青蔥，只是不少菜苗被翻得東倒西歪，地上滿是野豬的蹄印與拱出來的土坑。田埂上插著幾根削尖的竹竿，似乎是主人用來防範野豬的。北邊的竹籬笆給撞出一個半人高的破洞，蹄印一路延伸到洞外的荒草裡。往西是菜田主人的草屋。
LONG
    );
    set("detail/破洞", "竹籬笆被野豬撞出一個半人高的破洞，洞口的泥地上滿是蹄印，彎下腰就能鑽 (enter) 出去。");
    set("exits", ([
        "west" : __DIR__"hut",
        "south" : __DIR__"field2",
    ]));
    set("objects", ([
        __DIR__"npc/big_boar" : 1,
        __DIR__"npc/boar" : 2,
    ]));
    set("map/area", "五堂鎮");
    setup();
}
