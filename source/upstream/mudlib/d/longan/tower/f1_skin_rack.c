// /d/longan/tower/f1_skin_rack.c — 妖塔一層：剝皮架。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "剝皮架");
    set("long", @LONG
牆上橫著一排粗木架，架上掛著一張張攤開的東西，乍看像曬著的獸皮，走近了才看出有手有腳，邊緣還縫著細細的麻線。架下擺著幾隻木盆，盆底積著半凝的血塊，一把剝皮小刀斜插在木架上，刀柄被摸得油亮。
LONG
    );
    set("exits", ([
        "south" : __DIR__"f1_flesh_pit",
        "west" : __DIR__"f1_pool",
        "east" : __DIR__"f1_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
