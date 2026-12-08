// /d/chin/h44.c — 小路（H44）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小路");
    set("long", @LONG
小路在這裡漸漸收窄，兩旁的灌木爬滿了牆根，枝葉間漏下碎碎的光斑。腳下的泥土被來往的行人踩得結實，依稀還能看見幾道深深淺淺的車轍，一直蜿蜒到看不見的地方。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"f42",
        "east" : __DIR__"j44",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
