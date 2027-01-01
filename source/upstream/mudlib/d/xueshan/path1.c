// /d/xueshan/path1.c — 雪山：林間小徑。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "林間小徑");
    set("long", @LONG
走出亂葬崗的密林，林木漸漸稀疏，腳下的泥土凍得又冷又硬，踩上去寒氣直透鞋底。這一帶背靠雪山，終年寒氣不散，樹皮上結著一層薄薄的白霜，林間靜得出奇，連鳥叫聲也難得聽見幾聲。
LONG
    );
    set("exits", ([
        "north" : "/d/graveyard/forest_w",
        "south" : "/d/xueshan/path2",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
