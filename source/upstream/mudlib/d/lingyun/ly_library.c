// /d/lingyun/ly_library.c — 靈雲觀：書庫。敘述：舊站原文。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

// 茅山步法：張正弦請幫忙、玩家答應之後（lingyun/organize_ok），organize 書籍 摔一跤學會（舊站原句）。
// 沒答應就整理，只是把書理一理。書庫是安全區（使用者指示，2027-01-02：只有學閃躲的這間）。
int do_organize(string arg)
{
    object me = this_player();

    if( member_array(arg, ({ "書籍", "書架", "書", "books", "book", "bookshelf", "shelf" })) < 0 ) return 0;
    if( me->is_busy() ) return notify_fail("你正忙著別的事。\n");
    me->start_busy(2);
    message_vision("$N賣力的整理著書架上的書籍...\n", me);
    if( !me->query_temp("lingyun/organize_ok") ) return 1;
    me->delete_temp("lingyun/organize_ok");
    call_out("fall", 2, me);
    return 1;
}

void fall(object me)
{
    object zhang;

    if( !objectp(me) || environment(me) != this_object() ) return;
    tell_object(me, "你忽然腳下一個不穩﹐重重摔到在地﹐還滾出一丈多...\n");
    tell_room(this_object(), me->name() + "忽然腳下一個不穩﹐重重摔倒在地﹐還滾出一丈多...\n", me);
    if( objectp(zhang = present("chang zheng xuan", this_object())) ) zhang->after_fall(me);
    else me->set_temp("lingyun/organize_ok", 1);
}

void init()
{
    ::init();
    add_action("do_organize", "organize");
}

void create()
{
    set("short", "書庫");
    set("long", @LONG
一間破舊的書庫﹐裡面整齊的擺放著十幾個大書架﹐可是﹐書架上所擺放的書﹐卻顯得亂七八糟。書庫的東面有一扇小窗戶﹐不知是為甚麼﹐一直緊緊的關著。
LONG
    );
    set("exits", ([
        "west" : "/d/lingyun/ly_terrace",
    ]));
    set("objects", ([
        "/d/lingyun/npc/chang_zheng_xuan" : 1,
    ]));
    set("detail/書架", "十幾個大書架上的書東一疊西一疊﹐經書、符籙、雜記全混在一塊﹐看來得有人好好整理 (organize) 一番。");
    set("detail/書籍", "書架上的書東一疊西一疊﹐經書、符籙、雜記全混在一塊﹐看來得有人好好整理 (organize) 一番。");
    set("no_fight", 1);
    set("map/area", "靈雲觀");
    setup();
}
