// /d/longan/long_corridor.c — 龍安：雕花走廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "雕花走廊");
    set("long", @LONG
一條雕花走廊連著大廳與後院，廊柱上刻著龍形浮雕，一條接著一條，像是在廊下游走。廊外的庭院裡種著幾株海棠，花香淡淡地飄進來，把前院的肅殺氣沖淡了不少，看得出後頭住的是府裡的女眷。
LONG
    );
    set("exits", ([
        "west" : __DIR__"long_hall",
        "east" : __DIR__"long_garden",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
