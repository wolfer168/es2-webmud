// /d/xueshan/npc/young_lady.c — 雪山 NPC：素衣女子（Young lady），在雪山山頂。
// 舊站 es2tips〈小屋 雪山 雪嶺〉、es2_pal〈ES2-Quest〉記她在雪山山頂，帶著冷玉寶劍；
// 她稱楊子陵「楊師兄」，算冷梅莊弟子。舊站對話屬星光指環任務（第三站，2027-01-02 隨三煙谷一起做，見檔尾）。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md。

#include <npc.h>

inherit F_FIGHTER;
#include "/d/sanyan/npc/star_quest.h"

void create()
{
    seteuid(getuid());
    set_name("素衣女子", ({ "young lady", "young", "lady" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "female");
    set("age", 22);
    set("long", "一個身穿素白衣裳的年輕女子，腰間懸著一柄白玉長劍，獨自立在山頂的風雪裡，衣袂被吹得獵獵作響，神色卻十分安靜。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 朝東邊的莽林望了一眼，又低頭拂去劍鞘上的積雪。" :),
    }));
    set("custom_faction", "fighter.lunmay");   // 冷梅莊（docs/martial_arts/門派武功對照表.md）
    set_skill("sword", 100);
    set_skill("dodge", 100);
    set_skill("parry", 100);
    set_power("B");
    set("no_slave", 1);   // 星光指環任務人物，茅山通靈之術附不上（CLAUDE.md）
    setup();
    carry_object(__DIR__"obj/jade_sword")->wield();   // 冷玉寶劍
}

// 星光指環（岩心）任務第三站（/d/sanyan/npc/star_quest.h）：舊站原句。
void relay_say(object who, string msg)
{
    if( is_fighting() ) return;
    sq_try(who, msg, ({ "白衣女子" }) + SQ_WORDS, 2, 3, ({
        ({ "act", "聽後連忙說道﹕我最近沒有見過這樣一個女子啊。", 1 }),
        ({ "act", "想了一下說﹕不過﹐楊師兄最近人在五堂鎮。", 1 }),
        ({ "act", "繼續說﹕如果她有此意﹐也許會去找楊師兄也說不定啊。", 0 }),
    }));
}
