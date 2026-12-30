// /d/longan/tower/f3_handprint_gallery.c — 妖塔三層：掌印迴廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "掌印迴廊");
    set("long", @LONG
一條窄窄的迴廊繞著塔身，石牆上每隔幾步便有一個血掌印，五指張開，像有人拚命想抓住什麼。掌印越往裡越淡，到了轉角只剩幾道長長的指甲刮痕。寒氣從腳底往上竄，耳邊隱約有鐵鏈拖地的聲響。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f3_drag_marks",
        "west" : __DIR__"f3_ghost_lamp_hall",
        "east" : __DIR__"f3_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "三層");
    setup();
}
