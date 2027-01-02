// /d/lingyun/ly_yard.c — 靈雲觀：練功場。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "練功場");
    set("long", @LONG
山門內是一片青石鋪成的練功場，四周立著一排木樁假人，假人身上貼滿畫得歪歪斜斜的符紙，有幾張已被燒去了一角。場邊擺著一座銅鼎，鼎中插滿燃盡的線香，焦味混著符紙的墨香，在場上久久不散。
LONG
    );
    set("exits", ([
        "south" : "/d/lingyun/ly_gate",
        "north" : "/d/lingyun/ly_court",
    ]));
    set("objects", ([
        "/d/npc/stake" : 4,
        "/d/lingyun/npc/taoist_boy" : 2,
    ]));
    set("outdoors", "lingyun");
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
