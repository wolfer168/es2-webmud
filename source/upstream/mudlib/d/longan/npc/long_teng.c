// /d/longan/npc/long_teng.c — 龍安 NPC：「擎天一杖」龍騰（舊站人物）。龍家家主；龍頭杖法之後另外設計。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("龍騰", ({ "long teng", "long", "teng" }));
    set("nickname", "擎天一杖");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 58);
    set("attitude", "peaceful");
    set("long", "龍家的當家，鬚髮花白，腰桿卻挺得筆直。他站在大廳正中，往那兒一站便像釘在地上一般，兩條手臂粗得像老樹根，是使了一輩子長杖的手。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 撫著武器架正中那一格空位，臉色沉了下來。" :),
        (: command, "say 張家那幾桿槍，老夫還沒放在眼裡。" :),
        (: command, "say 年輕人都愛使刀使劍，誰還肯下苦功練杖？" :),
    }));
    set_power("S");
    setup();
    carry_object("/d/longan/npc/obj/copper_staff")->wield("twohanded staff");
    carry_object("/d/longan/npc/obj/buskins")->wear();
}
