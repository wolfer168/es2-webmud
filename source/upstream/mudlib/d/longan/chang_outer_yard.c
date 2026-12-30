// /d/longan/chang_outer_yard.c — 龍安：張府外院。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "張府外院");
    set("long", @LONG
外院寬闊，黃土地被踩得結結實實，四角各立一根木樁，樁身上密密麻麻全是槍尖戳出的小洞。旗杆上的大旗繡著一個斗大的「張」字，院牆一角堆著幾截斷杖，杖頭的龍首都被槍尖挑爛了，像是故意擺給人看的。
LONG
    );
    set("exits", ([
        "enter" : __DIR__"chang_gallery3",
        "west" : __DIR__"chang_courtyard",
    ]));
    set("objects", ([
        __DIR__"npc/chang_ning" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
