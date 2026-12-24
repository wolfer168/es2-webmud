// /d/wele/maze/budai.c — 羅漢陣：布袋室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "布袋室");
    set("long", @LONG
一尊肚大如鼓的銅羅漢席地而坐，身旁擱著一只鼓鼓囊囊的銅布袋，袋口微張，裡頭黑黝黝的看不見底。他笑容可掬，一雙手掌卻大得出奇，掌心朝外，像是隨時要把闖進來的人推出門去。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"zuolu",
        "north" : __DIR__"xianglong",
    ]));
    set("arhat_key", "budai");
    set("back_dir", "southeast");
    maze_setup();
}
