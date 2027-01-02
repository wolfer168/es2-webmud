// /d/longan/npc/ying_xiao_tian.c — 舊站 NPC：應曉天（Ying xiao tian），在龍安聽湖別院的客房（docs/AREA_LONGAN.md）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。
舊站區域：清單記冷梅莊，但星光指環攻略的走法顯示客房在龍安（2026-12-30 放進龍安聽湖別院的客房）。
星光指環任務的一站，設 no_slave。
*/
inherit "/custom/legacy_npc/legacy_npc";
#include "/d/sanyan/npc/star_quest.h"

void create()
{
    seteuid(getuid());
    set_name("應曉天", ({ "ying xiao tian", "ying", "xiao tian", "xiao", "tian" }));
    set("title", "落花劍");
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 35);
    set("long",
        "一名長相俊逸的青年，這人一襲白衣，手上拿把描金折扇，瞧來甚是瀟灑\n"
        "不凡。但仔細一看，臉色蒼白、腳步浮虛，一副被酒色淘空了身子的模樣，\n"
        "兩顆眼睛逕盯著來往的女人，還掛滿了一臉的淫笑，腰上繫著一把雪白的\n"
        "長劍。\n");
    set("custom_faction", "fighter.fonxan");   // 封山派（docs/martial_arts/門派武功對照表.md）
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set_power("A");
    setup();
    carry_object("/d/longan/npc/obj/sword_of_holy_frost")->wield();   // 凝霜
    carry_object("/d/npc/obj/white_scholar_dress")->wear();   // 白色長衫
    carry_object("/d/npc/obj/red_dust_legs")->wear();   // 風塵腿護
    carry_object("/d/npc/obj/shoulder_armor")->wear();   // 藍鋼肩甲
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第六站（舊站原句），劉景華嘲笑過後回來再問，改口叫你再去問（新寫，取代舊站的鬼打牆）。
void relay_say(object who, string msg)
{
    if( !userp(who) || is_fighting() ) return;
    if( sq_step(who) >= 7 )
        sq_try(who, msg, ({ "劉景華" }) + SQ_WORDS, 7, 8, ({
        ({ "act", "不耐煩的說﹕老子沒那閒工夫﹐是不是他﹐你再去問問不就知道了。", 0 }),
    }));
    else
        sq_try(who, msg, ({ "梅嵐武" }) + SQ_WORDS, 5, 6, ({
        ({ "act", "一聽﹐狂笑不止﹕梅嵐武那種不入流的寒酸三千里算甚麼﹐老子一個金鵬就把他打飛八千里。", 1 }),
        ({ "act", "掃了$n一眼﹐淫笑道﹕老子對哪種小女孩沒興趣﹐我喜歡的是那一種 ... 嘿嘿嘿", 1 }),
        ({ "act", "奸笑道﹕難道﹐你跟她有一腿﹖哈哈哈﹐那老子告訴你﹐她搞不好被劉景華拐走了。", 1 }),
        ({ "act", "冷笑道﹕他才會喜歡那種小孩子。", 0 }),
    }));
}
