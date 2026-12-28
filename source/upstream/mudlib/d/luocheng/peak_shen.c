// /d/luocheng/peak_shen.c — 羅城（六甲山）：甲申峰。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "甲申峰");
    set("long", @LONG
甲申峰是六峰中最險的一座﹐山脊窄得只容一人側身而過﹐兩旁都是看不見底的深谷。岩壁上釘著幾根鏽蝕的鐵樁﹐想是早年採藥人留下的﹐手一攀上去便簌簌落下鐵屑。西邊另一座峰上﹐松樹長得正密。
LONG
    );
    set("exits", ([
        "southwestdown" : __DIR__"mountain_path",
        "east" : __DIR__"peak_xu",
        "westup" : __DIR__"peak_wu",
    ]));
    set("map/area", "六甲山");
    setup();
    replace_program(ROOM);
}
