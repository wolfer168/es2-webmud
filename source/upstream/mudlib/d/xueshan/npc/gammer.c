// /d/xueshan/npc/gammer.c — 雪嶺村 NPC：老太婆（Gammer），在松林。浩雲槍訣的任務人物。
// 舊站 japentery〈浩雲槍訣〉：帶著李家村的西瓜去找她 → 問「你去過李家村﹖」(去過)
//   →「那能不能幫老婆婆個忙﹖」(好) → 交西瓜 →「老太婆一輩子沒求過人﹐今天也不好白吃別人的西瓜﹐是不﹖」(不是)。
// 最後一句（指點去白蛇洞看石壁）舊站沒有紀錄，依使用者指示補上（2027-01-02）。
// 指點過的玩家記 xueshan/haoyun_hint，白蛇洞（/d/xueshan/secret_cave）讀石壁時看這個記號。
// 設計：專案設計頁 snowmt/haoyun/index.html；docs/martial_arts/共通_浩雲槍訣.md（使用者定案，2027-01-02）。
#include <npc.h>

inherit F_VILLAGER;

#define TICK 2
#include "/d/npc/storm_chaser.h"   // 借用一段段說話的共用寫法（sc_start_lines）

#define MELON  "/d/lee/obj/watermelon"
#define HINT   "xueshan/haoyun_hint"      // 指點過（永久）
#define ASK    "xueshan_gammer/ask"       // 這回的對話進度（暫存）：1 問過李家村、2 問過幫忙、3 答應了、4 收了瓜
#define MET    "xueshan_gammer/met"       // 這次進來已經打過招呼

void create()
{
    seteuid(getuid());
    set_name("老太婆", ({ "gammer" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "female");
    set("age", 78);
    set("attitude", "peaceful");
    set("long", "一個滿頭白髮的老太婆，佝僂著身子坐在樹樁上，兩隻眼睛瞇成一條縫，好像睡著了，鼻子卻靈得很。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 縮在樹樁上打了個盹，嘴裡不知咕噥著什麼。" :),
        (: command, "emote 抽了抽鼻子，喃喃說道：這山上什麼都好，就是沒瓜吃。" :),
        (: command, "emote 抬頭望了望山頂那片雲，半晌沒有出聲。" :),
    }));
    // 任務人物：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_skill("unarmed", 30);
    set_skill("dodge", 40);
    set_power("C");
    setup();
}

void init()
{
    object who = this_player();

    ::init();
    if( !userp(who) || who->query_temp(MET) ) return;
    if( who->query(HINT) ) {
        who->set_temp(MET, 1);
        call_out("greet_done", 1, who);
        return;
    }
    if( !present("watermelon", who) ) return;
    who->set_temp(MET, 1);
    call_out("greet", 1, who);
}

void greet_done(object who)
{
    if( !sc_here(who) || sc_busy(who) ) return;
    command("say 白蛇洞去過了沒有﹖");
}

void greet(object who)
{
    if( !sc_here(who) || sc_busy(who) ) return;
    who->set_temp(ASK, 1);
    sc_start_lines(who, ({
        ({ "cyn", "$N抽了抽鼻子﹐朝$n這邊偏過頭來。", 1 }),
        ({ "say", "好香的瓜味兒﹐你去過李家村﹖", 0 }),
    }));
}

void relay_say(object who, string msg)
{
    int ask;

    if( !userp(who) || sc_busy(who) || is_fighting() ) return;
    if( who->query(HINT) ) return;
    ask = who->query_temp(ASK);
    if( ask == 1 && sc_has(msg, "去過") && !sc_has(msg, "沒去過") ) {
        who->set_temp(ASK, 2);
        sc_start_lines(who, ({ ({ "say", "那能不能幫老婆婆個忙﹖", 0 }) }));
        return;
    }
    if( ask == 2 && sc_has(msg, "好") && !sc_has(msg, "不好") ) {
        who->set_temp(ASK, 3);
        sc_start_lines(who, ({ ({ "say", "老婆婆就饞那一口李家村的西瓜﹐你身上那顆給了我吧。", 0 }) }));
        return;
    }
    if( ask == 4 && sc_has(msg, "不是") ) {
        who->set(HINT, 1);
        who->delete_temp(ASK);
        sc_start_lines(who, ({
            ({ "say", "山頂那面石壁後頭有個白蛇洞﹐洞裡壁上刻著些彎彎曲曲的東西。", 1 }),
            ({ "say", "你是使槍的﹐去瞧瞧吧﹐看不看得懂就看你的造化了。", 1 }),
            ({ "cyn", "$N說完便低頭啃起西瓜﹐再也不理人了。", 0 }),
        }));
        return;
    }
    if( ask >= 1 && (sc_has(msg, "去過") || sc_has(msg, "好") || sc_has(msg, "不是")) )
        command("say 老婆婆耳朵不好﹐你說什麼﹖");
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != MELON ) return 0;
    if( sc_busy(who) ) {
        command("say 等等﹐老婆婆這兒還忙著呢。");
        return 0;
    }
    if( who->query(HINT) ) {
        command("say 瓜老婆婆吃過了﹐留著你自個兒解渴吧。");
        return 0;
    }
    if( who->query_temp(ASK) != 3 ) {
        command("say 老婆婆耳朵不好﹐你說什麼﹖");
        return 0;
    }
    who->set_temp(ASK, 4);
    call_out("keep_one", 1, who, ob);
    sc_start_lines(who, ({
        ({ "cyn", "$N捧著西瓜拍了兩下﹐側耳聽了聽聲響﹐笑得滿臉皺紋擠成一團。", 1 }),
        ({ "say", "老太婆一輩子沒求過人﹐今天也不好白吃別人的西瓜﹐是不﹖", 0 }),
    }));
    return 1;
}

/* 一整堆西瓜都給了她的話，她只留一顆，其餘還給玩家。 */
void keep_one(object who, object ob)
{
    if( !objectp(ob) || environment(ob) != this_object() ) return;
    if( ob->query_amount() > 1 ) {
        ob->add_amount(-1);
        if( !objectp(who) || environment(who) != environment() || !ob->move(who) )
            ob->move(environment());
        return;
    }
    destruct(ob);
}
