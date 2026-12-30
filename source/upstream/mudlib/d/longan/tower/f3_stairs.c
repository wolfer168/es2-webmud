// /d/longan/tower/f3_stairs.c — 妖塔三層：樓梯口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "樓梯口");
    set("long", @LONG
石梯到這裡忽然變窄，只容一人側身而過，兩旁石壁刻滿了扭曲的人形，一個踩著一個往上爬，最上頭那個伸長了手，卻始終碰不到樓梯口。一陣陰風從上方灌下來，帶著鐵鏽與泥土的氣味，冷得刺骨。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f3_handprint_gallery",
        "down" : __DIR__"f2_pillar_cell",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "三層");
    setup();
}
