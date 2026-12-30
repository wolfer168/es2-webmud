// /d/longan/tower/f1_blood_trough.c — 妖塔一層：血槽。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "血槽");
    set("long", @LONG
地面鑿出一道尺來寬的石槽，彎彎曲曲地朝血池那頭流去，槽底一層暗紅的稠漿正緩緩挪動，不時冒起一個小泡。槽邊的石板被染成了醬色，連縫裡的青苔都是紅的，耳邊隱約有咕嘟咕嘟的聲響，像有東西在吞嚥。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f1_flesh_pit",
        "north" : __DIR__"f1_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
