// /d/longan/tower/f3_ghost_lamp_hall.c — 妖塔三層：陰燈廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "陰燈廊");
    set("long", @LONG
廊上每隔幾步便懸著一盞紙燈籠，燈紙慘白，上頭用墨寫著一個個名字，燈芯燒著綠幽幽的火，照得人臉上一片青。有幾盞燈已經熄了，燈下的名字也被人塗成了一團黑，墨跡淋漓，像是還沒乾透。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f3_soul_hook_hall",
        "east" : __DIR__"f3_handprint_gallery",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "三層");
    setup();
}
