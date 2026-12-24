// /d/wele/luohan.c — 白象寺：羅漢堂。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "羅漢堂");
    set("long", @LONG
堂中兩排木台上各坐著九尊金身羅漢，或托塔、或舉缽、或騎象、或笑獅，神情姿態各不相同。細看之下，每尊羅漢的手勢都隱隱像某種拳架，與尋常寺廟的佛像不大一樣。陳年檀香的氣味瀰漫堂中，腳步聲在樑間迴盪。
LONG
    );
    set("exits", ([
        "east" : __DIR__"hall",
        "south" : __DIR__"corner",
    ]));
    set("objects", ([
        __DIR__"npc/wu_chen" : 1,
    ]));
    set("detail/羅漢像", "十八尊羅漢的手勢各不相同，托塔的掌心平穩，舉缽的雙臂筆直，細看都像是拳腳的架子。");
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
