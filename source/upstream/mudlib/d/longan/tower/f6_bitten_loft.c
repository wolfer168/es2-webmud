// /d/longan/tower/f6_bitten_loft.c — 妖塔六層：牙印低樓。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "牙印低樓");
    set("long", @LONG
樓板壓得極低，人一抬手便碰得到橫樑，樑上貼滿倒寫的符咒，符腳一律朝下，像要把什麼東西壓住不許上來。樑木上啃出一道道深深的牙印，兩排牙印之間寬得嚇人，絕不是人的嘴能張開的。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f6_seal_altar",
        "down" : __DIR__"f5_mirror_room",
    ]));
    set("objects", ([
        "/d/npc/ghost/tennjyouname" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "六層");
    setup();
}
