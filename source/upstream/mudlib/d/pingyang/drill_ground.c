// /d/pingyang/drill_ground.c — 平陽山：演武場。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "演武場");
    set("long", @LONG
演武場的地面被踩得又平又硬，邊上豎著一排木樁，樁上滿是刀砍槍戳的痕跡。號令聲、喝采聲和兵器相擊聲此起彼落，場子北側的山壁上鑿出一道石階，彎彎曲曲地往上一層去。
LONG
    );
    set("exits", ([
        "east" : __DIR__"front_camp",
        "northup" : __DIR__"stone_steps",
    ]));
    set("objects", ([
        __DIR__"npc/tsao_shou_yi" : 1,
        __DIR__"npc/bandit" : 2,
        __DIR__"npc/fierce_bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "前寨");
    setup();
    replace_program(ROOM);
}
