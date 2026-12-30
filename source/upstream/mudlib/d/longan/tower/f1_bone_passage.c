// /d/longan/tower/f1_bone_passage.c — 妖塔一層：白骨甬道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "白骨甬道");
    set("long", @LONG
塔裡沒有窗，四壁石磚縫中滲著暗紅的水漬，一道一道往下淌，淌到牆根便積成一灘一灘的黑。腥氣濃得化不開，混著一股說不出的甜膩，聞久了竟有些頭暈。地上散著幾截啃得乾乾淨淨的白骨，骨頭上還留著細密的齒痕。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f1_iron_bars",
        "east" : __DIR__"f1_flesh_pit",
        "north" : __DIR__"f1_pool",
        "south" : "/d/longan/tower_front",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
