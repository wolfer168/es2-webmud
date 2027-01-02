// /d/longan/inn.c — 龍安：客棧。敘述：舊站原文（es2tips〈客棧（龍安）〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit INN;

void create()
{
    set("short", "客棧");
    set("long", @LONG
由於龍安畢竟是個小地方，所以龍安最大的客棧論規模也比不上五堂喬陰一類的大城鎮。不過，這間客棧並不賣酒，聽說是因為鎮子裏有一家專門賣酒的酒店，而且還提供免費的白酒。
LONG
    );
    set("exits", ([
        "north" : __DIR__"east_street",
    ]));
    set("objects", ([
        __DIR__"npc/waiter" : 1,
        "/d/longan/npc/tu_feng_ling" : 1,   // 幻霧觀觀主（舊站，2027-01-02 從李家村小旅店搬回）
    ]));
    set("no_fight", 1);
    set("valid_startroom", 1);
    set("map/area", "龍安鎮");
    setup();
}
