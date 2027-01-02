// /d/chin/npc/ghost_four.c — 青邪封鬼戰事：狡黑鬼將肆法（Ghost four，舊站七位之一）。HIK，60 S，戰勳 200；自己的槍法（鬼將武學）＋天師火咒。
// 「肆法」的肆是放肆的肆，有操控法術、凌駕其上的意思（使用者說明，2027-01-02），不是排行第四。
// 設計見 docs/AREA_CHIN_WAR.md（名字、顏色、打法、戰勳、魂魄使用者定案，2027-01-02、2027-01-03）。
// 共用規則（出生、遊走、找對手、戰勳、魂魄）見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIK, 200, "exert", "four");
    set_name("狡黑鬼將肆法", ({ "ghost four", "four" }));
    general_setup(60, "taoist");
    set("long", "一身焦黑的瘦長鬼影﹐眼珠子滴溜溜轉個不停﹐槍尖的慘綠光芒總是先他一步探過來。\n");
    set_skill("taoism-fire", 180);
    set_skill("spells", 180);
    map_skill("spells", "taoism-fire");
    setup();
    carry_object("/d/chin/npc/obj/ghost_pike")->wield("twohanded pike");
    carry_object("/d/chin/npc/obj/firewu_cloth")->wear();
    carry_object("/d/chin/npc/obj/iron_torso")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { command("say 嘿嘿 ... 人這麼多﹐一個一個來﹐急什麼。"); }

// 火咒：天師火咒四道隨機施一道。
void war_special() { command("cast " + (1 + random(4))); }
