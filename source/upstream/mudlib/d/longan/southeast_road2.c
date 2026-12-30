// /d/longan/southeast_road2.c — 龍安：東南黃土路。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東南黃土路");
    set("long", @LONG
黃土路彎彎曲曲地往東南延伸，車轍越來越淺，看得出平時少有人走。路旁的老柳樹上繫著許多褪色的紅布條，有的已經爛成了絲，不知是誰繫來祈求平安的，越往東，布條繫得越密。
LONG
    );
    set("exits", ([
        "west" : __DIR__"southeast_road",
        "east" : __DIR__"villa_gate",
    ]));
    set("objects", ([
        "/d/npc/ghost/wandering_soul" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
