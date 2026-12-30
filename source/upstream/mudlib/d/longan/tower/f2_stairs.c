// /d/longan/tower/f2_stairs.c — 妖塔二層：樓梯口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "樓梯口");
    set("long", @LONG
爬上石梯，迎面便是一股潮濕的霉味，混著淡淡的血腥。這一層比底下潮濕得多，牆角長滿灰白的黴斑，一團一團的，看久了竟像一張張人臉。哭聲就在附近，忽遠忽近，你一停下腳步，它也跟著停了。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f2_wailing_wall",
        "west" : __DIR__"f2_chain_hall",
        "down" : __DIR__"f1_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "二層");
    setup();
}
