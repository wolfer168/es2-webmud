// /d/longan/secret_room.c — 龍安：暗室。敘述：舊站原文（japentery〈龍頭杖法〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "暗室");
    set("long", @LONG
一間窄小的屋子﹐裡面黑黑的﹐唯一的一點光源就是屋子中央小木桌上輕輕跳動著的燭光。
LONG
    );
    set("exits", ([
        "out" : __DIR__"dragon_slayer_study",
    ]));
    set("objects", ([
        __DIR__"npc/masked_man" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
