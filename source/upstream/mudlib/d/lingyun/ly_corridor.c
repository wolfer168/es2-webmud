// /d/lingyun/ly_corridor.c — 靈雲觀：東廊。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東廊");
    set("long", @LONG
一道木造迴廊沿著觀牆往東伸去，廊柱上的紅漆大半剝落，露出底下灰白的木紋。廊邊一扇扇小窗緊閉，窗紙上都貼著符，廊子盡頭堆著幾隻捆好的木箱，看來是剛從山下搬上來的貨物。
LONG
    );
    set("exits", ([
        "west" : "/d/lingyun/ly_court",
        "east" : "/d/lingyun/ly_storeroom",
    ]));
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
