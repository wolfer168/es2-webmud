// /d/chin/maze6.c — 八穴鬼徑第六關：足少陰腎室-盲俞室。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx；由 tools/build_chin_area.py 產生。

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
    set("short", "足少陰腎室-盲俞室");
    set("long", @LONG
這裡便是哭笑門最為陰森恐怖的八穴鬼徑，一個八角形的大廳，八條看不到盡頭的漆黑小徑，暗藍色的霧氣布滿了每條小徑的盡頭……這裡看起來像是一間小小的道觀，四周都塗上了許多大大小小的太極圖樣，中央的小圓茶几旁是一個棕色的劍套，茶几上的心字香正點燃著，一陣陣心字香味傳到你的身旁，你不禁感到有些暈眩……
LONG
    );
    set("exits", ([
        "west" : __DIR__"f12",
        "east" : __DIR__"maze7",
        "south" : __DIR__"f12",
        "north" : __DIR__"f12",
    ]));
    set("objects", ([
        __DIR__"npc/secret_taoist" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
