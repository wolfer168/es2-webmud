// /d/longan/npc/liu_jing_hua.c — 龍安 NPC：劉景華（舊站人物）。鎮上的地痞，覬覦龍卿；龍頭杖法與星光指環任務的線索人。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;
#include "/d/sanyan/npc/star_quest.h"

#define TICK    2
#define LOCK    "/d/longan/npc/obj/necklace_of_daughter"
#include "/d/longan/npc/arts_quest.h"

void create()
{
    seteuid(getuid());
    set_name("劉景華", ({ "liu jing hua", "liu", "jing hua", "jing", "hua" }));
    set_race("human");
    set_class("thief");
    set_level(30);
    set("gender", "male");
    set("age", 33);
    set("attitude", "peaceful");
    set("long", "一個歪戴帽子的漢子，敞著衣襟，露出一片黑毛胸膛。他翹著腿坐在破桌子上，嘴裡叼著一根草，看人的眼神又賊又滑。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 把腳翹到桌上，哼起了不成調的小曲。" :),
        (: command, "say 龍家那小妞，嘖嘖 ... 可惜有個老不死的看著。" :),
        (: command, "emote 嘿嘿地乾笑了兩聲，也不知道想到了什麼。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/cruel_dagger")->wield("dagger");
}

// ------------------------------------------------------------------
// 龍頭杖法（舊站）：拿龍卿的龍兒鎖給他，他透露斷魂槍藏在屠龍居密室。
// 設計見 docs/martial_arts/龍安_三套武功.md。
// ------------------------------------------------------------------
int accept_object(object who, object ob)
{
    if( !userp(who) || base_name(ob) != LOCK ) return 0;
    if( aq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    call_out("take_lock", 1, ob);
    aq_start_lines(who, ({
        ({ "say", "呵呵﹐原來兄弟也 ...", 1 }),
        ({ "act", "笑道﹕等老子把那小妞弄到手﹐少不了兄弟你的好處﹗", 1 }),
        ({ "emote", "臉上露出邪惡的笑容﹐不知道哪裡想歪了。", 1 }),
        ({ "say", "告訴你個秘密吧﹐斷魂槍嘛﹐就在屠龍居密室﹐不過 ...", 1 }),
        ({ "emote", "「嘿嘿嘿 ...」地奸笑了幾聲。", 0 }),
    }));
    return 1;
}

void take_lock(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第七站（舊站原句）：第一次只嘲笑，回去問過應曉天再來才說實話。
void relay_say(object who, string msg)
{
    if( !userp(who) || is_fighting() || aq_busy(who) ) return;
    if( sq_step(who) >= 8 )
        sq_try(who, msg, ({ "應曉天" }) + SQ_WORDS, 8, 9, ({
        ({ "act", "聽後「哼」了一聲﹐說﹕算她命好﹐老子還沒得手。", 1 }),
        ({ "act", "自言自語的說﹕等哪天龍騰那個老不死的不在的時候 ... 老子就來個一石二鳥﹐嘿嘿 ...", 0 }),
    }));
    else
        sq_try(who, msg, ({ "應曉天" }) + SQ_WORDS, 6, 7, ({
        ({ "act", "一聽就笑翻在地上﹐上氣不接下氣的說﹕那個傢伙的話你也聽﹐你是沒有腦袋呀還是忘記帶來了﹖", 1 }),
        ({ "act", "奸笑道﹕我猜﹐真像只有一個﹐就是他幹的。", 0 }),
    }));
}
