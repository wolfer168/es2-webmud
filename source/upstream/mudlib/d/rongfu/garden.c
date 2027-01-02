// /d/rongfu/garden.c — 榮府：後花園。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後花園");
    set("long", @LONG
後花園引了一道活水，繞著假山流成曲折的小池，幾尾錦鯉悠游其間。池邊一座六角涼亭，亭外種滿各色花卉，花叢深處卻有幾枝花莖被齊齊折斷，斷口平整如刀削，不知是誰的手筆。
LONG
    );
    set("exits", ([
        "west" : "/d/rongfu/inner_yard",
    ]));
    set("objects", ([
        "/d/rongfu/npc/li_xue_xing" : 1,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
