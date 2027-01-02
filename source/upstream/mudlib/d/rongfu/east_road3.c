// /d/rongfu/east_road3.c — 榮府：三孔石橋。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "三孔石橋");
    set("long", @LONG
一道山溪從天山奔流而下，在此被一座三孔石橋攔腰跨過，溪水撞上橋墩，濺起一片細碎的白沫，水聲隆隆不絕。橋欄上的石雕雲紋細密講究，一看便知是花了大錢修的，想必是附近哪戶大人家出資造福鄉里。
LONG
    );
    set("exits", ([
        "west" : "/d/rongfu/east_road2",
        "east" : "/d/rongfu/front_road",
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
