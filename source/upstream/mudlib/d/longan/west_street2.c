// /d/longan/west_street2.c — 龍安：西大街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
這段街邊有一口老井，井欄是整塊青石鑿成的，被繩索磨出一道道深溝。井邊總圍著些洗菜搗衣的人，一面幹活一面閒話家常，說的多半是湖裡那條龍又如何如何，說到要緊處，便壓低了嗓子。
LONG
    );
    set("exits", ([
        "east" : __DIR__"west_street",
        "west" : __DIR__"west_street3",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
