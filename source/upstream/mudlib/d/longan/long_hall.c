// /d/longan/long_hall.c — 龍安：大廳。敘述：舊站原文（japentery〈龍頭杖法〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "大廳");
    set("long", @LONG
這是一間十分寬敞明亮的大廳﹐大廳兩側分別立著兩個武器架﹐上面共放了刀槍劍戟等十八種武器。環繞大廳擺設的一些藤木傢俱在這樣的環境裡竟也有種古樸的感覺。
LONG
    );
    set("exits", ([
        "north" : __DIR__"long_yard",
        "east" : __DIR__"long_corridor",
        "south" : __DIR__"long_shrine",
    ]));
    set("detail/武器架", "兩座烏木武器架﹐刀槍劍戟一件不缺﹐件件擦得雪亮﹐唯獨正中一格空著﹐看形狀原本該擱一根長杖。");
    set("objects", ([
        __DIR__"npc/long_teng" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
