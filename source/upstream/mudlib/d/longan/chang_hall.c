// /d/longan/chang_hall.c — 龍安：張府正廳。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "張府正廳");
    set("long", @LONG
正廳高大而肅穆，兩側排著八張太師椅，椅背上都刻著槍頭的紋樣。正中的牆上掛著一幅猛虎下山圖，圖下的槍架上橫著五桿短槍，槍頭排成一列，寒光閃閃，像五隻正盯著來人的眼睛。
LONG
    );
    set("exits", ([
        "south" : __DIR__"chang_courtyard",
    ]));
    set("objects", ([
        __DIR__"npc/chang_li" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
