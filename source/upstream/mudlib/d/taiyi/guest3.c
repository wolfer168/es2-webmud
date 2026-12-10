// /d/taiyi/guest3.c — 廂房（J72）。房間敘述：新寫（2026-12-10）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廂房");
    set("long", @LONG
這間廂房離前庭最近，隱約聽得見前頭傳來的鐘磬與誦經聲。屋裡擺著幾張矮榻，牆角堆著香客留下的包袱與竹杖，案上一只小香爐燃著半截線香，青煙裊裊，倒也讓人心神安定。
LONG
    );
    set("exits", ([
        "east" : __DIR__"corridor1",
    ]));
    set("objects", ([
        __DIR__"npc/pilgrim" : 1,
    ]));
    create_door("east", "廂房木門", "west", DOOR_CLOSED);
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
