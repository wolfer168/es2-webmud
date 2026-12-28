// /d/luocheng/peak_chen.c — 羅城（六甲山）：甲辰峰。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "甲辰峰");
    set("long", @LONG
這是六甲山中的甲辰峰﹐和甲申、甲午兩峰一般高﹐峰頂卻是一片平坦的石台﹐像被人一刀削平了似的。石台上散著幾塊大石﹐排成半個圓﹐看不出是天生的還是有人搬來的。羅城的城牆就在腳下。
LONG
    );
    set("exits", ([
        "southeastdown" : __DIR__"mountain_path",
    ]));
    set("detail/大石", "幾塊大石排成半個圓﹐面朝著羅城﹐石面上依稀有刻痕﹐風吹雨打得認不出是什麼了。");
    set("map/area", "六甲山");
    setup();
    replace_program(ROOM);
}
