// /d/longan/tower/f1_stairs.c — 妖塔一層：樓梯口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "樓梯口");
    set("long", @LONG
一道窄窄的石梯貼著塔壁盤旋而上，每一級都被血水浸得油亮，踩上去滑膩膩的。梯口兩旁各蹲著一尊石獸，臉早被人鑿平了，只剩一張咧到耳根的嘴。樓上傳下斷斷續續的哭聲，聽不出是男是女。
LONG
    );
    set("exits", ([
        "south" : __DIR__"f1_blood_trough",
        "west" : __DIR__"f1_skin_rack",
        "up" : __DIR__"f2_stairs",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
