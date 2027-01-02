// /d/chin/garden/waste_garden.c — 荒園（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "荒園");
    set("long", @LONG
園中的假山倒了大半，碎石壓著幾株早已枯死的牡丹，枯枝上還掛著褪色的綵帶。石徑兩旁的花圃裏沒有一朵花，只有一叢叢青黑色的野草長得特別茂盛，湊近一聞，泥土裏盡是鐵鏽似的氣味。
LONG
    );
    set("exits", ([
        "south" : __DIR__"garden_gate",
        "north" : __DIR__"broken_bridge",
        "east" : __DIR__"poem_gallery",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
