// /d/longan/dragon_slayer_study.c — 龍安：屠龍居。敘述：舊站原文（japentery〈龍頭杖法〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_study", "study");
    add_action("do_press", "press");
    add_action("do_search", "search");
    add_action("do_pull", "pull");
}

// 舊站解法：看畫、研究畫、按夜叉的眼睛、搜書櫃、拉把手，暗門才開（docs/AREA_LONGAN.md）。
int do_study(string arg)
{
    object me = this_player();

    if( arg != "畫" && arg != "字畫" && arg != "百鬼夜行" && arg != "painting" ) return 0;
    message_vision("$N湊到牆邊﹐對著那幅百鬼夜行看了好半晌。\n", me);
    tell_object(me, "你越看越覺得那隻夜叉不對勁﹐牠的一雙眼睛是另外嵌上去的﹐摸起來微微凸起﹐像是按得下去。\n");
    me->set_temp("longan/study_painting", 1);
    return 1;
}

int do_press(string arg)
{
    object me = this_player();

    if( !arg || (strsrch(arg, "眼") < 0 && arg != "eye" && arg != "eyes") ) return 0;
    if( !me->query_temp("longan/study_painting") ) {
        tell_object(me, "你在畫上亂按了一通﹐什麼事也沒發生。\n");
        return 1;
    }
    message_vision("$N伸手按住畫中夜叉的眼睛﹐只聽得喀的一聲輕響﹐不知是從哪裡傳來的。\n", me);
    me->set_temp("longan/press_eyes", 1);
    return 1;
}

int do_search(string arg)
{
    object me = this_player();

    if( arg != "書櫃" && arg != "bookcase" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒空翻書櫃。\n");
    if( !me->query_temp("longan/press_eyes") ) {
        message_vision("$N把書櫃翻了一遍﹐除了積灰的舊書﹐什麼也沒找到。\n", me);
        return 1;
    }
    message_vision("$N在書櫃裡摸索了一陣﹐手指碰到書櫃背板上一個冰冷的東西。\n", me);
    tell_object(me, "那是一個藏在書後的鐵把手﹐看來可以拉 (pull) 一拉。\n");
    me->set_temp("longan/found_handle", 1);
    return 1;
}

int do_pull(string arg)
{
    object me = this_player();

    if( arg != "把手" && arg != "鐵把手" && arg != "handle" ) return 0;
    if( !me->query_temp("longan/found_handle") ) return notify_fail("這裡沒有什麼好拉的。\n");
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒空。\n");
    me->delete_temp("longan/study_painting");
    me->delete_temp("longan/press_eyes");
    me->delete_temp("longan/found_handle");
    message_vision("$N握住把手一拉﹐書櫃無聲無息地轉開半邊﹐$N閃身鑽了進去﹐書櫃又在身後合上了。\n", me);
    me->move(__DIR__"secret_room");
    message("vision", me->name() + "從一道暗門裡鑽了進來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "屠龍居");
    set("long", @LONG
這裡是張歷的書房﹐不過除了他的兩個兒子以外﹐其他人一律禁止入內。屠龍居裡十分昏暗﹐不過勉強看得出南面有一個大書櫃﹐書櫃前面有一張書桌﹐書房四週的牆壁上掛著一些字畫。
LONG
    );
    set("exits", ([
        "north" : __DIR__"chang_courtyard",
    ]));
    set("detail/畫", "牆上掛著一幅「百鬼夜行」﹐群鬼張牙舞爪﹐其中一隻夜叉畫得格外傳神﹐越看越覺得不對勁﹐不妨仔細研究 (study) 一番。");
    set("detail/字畫", "四壁掛著幾幅字畫﹐最顯眼的是一幅「百鬼夜行」﹐不妨仔細研究 (study) 一番。");
    set("detail/書櫃", "一座頂到屋樑的大書櫃﹐塞滿了槍譜和舊書﹐書背上積了一層薄灰。");
    set("map/area", "龍安鎮");
    setup();
}
