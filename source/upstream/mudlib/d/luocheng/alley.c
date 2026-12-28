// /d/luocheng/alley.c — 羅城：後街窄巷。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_search", "search");
}

// 小溝裡撈得到私塾暗門的鑰匙；每次重置只有一把。
int do_search(string arg)
{
    object me = this_player(), key;

    if( arg != "小溝" && arg != "ditch" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒空翻小溝。\n");
    if( query_temp("key_taken") ) {
        message_vision("$N捏著鼻子在小溝裡撈了半天﹐除了爛泥什麼也沒撈到。\n", me);
        return 1;
    }
    set_temp("key_taken", 1);
    key = new(__DIR__"obj/school_key");
    message_vision("$N捏著鼻子在小溝裡撈了半天﹐摸出一把沾滿爛泥的銅鑰匙。\n", me);
    if( !key->move(me) ) key->move(this_object());
    return 1;
}

void reset()
{
    ::reset();
    delete_temp("key_taken");
}

void create()
{
    set("short", "後街窄巷");
    set("long", @LONG
窄巷裡蚊蠅亂飛﹐一走進來就傳來陣陣惡臭﹐定眼一看﹐原來有人在小溝裡大小便。你差點沒吐出來。
LONG
    );
    set("exits", ([
        "north" : __DIR__"south_street",
    ]));
    set("detail/小溝", "小溝裡積滿了爛泥和腐葉﹐隱約有什麼東西卡在泥裡﹐忍著臭伸手搜 (search) 一搜或許撈得出來。");
    set("map/area", "羅城");
    setup();
}
