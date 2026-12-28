// /d/luocheng/school.c — 羅城：羅城私塾。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "羅城私塾");
    set("long", @LONG
一行行的書桌排在無人的私塾裡﹐看來羅城以前的確很富庶﹐連帶讀書的人也比較多﹐不過人去樓空﹐這裡已經荒廢了一段時間了。你看到走廊裡可以通到一條走向地牢的通道﹐但地牢的盡頭除了一道厚厚的大牆外﹐竟什麼都沒有了。你不禁有點失望。
LONG
    );
    set("exits", ([
        "north" : __DIR__"west_street",
        "down" : __DIR__"secret_room",
    ]));
    set("detail/大牆", "走道盡頭的大牆砌得又厚又實﹐敲上去卻有一塊聲音發空﹐細看才發現那是一道暗門﹐門上還掛著一把鎖。");
    set("map/area", "羅城");
    create_door("down", ([ "name" : "暗門", "id" : ({ "down", "暗門", "door" }), "other_side_dir" : "up",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "luocheng_school" ]));
    setup();
    replace_program(ROOM);
}
