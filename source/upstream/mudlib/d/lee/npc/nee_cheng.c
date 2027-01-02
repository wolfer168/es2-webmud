// /d/lee/npc/nee_cheng.c
// NEW（李家村復原版新增角色，非原始 ES2 資料，由專案成員指定人設）

#include <npc.h>
inherit F_VILLAGER;
#include "/d/sanyan/npc/star_quest.h"

void create()
{
    set_name("聶晟", ({ "nee cheng", "nee", "cheng" }));
    set_race("human");
    set_level(40);
    set_class("alchemist");
    set("age", 40);
    set("long", @LONG
聶晟是李家村裡惟一不姓李的住民。十多年前，村裡許多的居民曾經得了一種怪病，聶晟
恰巧路過，治好了村民，於是李員外請他留下，成為村裡的大夫。
聶晟身形削瘦，做文人打扮，表情冷漠，似乎不太容易親近。
LONG
    );
    set_power("A");
    set("no_slave", 1);   // 星光指環任務人物，茅山通靈之術附不上（CLAUDE.md）
    setup();
    carry_object("/d/npc/obj/white_dress")->wear();
    carry_object("/d/lee/npc/obj/crystal_ring")->wear();
    carry_object("/obj/area/obj/leather_whip")->wield();
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第九站，兩份舊站紀錄合成一段（最後接〈旱魃簪 濁魚珠〉的「去問問李勇」）。
void relay_say(object who, string msg)
{
    if( is_fighting() ) return;
    sq_try(who, msg, ({ "藥方", "龍卿" }) + SQ_WORDS, 10, 11, ({
        ({ "act", "聽後看了$n幾眼﹐說道﹕這件事其實都是老夫的錯。", 1 }),
        ({ "act", "解釋道﹕那個女娃娃跟水月村的一家獵戶的孩子自幼便是青梅竹馬。", 1 }),
        ({ "act", "說﹕可是吶﹐她父親卻非要把她嫁給一個鄉紳的孩子。", 1 }),
        ({ "act", "繼續說﹕世上的事就是這麼巧﹐那個獵戶的孩子不久前在山中打獵。", 1 }),
        ({ "act", "說﹕被巨鳥飛涎的唾液噴到﹐身中奇毒。", 1 }),
        ({ "act", "嘆道﹕此毒只有岩心才解得了﹐所以那個女娃一急就自己找藥去了 ...", 1 }),
        ({ "act", "無奈的說﹕不瞞您說﹐我也不知她現在身在何處啊。", 1 }),
        ({ "act", "沉思片刻﹐說道﹕我想﹐她可能會去問問李勇吧。", 0 }),
    }));
}
