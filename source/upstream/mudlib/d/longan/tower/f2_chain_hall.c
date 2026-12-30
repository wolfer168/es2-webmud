// /d/longan/tower/f2_chain_hall.c — 妖塔二層：鎖鏈廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "鎖鏈廊");
    set("long", @LONG
廊頂垂下一條條鎖鏈，有長有短，鏈頭各扣著一枚銅鈴，明明沒有人碰，鈴舌卻輕輕地打著，叮叮噹噹響成一片。地上散落著好些斷鏈，斷口參差不齊，倒像是被人用牙一口一口咬開的。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f2_child_niche",
        "west" : __DIR__"f2_red_water_hall",
        "east" : __DIR__"f2_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "二層");
    setup();
}
