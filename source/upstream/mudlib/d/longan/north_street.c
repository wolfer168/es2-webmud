// /d/longan/north_street.c — 龍安：北街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "北街");
    set("long", @LONG
這段街比廣場窄了些，兩旁多是低矮的木板屋，西邊一間小店門口掛著褪色的酒旗，酒香一陣一陣飄出來，引得路過的人不住地吸鼻子。店門前的石階上歪著幾個空酒罈，罈口朝外，倒像是在招客。
LONG
    );
    set("exits", ([
        "south" : __DIR__"square",
        "west" : __DIR__"wine_shop",
        "north" : __DIR__"north_street2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
