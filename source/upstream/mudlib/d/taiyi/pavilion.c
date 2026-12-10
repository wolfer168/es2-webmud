// /d/taiyi/pavilion.c — 觀景亭（L74）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "觀景亭");
    set("long", @LONG
這裡是太乙觀裡面取景角度最好的地方，放眼望去，可以看到山下的景致，亭內有一個小石桌，旁邊有石椅，四根亭柱是用花崗石雕刻而成的，亭柱上分別雕刻著龍、鳳、龜和麒麟四大祥獸的圖騰。通常進香客或是閒遊的道士都會到這裡眺望大地、體會一下那種獨上高樓、望盡天涯路的感受。
LONG
    );
    set("outdoors", "snow");
    set("exits", ([
        "north" : __DIR__"corridor1",
        "east" : __DIR__"courtyard",
    ]));
    set("objects", ([
        __DIR__"npc/pilgrim" : 1,
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
