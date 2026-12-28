// /d/luocheng/npc/waiter.c — 羅城 NPC：店小二（Waiter，舊站人物），在羅城客棧（d/luocheng/inn.c）。
// 舊站敘述：「店小二卻毫不起勁的站在一傍」。區域文件見 docs/AREA_LUOCHENG.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("店小二", ({ "waiter" }));
    set_race("human");
    set_class("commoner");
    set_level(2);
    set("gender", "male");
    set("age", 19);
    set("long", "一個沒精打采的店小二﹐肩上搭著一條灰撲撲的抹布﹐靠在柱子邊打呵欠。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "yawn" :),
        (: command, "emote 拿抹布在桌上隨手抹了兩下﹐又靠回柱子邊。" :),
        (: command, "say 客官要吃什麼跟掌櫃說﹐小的腿痠。" :),
        (: command, "say 前兩天又有人說在義莊門口看見白影子 ... 小的才不信。" :),
    }));
    set_power("C");
    setup();
}
