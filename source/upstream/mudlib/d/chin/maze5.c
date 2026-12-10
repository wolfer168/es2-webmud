// /d/chin/maze5.c — 八穴鬼徑第五關：足少陰腎室-中注房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx；由 tools/build_chin_area.py 產生。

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
    set("short", "足少陰腎室-中注房");
    set("long", @LONG
這裡便是哭笑門最為陰森恐怖的八穴鬼徑，一個八角形的大廳，八條看不到盡頭的漆黑小徑，暗藍色的霧氣布滿了每條小徑的盡頭……你見到這裡的擺設非常簡陋，幾張小小的藤椅倒在木桌的桌腳，一雙木筷斜斜插在木桌側面。木桌上竟還有一副文房四寶，四張白萱，和一本天朝詞家顧臥笙的倣跡字帖。木桌旁有一個破舊的鐵籠。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"f12",
        "northwest" : __DIR__"f12",
        "northeast" : __DIR__"f12",
        "southwest" : __DIR__"maze6",
    ]));
    set("objects", ([
        __DIR__"npc/beili_chi_han" : 1,
        __DIR__"npc/duck" : 2,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
