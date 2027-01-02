// /d/chin/npc/owl_ghost.c — 青邪封鬼戰事：燼骨梟鬼將（Owl ghost，新補五位之一）。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）：
//   HIR，60 S，戰勳 250。雙手燼羽刀，刀上帶火（招式帶火焰元素，火焰傷害力看刀）。
//   反擊：被人打中時 30% 立刻回砍一刀；回砍之後擲 1～（對方膽識 × 2），點數小於自己的膽識（35）就再追一刀。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

#define COUNTER_CHANCE  30
#define OWL_COR         35

static int countering;

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIR, 250, "armor", "owl");
    set_name("燼骨梟鬼將", ({ "owl ghost", "ghost" }));
    general_setup(60);
    set("long", "梟首人身的鬼將﹐一身羽毛燒得只剩焦黑的羽根﹐兩眼像兩塊炭火﹐提刀站著時﹐腳下的青石都微微發燙。\n");
    set_attr("cor", OWL_COR);
    setup();
    carry_object("/d/chin/npc/obj/ember_feather_blade")->wield("twohanded blade");
    carry_object("/d/chin/npc/obj/scorched_bone_armor")->wear();
    war_map_art();
    war_ghost_after_setup();
}

void war_arrive() { message_vision(CYN "$N一雙炭火似的眼睛轉了一圈﹐腳下的青石滋滋冒煙。\n" NOR, this_object()); }

void counter(object who)
{
    object blade = query_temp("weapon/twohanded blade");
    int cor;

    countering = 0;
    if( !objectp(who) || !living(this_object()) || environment(who) != environment() ) return;
    if( !is_fighting(who) ) return;
    message_vision(HIR "$N被這一擊激怒﹐燼羽刀帶著一團暗紅火光反手劈向$n！\n" NOR, this_object(), who);
    war_extra_hit(who, blade, 100);
    if( !objectp(who) || environment(who) != environment() ) return;
    cor = who->query_attr("cor");
    if( cor < 1 ) cor = 1;
    if( 1 + random(cor * 2) < query_attr("cor") ) {
        message_vision(HIR "$N刀勢未收﹐順勢又是一刀掃向$n的腰間！\n" NOR, this_object(), who);
        war_extra_hit(who, blade, 100);
    }
}

varargs int receive_damage(int damage, object from, object attacker)
{
    int r = ::receive_damage(damage, from, attacker);

    if( r > 0 && objectp(attacker) && attacker != this_object() && living(this_object())
    &&  !countering && random(100) < COUNTER_CHANCE ) {
        countering = 1;
        call_out("counter", 0, attacker);
    }
    return r;
}
