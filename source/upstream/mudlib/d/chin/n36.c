// /d/chin/n36.c — 青石拱門（N36）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

string extra_room_desc()
{
    return
        "\n"
        "               萬頃雲濤出海灘\n"
        "               天風浩蕩白鷗閒\n"
        "               舟人那識傷心地\n"
        "               遙指前程是秦關。\n"
        "\n"
        ;
}

void create()
{
    set("short", "青石拱門");
    set("long", @LONG
一個青綠色的紋雕石拱，拱門兩端各有一根四方石柱，右柱刻著一個俏皮的笑臉，左柱刻著一個頹喪的哭臉。拱門上頭有著青邪宮主──殘蟻師太親手烙上的「哭笑不得」四個大字，拱門後的一副垂簾上面題著：
LONG
    );
    set("exits", ([
        "north" : __DIR__"n34",
        "south" : __DIR__"n38",
    ]));
    set("objects", ([
        "/d/chin/npc/black_guard" : 4,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
}
