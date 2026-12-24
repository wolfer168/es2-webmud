// /d/wele/road_s3.c — 白象寺：兆隱界碑。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "兆隱界碑");
    set("long", @LONG
路邊立著一塊半人高的青石界碑，碑面刻著「兆隱縣界」四個大字，字口裡積滿了塵土。過了界碑，官道兩側的草木明顯茂密起來，風裡也多了幾分潮潤，往西南再走一段，便能望見兆隱縣城的城牆了。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"road_s2",
        "southwest" : __DIR__"zroad",
    ]));
    set("detail/界碑", "青石界碑半埋在土裡，碑面「兆隱縣界」四個字刻得極深，碑腳生了一圈青苔。");
    set("map/area", "兆隱縣");
    setup();
    replace_program(ROOM);
}
