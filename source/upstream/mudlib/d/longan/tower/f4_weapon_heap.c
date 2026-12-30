// /d/longan/tower/f4_weapon_heap.c — 妖塔四層：殘兵堆。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "殘兵堆");
    set("long", @LONG
斷刀、折槍、裂開的盾牌疊成一座小山，每一件兵器上都沾著乾涸的黑血。堆頂插著一顆戴盔的骷髏，盔上的紅纓早已燒光，空洞的眼窩卻正對著樓梯口。兵器堆裡偶爾一聲輕響，像有什麼在底下翻了個身。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f4_banner_hall",
        "south" : __DIR__"f4_stairs",
    ]));
    set("objects", ([
        "/d/npc/ghost/kamioni" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "四層");
    setup();
}
