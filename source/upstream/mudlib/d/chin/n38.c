// /d/chin/n38.c — 哭笑門前院（N38）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "哭笑門前院");
    set("long", @LONG
前院的人潮似乎少了一點。你見到各派弟子在這或坐或躺，或彼此交談，互推武藝。你的前方是個青石小拱門，後面向外連至廣場，往斜上方可以看到聳立雲霄的青邪山一角隱沒在淡雅的霧氣裡，煞是虛渺壯觀。
LONG
    );
    set("exits", ([
        "north" : __DIR__"n36",
        "south" : __DIR__"n40",
    ]));
    set("objects", ([
        "/d/chin/npc/blade_guard" : 3,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
