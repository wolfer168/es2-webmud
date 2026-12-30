// /d/longan/npc/chang_li.c — 龍安 NPC：「五鬼槍」張歷（舊站人物）。張家家主；斷魂槍法之後另外設計。屠龍居是他的書房。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("張歷", ({ "chang li", "chang", "li" }));
    set("nickname", "五鬼槍");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 56);
    set("attitude", "peaceful");
    set("long", "張家的當家，一身黑醬色的馬褂，臉孔瘦削，兩頰深陷，一雙眼睛卻精光四射。說話不急不徐，手指卻總在桌沿上敲著，像在數什麼。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 端起茶碗吹了吹，眼角餘光掃過廳門外。" :),
        (: command, "say 龍家的杖再硬，也硬不過老夫的槍。" :),
        (: command, "say 屠龍居沒有老夫的話，誰也不許進去。" :),
    }));
    set_power("S");
    setup();
    carry_object("/d/longan/npc/obj/steel_short_spear")->wield("pike");
    carry_object("/d/npc/obj/black_mandarin_jacket")->wear();
}
