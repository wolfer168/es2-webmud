// /d/longan/tower/f4_banner_hall.c — 妖塔四層：殘旗廳。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "殘旗廳");
    set("long", @LONG
一面燒得只剩半邊的大旗斜插在石縫裡，旗上「摩雲」兩字被血浸透，乾成了紫黑。四周堆著殘破的刀槍與甲片，官軍的、山寨的混成一堆，早已分不清誰是誰。焦臭與血腥纏在一處，牆上的符紙一張張捲了邊，像被什麼從裡頭烤過。
LONG
    );
    set("exits", ([
        "east" : __DIR__"f4_weapon_heap",
        "south" : __DIR__"f4_scorched_hall",
        "up" : __DIR__"f5_stairs",
    ]));
    set("objects", ([
        "/d/longan/npc/mo_yun" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "四層");
    setup();
}
