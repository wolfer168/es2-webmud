// /d/luocheng/inn.c — 羅城：羅城客棧。敘述：舊站原文。
// 存檔點、安全區。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit INN;

void create()
{
    set("short", "羅城客棧");
    set("long", @LONG
這裡就是羅城唯一的客棧﹐客棧內疏疏落落的坐了幾檯客人﹐店小二卻毫不起勁的站在一傍﹐你偶爾只聽到幾下杯碟碰撞的聲音﹐更沒有一人在交談。但卻已經見怪不怪了﹐比起死寂的街上﹐這裡簡直熱鬧多了。店內的陳設頗為不俗﹐看來都是些文人雅士的出沒之處﹐牆上書畫字掛放了個滿。
LONG
    );
    set("exits", ([
        "west" : __DIR__"north_street",
        "up" : __DIR__"inn_room",
    ]));
    set("objects", ([
        __DIR__"npc/innkeeper" : 1,
        __DIR__"npc/waiter" : 1,
    ]));
    set("no_fight", 1);
    set("valid_startroom", 1);
    set("map/area", "羅城");
    setup();
}
