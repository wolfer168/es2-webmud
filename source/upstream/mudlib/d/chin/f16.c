// /d/chin/f16.c — 雜物倉（F16）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "雜物倉");
    set("long", @LONG
這是間充滿霉味的小房間，除了滿地無用的雜物外……突然你仔細一瞧竟發現北邊隱約露出一個小小暗暗的通道！
LONG
    );
    set("exits", ([
        "north" : __DIR__"f14",
        "up" : __DIR__"r20",
    ]));
    set("objects", ([
        "/d/chin/npc/tiny_mouse" : 3,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
    replace_program(ROOM);
}
