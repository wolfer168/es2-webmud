// /d/pingyang/cave1.c — 平陽山：石洞。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石洞");
    set("long", @LONG
洞口不高，進來卻別有洞天，石壁上每隔幾步便插著一支火把，煙燻得洞頂一片焦黑。腳下的石地被人踩得光滑，隱隱有水氣從岩縫裡滲出來，滴滴答答地落進腳邊的小水窪裡。
LONG
    );
    set("exits", ([
        "out" : __DIR__"cliff_top",
        "west" : __DIR__"cave2",
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "石洞");
    setup();
    replace_program(ROOM);
}
