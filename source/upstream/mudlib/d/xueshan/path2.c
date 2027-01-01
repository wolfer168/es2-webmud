// /d/xueshan/path2.c — 雪山：林間小徑。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "林間小徑");
    set("long", @LONG
小徑兩旁多是筆直的冷杉，枝葉壓得低低的，樹下積著一層踩實了的舊雪。雪面上印著幾行野兔的足跡，彎彎繞繞地鑽進林子深處，不遠處一株杉樹的樹幹上，有人用刀刻了個歪歪斜斜的記號。
LONG
    );
    set("exits", ([
        "north" : "/d/xueshan/path1",
        "south" : "/d/xueshan/path3",
    ]));
    set("objects", ([
        __DIR__"npc/snow_hare" : 2,
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
