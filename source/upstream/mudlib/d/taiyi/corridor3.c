// /d/taiyi/corridor3.c — 通道（L68）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "通道");
    set("long", @LONG
這裡是通道的盡頭，在你眼前有一間屋子，裡面是太乙觀道士們休息睡覺的地方，西邊是供旅客過夜的廂房。兩邊的花草、樹木長得非常茂盛。在花叢中間有些許的空隙，可能是有小道童跑到裡面去玩。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"trail1",
        "south" : __DIR__"corridor2",
        "west" : __DIR__"guest1",
    ]));
    create_door("west", "廂房木門", "east", DOOR_CLOSED);
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
