// /d/longan/tower/f2_red_water_hall.c — 妖塔二層：紅水廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "紅水廊");
    set("long", @LONG
地上積著一層薄薄的水，水色微紅，像是從樓下的血池一路漫上來的，踩下去便蕩開一圈圈細紋。牆角丟著幾隻小小的布鞋，鞋面繡的虎頭還看得出顏色，卻都濕淋淋的，彷彿剛從水裡撈起來一般。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f2_pillar_cell",
        "east" : __DIR__"f2_chain_hall",
    ]));
    set("objects", ([
        "/d/npc/ghost/kosamebou" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "二層");
    setup();
}
