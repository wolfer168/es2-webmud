// /d/longan/npc/long_qing.c — 龍安 NPC：龍卿（舊站人物）。龍家小姐；星光指環任務的線索人之一。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_VILLAGER;
#include "/d/sanyan/npc/star_quest.h"

void create()
{
    seteuid(getuid());
    set_name("龍卿", ({ "long qing", "long", "qing" }));
    set_race("human");
    set_class("commoner");
    set_level(20);
    set("gender", "female");
    set("age", 19);
    set("attitude", "peaceful");
    set("long", "龍家的小姐，一張鵝蛋臉白裡透紅，眉眼間帶著幾分龍家人的英氣。頸上掛著一副小巧的金鎖，走動時輕輕作響。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 彎腰聞了聞一朵剛開的花，嘴角露出一絲笑意。" :),
        (: command, "say 爹爹又在大廳生悶氣了，也不知道是誰惹了他。" :),
        (: command, "emote 抬頭望著南面的小閣樓，輕輕嘆了口氣。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/longan/npc/obj/necklace_of_daughter")->wear();
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第八站，台詞照舊站原句。
void relay_say(object who, string msg)
{
    if( is_fighting() ) return;
    sq_try(who, msg, ({ "劉景華" }) + SQ_WORDS, 9, 10, ({
        ({ "act", "一驚﹐忙道﹕你是怎麼知道她來過我這裡的呢﹖", 1 }),
        ({ "act", "說道﹕她的情郎似乎受了甚麼傷﹐她此行是來尋藥的。", 1 }),
        ({ "act", "接著說﹕我不記得她要找甚麼藥了﹐不過方子好像是聶大夫給開的呢。", 0 }),
    }));
}
