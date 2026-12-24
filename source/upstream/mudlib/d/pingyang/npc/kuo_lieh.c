// /d/pingyang/npc/kuo_lieh.c — 平陽寨二寨主 郭烈（只在「平陽密函」事件出現，65 S）。
// 當年在陣前砍斷帥旗：「這旗不配讓弟兄們替它送命」。
// 斷旗刀是唯一的一把：拿得到就用，拿不到（還在世上被別人拿著）才改帶環首刀（照蔚楓的寫法）。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    object blade;

    seteuid(getuid());
    set_name("郭烈", ({ "kuo lieh", "kuo", "lieh" }));
    set("title", "平陽寨二寨主");
    set_race("human");
    set_class("fighter");
    set_level(65);
    set("gender", "male");
    set("age", 44);
    set("long", "郭烈一身鎖子甲，頭戴虎頭鐵盔，滿臉虯髯，一雙眼睛紅得像要噴出火來。當年他在陣前一刀砍斷了帥旗，只說了一句：「這旗不配讓弟兄們替它送命。」\n");
    set_power("S");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade" }));
    setup();
    carry_object("/d/pingyang/npc/obj/chain_armor")->wear();
    carry_object("/d/pingyang/npc/obj/tiger_helm")->wear();
    carry_object("/d/pingyang/npc/obj/rhino_belt")->wear();
    blade = carry_object("/d/pingyang/npc/obj/duanqi_blade");
    if( !objectp(blade) || environment(blade) != this_object() )
        blade = carry_object("/d/pingyang/npc/obj/ring_blade");
    if( objectp(blade) ) blade->wield("blade");
}
