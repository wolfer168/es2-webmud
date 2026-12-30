// /d/longan/south_street2.c — 龍安：龍安牌坊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "龍安牌坊");
    set("long", @LONG
南街盡頭立著一座小小的牌坊，坊上刻著「龍安」二字，石柱底下堆著些香燭殘骸，似乎常有人在此祭拜。從這裡已能望見湖面的一角，水色青灰，靜得出奇，彷彿底下有什麼東西壓著，連一絲漣漪也不起。
LONG
    );
    set("exits", ([
        "north" : __DIR__"south_street",
        "southeast" : __DIR__"lakeside_path",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
