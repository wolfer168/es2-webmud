// /d/longan/alley2.c — 龍安：巷口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "巷口");
    set("long", @LONG
幾條巷子在這裡交會，地上積著一灘灘污水，牆上貼著幾張被撕得只剩一角的告示，依稀認得出「緝拿」兩字。一道高牆截住了巷子的西頭，牆內的屋脊比鎮上別處都高，屋角掛著鐵鈴，是張家的宅子。
LONG
    );
    set("exits", ([
        "south" : __DIR__"alley",
        "west" : __DIR__"alley3",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
