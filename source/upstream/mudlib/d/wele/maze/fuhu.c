// /d/wele/maze/fuhu.c — 羅漢陣：伏虎室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "伏虎室");
    set("long", @LONG
一頭銅鑄的猛虎伏在地上，四爪深深嵌進石縫，背上跨坐著一尊銅羅漢，左手按住虎頸，右拳高舉。虎口大張卻吼不出聲，四周石壁刻滿了交錯的爪痕，深淺不一，不知是虎抓的還是人抓的。
LONG
    );
    set("exits", ([
        "north" : __DIR__"jubo",
        "east" : __DIR__"xiaoshi",
    ]));
    set("arhat_key", "fuhu");
    set("back_dir", "north");
    maze_setup();
}
