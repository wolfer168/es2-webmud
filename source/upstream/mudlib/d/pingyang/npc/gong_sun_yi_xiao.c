// /d/pingyang/npc/gong_sun_yi_xiao.c — 平陽寨寨主 公孫一笑（舊站人物，內府）。
// 舊站遺物：金龍杖、冥龍甲、精鋼戰靴、【杞庸兵書】。不主動攻擊。
// 軍人：狂擊亂鬥（系統自動）、重擊術、強力格擋。
// 密函交給他走甲線（寨中突圍），見 /daemon/misc/pingyang_war_d.c 與 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：殺死的軍人得到戰場功勳（寨主不主動攻擊，見下方 attitude）
#include "/d/pingyang/war_npc.h"

void create()
{
    int sk;

    seteuid(getuid());
    set_name("公孫一笑", ({ "gong-sun yi xiao", "gong-sun yi", "yi xiao", "gong-sun", "gong", "sun", "yi", "xiao" }));
    set("title", "平陽寨寨主");
    set_race("human");
    set_class("soldier");
    set_level(80);
    set("gender", "male");
    set("age", 47);
    set("attitude", "peaceful");
    set("long", "公孫一笑自幼參軍，當年在陣前被主帥出賣，若不是「千杯不倒」李金水出手相救，險些成了亂葬崗上的孤魂。他把各地的游民、災民聚在一起，建了平陽寨。如今兩鬢已見風霜，笑起來眼角的紋路很深，眼底卻沒有半分笑意。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 用指尖輕輕敲著桌上的兵書，目光落在燭火上，久久不動。" :),
        (: command, "say 寨裡的弟兄跟著我，吃的是刀口上的飯，我不能讓他們白死。" :),
    }));
    set_power("S");
    PINGYANG_WAR_BOOST;
    // 軍人的本事（使用者指示，2026-12-22）：狂擊亂鬥由系統依職業與等級自動給，戰鬥中會施展；
    // 另配軍人的重擊術與強力格擋，等級照主修算法（人物等級 ×3，最高 200；事件中提升後照提升的等級算）。
    sk = query_level() * 3;
    if( sk > 200 ) sk = 200;
    set_skill("powerblow", sk);
    set_learn("powerblow", 1);
    set_skill("heavy_parry", sk);
    set_learn("heavy_parry", 1);
    setup();
    carry_object("/custom/armor/armor/hell_dragon_armor")->wear();
    carry_object("/d/npc/obj/steel_boots")->wear();
    carry_object("/custom/zhenwu/npc/obj/qiyong_military_manual");
    carry_object("/custom/weapon/staff/golden_dragon_cane")->wield("twohanded staff");
}

int accept_object(object who, object ob)
{
    return PINGYANG_WAR_D->letter_given(this_object(), who, ob);
}
