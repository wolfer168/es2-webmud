// /d/longan/east_street.c — 龍安：東街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東街");
    set("long", @LONG
東街是鎮上最熱鬧的一段，南邊一間客棧門口掛著大燈籠，招牌被煙燻得發黑，門前拴著幾匹過路的馬。街邊有人挑著擔子賣湖蝦、菱角，討價還價的聲音此起彼落，偶爾夾著幾句外地口音，多半是來看湖的遊客。
LONG
    );
    set("exits", ([
        "west" : __DIR__"square",
        "south" : __DIR__"inn",
        "east" : __DIR__"east_street2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
