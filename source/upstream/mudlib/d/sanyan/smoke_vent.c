// /d/sanyan/smoke_vent.c — 三煙谷：煙口。敘述：舊站原文。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "煙口");
    set("long", @LONG
你現在來到了煙口山縫之中，狹長的洞穴使得你必須兩腳各踏山縫的兩壁才能不掉下去，從洞穴深處漫出來的陣陣硫磺煙氣嗆得你頭昏腦漲，洞穴深處黑漆漆的不知道有些什麼東西。煙口的出口就在你的西南邊。
LONG
    );
    set("exits", ([
        "southwest" : "/d/sanyan/sanyan",
    ]));
    set("objects", ([
        "/d/sanyan/npc/cave_beast" : 1,
    ]));
    set("map/area", "三煙谷");
    set("map/layer", "洞穴");
    setup();
    replace_program(ROOM);
}
