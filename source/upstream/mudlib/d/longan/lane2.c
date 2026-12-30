// /d/longan/lane2.c — 龍安：小巷。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小巷");
    set("long", @LONG
巷子在這裡拐了個彎，牆上用炭畫著歪歪扭扭的記號，看不出是孩童隨手塗的，還是別有用意。牆角放著一個破酒甕，甕裡積著半甕舊水，水面漂著幾片枯葉，倒映出巷口那一角屋簷。
LONG
    );
    set("exits", ([
        "south" : __DIR__"lane",
        "east" : __DIR__"old_hut",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
