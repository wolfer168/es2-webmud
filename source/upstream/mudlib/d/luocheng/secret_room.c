// /d/luocheng/secret_room.c — 羅城：私塾密室。敘述：舊站原文。
// 書櫃裡的【山海經】是雍和任務用的，等龍安做好再放。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "私塾密室");
    set("long", @LONG
一個昏沉的暗室﹐通常這樣的密室都會放些貴重的物品﹐以防比人偷走﹐但你放眼一看﹐你面前這個密室除了書之外就是書了﹐一個個整齊的書櫃排在你面前﹐連半個銅錢都沒有﹐你不禁大失所望。
LONG
    );
    set("exits", ([
        "up" : __DIR__"school",
    ]));
    set("detail/書櫃", "書櫃上的書排得整整齊齊﹐經史子集樣樣都有﹐只是落滿了灰﹐看來好些年沒人翻過了。");
    set("map/area", "羅城");
    set("map/layer", "地下");
    create_door("up", ([ "name" : "暗門", "id" : ({ "up", "暗門", "door" }), "other_side_dir" : "down",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "luocheng_school" ]));
    setup();
    replace_program(ROOM);
}
