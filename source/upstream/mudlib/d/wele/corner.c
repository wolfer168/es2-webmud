// /d/wele/corner.c — 白象寺：庭院角落。敘述：舊站原文。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "庭院角落");
    set("long", @LONG
這裡是白象寺羅漢堂前院的一片空地，空地的四週環繞著膝蓋高的雜草，而中央則有一口水井，據說白象寺的武僧在修行的初期都要每天在這裡提水鍛煉臂力。
LONG
    );
    set("exits", ([
        "north" : __DIR__"luohan",
    ]));
    set("objects", ([
        __DIR__"npc/novice" : 1,
        "/d/obj/well" : 1,
    ]));
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
