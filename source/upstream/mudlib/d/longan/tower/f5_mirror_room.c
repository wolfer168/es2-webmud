// /d/longan/tower/f5_mirror_room.c — 妖塔五層：鏡室。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "鏡室");
    set("long", @LONG
這一層出奇地乾淨，地面像被人一寸一寸掃過，只在正中擺著一塊蒲團，蒲團前橫著一道深深的劍痕。四面牆上釘著幾面銅鏡，鏡面都蒙著一層血霧，照不出人影，只隱隱映出幾團扭動的暗影。往上的樓梯口貼著一道符。
LONG
    );
    set("exits", ([
        "south" : __DIR__"f5_carved_wall",
        "up" : __DIR__"f6_bitten_loft",
    ]));
    set("objects", ([
        "/d/longan/npc/lin_qing_yun" : 1,
        "/d/npc/ghost/ungaikyou" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "五層");
    setup();
}
