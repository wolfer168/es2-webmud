// /d/longan/shabby_house.c — 龍安：破舊民房。敘述：舊站原文（japentery〈龍頭杖法〉；es2_pal/ES2-Quest.txt）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "破舊民房");
    set("long", @LONG
這是一間骯髒破舊的小房子﹐房子裡面雜亂無章的堆放著破舊的傢俱。房間裡唯一的一個桌子上堆滿了破碎的盤子酒瓶和酒碗。真難相信竟然有人可以在這裡住下去。
LONG
    );
    set("exits", ([
        "south" : __DIR__"alley3",
    ]));
    set("objects", ([
        __DIR__"npc/liu_jing_hua" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
