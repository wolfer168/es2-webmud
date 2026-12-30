// /d/longan/square.c — 龍安：中央廣場。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "中央廣場");
    set("long", @LONG
龍安鎮不大，幾條街都從這片青石廣場伸出去，正中立著一座石雕的蟠龍，龍首朝著南邊的湖，鱗片被往來行人摸得發亮。廣場四周擺著些賣魚乾、賣香燭的小攤，吆喝聲有一搭沒一搭，空氣裡飄著淡淡的湖腥與酒香。
LONG
    );
    set("exits", ([
        "north" : __DIR__"north_street",
        "east" : __DIR__"east_street",
        "west" : __DIR__"west_street",
        "south" : __DIR__"south_street",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
