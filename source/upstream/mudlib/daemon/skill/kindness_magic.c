/*---
description: 善想禪法（kindness magic）。寶蓮寺（bonze.kind）本門法術，enable 在法術（magic）上，以 conjure 施展：
             gin-remedy／kee-remedy／sen-remedy／hp-remedy 補對方的精、氣、神、形體。
             練到 140 以上，打坐時有機會進入「佛化」（對誰都看不見；期間法術的禪定消耗減半）。
             設計見 docs/martial_arts/寶蓮寺_門派設計.md（使用者定案，2026-12-26）。
---*/
#include <ansi.h>

inherit SKILL;

#define FACTION         "bonze.kind"
#define FOHUA_LEVEL     140         // 打坐觸發佛化的門檻
#define REMEDY_COST     30          // 每道補法耗禪定修養（舊站「其他法術每次 30」）

string type() { return "magic"; }
int valid_enable(string usage) { return usage == "magic"; }

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("kindness magic");
    setup();
}

int valid_learn(object me)
{
    if( userp(me) && me->query("custom_faction") != FACTION )
        return notify_fail("你不是寶蓮寺弟子﹐參不透善想禪法的法門。\n");
    return 1;
}

/* 練成 5 級（使用者定案，2026-12-26）。 */
int query_entry_level() { return 5; }

void skill_completed(object me, string skill)
{
    tell_object(me, HIG "你終於練成了善想禪法。\n" NOR);
}

/* 練成後每升一級：精 +1、氣 +2、神 +3（使用者定案，2026-12-26）。
 * 練成（5 級）當下也給一次；growth_level 記錄已給過的等級，避免重複發放。 */
void skill_advanced(object me, string skill)
{
    int lv, from, i;

    if( !userp(me) ) return;
    lv = me->query_skill("kindness magic", 1);
    from = me->query("kindness_magic/growth_level");
    if( from < 4 ) from = 4;
    for( i = from + 1; i <= lv; i++ ) {
        me->advance_stat("gin", 1);
        me->advance_stat("kee", 2);
        me->advance_stat("sen", 3);
    }
    if( lv > from ) me->set("kindness_magic/growth_level", lv);
}

/* 施法點數（照茅山法術的寫法）：
 * 基本法術：((random(靈性)+1) × (random(靈性)+1) + random(靈性)) × (random(層級)+1)
 * 善想禪法：((random(慧根)+1) × (random(靈性)+1) + random(靈性)) × (random(層級)+1)
 * 層級：補精氣神 1、補形體 2。 */
void magic_gain(object me, int tier)
{
    int spi, wis;

    if( !userp(me) ) return;
    spi = me->query_attr("spi");
    wis = me->query_attr("wis");
    if( spi < 1 ) spi = 1;
    if( wis < 1 ) wis = 1;
    me->improve_skill_exact("magic",
        ((random(spi) + 1) * (random(spi) + 1) + random(spi)) * (random(tier) + 1));
    me->improve_skill_exact("kindness magic",
        ((random(wis) + 1) * (random(spi) + 1) + random(spi)) * (random(tier) + 1));
}

/* ------------------------------------------------------------------
 * 禪定修養（使用者定案，2026-12-25：照舊站扣禪定）。佛化中減半（舊站，使用者 2026-12-26 保留）。
 * ------------------------------------------------------------------ */
int fohua_cost(object me, int cost)
{
    if( me->query_condition("fohua") ) cost /= 2;
    return cost;
}

int spend_cultivation(object me, int cost)
{
    cost = fohua_cost(me, cost);
    if( me->query_score("cultivation") < cost )
        return notify_fail("你的禪定修為不足﹐施展不出善想禪法。\n");
    me->gain_score("cultivation", -cost);
    return 1;
}

/* ------------------------------------------------------------------
 * 補法：gin-remedy、kee-remedy、sen-remedy、hp-remedy
 * ------------------------------------------------------------------ */
mapping REMEDY = ([
    "gin": ({ "精", "$n只覺精神一振﹐身子輕快了不少。" }),
    "kee": ({ "氣", "$n只覺一股暖流緩緩流遍四肢百骸﹐氣息順暢了許多。" }),
    "sen": ({ "神", "$n只覺靈台一片清明﹐紛亂的心神慢慢安定下來。" }),
    "HP":  ({ "形體", "$n身上的傷處隱隱發熱﹐筋骨似乎癒合了一些。" }),
]);

/* 回復量：精、氣、神＝善想禪法等級 × 慧根 ÷ 20（最少 1）；形體＝1 + 善想禪法等級 ÷ 50。 */
int remedy_amount(object me, string stat)
{
    int sk = me->query_skill("kindness magic", 1), n;

    if( stat == "HP" ) return 1 + sk / 50;
    n = sk * me->query_attr("wis") / 20;
    return n < 1 ? 1 : n;
}

int do_remedy(object me, string stat, object target)
{
    object env;
    int n;

    if( !target ) target = me;
    if( !living(target) || !target->is_character() )
        return notify_fail("善想禪法只能施在活人身上。\n");
    // 比武場裡的人補不到（舊站「duel 場內目標無效」）。
    env = environment(target);
    if( objectp(env) && function_exists("arena_defeat", env) )
        return notify_fail("擂台上的勝負﹐佛法不便插手。\n");
    // 不擋未練成：還沒練成也能施法，靠施法累積點數練上去（2026-12-26，比照太陰秘法）。
    if( !spend_cultivation(me, REMEDY_COST) ) return 0;

    n = remedy_amount(me, stat);
    target->supplement_stat(stat, n);
    if( target == me )
        message_vision(HIG "$N雙手合十﹐低聲誦念經文﹐周身泛起一層柔和的光暈。\n" NOR, me);
    else
        message_vision(HIG "$N雙手合十﹐對著$n低聲誦念經文﹐一層柔和的光暈落在$n身上。\n" NOR, me, target);
    // 補自己時敘述的主角換成施法者（$N），免得變成「你自己只覺…」。
    message_vision(HIG + (target == me ? replace_string(REMEDY[stat][1], "$n", "$N")
        : REMEDY[stat][1]) + "\n" NOR, me, target);
    magic_gain(me, stat == "HP" ? 2 : 1);
    return 1;
}

/* 和尚進階法門（大悲咒、長生禪法）不另外 enable：用本門法術施法時，認不得的法術名稱轉過去。 */
string *ADV_MAGIC = ({ "mercy magic", "longevity magic" });

int conjure_adv(object me, string spell, object target)
{
    foreach(string sk in ADV_MAGIC)
        if( SKILL_D(sk)->handles(spell) ) return SKILL_D(sk)->conjure_magic(me, spell, target);
    return -1;
}

int conjure_magic(object me, string spell, object target)
{
    int r;

    if( !me->query_skill("kindness magic", 1) && !me->query_learn("kindness magic") )
        return notify_fail("你還沒學會善想禪法。\n");
    switch( spell ) {
    case "gin-remedy": return do_remedy(me, "gin", target);
    case "kee-remedy": return do_remedy(me, "kee", target);
    case "sen-remedy": return do_remedy(me, "sen", target);
    case "hp-remedy":  return do_remedy(me, "HP", target);
    default:
        if( (r = conjure_adv(me, spell, target)) >= 0 ) return r;
        return notify_fail("指令格式﹕conjure <法術名稱> [on <對象>]\n");
    }
}

/* ------------------------------------------------------------------
 * 佛化（使用者定案，2026-12-26）：寶蓮寺弟子善想禪法 140 以上，打坐時每 tick 有機會觸發。
 * 對誰都看不見（沿用遊戲現有的躲藏狀態，不改系統）；維持「善想禪要等級」個 tick；
 * 期間法術的禪定消耗減半。出手攻擊（kill、偷襲等會清掉躲藏）就現形、佛化結束。
 * 由 absorption.c 的打坐每 tick 呼叫 try_fohua()。
 * ------------------------------------------------------------------ */
#define TICK_SECONDS    2

int fohua_chance(object me)
{
    // 140 級約 3%，200 級約 5%
    return me->query_skill("kindness magic", 1) / 40;
}

void try_fohua(object me)
{
    int ticks;

    if( !userp(me) || me->query("custom_faction") != FACTION ) return;
    if( me->query_skill("kindness magic", 1) < FOHUA_LEVEL ) return;
    if( me->query_condition("fohua") ) return;
    if( random(100) >= fohua_chance(me) ) return;
    ticks = me->query_skill("absorption", 1);
    if( ticks < 1 ) ticks = 1;
    me->set_condition("fohua", ([
        "until": time() + ticks * TICK_SECONDS,
        "serial": time(),
    ]));
    tell_object(me, HIY "你心念澄明﹐只覺身心化入一片佛光之中。\n" NOR);
}
