// /d/taiyi/trail2.c — 羊腸小徑（L64）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "羊腸小徑");
    set("long", @LONG
在小徑的下面，你可以看到一間大房間，是太乙觀道童們和道士們居住的地方，在你的四周都是參天古木，沿路下去可以通到太乙觀後山。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "north" : __DIR__"trail3",
        "southeast" : __DIR__"trail1",
    ]));
    set("objects", ([
        __DIR__"npc/pilgrim" : 1,
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
