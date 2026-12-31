// /d/longan/npc/lin_qing_yun.c — 龍安 NPC：林清雲（舊站人物，妖塔五層主要人物）。劍皇軒轅劍月的師弟，為了九天玄石離開師門，卡在五層等著跟趙君豪決戰；趙欽差任務之後另外做。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("林清雲", ({ "lin qing yun", "lin", "qing yun", "qing", "yun" }));
    set_race("human");
    set_class("fighter");
    set_level(50);   // 50 級 A 級（使用者指示，2026-12-31）
    set("gender", "male");
    set("age", 36);
    set("attitude", "peaceful");
    set("long", "一個白袍劍客，面容清俊，兩鬢卻已有了霜色。他盤膝坐在銅鏡前，劍橫在膝上，一動也不動，只有眼睛偶爾往樓上瞟一眼。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 望著蒙了一層血霧的銅鏡，久久不語。" :),
        (: command, "say 九天玄石就在樓上 ... 可惜，我上不去。" :),
        (: command, "say 趙大俠，你我總有一戰。" :),
    }));
    set("custom_faction", "fighter.snow");   // 雪吟莊弟子（使用者指示，2026-12-31；docs/martial_arts/門派武功對照表.md）
    set_power("A");
    setup();
    carry_object("/d/npc/obj/hundreds_poison_sword")->wield("sword");
    carry_object("/d/npc/obj/white_cloth")->wear();
    carry_object("/d/npc/obj/pearl_ring")->wear();
}
