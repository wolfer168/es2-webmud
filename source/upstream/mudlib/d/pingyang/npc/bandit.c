// /d/pingyang/npc/bandit.c — 平陽山 NPC：平陽山土匪。舊站名單，守寨門、前寨與演武場。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽山土匪", ({ "pingyang bandit", "pingyang", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 30);
    set("long", "一個身材粗壯的土匪，肩上扛著一把古銅色的大刀，站姿卻挺得筆直，倒像是當過兵的人。\n");
    set_power("B");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade", "secondhand blade", "twohanded blade" }));
    setup();
    carry_object("/custom/weapon/blade/copper_blade")->wield();
    carry_object("/d/snowkeep/npc/obj/bamboo_legs")->wear();
    carry_object("/obj/area/obj/cloth")->wear();
}
