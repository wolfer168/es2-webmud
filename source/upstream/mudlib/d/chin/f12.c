// /d/chin/f12.c — 足少陰腎室橫骨房（F12）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "足少陰腎室橫骨房");
    set("long", @LONG
這裡便是哭笑門最為陰森恐怖的八穴鬼徑，一個八角形的大廳，八條看不到盡頭的漆黑小徑，暗藍色的霧氣布滿了每條小徑的盡頭……足少陰腎室之橫骨房，八穴鬼徑第一大關，傳說中武林最為忌諱的可怕禁地，在這裡，每一秒空氣中都充滿了肅殺的窒息氣氛！橫骨房中央的地板上映著一幅詭異的圖畫。
LONG
    );
    set("exits", ([
        "south" : __DIR__"f14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
