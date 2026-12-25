// /d/wele/npc/stele_keeper.c — 白象寺 NPC：守碑老僧（新做，使用者確認人物名單，2026-12-24）。
// 碑廊的守碑老僧；ask keeper about 晦觀、莫悲 講兩位前輩的事（任務伏筆）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("守碑老僧", ({ "stele keeper", "stele", "keeper" }));
    set_race("human");
    set_class("monk");
    set_level(25);
    set("gender", "male");
    set("age", 70);
    set("attitude", "peaceful");
    set("long", "一個鬚眉皆白的老僧，手裡拿著一塊布，一方碑一方碑地拂拭過去，動作慢得出奇，卻一絲不苟。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拿布輕輕拂去碑上的灰塵。" :),
        (: command, "say 前輩高僧的事蹟﹐都刻在這些碑上了﹐施主不妨看看碑文。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}

void accept_inquiry(object me, string key)
{
    if( strsrch(key, "晦觀") != -1 || strsrch(key, "野人") != -1 )
        command("say 晦觀師祖當年隻身上陵山﹐把為禍山民的野人制服了﹐卻沒傷牠性命﹐只教牠從此不再下山。");
    else if( strsrch(key, "莫悲") != -1 || strsrch(key, "雷獸") != -1 )
        command("say 莫悲師祖在兆隱縣外的密林裡遇見雷獸﹐只把牠封在林中﹐師祖常說﹐降得住就好﹐何必殺生。");
    else if( strsrch(key, "碑") != -1 )
        command("say 碑上刻的是歷代方丈的事蹟﹐晦觀師祖與莫悲師祖那兩方﹐最值得一看。");
    else command("say 阿彌陀佛﹐老衲只管這些碑﹐別的事知道得不多。");
}
