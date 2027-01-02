// /d/rongfu/east_road2.c — 榮府：天山南麓。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "天山南麓");
    set("long", @LONG
官道貼著天山南麓蜿蜒而行，一側山壁陡直如削，終年不散的霧氣從山腰一路垂到路邊，吸一口都帶著濕涼。路旁一塊里程石半截埋進了土裡，字跡被青苔吃去大半，只剩一個「榮」字還認得出來。
LONG
    );
    set("exits", ([
        "west" : "/d/rongfu/east_road1",
        "east" : "/d/rongfu/east_road3",
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
