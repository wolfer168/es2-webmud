// /d/chin/npc/spine_ghost.c — 青邪封鬼戰事：囓枯脊鬼將（Spine ghost，新補五位之一）。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）：
//   HIK，60 S，戰勳 200。骨鞭打中時：
//   定人：15% 纏住對方，停頓 2 tick；同一個人被纏過後 5 tick 內不會再被纏。
//   持續扣血：之後 5 tick 每 tick 扣氣（上限的 2%）；再被打中只重新計時，不疊加。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

#define BIND_CHANCE     15
#define BIND_TICKS      2
#define BIND_IMMUNE     5
#define BLEED_TICKS     5

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIK, 200, "exert", "spine");
    set_name("囓枯脊鬼將", ({ "spine ghost", "ghost" }));
    general_setup(60);
    set("long", "一具只剩骨架的鬼將﹐背脊一節節外露﹐手上那條骨鞭一甩﹐骨節喀喀作響﹐像有東西在啃骨頭。\n");
    setup();
    carry_object("/d/chin/npc/obj/gnawbone_whip")->wield("whip");
    carry_object("/d/chin/npc/obj/bone_plate")->wear();
    war_map_art();
    war_ghost_after_setup();
}

void war_arrive() { message_vision(CYN "$N背上的骨節喀喀作響﹐像有東西在裡頭啃。\n" NOR, this_object()); }

// 傷口潰爛：對方身上記一個號碼，每 tick 扣一次，共五次；再被打中就換新號碼重新計時（舊的計時看號碼不對就停），不疊加。
static int bleed_no;

void bleed(object who, int no, int left)
{
    int max;

    if( !objectp(who) || !living(who) || who->query_temp("chin_war/bleed") != no ) return;
    max = who->query_stat_maximum("kee");
    tell_object(who, HIK "你傷口裡的骨刺又往肉裡鑽了一分﹐血流不止。\n" NOR);
    who->consume_stat("kee", max / 50 > 0 ? max / 50 : 1);
    if( left > 1 ) call_out("bleed", WAR_TICK, who, no, left - 1);
    else who->delete_temp("chin_war/bleed");
}

void war_after_strike(object who, object weapon, mapping m, int damage)
{
    if( damage <= 0 || !objectp(who) || !living(who) ) return;
    // 持續扣血：重新計時，不疊加（舊的計時看到次數對不上就自己停）。
    who->set_temp("chin_war/bleed", ++bleed_no);
    call_out("bleed", WAR_TICK, who, bleed_no, BLEED_TICKS);
    // 定人
    if( random(100) < BIND_CHANCE && time() >= who->query_temp("chin_war/bind_free") && !who->is_busy() ) {
        message_vision(HIK "$N骨鞭一抖﹐一節節脊骨纏上了$n的腿﹐$n一時竟掙脫不開！\n" NOR, this_object(), who);
        who->start_busy(BIND_TICKS);
        who->set_temp("chin_war/bind_free", time() + (BIND_TICKS + BIND_IMMUNE) * WAR_TICK);
    }
}
