// /d/xueshan/summit.c — 雪山：雪山山頂。敘述：舊資料（全文引用）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>
#include <ansi.h>

inherit ROOM;

int do_push(string arg)
{
    object me = this_player();

    if( arg != "石壁" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, CYN "你氣運丹田, 雙手用力拍向石壁, 結果一跤跌了進去.\n" NOR);
    message("vision", me->name() + "雙手用力拍向石壁﹐一跤跌了進去。\n", this_object(), me);
    if( !me->move(__DIR__"secret_cave") ) return 1;
    message("vision", me->name() + "從石壁那頭跌了進來。\n", environment(me), me);
    return 1;
}

void init()
{
    ::init();
    add_action("do_push", "push");
}

void create()
{
    set("short", "雪山山頂");
    set("long", @LONG
站在山頂上向下望去，大有“一覽眾山小”的感覺。這裡異常的平靜，只有片片雪花在空中飛舞，擊打著石壁。向東邊望去，一片大莽林在霧氣中若隱若現。透過層層迷霧，你似乎可以看到雪亭鎮。
LONG
    );
    set("exits", ([
        "eastdown" : "/d/xueshan/mountainside",
    ]));
    set("objects", ([
        __DIR__"npc/young_lady" : 1,
    ]));
    set("detail/石壁", "你輕輕的敲了石壁一下, 發現裡面竟然是空的!! 也許用力推 (push) 得開。");
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
}
