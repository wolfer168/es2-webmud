// /d/pingyang/granary.c — 平陽山：糧倉。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "糧倉");
    set("long", @LONG
倉裡的糧袋從地上一直堆到樑下，麻袋是新的，袋口用麻繩紮得緊緊實實，空氣裡滿是穀物乾燥的氣味。牆上釘著一塊木板，用炭筆記著一行行數目，越往下寫得越密。
LONG
    );
    set("exits", ([
        "west" : __DIR__"mid_camp",
    ]));
    set("detail/木板", "炭筆記的是一袋袋糧食的數目，最底下一行寫著「半月之內，足」。");
    set("objects", ([
        __DIR__"npc/fierce_bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "中寨");
    setup();
    replace_program(ROOM);
}
