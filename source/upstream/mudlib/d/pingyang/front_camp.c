// /d/pingyang/front_camp.c — 平陽山：前寨。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "前寨");
    set("long", @LONG
進了寨門是一片平整的空地，十來間木屋排得橫平豎直，屋前的兵器架上刀槍擦得雪亮，連一件歪倒的也沒有。空地上往來的人雖然雜，腳步聲卻出奇地齊整，倒像是在軍營裡一般。
LONG
    );
    set("exits", ([
        "south" : __DIR__"gate",
        "west" : __DIR__"drill_ground",
        "east" : __DIR__"barracks",
    ]));
    set("objects", ([
        __DIR__"npc/bandit" : 2,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "前寨");
    setup();
    replace_program(ROOM);
}
