// /d/pingyang/shop.c — 平陽山：小店。敘述：舊站原文。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小店");
    set("long", @LONG
這間開在深山老林裡的小店雖然有些簡陋﹐但是也還算是整齊。而且﹐這家小店在提供飲食和住宿的同時﹐也出售一些貨物。小店的裡面還有一間客房﹐只是看起來好像還沒住過什麼人。
LONG
    );
    set("exits", ([
        "north" : __DIR__"s_road",
        "enter" : __DIR__"guest_room",
    ]));
    set("detail/客房", "櫃檯後頭有一扇半掩的木門，門後就是客房，走進 (enter) 去便是。");
    set("objects", ([
        __DIR__"npc/waiter" : 1,
        __DIR__"npc/wanderer" : 1,
    ]));
    set("map/area", "平陽山");
    setup();
    replace_program(ROOM);
}
