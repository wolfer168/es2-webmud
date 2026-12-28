// /d/luocheng/inn_room.c — 羅城：客棧客房。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "客棧客房");
    set("long", @LONG
二樓的客房一間連著一間﹐門大多敞著﹐被褥還鋪在床上﹐疊得整整齊齊﹐像是隨時等著客人回來。走廊盡頭的窗紙破了一個洞﹐從洞口望出去﹐滿城的屋頂黑壓壓連成一片﹐看不見一縷炊煙。
LONG
    );
    set("exits", ([
        "down" : __DIR__"inn",
    ]));
    set("map/area", "羅城");
    set("map/layer", "二樓");
    setup();
    replace_program(ROOM);
}
