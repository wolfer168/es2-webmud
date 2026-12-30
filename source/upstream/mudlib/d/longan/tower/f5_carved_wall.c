// /d/longan/tower/f5_carved_wall.c — 妖塔五層：刻字壁。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "刻字壁");
    set("long", @LONG
牆上密密麻麻刻滿了同一個「趙」字，一筆一劃都是劍尖刻的，越刻越亂，到後來已不成字形，只剩一個個狠狠剜出來的深坑。坑裡積著乾涸的黑血，石屑落了一地，卻沒有一枚腳印走近過這面牆。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f5_mirror_room",
        "east" : __DIR__"f5_stairs",
    ]));
    set("objects", ([
        "/d/npc/ghost/iyaya" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "五層");
    setup();
}
