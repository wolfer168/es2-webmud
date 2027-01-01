// /d/xueshan/npc/hsiao_li_ying.c — 舊站 NPC：妖妃 肖麗穎（Xiao li ying）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。
放在雪嶺村雪山客棧，和姐姐李影蕭同住（使用者定案，2027-01-01；docs/AREA_XUESHAN.md）。
追風劍任務：對話照舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉全文（對話裡的指令不寫）：
  say 姐姐 → say 李影蕭 → say 美 → say 是 → 給她霹靂雷火彈 → 她說出埋在雪山古松下的寶貝
  （storm_chaser/stage 1，見 /d/npc/storm_chaser.h）。舊站沒記 say 姐姐 的回話，那一句是新寫的。
*/
inherit "/custom/legacy_npc/legacy_npc";

#define TICK 2
#include "/d/npc/storm_chaser.h"

#define ASK "storm_chaser/ask"   // 問到第幾句（暫存，下線就重問）

void create()
{
    seteuid(getuid());
    set_name("肖麗穎", ({ "hsiao li ying", "hsiao", "li ying", "li", "ying" }));
    set("nickname", "妖妃");
    set_race("human");
    set_class("alchemist");
    set_level(25);
    set("gender", "female");
    set("age", 25);
    set("long",
        "你面前的這位女子真可謂是國色天香﹐讓人望其貌而不知色﹐聞其聲而\n"
        "不知音。這般美貌的女子天朝境內可是難得一見﹐你既然看過了﹐就該\n"
        "知足了。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: message_vision, "$N柔聲自語﹕" HIG "對手應該很弱才對啊。" NOR "\n", this_object() :),
    }));
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("A");
    setup();
    carry_object("/d/xueshan/npc/obj/cloudy_silk_cloth")->wear();       // 雲羅絲衣
    carry_object("/d/xueshan/npc/obj/whip_of_evil_beauties")->wield();  // 六靈妖姬鞭
}

void relay_say(object who, string msg)
{
    int ask;

    if( !userp(who) || sc_busy(who) || is_fighting() ) return;
    if( sc_stage(who) >= 1 ) {
        if( sc_stage(who) == 1 && sc_has(msg, "寶貝") )
            sc_start_lines(who, ({ ({ "act", "不滿地說﹕怎麼啦？還不快去挖啊！", 0 }) }));
        return;
    }
    ask = who->query_temp(ASK);
    if( sc_has(msg, "李影蕭") ) {
        if( ask < 1 ) return;
        who->set_temp(ASK, 2);
        sc_start_lines(who, ({ ({ "act", "說道﹕哎？你還真見過我姐姐呀？那你覺得她美不美呀？", 0 }) }));
        return;
    }
    if( sc_has(msg, "姐姐") ) {
        if( ask < 1 ) who->set_temp(ASK, 1);
        sc_start_lines(who, ({ ({ "act", "眨了眨眼睛說道﹕你認得我姐姐？那你說說，她叫什麼名字？", 0 }) }));
        return;
    }
    if( ask == 2 && sc_has(msg, "美") && !sc_has(msg, "不美") ) {
        who->set_temp(ASK, 3);
        sc_start_lines(who, ({
            ({ "act", "嘆了口氣說道﹕就是嘛，我姐姐那麼漂亮梅嵐武居然還想著那母老虎！", 1 }),
            ({ "act", "繼續說道﹕我跟姐姐來這裡是練功夫來的，早晚要教訓一下那對狗男女。", 1 }),
            ({ "act", "有些不安的說道﹕可是這些時日下來，武功並沒有進展呀 ...", 1 }),
            ({ "act", "問$n道﹕你覺得我們姐妹倆是不是得用暗器才行呀？", 0 }),
        }));
        return;
    }
    if( ask == 3 && sc_has(msg, "是") && !sc_has(msg, "不是") ) {
        who->set_temp(ASK, 4);
        who->set("storm_chaser/asked", 1);
        sc_start_lines(who, ({
            ({ "act", "聽後有些猶豫的說道﹕天下暗器雖多，可是都不好駕馭 ...", 1 }),
            ({ "act", "好像忽然想到了一些事，說道﹕唯獨霹靂雷火彈，不用練就能用。", 1 }),
            ({ "act", "得意的笑道﹕到時候燒死這對害我姐姐傷心的狗男女 ...", 1 }),
            ({ "act", "對$n說道﹕你去幫我找一枚來吧～求求你啦～", 0 }),
        }));
    }
}

int accept_object(object who, object ob)
{
    if( !ob->query("lightning_bomb") ) return 0;
    if( sc_busy(who) ) return 0;
    if( !who->query("storm_chaser/asked") || sc_stage(who) >= 1 ) {
        command("say 這東西我用不上，你自己留著吧。");
        return 0;
    }
    sc_set_stage(who, 1);
    call_out("drop_item", 1, ob);
    sc_start_lines(who, ({
        ({ "act", "高興的說道﹕真是太謝謝你啦！", 1 }),
        ({ "act", "仔細端詳了$n一陣，說道﹕嗯，本來我是想以身相許報答你的 ...", 1 }),
        ({ "act", "無奈的說道﹕可是你長得太不符合我的審美觀啦！", 1 }),
        ({ "act", "眨了眨眼睛，說道﹕所以作為報答，我就把我埋在雪山古松下的寶貝送給你吧。", 3 }),
        ({ "act", "看$n還站在這裡，不滿的說﹕怎麼啦？還不快去挖啊！", 0 }),
    }));
    return 1;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}
