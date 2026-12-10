// /d/taiyi/fork.c — 叉路口（L60）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "叉路口");
    set("long", @LONG
你現在來到了叉路口，向東北向東各有一條小徑。但是東邊的小徑似乎已經不通了，而向東北的小徑則通向後山。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "northeast" : "/d/chin/n56",
        "south" : __DIR__"trail3",
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
