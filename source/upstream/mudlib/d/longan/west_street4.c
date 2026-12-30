// /d/longan/west_street4.c — 龍安：西大街市集。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街市集");
    set("long", @LONG
這一帶是鎮上的小市集，幾個攤子沿街排開，賣陶罐的、賣草鞋的、賣乾貨的都有，攤主懶洋洋地蹲在攤後，有人來問價才抬一抬眼。街角一個攤子堆滿了舊貨，破銅爛鐵裡居然混著半截斷掉的槍桿。
LONG
    );
    set("exits", ([
        "east" : __DIR__"west_street3",
        "west" : __DIR__"west_street5",
    ]));
    set("objects", ([
        __DIR__"npc/uncle_mo" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
