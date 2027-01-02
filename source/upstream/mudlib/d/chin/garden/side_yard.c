// /d/chin/garden/side_yard.c — 偏院（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "偏院");
    set("long", @LONG
偏院的圍牆倒了一截，磚石堆成一座小丘，丘上丘下扔滿了各式兵刃，刀、劍、棍、鞭應有盡有。兵刃旁散落著些殘破的衣角，有的繡著門派標記，有的是尋常的勁裝，全被泥水染成了一個顏色。
LONG
    );
    set("exits", ([
        "west" : __DIR__"wing_room",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
