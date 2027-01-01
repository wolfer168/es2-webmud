// /d/xueshan/path3.c — 雪山：林間小徑。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "林間小徑");
    set("long", @LONG
林子越走越冷，風從西邊的山口灌進來，吹得樹梢沙沙作響，夾著一股松脂的清香。路邊一截倒下的枯木被人削去了半邊，削口還算新，旁邊散著幾片碎木屑，想是有人在這裡砍柴取暖。
LONG
    );
    set("exits", ([
        "north" : "/d/xueshan/path2",
        "south" : "/d/xueshan/forest_edge",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
