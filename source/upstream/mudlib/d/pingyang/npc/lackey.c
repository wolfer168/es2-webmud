// /d/pingyang/npc/lackey.c — 平陽寨動員的人馬：平陽寨嘍囉（只在「平陽密函」事件出現）。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽寨嘍囉", ({ "pingyang lackey", "pingyang", "lackey" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 20);
    set("long", "一個年紀不大的嘍囉，臉上還帶著幾分稚氣，握刀的手卻已經磨出了厚繭。\n");
    set_power("A");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade", "secondhand blade", "twohanded blade" }));
    setup();
    carry_object("/obj/area/obj/cloth")->wear();
    carry_object("/d/pingyang/npc/obj/ring_blade")->wield();
}
