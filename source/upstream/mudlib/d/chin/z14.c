// /d/chin/z14.c — 古牆（Z14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_enter", "enter");
}

/* enter 破洞：鑽進古牆內（Z12）。 */
int do_enter(string arg)
{
    object me = this_player();

    if( arg != "破洞" ) return notify_fail("你要進去哪裡？\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, "你緊緊地把自己縮起來，奮力地朝洞裡鑽了進去。\n");
    message("vision", me->name() + "縮起身子，朝牆底的破洞裡鑽了進去。\n", this_object(), ({ me }));
    if( !me->move(__DIR__"z12") ) return 1;
    message("vision", me->name() + "從破洞裡鑽了進來。\n", environment(me), ({ me }));
    return 1;
}


void create()
{
    set("short", "古牆");
    set("long", @LONG
這是一面剝落的大泥牆，幾株不起眼的雜草很密集地擠在牆東面的一角。這裡的氣氛有種說不出的沉靜，你感到這面古牆正對著你訴說著青邪宮百年來的滄桑故事……
LONG
    );
    set("detail/古牆", "一面可能是你一生中從未見過的黃土色巨牆，它看起來老到隨時會倒塌的樣子。");
    set("detail/雜草", "你仔細地察看了一下這堆雜草，竟發現雜草堆把牆底的一個人大的破洞遮住了，看來鑽 (enter) 得進去！");
    set("detail/破洞", "牆底一個人大的破洞，被雜草遮得嚴嚴實實，看來鑽 (enter) 得進去。");
    set("exits", ([
        "west" : __DIR__"x14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
