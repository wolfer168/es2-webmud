// /d/longan/villa_corridor2.c — 龍安：迴廊盡頭。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "迴廊盡頭");
    set("long", @LONG
迴廊盡頭靜悄悄的，兩旁幾間廂房門扉緊閉，窗紙上映著淡淡的花影。地上的方磚擦得一塵不染，唯獨西邊一間客房門前的磚面上，留著幾個帶泥的鞋印，鞋尖朝裡，看來進去的人還沒有出來。
LONG
    );
    set("exits", ([
        "south" : __DIR__"villa_corridor",
        "west" : __DIR__"guest_room",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
