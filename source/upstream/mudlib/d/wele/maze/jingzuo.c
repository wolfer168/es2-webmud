// /d/wele/maze/jingzuo.c — 羅漢陣：靜坐室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "靜坐室");
    set("long", @LONG
石階盡頭是一條幽深的地道，石壁上每隔幾步嵌著一盞長明燈，火光昏黃，照得人影忽長忽短。第一間石室裡端坐著一尊閉目靜坐的銅羅漢，雙手結印置於膝上，神態安詳，一尊銅身卻把去路擋去了大半。
LONG
    );
    set("exits", ([
        "up" : "/d/wele/backyard",
        "south" : __DIR__"bajiao",
    ]));
    set("arhat_key", "jingzuo");
    set("back_dir", "up");
    maze_setup();
}
