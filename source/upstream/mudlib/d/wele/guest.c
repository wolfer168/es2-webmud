// /d/wele/guest.c — 白象寺：雲水寮。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "雲水寮");
    set("long", @LONG
雲水寮是寺裡供遊方僧人與香客歇宿的寮房，一排通鋪收拾得乾乾淨淨，被褥疊得方方正正。牆角靠著幾根磨得發亮的禪杖，門邊一道木梯通上二樓。寮裡的香客說起話來，都不約而同地壓低了嗓子，生怕擾了寺中的清靜。
LONG
    );
    set("exits", ([
        "east" : __DIR__"kitchen",
        "up" : __DIR__"guest2",
    ]));
    set("objects", ([
        __DIR__"npc/wandering_monk" : 1,
    ]));
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
