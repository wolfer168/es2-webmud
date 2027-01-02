// /d/xueshan/forest_edge.c — 雪山：林緣。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "林緣");
    set("long", @LONG
林子到這裡便到了頭，眼前忽然空曠起來。一道白皚皚的山嶺橫亙在西邊天際，嶺上積雪終年不化，在雲氣中時隱時現；腳下的雪地裡依稀踩出一條小路，朝著山嶺蜿蜒而去。
LONG
    );
    set("exits", ([
        "north" : "/d/xueshan/path3",
        "south" : "/d/xueshan/wild_slope",
        "west" : "/d/xueshan/foot1",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
