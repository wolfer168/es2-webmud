// /d/wele/maze/tanshou.c — 羅漢陣：探手室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "探手室");
    set("long", @LONG
一尊銅羅漢伸長了右臂，五指張開向前探出，像要從人身上抓走甚麼東西。四壁坑坑洞洞，留著不少深淺不一的指印，看來歷代闖巷的人都在這裡吃過不少苦頭，地上還散著幾片碎裂的衣角。
LONG
    );
    set("exits", ([
        "north" : __DIR__"tuota",
        "east" : __DIR__"huanxi",
    ]));
    set("arhat_key", "tanshou");
    set("back_dir", "north");
    maze_setup();
}
