// /d/luocheng/peak_cave.c — 羅城（六甲山）：甲子峰頂洞。敘述：舊站原文。
// 冰牆後是雍和（雍和任務等龍安做好再一起做，現在打不碎）。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "甲子峰頂洞");
    set("long", @LONG
你幾經辛苦﹐終於進了這個山洞﹐也可以暫時鬆一口氣。你觀察了一下這個山洞﹐發現洞中已經凍得結冰﹐洞壁上起了一層厚厚的冰牆。你正在讚嘆造化之奇的時候﹐卻突然驚覺冰牆之後有一對血紅的雙眼正看著你﹐你不覺嚇了一跳。寒氣一吹﹐你奇寒刺骨﹐越發不願留在這兒了﹐還是快快離開吧。
LONG
    );
    set("exits", ([
        "out" : __DIR__"peak_zi",
    ]));
    set("detail/冰牆", "冰牆厚得看不透﹐牆後隱隱有一對血紅的眼睛﹐你一伸手﹐指尖便凍得發麻﹐這冰牆憑你現在是打不碎的。");
    set("map/area", "六甲山");
    set("map/layer", "峰頂");
    setup();
    replace_program(ROOM);
}
