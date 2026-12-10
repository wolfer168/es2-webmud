// /d/chin/maze3.c — 八穴鬼徑第三關：足少陰腎室-氣穴房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

string extra_room_desc()
{
    return
        "    開        經        揭\n"
        "    無  上  甚  深  微  妙  法\n"
        "    百  千  萬  劫  難  遭  遇\n"
        "    我  今  見  聞  得  受  持\n"
        "    願  解  如  來  真  實  義\n"
        "    老僧  二念\n"
        ;
}

/* 八條小徑只有一條通往下一關，其他的都在霧裡繞回橫骨房。 */
int valid_leave(object me, string dir)
{
    if( query("exits/" + dir) == __DIR__"f12" && userp(me) )
        tell_object(me, "你走進漆黑的小徑，暗藍色的霧氣越來越濃，摸索了半天，眼前竟又是橫骨房的八角大廳。\n");
    return ::valid_leave(me, dir);
}

void create()
{
    set("short", "足少陰腎室-氣穴房");
    set("long", @LONG
這裡便是哭笑門最為陰森恐怖的八穴鬼徑，一個八角形的大廳，八條看不到盡頭的漆黑小徑，暗藍色的霧氣布滿了每條小徑的盡頭……足少陰腎室之氣穴房，又稱掌跪房，為八穴鬼徑第三大關！你站在這，竟感到一股完全不屬於八穴鬼徑裡的安祥氣息，四周響著喃喃低吟的大悲咒，和一陣陣敲打木魚的聲音……靠近你的一面牆上刻著：
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"maze4",
        "south" : __DIR__"f12",
        "southwest" : __DIR__"f12",
        "north" : __DIR__"f12",
    ]));
    set("objects", ([
        __DIR__"npc/eaname_old_bonze" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
