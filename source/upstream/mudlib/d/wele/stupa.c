// /d/wele/stupa.c — 白象寺：塔林小徑。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "塔林小徑");
    set("long", @LONG
一條碎石小徑穿過塔林，兩旁散立著大大小小的石塔，都是歷代高僧圓寂後的舍利塔，塔身爬滿了青苔。林子深處，一座多層的寶塔從樹梢間露出塔尖，簷角的鐵馬在風中輕響，四下卻聽不到半點人聲。
LONG
    );
    set("exits", ([
        "north" : __DIR__"stele",
        "south" : __DIR__"library",
    ]));
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
