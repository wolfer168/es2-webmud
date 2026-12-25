// /d/pingyang/npc/fierce_bandit.c — 平陽山 NPC：平陽山悍匪。舊站名稱（Strong bandit），在中寨與石洞。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽山悍匪", ({ "strong bandit", "strong", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 34);
    set("long", "一個滿臉風霜的悍匪，臉上一道舊刀疤從眉角拉到嘴邊，握刀的手穩得出奇，看人的時候眼皮也不眨一下。\n");
    set_power("A");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade", "secondhand blade", "twohanded blade" }));
    setup();
    carry_object("/obj/area/obj/curved_blade")->wield();
    carry_object("/d/npc/obj/leather_armor")->wear();
}
