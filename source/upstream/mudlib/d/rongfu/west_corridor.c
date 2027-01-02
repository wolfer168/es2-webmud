// /d/rongfu/west_corridor.c — 榮府：西廊。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西廊");
    set("long", @LONG
西廊比東廊寬了許多，廊柱上刻著刀劍鞍馬的浮雕，看得出是府裡款待江湖客的去處。廊下擺著幾口石鎖與一架兵器，鎖柄被摸得溜光，廊的另一頭不時傳來豪邁的笑聲與划拳聲。
LONG
    );
    set("exits", ([
        "east" : "/d/rongfu/front_yard",
        "west" : "/d/rongfu/hero_tower",
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
