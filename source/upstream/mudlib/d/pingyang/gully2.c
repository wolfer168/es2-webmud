// /d/pingyang/gully2.c — 平陽山：乾河溝。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "乾河溝");
    set("long", @LONG
乾河溝曲曲折折地往前延伸，石縫間卡著幾截泛白的漂木，看得出這裡從前也曾有過大水。溝底的軟泥上印著一行行深深的腳印，間距很密，像是有人扛著重物，來來回回走過許多趟。
LONG
    );
    set("exits", ([
        "north" : __DIR__"gully1",
        "southeast" : __DIR__"gully_bend",
    ]));
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
