// /d/luocheng/east_street1.c — 羅城：東大街。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東大街");
    set("long", @LONG
東大街原是羅城最熱鬧的地段﹐路邊還留著一排擺攤用的木架﹐架上的竹籃早已爛穿了底。南邊那間當鋪門面大得出奇﹐黑底金字的招牌斜掛著﹐一角垂到了地上。滿街的落葉堆在牆根﹐沒有人掃。
LONG
    );
    set("exits", ([
        "west" : __DIR__"square",
        "east" : __DIR__"east_street2",
        "south" : __DIR__"pawnshop",
    ]));
    set("objects", ([
        "/d/npc/ghost/wronged_ghost" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
