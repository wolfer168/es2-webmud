// /d/wele/kitchen.c — 白象寺：香積廚。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "香積廚");
    set("long", @LONG
香積廚裡幾口大灶燒得正旺，蒸籠疊得老高，米飯與青菜的香氣一陣陣從籠屜縫裡冒出來。火工僧人在灶前忙進忙出，劈柴的劈柴、挑水的挑水，人人手腳俐落，一擔水挑得穩穩當當，看得出都是練過功夫的。
LONG
    );
    set("exits", ([
        "west" : __DIR__"guest",
        "northeast" : __DIR__"backyard",
    ]));
    set("objects", ([
        __DIR__"npc/kitchen_monk" : 1,
    ]));
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
