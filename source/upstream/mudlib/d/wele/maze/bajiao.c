// /d/wele/maze/bajiao.c — 羅漢陣：芭蕉室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "芭蕉室");
    set("long", @LONG
石室一角種著一叢芭蕉，在這不見天日的地底竟長得青翠肥大，也不知是誰在照料。一尊銅羅漢倚著芭蕉而坐，手中捧著一卷經書，嘴角似笑非笑，銅身被燈火映得泛出暗紅的光澤。
LONG
    );
    set("exits", ([
        "north" : __DIR__"jingzuo",
        "west" : __DIR__"kaixin",
        "south" : __DIR__"jubo",
    ]));
    set("arhat_key", "bajiao");
    set("back_dir", "north");
    maze_setup();
}
