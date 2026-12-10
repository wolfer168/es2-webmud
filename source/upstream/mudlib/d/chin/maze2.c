// /d/chin/maze2.c — 八穴鬼徑第二關：足少陰腎室-太赫房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx；由 tools/build_chin_area.py 產生。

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
    set("short", "足少陰腎室-太赫房");
    set("long", @LONG
這裡便是哭笑門最為陰森恐怖的八穴鬼徑，一個八角形的大廳，八條看不到盡頭的漆黑小徑，暗藍色的霧氣布滿了每條小徑的盡頭……足少陰腎室之太赫房，八穴鬼徑第二大關，傳說中武林不朽戰魂「四大羅漢」駐守於此，驚天動地的羅漢血陣，和無生命的可怕殺氣使太赫房成為八穴鬼徑最為可怖的人間煉獄！
LONG
    );
    set("exits", ([
        "west" : __DIR__"maze3",
        "east" : __DIR__"f12",
        "south" : __DIR__"f12",
        "north" : __DIR__"f12",
    ]));
    set("objects", ([
        __DIR__"npc/ton_ro_han" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
