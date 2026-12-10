// /d/chin/f12.c — 八穴鬼徑第一關：足少陰腎室-橫骨房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

/* 八條小徑只有一條通往下一關，其他的都在霧裡繞回橫骨房。 */
int valid_leave(object me, string dir)
{
    if( query("exits/" + dir) == __DIR__"f12" && userp(me) )
        tell_object(me, "你走進漆黑的小徑，暗藍色的霧氣越來越濃，摸索了半天，眼前竟又是橫骨房的八角大廳。\n");
    return ::valid_leave(me, dir);
}

void create()
{
    set("short", "足少陰腎室-橫骨房");
    set("long", @LONG
這裡便是哭笑門最為陰森恐怖的八穴鬼徑，一個八角形的大廳，八條看不到盡頭的漆黑小徑，暗藍色的霧氣布滿了每條小徑的盡頭……足少陰腎室之橫骨房，八穴鬼徑第一大關，傳說中武林最為忌諱的可怕禁地，在這裡，每一秒空氣中都充滿了肅殺的窒息氣氛！橫骨房中央的地板上映著一幅詭異的圖畫。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"f12",
        "south" : __DIR__"f14",
        "northeast" : __DIR__"maze2",
    ]));
    set("objects", ([
        __DIR__"npc/chen_saou_yi" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
