// /d/chin/n22.c — 青邪宮哭笑門鎮心（N22）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "青邪宮哭笑門鎮心");
    set("long", @LONG
你走進了一間富麗堂皇寶氣四射的巨大華廳，這裡正是哭笑門的傳武重地，哭笑門門主──降天山劉乙忘玄親自坐鎮此處！傳說這裡乃青邪神宮龍穴所在之地，東西兩根通天大柱乃通天貫地之兆，中央巨大八卦朝陽背陰為日月無極之相，大廳最底之處一面擎天巨石門內靈氣湧現不可扼止，看來青邪神宮百年來太平之秘盡在此處！
LONG
    );
    set("exits", ([
        "south" : __DIR__"n24",
    ]));
    set("objects", ([
        "/d/chin/npc/liuye_the_master_of_grimace" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
