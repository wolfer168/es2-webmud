// /d/rongfu/inner_yard.c — 榮府：內院。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "內院");
    set("long", @LONG
內院清幽雅靜，幾條碎石小徑在花圃間交錯，中間圍著一口雕花石井。四周廂房門窗緊閉，窗紙上隱隱透著竹影，只有簷角的銅鈴偶爾叮噹一響。丫鬟們捧著茶盤輕手輕腳地走過，連咳嗽都壓低了聲音。
LONG
    );
    set("exits", ([
        "south" : "/d/rongfu/inner_gate",
        "east" : "/d/rongfu/garden",
    ]));
    set("objects", ([
        "/d/rongfu/npc/maid" : 2,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
