// /d/wele/maze/kanmen.c — 羅漢陣：看門室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "看門室");
    set("long", @LONG
這間石室比別處窄了一半，一尊銅羅漢叉腿立在唯一的通道前，雙臂張開，瞪大的眼睛直直盯著來人。他身後的石門關得嚴實，門縫裡透出一絲冷風，吹得人後頸發涼，看來不先過他這一關是別想出去了。
LONG
    );
    set("exits", ([
        "south" : __DIR__"xianglong",
        "north" : __DIR__"waer",
        "east" : __DIR__"guojiang",
    ]));
    set("arhat_key", "kanmen");
    set("back_dir", "south");
    maze_setup();
}
