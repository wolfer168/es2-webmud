// /d/wele/maze/chensi.c — 羅漢陣：沉思室。敘述舊站原文（拿掉「(attack)」：房間敘述不寫指令）。
// 這個檔是樣板：玩家下羅漢陣時由 entry.c 複製一套，共用程式見 maze.h。

#include "/d/wele/maze/maze.h"

void create()
{
    set("short", "沉思室");
    set("long", @LONG
這裡是白象寺地下的十八銅人巷的最後一間，沉思室。屋子的一角聳立著一尊沉思羅漢的銅像把守著通往下一個陰森森的機關，看來要想通過這最後一關，非得使出全身的力氣將其擊退不可。
LONG
    );
    set("exits", ([
        "west" : __DIR__"guojiang",
        "east" : "/d/wele/tower",
    ]));
    set("arhat_key", "chensi");
    set("back_dir", "west");
    maze_setup();
}
