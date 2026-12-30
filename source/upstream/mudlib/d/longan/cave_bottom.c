// /d/longan/cave_bottom.c — 龍安：洞底。敘述：舊站原文（es2tips〈龍安鎮,黑龍,九轉異龍珠〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "洞底");
    set("long", @LONG
這裡漆黑一片，除了一粒亮晶晶的珠子外，你什麼也看不清，但是整個洞穴裏充溢著一股濃重的魚腥味。
LONG
    );
    set("exits", ([
        "up" : __DIR__"lake_cave",
    ]));
    set("objects", ([
        __DIR__"npc/black_dragon" : 1,
    ]));
    set("map/area", "龍安鎮");
    set("map/layer", "洞底");
    setup();
    replace_program(ROOM);
}
