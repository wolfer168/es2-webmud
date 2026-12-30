// /d/longan/tower/f1_talisman_wall.c — 妖塔一層：符壁。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "符壁");
    set("long", @LONG
整面石壁貼滿黃符，一張壓著一張，厚得像是一層皮。最底下的符早被血水泡爛，上頭幾張的硃砂卻還鮮紅，看得出有人一次又一次地來補。符與符的縫隙間，隱約有什麼東西貼著牆面在喘氣。
LONG
    );
    set("exits", ([
        "south" : __DIR__"f1_iron_bars",
        "east" : __DIR__"f1_pool",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
