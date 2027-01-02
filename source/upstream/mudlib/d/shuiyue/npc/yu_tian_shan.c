// /d/shuiyue/npc/yu_tian_shan.c — 水月村 NPC：「百步穿楊」余天山（木屋內）。
// 雍和任務（2026-12-30，對話照舊站原句）：進門就問願不願意幫忙，說「願意」後收雍和首與九轉異龍珠
// （先後不拘），兩樣到齊就做一頂獸骨盔（npc/obj/skull_helmet.c）給玩家。
// 進度記在玩家 luocheng_yonghe/yu：1 答應了；yu_head、yu_pearl 交過哪樣。做完清掉，可以再做。

inherit "/custom/legacy_npc/legacy_npc";

#define TICK    2
#include "/d/luocheng/npc/yonghe_quest.h"
#define HANBA "/d/shuiyue/npc/obj/hanba_hairpin"

#define YU_KEY      "luocheng_yonghe/yu"
#define HELMET      "/d/shuiyue/npc/obj/skull_helmet"

void yu_greet(object me);

void init()
{
    ::init();
    if( userp(this_player()) && !this_player()->query(YU_KEY) )
        call_out("yu_greet", 1, this_player());
}

void create()
{
    seteuid(getuid());
    set_name("余天山", ({ "yu tian san", "yu", "tian san", "tian", "san" }));   // ID 照舊站 Wu tean san 的念法改 yu tian san（使用者指示，2026-12-30）
    set("title", "百步穿楊");
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 60);
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("long", "余天山是附近有名的獵戶，一手箭術在山裡無人不曉，人稱「百步穿楊」。他年輕時常為鄉親打造弓箭與各式獵具，如今眉間總帶著愁容，望著牆上的舊獵具發呆，嘴裡嘆著手邊缺了好材料，否則還能替人打造幾件趁手的傢伙。\n");
    set_skill("unarmed", 80);
    set_skill("dodge", 80);
    set_skill("parry", 80);
    set_power("B");
    setup();
}

// ------------------------------------------------------------------
// 雍和任務
// ------------------------------------------------------------------
void yu_greet(object me)
{
    if( !yh_here(me) || me->query(YU_KEY) || objectp(yh_talking) ) return;
    yh_start_lines(me, ({ ({ "act", "嘆道﹕天下將亂﹐惡獸四起﹐不知閣下是否願意幫忙﹖", 0 }) }));
}

void relay_say(object who, string msg)
{
    if( !userp(who) || who->query(YU_KEY) || !yh_has(msg, "願意") || yh_busy(who) ) return;
    who->set(YU_KEY, 1);
    yh_start_lines(who, ({
        ({ "act", "聞言大喜道﹕羅城外有惡獸雍和傷人無數。", 1 }),
        ({ "say", "閣下若是能取其首來﹐可謂是功德無量啊。", 0 }),
    }));
}

// 星光指環（岩心）任務：李璐雯掉下的舊銀髮簪拿給康偉的父親余天山，換旱魃簪（es2tips〈旱魃簪 濁魚珠〉原句）。
// 每次走完任務都可以再換，不限一次（使用者指示，2027-01-02）。
int yu_hairpin(object me, object ob)
{
    if( yh_busy(me) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    call_out("destruct_item", 1, ob);
    yh_start_lines(me, ({
        ({ "act", "驚訝的接過舊銀髮簪﹐說道﹕這 ... 這是我那過世的夫人的遺物啊。", 1 }),
        ({ "act", "聽$n說清了事情的由來﹐哈哈大笑道﹕這個女娃子果然了得﹐我家的娃兒真是有福啊。", 1 }),
        ({ "act", "繼續說道﹕這是我年輕時獵殺怪物﹐從其體內取出的髮簪﹐就送給你吧。", 0 }),
    }));
    call_out("give_hanba", 3 * TICK, me);
    return 1;
}

void give_hanba(object me)
{
    object ob = new(HANBA);

    if( objectp(me) && environment(me) == environment() ) {
        message_vision(CYN "$N交給$n一支旱魃簪。\n" NOR, this_object(), me);
        if( ob->move(me) ) return;
    }
    ob->move(environment());
}

int accept_object(object me, object ob)
{
    string what;

    if( !userp(me) ) return 0;
    if( ob->query("sanyan_hairpin") ) return yu_hairpin(me, ob);
    if( ob->query("yonghe_head") ) what = "head";
    else if( base_name(ob) == "/d/npc/obj/dragon_pearl" ) what = "pearl";
    else return 0;
    if( !me->query(YU_KEY) ) return 0;
    if( yh_busy(me) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    if( me->query(YU_KEY + "_" + what) )
        return notify_fail(name() + "擺擺手道﹕這個閣下已經給過了。\n");
    me->set(YU_KEY + "_" + what, 1);
    call_out("destruct_item", 1, ob);
    if( !me->query(YU_KEY + "_head") || !me->query(YU_KEY + "_pearl") ) {
        if( what == "head" )
            yh_start_lines(me, ({
                ({ "act", "高興的說道﹕閣下真是了得。", 1 }),
                ({ "act", "接著說道﹕龍安鎮外有一黑龍興風作浪﹐還望閣下能取其體內龍珠。", 0 }),
            }));
        else
            yh_start_lines(me, ({ ({ "act", "接過龍珠看了看﹕這珠子我先替閣下收著﹐還差雍和的首級。", 0 }) }));
        return 1;
    }
    yh_start_lines(me, ({
        ({ "act", "笑道﹕若是天下英雄都如閣下一般﹐那必是天下太平啊。", 1 }),
        ({ "act", "接著說道﹕來﹐我用雍和的頭骨和這龍珠做了一頂頭盔﹐就請閣下收下吧。", 0 }),
    }));
    // 頭盔不靠說話節奏給：玩家話沒聽完就走開，頭盔照樣給到他身上。
    call_out("give_helmet", 2 * TICK + 1, me);
    return 1;
}

void destruct_item(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void give_helmet(object me)
{
    object helmet;

    if( !objectp(me) ) return;
    helmet = new(HELMET);
    me->delete(YU_KEY);
    me->delete(YU_KEY + "_head");
    me->delete(YU_KEY + "_pearl");
    if( environment(me) == environment() ) {
        message_vision(CYN "$N交給$n一頂獸骨盔。\n" NOR, this_object(), me);
        if( !helmet->move(me) ) helmet->move(environment());
    } else {
        tell_object(me, CYN "余天山託人捎來一頂獸骨盔。\n" NOR);
        if( !helmet->move(me) ) helmet->move(environment(me));
    }
}
