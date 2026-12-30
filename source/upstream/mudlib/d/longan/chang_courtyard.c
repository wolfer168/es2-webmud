// /d/longan/chang_courtyard.c — 龍安：張府庭院。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "張府庭院");
    set("long", @LONG
庭院正中一座假山，山石嶙峋，石縫裡插著一桿生鏽的舊槍，據說是張家先祖的遺物。院子北面是正廳，南面一間偏房的門上掛著「屠龍居」三字的木牌，字寫得殺氣騰騰，門前兩個石墩被坐得發亮。
LONG
    );
    set("exits", ([
        "east" : __DIR__"chang_outer_yard",
        "north" : __DIR__"chang_hall",
        "south" : __DIR__"dragon_slayer_study",
    ]));
    set("objects", ([
        __DIR__"npc/chang_tian_lei" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
