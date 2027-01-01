// /d/xueshan/trail.c — 雪山：獵徑。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "獵徑");
    set("long", @LONG
這是獵戶們上山打獵走出來的小徑，窄得只容一人通過，兩旁的雪坡上滿是野獸的足跡，有的細碎如梅花，有的大如碗口。抬頭望去，東邊山腰上一株老松孤零零地挺立在峭壁旁，格外顯眼。
LONG
    );
    set("exits", ([
        "south" : "/d/xueshan/village_gate",
        "eastup" : "/d/xueshan/old_pine",
    ]));
    set("objects", ([
        __DIR__"npc/snow_hare" : 1,
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
