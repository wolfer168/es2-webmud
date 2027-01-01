// /d/xueshan/foot1.c — 雪山：山腳小路。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "山腳小路");
    set("long", @LONG
小路貼著雪嶺的山腳蜿蜒，一邊是陡起的山坡，一邊是積雪覆蓋的亂石灘。路旁的灌木叢裡藏著一個獵戶設下的繩套，繩頭繫在樹根上，套口還撒著幾粒穀子，看來是專等山雞野兔上鉤的。
LONG
    );
    set("exits", ([
        "east" : "/d/xueshan/forest_edge",
        "west" : "/d/xueshan/foot2",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
