// /d/pingyang/cave2.c — 平陽山：石洞。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石洞");
    set("long", @LONG
洞道越往裡越是寬敞，石壁上留著一道道鑿痕，看得出是有人一斧一鑿開出來的。洞裡比外頭涼了許多，火把的光照不到盡頭，只聽得見自己的腳步聲，在洞裡一下一下地迴盪。
LONG
    );
    set("exits", ([
        "east" : __DIR__"cave1",
        "west" : __DIR__"stone_hall",
    ]));
    set("objects", ([
        __DIR__"npc/fierce_bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "石洞");
    setup();
    replace_program(ROOM);
}
