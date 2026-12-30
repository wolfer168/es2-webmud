// /d/longan/tower/f2_pillar_cell.c — 妖塔二層：名柱牢。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "名柱牢");
    set("long", @LONG
石壁上釘滿生鏽的鐵環，環上纏著斷了半截的鎖鏈，鏈頭還扣著一圈圈發黑的符紙。低低的啜泣聲不知從哪一面牆後傳出來，時斷時續，聽得人心裡發毛。正中一根石柱刻滿了名字，每個名字都被人用硃砂劃上了一道叉。
LONG
    );
    set("exits", ([
        "east" : __DIR__"f2_child_niche",
        "south" : __DIR__"f2_red_water_hall",
        "up" : __DIR__"f3_stairs",
    ]));
    set("objects", ([
        "/d/longan/npc/wronged_soul" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "二層");
    setup();
}
