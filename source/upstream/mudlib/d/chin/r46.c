// /d/chin/r46.c — 泥土路（R46）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "泥土路");
    set("long", @LONG
一條被車輪壓出深溝的黃土路，路面坑坑窪窪，兩旁雜草叢生。偶有行人揹著行囊匆匆而過，鞋底揚起的塵土久久不散，倒顯出這條路比山腳下的廣場要安靜冷清得多。
LONG
    );
    set("exits", ([
        "west" : __DIR__"p46",
        "southeast" : __DIR__"t48",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
