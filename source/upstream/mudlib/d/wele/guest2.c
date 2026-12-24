// /d/wele/guest2.c — 白象寺：觀景台。敘述：舊站原文（時辰那一行不引用）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "觀景台");
    set("long", @LONG
這裡是白象寺客房二樓的觀景台，站在這裡可以大體上看清楚白象寺後院的整體格局。你注意到客房的東邊依次有一間炊煙裊裊的廚房和一個半隱於林中的涼亭。而在客房的東北面則有一棟寶塔在林中若隱若現，這想必就是白象寺的藏經閣了。
LONG
    );
    set("exits", ([
        "down" : __DIR__"guest",
    ]));
    set("objects", ([
        __DIR__"npc/bonze" : 1,
    ]));
    set("map/area", "白象寺");
    set("map/layer", "樓上");
    setup();
    replace_program(ROOM);
}
