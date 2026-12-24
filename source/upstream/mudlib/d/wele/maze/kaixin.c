// /d/wele/maze/kaixin.c — 羅漢陣：開心室。敘述新寫（使用者確認，2026-12-24）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "開心室");
    set("long", @LONG
一尊銅羅漢雙手扯開胸前的衣襟，袒露的胸口竟鑄著一尊小小的佛像，臉上神情坦蕩，彷彿在說佛就在心中。這間石室出奇地安靜，連長明燈燈芯燃燒時那一絲細微的嘶嘶聲，都聽得清清楚楚。
LONG
    );
    set("exits", ([
        "east" : __DIR__"bajiao",
    ]));
    set("arhat_key", "kaixin");
    set("back_dir", "east");
    maze_setup();
}
