// /d/longan/tower/f1_iron_bars.c — 妖塔一層：鐵柵。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "鐵柵");
    set("long", @LONG
一排鐵柵將這塊地方隔成好幾格小牢，柵欄粗如兒臂，有幾根卻被硬生生扳彎，彎處還黏著一片片乾掉的皮肉。牢裡空空的，只在角落留著一副鐐銬，銬環內側磨得發亮，不知鎖過多少隻手腳。
LONG
    );
    set("exits", ([
        "east" : __DIR__"f1_bone_passage",
        "north" : __DIR__"f1_talisman_wall",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
