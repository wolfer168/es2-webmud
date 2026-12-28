// /d/luocheng/bridge.c — 羅城：溪上石橋。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "溪上石橋");
    set("long", @LONG
一座單孔石橋跨過溪水﹐橋欄上的石獅子缺了半邊腦袋﹐縫裡塞滿青苔。橋面的石板中間磨出一道淺槽﹐想是當年車馬往來壓出來的﹐如今槽裡積著落葉﹐好些年沒人清過了。過了橋﹐對岸的路便荒了。
LONG
    );
    set("exits", ([
        "west" : "/d/lee/riverside_n2",
        "east" : __DIR__"road",
    ]));
    set("detail/石獅子", "橋欄上的石獅子缺了半邊腦袋﹐斷口早已磨圓﹐看不出是給人砸的還是自己風化掉的。");
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
