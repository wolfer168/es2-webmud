// /d/wele/maze/xiaoshi.c — 羅漢陣：笑獅室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "笑獅室");
    set("long", @LONG
這尊銅羅漢摟著一頭銅獅仰天大笑，笑得連眉毛都飛了起來，銅獅卻蹲在一旁怒目而視，一笑一怒，相映成趣。石室裡迴音極重，輕咳一聲也會嗡嗡地響上好一陣子，震得人耳中發麻。
LONG
    );
    set("exits", ([
        "west" : __DIR__"fuhu",
        "east" : __DIR__"zuolu",
    ]));
    set("arhat_key", "xiaoshi");
    set("back_dir", "west");
    maze_setup();
}
