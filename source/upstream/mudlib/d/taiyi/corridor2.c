// /d/taiyi/corridor2.c — 通道（L70）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "通道");
    set("long", @LONG
通道是由石塊所構成，石塊與石塊中的縫隙中有一些小草長出來，兩側的盆栽跟花木長得很茂盛，看來受到很好的照顧。西邊是廂房，往北看去有一間大房間。
LONG
    );
    set("exits", ([
        "north" : __DIR__"corridor3",
        "south" : __DIR__"corridor1",
        "west" : __DIR__"guest2",
    ]));
    create_door("west", "廂房木門", "east", DOOR_CLOSED);
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
