// /d/xueshan/hunter_home.c — 雪嶺村：獵戶人家。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "獵戶人家");
    set("long", @LONG
屋子低矮，四壁用粗木和泥草糊得嚴嚴實實，牆上掛著幾張硬弓、一捆鐵頭箭和幾具生了鏽的獸夾。屋角堆著還沒硝好的獸皮，散發著一股腥羶味，火塘邊擱著一把剝皮用的短刀，刀口磨得雪亮。
LONG
    );
    set("exits", ([
        "north" : "/d/xueshan/village_w",
    ]));
    set("objects", ([
        __DIR__"npc/hunter" : 1,
    ]));
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
