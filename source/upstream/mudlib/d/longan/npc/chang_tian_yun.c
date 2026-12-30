// /d/longan/npc/chang_tian_yun.c — 龍安 NPC：「落葉槍」張天雲（舊站人物）。張歷的兒子；斷魂槍法任務的線索人。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("張天雲", ({ "chang tian yun", "chang", "tian yun", "tian", "yun" }));
    set("nickname", "落葉槍");
    set_race("human");
    set_class("fighter");
    set_level(38);
    set("gender", "male");
    set("age", 24);
    set("attitude", "peaceful");
    set("long", "張歷的小兒子，一身白色長衫，眉目清秀，和他大哥一點也不像。槍架上的槍他擦得比誰都勤，話卻不多。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拿布細細擦著槍頭，擦完了對著光看了看。" :),
        (: command, "say 我爹 ... 唉，他想要的東西，從來沒有得不到的。" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/longan/npc/obj/steel_short_spear")->wield("pike");
    carry_object("/d/npc/obj/white_scholar_dress")->wear();
}
