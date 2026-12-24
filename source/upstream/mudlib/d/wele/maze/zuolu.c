// /d/wele/maze/zuolu.c — 羅漢陣：坐鹿室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "坐鹿室");
    set("long", @LONG
一尊銅羅漢側坐在溫馴的銅鹿背上，手持如意，回首遙望，神情悠閒。這間石室的出口開得歪斜，不在正前方，石壁上卻用硃砂畫著一枝鹿角，角尖斜斜地指向一旁，像是在替人引路。
LONG
    );
    set("exits", ([
        "west" : __DIR__"xiaoshi",
        "northwest" : __DIR__"budai",
        "northeast" : __DIR__"qixiang",
    ]));
    set("arhat_key", "zuolu");
    set("back_dir", "west");
    maze_setup();
}
