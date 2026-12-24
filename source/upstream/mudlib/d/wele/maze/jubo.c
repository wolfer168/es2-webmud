// /d/wele/maze/jubo.c — 羅漢陣：舉缽室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "舉缽室");
    set("long", @LONG
正中立著一尊高大的銅羅漢，雙手將一只銅缽高高舉過頭頂，仰面向天，彷彿要把甚麼收進缽裡。腳下的石板裂出幾道細紋，像是被極重的東西反覆踩過，四壁迴盪著自己的腳步聲，聽來格外空洞。
LONG
    );
    set("exits", ([
        "north" : __DIR__"bajiao",
        "south" : __DIR__"fuhu",
    ]));
    set("arhat_key", "jubo");
    set("back_dir", "north");
    maze_setup();
}
