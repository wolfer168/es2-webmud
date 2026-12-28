// /d/luocheng/burning_pit.c — 羅城：焚屍坑。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "焚屍坑");
    set("long", @LONG
城外空地中間挖著一個大坑﹐坑壁燒得焦黑﹐底下積著厚厚一層灰﹐灰裡露出一截截白骨。坑邊插著幾根燒剩半截的木樁﹐四周的草長到這裡就不長了。站在坑邊只覺腳底發涼﹐耳邊好像有人在低聲說話。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"east_gate",
        "east" : __DIR__"post_house",
    ]));
    set("detail/白骨", "灰裡的白骨大大小小﹐有的細得像是孩子的﹐全都燒得焦黑發脆。");
    set("objects", ([
        "/d/npc/ghost/plague_ghost" : 1,
        "/d/npc/ghost/wronged_ghost" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
