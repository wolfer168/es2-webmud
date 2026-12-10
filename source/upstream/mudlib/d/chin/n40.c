// /d/chin/n40.c — 青邪宮（N40）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮");
    set("long", @LONG
站在青邪宮前的青石磚上，望著青邪首門「哭笑門」巨大的雕龍石柱，富麗堂皇的青月石門。陣陣雄渾的戰鼓聲從廣場四周傳來，一聲一聲如悶雷般打進你激動不已的心房。四大門弟子各執七十斤大旗，分立青石廣場四角，或列陣，或吶喊，音厚隊整，聲勢頗為驚人！
LONG
    );
    set("exits", ([
        "north" : __DIR__"n38",
        "westdown" : __DIR__"l42",
    ]));
    set("objects", ([
        "/d/chin/npc/red_guard" : 2,
        "/d/chin/npc/chin_guard" : 4,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
