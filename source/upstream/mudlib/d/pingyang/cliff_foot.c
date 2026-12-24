// /d/pingyang/cliff_foot.c — 平陽山：斷崖下。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_climb", "climb");
}

int do_climb(string arg)
{
    object me = this_player();

    if( arg && arg != "鋼索" && arg != "rope" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在騰不出手來攀鋼索。\n");
    message_vision("$N握住鋼索，手腳並用地往崖頂攀了上去。\n", me);
    me->move(__DIR__"cliff_top");
    message("vision", me->name() + "順著鋼索攀了上來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "斷崖下");
    set("long", @LONG
聚義廳後是一面拔地而起的斷崖，崖壁光溜溜的，連一叢草也長不住。一條粗如兒臂的鋼索從崖頂垂了下來，末端牢牢釘在地上的鐵環裡，被山風吹得嗡嗡作響，像一根繃緊的弓弦。
LONG
    );
    set("exits", ([
        "south" : __DIR__"hall",
    ]));
    set("detail/鋼索", "鋼索粗如兒臂，伸手一扯紋絲不動，順著它攀 (climb) 上去，便是崖頂。");
    set("map/area", "平陽寨");
    set("map/layer", "上寨");
    setup();
}
