// /d/xueshan/foot2.c — 雪山：山腳小路。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "山腳小路");
    set("long", @LONG
山腳下風勢小了些，雪地上被人來回踩出一條硬實的小道，道上留著拖拉重物的兩道深痕，間或夾雜著幾點早已凍成黑褐色的血跡。看來常有人從山上拖著獵物下來，走的正是這條路。
LONG
    );
    set("exits", ([
        "east" : "/d/xueshan/foot1",
        "westup" : "/d/xueshan/slope",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
