// /d/pingyang/stone_hall.c — 平陽山：石廳。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石廳");
    set("long", @LONG
洞道到這裡豁然開闊，成了一間石廳，四角各點著一盞油燈。西面的石壁上掛著一幅厚重的氈簾，簾後透出一線燈光，隱約還有翻動書頁的聲響，看來裡面另有一間石室。
LONG
    );
    set("exits", ([
        "east" : __DIR__"cave2",
        "enter" : __DIR__"inner_chamber",
    ]));
    set("detail/氈簾", "一幅厚重的羊毛氈簾，掀開簾子走進 (enter) 去，就是裡面的石室。");
    set("objects", ([
        __DIR__"npc/evil_bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "石洞");
    setup();
    replace_program(ROOM);
}
