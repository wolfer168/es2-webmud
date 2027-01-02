// /d/chin/garden/stone_yard.c — 石坪（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石坪");
    set("long", @LONG
一片青石鋪成的空坪，石板大半裂開，縫裏的青苔長得又厚又黑。坪中央焦黑一片，四周散著幾面被劈開的盾牌與折斷的長槍，槍頭全朝著同一個方向，當年的人似乎都在這裏擋著什麼東西。
LONG
    );
    set("exits", ([
        "south" : __DIR__"bamboo",
        "north" : __DIR__"wing_room",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
