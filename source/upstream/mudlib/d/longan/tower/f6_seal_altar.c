// /d/longan/tower/f6_seal_altar.c — 妖塔六層：鎮塔陣台。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "鎮塔陣台");
    set("long", @LONG
塔心立著一座三尺高的石台，台上畫著繁複的陣圖，紅線並非硃砂，湊近一看，竟是一道道乾涸的血。陣眼處空了一個小坑，坑邊有撬過的痕跡。四壁掛滿了各色鬼面，每一張都張大了嘴，齊齊對著石台。
LONG
    );
    set("exits", ([
        "east" : __DIR__"f6_bitten_loft",
        "up" : __DIR__"f7_top_chamber",
    ]));
    set("objects", ([
        "/d/longan/npc/chang_huang" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "六層");
    setup();
}
