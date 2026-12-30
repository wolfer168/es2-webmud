// /d/longan/long_garden.c — 龍安：花園。敘述：舊站原文（es2_pal/ES2-Quest.txt 星光指環段）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "花園");
    set("long", @LONG
典雅的佈局﹐精細的栽培﹐在加上這裡得天獨厚的環境﹐整個花園就好像是人間仙境﹐讓人留連忘返。更讓人羨慕的是﹐在花園的南面﹐還有一棟漂亮的小閣樓。
LONG
    );
    set("exits", ([
        "west" : __DIR__"long_corridor",
        "south" : __DIR__"long_loft",
    ]));
    set("objects", ([
        __DIR__"npc/long_qing" : 1,
        __DIR__"npc/maid" : 2,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
