// /d/chin/npc/kuei_chieh.c — 青邪封鬼戰事：鬼王「顝蛪」（Kuei-chieh）。
// 舊站只在鬼王噬魂的敘述裡提過他（十二鬼將之主，後來被封）；其餘都是新補，設計見 docs/AREA_CHIN_WAR.md
// （使用者同意，2027-01-02、2027-01-03）：
//   十二鬼將全部倒下後，在青邪宮宮前（n40）現身，固定不動。75 S，精氣神 3000／5000／1500，戰勳 1500，死後不留魂魄。
//   八道封鎖：身上縛著八條鎖鏈，每一條讓他受到的傷害少一成（一開始只吃兩成）；每 6 tick 斷一條，
//     斷一條他受的傷就多一成，下手也更重（傷害力 +6）。越拖越難打，逼人一鼓作氣。
//   鬼哭：每 5 tick 一聲長嘯，同格每個人扣神（神上限的 8%），膽識 30 以上的人減半。
//   不吞鬼將、不補血、不召喚（和羅城鬼王散殃分開）。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

#define KING_GIN        3000
#define KING_KEE        5000
#define KING_SEN        1500
#define CHAIN_TICKS     6
#define WAIL_TICKS      5
#define CHAIN_DAMAGE    6

static int chains = 8, ticks;

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIR, 1500, 0, "king");
    set_name("顝蛪", ({ "kuei-chieh", "kuei chieh", "kuei", "chieh" }));
    set("title", "鬼王");
    general_setup(75);
    set("chin_war_general", 0);     // 不算在十二鬼將裡
    set("war_can_roam", -1);        // 固定在宮前不動
    set("age", 300);
    set("long", "一個被八條鎖鏈穿過身子的巨影﹐鎖鏈的另一頭沒入四周的地底。他的臉像是由許多張人臉疊成的﹐每一張都在動﹐開口說話時好幾個聲音一起響。\n");
    set_attr("con", 80);
    set_stat_maximum("gin", KING_GIN);
    set_stat_maximum("kee", KING_KEE);
    set_stat_maximum("sen", KING_SEN);
    setup();
    foreach( string st, int v in ([ "gin": KING_GIN, "kee": KING_KEE, "sen": KING_SEN ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    carry_object("/d/chin/npc/obj/eight_cave_chain")->wield("whip");
    carry_object("/d/chin/npc/obj/chieh_face_crown")->wear();
    war_map_art();
    war_ghost_after_setup();
}

int query_chains() { return chains; }

// 八道封鎖：受到的傷害照還剩幾條鎖鏈打折。
varargs int receive_damage(int damage, object from, object attacker)
{
    if( damage > 0 && chains > 0 ) {
        damage = damage * (100 - chains * 10) / 100;
        if( damage < 1 ) damage = 1;
    }
    return ::receive_damage(damage, from, attacker);
}

void war_passive()
{
    ticks++;
    if( chains > 0 && ticks % CHAIN_TICKS == 0 ) {
        chains--;
        add_temp("apply/damage", CHAIN_DAMAGE);
        if( environment() ) tell_room(environment(), CYN "「喀啦」一聲﹐縛著顝蛪的鎖鏈又斷了一條！\n" NOR);
    }
    if( ticks % WAIL_TICKS == 0 ) {
        object *us = room_users();
        if( !sizeof(us) ) return;
        foreach( object u in us ) {
            int n = u->query_stat_maximum("sen") * 8 / 100;
            if( u->query_attr("cor") >= 30 ) n /= 2;
            tell_object(u, CYN "顝蛪張口一嘯﹐四下響起千百個冤魂的哭聲﹐你只覺得腦中嗡嗡作響。\n" NOR);
            if( n > 0 ) u->consume_stat("sen", n, this_object());
        }
    }
}
