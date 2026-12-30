// /d/longan/tower/f2_wailing_wall.c — 妖塔二層：哭聲壁。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "哭聲壁");
    set("long", @LONG
這面牆比別處都要冷，伸手一貼，冰得指頭發麻。牆上有一大片淚痕似的水跡，從上往下淌，卻始終淌不到地上，到了半腰便沒了蹤影。把耳朵湊上去，牆裡有許多人在低低地哭，一聲疊著一聲。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f2_child_niche",
        "south" : __DIR__"f2_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "二層");
    setup();
}
