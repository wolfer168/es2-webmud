// /d/pingyang/npc/jen_ching_fei.c — 平陽寨三寨主 任輕飛（舊站名單只有名字，這裡補上；上寨常駐）。
// 當年軍中的斥候頭領，腳程最快；雙刀（柳葉快刀，右手、左手）。不主動攻擊。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：殺死的軍人得到戰場功勳（不主動攻擊，見下方 attitude）
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("任輕飛", ({ "jen ching-fei", "jen", "ching-fei", "ching", "fei", "ching fei" }));
    set("title", "平陽寨三寨主");
    set_race("human");
    set_class("fighter");
    set_level(70);
    set("gender", "male");
    set("age", 36);
    set("attitude", "peaceful");
    set("long", "任輕飛身形精瘦，腰間左右各掛一把窄刀，站在那裡也像隨時要拔腿奔出去。當年他是軍中的斥候頭領，跟著公孫一笑突圍那一夜，一個人背出了三個傷兵。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 倚著旗杆，眯眼望著山下的官道，一句話也不說。" :),
        (: command, "say 山下有什麼動靜，瞞不過我這雙眼睛。" :),
    }));
    set_power("S");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "blade", "secondhand blade" }));
    setup();
    carry_object("/d/pingyang/npc/obj/swallow_leggings")->wear();
    carry_object("/d/pingyang/npc/obj/rhino_belt")->wear();
    carry_object("/d/pingyang/npc/obj/war_coat")->wear();
    carry_object("/d/pingyang/npc/obj/willow_blade")->wield("blade");
    carry_object("/d/pingyang/npc/obj/willow_blade")->wield("secondhand blade");
}
