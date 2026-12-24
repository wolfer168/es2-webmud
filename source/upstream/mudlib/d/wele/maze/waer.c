// /d/wele/maze/waer.c — 羅漢陣：挖耳室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "挖耳室");
    set("long", @LONG
一尊銅羅漢歪著頭，拿一根細長的銅棒掏著耳朵，瞇起眼睛，一副舒服得不得了的模樣。石室角落掛著一排長短不一的銅管，地道裡的風從管口穿過，發出高高低低的嗚嗚聲，聽得人心裡發毛。
LONG
    );
    set("exits", ([
        "south" : __DIR__"kanmen",
    ]));
    set("arhat_key", "waer");
    set("back_dir", "south");
    maze_setup();
}
