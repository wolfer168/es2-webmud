// /d/longan/npc/chao_jun_hao.c — 龍安 NPC：「追風劍豪」趙君豪（舊站人物，妖塔七層主要人物）。冷梅莊弟子，追查麒麟雙劍到塔頂，被張黃封死在上面（年表：失蹤於龍安一帶）。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("趙君豪", ({ "chao jun hao", "chao", "jun hao", "jun", "hao" }));
    set("nickname", "追風劍豪");
    set_race("human");
    set_class("fighter");
    set_level(50);   // 50 級 A 級（使用者指示，2026-12-31）
    set("gender", "male");
    set("age", 34);
    set("attitude", "peaceful");
    set("long", "一個瘦削的劍客，一身天蠶寶衣早已褪去了光澤，兩手各握一柄長劍，一柄劍鍔上盤著麒麟，一柄盤著鳳凰。他困在這石室裡不知多久了，鬍子長得蓋住了半張臉，眼神卻依然銳利。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 用劍尖在石壁上又刻下一道痕，數了數，嘆了口氣。" :),
        (: command, "say 麒麟、鳳凰都到手了 ... 卻困死在這裡，可笑，可笑。" :),
        (: command, "say 林清雲那小子，還在樓下等著我麼？" :),
    }));
    set("custom_faction", "fighter.lunmay");   // 冷梅莊弟子（使用者指示，2026-12-31；docs/martial_arts/門派武功對照表.md）
    set_power("A");
    setup();
    carry_object("/d/longan/npc/obj/pure_dragon_sword")->wield("sword");
    carry_object("/d/longan/npc/obj/pure_phonix_sword")->wield("secondhand sword");
    carry_object("/d/npc/obj/white_dragon_plate")->wear();
    carry_object("/d/longan/npc/obj/snowy_bracers")->wear();
    carry_object("/d/npc/obj/silk_cloth")->wear();
}
