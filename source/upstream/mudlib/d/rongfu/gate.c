// /d/rongfu/gate.c — 榮府：榮府大門。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "榮府大門");
    set("long", @LONG
兩扇朱漆大門足有兩人來高，門上釘滿鎏金銅釘，門楣高懸一塊黑底金字的匾額，寫著「榮府」兩個大字，筆力沉雄。門前的護院按刀而立，目光在往來的人身上來回打量，進出的訪客無不放輕了腳步。
LONG
    );
    set("exits", ([
        "south" : "/d/rongfu/front_road",
        "north" : "/d/rongfu/front_yard",
    ]));
    set("objects", ([
        "/d/rongfu/npc/manor_guard" : 2,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
