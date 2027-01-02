// /d/rongfu/front_road.c — 榮府：榮府門前。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "榮府門前");
    set("long", @LONG
官道到了這裡陡然寬了一倍，路面重新鋪上齊整的青石，兩側每隔十來步便立著一根拴馬石樁，樁頭都被韁繩磨得發亮。一堵粉牆黑瓦的高牆橫亙開去，一眼望不到盡頭，門前車馬來來往往，少有停歇的時候。
LONG
    );
    set("exits", ([
        "west" : "/d/rongfu/east_road3",
        "north" : "/d/rongfu/gate",
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
