// /d/chin/n54.c — 後山小路（N54）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後山小路");
    set("long", @LONG
來到這裡，你發現越來越偏僻了，耳邊偶爾會傳來一些野獸的叫聲，聽起來令人毛骨悚然，向北邊望去，隱約可以看到一個山洞，往南可以回到太乙觀去。
LONG
    );
    set("exits", ([
        "north" : __DIR__"n52",
        "south" : __DIR__"n56",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
