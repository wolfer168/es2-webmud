// /d/wele/maze/huanxi.c — 羅漢陣：歡喜室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "歡喜室");
    set("long", @LONG
一尊銅羅漢雙手高舉，一足提起，像是正要手舞足蹈，臉上笑得眼睛瞇成了一條縫。石地上鋪著一層細細的砂土，踩上去沙沙作響，也不知是從哪裡漏下來的，抬頭望去只見黑黝黝的石頂。
LONG
    );
    set("exits", ([
        "west" : __DIR__"tanshou",
    ]));
    set("arhat_key", "huanxi");
    set("back_dir", "west");
    maze_setup();
}
