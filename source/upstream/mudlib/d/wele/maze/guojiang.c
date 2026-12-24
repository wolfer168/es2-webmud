// /d/wele/maze/guojiang.c — 羅漢陣：過江室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "過江室");
    set("long", @LONG
地上開著一道窄窄的水渠，渠水黑沉沉的看不出深淺，水面浮著一片銅鑄的蘆葉。一尊銅羅漢足踏蘆葉立在水上，衣袂翻飛，身形輕得似要順水漂去，石室裡只有細細的流水聲。
LONG
    );
    set("exits", ([
        "west" : __DIR__"kanmen",
        "south" : __DIR__"changmei",
        "east" : __DIR__"chensi",
    ]));
    set("arhat_key", "guojiang");
    set("back_dir", "west");
    maze_setup();
}
