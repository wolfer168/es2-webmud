// hua_jisheng.c — 華濟生：武威軍營傷兵營的軍醫，花錢療傷。
// 療傷一次收 2500 聲望；軍人改用軍功代替，扣除 2500 戰場功勳（使用者定案，2026-11-30）。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;

#define FEE 2500

void create()
{
    seteuid(getuid());
    set_name("華濟生", ({ "hua jisheng", "hua", "jisheng" }));
    set("title", "軍醫");
    set_race("human");
    set_class("commoner");
    set_level(25);
    set("gender", "male");
    set("age", 50);
    set("long", "華濟生是武威軍營傷兵營的軍醫，一身藥味，雙手穩得像釘在案上。營中將士傷了病了都往他這兒送，想請他療傷 (ask) 也行。\n");
    set_power("C");
    setup();
    carry_object("/d/npc/obj/hemp_cloth")->wear();
}

int accept_fight() { return 0; }

private int hurt(object who)
{
    string st;

    foreach(st in ({ "gin", "kee", "sen" }))
        if( who->query_stat_effective(st) < who->query_stat_maximum(st)
        ||  who->query_stat(st) < who->query_stat_effective(st) )
            return 1;
    return 0;
}

void accept_inquiry(object who, string key)
{
    string st;
    int soldier;

    if( member_array(key, ({ "療傷", "治傷", "看病", "傷" })) == -1 ) {
        command("say 傷在哪兒？躺下，我給您瞧瞧。");
        return;
    }
    if( !hurt(who) ) {
        command("say 您身上並無大礙，不必抓藥。");
        return;
    }
    soldier = who->query_class() == "soldier";
    if( soldier ) {
        if( who->query_score("military service") < FEE ) {
            command("say 您的功勞還不夠，這帖藥不能白給。");
            return;
        }
        who->gain_score("military service", -FEE);
    } else {
        if( who->query_score("reputation") < FEE ) {
            command("say 您的名聲還不夠，這帖藥不能白給。");
            return;
        }
        who->gain_score("reputation", -FEE);
    }
    command("emote 搭著你的脈，眉頭微微一皺。");
    foreach(st in ({ "gin", "kee", "sen" })) {
        who->set_stat_effective(st, who->query_stat_maximum(st));
        who->set_stat_current(st, who->query_stat_maximum(st));
    }
    tell_object(who, CYN + "華濟生替你推拿、敷藥，不多時，你只覺得傷勢好了許多。\n" NOR);
    if( soldier ) RANK_D->refresh_title(who);
}
