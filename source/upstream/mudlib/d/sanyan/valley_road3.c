// /d/sanyan/valley_road3.c — 三煙谷：谷底山道。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "谷底山道");
    set("long", @LONG
谷裡的岩壁越收越窄，山道被擠成一條只容兩人並行的石徑，抬頭只見兩壁幾乎要合攏在一起。岩壁底下有個淺淺的凹洞，洞口的泥地被踩得稀爛，滿是雜亂的爪印，一股濃重的腥臊味撲鼻而來。
LONG
    );
    set("exits", ([
        "southeast" : "/d/sanyan/valley_road2",
        "north" : "/d/sanyan/valley_road4",
    ]));
    set("objects", ([
        "/d/sanyan/npc/wild_wolf" : 3,
    ]));
    set("detail/凹洞", "岩壁底下一個淺淺的凹洞﹐洞口的泥地上爪印一層疊著一層﹐洞裡鋪著些啃剩的碎骨。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
