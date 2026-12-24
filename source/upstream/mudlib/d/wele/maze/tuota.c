// /d/wele/maze/tuota.c — 羅漢陣：托塔室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "托塔室");
    set("long", @LONG
一尊銅羅漢單掌托著一座七層銅塔，手臂粗如梁柱，掌心平平穩穩，紋絲不動。那座銅塔玲瓏精巧，每層簷角都掛著小小的銅鈴，形制竟與地面上的藏經閣一般無二，像是有人特地照著它鑄成的。
LONG
    );
    set("exits", ([
        "west" : __DIR__"qixiang",
        "south" : __DIR__"tanshou",
    ]));
    set("arhat_key", "tuota");
    set("back_dir", "west");
    maze_setup();
}
