// /d/xueshan/mountainside.c — 雪山：雪山山腰。敘述：舊資料（全文引用）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>
#include <ansi.h>

inherit ROOM;

int do_search(string arg)
{
    object me = this_player();

    if( arg != "道路" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, CYN "你的身影緩緩的消失在雪山的深處。\n" NOR);
    message("vision", me->name() + "的身影緩緩的消失在雪山的深處。\n", this_object(), me);
    if( !me->move(__DIR__"summit") ) return 1;
    message("vision", me->name() + "頂著風雪走了上來。\n", environment(me), me);
    return 1;
}

void init()
{
    ::init();
    add_action("do_search", "search");
}

void create()
{
    set("short", "雪山山腰");
    set("long", @LONG
這裡很明顯是個人跡罕至的地方，呼嘯著的狂風帶著飛舞著的雪片覆蓋了上山的道路。
LONG
    );
    set("exits", ([
        "eastdown" : "/d/xueshan/snow_road",
    ]));
    set("detail/道路", "狂風捲著雪片﹐把上山的道路蓋得嚴嚴實實﹐得仔細找找 (search) 才看得出路在哪裡。");
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
}
