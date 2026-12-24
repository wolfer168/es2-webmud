// /d/wele/zroad.c — 白象寺：兆隱官道。敘述新寫（使用者確認，2026-12-24）。
// 兆隱官道：「怒目低眉」第三關，攔路的惡徒。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "兆隱官道");
    set("long", @LONG
官道兩旁的垂柳漸漸換成了一叢叢闊葉芭蕉，空氣裡多了幾分南方的濕熱。不遠處便是兆隱縣城的土黃城牆，城門口車馬絡繹，不少背著竹簍的釘靈族人帶著擘雲大澤的草藥，一路往城裡去。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"road_s3",
        "southwest" : __DIR__"path",
    ]));
    set("objects", ([
        __DIR__"npc/pilgrim" : 1,
    ]));
    set("map/area", "兆隱縣");
    setup();
    replace_program(ROOM);
}
