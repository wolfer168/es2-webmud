// /d/pingyang/mid_camp.c — 平陽山：中寨。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "中寨");
    set("long", @LONG
這一層比前寨窄了許多，石砌的地基硬生生從山壁裡掏出一塊平地。往下望去，前寨的屋頂和演武場盡收眼底；北邊的崖壁上釘著一排木樁，一條木棧道沿著崖壁斜斜地向上攀去。
LONG
    );
    set("exits", ([
        "westdown" : __DIR__"stone_steps",
        "east" : __DIR__"granary",
        "west" : __DIR__"armory",
        "northup" : __DIR__"plank_road",
    ]));
    set("detail/棧道", "崖壁上的木樁一根比一根高，木棧道就沿著木樁往北攀 (northup) 上去。");
    set("objects", ([
        __DIR__"npc/fierce_bandit" : 2,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "中寨");
    setup();
    replace_program(ROOM);
}
