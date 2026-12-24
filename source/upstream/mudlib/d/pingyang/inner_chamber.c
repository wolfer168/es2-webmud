// /d/pingyang/inner_chamber.c — 平陽山：內府。敘述：舊站原文。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "內府");
    set("long", @LONG
一個窄小的石洞﹐不過擺設卻是非常的講究。一張檀香木的八仙桌零零散散的擺了些水果﹐八仙桌的四週有幾把看起來很舒適的椅子。洞的最南面還有一張書桌﹐上面除了兵書和地圖以外﹐還燃燒著四隻蠟燭。
LONG
    );
    set("exits", ([
        "out" : __DIR__"stone_hall",
    ]));
    set("objects", ([
        __DIR__"npc/gong_sun_yi_xiao" : 1,
        __DIR__"npc/fierce_bandit" : 1,
        __DIR__"npc/evil_bandit" : 2,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "內府");
    setup();
    replace_program(ROOM);
}
