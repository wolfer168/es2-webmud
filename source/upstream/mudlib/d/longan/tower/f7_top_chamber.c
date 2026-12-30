// /d/longan/tower/f7_top_chamber.c — 妖塔七層：塔頂石室。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "塔頂石室");
    set("long", @LONG
塔頂是一間四面封死的石室，頂上懸著一盞長明燈，燈油早已見底，火苗卻始終不滅，幽幽泛著綠光。正中供著一座空劍架，架上兩道凹槽一長一短，槽裡竟一點灰也沒有。角落疊著一層層骨灰罈，罈口封泥全被掀開了。
LONG
    );
    set("exits", ([
        "down" : __DIR__"f6_seal_altar",
    ]));
    set("objects", ([
        "/d/longan/npc/chao_jun_hao" : 1,
        "/d/npc/ghost/osakabe" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "七層");
    setup();
}
