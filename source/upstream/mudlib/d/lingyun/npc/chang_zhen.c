// /d/lingyun/npc/chang_zhen.c — 靈雲觀倉庫：靈雲觀道士 張陣（舊站 Zhang zhen；張拼 chang）。
// 舊站趙欽差線：陸四爺託他煉仙丹、缺釀神菇（es2_pal〈Quest--趙欽差--陸四爺 #2〉），之後另做。

#include <npc.h>

inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("張陣", ({ "chang zhen", "chang", "zhen" }));
    set("title", "靈雲觀道士");
    set_race("human");
    set_class("taoist");
    set_level(25);
    set("gender", "male");
    set("age", 38);
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("long", "張陣身材瘦長，一身青布道袍洗得發白，腰間掛著一大串鑰匙，走起路來叮噹作響。倉庫裡的木箱他都親手點過，哪一箱放著甚麼，閉著眼睛也說得出來。\n");
    set("custom_faction", "mao-shan.cloud");
    set_skill("sword", 50);
    set_skill("dodge", 50);
    set_skill("parry", 50);
    set_power("B");
    setup();
    carry_object("/d/npc/obj/green_robe")->wear();
}
