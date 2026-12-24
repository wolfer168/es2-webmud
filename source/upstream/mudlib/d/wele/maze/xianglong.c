// /d/wele/maze/xianglong.c — 羅漢陣：降龍室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "降龍室");
    set("long", @LONG
石室頂上盤著一條銅鑄的長龍，龍身繞著石柱蜿蜒而下，龍首卻被一尊銅羅漢單手按在地上。羅漢另一手握拳，筋肉糾結，整間石室透著一股沉甸甸的壓迫感，連長明燈的火苗都壓得低低的。
LONG
    );
    set("exits", ([
        "south" : __DIR__"budai",
        "north" : __DIR__"kanmen",
    ]));
    set("arhat_key", "xianglong");
    set("back_dir", "south");
    maze_setup();
}
