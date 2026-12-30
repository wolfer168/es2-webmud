// /d/longan/tower/f5_stairs.c — 妖塔五層：樓梯口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "樓梯口");
    set("long", @LONG
一踏上這一層，四下忽然靜得出奇，樓下的哭聲與鐵鏈聲都聽不見了。地上只有一行腳印，來來回回不知走了多少遍，在石板上踩出一道淺溝。牆上幾道劍痕深淺如一，筆直得像用尺比過，出手的人心裡想必只剩一件事。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f5_carved_wall",
        "down" : __DIR__"f4_banner_hall",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "五層");
    setup();
}
