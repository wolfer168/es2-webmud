// /d/luocheng/secret_room.c — 羅城：私塾密室。敘述：舊站原文。
// 雍和任務：search 書櫃 掉出王秀才的【山海經】（obj/shanhai_book.c），每次重置一本（舊站）。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_search", "search");
}

int do_search(string arg)
{
    object me = this_player(), book;

    if( arg != "書櫃" && arg != "bookcase" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒空翻書櫃。\n");
    if( query_temp("book_taken") ) {
        message_vision("$N把書櫃上的書翻了一遍﹐沒找到什麼特別的。\n", me);
        return 1;
    }
    set_temp("book_taken", 1);
    book = new("/d/luocheng/obj/shanhai_book");
    write("你找了找書櫃﹐突然掉下了一本書。\n");   // 舊站原句
    message("vision", me->name() + "在書櫃裡翻找了一陣﹐一本書啪的一聲掉在地上。\n", this_object(), me);
    book->move(this_object());
    return 1;
}

void reset()
{
    ::reset();
    delete_temp("book_taken");
}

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
    set("detail/書櫃", "書櫃上的書排得整整齊齊﹐經史子集樣樣都有﹐只是落滿了灰﹐看來好些年沒人翻過了﹐或許可以搜 (search) 搜看。");
    set("map/area", "羅城");
    set("map/layer", "地下");
    create_door("up", ([ "name" : "暗門", "id" : ({ "up", "暗門", "door" }), "other_side_dir" : "down",
        "status" : DOOR_CLOSED | DOOR_LOCKED, "lock" : "luocheng_school" ]));
    setup();
}
