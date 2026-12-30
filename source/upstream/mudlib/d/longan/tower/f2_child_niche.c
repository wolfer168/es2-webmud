// /d/longan/tower/f2_child_niche.c — 妖塔二層：童骨龕。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "童骨龕");
    set("long", @LONG
牆上鑿著一排小小的石龕，每一龕裡都放著一具孩童的骨頭，蜷成一團，像是睡著了。龕前擺著幾樣粗糙的玩意兒，竹蜻蜓、泥娃娃、半截撥浪鼓，件件都濕淋淋的，也不知是擺給誰看的。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f2_pillar_cell",
        "east" : __DIR__"f2_wailing_wall",
        "south" : __DIR__"f2_chain_hall",
    ]));
    set("objects", ([
        "/d/npc/ghost/poltergeist" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "二層");
    setup();
}
