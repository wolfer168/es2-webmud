// /d/chin/h24.c — 賓客室走道（H24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "賓客室走道");
    set("long", @LONG
木板鋪成的長廊靜悄悄的，腳步踩上去便有輕輕的迴響，兩側一扇扇房門緊閉，門縫裏飄出淡淡的檀香味。廊壁上掛著幾盞罩了紗的油燈，把人影拉得又細又長，比起樓下的熱鬧，這裡多了幾分清冷。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f24",
        "east" : __DIR__"j24",
        "down" : __DIR__"p24",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "二樓");
    setup();
    replace_program(ROOM);
}
