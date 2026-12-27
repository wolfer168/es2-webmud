// /d/swaylan/temple/npc/obj/heart_incense.c — 心香：迷羅香法學法任務，無想禪師用玩家找來的三味香材揉成。
// 捧到寶蓮寺正殿祝禱 (pray)，八段祝禱文一口氣念完就成了；中途被打斷或神不夠停下，心香就散了，
// 回去找無想禪師重揉一炷（香材不必重找）。祝禱文與耗神照迷羅香法（/daemon/skill/incense_magic.c）。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）。

#include <ansi.h>

inherit ITEM;

#define HALL    "/d/swaylan/temple/main_hall"
#define STAGE   "bonze_adv/incense_magic"

int round;

void create()
{
    set_name("心香", ({ "heart incense", "incense" }));
    set_weight(30);
    if( !clonep() ) {
        set("unit", "炷");
        set("value", 0);
        set("no_drop", 1);
        set("no_sell", 1);
        set("long", "一炷細細的線香﹐是無想禪師用松脂、香屑和菖蒲根揉成的﹐"
            "還帶著掌心的溫度。得捧到寶蓮寺正殿﹐在菩薩面前祝禱 (pray) 。\n");
    }
    setup();
}

void init()
{
    add_action("do_pray", "pray");
}

private void scatter(object me)
{
    if( objectp(me) ) {
        me->delete_temp("heart_incense_praying");
        message_vision(CYN "$N手中的心香忽地散成一捧香灰﹐從指縫間簌簌落下。\n" NOR, me);
    }
    destruct(this_object());
}

int pray_tick(object me)
{
    object daemon = SKILL_D("incense magic");
    int cost;

    if( environment() != me || base_name(environment(me)) != HALL ) { scatter(me); return 0; }
    cost = daemon->prayer_cost(me);
    if( me->query_stat("sen") < cost ) { scatter(me); return 0; }
    me->consume_stat("sen", cost);
    tell_object(me, GRN + daemon->prayer_line(round) + "\n" NOR);
    round++;
    if( round < daemon->prayer_size() ) return 1;

    // 八段念完
    me->delete_temp("heart_incense_praying");
    me->set(STAGE, 3);
    set("prayed", 1);
    message_vision(CYN "$N念完最後一句﹐緩緩睜開雙眼﹐手中的心香隱隱透出一股清香。\n" NOR, me);
    return 0;
}

int halt_pray(object me, object who, string how)
{
    scatter(me);
    return 1;
}

int do_pray(string arg)
{
    object me = this_player();

    if( !arg || !id(arg) || environment() != me ) return 0;
    if( query("prayed") )
        return notify_fail("這炷心香已經祝禱過了﹐拿回去給無想禪師看吧。\n");
    if( me->query(STAGE) != 2 )
        return notify_fail("這炷香不是替你揉的。\n");
    if( base_name(environment(me)) != HALL )
        return notify_fail("這炷心香得捧到寶蓮寺正殿﹐在菩薩面前祝禱。\n");
    if( me->is_fighting() )
        return notify_fail("刀光劍影之中﹐如何靜得下心來祝禱﹖\n");
    if( me->is_busy() )
        return notify_fail("你正忙著別的事﹐靜不下心來。\n");

    round = 0;
    me->set_temp("heart_incense_praying", 1);
    message_vision(CYN "$N雙手捧著心香跪在菩薩座前﹐垂目合十﹐低聲祝禱起來。\n" NOR, me);
    me->start_busy((: pray_tick, me :), (: halt_pray, me :));
    return 1;
}
