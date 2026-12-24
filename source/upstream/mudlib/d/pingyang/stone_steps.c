// /d/pingyang/stone_steps.c — 平陽山：石階。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石階");
    set("long", @LONG
石階緊貼著山壁往上鑿，窄得只容一人通過，外側拉著一條磨得發亮的麻繩充當扶手。爬到一半，石階忽然折向東邊，再往上去，便聽得見上一層傳來搬運貨物的吆喝聲。
LONG
    );
    set("exits", ([
        "southdown" : __DIR__"drill_ground",
        "eastup" : __DIR__"mid_camp",
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "前寨");
    setup();
    replace_program(ROOM);
}
