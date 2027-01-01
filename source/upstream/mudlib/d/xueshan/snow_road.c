// /d/xueshan/snow_road.c — 雪山：上山雪道。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "上山雪道");
    set("long", @LONG
雪道沿著山勢盤旋而上，越往上積雪越深，一腳踩下去便沒過了膝蓋。四周白茫茫一片，分不清哪裡是路、哪裡是崖，只有每隔一段插在雪中的木杆，勉強指出前人走過的方向，再往上便是漫天風雪了。
LONG
    );
    set("exits", ([
        "southeast" : "/d/xueshan/village_w",
        "westup" : "/d/xueshan/mountainside",
    ]));
    set("objects", ([
        __DIR__"npc/snow_wolf" : 1,
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
