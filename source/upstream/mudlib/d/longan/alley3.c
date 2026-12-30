// /d/longan/alley3.c — 龍安：陋巷。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "陋巷");
    set("long", @LONG
巷子在這裡變得更窄，北邊一間破屋的門板歪歪斜斜地靠在門框上，門縫裡飄出一股酸臭的酒氣。地上散著碎碗與酒瓶，牆上還有幾個醉後亂踹的腳印，看來屋裡住的人沒有一天是清醒的。
LONG
    );
    set("exits", ([
        "east" : __DIR__"alley2",
        "north" : __DIR__"shabby_house",
        "west" : __DIR__"chang_gallery",
    ]));
    set("objects", ([
        "/d/npc/ghost/hungry_ghost" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
