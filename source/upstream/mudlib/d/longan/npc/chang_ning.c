// /d/longan/npc/chang_ning.c — 龍安 NPC：張寧（舊站人物）。舊站只留下身上的白長袍與珍珠指環；放在張府外院是推測。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("張寧", ({ "chang ning", "chang", "ning" }));
    set_race("human");
    set_class("scholar");
    set_level(30);
    set("gender", "male");
    set("age", 22);
    set("attitude", "peaceful");
    set("long", "一個白袍少年，手裡捧著一卷書，站在外院的槐樹下讀得入神。和張家那些舞槍弄棒的人比起來，他斯文得像是走錯了門。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 翻過一頁書，嘴裡無聲地念著。" :),
        (: command, "say 大哥又在院子裡罵人了 ... 這家裡，安靜不了一天。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/white_cloth")->wear();
    carry_object("/d/npc/obj/pearl_ring")->wear();
}
