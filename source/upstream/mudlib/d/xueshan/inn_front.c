// /d/xueshan/inn_front.c — 雪嶺村：雪山客棧前。敘述：新寫（舊站有名）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "雪山客棧前");
    set("long", @LONG
這是村子中央的一片空地，積雪被往來的腳步踩得結結實實。東邊一座兩層的木樓掛著「雪山客棧」的布招，門前拴著幾匹馱貨的騾馬；獵戶、藥客與行商來來往往，人聲不斷，算是雪嶺最熱鬧的地方了。
LONG
    );
    set("exits", ([
        "northup" : "/d/xueshan/village_gate",
        "east" : "/d/xueshan/inn",
        "west" : "/d/xueshan/village_w",
        "south" : "/d/xueshan/fur_stall",
    ]));
    set("objects", ([
        __DIR__"npc/traveller" : 1,
    ]));
    set("outdoors", "snow");
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
