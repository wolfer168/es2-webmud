// /d/longan/lakeside_path5.c — 龍安：爛泥灘。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "爛泥灘");
    set("long", @LONG
小路往南繞過一片爛泥灘，泥地裡插著許多削尖的竹竿，竿頂掛著曬乾的魚頭，空洞的魚眼一律朝著湖心。據說這是鎮上的老規矩，用來安撫湖裡的東西，也不知到底管不管用。
LONG
    );
    set("exits", ([
        "north" : __DIR__"lakeside_path4",
        "west" : __DIR__"lakeside_path6",
    ]));
    set("objects", ([
        "/d/npc/ghost/water_goblin" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
