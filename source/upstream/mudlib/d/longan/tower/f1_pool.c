// /d/longan/tower/f1_pool.c — 妖塔一層：血池。敘述：舊站原文（es2tips〈龍安鎮,黑龍,九轉異龍珠〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void init()
{
    ::init();
    add_action("do_jump", "jump");
}

// 跳進血池會從湖底洞冒出來（舊站：血池是妖塔唯一的出口）。
int do_jump(string arg)
{
    object me = this_player();

    if( arg != "血池" && arg != "pool" ) return 0;
    if( me->is_busy() ) return notify_fail("你現在沒空。\n");
    message_vision("$N咬一咬牙﹐縱身跳進了血池﹐腥紅的池水一下子就把$N吞沒了。\n", me);
    me->move("/d/longan/lake_cave");
    message("vision", "一陣水花翻湧﹐" + me->name() + "從洞底的水潭裡冒了出來﹐滿身都是血水。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "血池");
    set("long", @LONG
這裡就是妖塔的第一層﹐正中央有一個巨大的血池﹐據說如果凡是被封在塔內的生物﹐一旦掉進去﹐就會化成血水。不過﹐還有種說法是﹐這個血池也是妖塔唯一的出口。
LONG
    );
    set("exits", ([
        "south" : __DIR__"f1_bone_passage",
        "west" : __DIR__"f1_talisman_wall",
        "east" : __DIR__"f1_skin_rack",
    ]));
    set("detail/血池", "池裡的血水濃得發黑﹐不時翻起一兩個氣泡﹐看不見底。據說這血池是妖塔唯一的出口﹐真敢跳 (jump) 下去的人卻沒有幾個。");
    set("objects", ([
        "/d/longan/npc/ghost_of_kills" : 1,
        "/d/npc/ghost/akasita" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
