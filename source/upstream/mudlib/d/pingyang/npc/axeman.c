// /d/pingyang/npc/axeman.c — 平陽寨動員的人馬：平陽寨刀斧手（只在「平陽密函」事件出現）。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽寨刀斧手", ({ "pingyang axeman", "pingyang", "axeman" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 28);
    set("long", "一個身穿戰襖的刀斧手，腰板挺得筆直，手中的環首刀刀尖微微下垂，一看便知是在軍中操練過的。\n");
    set_power("A");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade", "secondhand blade", "twohanded blade" }));
    setup();
    carry_object("/d/pingyang/npc/obj/war_coat")->wear();
    carry_object("/d/pingyang/npc/obj/ring_blade")->wield();
}
