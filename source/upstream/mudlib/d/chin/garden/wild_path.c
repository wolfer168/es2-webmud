// /d/chin/garden/wild_path.c — 荒徑（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "荒徑");
    set("long", @LONG
黃土小徑到這裡被兩旁的亂石擠得更窄，石縫裏卡著幾片發黑的碎布，看得出原本是衣襟的顏色。腳下的土一塊深一塊淺，深的地方踩下去有些發黏，一股陳年的腥氣跟著鑽了上來。
LONG
    );
    set("exits", ([
        "south" : __DIR__"path",
        "north" : __DIR__"bronze_path",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
