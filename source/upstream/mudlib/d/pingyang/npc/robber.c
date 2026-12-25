// /d/pingyang/npc/robber.c — 平陽山 NPC：平陽山盜匪。舊站名單，平常在山腳與暗哨。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽山盜匪", ({ "pingyang robber", "pingyang", "robber" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 26);
    set("long", "一個在平陽山腳下放哨的盜匪，衣衫破舊，眼神卻警醒得很，一有風吹草動便往山上報信。\n");
    set_power("B");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade", "secondhand blade", "twohanded blade" }));
    setup();
    carry_object("/obj/area/obj/blade")->wield();
    carry_object("/obj/area/obj/cloth")->wear();
}
