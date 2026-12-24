// /d/pingyang/wild_path.c — 平陽山：荒草徑。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "荒草徑");
    set("long", @LONG
離了官道，野草一下子高過膝頭，小徑在草叢裡時有時無，只能循著被踩倒的草莖往前摸索。草裡的蟲聲此起彼落，回頭望去，官道上的車馬塵土已遠得像一縷淡淡的炊煙。
LONG
    );
    set("exits", ([
        "east" : __DIR__"rock_ridge",
        "northwest" : "/d/wuwei/road8",
    ]));
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
