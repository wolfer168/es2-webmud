// /d/wele/maze/changmei.c — 羅漢陣：長眉室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "長眉室");
    set("long", @LONG
一尊年老的銅羅漢垂目而立，兩道長眉一直垂到胸前，眉梢被摸得光亮。他身形瘦削，背脊卻挺得筆直，雙手攏在袖中，看不出要出甚麼招，反倒比前面那些張牙舞爪的銅像更教人捉摸不透。
LONG
    );
    set("exits", ([
        "north" : __DIR__"guojiang",
    ]));
    set("arhat_key", "changmei");
    set("back_dir", "north");
    maze_setup();
}
