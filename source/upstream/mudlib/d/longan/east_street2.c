// /d/longan/east_street2.c — 龍安：東街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東街");
    set("long", @LONG
這段街上有一家雜貨舖、一家打鐵舖，鐵錘敲打的聲音叮叮噹噹，火星從舖門口濺到了街心。打鐵舖門前的架上掛著幾根新打的鐵杖與槍頭，看來鎮上使杖用槍的人不少，生意倒也不壞。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street",
        "east" : __DIR__"east_street3",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
