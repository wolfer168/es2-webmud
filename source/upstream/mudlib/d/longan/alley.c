// /d/longan/alley.c — 龍安：陋巷。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "陋巷");
    set("long", @LONG
這條巷子又窄又暗，兩旁的牆上長滿青苔，牆根堆著發霉的稻草，幾隻老鼠大搖大擺地鑽進鑽出，一點也不怕人。巷子深處隱約傳來划拳吆喝的聲音，混著摔碗的脆響，聽著就不像是正經人家。
LONG
    );
    set("exits", ([
        "south" : __DIR__"west_street5",
        "north" : __DIR__"alley2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
