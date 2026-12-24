// /d/wele/maze/qixiang.c — 羅漢陣：騎象室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "騎象室");
    set("long", @LONG
石室寬敞得出奇，正中一頭與真象一般大小的銅象昂首而立，象背上端坐一尊銅羅漢，神色從容。象鼻高高捲起，鼻端正對著來人，石地上留著幾道長長的拖痕，彷彿這頭銅象曾經自己走動過。
LONG
    );
    set("exits", ([
        "southwest" : __DIR__"zuolu",
        "east" : __DIR__"tuota",
    ]));
    set("arhat_key", "qixiang");
    set("back_dir", "southwest");
    maze_setup();
}
