// /d/longan/tower/f4_stairs.c — 妖塔四層：樓梯口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "樓梯口");
    set("long", @LONG
還沒上到這一層，一股焦臭便撲鼻而來。樓梯口的石壁被燒得龜裂，裂縫裡透出暗紅的光，像牆裡還悶著沒燒完的火。地上焦黑的腳印雜亂交疊，有人的，也有一種大得出奇、只有三根趾頭的。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f4_weapon_heap",
        "west" : __DIR__"f4_scorched_hall",
        "down" : __DIR__"f3_soul_hook_hall",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "四層");
    setup();
}
