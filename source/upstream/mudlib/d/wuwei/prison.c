// /d/wuwei/prison.c — 武威軍營：囚營。房間敘述見 docs/AREA_WUWEI.md 第十節。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "囚營");
    set("long", @LONG
一排以粗木與鐵條圍成的牢籠，大半空著，地上鋪著黑稻草，空氣悶濁，帶著一股酸腐味。木欄上留著深深淺淺的刮痕，不知是誰用指甲劃下的。鐵鏈碰撞的聲響偶爾從暗處傳來，聽得人背脊發涼。
LONG
    );
    set("exits", ([
        "north" : __DIR__"barracks",
    ]));
    set("objects", ([
        "/d/npc/ghost/ghost_of_hate" : 1,
    ]));
    set("map/area", "武威軍營");
    setup();
    replace_program(ROOM);
}
