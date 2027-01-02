// /d/chin/npc/white_ghost.c — 青邪封鬼戰事：太蠻馱鬼將（White ghost，舊站七位之一），草原八隻。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-03）：
//   HIW，初始 50 S，會狂擊（berserk）。每倒下一隻，其他活著的太蠻馱都升 5 級、傷害力 +5、精氣神全滿；
//   剩下最後一隻時身上有兩顆鬼丹（照羅城鬼將：瀕死時吞一顆，精氣神補滿、傷害力 +20，陰氣定住同格玩家 2 tick）。
//   戰勳照倒下的順序：第一隻 10、第二隻 20……第八隻 80。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

static int pills;

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIW, 10, "drain", "white");
    set_name("太蠻馱鬼將", ({ "white ghost", "ghost" }));
    general_setup(50, "soldier");
    set("chin_war_white", 1);
    set("long", "通體雪白的巨漢鬼﹐比常人高出兩個頭﹐每走一步地面都跟著一沉﹐雪銀色的大斧拖在身後。\n");
    set("recovery_msg", CYN "\n$N從懷裡摸出一顆黑丹吞下﹐一股陰氣從$N身上湧了出來﹐四下登時冷得像冰窖一樣。\n\n" NOR);
    setup();
    carry_object("/d/chin/npc/obj/ghost_axe")->wield("twohanded axe");
    carry_object("/d/chin/npc/obj/iron_torso")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { message_vision(CYN "$N把萬夫巨斧往地上一拄﹐整片草原都跟著晃了一晃。\n" NOR, this_object()); }

void war_special() { command("berserk"); }

// 戰勳：照倒下的順序（戰事程式已把這一隻算進去）。
int war_merit() { return 10 * CHIN_WAR_D->query_white_down(); }

// 同伴倒下：升 5 級、技能跟著升、傷害力 +5、全滿；last 為 1 時是最後一隻，再給兩顆鬼丹。
void white_rage(int last)
{
    int lv = query_level(), nlv = lv + 5;
    mapping sk = query_skills();

    if( mapp(sk) )
        foreach( string s, int v in sk ) {
            int nv = v * nlv / lv;
            if( nv > 200 ) nv = 200;
            set_skill(s, nv);
        }
    set_level(nlv);
    add_temp("apply/damage", 5);
    general_restore();
    if( environment() )
        tell_room(environment(), CYN + name() + CYN "聽見遠處同伴的慘叫﹐雙眼一紅﹐身上的傷口竟一下子合了起來。\n" NOR);
    if( last ) pills = 2;
}

private int near_death()
{
    foreach( string st in ({ "gin", "kee", "sen", "HP" }) )
        if( query_stat_maximum(st) > 0 && query_stat(st) * 10 < query_stat_maximum(st) ) return 1;
    return 0;
}

// 吞鬼丹：精氣神補滿、傷害力 +20，陰氣把同格玩家定住 2 tick。
int eat_pill()
{
    if( pills <= 0 || !environment() ) return 0;
    pills--;
    general_restore();
    add_temp("apply/damage", 20);
    message_vision(query("recovery_msg"), this_object());
    foreach( object u in room_users() ) {
        tell_object(u, CYN "你只覺得渾身發冷﹐手腳僵在原地動彈不得。\n" NOR);
        u->start_busy(2);
    }
    return 1;
}

void war_passive()
{
    if( pills > 0 && near_death() ) eat_pill();
}

varargs void unconcious(string reason)
{
    if( eat_pill() ) return;
    ::unconcious(reason);
}
