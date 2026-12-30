// /d/longan/wine_shop.c — 龍安：酒店。敘述：舊站原文（es2tips〈酒店（龍安）〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "酒店");
    set("long", @LONG
這家小店的主人十分愛酒，所以開了間只賣酒不賣菜的怪店。更奇怪的是，這家店除了賣一些常見的酒以外，竟然還免費提供普通的白酒。
LONG
    );
    set("exits", ([
        "east" : __DIR__"north_street",
    ]));
    set("objects", ([
        __DIR__"npc/scholar_wang" : 1,
        __DIR__"obj/wine_vat" : 1,
    ]));
    set("no_fight", 1);
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
