// /d/wele/road_s1.c — 白象寺：南行官道。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "南行官道");
    set("long", @LONG
離了軍營岔口，官道往西南直直鋪去，路面被往來的車輪壓出兩道深轍。兩旁的田地漸漸稀了，換成一片片長滿蘆葦的低窪水塘，草叢深處不時傳來幾聲蛙鳴。回頭望去，武威營門的軍旗只剩一點黑影。
LONG
    );
    set("exits", ([
        "northeast" : "/d/wuwei/road8",
        "southwest" : __DIR__"road_s2",
    ]));
    set("map/area", "水嵐縣");
    setup();
    replace_program(ROOM);
}
