// /d/luocheng/npc/ghost_general.h — 鬼王散殃麾下的四名鬼將共用（赤獄、燐火、引魂、碎魄）。
// 設計見 docs/AREA_LUOCHENG.md「鬼王散殃」（使用者定案，2026-12-28）：
//   - 60 級、S 級、軍人；精／氣／神 1500／2000／1000、根骨 60（2026-12-29）。
//   - 每名鬼將身上一顆鬼丹，是自己吃的恢復藥（共用的 set_recovery(1)），不掉給玩家；
//     吃丹時散出大量陰氣，同房所有玩家定住 2 tick；瀕死、一下子昏倒或斷氣都會先吃（2026-12-29）。
//   - 倒下一名，其他活著的鬼將傷勢全好。
//   - 施展狂擊（berserk）不扣氣，扣精照舊。
//   - 由散殃叫出來（san_yang.c），不會自己出現在地圖上。
// 用法：鬼將檔 #include 這個檔，在 create() 裡呼叫 general_setup()，setup() 之後再呼叫 general_after_setup()。

#include <ansi.h>
#include <npc.h>

#define GENERAL_GIN     1500
#define GENERAL_KEE     2000
#define GENERAL_SEN     1000

static int berserking;
void general_restore();

// 鬼將的名字與房間中的簡短敘述用暗藍色（raw 版本給程式比對用）。
varargs string name(int raw)
{
    string str = ::name(raw);
    return raw ? str : BLU + str + NOR;
}

varargs string short(int raw)
{
    string str = ::short(raw);
    return raw ? str : BLU + str + NOR;
}

void general_setup()
{
    set_race("human");
    set_class("soldier");
    set_level(60);
    set("gender", "male");
    set("age", 35);
    set("attitude", "aggressive");
    set("luocheng_general", 1);
    set("no_slave", 1);
    set_stat_maximum("gin", GENERAL_GIN);
    set_stat_maximum("kee", GENERAL_KEE);
    set_stat_maximum("sen", GENERAL_SEN);
    set("recovery_msg", CYN "\n$N從懷裡摸出一顆黑丹吞下﹐一股陰氣從$N身上湧了出來﹐四下登時冷得像冰窖一樣。\n\n" NOR);
    set_power("S");
    set_attr("con", 60);   // 根骨 60（使用者指示，2026-12-29）；在 setup() 前設，形體上限照根骨 x 5 算成 300
}

void do_berserk()
{
    berserking = 1;
    command("berserk");
    berserking = 0;
}

// 狂擊不扣氣（使用者定案，2026-12-28）；其他扣氣照舊。
varargs int consume_stat(string type, int damage, object who)
{
    if( berserking && type == "kee" ) return 0;
    return ::consume_stat(type, damage, who);
}

void general_after_setup()
{
    set_recovery(1);   // 一顆鬼丹
    foreach( string st, int v in ([ "gin": GENERAL_GIN, "kee": GENERAL_KEE, "sen": GENERAL_SEN ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    // 系統自動加的狂擊會扣氣，換成自己的。
    set("chat_msg_combat", ({ (: do_berserk :) }));
    set("chat_chance_combat", 30);
}

// 吃了鬼丹：陰氣把同房的玩家定住 2 tick。
void yin_burst()
{
    foreach( object ob in all_inventory(environment()) ) {
        if( !userp(ob) || !living(ob) || ob->query("life_form") == "ghost" ) continue;
        tell_object(ob, CYN "你只覺得渾身發冷﹐手腳僵在原地動彈不得。\n" NOR);
        ob->start_busy(2);
    }
}

int general_near_death()
{
    mapping ex = query_exhausted(), de = query_destroyed();

    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( (mapp(ex) && ex[st]) || (mapp(de) && de[st]) ) return 1;
        if( query_stat_maximum(st) > 0 && query_stat(st) * 10 < query_stat_maximum(st) ) return 1;
    }
    return 0;
}

// 吞鬼丹：精氣神補滿、傷害力 +20，陰氣定住同房玩家 2 tick。
// 自己處理，不靠系統的 set_recovery：一下子被打到昏倒、斷氣或爆形體時也吃得到（2026-12-29 修正）。
int general_eat_pill()
{
    if( query_recovery() <= 0 || !environment() ) return 0;
    set_recovery(query_recovery() - 1);
    general_restore();
    add_temp("apply/damage", 20);
    message_vision(query("recovery_msg"), this_object());
    yin_burst();
    return 1;
}

static void heart_beat()
{
    // 吃丹要趕在系統處理昏倒、死亡之前；系統自己的服丹因為丹已經吃掉而不會重複觸發。
    if( living(this_object()) && general_near_death() ) general_eat_pill();
    ::heart_beat();
}

// 一下子被打到昏倒：有丹先吃丹，不倒。
varargs void unconcious(string reason)
{
    if( general_eat_pill() ) return;
    ::unconcious(reason);
}

// 全好：精氣神補滿，清掉耗盡記號。
void general_restore()
{
    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( query_stat_maximum(st) <= 0 ) continue;
        set_stat_effective(st, query_stat_maximum(st));
        set_stat_current(st, query_stat_maximum(st));
    }
    clear_statistic_flags();
}

// 倒下一名，其他活著的鬼將傷勢全好。
void die()
{
    object env = environment();

    if( env ) {
        foreach( object ob in all_inventory(env) ) {
            if( ob == this_object() || !ob->query("luocheng_general") || !living(ob) ) continue;
            message_vision(CYN "$N身上的鬼火猛地一亮﹐傷勢全好了。\n" NOR, ob);
            ob->general_restore();
        }
    }
    ::die();
}
