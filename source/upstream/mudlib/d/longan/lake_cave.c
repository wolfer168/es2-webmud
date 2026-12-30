// /d/longan/lake_cave.c — 龍安：湖底洞。敘述：舊站原文（es2tips〈龍安鎮,黑龍,九轉異龍珠〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_swim", "swim");
}

// 湖底洞只能往下走；順著微光往上游可以回到湖邊（免得殺不了黑龍的人困死在洞裡）。
int do_swim(string arg)
{
    object me = this_player();

    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒空。\n");
    message_vision("$N深吸一口氣﹐順著頭頂透下來的微光往上游去。\n", me);
    me->move(__DIR__"lakeshore");
    message("vision", me->name() + "渾身濕淋淋地從湖裡爬上岸來﹐凍得直打哆嗦。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "湖底洞");
    set("long", @LONG
寧波湖的下面竟然有一個大石洞！不知為什麼，雖然這個石洞是在湖底，但是還是有幾縷微弱的陽光，憑藉著這幾縷陽光，你勉強看得清四周的洞壁。
LONG
    );
    set("exits", ([
        "down" : __DIR__"cave_bottom",
    ]));
    set("detail/陽光", "幾縷微光從頭頂的湖水透下來﹐順著光往上游 (swim) 也許出得去﹐只是湖水冰冷刺骨。");
    set("detail/光", "幾縷微光從頭頂的湖水透下來﹐順著光往上游 (swim) 也許出得去﹐只是湖水冰冷刺骨。");
    set("map/area", "龍安鎮");
    set("map/layer", "湖底");
    setup();
}
