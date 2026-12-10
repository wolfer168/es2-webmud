// /d/chin/n48.c — 山洞出口（N48）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山洞出口");
    set("long", @LONG
這已經是山洞的盡頭。你的東北方是山洞的出口，耀眼的陽光從那裡映射進山洞較深處的內壁……你聽到許多吵雜的人群喧鬧聲從洞口傳了進來，似乎有大批人馬聚集在山洞的外頭。出了山洞沿著往上的路徑便可到達「青邪宮」，你心想，這些人也是來青邪宮麼……難道，今日便是青邪宮三十年的禁地約？
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"p46",
        "south" : __DIR__"n50",
    ]));
    set("objects", ([
        "/d/chin/npc/lo_sen_chao" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
