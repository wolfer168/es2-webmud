// /d/pingyang/npc/vanguard.c — 平陽寨動員的人馬：平陽寨先鋒（只在「平陽密函」事件出現）。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽寨先鋒", ({ "pingyang vanguard", "pingyang", "vanguard" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 32);
    set("long", "一個虎背熊腰的大漢，頭戴虎頭鐵盔，雙手掄著一柄開山大斧，是寨裡打頭陣的先鋒。\n");
    set_power("A");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "axe", "twohanded axe" }));
    setup();
    carry_object("/d/pingyang/npc/obj/tiger_helm")->wear();
    carry_object("/d/pingyang/npc/obj/war_coat")->wear();
    carry_object("/d/pingyang/npc/obj/iron_bracers")->wear();
    carry_object("/d/pingyang/npc/obj/mountain_axe")->wield("twohanded axe");
}
