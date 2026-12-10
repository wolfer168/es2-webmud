// /d/chin/n56.c — 後山（N56）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後山");
    set("long", @LONG
在你的周圍都是高聳的樹木，茂密的枝蔭讓陽光都照不進來，向東望去，在地面上有一些已經被砍倒的樹木橫放在那，向西邊，向北邊都各有一條路延伸過去。
LONG
    );
    set("exits", ([
        "north" : __DIR__"n54",
        "southwest" : "/d/taiyi/fork",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
