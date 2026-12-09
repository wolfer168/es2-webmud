// /d/chin/j24.c — 客房（J24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "客房");
    set("long", @LONG
這是間較清素的小客房，整間房間並沒有什麼較特殊的地方，左側有兩扇小窗半掩，中間的小桌上放置著一根檀香木，小桌旁有豎著一面小旗，上面寫著：老劍山徑宿房。
LONG
    );
    set("exits", ([
        "west" : __DIR__"h24",
    ]));
    set("objects", ([
        "/d/chin/npc/yen_hong" : 1,
        "/d/chin/npc/senkun_tez" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "二樓");
    setup();
    replace_program(ROOM);
}
