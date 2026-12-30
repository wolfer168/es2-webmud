// /d/longan/west_street5.c — 龍安：西大街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
街北一條窄巷斜斜地岔出去，巷口堆著爛菜葉與碎瓦片，牆上潑著不知是酒還是什麼的污漬，酸臭味一陣陣飄出來。路過的人經過巷口都加快了腳步，像是怕被巷子裡的什麼東西纏上。
LONG
    );
    set("exits", ([
        "east" : __DIR__"west_street4",
        "west" : __DIR__"west_street6",
        "north" : __DIR__"alley",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
