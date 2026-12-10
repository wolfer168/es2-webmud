// /d/taiyi/corridor1.c — 通道（L72）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "通道");
    set("long", @LONG
這一條通道通往道士們的房間，通道的兩旁有一些盆栽跟花草，通道的西邊有廂房，專門供給行腳道士或是進香客過宿用。
LONG
    );
    set("exits", ([
        "north" : __DIR__"corridor2",
        "south" : __DIR__"pavilion",
        "west" : __DIR__"guest3",
    ]));
    create_door("west", "廂房木門", "east", DOOR_CLOSED);
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
