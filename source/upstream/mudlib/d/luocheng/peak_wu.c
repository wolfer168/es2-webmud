// /d/luocheng/peak_wu.c — 羅城（六甲山）：甲午峰。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_jump", "jump");
}

int do_jump(string arg)
{
    object me = this_player();

    if( arg != "松樹" && arg != "tree" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒空躍上松樹。\n");
    message_vision("$N提一口氣﹐縱身躍上那棵大松樹﹐借著枝幹一彈﹐翻上了旁邊的甲寅峰。\n", me);
    me->move(__DIR__"peak_yin");
    message("vision", me->name() + "從甲午峰的松樹上翻了過來。\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "甲午峰");
    set("long", @LONG
這裡是六甲山中的甲午峰。據說當年六丁六甲奉天帝之命﹐前來這裡為羅城起山做險﹐以阻外族的入侵。但是六甲卻各不相讓﹐每人都想把對方壓到﹐最後甲申、甲辰、甲午都是平手收場﹐所以三個山峰都一樣高。這個山峰雖然沒甲申峰式險峻﹐但風景秀麗﹐論靈氣而言卻是六峰之冠。山峰之上有很多松樹﹐從山縫中長出來﹐而峰身又長滿青苔﹐相信這將是六峰中最美的一個。
LONG
    );
    set("exits", ([
        "eastdown" : __DIR__"peak_shen",
    ]));
    set("detail/松樹", "峰上的松樹從石縫裡斜斜長出來﹐有一棵特別大的樹﹐看來以你的輕功可以躍 (jump) 上去。");
    set("map/area", "六甲山");
    setup();
}
