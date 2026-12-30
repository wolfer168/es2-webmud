// /d/longan/long_yard.c — 龍安：龍府前院。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "龍府前院");
    set("long", @LONG
前院寬敞，地上鋪著平整的青石，兩旁立著幾排兵器架，架上清一色插著長短不一的木杖與鐵杖，杖頭多半雕成龍首。院中的石板上有一圈一圈的磨痕，是常年在此練杖踏出來的步法，一步不差。
LONG
    );
    set("exits", ([
        "north" : __DIR__"long_gate",
        "south" : __DIR__"long_hall",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
