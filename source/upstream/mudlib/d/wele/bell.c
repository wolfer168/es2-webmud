// /d/wele/bell.c — 白象寺：小鐘樓。敘述：舊站原文（「古鍾」改「古鐘」）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小鐘樓");
    set("long", @LONG
這是一座磚木結構的小樓房，也是早期白象寺用來鳴鐘示警的鐘房，屋子的中央吊著一口古鐘，鐘身似由青銅澆鑄，上面滿是密密麻麻的印文古篆，鐘身布滿塵埃，看來已許久未曾響動過，屋子的簷角上掛滿了一串串小銅鈴。
LONG
    );
    set("exits", ([
        "east" : __DIR__"yard",
        "up" : __DIR__"bell2",
    ]));
    set("objects", ([
        __DIR__"npc/bell_monk" : 1,
    ]));
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
